use std::pin::Pin;

use autocxx::WithinUniquePtr;
use autocxx::c_int;

use crate::ffi::rev as ffi;
use crate::prelude::*;

use super::enums::*;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum MotorPreset {
    RevNeo = 0,
    RevNeo2 = 1,
    RevNeo550 = 2,
    RevVortex = 3,
    CtreMinion = 4,
}

impl MotorPreset {
    pub(crate) fn to_ffi(self) -> ffi::MotorPreset {
        ffi::MotorPreset(self as i32)
    }
}

pub struct SparkBaseConfigStruct<'spark> {
    pub conf: Pin<&'spark mut ffi::SparkBaseConfig>,
}

pub trait SparkBaseConfig: Sized {
    fn apply_motor_preset(&mut self, preset: MotorPreset);
    fn apply_base_config(&mut self, config: &mut impl SparkBaseConfig) -> &mut Self;
    fn apply_encoder_config(&mut self, config: &mut EncoderConfig) -> &mut Self;
    fn apply_closed_loop_config(&mut self, config: &mut ClosedLoopConfig) -> &mut Self;
    fn apply_signals_config(&mut self, config: &mut SignalsConfig);
    fn apply_soft_limit_config(&mut self, config: &mut SoftLimitConfig);
    fn get_base_config_struct(&'_ mut self) -> SparkBaseConfigStruct<'_>;
    fn set_idle_mode(&mut self, mode: IdleMode) -> &mut Self;
    fn set_inverted(&mut self, inverted: bool) -> &mut Self;
    fn set_smart_current_limit(&mut self, stall_limit: i32) -> &mut Self;
    fn advance_communication(&mut self, by: Angle) -> &mut Self;
    fn set_open_loop_ramp_rate(&mut self, rate: Time) -> &mut Self;
    fn set_closed_loop_ramp_rate(&mut self, rate: Time) -> &mut Self;
    fn enable_voltage_compensation(&mut self, nominal: Voltage) -> &mut Self;
    fn disable_voltage_compensation(&mut self) -> &mut Self;
    fn follow(&mut self, leader: i32, inverted: bool) -> &mut Self;
    fn disable_follower_mode(&mut self) -> &mut Self;
}

pub struct SparkExtendedConfigStruct<'spark> {
    pub conf: Pin<&'spark mut ffi::SparkExtendedConfig>,
}

pub trait SparkExtendedConfig: SparkBaseConfig {
    fn apply_extended_config(&mut self, config: &mut impl SparkExtendedConfig) -> &mut Self;
    fn apply_absolute_encoder_config(&mut self, config: &mut AbsoluteEncoderConfig) -> &mut Self;
    fn apply_analog_sensor_config(&mut self, config: &mut AnalogSensorConfig) -> &mut Self;
    fn apply_limit_switch_config(&mut self, config: &mut LimitSwitchConfig) -> &mut Self;
    fn set_smart_current_limit(
        &mut self,
        stall_limit: Amps,
        free_limit: Amps,
        limit: AngularVelocity,
    ) -> &mut Self;
    fn get_extended_config_struct(&'_ mut self) -> SparkExtendedConfigStruct<'_>;
    fn set_secondary_current_limit(&mut self, limit: Amps, chop_cycles: i32) -> &mut Self;
}

pub struct SparkMaxConfig {
    conf: cxx::UniquePtr<ffi::SparkMaxConfig>,
}

impl SparkMaxConfig {
    pub fn new() -> Self {
        Self {
            conf: ffi::SparkMaxConfig::new().within_unique_ptr(),
        }
    }

    pub fn apply(&mut self, mut config: Self) -> &mut Self {
        ffi::spark_max_config_apply2(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    // pub fn apply_alternate_encoder_config(
    //     &mut self,
    //     mut config: AlternateEncoderConfig,
    // ) -> &mut Self {
    //     ffi::spark_max_config_apply3(self.conf.pin_mut(),
    // config.conf.pin_mut());     self
    // }
}

impl SparkBaseConfig for SparkMaxConfig {
    fn apply_motor_preset(&mut self, preset: MotorPreset) {
        ffi::spark_max_config_apply4(self.conf.pin_mut(), preset.to_ffi());
    }

    fn apply_base_config(&mut self, config: &mut impl SparkBaseConfig) -> &mut Self {
        ffi::spark_max_config_apply(self.conf.pin_mut(), config.get_base_config_struct().conf);
        self
    }

    fn apply_encoder_config(&mut self, config: &mut EncoderConfig) -> &mut Self {
        ffi::spark_max_config_apply5(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    fn apply_closed_loop_config(&mut self, config: &mut ClosedLoopConfig) -> &mut Self {
        ffi::spark_max_config_apply6(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    fn apply_signals_config(&mut self, config: &mut SignalsConfig) {
        ffi::spark_max_config_apply7(self.conf.pin_mut(), config.conf.pin_mut());
    }

    fn apply_soft_limit_config(&mut self, config: &mut SoftLimitConfig) {
        ffi::spark_max_config_apply8(self.conf.pin_mut(), config.conf.pin_mut());
    }

    fn get_base_config_struct(&'_ mut self) -> SparkBaseConfigStruct<'_> {
        SparkBaseConfigStruct {
            conf: ffi::spark_max_to_base(self.conf.pin_mut()),
        }
    }

    fn set_idle_mode(&mut self, mode: IdleMode) -> &mut Self {
        self.conf.pin_mut().SetIdleMode(mode.to_ffi());
        self
    }

    fn set_inverted(&mut self, inverted: bool) -> &mut Self {
        self.conf.pin_mut().Inverted(inverted);
        self
    }

    fn set_smart_current_limit(&mut self, stall_limit: i32) -> &mut Self {
        self.conf
            .pin_mut()
            .SmartCurrentLimit1(autocxx::c_int(stall_limit));
        self
    }

    fn advance_communication(&mut self, by: Angle) -> &mut Self {
        self.conf.pin_mut().AdvanceCommutation(by.get::<degree>());
        self
    }

    fn set_open_loop_ramp_rate(&mut self, rate: Time) -> &mut Self {
        self.conf.pin_mut().OpenLoopRampRate(rate.value);
        self
    }

    fn set_closed_loop_ramp_rate(&mut self, rate: Time) -> &mut Self {
        self.conf.pin_mut().ClosedLoopRampRate(rate.value);
        self
    }

    fn enable_voltage_compensation(&mut self, nominal: Voltage) -> &mut Self {
        self.conf.pin_mut().VoltageCompensation(nominal.value);
        self
    }

    fn disable_voltage_compensation(&mut self) -> &mut Self {
        self.conf.pin_mut().DisableVoltageCompensation();
        self
    }

    fn follow(&mut self, leader: i32, inverted: bool) -> &mut Self {
        self.conf.pin_mut().Follow(autocxx::c_int(leader), inverted);
        self
    }

    fn disable_follower_mode(&mut self) -> &mut Self {
        self.conf.pin_mut().DisableFollowerMode();
        self
    }
}

impl SparkExtendedConfig for SparkMaxConfig {
    fn apply_extended_config(&mut self, config: &mut impl SparkExtendedConfig) -> &mut Self {
        ffi::spark_max_config_apply1(
            self.conf.pin_mut(),
            config.get_extended_config_struct().conf,
        );
        self
    }

    fn apply_absolute_encoder_config(&mut self, config: &mut AbsoluteEncoderConfig) -> &mut Self {
        ffi::spark_max_config_apply9(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    fn apply_analog_sensor_config(&mut self, config: &mut AnalogSensorConfig) -> &mut Self {
        ffi::spark_max_config_apply10(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    fn apply_limit_switch_config(&mut self, config: &mut LimitSwitchConfig) -> &mut Self {
        ffi::spark_max_config_apply11(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    fn set_smart_current_limit(
        &mut self,
        stall_limit: Amps,
        free_limit: Amps,
        limit: AngularVelocity,
    ) -> &mut Self {
        self.conf.pin_mut().SmartCurrentLimit(
            autocxx::c_int(stall_limit.value as i32),
            autocxx::c_int(free_limit.value as i32),
            autocxx::c_int(limit.get::<rpm>() as i32),
        );
        self
    }

    fn get_extended_config_struct(&'_ mut self) -> SparkExtendedConfigStruct<'_> {
        SparkExtendedConfigStruct {
            conf: ffi::spark_max_to_extended(self.conf.pin_mut()),
        }
    }

    fn set_secondary_current_limit(&mut self, limit: Amps, chop_cycles: i32) -> &mut Self {
        self.conf
            .pin_mut()
            .SecondaryCurrentLimit(limit.value, autocxx::c_int(chop_cycles));
        self
    }
}

pub struct AbsoluteEncoderConfig {
    conf: cxx::UniquePtr<ffi::AbsoluteEncoderConfig>,
}

impl AbsoluteEncoderConfig {
    pub fn new() -> Self {
        Self {
            conf: ffi::AbsoluteEncoderConfig::new().within_unique_ptr(),
        }
    }

    pub fn throughbore() -> Self {
        Self::new()
            .with_start_pulse(1.0.microseconds())
            .with_end_pulse(1.0.microseconds())
    }

    pub fn throughbore_v2() -> Self {
        Self::new()
            .with_start_pulse(3.88443797.microseconds())
            .with_end_pulse(1.94221899.microseconds())
    }

    pub fn spline() -> Self {
        Self::new()
            .with_start_pulse(1.0.microseconds())
            .with_end_pulse(1.0.microseconds())
    }

    pub fn with_inverted(mut self, inverted: bool) -> Self {
        self.conf.pin_mut().Inverted(inverted);
        self
    }

    pub fn with_zero_offset(mut self, offset: f64) -> Self {
        self.conf.pin_mut().ZeroOffset(offset);
        self
    }

    pub fn with_average_depth(mut self, depth: i32) -> Self {
        self.conf.pin_mut().AverageDepth(c_int(depth));
        self
    }

    pub fn with_start_pulse(mut self, pulse: Time) -> Self {
        self.conf.pin_mut().StartPulseUs(pulse.get::<microsecond>());
        self
    }

    pub fn with_end_pulse(mut self, pulse: Time) -> Self {
        self.conf.pin_mut().EndPulseUs(pulse.get::<microsecond>());
        self
    }
}

impl Default for AbsoluteEncoderConfig {
    fn default() -> Self {
        Self::new()
    }
}

pub struct AnalogSensorConfig {
    conf: cxx::UniquePtr<ffi::AnalogSensorConfig>,
}

impl AnalogSensorConfig {
    pub fn new() -> Self {
        Self {
            conf: ffi::AnalogSensorConfig::new().within_unique_ptr(),
        }
    }

    pub fn with_inverted(mut self, inverted: bool) -> Self {
        self.conf.pin_mut().Inverted(inverted);
        self
    }
}

impl Default for AnalogSensorConfig {
    fn default() -> Self {
        Self::new()
    }
}

pub struct EncoderConfig {
    conf: cxx::UniquePtr<ffi::EncoderConfig>,
}

impl EncoderConfig {
    pub fn new() -> Self {
        Self {
            conf: ffi::EncoderConfig::new().within_unique_ptr(),
        }
    }

    pub fn throughbore_or_spline() -> Self {
        Self::new().with_counts_per_rev(8192)
    }

    pub fn with_counts_per_rev(mut self, cpr: i32) -> Self {
        self.conf.pin_mut().CountsPerRevolution(c_int(cpr));
        self
    }

    pub fn with_inverted(mut self, inverted: bool) -> Self {
        self.conf.pin_mut().Inverted(inverted);
        self
    }

    pub fn with_quadrature_average_depth(mut self, depth: i32) -> Self {
        self.conf.pin_mut().QuadratureAverageDepth(c_int(depth));
        self
    }

    pub fn with_quadrature_measurement_period(mut self, period_ms: i32) -> Self {
        self.conf
            .pin_mut()
            .QuadratureMeasurementPeriod(c_int(period_ms));
        self
    }
}

impl Default for EncoderConfig {
    fn default() -> Self {
        Self::new()
    }
}

pub struct ClosedLoopConfig {
    conf: cxx::UniquePtr<ffi::ClosedLoopConfig>,
}

impl ClosedLoopConfig {
    pub fn new() -> Self {
        Self {
            conf: ffi::ClosedLoopConfig::new().within_unique_ptr(),
        }
    }

    pub fn with_pid(mut self, pid: PIDGains, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().Pid(pid.p, pid.i, pid.d, slot.to_ffi());
        self
    }

    pub fn with_p(mut self, p: f64, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().P(p, slot.to_ffi());
        self
    }

    pub fn with_i(mut self, i: f64, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().I(i, slot.to_ffi());
        self
    }

    pub fn with_d(mut self, d: f64, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().D(d, slot.to_ffi());
        self
    }

    pub fn with_dfilter(mut self, filter: f64, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().DFilter(filter, slot.to_ffi());
        self
    }

    pub fn with_izone(mut self, zone: f64, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().IZone(zone, slot.to_ffi());
        self
    }

    pub fn with_i_max_accum(mut self, value: f64, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().IMaxAccum(value, slot.to_ffi());
        self
    }

    pub fn with_min_output(mut self, value: f64, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().MinOutput(value, slot.to_ffi());
        self
    }

    pub fn with_max_output(mut self, value: f64, slot: ClosedLoopSlot) -> Self {
        self.conf.pin_mut().MaxOutput(value, slot.to_ffi());
        self
    }

    pub fn with_allowed_error(mut self, value: f64, slot: ClosedLoopSlot) -> Self {
        self.conf
            .pin_mut()
            .AllowedClosedLoopError(value, slot.to_ffi());
        self
    }

    pub fn with_position_wrapping(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().PositionWrappingEnabled(enabled);
        self
    }

    pub fn with_position_wrapping_min(mut self, value: f64) -> Self {
        self.conf.pin_mut().PositionWrappingMinInput(value);
        self
    }

    pub fn with_position_wrapping_max(mut self, value: f64) -> Self {
        self.conf.pin_mut().PositionWrappingMaxInput(value);
        self
    }

    pub fn with_feedback_sensor(mut self, sensor: FeedbackSensor) -> Self {
        self.conf.pin_mut().SetFeedbackSensor(sensor.to_ffi());
        self
    }

    pub fn with_detached_feedback_sensor(mut self, sensor: FeedbackSensor, id: i32) -> Self {
        self.conf
            .pin_mut()
            .SetFeedbackSensor1(sensor.to_ffi(), c_int(id));
        self
    }
}

impl Default for ClosedLoopConfig {
    fn default() -> Self {
        Self::new()
    }
}

pub struct SignalsConfig {
    conf: cxx::UniquePtr<ffi::SignalsConfig>,
}

impl SignalsConfig {
    pub fn new() -> Self {
        Self {
            conf: ffi::SignalsConfig::new().within_unique_ptr(),
        }
    }

    pub fn apply(mut self, config: &mut SignalsConfig) -> Self {
        ffi::signals_config_apply(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    pub fn with_applied_output_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .AppliedOutputPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_bus_voltage_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .BusVoltagePeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_output_current_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .OutputCurrentPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_motor_temperature_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .MotorTemperaturePeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_limits_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .LimitsPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_faults_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .FaultsPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_faults_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().FaultsAlwaysOn(enabled);
        self
    }

    pub fn with_warnings_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .WarningsPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_warnings_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().WarningsAlwaysOn(enabled);
        self
    }

    pub fn with_primary_encoder_velocity_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .PrimaryEncoderVelocityPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_primary_encoder_velocity_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().PrimaryEncoderVelocityAlwaysOn(enabled);
        self
    }

    pub fn with_primary_encoder_position_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .PrimaryEncoderPositionPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_primary_encoder_position_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().PrimaryEncoderPositionAlwaysOn(enabled);
        self
    }

    pub fn with_analog_voltage_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .AnalogVoltagePeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_analog_voltage_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().AnalogVoltageAlwaysOn(enabled);
        self
    }

    pub fn with_analog_velocity_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .AnalogVelocityPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_analog_velocity_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().AnalogVelocityAlwaysOn(enabled);
        self
    }

    pub fn with_analog_position_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .AnalogPositionPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_analog_position_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().AnalogPositionAlwaysOn(enabled);
        self
    }

    pub fn with_external_or_alt_encoder_velocity_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .ExternalOrAltEncoderVelocity(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_external_or_alt_encoder_velocity_always_on(mut self, enabled: bool) -> Self {
        self.conf
            .pin_mut()
            .ExternalOrAltEncoderVelocityAlwaysOn(enabled);
        self
    }

    pub fn with_external_or_alt_encoder_position_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .ExternalOrAltEncoderPosition(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_external_or_alt_encoder_position_always_on(mut self, enabled: bool) -> Self {
        self.conf
            .pin_mut()
            .ExternalOrAltEncoderPositionAlwaysOn(enabled);
        self
    }

    pub fn with_absolute_encoder_velocity_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .AbsoluteEncoderVelocityPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_absolute_encoder_velocity_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().AbsoluteEncoderVelocityAlwaysOn(enabled);
        self
    }

    pub fn with_absolute_encoder_position_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .AbsoluteEncoderPositionPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_absolute_encoder_position_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().AbsoluteEncoderPositionAlwaysOn(enabled);
        self
    }

    pub fn with_unadjusted_duty_cycle_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .UnadjustedDutyCyclePeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_unadjusted_duty_cycle_always_on(mut self, enabled: bool) -> Self {
        self.conf
            .pin_mut()
            .UnadjustedDutyCyclePeriodAlwaysOn(enabled);
        self
    }

    pub fn with_duty_cycle_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .DutyCyclePeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_duty_cycle_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().DutyCyclePeriodAlwaysOn(enabled);
        self
    }

    pub fn with_i_accumulation_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .IAccumulationPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_i_accumulation_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().IAccumulationAlwaysOn(enabled);
        self
    }

    pub fn with_setpoint_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .SetpointPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_setpoint_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().SetpointAlwaysOn(enabled);
        self
    }

    pub fn with_is_at_setpoint_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .IsAtSetpointPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_is_at_setpoint_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().IsAtSetpointAlwaysOn(enabled);
        self
    }

    pub fn with_selected_slot_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .SelectedSlotPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_selected_slot_always_on(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().SelectedSlotAlwaysOn(enabled);
        self
    }

    pub fn with_max_motion_setpoint_position_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .MaxMotionSetpointPositionPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_max_motion_setpoint_position_always_on(mut self, enabled: bool) -> Self {
        self.conf
            .pin_mut()
            .MaxMotionSetpointPositionAlwaysOn(enabled);
        self
    }

    pub fn with_max_motion_setpoint_velocity_period(mut self, period: Time) -> Self {
        self.conf
            .pin_mut()
            .MaxMotionSetpointVelocityPeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
        self
    }

    pub fn with_max_motion_setpoint_velocity_always_on(mut self, enabled: bool) -> Self {
        self.conf
            .pin_mut()
            .MaxMotionSetpointVelocityAlwaysOn(enabled);
        self
    }
}

impl Default for SignalsConfig {
    fn default() -> Self {
        Self::new()
    }
}

pub struct SoftLimitConfig {
    conf: cxx::UniquePtr<ffi::SoftLimitConfig>,
}

impl SoftLimitConfig {
    pub fn new() -> Self {
        Self {
            conf: ffi::SoftLimitConfig::new().within_unique_ptr(),
        }
    }

    pub fn apply(mut self, config: &mut Self) -> Self {
        ffi::soft_limit_config_apply(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    pub fn with_forward_soft_limit(mut self, limit: f64) -> Self {
        self.conf.pin_mut().ForwardSoftLimit(limit);
        self
    }

    pub fn with_forward_soft_limit_enabled(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().ForwardSoftLimitEnabled(enabled);
        self
    }

    pub fn with_reverse_soft_limit(mut self, limit: f64) -> Self {
        self.conf.pin_mut().ReverseSoftLimit(limit);
        self
    }

    pub fn with_reverse_soft_limit_enabled(mut self, enabled: bool) -> Self {
        self.conf.pin_mut().ReverseSoftLimitEnabled(enabled);
        self
    }
}

impl Default for SoftLimitConfig {
    fn default() -> Self {
        Self::new()
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum LimitSwitchBehavior {
    KeepMovingMotor = 0,
    StopMovingMotor = 1,
    KeepMovingMotorAndSetPosition = 2,
    StopMovingMotorAndSetPosition = 3,
}

impl LimitSwitchBehavior {
    pub(crate) fn to_ffi(self) -> ffi::LimitSwitchConfig_Behavior {
        ffi::LimitSwitchConfig_Behavior(self as u32)
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum LimitSwitchType {
    NormallyOpen = 0,
    NormallyClosed = 1,
}

impl LimitSwitchType {
    pub(crate) fn to_ffi(self) -> ffi::LimitSwitchConfig_Type {
        ffi::LimitSwitchConfig_Type(self as u32)
    }
}

pub struct LimitSwitchConfig {
    conf: cxx::UniquePtr<ffi::LimitSwitchConfig>,
}

impl LimitSwitchConfig {
    pub fn new() -> Self {
        Self {
            conf: ffi::LimitSwitchConfig::new().within_unique_ptr(),
        }
    }

    pub fn apply(mut self, config: &mut Self) -> Self {
        ffi::limit_switch_config_apply(self.conf.pin_mut(), config.conf.pin_mut());
        self
    }

    pub fn with_set_spark_max_data_port_config(mut self) -> Self {
        self.conf.pin_mut().SetSparkMaxDataPortConfig();
        self
    }

    pub fn with_forward_limit_switch_trigger_behavior(
        mut self,
        behavior: LimitSwitchBehavior,
    ) -> Self {
        self.conf
            .pin_mut()
            .ForwardLimitSwitchTriggerBehavior(behavior.to_ffi());
        self
    }

    pub fn with_forward_limit_switch_type(mut self, switch_type: LimitSwitchType) -> Self {
        self.conf
            .pin_mut()
            .ForwardLimitSwitchType(switch_type.to_ffi());
        self
    }

    pub fn with_forward_limit_switch_position(mut self, position: f64) -> Self {
        self.conf.pin_mut().ForwardLimitSwitchPosition(position);
        self
    }

    pub fn with_reverse_limit_switch_trigger_behavior(
        mut self,
        behavior: LimitSwitchBehavior,
    ) -> Self {
        self.conf
            .pin_mut()
            .ReverseLimitSwitchTriggerBehavior(behavior.to_ffi());
        self
    }

    pub fn with_reverse_limit_switch_type(mut self, switch_type: LimitSwitchType) -> Self {
        self.conf
            .pin_mut()
            .ReverseLimitSwitchType(switch_type.to_ffi());
        self
    }

    pub fn with_reverse_limit_switch_position(mut self, position: f64) -> Self {
        self.conf.pin_mut().ReverseLimitSwitchPosition(position);
        self
    }

    pub fn with_limit_switch_position_sensor(mut self, sensor: FeedbackSensor) -> Self {
        self.conf
            .pin_mut()
            .LimitSwitchPositionSensor(sensor.to_ffi());
        self
    }
}

impl Default for LimitSwitchConfig {
    fn default() -> Self {
        Self::new()
    }
}
