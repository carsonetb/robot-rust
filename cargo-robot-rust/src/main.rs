use std::{
    collections::{HashMap, HashSet},
    io::BufReader,
    path::{Path, PathBuf},
    process::{Command, ExitCode, Stdio},
};

use anyhow::{Context, Result, bail};
use cargo_metadata::{Message, MetadataCommand};
use clap::Parser;
use serde::Deserialize;

const DEPLOY_TARGET: &'static str = "arm-unknown-linux-gnueabi";

const TEMPLATE_CARGO_TOML: &'static str = include_str!("../resources/templates/Cargo.toml.tpl");
const TEMPLATE_MAIN_RS: &'static str = include_str!("../resources/templates/main.rs.tpl");
const TEMPLATE_GITIGNORE: &'static str = include_str!("../resources/templates/.gitignore.tpl");
const TEMPLATE_CONFIG_TOML: &'static str = include_str!("../resources/templates/config.toml.tpl");
const ROBOT_COMMAND: &'static str = include_str!("../resources/robotCommand");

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

        /// Use `rsync` to transfer the binary. See book chapter 5.
        #[arg(long)]
        rsync: bool,

        /// Attach the robot command to the terminal, so you can see the output
        /// directly from `cargo robot deploy`. Otherwise the session will be
        /// logged into a file on the RIO.
        #[arg(long)]
        attach: bool,
    },
    /// Run robot simulation, which the driver station can connect to.
    Sim {
        /// Whether to deploy a release or debug build. Debug builds have much
        /// better error handling, but release builds can be much faster.
        #[arg(long)]
        release: bool,

        #[arg(short, long)]
        example: Option<String>,
    },
    /// Build using the correct environment. To build normally the
    /// correct .cargo/config.toml configuration from
    /// https://github.com/carsonetb/robot-rust is required.
    Build {
        /// Whether to build a release or debug build. Default is false, a debug
        /// build.
        #[arg(long)]
        release: bool,
    },
    /// Create a new project complete with demo code, dependencies, and a
    /// .cargo/config.toml.
    New {
        /// Name of the project.
        name: String,

        /// Team number, for example 3636.
        #[arg(short, long)]
        team: Option<u32>,
    },
}

#[derive(Deserialize, Default)]
struct RobotMetadata {
    team: Option<u32>,
}

fn main() -> ExitCode {
    if let Err(err) = cli() {
        eprintln!("Error: {err}");

        for cause in err.chain().skip(1) {
            eprintln!("  Caused by: {cause}");
        }

        ExitCode::FAILURE
    } else {
        ExitCode::SUCCESS
    }
}

fn cli() -> Result<()> {
    let CargoCLI::Robot(args) = CargoCLI::parse();

    match args.command {
        Subcommand::Deploy {
            team,
            release,
            norun,
            rsync,
            attach,
        } => deploy(team, release, norun, rsync, attach),
        Subcommand::Sim { release, example } => simulate(example, release),
        Subcommand::Build { release } => build(release),
        Subcommand::New { name, team } => new(name, team),
    }
}

fn get_meta() -> Result<(cargo_metadata::Metadata, RobotMetadata)> {
    let meta: cargo_metadata::Metadata = MetadataCommand::new()
        .exec()
        .context("Run command inside a Cargo project with a Cargo.toml!")?;
    let root_pkg = meta.root_package().context("No root package found.")?;

    let robot_meta: RobotMetadata = root_pkg
        .metadata
        .get("robot-rust")
        .cloned()
        .map(serde_json::from_value)
        .transpose()?
        .unwrap_or_default();

    Ok((meta, robot_meta))
}

fn build(release: bool) -> Result<()> {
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
    run(&mut build, "Build failed!")?;

    Ok(())
}

fn deploy(
    team_override: Option<u32>,
    release: bool,
    norun: bool,
    rsync: bool,
    attach: bool,
) -> Result<()> {
    let (meta, robot_meta) = get_meta()?;
    let root_pkg = meta.root_package().context("No root package found.")?;

    build(release)?;

    let team = team_override.or(robot_meta.team).context(
        "Set [package.metadata.robot-rust] team = [NUM] in Cargo.toml or pass --team [NUM]!",
    )?;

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
    if rsync {
        run(
            Command::new("rsync")
                .args([
                    "-z",
                    binary.as_str(),
                    &format!("{host}:/home/lvuser/frcUserProgram"),
                ])
                .stdout(Stdio::null()),
            "Failed to transfer binary (using rsync).",
        )?;
    } else {
        println!("\nINFO: Install `rsync` for much faster deploy times! See the book chapter 5.\n");
        run(
            Command::new("scp")
                .args([
                    "-C",
                    binary.as_str(),
                    &format!("{host}:/home/lvuser/frcUserProgram"),
                ])
                .stdout(Stdio::null()),
            "Failed to transfer binary (using scp).",
        )?;
    }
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
        .context("Could not run 'ls /home/lvuser' on the RIO, was it disconnected?")?;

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

    std::fs::write("robotCommand", ROBOT_COMMAND)?;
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
        if attach {
            run(
                Command::new("ssh")
                    .args([&host, "./robotCommand"])
                    .stdout(Stdio::null())
                    .stderr(Stdio::null()),
                "Couldn't run robotCommand.",
            )?;
        } else {
            run(
                Command::new("ssh")
                    .args([
                        &host,
                        &format!(
                            "nohup ./robotCommand > log_{}.txt 2>&1 &",
                            chrono::Local::now().format("%H:%M:%S--%Y-%m-%d")
                        ),
                    ])
                    .stdout(Stdio::null())
                    .stderr(Stdio::null()),
                "Couldn't chmod robotCommand.",
            )?;
        }
    }

    println!("Deployed!");

    Ok(())
}

fn simulate(example: Option<String>, release: bool) -> Result<()> {
    let mut build = Command::new("cargo");
    build
        .args([
            "build",
            "--target",
            env!("TARGET"),
            "--message-format=json-render-diagnostics",
        ])
        .stdout(Stdio::piped());

    if release {
        build.arg("--release");
    }
    if let Some(ex) = example {
        build.args(["--example", &ex]);
    }

    let mut child = build.spawn().context("failed to build program.")?;
    let reader = BufReader::new(child.stdout.take().unwrap());

    let mut rr_out_dir = None;
    let mut executable = None;

    for message in Message::parse_stream(reader) {
        match message? {
            Message::BuildScriptExecuted(build_script) => {
                if build_script.package_id.repr.contains("robot-rust") {
                    rr_out_dir = Some(build_script.out_dir.into_std_path_buf());
                }
            }
            Message::CompilerArtifact(artifact) => {
                if let Some(exe) = artifact.executable {
                    executable = Some(exe.into_std_path_buf());
                }
            }
            _ => (),
        }
    }

    let status = child.wait()?;
    if !status.success() {
        bail!("cargo build failed.");
    }

    let out_dir = rr_out_dir.context("couldn't find out dir")?;
    let exe = executable.context("couldn't find executable")?;

    let lib_dir = out_dir.join("libraries/linux/systemcore/shared");
    let extension_dir = lib_dir.join("libhalsim_ds_socket.so");

    let mut ld_paths = vec![lib_dir];
    if let Some(existing) = std::env::var_os("LD_LIBRARY_PATH") {
        ld_paths.extend(std::env::split_paths(&existing));
    }

    Command::new(&exe)
        .env("LD_LIBRARY_PATH", std::env::join_paths(ld_paths)?)
        .env("HALSIM_EXTENSIONS", extension_dir)
        .status()
        .with_context(|| format!("Failed to execute {}", exe.display()))?;

    Ok(())
}

fn new(name: String, team: Option<u32>) -> Result<()> {
    let team = match team {
        Some(team) => team,
        None => {
            println!(
                "WARNING: You should set the team number in Cargo.toml! It has defaulted to zero."
            );
            0
        }
    };

    let root = Path::new(&name);
    if root.exists() {
        bail!("Directory `{name}` already exists.");
    }

    let cargo = TEMPLATE_CARGO_TOML
        .replace("{{name}}", &name)
        .replace("{{team}}", &team.to_string());

    std::fs::create_dir_all(root.join("src"))?;
    std::fs::create_dir_all(root.join(".cargo"))?;
    std::fs::write(root.join("Cargo.toml"), cargo)?;
    std::fs::write(root.join("src/main.rs"), TEMPLATE_MAIN_RS)?;
    std::fs::write(root.join(".cargo/config.toml"), TEMPLATE_CONFIG_TOML)?;
    std::fs::write(root.join(".gitignore"), TEMPLATE_GITIGNORE)?;

    let _ = Command::new("git").args(["init", &name]).status();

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
