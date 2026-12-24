# Introduction

Welcome to the Robot in Rust project for FRC! This is a safe, all-in-one solution for writing robot code in Rust. If you are tired of using Java or C++, maybe this project is for you.

This exact thing, of course, has been tried many times before. See [FIRST Rust Competition](https://github.com/first-rust-competition/first-rust-competition), [frcrs](https://github.com/Team-2502/frcrs), and a few others you might find online. This project is different, because it's more than just bindings to WPILib. We have a custom ECS-based scheduler (instead of Commands & Subsystems), logging system, autonomous system, simulation system, as well as the traditional WPILib, CTRE, REV, and (subset of) NetworkTables bindings.

## Who this is for

To use this project for serious robot code (meaning you are bringing it to a competition or there will be time-pressure to fix bugs should they occur) you should be experienced in Rust and low-level programming, and have a backup robot program written in Java or C++.

If you're using this for other less serious projects, regardless of your experience you should give this a try and see if you can figure it out.

Regardless, you should still read through this book, and use it as a reference in the future. Good luck!

## Other Resources

This book won't teach you how to build or wire your robot, nor does it contain full tutorials on programming. Many WPILib, CTRE, and REV classes are undocumented, and will probably remain that way, because updating documentation for new versions is very tedious. That said, the APIs are very similar to those found in Java or C++, and when they differ it is relatively self-explanatory or documented.

Here are some resources that will assist you in addition to this book:

- [The Robot-Rust Crate Documention](https://docs.rs/robot-rust/latest)
- [The Rust Book](https://doc.rust-lang.org/book/): For learning Rust, and a good reference even if you're experienced.
- [The WPILib documentation](https://docs.wpilib.org/en/stable/docs/software/what-is-wpilib.html)
- [The Phoenix documentation](https://v6.docs.ctr-electronics.com/en/stable/): For CTRE libraries
