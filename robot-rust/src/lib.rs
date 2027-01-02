//! Safe, all-in-one solution for writing robot code in Rust.
//!
//! ## Features
//!
//! Normally, different functionality is separated into different modules
//! created by different teams (Core functionality, CTRE motors, REV motors,
//! Logging, Autonomoous, etc). In Rust, we don't get this luxury because there
//! are no other teams to write modules! So, the goal of this library is to
//! support all those needs:
//!
//! - HAL bindings: A State type that sets everything up and runs your robot for
//!   you.
//! - CTRE bindings: TalonFX, CANCoder, Pigeon2, a subset of configs.
//! - REV bindings: SparkMax, Spark Relative & Absolute Encoders, a subset of
//!   configs.
//! - Logging system: Similar to the [AdvantageKit](https://docs.advantagekit.org/)
//!   system, supports logging basic Rust types, Units, and automatically making
//!   your own types loggable via the `AutoLog` derive-macro. NetworkTables is
//!   supported.
//! - Units: Everything, when possible, is unit-ed using [`uom`](https://docs.rs/uom/latest/uom/).
//!   Helper functions are provided to make using these easier.
//! - Math: Feedback and feedforward controllers, simple math types, kinematics,
//!   odometry, ported manually from WPILib. If a math type exists, it should
//!   work the same as it does in WPILib.
//! - Simulation & Autos: A standard interface for autos and simulation, but
//!   different engines need to be provided.
//!
//! ## Getting started
//!
//! You can read the book [here](https://carsonetb.github.io/robot-rust)
#![cfg_attr(docsrs, feature(doc_cfg))]
#![warn(missing_docs)]

#[macro_use]
extern crate uom;

pub mod can;
pub mod commands;
#[cfg(feature = "ctre")]
pub mod ctre;
#[cfg(feature = "experimental")]
pub mod drivetrain;
pub mod ds;
pub mod ecs;
#[cfg(not(docsrs))]
#[cfg(feature = "public_ffi")]
pub mod ffi;
#[cfg(not(docsrs))]
#[cfg(not(feature = "public_ffi"))]
pub(crate) mod ffi;
pub mod fields;
pub mod hal;
pub mod hardware;
pub mod hid;
#[cfg(feature = "experimental")]
pub mod interface;
#[cfg(feature = "limelight")]
pub mod limelight;
pub mod logging;
pub mod math;
pub mod preferences;
pub mod prelude;
pub mod pwm;
#[cfg(feature = "rev")]
pub mod rev;
pub mod sim;
pub mod sysid;
pub mod units;

/// The current version of WPILib.
pub const WPILIB_VERSION: &'static str = "2027.1-1.0-beta";

macro_rules! docsrs_optional {
    {$item:block} => {
        #[cfg(not(docsrs))]
        {
            $item
        }

        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    };
}

pub(crate) use docsrs_optional;
