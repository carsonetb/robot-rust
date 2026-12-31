{
    pkgs ? import <nixpkgs> {
        localSystem = "x86_64-linux";
    },
}:
with pkgs; let
  wpilib = stdenv.mkDerivation {
    name = "wpilib_2027";
    src = fetchTarball {
      url = "https://packages.wpilib.org/installer/v2027.1-1.0-beta/WPILib_Linux-x64-2027.1-1.0-beta.tar.gz";
    };
    dontBuild = true;
    installPhase = ''
      mkdir -p $out/bin
      tar -xf WPILibInstaller_Linux-2027.1-1.0-beta-artifacts.tar.gz
      ls
      mv toolchain/2027-6/systemcore/* $out/bin
    '';
  };

  aarch64Glibc = pkgs.pkgsCross.aarch64-multiplatform.stdenv.cc.libc.dev;
in
pkgs.callPackage (
    {
        mkShell,
        pkg-config,
        openssl,
        libudev-zero,
        llvm,
        clang,
        libclang,
        gcc,
        cxx-rs,
    }:
    mkShell {
        strictDeps = true;

        nativeBuildInputs = [
            clang
            pkg-config
            llvm
            gcc
            cxx-rs
        ];

        buildInputs = [
            libclang
            libudev-zero
            openssl
            wpilib
        ];
        LIBCLANG_PATH = "${pkgs.libclang.lib}/lib";
        HOST_CC = "${pkgs.gcc}/bin/gcc";
        HOST_CXX = "${pkgs.gcc}/bin/g++";
        BINDGEN_EXTRA_CLANG_ARGS_aarch64_unknown_linux_gnu =
          "-isystem ${aarch64Glibc}/include";
    }
) { }
