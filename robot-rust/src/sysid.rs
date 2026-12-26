//! Tools for performing system identification. See the
//! [docs](https://docs.wpilib.org/en/stable/docs/software/advanced-controls/system-identification/introduction.html)
//! for more information.

use std::{fmt::Display, marker::PhantomData};

use autocxx::WithinUniquePtr;

#[cfg(not(docsrs))]
use crate::ffi::sysid as ffi;
use crate::units::*;

/// Possible state of a SysId routine.
#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum SysIdState {
    QuasistaticForward,
    QuasistaticReverse,
    DynamicForward,
    DynamicReverse,
    None,
}

impl SysIdState {
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(self) -> ffi::State {
        match self {
            SysIdState::QuasistaticForward => ffi::State::QUASISTATIC_FORWARD,
            SysIdState::QuasistaticReverse => ffi::State::QUASISTATIC_REVERSE,
            SysIdState::DynamicForward => ffi::State::DYNAMIC_FORWARD,
            SysIdState::DynamicReverse => ffi::State::DYNAMIC_REVERSE,
            SysIdState::None => ffi::State::NONE,
        }
    }
}

impl Display for SysIdState {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            SysIdState::QuasistaticForward => write!(f, "QuasistaticForward"),
            SysIdState::QuasistaticReverse => write!(f, "QuasistaticReverse"),
            SysIdState::DynamicForward => write!(f, "DynamicForward"),
            SysIdState::DynamicReverse => write!(f, "DynamicReverse"),
            SysIdState::None => write!(f, "None"),
        }
    }
}

/// Utility for logging data from a SysId test routine. Each complete routine
/// (quasistatic and dynamic, forward and reverse) should have its own
/// SysIdRoutineLog instance, with a unique log name.
pub struct SysIdRoutineLog {
    #[cfg(not(docsrs))]
    log: cxx::UniquePtr<ffi::SysIdRoutineLog>,
}

impl SysIdRoutineLog {
    /// Create a new `SysIdRoutineLog`.
    pub fn new(log_name: &str) -> Self {
        Self {
            #[cfg(not(docsrs))]
            log: ffi::SysIdRoutineLog::new(log_name).within_unique_ptr(),
        }
    }

    /// Records the current state of the SysId test routine. Should be called
    /// once per iteration during tests with the type of the current test,
    /// and once upon test end with state [`SysIdState::None`].
    pub fn record_state(&mut self, state: SysIdState) {
        #[cfg(not(docsrs))]
        {
            self.log.pin_mut().RecordState(state.to_ffi());
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Log data from a motor during a SysId routine.
    pub fn motor(&'_ mut self, motor_name: &str) -> SysIdMotorLog<'_> {
        #[cfg(not(docsrs))]
        {
            SysIdMotorLog {
                log: self.log.pin_mut().Motor(motor_name).within_unique_ptr(),
                _phantom: PhantomData,
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

/// Logs data from a single motor during a [`SysIdRoutineLog`].
pub struct SysIdMotorLog<'l> {
    #[cfg(not(docsrs))]
    log: cxx::UniquePtr<ffi::SysIdRoutineLog_MotorLog>,
    #[cfg(not(docsrs))]
    _phantom: PhantomData<&'l ffi::SysIdRoutineLog_MotorLog>,
    #[cfg(docsrs)]
    _phantom: PhantomData<&'l bool>,
}

impl<'l> SysIdMotorLog<'l> {
    fn log_value(&mut self, name: &str, value: f64, unit: &str) -> &mut Self {
        #[cfg(not(docsrs))]
        {
            crate::ffi::motorlog_value(self.log.pin_mut(), name, value, unit);
            self
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Log the voltage applied to the motor.
    pub fn log_voltage(&mut self, voltage: Voltage) -> &mut Self {
        self.log_value("voltage", voltage.value, "volt")
    }

    /// Log the linear position of the motor.
    pub fn log_linear_position(&mut self, position: Length) -> &mut Self {
        self.log_value("position", position.value, "meter")
    }

    /// Log the angular position of the motor.
    pub fn log_angular_position(&mut self, position: Angle) -> &mut Self {
        self.log_value("position", position.get::<revolution>(), "turn")
    }

    /// Log the linear velocity of the motor.
    pub fn log_linear_velocity(&mut self, velocity: Velocity) -> &mut Self {
        self.log_value("velocity", velocity.value, "meters per second")
    }

    /// Log the angular velocity of the motor.
    pub fn log_angular_velocity(&mut self, velocity: AngularVelocity) -> &mut Self {
        self.log_value(
            "velocity",
            velocity.get::<revolution_per_second>(),
            "turns per second",
        )
    }

    /// Log the linear acceleration of the motor.
    pub fn log_linear_acceleration(&mut self, velocity: Acceleration) -> &mut Self {
        self.log_value("acceleration", velocity.value, "meters per second squared")
    }

    /// Log the angular acceleration of the motor.
    pub fn log_angular_acceleration(&mut self, velocity: AngularAcceleration) -> &mut Self {
        self.log_value(
            "acceleration",
            velocity.get::<revolution_per_second_squared>(),
            "turns per second squared",
        )
    }

    /// Log the current applied to the motor.
    ///
    /// This is optional; SysId can perform an accurate fit without it.
    pub fn log_current(&mut self, current: Current) -> &mut Self {
        self.log_value("current", current.get::<ampere>(), "ampere")
    }
}
