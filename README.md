# Robot-Rust

This project is a new way to write code for FRC. At its completion, it will be a complete safe wrapper of (a subset of) WPILib, CTRE, and REV. When writing robot code in Rust, you are working in an ecosystem that is both faster and safer.

## Notice:

All new development is happening on the `2027` branch.

## Why Use Rust?

- **Performance**: Rust, like C++ which FRC libraries are natively written in, is a _compiled programming language_. Compared to Java, complex math or logic can be sped up by around 1.5-2.5X. Rust also has a much lower memory profile than Java. Build/deploy times are also much faster (on a CPU with a good amount of threads).
- **Safety**: Runtime errors are just about the worst thing that can happen during a match. Rust's compile-time guarantees and the library's design work hand-in-hand to prevent these.
- **Idiomatic**: This library doesn't try to port object-oriented concepts like Commands, Subsystems, or even the Robot abstraction into Rust. Instead, we use the [ECS system](https://docs.rs/bevy_ecs/latest/bevy_ecs/) from the Bevy game engine, so you can write your robot functionality in an elegant, Rust-like manner.
- **Logging**: A logger resource is built-in to the framework, along with an `AutoLog` trait and derive-macro. `AutoLog` objects can automatically be logged, and can be viewed in AdvantageScope.
- **Units**: Everything uses the same units system, with helper functions to make creating a unitted value as simple as `1.0.meters()`. CTRE and REV motors all use the unit types, and unit types are all loggable.
- **Simplicity**: The crate provides a prelude which includes everything you need to write your robot. CTRE and REV also have a prelude.
- **Control & Math**: Much of the WPILib math suite, plus some extras, is implemented and fully supports units.

## Using the Crate

In `Cargo.toml`, add these lines:

```toml
[dependencies]
frc = { package = "robot-rust", version = "0" }
```

## Reading the book

I am writing a book for this project, which you can use to learn how to use the library. You can view it [here](https://carsonetb.github.io/robot-rust/). If you want to view it offline (for example, while you are connected to the robot) view it locally by cloning the [repository](https://github.com/carsonetb/robot-rust). These are the commands you need to run to do it:

```Bash
# Install mdbook, which renders the documentation, make sure the Cargo install
# directory is in your PATH
cargo install mdbook

git clone https://github.com/carsonetb/robot-rust
cd robot-rust/docs
mdbook serve --open
```

## State of this Project

WPILib 2026 is supported. 2027 support is planned when CTRE, REV, and WPILib can stabilize their APIs.

Project is currently in alpha stages, and regular breaking changes should be expected. Testing for the library is currently minimal, but I have successfully programmed a robot with a swerve drivetrain. Hopefully, the library can stabilize around the beginning of the 2028 season.
