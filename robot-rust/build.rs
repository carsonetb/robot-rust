use std::fs::File;
use std::io::{Cursor, copy};
use std::path::{Path, PathBuf};
use std::{env, fs};

use miette::Context;

#[cfg(feature = "ctre")]
const CTRE_VERSION: &str = "27.0.0-beta-1";
#[cfg(feature = "rev")]
const REVLIB_VERSION: &str = "2027.0.0-beta-1";

const SO_TARGET_DIR: &str = "libraries/linux/systemcore/shared";
const CORE_INCLUDES: &[&str] = &[
    "include/datalog",
    "include/drivers",
    "include/firstparty",
    "include/hal",
    "include/mrclib",
    "include/ntcore",
    "include/telemetry",
    "include/tunables",
    "include/wpilibc",
    "include/wpimath",
    "include/wpinet",
    "include/wpiutil",
    "include/fields",
];
#[cfg(feature = "ctre")]
const CTRE_INCLUDES: &[&str] = &[
    "include/firstparty",
    "include/ctre/api",
    "include/ctre/tools",
    "include/ctre/wpiapi",
];
#[cfg(feature = "rev")]
const REV_INCLUDES: &[&str] = &[
    "include/wpilibc",
    "include/wpimath",
    "include/wpinet",
    "include/wpiutil",
    "include/firstparty",
    "include/rev/driver",
    "include/rev/cpp",
];

#[allow(unused)]
fn download(url: &str, so: &str, extension: &str) {
    let dir = &Path::new(&env::var("OUT_DIR").unwrap()).join(SO_TARGET_DIR);
    if !dir.exists() {
        fs::create_dir_all(dir).unwrap();
    }

    let dest_str = format!("{}/{so}", dir.to_str().unwrap());
    let dest = Path::new(&dest_str);
    if dest.exists() {
        return;
    }

    println!("Downloading {}", url);
    let response = reqwest::blocking::get(url).unwrap();
    let bytes = response.bytes().unwrap();
    let mut archive = zip::ZipArchive::new(Cursor::new(bytes)).unwrap();
    for i in 0..archive.len() {
        let mut file = archive.by_index(i).unwrap();
        if file.name().ends_with(&format!(".{extension}")) {
            let mut out = File::create(dest).unwrap();
            copy(&mut file, &mut out).unwrap();
            return;
        }
    }
    panic!("Could not find .{extension} file.");
}

fn local(path: &str, so: &str, extension: &str) {
    let dir = Path::new(&env::var("OUT_DIR").unwrap()).join(SO_TARGET_DIR);
    std::fs::create_dir_all(&dir).unwrap();
    let dest_str = format!("{}/{so}", dir.to_str().unwrap());
    let dest = Path::new(&dest_str);
    if dest.exists() {
        return;
    }

    println!("Copying {} to {}", path, dest.display());

    let home = home::home_dir().unwrap();
    let from = home.join(path);
    if !from.exists() {
        panic!("Couldn't find file, is wpilib 2027 installed?")
    }
    let bytes = fs::read(from).unwrap();
    let mut archive = zip::ZipArchive::new(Cursor::new(bytes)).unwrap();
    for i in 0..archive.len() {
        let mut file = archive.by_index(i).unwrap();
        if file.name().contains(&format!(".{extension}"))
            && !file.name().contains(&format!(".{extension}.debug"))
        {
            let mut out = File::create(dest).unwrap();
            copy(&mut file, &mut out).unwrap();
            return;
        }
    }
    panic!("Could not find .{extension} file.");
}

fn build_autocxx(
    rust: &str,
    includes: &[&str],
    lib: &str,
    home: &str,
    is_systemcore: bool,
) -> miette::Result<()> {
    let (arg1, arg2, arg3) = (
        format!(
            "--sysroot={home}/wpilib/2027/toolchain/2027-6/systemcore/aarch64-linux-gnu/sysroot",
        ),
        format!(
            "-isystem{home}/wpilib/2027/toolchain/2027-6/systemcore/aarch64-linux-gnu/sysroot/usr/include/c++/14",
        ),
        format!(
            "-isystem{home}/wpilib/2027/toolchain/2027-6/systemcore/aarch64-linux-gnu/sysroot/usr/include"
        ),
    );

    let mut clang_args = vec!["-std=c++23", "-w"];
    if is_systemcore {
        clang_args.push("--target=aarch64-linux-gnu");
        clang_args.push(&arg1);
        clang_args.push(&arg2);
        clang_args.push(&arg3);
    }

    let mut builder = autocxx_build::Builder::new(rust, includes)
        .extra_clang_args(&clang_args)
        .build()
        .with_context(|| format!("While building c++ for {lib}"))?;
    builder
        .flag_if_supported("-std=c++23")
        .flag_if_supported("-Wno-deprecated-declarations")
        .flag_if_supported("-Wno-psabi")
        .warnings(false)
        .compile(lib);

    println!("cargo:rerun-if-changed={rust}");

    Ok(())
}

fn main() -> miette::Result<()> {
    println!("cargo:rustc-check-cfg=cfg(docsrs)");
    if std::env::var("DOCS_RS").is_ok() {
        println!("cargo:rustc-cfg=docsrs");
        return Ok(());
    }

    let target = env::var("TARGET").unwrap();
    let target_os = env::var("CARGO_CFG_TARGET_OS").unwrap();
    let is_systemcore = target == "aarch64-unknown-linux-gnu";
    let classifier = if is_systemcore {
        "linuxsystemcore"
    } else {
        if target_os == "linux" {
            "linuxx86-64"
        } else if target_os == "macos" {
            panic!("MacOS unsupported by WPILib 2027.1-1.0-beta")
        } else {
            "linuxx86-64"
        }
    };
    let extension = "so";

    println!("cargo::rustc-check-cfg=cfg(simulation)");
    if !is_systemcore {
        println!("cargo:rustc-cfg=simulation");
    }

    #[cfg(feature = "ctre")]
    if is_systemcore {
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/api-cpp/{CTRE_VERSION}/api-cpp-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_Phoenix6.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/wpiapi-cpp/{CTRE_VERSION}/wpiapi-cpp-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_Phoenix6_WPI.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/tools/{CTRE_VERSION}/tools-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_PhoenixTools.{extension}"),
            extension,
        );
    } else {
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/wpiapi-cpp-sim/{CTRE_VERSION}/wpiapi-cpp-sim-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_Phoenix6_WPISim.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/tools-sim/{CTRE_VERSION}/tools-sim-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_PhoenixTools_Sim.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simTalonSRX/{CTRE_VERSION}/simTalonSRX-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimTalonSRX.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simVictorSPX/{CTRE_VERSION}/simVictorSPX-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimVictorSPX.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simPigeonIMU/{CTRE_VERSION}/simPigeonIMU-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimPigeonIMU.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simProTalonFX/{CTRE_VERSION}/simProTalonFX-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimProTalonFX.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simProTalonFXS/{CTRE_VERSION}/simProTalonFXS-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimProTalonFXS.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simProCANcoder/{CTRE_VERSION}/simProCANcoder-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimProCANcoder.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simProPigeon2/{CTRE_VERSION}/simProPigeon2-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimProPigeon2.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simProCANrange/{CTRE_VERSION}/simProCANrange-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimProCANrange.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simProCANdi/{CTRE_VERSION}/simProCANdi-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimProCANdi.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.ctr-electronics.com/release/com/ctre/phoenix6/sim/simProCANdle/{CTRE_VERSION}/simProCANdle-{CTRE_VERSION}-{classifier}.zip"
            ),
            &format!("libCTRE_SimProCANdle.{extension}"),
            extension,
        );
    }

    #[cfg(feature = "rev")]
    {
        download(
            &format!(
                "https://maven.revrobotics.com/com/revrobotics/frc/RevLibWpiBackendDriver/{REVLIB_VERSION}/RevLibWpiBackendDriver-{REVLIB_VERSION}-{classifier}.zip"
            ),
            &format!("libREVLibWpi.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.revrobotics.com/com/revrobotics/frc/RevLibBackendDriver/{REVLIB_VERSION}/RevLibBackendDriver-{REVLIB_VERSION}-{classifier}.zip"
            ),
            &format!("libBackendDriver.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.revrobotics.com/com/revrobotics/frc/REVLib-driver/{REVLIB_VERSION}/REVLib-driver-{REVLIB_VERSION}-{classifier}.zip"
            ),
            &format!("libREVLibDriver.{extension}"),
            extension,
        );
        download(
            &format!(
                "https://maven.revrobotics.com/com/revrobotics/frc/REVLib-cpp/{REVLIB_VERSION}/REVLib-cpp-{REVLIB_VERSION}-{classifier}.zip"
            ),
            &format!("libREVLib.{extension}"),
            extension,
        );
    }

    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/hal/hal-cpp/2027.1-1.0-beta/hal-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libwpiHal.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/wpilibc/wpilibc-cpp/2027.1-1.0-beta/wpilibc-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libwpilibc.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/wpimath/wpimath-cpp/2027.1-1.0-beta/wpimath-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libwpimath.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/wpinet/wpinet-cpp/2027.1-1.0-beta/wpinet-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libwpinet.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/wpiutil/wpiutil-cpp/2027.1-1.0-beta/wpiutil-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libwpiutil.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/ntcore/ntcore-cpp/2027.1-1.0-beta/ntcore-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libntcore.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/datalog/datalog-cpp/2027.1-1.0-beta/datalog-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libdatalog.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/telemetry/telemetry-cpp/2027.1-1.0-beta/telemetry-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libtelemetry.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/drivers/drivers-cpp/2027.1-1.0-beta/drivers-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libdrivers.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/tunables/tunables-cpp/2027.1-1.0-beta/tunables-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libtunables.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/mrclib/mrclib-cpp/2027.1.3/mrclib-cpp-2027.1.3-{classifier}.zip" /* no idea why this is versioned differently. */
        ),
        &format!("libMrcLib.{extension}"),
        extension,
    );
    local(
        &format!(
            "wpilib/2027/maven/org/wpilib/fields/fields-cpp/2027.1-1.0-beta/fields-cpp-2027.1-1.0-beta-{classifier}.zip"
        ),
        &format!("libfields.{extension}"),
        extension,
    );

    if !is_systemcore {
        local(
            &format!(
                "wpilib/2027/maven/org/wpilib/halsim/halsim_ds_socket/2027.1-1.0-beta/halsim_ds_socket-2027.1-1.0-beta-{classifier}.zip"
            ),
            &format!("libhalsim_ds_socket.{extension}"),
            extension,
        );
    }

    println!("cargo:rerun-if-changed=build.rs");
    println!("cargo:rerun-if-changed=src/ffi.rs");
    println!("cargo:rerun-if-changed=include");
    println!("cargo:rerun-if-changed=wrapper.h");

    println!("Build C bindings");

    let target = if is_systemcore {
        "aarch64-linux-gnu"
    } else {
        "x86_64-linux-gnu"
    };

    let out_path = PathBuf::from(env::var("OUT_DIR").unwrap());

    let bindings = bindgen::Builder::default()
        .header("wrapper.h")
        .clang_args(CORE_INCLUDES.iter().map(|p| format!("-I{p}")))
        .clang_arg(format!("--target={target}"))
        .parse_callbacks(Box::new(bindgen::CargoCallbacks::new()))
        .generate()
        .expect("Unable to generate bindings");

    bindings
        .write_to_file(out_path.join("bindings.rs"))
        .expect("Couldn't write bindings!");

    let home = env::var("HOME")
        .or_else(|_| env::var("USERPROFILE"))
        .unwrap();

    println!("Build C++ bindings");

    build_autocxx(
        "src/ffi.rs",
        CORE_INCLUDES,
        "robot-rust-bindings-wpilib",
        &home,
        is_systemcore,
    )?;

    #[cfg(feature = "ctre")]
    build_autocxx(
        "src/ffi/ctre.rs",
        CTRE_INCLUDES,
        "robot-rust-bindings-ctre",
        &home,
        is_systemcore,
    )?;

    #[cfg(feature = "rev")]
    build_autocxx(
        "src/ffi/rev.rs",
        REV_INCLUDES,
        "robot-rust-bindings-rev",
        &home,
        is_systemcore,
    )?;

    #[cfg(feature = "limelight")]
    build_autocxx(
        "src/ffi/limelight.rs",
        CORE_INCLUDES,
        "robot-rust-bindings-limelight",
        &home,
        is_systemcore,
    )?;

    let out_dir = env::var("OUT_DIR").unwrap();
    println!("cargo:rustc-link-search=native={out_dir}/{SO_TARGET_DIR}");
    if is_systemcore {
        println!(
            "cargo:rustc-link-search=native={home}/wpilib/2027/toolchain/2027-6/systemcore/aarch64-linux-gnu/sysroot/usr/lib"
        );
        println!(
            "cargo:rustc-link-search=native={home}/wpilib/2027/toolchain/2027-6/systemcore/aarch64-linux-gnu/sysroot/lib"
        );
    }
    #[cfg(feature = "ctre")]
    {
        if is_systemcore {
            println!("cargo:rustc-link-lib=dylib=CTRE_Phoenix6_WPI");
            println!("cargo:rustc-link-lib=dylib=CTRE_Phoenix6");
        } else {
            println!("cargo:rustc-link-lib=dylib=CTRE_Phoenix6_WPISim");
        }
        if is_systemcore {
            println!("cargo:rustc-link-lib=dylib=CTRE_PhoenixTools");
        } else {
            println!("cargo:rustc-link-lib=dylib=CTRE_PhoenixTools_Sim");
        }
    }

    #[cfg(feature = "rev")]
    {
        println!("cargo:rustc-link-lib=dylib=REVLib");
        println!("cargo:rustc-link-lib=dylib=REVLibWpi");
        println!("cargo:rustc-link-lib=dylib=REVLibDriver");
        println!("cargo:rustc-link-lib=dylib=BackendDriver");
    }

    println!("cargo:rustc-link-lib=dylib=wpilibc");
    println!("cargo:rustc-link-lib=dylib=wpimath");
    println!("cargo:rustc-link-lib=dylib=ntcore");
    println!("cargo:rustc-link-lib=dylib=wpinet");
    println!("cargo:rustc-link-lib=dylib=wpiHal");
    println!("cargo:rustc-link-lib=dylib=wpiutil");
    println!("cargo:rustc-link-lib=dylib=datalog");
    println!("cargo:rustc-link-lib=dylib=telemetry");
    println!("cargo:rustc-link-lib=dylib=drivers");
    println!("cargo:rustc-link-lib=dylib=tunables");
    println!("cargo:rustc-link-lib=dylib=fields");

    if !is_systemcore {
        println!("cargo:rustc-link-lib=dylib=halsim_ds_socket");
    }

    Ok(())
}
