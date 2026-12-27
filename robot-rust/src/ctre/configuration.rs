#![allow(missing_docs)]

use std::f64::consts::TAU;
#[cfg(docsrs)]
use std::marker::PhantomData;
use std::pin::Pin;

use autocxx::{WithinUniquePtr, c_int};
use uom::si::{
    angle::revolution,
    angular_acceleration::radian_per_second_squared,
    angular_jerk::radian_per_second_cubed,
    angular_velocity::revolution_per_second,
    f64::{Angle, AngularAcceleration, AngularJerk, AngularVelocity, Time},
    time::second,
};

use super::prelude::*;
#[cfg(not(docsrs))]
use crate::ffi::ctre as ffi;

/// Handles applying and refreshing configurations for the hardware.
pub struct TalonFXConfigurator<'a> {
    #[cfg(not(docsrs))]
    conf: Pin<&'a mut ffi::TalonFXConfigurator>,
    #[cfg(docsrs)]
    _phantom: PhantomData<&'a bool>,
}

impl<'a> TalonFXConfigurator<'a> {
    #[cfg(not(docsrs))]
    pub(crate) fn new(conf: Pin<&'a mut ffi::TalonFXConfigurator>) -> Self {
        #[cfg(docsrs)]
        use std::marker::PhantomData;

        Self {
            #[cfg(not(docsrs))]
            conf,
            #[cfg(docsrs)]
            _phantom: PhantomData,
        }
    }

    /// Applies the contents of the specified config to the device.
    ///
    /// This will wait up to 0.1 seconds.
    pub fn apply(&mut self, configuration: TalonFXConfiguration) -> StatusCode {
        StatusCode::new(self.conf.as_mut().Apply(&configuration.conf))
    }
}

/// All configurations for the hardware.
pub struct TalonFXConfiguration {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::TalonFXConfiguration>,
}

impl TalonFXConfiguration {
    /// Create a new configuration with default values.
    pub fn new() -> Self {
        Self {
            conf: ffi::TalonFXConfiguration::new().within_unique_ptr(),
        }
    }

    /// Modified this configuration's Slot0 parameter.
    pub fn with_slot0(mut self, configs: Slot0Configs) -> Self {
        self.conf.pin_mut().WithSlot0(configs.conf);
        self
    }

    /// Modified this configuration's MotionMagic parameter.
    pub fn with_motion_magic(mut self, configs: MotionMagicConfigs) -> Self {
        self.conf.pin_mut().WithMotionMagic(configs.conf);
        self
    }

    /// Modified this configuration's Feedback parameter.
    pub fn with_feedback(mut self, configs: FeedbackConfigs) -> Self {
        self.conf.pin_mut().WithFeedback(configs.conf);
        self
    }

    /// Modified this configuration's MotorOutput parameter.
    pub fn with_motor_output(mut self, configs: MotorOutputConfigs) -> Self {
        self.conf.pin_mut().WithMotorOutput(configs.conf);
        self
    }

    pub fn with_closed_loop_general(mut self, configs: ClosedLoopGeneralConfigs) -> Self {
        self.conf.pin_mut().WithClosedLoopGeneral(configs.conf);
        self
    }

    /// Modified this configuration's CurrentLimits parameter.
    pub fn with_current_limits(mut self, configs: CurrentLimitsConfigs) -> Self {
        self.conf.pin_mut().WithCurrentLimits(configs.conf);
        self
    }

    /// Modified this configuration's TorqueCurrent parameter.
    pub fn with_torque_current(mut self, configs: TorqueCurrentConfigs) -> Self {
        self.conf.pin_mut().WithTorqueCurrent(configs.conf);
        self
    }
}

impl Default for TalonFXConfiguration {
    fn default() -> Self {
        Self::new()
    }
}

/// Gains for the specified slot.
pub struct Slot0Configs {
    #[cfg(not(docsrs))]
    pub(super) conf: cxx::UniquePtr<ffi::Slot0Configs>,
}

impl Slot0Configs {
    /// Create new default configs.
    pub fn new() -> Self {
        Self {
            conf: ffi::Slot0Configs::new().within_unique_ptr(),
        }
    }

    /// Acceleration feedforward gain.
    pub fn with_ka(mut self, value: f64) -> Self {
        ffi::talon::set_kA(self.conf.pin_mut(), value);
        self
    }

    /// Gravity feedforward/feedback gain.
    pub fn with_kg(mut self, value: f64) -> Self {
        ffi::talon::set_kG(self.conf.pin_mut(), value);
        self
    }

    /// Integral gain.
    pub fn with_ki(mut self, value: f64) -> Self {
        ffi::talon::set_kI(self.conf.pin_mut(), value);
        self
    }

    /// Proportional gain.
    pub fn with_kp(mut self, value: f64) -> Self {
        ffi::talon::set_kP(self.conf.pin_mut(), value);
        self
    }

    /// Derivative gain.
    pub fn with_kd(mut self, value: f64) -> Self {
        ffi::talon::set_kD(self.conf.pin_mut(), value);
        self
    }

    /// Static feedforward gain.
    pub fn with_ks(mut self, value: f64) -> Self {
        ffi::talon::set_kS(self.conf.pin_mut(), value);
        self
    }

    /// Velocity feedforward gain.
    pub fn with_kv(mut self, value: f64) -> Self {
        ffi::talon::set_kV(self.conf.pin_mut(), value);
        self
    }

    /// Set PID gains to this slot.
    pub fn with_pid(self, pid: PIDGains) -> Self {
        self.with_kp(pid.p).with_ki(pid.i).with_kd(pid.d)
    }

    /// Set FF gains to this slot.
    pub fn with_ff(self, ff: FFGains) -> Self {
        self.with_ks(ff.s).with_kv(ff.v).with_ka(ff.a)
    }
}

impl Default for Slot0Configs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct MotionMagicConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::MotionMagicConfigs>,
}

impl MotionMagicConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::MotionMagicConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_cruise_velocity(mut self, value: AngularVelocity) -> Self {
        ffi::talon::set_cruise_velocity(self.conf.pin_mut(), value.get::<revolution_per_second>());
        self
    }

    pub fn with_acceleration(mut self, value: AngularAcceleration) -> Self {
        ffi::talon::set_cruise_velocity(
            self.conf.pin_mut(),
            value.get::<radian_per_second_squared>() / TAU,
        );
        self
    }

    pub fn with_jerk(mut self, value: AngularJerk) -> Self {
        ffi::talon::set_jerk(
            self.conf.pin_mut(),
            value.get::<radian_per_second_cubed>() / TAU,
        );
        self
    }

    // TODO: Expo whatever that is.
}

impl Default for MotionMagicConfigs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct FeedbackConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::FeedbackConfigs>,
}

impl FeedbackConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::FeedbackConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_rotor_offset(mut self, value: Angle) -> Self {
        ffi::talon::set_rotor_offset(self.conf.pin_mut(), value.get::<revolution>());
        self
    }

    pub fn with_sensor_to_mechanism_ratio(mut self, value: f64) -> Self {
        ffi::talon::set_sensor_to_mechanism_ratio(self.conf.pin_mut(), value);
        self
    }

    pub fn with_rotor_to_sensor_ratio(mut self, value: f64) -> Self {
        ffi::talon::set_rotor_to_sensor_ratio(self.conf.pin_mut(), value);
        self
    }

    pub fn with_remote_sensor_id(mut self, value: i32) -> Self {
        ffi::talon::set_remote_sensor_id(self.conf.pin_mut(), c_int(value));
        self
    }

    pub fn with_velocity_filter_time_constant(mut self, value: Time) -> Self {
        ffi::talon::set_velocity_filter_time_constant(self.conf.pin_mut(), value.get::<second>());
        self
    }

    pub fn with_sensor_source(mut self, source: FeedbackSensorSource) -> Self {
        self.conf.pin_mut().WithFeedbackSensorSource(
            ffi::FeedbackSensorSourceValue::new(c_int(source as i32)).within_unique_ptr(),
        );
        self
    }
}

impl Default for FeedbackConfigs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct MotorOutputConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::MotorOutputConfigs>,
}

impl MotorOutputConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::MotorOutputConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_inverted(mut self, inverted: Direction) -> Self {
        self.conf
            .pin_mut()
            .WithInverted(ffi::InvertedValue::new(c_int(inverted as i32)).within_unique_ptr());
        self
    }

    pub fn with_neutral_mode(mut self, mode: NeutralMode) -> Self {
        self.conf
            .pin_mut()
            .WithNeutralMode(ffi::NeutralModeValue::new(c_int(mode as i32)).within_unique_ptr());
        self
    }
}

impl Default for MotorOutputConfigs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct CurrentLimitsConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::CurrentLimitsConfigs>,
}

impl CurrentLimitsConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::CurrentLimitsConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_stator_current_limit(mut self, value: Amps) -> Self {
        ffi::talon::set_stator(self.conf.pin_mut(), value.value);
        self
    }

    pub fn with_stator_current_limit_enable(mut self, value: bool) -> Self {
        self.conf.pin_mut().WithStatorCurrentLimitEnable(value);
        self
    }

    pub fn with_supply_current_limit(mut self, value: Amps) -> Self {
        ffi::talon::set_supply(self.conf.pin_mut(), value.value);
        self
    }

    pub fn with_supply_current_limit_enable(mut self, value: bool) -> Self {
        self.conf.pin_mut().WithSupplyCurrentLimitEnable(value);
        self
    }

    pub fn with_supply_current_lower_limit(mut self, value: Amps) -> Self {
        ffi::talon::set_supply_lower(self.conf.pin_mut(), value.value);
        self
    }

    pub fn with_supply_current_lower_time(mut self, value: Amps) -> Self {
        ffi::talon::set_supply_lower_time(self.conf.pin_mut(), value.value);
        self
    }
}

impl Default for CurrentLimitsConfigs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct TorqueCurrentConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::TorqueCurrentConfigs>,
}

impl TorqueCurrentConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::TorqueCurrentConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_peak_forward_torque_current(mut self, value: Amps) -> Self {
        ffi::talon::set_peak_forward(self.conf.pin_mut(), value.value);
        self
    }

    pub fn with_peak_reverse_torque_current(mut self, value: Amps) -> Self {
        ffi::talon::set_peak_reverse(self.conf.pin_mut(), value.value);
        self
    }

    pub fn with_torque_neutral_deadband(mut self, value: Amps) -> Self {
        ffi::talon::set_neutral_deadband(self.conf.pin_mut(), value.value);
        self
    }
}

impl Default for TorqueCurrentConfigs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct CANCoderConfigurator<'a> {
    #[cfg(not(docsrs))]
    conf: Pin<&'a mut ffi::CANcoderConfigurator>,
    #[cfg(docsrs)]
    _phantom: PhantomData<&'a bool>,
}

impl<'a> CANCoderConfigurator<'a> {
    #[cfg(not(docsrs))]
    pub(crate) fn new(conf: Pin<&'a mut ffi::CANcoderConfigurator>) -> Self {
        Self { conf }
    }

    pub fn apply(&mut self, config: CANCoderConfiguration) -> StatusCode {
        StatusCode::new(self.conf.as_mut().Apply(&config.conf))
    }
}

pub struct CANCoderConfiguration {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::CANcoderConfiguration>,
}

impl CANCoderConfiguration {
    pub fn new() -> Self {
        Self {
            conf: ffi::CANcoderConfiguration::new().within_unique_ptr(),
        }
    }

    pub fn with_magnet_sensor(mut self, configs: MagnetSensorConfigs) -> Self {
        self.conf.pin_mut().WithMagnetSensor(configs.conf);
        self
    }
}

impl Default for CANCoderConfiguration {
    fn default() -> Self {
        Self::new()
    }
}

pub struct MagnetSensorConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::MagnetSensorConfigs>,
}

impl MagnetSensorConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::MagnetSensorConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_sensor_direction(mut self, direction: Direction) -> Self {
        self.conf.pin_mut().WithSensorDirection(
            ffi::SensorDirectionValue::new(c_int(direction as i32)).within_unique_ptr(),
        );
        self
    }

    pub fn with_magnet_offset(mut self, value: Angle) -> Self {
        ffi::cancoder::set_magnet_offset(self.conf.pin_mut(), value.get::<revolution>());
        self
    }

    pub fn with_discontinuity_point(mut self, value: Angle) -> Self {
        ffi::cancoder::set_discontinuity_point(self.conf.pin_mut(), value.get::<revolution>());
        self
    }
}

impl Default for MagnetSensorConfigs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct Pigeon2Configurator<'a> {
    #[cfg(not(docsrs))]
    conf: Pin<&'a mut ffi::Pigeon2Configurator>,
    #[cfg(docsrs)]
    _phantom: PhantomData<&'a bool>,
}

impl<'a> Pigeon2Configurator<'a> {
    #[cfg(not(docsrs))]
    pub(crate) fn new(conf: Pin<&'a mut ffi::Pigeon2Configurator>) -> Self {
        Self { conf }
    }

    pub fn apply(&mut self, config: Pigeon2Configuration) -> StatusCode {
        StatusCode::new(self.conf.as_mut().Apply(&config.conf))
    }
}

pub struct Pigeon2Configuration {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::Pigeon2Configuration>,
}

impl Pigeon2Configuration {
    pub fn new() -> Self {
        Self {
            conf: ffi::Pigeon2Configuration::new().within_unique_ptr(),
        }
    }

    pub fn with_mount_pose(mut self, configs: MountPoseConfigs) -> Self {
        self.conf.pin_mut().WithMountPose(configs.conf);
        self
    }

    pub fn with_gyro_trim(mut self, configs: GyroTrimConfigs) -> Self {
        self.conf.pin_mut().WithGyroTrim(configs.conf);
        self
    }
}

impl Default for Pigeon2Configuration {
    fn default() -> Self {
        Self::new()
    }
}

pub struct MountPoseConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::MountPoseConfigs>,
}

impl MountPoseConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::MountPoseConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_yaw(mut self, value: Angle) -> Self {
        ffi::pigeon2::mountpose::set_yaw(self.conf.pin_mut(), value.get::<degree>());
        self
    }

    pub fn with_pitch(mut self, value: Angle) -> Self {
        ffi::pigeon2::mountpose::set_pitch(self.conf.pin_mut(), value.get::<degree>());
        self
    }

    pub fn with_roll(mut self, value: Angle) -> Self {
        ffi::pigeon2::mountpose::set_roll(self.conf.pin_mut(), value.get::<degree>());
        self
    }
}

impl Default for MountPoseConfigs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct GyroTrimConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::GyroTrimConfigs>,
}

impl GyroTrimConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::GyroTrimConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_scalar_x(mut self, value: f64) -> Self {
        ffi::pigeon2::set_scalar_x(self.conf.pin_mut(), value);
        self
    }

    pub fn with_scalar_y(mut self, value: f64) -> Self {
        ffi::pigeon2::set_scalar_y(self.conf.pin_mut(), value);
        self
    }

    pub fn with_scalar_z(mut self, value: f64) -> Self {
        ffi::pigeon2::set_scalar_z(self.conf.pin_mut(), value);
        self
    }
}

impl Default for GyroTrimConfigs {
    fn default() -> Self {
        Self::new()
    }
}

pub struct ClosedLoopGeneralConfigs {
    #[cfg(not(docsrs))]
    conf: cxx::UniquePtr<ffi::ClosedLoopGeneralConfigs>,
}

impl ClosedLoopGeneralConfigs {
    pub fn new() -> Self {
        Self {
            conf: ffi::ClosedLoopGeneralConfigs::new().within_unique_ptr(),
        }
    }

    pub fn with_continuous_wrap(mut self, value: bool) -> Self {
        self.conf.pin_mut().WithContinuousWrap(value);
        self
    }

    pub fn with_differential_continuous_wrap(mut self, value: bool) -> Self {
        self.conf.pin_mut().WithDifferentialContinuousWrap(value);
        self
    }
}

impl Default for ClosedLoopGeneralConfigs {
    fn default() -> Self {
        Self::new()
    }
}
