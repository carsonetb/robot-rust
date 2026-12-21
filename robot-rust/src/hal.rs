//! Wrappers for Hardware Abstraction Layer (HAL) functionality.
use std::{ffi::CStr, mem};

use num_enum::TryFromPrimitive;

use crate::ffi::*;
use crate::units::*;

/// Wrapper for errors reported by the HAL.
#[derive(Debug, Clone)]
pub struct HALError {
    /// Raw error code.
    pub code: i32,
    /// Error code converted to human-readable string.
    pub message: String,
}

impl HALError {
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

    pub(crate) fn new_with<T>(code: i32, with: T) -> Result<T, Self> {
        Self::new(code).map(|_| with)
    }
}

/// State of the robot program reported by the driver station. This is handled
/// sufficiently by the `robot::run` function.
#[derive(Debug, Clone, Copy)]
pub struct ControlWord(HAL_ControlWord);

impl ControlWord {
    /// Gets the current control word of the driver station.
    /// The control word contains the robot state.
    pub fn new() -> Result<Self, HALError> {
        let mut control = unsafe { mem::zeroed() };
        unsafe {
            let status = HAL_GetControlWord(&mut control);
            HALError::new(status)?;
        }

        Ok(Self(control))
    }

    pub fn enabled(&self) -> bool {
        (self.0.value & HAL_CONTROLWORD_ENABLED_MASK as i64) != 0
    }

    pub fn disabled(&self) -> bool {
        !self.enabled()
    }

    pub fn estopped(&self) -> bool {
        (self.0.value & HAL_CONTROLWORD_ESTOP_MASK as i64) != 0
    }

    pub fn fms_attached(&self) -> bool {
        (self.0.value & HAL_CONTROLWORD_FMS_ATTACHED_MASK as i64) != 0
    }

    pub fn robot_mode(&self) -> RobotMode {
        RobotMode(
            ((self.0.value as u64 & HAL_CONTROLWORD_ROBOT_MODE_MASK as u64)
                >> HAL_CONTROLWORD_ROBOT_MODE_SHIFT as u64) as i32,
        )
    }
}

impl PartialEq for ControlWord {
    fn eq(&self, other: &Self) -> bool {
        self.0.value == other.0.value
    }
}

impl Eq for ControlWord {}

pub struct RobotMode(HAL_RobotMode);

impl RobotMode {
    pub fn autonomous(&self) -> bool {
        self.0 == HAL_RobotMode_HAL_ROBOT_MODE_AUTONOMOUS
    }

    pub fn teleoperated(&self) -> bool {
        self.0 == HAL_RobotMode_HAL_ROBOT_MODE_TELEOPERATED
    }

    pub fn utility(&self) -> bool {
        self.0 == HAL_RobotMode_HAL_ROBOT_MODE_UTILITY
    }
}

///  Call this to start up HAL. This is required for robot programs.
///
///  This must be called before any other HAL functions. Failure to do so will
///  result in undefined behavior, and likely segmentation faults. This means
/// that  any statically initialized variables in a program MUST call this
/// function in  their constructors if they want to use other HAL calls.
///
///  This function is safe to call from any thread, and as many times as you
/// wish.  It internally guards from any reentrancy.
pub fn init() -> bool {
    unsafe { HAL_Initialize() != 0 }
}

/// Called at the end of the robot program.
pub fn shutdown() {
    unsafe {
        HAL_Shutdown();
    }
}

/// Ran at the beginning of the program.
pub fn start() {
    unsafe {
        HAL_ObserveUserProgramStarting();
    }
}

pub fn sim_before_periodic() {
    unsafe {
        HAL_SimPeriodicBefore();
    }
}

pub fn sim_after_periodic() {
    unsafe {
        HAL_SimPeriodicAfter();
    }
}

#[derive(TryFromPrimitive, Debug, Clone, Copy)]
#[repr(i32)]
pub enum AllianceStation {
    Unknown = 0,
    Red1 = 1,
    Red2 = 2,
    Red3 = 3,
    Blue1 = 4,
    Blue2 = 5,
    Blue3 = 6,
}

impl AllianceStation {
    pub fn to_alliance(&self) -> Alliance {
        match *self {
            AllianceStation::Unknown => Alliance::Unknown,
            AllianceStation::Red1 => Alliance::Red,
            AllianceStation::Red2 => Alliance::Red,
            AllianceStation::Red3 => Alliance::Red,
            AllianceStation::Blue1 => Alliance::Blue,
            AllianceStation::Blue2 => Alliance::Blue,
            AllianceStation::Blue3 => Alliance::Blue,
        }
    }
}

#[derive(Debug, Clone, Copy)]
pub enum Alliance {
    Unknown,
    Red,
    Blue,
}

pub fn observe(word: ControlWord) {
    unsafe {
        HAL_ObserveUserProgram(word.0);
    }
}

pub fn sim_pause_timing() {
    sim::HALSIM_PauseTiming();
}

pub fn sim_step_20ms() {
    sim::HALSIM_StepTiming(20_000);
}

pub fn get_team_number() -> i32 {
    unsafe { HAL_GetTeamNumber() }
}

macro_rules! hal_status_functions {
    {
        $(
            pub fn $name:ident -> $ret:ty = $binding:ident($out:ident, $manipulation:expr);
        )*
    } => {
        $(
            pub fn $name() -> Result<$ret, HALError> {
                let mut status = 0;
                let $out = unsafe { $binding(&mut status) };
                HALError::new_with(status, $manipulation)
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
    pub fn get_alliance -> AllianceStation = HAL_GetAllianceStation(out, AllianceStation::try_from_primitive(out).unwrap());
}

/// Reads the nanosecond-resolution monotonic timer.
pub fn get_monotonic_time() -> i64 {
    unsafe { HAL_GetMonotonicTime() }
}

pub fn get_monotonic_time_units() -> Time {
    (get_monotonic_time() as f64).nanoseconds()
}
