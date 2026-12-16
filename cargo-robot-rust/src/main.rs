use std::{
    collections::{HashMap, HashSet},
    path::PathBuf,
    process::{Command, Stdio},
};

use anyhow::{Context, Result, bail};
use cargo_metadata::MetadataCommand;
use clap::Parser;
use serde::Deserialize;

const DEPLOY_TARGET: &'static str = "arm-unknown-linux-gnueabi";

#[derive(Parser)]
#[command(name = "cargo", bin_name = "cargo")]
enum CargoCLI {
    #[command(name = "robot")]
    Robot(Args),
}

#[derive(clap::Args)]
struct Args {
    #[command(subcommand)]
    command: Subcommand,
}

#[derive(clap::Subcommand)]
enum Subcommand {
    /// Deploy to the roboRIO, which should be connected at 10.TE.AM.2.
    Deploy {
        /// Override the team number set in Cargo.toml.
        #[arg(short, long)]
        team: Option<u32>,

        /// Whether to deploy a release or debug build. Debug builds have much
        /// better error handling, but release builds can be much faster.
        #[arg(long)]
        release: bool,

        /// Don't run the robot code. You will have to `ssh` into the RIO to
        /// run it yourself.
        #[arg(long)]
        norun: bool,
    },
}

#[derive(Deserialize, Default)]
struct RobotMetadata {
    team: Option<u32>,
}

fn main() -> Result<()> {
    let CargoCLI::Robot(args) = CargoCLI::parse();

    match args.command {
        Subcommand::Deploy {
            team,
            release,
            norun,
        } => deploy(team, release, norun),
    }
}

fn deploy(team_override: Option<u32>, release: bool, norun: bool) -> Result<()> {
    let meta = MetadataCommand::new()
        .exec()
        .expect("Run command inside a Cargo project with a Cargo.toml!");
    let root_pkg = meta.root_package().expect("No root package found.");

    let robot_meta: RobotMetadata = root_pkg
        .metadata
        .get("robot-rust")
        .cloned()
        .map(serde_json::from_value)
        .transpose()?
        .unwrap_or_default();

    let team = team_override.or(robot_meta.team).expect(
        "Set [package.metadata.robot-rust] team = [NUM] in Cargo.toml or pass --team [NUM]!",
    );

    let mut build = Command::new("cargo");
    build
        .args(["build", "--target", DEPLOY_TARGET])
        .env(
            "CARGO_TARGET_ARM_UNKNOWN_LINUX_GNUEABI_LINKER",
            "arm-frc2025-linux-gnueabi-gcc",
        )
        .env(
            "CARGO_TARGET_AARCH64_UNKNOWN_LINUX_GNU_LINKER",
            "aarch64-linux-gnu-gcc",
        )
        .env(
            "CC_arm_unknown_linux_gnueabi",
            "arm-frc2025-linux-gnueabi-gcc",
        )
        .env(
            "CXX_arm_unknown_linux_gnueabi",
            "arm-frc2025-linux-gnueabi-g++",
        );
    if release {
        build.arg("--release");
    }
    run(&mut build, "Deploy failed!")?;

    let profile = if release { "release" } else { "debug" };
    let binary = meta
        .target_directory
        .join(DEPLOY_TARGET)
        .join(profile)
        .join(&root_pkg.name.clone().into_inner());

    let host = format!("lvuser@10.{}.{}.2", team / 100, team % 100);
    println!("If program stalls, roboRIO isn't connected.");
    run(
        Command::new("ssh").args([&host, "/usr/local/frc/bin/frcKillRobot.sh -t -r"]),
        "Failed to stop robot code.",
    )?;
    println!("Connected, user program stopped.");

    println!("Transfering binary ...");
    run(
        Command::new("ssh")
            .args([&host, "rm", "-rf", "/home/lvuser/frcUserProgram"])
            .stdout(Stdio::null())
            .stderr(Stdio::null()),
        "Failed to chmod binary.",
    )?;
    run(
        Command::new("scp")
            .args([
                binary.as_str(),
                &format!("{host}:/home/lvuser/frcUserProgram"),
            ])
            .stdout(Stdio::null())
            .stderr(Stdio::null()),
        "Failed to transfer binary.",
    )?;
    run(
        Command::new("ssh")
            .args([&host, "chmod", "+x", "/home/lvuser/frcUserProgram"])
            .stdout(Stdio::null())
            .stderr(Stdio::null()),
        "Failed to chmod binary.",
    )?;

    let remote_files = Command::new("ssh")
        .args([&host, "ls", "/home/lvuser"])
        .output()
        .unwrap();

    if !remote_files.status.success() {
        bail!(
            "ssh ls failed: {}",
            String::from_utf8_lossy(&remote_files.stderr)
        );
    }

    let remote_files: HashSet<String> = String::from_utf8_lossy(&remote_files.stdout)
        .lines()
        .map(str::trim)
        .map(String::from)
        .collect();

    let pattern = format!(
        "{}/{DEPLOY_TARGET}/{profile}/build/robot-rust/*/out/libraries/linux/athena/shared/*.so",
        meta.target_directory.as_str()
    );

    let mut missing: HashMap<String, PathBuf> = HashMap::new();
    for entry in glob::glob(&pattern).context("Invalid glob pattern")? {
        let path = entry?;
        if let Some(name) = path.file_name().and_then(|n| n.to_str()) {
            if !remote_files.contains(name) {
                missing.insert(name.into(), path);
            }
        }
    }

    if missing.is_empty() {
        println!("All .so libraries already exist on the target.");
    } else {
        println!("Copying {} missing .so libraries...", missing.len());
        let mut scp = Command::new("scp");
        for path in missing.values() {
            scp.arg(path);
        }
        scp.arg(format!("{host}:/home/lvuser"))
            .stdout(Stdio::null())
            .stderr(Stdio::null());
        run(&mut scp, "Failed to copy .so libraries.")?;
    }

    std::fs::write(
        "robotCommand",
        "env LD_LIBRARY_PATH=/home/lvuser ./frcUserProgram",
    )?;
    run(
        Command::new("scp")
            .args(["robotCommand", &format!("{host}:/home/lvuser/robotCommand")])
            .stdout(Stdio::null())
            .stderr(Stdio::null()),
        "Couldn't copy robotCommand.",
    )?;
    run(
        Command::new("ssh")
            .args([&host, "chmod", "+x", "/home/lvuser/robotCommand"])
            .stdout(Stdio::null())
            .stderr(Stdio::null()),
        "Couldn't chmod robotCommand.",
    )?;
    std::fs::remove_file("robotCommand")?;

    if !norun {
        run(
            Command::new("ssh").args([&host, "./robotCommand"])
                .stdout(Stdio::null())
                .stderr(Stdio::null()),,
            "Couldn't chmod robotCommand.",
        )?;
    }

    println!("Deployed!");

    Ok(())
}

fn run(cmd: &mut Command, msg: &str) -> Result<()> {
    let status = cmd
        .status()
        .with_context(|| format!("failed to run {cmd:?}"))?;
    if !status.success() {
        bail!("{msg} ({status})");
    }
    Ok(())
}
