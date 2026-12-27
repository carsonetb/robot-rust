//! Tools to control CTRE motors.

use autocxx::WithinUniquePtr;
use autocxx::c_int;

#[cfg(not(docsrs))]
use crate::ffi::ctre as ffi;
use crate::prelude::*;

/// Requests motion magic to target a final position using a motion profile.
/// Users can optionally provide a voltage feedforward.
///
/// Motion Magic produces a motion profile in real-time while attemping to honor
/// the cruise velocity, acceleration, and (optional) jerk specified via the
/// configuration values.
///
/// Target position can be changed on-the-fly and Motion Magic will do its best
/// to adjust the profile. This control mode is voltage-based.
#[derive(Debug, Clone)]
pub struct MotionMagicVoltage {
    /// Position to drive toward in rotations.
    pub position: Angle,
    /// Set to true to use FOC communication (requires Phoenix pro).
    pub enable_foc: bool,
    /// Feedforward to apply in volts. This is added to the output of the
    /// onboard feedforward terms.
    pub feedforward: Voltage,
    /// Select which gains are applied by selecting the slot (0-2). Use the
    /// configuration API to set the gain values for the selected slot before
    /// enabling this feature.
    pub slot: i32,
    /// Set to true to static-brake the rotor when output is zero (or within
    /// deadband). Set to false to use the NeutralMode configuration setting
    /// (default).
    pub override_brake_dur_neutral: bool,
    /// Set to true to force reverse limiting.
    pub limit_forward_motion: bool,
    /// Set to true to force reverse limiting.
    pub limit_reverse_motion: bool,
    /// Set to true to ignore hardware limit switches and the limit forward
    /// motion and limit reverse motion parameters, instead allowing motion.
    pub ignore_hardware_limits: bool,
    /// Set to true to ignore software limits, instead allowing motion.
    pub ignore_software_limits: bool,
    /// Set to true to delay applying this control request until a Timsync
    /// boundary (requires Phoenix Pro and CANivore). This eliminates the
    /// impact of nondeterministic network delays in exchange for a larger
    /// but deterministic control latency.
    pub use_timesync: bool,
    /// The frequency at which this control will update, from 20-1000Hz.
    pub update_frequency: Frequency,
}

impl Default for MotionMagicVoltage {
    fn default() -> Self {
        Self::new(0.0.degrees())
    }
}

#[allow(missing_docs)]
impl MotionMagicVoltage {
    pub fn new(position: Angle) -> Self {
        Self {
            position,
            enable_foc: true,
            feedforward: 0.0.volts(),
            slot: 0,
            override_brake_dur_neutral: false,
            limit_forward_motion: false,
            limit_reverse_motion: false,
            ignore_hardware_limits: false,
            ignore_software_limits: false,
            use_timesync: false,
            update_frequency: 100.0.hertz(),
        }
    }

    pub fn with_position(&mut self, position: Angle) -> &mut Self {
        self.position = position;
        self
    }

    pub fn with_enable_foc(&mut self, enable_foc: bool) -> &mut Self {
        self.enable_foc = enable_foc;
        self
    }

    pub fn with_feedforward(&mut self, feedforward: Voltage) -> &mut Self {
        self.feedforward = feedforward;
        self
    }

    pub fn with_slot(&mut self, slot: i32) -> &mut Self {
        self.slot = slot;
        self
    }

    pub fn with_override_brake_dur_neutral(
        &mut self,
        override_brake_dur_neutral: bool,
    ) -> &mut Self {
        self.override_brake_dur_neutral = override_brake_dur_neutral;
        self
    }

    pub fn with_limit_forward_motion(&mut self, limit_forward_motion: bool) -> &mut Self {
        self.limit_forward_motion = limit_forward_motion;
        self
    }

    pub fn with_limit_reverse_motion(&mut self, limit_reverse_motion: bool) -> &mut Self {
        self.limit_reverse_motion = limit_reverse_motion;
        self
    }

    pub fn with_ignore_hardware_limits(&mut self, ignore_hardware_limits: bool) -> &mut Self {
        self.ignore_hardware_limits = ignore_hardware_limits;
        self
    }

    pub fn with_ignore_software_limits(&mut self, ignore_software_limits: bool) -> &mut Self {
        self.ignore_software_limits = ignore_software_limits;
        self
    }

    pub fn with_use_timesync(&mut self, use_timesync: bool) -> &mut Self {
        self.use_timesync = use_timesync;
        self
    }

    pub fn with_update_frequency(&mut self, frequency: Frequency) -> &mut Self {
        self.update_frequency = frequency;
        self
    }

    /// TODO: Creates a new struct everytime.
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(&self) -> cxx::UniquePtr<ffi::talon::MotionMagicVoltage> {
        ffi::talon::create_motionmagic_control(
            self.position.get::<revolution>(),
            self.enable_foc,
            self.feedforward.get::<volt>(),
            c_int(self.slot),
            self.override_brake_dur_neutral,
            self.limit_forward_motion,
            self.limit_reverse_motion,
            self.ignore_hardware_limits,
            self.ignore_software_limits,
            self.use_timesync,
            self.update_frequency.get::<hertz>(),
        )
        .within_unique_ptr()
    }
}

/// Request PID to target velocity with voltage feedforward.
///
/// This control mode will set the motor's velocity setpoint to the velocity
/// specified by the user.
pub struct VelocityVoltage {
    #[cfg(not(docsrs))]
    ffi: cxx::UniquePtr<ffi::talon::VelocityVoltage>,
    /// Velocity to drive toward.
    pub velocity: AngularVelocity,
    /// Acceleration to drive toward.
    pub acceleration: AngularAcceleration,
    /// Set to true to use FOC communication (requires Phoenix pro).
    pub enable_foc: bool,
    /// Feedforward to apply.
    pub feedfoward: Voltage,
    /// Select which gains are applied by selecting the slot (0-2). Use the
    /// configuration API to set the gain values for the selected slot before
    /// enabling this feature.
    pub slot: i32,
    /// The frequency at which this control will update, from 20-1000Hz.
    pub update_frequency: Frequency,
}

#[allow(missing_docs)]
impl VelocityVoltage {
    pub fn new(velocity: AngularVelocity) -> Self {
        Self {
            ffi: ffi::talon::velocityvoltage_create(velocity.get::<revolution_per_second>())
                .within_unique_ptr(),
            velocity,
            acceleration: 0.0.radians_per_second_squared(),
            enable_foc: false,
            feedfoward: 0.0.volts(),
            slot: 0,
            update_frequency: 100.0.hertz(),
        }
    }

    pub fn with_velocity(mut self, velocity: AngularVelocity) -> Self {
        self.velocity = velocity;
        self
    }

    pub fn with_acceleration(mut self, acceleration: AngularAcceleration) -> Self {
        self.acceleration = acceleration;
        self
    }

    pub fn with_enable_foc(mut self, enable_foc: bool) -> Self {
        self.enable_foc = enable_foc;
        self
    }

    pub fn with_feedfoward(mut self, feedfoward: Voltage) -> Self {
        self.feedfoward = feedfoward;
        self
    }

    pub fn with_slot(mut self, slot: i32) -> Self {
        self.slot = slot;
        self
    }

    pub fn with_update_frequency(mut self, update_frequency: Frequency) -> Self {
        self.update_frequency = update_frequency;
        self
    }

    #[cfg(not(docsrs))]
    pub(crate) fn get_ffi(&mut self) -> &mut cxx::UniquePtr<ffi::talon::VelocityVoltage> {
        ffi::talon::velocityvoltage_update(
            self.ffi.pin_mut(),
            self.velocity.get::<revolution_per_second>(),
            self.acceleration.get::<revolution_per_second_squared>(),
            self.enable_foc,
            self.feedfoward.get::<volt>(),
            c_int(self.slot),
            self.update_frequency.get::<hertz>(),
        );
        &mut self.ffi
    }
}

/// Request PID to target position with voltage feedforward.
pub struct PositionVoltage {
    #[cfg(not(docsrs))]
    ffi: cxx::UniquePtr<ffi::talon::PositionVoltage>,
    /// Position to drive toward.
    pub position: Angle,
    /// Velocity to drive toward.
    pub velocity: AngularVelocity,
    /// Set to true to use FOC communication (requires Phoenix pro).
    pub enable_foc: bool,
    /// Feedforward to apply.
    pub feedfoward: Voltage,
    /// Select which gains are applied by selecting the slot (0-2). Use the
    /// configuration API to set the gain values for the selected slot before
    /// enabling this feature.
    pub slot: i32,
    /// The frequency at which this control will update, from 20-1000Hz.
    pub update_frequency: Frequency,
}

#[allow(missing_docs)]
impl PositionVoltage {
    pub fn new(position: Angle) -> Self {
        Self {
            ffi: ffi::talon::positionvoltage_create(position.get::<revolution>())
                .within_unique_ptr(),
            position,
            velocity: 0.0.radians_per_second(),
            enable_foc: false,
            feedfoward: 0.0.volts(),
            slot: 0,
            update_frequency: 100.0.hertz(),
        }
    }

    pub fn with_position(mut self, position: Angle) -> Self {
        self.position = position;
        self
    }

    pub fn with_velocity(mut self, velocity: AngularVelocity) -> Self {
        self.velocity = velocity;
        self
    }

    pub fn with_enable_foc(mut self, enable_foc: bool) -> Self {
        self.enable_foc = enable_foc;
        self
    }

    pub fn with_feedfoward(mut self, feedfoward: Voltage) -> Self {
        self.feedfoward = feedfoward;
        self
    }

    pub fn with_slot(mut self, slot: i32) -> Self {
        self.slot = slot;
        self
    }

    pub fn with_update_frequency(mut self, update_frequency: Frequency) -> Self {
        self.update_frequency = update_frequency;
        self
    }

    #[cfg(not(docsrs))]
    pub(crate) fn get_ffi(&mut self) -> &mut cxx::UniquePtr<ffi::talon::PositionVoltage> {
        ffi::talon::positionvoltage_update(
            self.ffi.pin_mut(),
            self.position.get::<revolution>(),
            self.velocity.get::<revolution_per_second>(),
            self.enable_foc,
            self.feedfoward.get::<volt>(),
            c_int(self.slot),
            self.update_frequency.get::<hertz>(),
        );
        &mut self.ffi
    }
}
