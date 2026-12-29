use robot_rust::hal;

use crate::trajectory::{DifferentialTrajecotry, SwerveTrajectory};

pub mod factory;
pub mod trajectory;
pub mod util;

pub const TRAJ_SCHEMA_VERSION: u32 = 3;

/// Load a differential trajectory from a string.
///
/// Wondering why there's no option to load from a file? In Rust, there's really
/// no point in doing that. Just store the file in a resources directory inside the `src`
/// directory, then use the [`include_str!`] macro.
///
/// ## Panics
///
/// This panics if the JSON is invalid.
pub fn load_differential_trajectory_string(trajectory_json: &str) -> DifferentialTrajecotry {
    hal::report_usage_instance("ChoreoTrajectory", 2, "ChoreoLib");
    serde_json::from_str(trajectory_json).unwrap()
}

/// Load a swerve trajectory from a string.
///
/// Wondering why there's no option to load from a file? In Rust, there's really
/// no point in doing that. Just store the file in a resources directory inside the `src`
/// directory, then use the [`include_str!`] macro.
///
/// ## Panics
///
/// This panics if the JSON is invalid.
pub fn load_swerve_trajectory_string(trajectory_json: &str) -> SwerveTrajectory {
    hal::report_usage_instance("ChoreoTrajectory", 2, "ChoreoLib");
    serde_json::from_str(trajectory_json).unwrap()
}
