# Getting Started

There are a few dependencies that need to be installed on your system, and won't be installed automatically.

## WPILib

All you need installed is WPILib. If it's already installed it should appear in your home directory. You can follow the official guide [here](https://docs.wpilib.org/en/stable/docs/zero-to-robot/step-2/wpilib-setup.html). This library officially supports Linux and MacOS, and Windows support is planned.

You will also need to add the WPILib compiler toolchain to your PATH. On Mac and Linux, you have to add some code to the `.zshrc` or `.bashrc` file in your home directory. Open it in a text editor and add this line to the end:

```bash
export PATH="[home directory here]/wpilib/2026/roborio/bin:$PATH"
```

> [!WARNING]
> The home directory cannot be `~`, it must be `/Users/username` on Mac or `/home/username` on Linux.

Thirdly, you will need to install the Rust target for the roboRIO. To do this, you will need [rustup](https://rustup.rs/) installed. Then, run:

```bash
rustup target add arm-unknown-linux-gnueabi
```

## LLVM

The [LLVM](https://llvm.org/) project provides a compiler (clang) that allows the project to link to third-party C and C++ code. Make sure `clang` is installed on your system. If it's not, the build error should be relatively self-explanatory.

## GCC

In order to link when compiling for the roboRIO, the `arm-linux-gnueabi-gcc` compiler toolchain is required. The package may be different depending on your system. If the `arm-linux-gnueabi-g++` command works, it's installed.

## CLI Helper

The project comes with a CLI helper which deploys to the robot for you and ensures you have the correct environment. You can install it by running `cargo install cargo-robot-rust`.

## Project setup

Let's create a new project. You can call it whatever you want, but I'm going to call it `robot`. In the directory you want your project directory to go in, run:

```Bash
$ cargo new robot
```

Next, `cd` into the project directory and add the `robot-rust` crate (you don't have to rename it, but it will save you some typing in the future):

```Bash
$ cd robot
$ cargo add robot-rust --rename frc
```

You can now open up the `src/main.rs` file that Cargo generated. You should see the typical "Hello, World" main function. This would be enough if we were running it on our own computer, but we need more code to run it on the robot! First, import the `robot-rust` prelude:

```Rust
use frc::prelude::*;
```

Almost every type and function you will ever need to use gets imported with the prelude. CTRE and REV each have their own preludes, though.

Now, we need to create a new `State`. In the main function, you will configure this state and then run it. The state is what holds all the resources and systems that you create for your project.

```Rust
fn main() {
    let mut state: State = State::new().unwrap();
}
```

Now, we have to create a system that will run when the robot program starts. Later we'll learn exactly what a system is, but for now just think of it as a function. Outside of `main`, add:

```Rust
fn hello_robot() {
    println!("Hello, Robot!");
}
```

We then give this to `state`, which will handle running it at the right time, and run the program:

```Rust
fn main() {
    // ...
    state.add_systems(Init, hello_robot);
    state.run();
}
```

## Viewing the full code

Each chapter where you learn to write code has a corresponding file in the [examples directory](https://github.com/carsonetb/robot-rust/tree/trunk/examples) on GitHub. For example, this chapter's example is called `hello_robot.rs`.

> [!NOTE]
> In example code the library is not renamed, so it is still `robot_rust` instead of `frc`.

## Deploying code

Assuming you installed the CLI helper, there is only one thing you need to add to `Cargo.toml` before you can deploy to the robot using `cargo robot deploy`, which is your team number:

```toml
[package.metadata.robot-rust]
team = 3636
```

The script uses this to construct the IP of the RIO. For example, `3636` becomes `10.36.36.2`.

## Viewing documentation

This documentation should be enough to get you understanding everything, but sometimes you need a more specific reference. For various reasons, the docs on [docs.rs](https://docs.rs) can't build, so you need to generate them locally like so:

```Bash
$ cargo doc --package robot-rust --open
```

This will open the documentation in your browser.
