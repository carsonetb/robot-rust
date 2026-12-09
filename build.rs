use std::fs::File;
use std::io::{Cursor, copy};
use std::path::{Path, PathBuf};
use std::{env, fs};

use serde::{Deserialize, Serialize};

#[derive(Default, Serialize, Deserialize)]
enum Source {
    #[default]
    WPI,
    REV,
    CTRE,
}

#[derive(Default, Serialize, Deserialize)]
#[serde(default)]
struct ObjectInfo {
    // or local path
    namespace: String,
    package: String,
    lib: String,
    source: Source,
    rio_only: bool,
    simulation_only: bool,
}

impl ObjectInfo {
    fn should_download(&self, is_roborio: bool) -> bool {
        (self.rio_only && is_roborio)
            || (self.simulation_only && !is_roborio)
            || (!self.rio_only && !self.simulation_only)
    }
}

#[derive(Default, Serialize, Deserialize)]
#[serde(default)]
struct HeaderInfo {
    // or local path
    namespace: String,
    package: String,
    source: Source,
}

impl HeaderInfo {
    fn prefix(&self) -> &'static str {
        match self.source {
            Source::WPI => "wpilib",
            Source::REV => "revlib",
            Source::CTRE => "phoenix",
        }
    }
}

#[derive(Default, Serialize, Deserialize)]
#[serde(default)]
struct LinkInfo {
    lib: String,
    rio_only: bool,
    simulation_only: bool,
}

impl LinkInfo {
    fn should_download(&self, is_roborio: bool) -> bool {
        (self.rio_only && is_roborio)
            || (self.simulation_only && !is_roborio)
            || (!self.rio_only && !self.simulation_only)
    }
}

#[derive(Serialize, Deserialize)]
struct BuildInfo {
    wpilib_version: String,
    ctre_version: String,
    revlib_version: String,
    libraries: Vec<LinkInfo>,
    remote_objects: Vec<ObjectInfo>,
    local_objects: Vec<ObjectInfo>,
    remote_headers: Vec<HeaderInfo>,
    local_headers: Vec<HeaderInfo>,
}

impl BuildInfo {
    fn version_from_source(&self, source: &Source) -> &String {
        match source {
            Source::WPI => &self.wpilib_version,
            Source::REV => &self.revlib_version,
            Source::CTRE => &self.ctre_version,
        }
    }
}

const SO_TARGET_DIR: &str = "libraries/linux/athena/shared";

fn download_headers(url: &str, dest: &str) {
    let dir = Path::new("headers_new");
    if !dir.exists() {
        fs::create_dir_all(dir).unwrap();
    }

    let dest = dir.join(dest);
    if dest.exists() {
        // replace to resync all headers.
        // fs::remove_dir_all(&dest).unwrap();
        return;
    }
    fs::create_dir_all(&dest).unwrap();

    println!("Downloading headers {}", url);
    let response = reqwest::blocking::get(url).unwrap();
    let bytes = response.bytes().unwrap();
    let mut archive = zip::ZipArchive::new(Cursor::new(bytes)).unwrap();
    archive.extract(dest).unwrap();
}

fn local_headers(path: &str, dest: &str) {
    let dir = Path::new("headers_new");
    if !dir.exists() {
        fs::create_dir_all(dir).unwrap();
    }

    let dest = dir.join(dest);
    if dest.exists() {
        // replace to resync all headers.
        // fs::remove_dir_all(&dest).unwrap();
        return;
    }
    fs::create_dir_all(&dest).unwrap();

    println!("Copying headers at {}", path);

    let path = home::home_dir().unwrap().join(path);
    if !path.exists() {
        panic!(
            "Couldn't find {}, is wpilib 2026 installed?",
            path.display()
        );
    }

    let bytes = fs::read(path).unwrap();
    let mut archive = zip::ZipArchive::new(Cursor::new(bytes)).unwrap();
    archive.extract(dest).unwrap();
}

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

    println!("Downloading object {}", url);
    let response = reqwest::blocking::get(url).unwrap();
    let bytes = response.bytes().unwrap();
    let mut archive = zip::ZipArchive::new(Cursor::new(bytes)).unwrap();
    for i in 0..archive.len() {
        let mut file = archive.by_index(i).unwrap();
        if file.name().ends_with(&format!(".{extension}")) {
            let mut out = File::create(&dest).unwrap();
            copy(&mut file, &mut out).unwrap();
            return;
        }
    }
    panic!("Could not find .{extension} file.");
}

fn local(path: &str, so: &str, extension: &str) {
    let dir = Path::new(&env::var("OUT_DIR").unwrap()).join(SO_TARGET_DIR);
    let dest_str = format!("{}/{so}", dir.to_str().unwrap());
    let dest = Path::new(&dest_str);
    if dest.exists() {
        return;
    }

    println!("Copying object {}", path);

    let home = home::home_dir().unwrap();
    let from = home.join(path);
    if !from.exists() {
        panic!("Couldn't find file, is wpilib 2026 installed?")
    }
    let bytes = fs::read(from).unwrap();
    let mut archive = zip::ZipArchive::new(Cursor::new(bytes)).unwrap();
    for i in 0..archive.len() {
        let mut file = archive.by_index(i).unwrap();
        if file.name().contains(&format!(".{extension}"))
            && !file.name().contains(&format!(".{extension}.debug"))
        {
            let mut out = File::create(&dest).unwrap();
            copy(&mut file, &mut out).unwrap();
            return;
        }
    }
    panic!("Could not find .{extension} file.");
}

fn main() -> miette::Result<()> {
    let target = env::var("TARGET").unwrap();
    let target_os = env::var("CARGO_CFG_TARGET_OS").unwrap();
    let is_roborio = target == "arm-unknown-linux-gnueabi";
    let classifier = if is_roborio {
        "linuxathena"
    } else {
        if target_os == "linux" {
            "linuxx86-64"
        } else if target_os == "macos" {
            "osxuniversal"
        } else {
            "linuxx86-64"
        }
    };
    let extension = if target_os == "linux" {
        "so"
    } else if target_os == "macos" {
        "dylib"
    } else {
        "so"
    };

    println!("cargo::rustc-check-cfg=cfg(simulation)");
    if !is_roborio {
        println!("cargo:rustc-cfg=simulation");
    }

    println!("cargo:rerun-if-changed=build.ron");

    let info: BuildInfo = match ron::from_str(&std::fs::read_to_string("build.ron").unwrap()) {
        Ok(info) => info,
        Err(err) => {
            panic!("Error in build.ron: {err}");
        }
    };

    for object in &info.remote_objects {
        let version = info.version_from_source(&object.source);
        if object.should_download(is_roborio) {
            download(
                &format!(
                    "{}/{}/{version}/{}-{version}-{classifier}.zip",
                    object.namespace, &object.package, &object.package
                ),
                &format!("lib{}.{extension}", &object.lib),
                extension,
            );
        }
    }

    for object in &info.local_objects {
        let version = info.version_from_source(&object.source);
        if object.should_download(is_roborio) {
            local(
                &format!(
                    "{}/{}/{version}/{}-{version}-{classifier}.zip",
                    object.namespace, &object.package, &object.package
                ),
                &format!("lib{}.{extension}", &object.lib),
                extension,
            );
        }
    }

    for headers in &info.remote_headers {
        let version = info.version_from_source(&headers.source);
        download_headers(
            &format!(
                "{}/{}/{version}/{}-{version}-headers.zip",
                headers.namespace, &headers.package, &headers.package
            ),
            &format!("{}-{}", headers.prefix(), &headers.package),
        );
    }

    for headers in &info.local_headers {
        let version = info.version_from_source(&headers.source);
        local_headers(
            &format!(
                "{}/{}/{version}/{}-{version}-headers.zip",
                headers.namespace, &headers.package, &headers.package
            ),
            &format!("{}-{}", headers.prefix(), &headers.package),
        );
    }

    if is_roborio {
        let dir = Path::new(&env::var("OUT_DIR").unwrap()).join(SO_TARGET_DIR);
        let dest = dir.join("libNiFpgaLv.so");
        if !dest.exists() {
            let home = home::home_dir().unwrap();
            let from = home.join(
            &format!("wpilib/2026/maven/edu/wpi/first/ni-libraries/runtime/2026.1.2/runtime-2026.1.2-{classifier}.zip"),
        );
            if !from.exists() {
                panic!("Couldn't find file, is wpilib 2026 installed?");
            }
            let bytes = fs::read(from).unwrap();
            let mut archive = zip::ZipArchive::new(Cursor::new(bytes)).unwrap();
            for i in 0..archive.len() {
                let mut file = archive.by_index(i).unwrap();
                if file.name().ends_with("libfpgalvshim.so") {
                    let mut out = File::create(&dest).unwrap();
                    copy(&mut file, &mut out).unwrap();
                }
                if file.name().ends_with("libembcanshim.so") {
                    let mut out = File::create(dir.join("libnirio_emb_can.so")).unwrap();
                    copy(&mut file, &mut out).unwrap();
                }
            }
        }
    }

    println!("cargo:rerun-if-changed=src/ffi.rs");
    println!("cargo:rerun-if-changed=include");
    println!("cargo:rerun-if-changed=wrapper.h");

    let target = if is_roborio {
        "arm-linux-gnueabi"
    } else {
        "x86_64-linux-gnu"
    };
    let bindings = bindgen::Builder::default()
        .header("wrapper.h")
        .clang_arg("-Iheaders_new/wpilib-hal-cpp")
        .clang_arg("-Iheaders_new/wpilib-wpiutil-cpp")
        .clang_arg("-Iheaders_new/wpilib-ntcore-cpp")
        .clang_arg(&format!("--target={target}"))
        .parse_callbacks(Box::new(bindgen::CargoCallbacks::new()))
        .generate()
        .expect("Unable to generate bindings");

    let out_path = PathBuf::from(env::var("OUT_DIR").unwrap());
    bindings
        .write_to_file(out_path.join("bindings.rs"))
        .expect("Couldn't write bindings!");

    let home = env::var("HOME")
        .or_else(|_| env::var("USERPROFILE"))
        .unwrap();

    // Build CTRE bindings

    let (arg1, arg2, arg3, arg4) = (
        format!(
            "--sysroot={}/wpilib/2026/roborio/arm-nilrt-linux-gnueabi/sysroot",
            home
        ),
        format!(
            "-isystem{}/wpilib/2026/roborio/arm-nilrt-linux-gnueabi/sysroot/usr/include/c++/12",
            home
        ),
        format!(
            "-isystem{}/wpilib/2026/roborio/arm-nilrt-linux-gnueabi/sysroot/usr/include/c++/12/arm-nilrt-linux-gnueabi",
            home
        ),
        format!(
            "-isystem{}/wpilib/2026/roborio/arm-nilrt-linux-gnueabi/sysroot/usr/include",
            home
        ),
    );

    let mut clang_args = vec!["-std=c++20"];
    if is_roborio {
        clang_args.push("--target=arm-linux-gnueabi");
        clang_args.push(&arg1);
        clang_args.push(&arg2);
        clang_args.push(&arg3);
        clang_args.push(&arg4);
    }

    let mut paths = info
        .local_headers
        .iter()
        .map(|h| format!("headers_new/{}-{}", h.prefix(), &h.package))
        .collect::<Vec<_>>();
    paths.append(
        &mut info
            .remote_headers
            .iter()
            .map(|h| format!("headers_new/{}-{}", h.prefix(), &h.package))
            .collect::<Vec<_>>(),
    );
    paths.push("include_helpers".into());
    let mut builder = autocxx_build::Builder::new("src/ffi.rs", paths)
        .extra_clang_args(&clang_args)
        .build()?;

    builder
        .file("include/rev_helpers.cpp")
        .file("include/chooser_helpers.cpp")
        .flag_if_supported("-std=c++20")
        .flag_if_supported("-Wno-deprecated-declarations")
        .flag_if_supported("-Wno-psabi")
        .warnings(false)
        .compile("ctre_bindings");

    let out_dir = env::var("OUT_DIR").unwrap();
    println!("cargo:rustc-link-search=native={out_dir}/{SO_TARGET_DIR}");
    if is_roborio {
        println!(
            "cargo:rustc-link-search=native={home}/wpilib/2026/roborio/arm-nilrt-linux-gnueabi/sysroot/usr/lib"
        );
        println!(
            "cargo:rustc-link-search=native={home}/wpilib/2026/roborio/arm-nilrt-linux-gnueabi/sysroot/lib"
        );
    }

    for library in info.libraries {
        if library.should_download(is_roborio) {
            println!("cargo:rustc-link-lib=dylib={}", library.lib);
        }
    }

    Ok(())
}
