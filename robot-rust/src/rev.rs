#![cfg(not(docsrs))]
#![allow(missing_docs)]

use autocxx::WithinUniquePtr;
use std::pin::Pin;

use crate::can::CANPort;
use crate::ffi::rev as ffi;
use crate::prelude::*;
use crate::rev::configs::SparkBaseConfig;

use enums::*;

pub mod configs;
pub mod enums;
pub mod prelude;

#[derive(Debug, Default, Clone, PartialEq, Eq, Hash)]
pub struct SparkFaults {
    pub other: bool,
    pub motor_type: bool,
    pub sensor: bool,
    pub can: bool,
    pub temperature: bool,
    pub gate_driver: bool,
    pub esc_eeprom: bool,
    pub firmware: bool,
}

impl SparkFaults {
    pub(crate) fn from_ffi(faults: ffi::SparkBase_Faults) -> Self {
        let mut out = Self::default();
        out.other = faults.other;
        out.motor_type = faults.motorType;
        out.sensor = faults.sensor;
        out.can = faults.can;
        out.temperature = faults.temperature;
        out.gate_driver = faults.gateDriver;
        out.esc_eeprom = faults.escEeprom;
        out.firmware = faults.firmware;
        out
    }
}

#[derive(Debug, Default, Clone, PartialEq, Eq, Hash)]
pub struct SparkWarnings {
    pub brownout: bool,
    pub overcurrent: bool,
    pub esc_eeprom: bool,
    pub ext_eeprom: bool,
    pub sensor: bool,
    pub stall: bool,
    pub has_reset: bool,
    pub other: bool,
}

impl SparkWarnings {
    pub(crate) fn from_ffi(warnings: ffi::SparkBase_Warnings) -> Self {
        let mut out = Self::default();
        out.brownout = warnings.brownout;
        out.overcurrent = warnings.overcurrent;
        out.esc_eeprom = warnings.escEeprom;
        out.ext_eeprom = warnings.extEeprom;
        out.sensor = warnings.sensor;
        out.stall = warnings.stall;
        out.has_reset = warnings.hasReset;
        out.other = warnings.other;
        out
    }
}

pub struct SparkMax {
    spark: cxx::UniquePtr<ffi::SparkMax>,
}

impl SparkMax {
    pub fn new(port: CANPort, id: i32, motor_type: MotorType) -> Self {
        Self {
            spark: ffi::SparkMax::new(port.to_rev_ffi(), autocxx::c_int(id), motor_type.to_ffi())
                .within_unique_ptr(),
        }
    }

    pub fn configure(
        &mut self,
        config: &mut impl SparkBaseConfig,
        reset: ResetMode,
        persist: PersistMode,
    ) -> REVLibError {
        REVLibError::from_ffi(self.spark.pin_mut().Configure(
            config.get_base_config_struct().conf,
            reset.to_ffi(),
            persist.to_ffi(),
        ))
    }

    pub fn get_alternate_encoder(&'_ mut self) -> SparkMaxAlternateEncoder<'_> {
        SparkMaxAlternateEncoder {
            enc: self.spark.pin_mut().GetAlternateEncoder(),
        }
    }

    pub fn get_absolute_encoder(&'_ mut self) -> SparkAbsoluteEncoder<'_> {
        SparkAbsoluteEncoder::new(self.spark.pin_mut().GetAbsoluteEncoder())
    }

    pub fn get_forward_limit_switch(&'_ mut self) -> SparkLimitSwitch<'_> {
        SparkLimitSwitch {
            enc: self.spark.pin_mut().GetForwardLimitSwitch(),
        }
    }

    pub fn get_reverse_limit_switch(&'_ mut self) -> SparkLimitSwitch<'_> {
        SparkLimitSwitch {
            enc: self.spark.pin_mut().GetReverseLimitSwitch(),
        }
    }

    pub fn get_analog_sensor(&'_ mut self) -> SparkAnalogSensor<'_> {
        SparkAnalogSensor {
            sensor: self.spark.pin_mut().GetAnalog(),
        }
    }

    pub fn get_closed_loop_controller(&'_ mut self) -> SparkClosedLoopController<'_> {
        SparkClosedLoopController::new(self.spark.pin_mut().GetClosedLoopController())
    }

    pub fn get_forward_soft_limit(&'_ mut self) -> SparkSoftLimit<'_> {
        SparkSoftLimit {
            lim: self.spark.pin_mut().GetForwardSoftLimit(),
        }
    }

    pub fn set_voltage(&mut self, voltage: Voltage) {
        ffi::set_voltage(self.spark.pin_mut(), voltage.get::<volt>());
    }

    pub fn stop_motor(&mut self) {
        self.spark.pin_mut().StopMotor();
    }

    pub fn throttle(&self) -> f64 {
        self.spark.GetThrottle()
    }

    pub fn applied_output(&self) -> f64 {
        ffi::get_applied_output(&self.spark)
    }

    pub fn bus_voltage(&self) -> Voltage {
        ffi::get_bus_voltage(&self.spark).volts()
    }

    pub fn output_voltage(&self) -> Voltage {
        self.bus_voltage() * self.applied_output()
    }

    pub fn output_current(&self) -> Current {
        ffi::get_applied_output(&self.spark).amps()
    }

    pub fn motor_temperature(&self) -> Temperature {
        ffi::get_motor_temperature(&self.spark).celsius()
    }

    pub fn set_throttle(&mut self, speed: f64) {
        self.spark.pin_mut().SetThrottle(speed);
    }

    pub fn get_reverse_soft_limit(&'_ mut self) -> SparkSoftLimit<'_> {
        SparkSoftLimit {
            lim: self.spark.pin_mut().GetReverseSoftLimit(),
        }
    }

    pub fn resume_follower_mode(&mut self) -> REVLibError {
        REVLibError::from_ffi(self.spark.pin_mut().ResumeFollowerMode())
    }

    pub fn pause_follower_mode(&mut self) -> REVLibError {
        REVLibError::from_ffi(self.spark.pin_mut().PauseFollowerMode())
    }

    pub fn is_follower(&self) -> bool {
        ffi::bool_signal_get(&self.spark.IsFollower())
    }

    pub fn has_active_fault(&self) -> bool {
        ffi::bool_signal_get(&self.spark.HasActiveFault())
    }

    pub fn has_sticky_fault(&self) -> bool {
        ffi::bool_signal_get(&self.spark.HasStickyFault())
    }

    pub fn has_active_warning(&self) -> bool {
        ffi::bool_signal_get(&self.spark.HasActiveWarning())
    }

    pub fn has_sticky_warning(&self) -> bool {
        ffi::bool_signal_get(&self.spark.HasStickyWarning())
    }

    pub fn faults(&self) -> SparkFaults {
        SparkFaults::from_ffi(ffi::faults_signal_get(&self.spark.GetFaults()))
    }

    pub fn sticky_faults(&self) -> SparkFaults {
        SparkFaults::from_ffi(ffi::faults_signal_get(&self.spark.GetStickyFaults()))
    }

    pub fn warnings(&self) -> SparkWarnings {
        SparkWarnings::from_ffi(ffi::warnings_signal_get(&self.spark.GetWarnings()))
    }

    pub fn sticky_warnings(&self) -> SparkWarnings {
        SparkWarnings::from_ffi(ffi::warnings_signal_get(&self.spark.GetStickyWarnings()))
    }

    pub fn clear_faults(&mut self) -> REVLibError {
        REVLibError::from_ffi(self.spark.pin_mut().ClearFaults())
    }

    pub fn set_can_timeout(&mut self, timeout: Time) -> REVLibError {
        REVLibError::from_ffi(
            self.spark
                .pin_mut()
                .SetCANTimeout(autocxx::c_int(timeout.get::<millisecond>() as i32)),
        )
    }

    pub fn last_error(&mut self) -> REVLibError {
        REVLibError::from_ffi(self.spark.pin_mut().GetLastError())
    }

    pub fn firmware_version(&mut self) -> u32 {
        self.spark.pin_mut().GetFirmwareVersion()
    }

    pub fn firmware_string(&mut self) -> String {
        self.spark.pin_mut().GetFirmwareString().to_string()
    }

    pub fn serial_number(&mut self) -> Vec<u8> {
        self.spark
            .pin_mut()
            .GetSerialNumber()
            .iter()
            .map(|i| *i)
            .collect()
    }

    pub fn can_port(&self) -> CANPort {
        CANPort::from_rev_ffi(self.spark.GetCanPort())
    }

    pub fn set_periodic_frame_timeout(&mut self, timeout: Time) {
        self.spark
            .pin_mut()
            .SetPeriodicFrameTimeout(autocxx::c_int(timeout.get::<millisecond>() as i32));
    }

    pub fn set_can_max_retries(&mut self, retries: i32) {
        self.spark
            .pin_mut()
            .SetCANMaxRetries(autocxx::c_int(retries));
    }

    pub fn set_control_frame_period(&mut self, period: Time) {
        self.spark
            .pin_mut()
            .SetControlFramePeriodMs(autocxx::c_int(period.get::<millisecond>() as i32));
    }
}

pub struct SparkRelativeEncoder<'spark> {
    enc: Pin<&'spark mut ffi::SparkRelativeEncoder>,
}

impl<'spark> SparkRelativeEncoder<'spark> {
    #[allow(unused)]
    pub(crate) fn new(enc: Pin<&'spark mut ffi::SparkRelativeEncoder>) -> Self {
        Self { enc }
    }

    pub fn get_position(&self) -> Angle {
        ffi::get_position(&self.enc).rotations()
    }

    pub fn get_velocity(&self) -> AngularVelocity {
        ffi::get_position(&self.enc).rotations_per_second()
    }

    pub fn set_position(&mut self, position: Angle) -> Result<(), REVLibError> {
        let _ = ffi::set_position(self.enc.as_mut(), position.get::<revolution>());
        Ok(())
    }
}

pub struct SparkAbsoluteEncoder<'spark> {
    enc: Pin<&'spark mut ffi::SparkAbsoluteEncoder>,
}

impl<'spark> SparkAbsoluteEncoder<'spark> {
    pub(crate) fn new(enc: Pin<&'spark mut ffi::SparkAbsoluteEncoder>) -> Self {
        Self { enc }
    }

    pub fn position(&self) -> Angle {
        ffi::absolute_get_position(&self.enc).rotations()
    }

    pub fn velocity(&self) -> AngularVelocity {
        ffi::absolute_get_velocity(&self.enc).rotations_per_second()
    }
}

pub struct SparkMaxAlternateEncoder<'spark> {
    enc: Pin<&'spark mut ffi::SparkMaxAlternateEncoder>,
}

impl<'spark> SparkMaxAlternateEncoder<'spark> {
    pub fn position(&self) -> Angle {
        ffi::double_signal_get(&self.enc.GetPosition()).rotations()
    }

    pub fn velocity(&self) -> AngularVelocity {
        ffi::double_signal_get(&self.enc.GetVelocity()).rpm()
    }
}

pub struct SparkLimitSwitch<'spark> {
    enc: Pin<&'spark mut ffi::SparkLimitSwitch>,
}

impl<'spark> SparkLimitSwitch<'spark> {
    pub fn get(&self) -> bool {
        ffi::bool_signal_get(&self.enc.Get())
    }
}

/// (undocumented)
pub struct SparkAnalogSensor<'spark> {
    sensor: Pin<&'spark mut ffi::SparkAnalogSensor>,
}

impl<'spark> SparkAnalogSensor<'spark> {
    /// Gets the voltage of the sensor.
    pub fn voltage(&self) -> Voltage {
        ffi::double_signal_get(&self.sensor.GetVoltage()).volts()
    }

    /// Gets the position of the sensor.
    pub fn position(&self) -> Voltage {
        ffi::double_signal_get(&self.sensor.GetPosition()).volts()
    }

    /// Gets the velocity of the sensor in volts per minute.
    pub fn velocity(&self) -> f64 {
        ffi::double_signal_get(&self.sensor.GetPosition())
    }
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum SetpointControl {
    DutyCycle(f64),
    Voltage(Voltage),
    Velocity(Velocity),
    Position(Angle),
    Current(Current),
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum ArbitraryFeedforward {
    Voltage(Voltage),
    PercentOut(f64),
}

pub struct SparkClosedLoopController<'spark> {
    setpoint: SetpointControl,
    slot: ClosedLoopSlot,
    cont: Pin<&'spark mut ffi::SparkClosedLoopController>,
}

impl<'spark> SparkClosedLoopController<'spark> {
    pub(crate) fn new(cont: Pin<&'spark mut ffi::SparkClosedLoopController>) -> Self {
        Self {
            setpoint: SetpointControl::DutyCycle(0.0),
            slot: ClosedLoopSlot::Slot0,
            cont,
        }
    }

    pub fn set_setpoint(
        &mut self,
        setpoint: SetpointControl,
        slot: ClosedLoopSlot,
        feedforward: ArbitraryFeedforward,
    ) -> REVLibError {
        self.setpoint = setpoint;
        self.slot = slot;
        let (setpoint, control) = match setpoint {
            SetpointControl::DutyCycle(q) => (q, ffi::SparkLowLevel_ControlType::kDutyCycle),
            SetpointControl::Voltage(q) => (q.value, ffi::SparkLowLevel_ControlType::kVoltage),
            SetpointControl::Velocity(q) => (q.value, ffi::SparkLowLevel_ControlType::kVelocity),
            SetpointControl::Position(q) => (q.value, ffi::SparkLowLevel_ControlType::kPosition),
            SetpointControl::Current(q) => (q.value, ffi::SparkLowLevel_ControlType::kCurrent),
        };
        let (feedforward, ff_units) = match feedforward {
            ArbitraryFeedforward::Voltage(q) => {
                (q.value, ffi::SparkClosedLoopController_ArbFFUnits::kVoltage)
            }
            ArbitraryFeedforward::PercentOut(q) => {
                (q, ffi::SparkClosedLoopController_ArbFFUnits::kPercentOut)
            }
        };
        REVLibError::from_ffi(self.cont.as_mut().SetSetpoint(
            setpoint,
            control,
            slot.to_ffi(),
            feedforward,
            ff_units,
        ))
    }

    pub fn set_i_accum(&mut self, i_accum: f64) -> REVLibError {
        REVLibError::from_ffi(self.cont.as_mut().SetIAccum(i_accum))
    }

    pub fn i_accum(&self) -> f64 {
        ffi::double_signal_get(&self.cont.GetIAccum())
    }

    pub fn setpoint(&self) -> SetpointControl {
        self.setpoint
    }

    pub fn is_at_setpoint(&self) -> bool {
        ffi::bool_signal_get(&self.cont.IsAtSetpoint())
    }

    pub fn selected_slot(&self) -> ClosedLoopSlot {
        self.slot
    }

    pub fn max_motion_setpoint_position(&self) -> f64 {
        ffi::double_signal_get(&self.cont.GetMAXMotionSetpointPosition())
    }

    pub fn max_motion_setpoint_velocity(&self) -> f64 {
        ffi::double_signal_get(&self.cont.GetMAXMotionSetpointVelocity())
    }
}

pub struct SparkSoftLimit<'spark> {
    lim: Pin<&'spark mut ffi::SparkSoftLimit>,
}

impl<'spark> SparkSoftLimit<'spark> {
    pub fn is_reached(&self) -> bool {
        self.lim.isReached()
    }
}
