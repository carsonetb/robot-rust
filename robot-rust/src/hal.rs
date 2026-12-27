//! Wrappers for Hardware Abstraction Layer (HAL) functionality. Usually these
//! functions shouldn't be used in user code and are abstracted by higher-level
//! interfaces (see [`crate::ecs`]).

use std::{ffi::CStr, fmt::Display, mem};

#[cfg(not(docsrs))]
use crate::ffi::*;

/// Wrapper for errors reported by the HAL.
#[derive(Debug, Clone)]
pub struct HALError {
    /// Raw error code.
    pub code: i32,
    /// Error code converted to human-readable string.
    pub message: String,
}

impl HALError {
    #[cfg(not(docsrs))]
    pub(crate) fn new(code: i32) -> Result<(), Self> {
        if code == 0 {
            return Result::Ok(());
        }

        let message = unsafe {
            CStr::from_ptr(HAL_GetErrorMessage(code))
                .to_str()
                .unwrap()
                .to_string()
        };

        Result::Err(Self { code, message })
    }

    #[cfg(not(docsrs))]
    pub(crate) fn new_with<T>(code: i32, with: T) -> Result<T, Self> {
        Self::new(code).map(|_| with)
    }
}

impl Display for HALError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "Error code {}: {}", self.code, self.message)
    }
}

/// State of the robot program reported by the driver station. This is handled
/// sufficiently by the `robot::run` function.
///
/// Prefer using the ECS resources over getting this directly.
#[derive(Debug, Clone, Copy)]
pub struct ControlWord(#[cfg(not(docsrs))] HAL_ControlWord);

impl ControlWord {
    /// Gets the current control word of the driver station.
    /// The control word contains the robot state.
    pub fn new() -> Result<Self, HALError> {
        #[cfg(not(docsrs))]
        {
            let mut control = unsafe { mem::zeroed() };
            unsafe {
                let status = HAL_GetControlWord(&mut control);
                HALError::new(status)?;
            }

            Ok(Self(control))
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// If the robot is currently enabled (in autonomous or teleop or other).
    pub fn enabled(&self) -> bool {
        #[cfg(not(docsrs))]
        {
            (self.0.value & HAL_CONTROLWORD_ENABLED_MASK as i64) != 0
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// If the robot is currently disabled.
    pub fn disabled(&self) -> bool {
        !self.enabled()
    }

    /// If the robot has been estopped.
    pub fn estopped(&self) -> bool {
        #[cfg(not(docsrs))]
        {
            (self.0.value & HAL_CONTROLWORD_ESTOP_MASK as i64) != 0
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// If we are in a real competition with a Field Management System.
    pub fn fms_attached(&self) -> bool {
        #[cfg(not(docsrs))]
        {
            (self.0.value & HAL_CONTROLWORD_FMS_ATTACHED_MASK as i64) != 0
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Used to check if the robot is runnning autonomous, teleop, or utility.
    pub fn robot_mode(&self) -> RobotMode {
        #[cfg(not(docsrs))]
        {
            RobotMode(
                ((self.0.value as u64 & HAL_CONTROLWORD_ROBOT_MODE_MASK as u64)
                    >> HAL_CONTROLWORD_ROBOT_MODE_SHIFT as u64) as i32,
            )
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

impl PartialEq for ControlWord {
    fn eq(&self, other: &Self) -> bool {
        #[cfg(not(docsrs))]
        {
            self.0.value == other.0.value
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

impl Eq for ControlWord {}

/// Used to check if the robot is runnning autonomous, teleop, or utility. Get
/// this from [`ControlWord`].
///
/// Prefer using the ECS resources over getting this directly.
pub struct RobotMode(#[cfg(not(docsrs))] HAL_RobotMode);

impl RobotMode {
    /// Is the robot in autonomous mode, meaning the driver is not controlling?
    pub fn autonomous(&self) -> bool {
        #[cfg(not(docsrs))]
        {
            self.0 == HAL_RobotMode_HAL_ROBOT_MODE_AUTONOMOUS
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Is the robot in autonomous mode, meaning the driver is controlling?
    pub fn teleoperated(&self) -> bool {
        #[cfg(not(docsrs))]
        {
            self.0 == HAL_RobotMode_HAL_ROBOT_MODE_TELEOPERATED
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Is the robot in utility mode?
    pub fn utility(&self) -> bool {
        #[cfg(not(docsrs))]
        {
            self.0 == HAL_RobotMode_HAL_ROBOT_MODE_UTILITY
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

/// Call this to start up HAL. This is required for robot programs.
///
/// This must be called before any other HAL functions. Failure to do so will
/// result in undefined behavior, and likely segmentation faults. This means
/// that any statically initialized variables in a program MUST call this
/// function in their constructors if they want to use other HAL calls.
///
/// This function is safe to call from any thread, and as many times as you
/// wish. It internally guards from any reentrancy.
pub fn init() -> bool {
    #[cfg(not(docsrs))]
    unsafe {
        HAL_Initialize() != 0
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Called at the end of the robot program.
pub fn shutdown() {
    #[cfg(not(docsrs))]
    unsafe {
        HAL_Shutdown();
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Ran at the beginning of the program.
pub fn start() {
    #[cfg(not(docsrs))]
    unsafe {
        HAL_ObserveUserProgramStarting();
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

#[cfg(simulation)]
pub(crate) fn sim_before_periodic() {
    #[cfg(not(docsrs))]
    unsafe {
        HAL_SimPeriodicBefore();
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

#[cfg(simulation)]
pub(crate) fn sim_after_periodic() {
    #[cfg(not(docsrs))]
    unsafe {
        HAL_SimPeriodicAfter();
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

pub(crate) fn observe(word: ControlWord) {
    #[cfg(not(docsrs))]
    unsafe {
        HAL_ObserveUserProgram(word.0);
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Get the team number.
///
/// Prefer using the [`crate::ecs::SystemInfo`] resource.
pub fn get_team_number() -> i32 {
    #[cfg(not(docsrs))]
    unsafe {
        HAL_GetTeamNumber()
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

macro_rules! hal_status_functions {
    {
        $(
            pub fn $name:ident -> $ret:ty = $binding:ident($out:ident, $manipulation:expr);
        )*
    } => {
        $(
            /// Prefer using the high level resources in [crate::ecs] instead.
            pub fn $name() -> Result<$ret, HALError> {
                #[cfg(not(docsrs))]
                {
                    let mut status = 0;
                    let $out = unsafe { $binding(&mut status) };
                    HALError::new_with(status, $manipulation)
                }
                #[cfg(docsrs)]
                {
                    unimplemented!("stub")
                }
            }
        )*
    };
}

hal_status_functions! {
    pub fn get_system_active -> bool = HAL_GetSystemActive(out, out != 0);
    pub fn get_browned_out -> bool = HAL_GetBrownedOut(out, out != 0);
    pub fn get_comms_disable_count -> i32 = HAL_GetCommsDisableCount(out, out);
    pub fn get_brownout_count -> i32 = HAL_GetBrownoutCount(out, out);
    pub fn get_cpu_utilization -> f64 = HAL_GetCPUUtilization(out, out);
    pub fn get_ram_available -> i64 = HAL_GetRAMAvailable(out, out);
    pub fn get_storage_available -> i64 = HAL_GetStorageAvailable(out, out);
    pub fn get_system_time_valid -> bool = HAL_GetSystemTimeValid(out, out != 0);
}

/// Prefer using the high level resources in [crate::ecs] instead.
pub fn get_alliance() -> Result<i32, HALError> {
    #[cfg(not(docsrs))]
    {
        let mut status = 0;
        let out = unsafe { HAL_GetAllianceStation(&mut status) };
        HALError::new_with(status, out)
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Reports usage of a resource of interest. Repeated calls for the same
/// resource name replace the previous report.
///
/// Language=Rust and Framework=robot-rust are automatically reported.
pub fn report_usage(resource: &str, data: &str) {
    HAL_ReportUsage1(resource, data);
}

/// Reports usage of a resource of interest. Repeated calls for the same
/// resource name replace the previous report.
pub fn report_usage_instance(resource: &str, instance: usize, data: &str) {
    HAL_ReportUsage1(format!("{resource}[{instance}]"), data);
}

/// Publishes a version for a device on a CAN bus.
pub fn publish_can_version(
    bus: u8,
    device: u32,
    name: &str,
    version: &str,
) -> Result<(), HALError> {
    HALError::new(HAL_PublishCanVersion1(bus, device, name, version))
}

/// Publishes a version without a bus or device identifier.
pub fn publish_version(name: &str, version: &str) -> Result<(), HALError> {
    HALError::new(HAL_PublishVersion1(name, version))
}

pub(crate) fn publish_wpilib_version(version: &str) -> Result<(), HALError> {
    HALError::new(HAL_PublishWpilibVersion1(version))
}
