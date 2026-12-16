[package]
name = "{{name}}"
version = "0.1.0"
edition = "2024"

[dependencies]
frc = { package = "robot-rust", version = "0", features = ["rev", "ctre"] }
derive_more = { version = "2", features = ["deref"] }

[package.metadata.robot-rust]
team = {{team}}

[profile.release]
strip = true