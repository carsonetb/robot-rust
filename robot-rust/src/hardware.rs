//! Hardware support built-in to WPILib.

use std::pin::Pin;

use autocxx::WithinUniquePtr;

#[cfg(not(docsrs))]
use crate::ffi;
use crate::{
    math::control::{FFGains, PIDGains},
    units::*,
};

/// Reads the voltage on an anlog input channel.
pub struct AnalogInput {
    #[cfg(not(docsrs))]
    input: cxx::UniquePtr<ffi::AnalogInput>,
}

impl AnalogInput {
    /// Construct an analog input given the SmartIO channel to use.
    pub fn new(channel: i32) -> Self {
        Self {
            input: ffi::AnalogInput::new(autocxx::c_int(channel)).within_unique_ptr(),
        }
    }

    /// Get a scaled sample straight from this channel.
    ///
    /// The value is scaled to units of volts.
    pub fn voltage(&self) -> Voltage {
        self.input.GetVoltage().volts()
    }

    /// Get the channel number.
    pub fn channel(&self) -> i32 {
        self.input.GetChannel().0
    }
}

/// This type will read digital inputs and return the current value on the
/// channel. Other devices such as encoders, gear tooth sensors, etc. that are
/// implemented elsewhere will automatically allocate digital inputs and outputs
/// as required. This class is only for devices like switches etc. that aren't
/// implemented anywhere else.
pub struct DigitalInput {
    #[cfg(not(docsrs))]
    input: cxx::UniquePtr<ffi::DigitalInput>,
}

impl DigitalInput {
    /// Create a new digital input given a SmartIO channel.
    pub fn new(channel: i32) -> Self {
        Self {
            input: ffi::DigitalInput::new(autocxx::c_int(channel)).within_unique_ptr(),
        }
    }

    /// Get the value from a digital input channel.
    pub fn get(&self) -> bool {
        self.input.Get()
    }

    /// The GPIO channel number that this object represents.
    pub fn channel(&self) -> i32 {
        self.input.GetChannel().0
    }
}

/// Write values to the digital output channels. Other devices implemented
/// elsewhere will allocate channels automatically so for those devices it
/// shouldn't be done here.
pub struct DigitalOutput {
    #[cfg(not(docsrs))]
    output: cxx::UniquePtr<ffi::DigitalOutput>,
}

impl DigitalOutput {
    /// Create a new digital output given a SmartIO channel.
    pub fn new(channel: i32) -> Self {
        Self {
            output: ffi::DigitalOutput::new(autocxx::c_int(channel)).within_unique_ptr(),
        }
    }

    /// Set the value of a digital output.
    pub fn set(&mut self, value: bool) {
        self.output.pin_mut().Set(value);
    }

    /// Get the value from a digital output channel.
    pub fn get(&self) -> bool {
        self.output.Get()
    }

    /// The GPIO channel number that this object represents.
    pub fn channel(&self) -> i32 {
        self.output.GetChannel().0
    }
}

/// Class to read a duty cycle PWM input.
///
/// PWM input signals are specified with a frequency and a ratio of high to low
/// in that frequency. These can be attached to any SmartIO.
pub struct DutyCycle {
    #[cfg(not(docsrs))]
    input: cxx::UniquePtr<ffi::DutyCycle>,
}

impl DutyCycle {
    /// Create a new duty cycle input given a SmartIO channel.
    pub fn new(source: i32) -> Self {
        Self {
            input: ffi::DutyCycle::new(autocxx::c_int(source)).within_unique_ptr(),
        }
    }

    /// Gets the frequency of the duty cycle signal.
    pub fn frequency(&self) -> Frequency {
        ffi::duty_cycle_get_frequency(&self.input).hertz()
    }

    /// Get the output ratio of the duty cycle signal, from 0.0-1.0.
    pub fn output(&self) -> f64 {
        self.input.GetOutput()
    }

    /// Gets the raw high time of the duty cycle signal.
    pub fn high_time(&self) -> Time {
        ffi::duty_cycle_get_high_time(&self.input).seconds()
    }

    /// The channel of the source.
    pub fn source_channel(&self) -> i32 {
        self.input.GetSourceChannel().0
    }
}

/// Type for sending pulse-width modulation (PWM) signals.
pub struct PWM {
    #[cfg(not(docsrs))]
    pwm: cxx::UniquePtr<ffi::PWM>,
}

impl PWM {
    /// Allocate a PWM given a SmartIO channel number.
    ///
    /// Checks channel value range and allocates the appropritate chanenl.
    /// The allocation is only done to help users ensure that they don't double
    /// assign channels.
    pub fn new(channel: i32) -> Self {
        Self {
            pwm: ffi::PWM::new(autocxx::c_int(channel)).within_unique_ptr(),
        }
    }

    /// Set the PWM pulse time directly to the hardware.
    pub fn set_pulse_time(&mut self, time: Time) {
        ffi::pwm_set_pulse_time(self.pwm.pin_mut(), time.get::<microsecond>());
    }

    /// Get the PWM pulse time directly from the hardware.
    pub fn get_pulse_time(&self) -> Time {
        ffi::pwm_get_pulse_time(&self.pwm).microseconds()
    }

    /// Temporarily disables the PWM output. The next set call will re-enable
    /// the output.
    pub fn disable(&mut self) {
        self.pwm.pin_mut().SetDisabled();
    }

    /// Sets the PWM output period. Valid values are 5ms, 10ms, and 20ms, and
    /// the default is 20ms.
    pub fn set_output_period(&mut self, period: Time) {
        ffi::pwm_set_output_period(self.pwm.pin_mut(), period.get::<microsecond>());
    }

    /// Gets the channel this device is associated with.
    pub fn channel(&self) -> i32 {
        self.pwm.GetChannel().0
    }
}

/// This class controls a specific servo in positional/servo mode hooked up to
/// an [`ExpansionHub`].
pub struct ExpansionHubServo {
    #[cfg(not(docsrs))]
    servo: cxx::UniquePtr<ffi::ExpansionHubServo>,
}

impl ExpansionHubServo {
    /// Constructs a servo at the requested channel on a specific USB port.
    pub fn new(usb_id: i32, channel: i32) -> Self {
        Self {
            servo: ffi::ExpansionHubServo::new(autocxx::c_int(usb_id), autocxx::c_int(channel))
                .within_unique_ptr(),
        }
    }

    /// Sets the servo position, from 0.0 to 1.0.
    pub fn set_position(&mut self, value: f64) {
        self.servo.pin_mut().SetPosition(value);
    }

    /// Sets the servo angle, within the servo angle range. The default angle
    /// range is 0 to 180 degrees.
    pub fn set_angle(&mut self, angle: Angle) {
        ffi::expansionhub_servo_set_angle(self.servo.pin_mut(), angle.get::<degree>());
    }

    /// Sets the raw pulse width output on the servo.
    pub fn set_pulse_width(&mut self, pulse_width: Time) {
        ffi::expansionhub_servo_set_pulse_width(self.servo.pin_mut(), pulse_width.value);
    }

    /// Sets if the servo output is enabled or not. Defaults to false.
    pub fn set_enabled(&mut self, enabled: bool) {
        self.servo.pin_mut().SetEnabled(enabled);
    }

    /// Sets the frame period for the servo. Defaults to 20ms.
    pub fn set_frame_period(&mut self, frame_period: Time) {
        ffi::expansionhub_servo_set_frame_period(self.servo.pin_mut(), frame_period.value);
    }

    /// Gets if the underlying [`ExpansionHub`] is connected.
    pub fn is_hub_connected(&self) -> bool {
        self.servo.IsHubConnected()
    }

    /// Sets the angle range for the [`Self::set_angle`] function. By default,
    /// this is 0 to 180 degrees.
    pub fn set_angle_range(&mut self, min_angle: Angle, max_angle: Angle) {
        ffi::expansionhub_servo_set_angle_range(
            self.servo.pin_mut(),
            min_angle.get::<degree>(),
            max_angle.get::<degree>(),
        );
    }

    /// Sets the PWM range for the servo. By default, this is 600 to 2400
    /// microseconds.
    pub fn set_pwm_range(&mut self, min_pwm: Time, max_pwm: Time) {
        ffi::expansionhub_servo_set_pwm_range(self.servo.pin_mut(), min_pwm.value, max_pwm.value);
    }

    /// Sets whether the servo is reversed.
    ///
    /// This reverses both `set_position` and `set_angle`.
    pub fn set_reversed(&mut self, reversed: bool) {
        self.servo.pin_mut().SetReversed(reversed);
    }
}

/// This class controls a specific servo in continuous rotation mode hooked up
/// to an [`ExpansionHub`].
pub struct ExpansionHubCRServo {
    #[cfg(not(docsrs))]
    servo: cxx::UniquePtr<ffi::ExpansionHubCRServo>,
}

impl ExpansionHubCRServo {
    /// Constructs a servo at the requested channel on a specific USB port.
    pub fn new(usb_id: i32, channel: i32) -> Self {
        Self {
            servo: ffi::ExpansionHubCRServo::new(autocxx::c_int(usb_id), autocxx::c_int(channel))
                .within_unique_ptr(),
        }
    }

    /// Sets the servo throttle, from -1.0 to 1.0.
    pub fn set_throttle(&mut self, value: f64) {
        self.servo.pin_mut().SetThrottle(value);
    }

    /// Sets the raw pulse width output on the servo.
    pub fn set_pulse_width(&mut self, pulse_width: Time) {
        ffi::expansionhub_cr_servo_set_pulse_width(self.servo.pin_mut(), pulse_width.value);
    }

    /// Sets if the servo output is enabled or not. Defaults to false.
    pub fn set_enabled(&mut self, enabled: bool) {
        self.servo.pin_mut().SetEnabled(enabled);
    }

    /// Sets the frame period for the servo. Defaults to 20ms.
    pub fn set_frame_period(&mut self, frame_period: Time) {
        ffi::expansionhub_cr_servo_set_frame_period(self.servo.pin_mut(), frame_period.value);
    }

    /// Gets if the underlying [`ExpansionHub`] is connected.
    pub fn is_hub_connected(&self) -> bool {
        self.servo.IsHubConnected()
    }

    /// Sets the PWM range for the servo. By default, this is 600 to 2400
    /// microseconds.
    pub fn set_pwm_range(&mut self, min_pwm: Time, max_pwm: Time) {
        ffi::expansionhub_cr_servo_set_pwm_range(
            self.servo.pin_mut(),
            min_pwm.value,
            max_pwm.value,
        );
    }

    /// Sets whether the servo is reversed.
    ///
    /// This reverses `set_throttle`.
    pub fn set_reversed(&mut self, reversed: bool) {
        self.servo.pin_mut().SetReversed(reversed);
    }
}

/// The direction to follow a leader motor in when using the follow method.
pub enum MotorFollowDirection {
    /// Follow the leader motor in the same direction.
    Aligned = 0,
    /// Follow the leader motor in the opposite direction.
    Opposed = 1,
}

impl MotorFollowDirection {
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(self) -> ffi::ExpansionHubMotor_FollowDirection {
        ffi::ExpansionHubMotor_FollowDirection(self as i32)
    }
}

/// Neutral mode applied when the motor output is commanded to 0.
pub enum NeutralMode {
    /// Allow the motor to coast when output is zero.
    Coast = 0,
    /// Actively brake the motor when output is zero.
    Brake = 1,
}

impl NeutralMode {
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(self) -> ffi::ExpansionHubMotor_NeutralMode {
        ffi::ExpansionHubMotor_NeutralMode(self as i32)
    }

    #[cfg(feature = "ctre")]
    #[cfg(not(docsrs))]
    pub(crate) fn to_ctre_ffi(self) -> cxx::UniquePtr<ffi::ctre::NeutralModeValue> {
        ffi::ctre::NeutralModeValue::new(autocxx::c_int(self as i32)).within_unique_ptr()
    }
}

/// This type contains feedback and feedforward constants for an
/// [`ExpansionHubMotor`].
pub struct ExpansionHubVelocityConstants<'motor> {
    #[cfg(not(docsrs))]
    constants: Pin<&'motor mut ffi::ExpansionHubVelocityConstants>,
    #[cfg(docsrs)]
    constants: Pin<&'motor mut bool>,
}

impl<'motor> ExpansionHubVelocityConstants<'motor> {
    /// Sets the PID controller gain parameters.
    pub fn set_pid(&mut self, p: f64, i: f64, d: f64) -> &mut Self {
        self.constants.as_mut().SetPID(p, i, d);
        self
    }

    /// Sets the PID controller gain parameters.
    pub fn set_pid_gains(&mut self, gains: PIDGains) -> &mut Self {
        self.set_pid(gains.p, gains.i, gains.d);
        self
    }

    /// Sets the FF controller gain parameters.
    pub fn set_ff(&mut self, s: f64, v: f64, a: f64) -> &mut Self {
        self.constants.as_mut().SetFF(s, v, a);
        self
    }

    /// Sets the FF controller gain parameters.
    pub fn set_ff_gains(&mut self, gains: FFGains) -> &mut Self {
        self.set_ff(gains.s, gains.v, gains.a);
        self
    }
}

/// This type contains feedback and feedforward constants for an
/// [`ExpansionHubMotor`].
pub struct ExpansionHubPositionConstants<'motor> {
    #[cfg(not(docsrs))]
    constants: Pin<&'motor mut ffi::ExpansionHubPositionConstants>,
    #[cfg(docsrs)]
    constants: Pin<&'motor mut bool>,
}

impl<'motor> ExpansionHubPositionConstants<'motor> {
    /// Sets the PID controller gain parameters.
    pub fn set_pid(&mut self, p: f64, i: f64, d: f64) -> &mut Self {
        self.constants.as_mut().SetPID(p, i, d);
        self
    }

    /// Sets the PID controller gain parameters.
    pub fn set_pid_gains(&mut self, gains: PIDGains) -> &mut Self {
        self.set_pid(gains.p, gains.i, gains.d);
        self
    }

    /// Sets the feed forward gains to the specified value.
    pub fn set_s(&mut self, s: f64) -> &mut Self {
        self.constants.as_mut().SetS(s);
        self
    }

    /// Enabled continuous input.
    ///
    /// Rather than using the max and min input range as constraints, it
    /// considers them to be the same point and automatically calculates the
    /// shortest route to the setpoint.
    pub fn enable_continuous_input(&mut self, min_input: f64, max_input: f64) -> &mut Self {
        self.constants
            .as_mut()
            .EnableContinuousInput(min_input, max_input);
        self
    }

    /// Disables continuous input mode.
    pub fn disable_continuous_input(&mut self) -> &mut Self {
        self.constants.as_mut().DisableContinuousInput();
        self
    }
}

/// This type controls a specific motor and encoder hooked up to an
/// [`ExpansionHub`].
pub struct ExpansionHubMotor {
    #[cfg(not(docsrs))]
    motor: cxx::UniquePtr<ffi::ExpansionHubMotor>,
}

impl ExpansionHubMotor {
    /// Constructs a servo at the requested channel on a specific USB port.
    pub fn new(usb_id: i32, channel: i32) -> Self {
        Self {
            motor: ffi::ExpansionHubMotor::new(autocxx::c_int(usb_id), autocxx::c_int(channel))
                .within_unique_ptr(),
        }
    }

    /// Sets the throttle, from -1.0 to 1.0.
    pub fn set_throttle(&mut self, throttle: f64) {
        self.motor.pin_mut().SetThrottle(throttle);
    }

    /// Gets the last commanded throttle, before inversion. Initially this is
    /// zero, and it's reset to zero by `unfollow`. Commands in other
    /// control modes do not update this value.
    pub fn get_throttle(&self) -> f64 {
        self.motor.GetThrottle()
    }

    /// Sets the voltage to run the motor at. This value will be continuously
    /// scaled to match the input voltage.
    pub fn set_voltage(&mut self, voltage: Voltage) {
        ffi::expansionhub_motor_set_voltage(self.motor.pin_mut(), voltage.value);
    }

    /// Command the motor to drive to a specific position setpoint. This value
    /// will be scaled by `set_distance_per_count` and influenced by the PID
    /// constants.
    pub fn set_position_setpoint(&mut self, setpoint: f64) {
        self.motor.pin_mut().SetPositionSetpoint(setpoint);
    }

    /// Command the motor to drive to a specific velocity setpoint. This value
    /// will be scaled by `set_distance_per_count` and influenced by the PID
    /// constants.
    pub fn set_velocity_setpoint(&mut self, setpoint: f64) {
        self.motor.pin_mut().SetVelocitySetpoint(setpoint);
    }

    /// Sets if the motor output is enabled or not. Defaults to false.
    pub fn set_enabled(&mut self, enabled: bool) {
        self.motor.pin_mut().SetEnabled(enabled);
    }

    /// Sets if the motor should brake or coast when 0 is commanded. Defaults to
    /// [`NeutralMode::Brake`].
    pub fn set_neutral_mode(&mut self, mode: NeutralMode) {
        self.motor.pin_mut().SetNeutralMode(mode.to_ffi());
    }

    /// Gets the current being pulled by the motor.
    pub fn current(&self) -> Current {
        ffi::expansionhub_motor_get_current(&self.motor).amps()
    }

    /// Sets the distance per count of the encoder. Used to scale encoder
    /// readings.
    pub fn set_distance_per_count(&mut self, per_count: f64) {
        self.motor.pin_mut().SetDistancePerCount(per_count);
    }

    /// Gets the current velocity of the motor encoder. Scaled into units set in
    /// `set_distance_per_count`.
    pub fn encoder_velocity(&self) -> f64 {
        self.motor.GetEncoderVelocity()
    }

    /// Gets the current position of the motor encoder. Scaled into units set in
    /// `set_distance_per_count`.
    pub fn encoder_position(&self) -> f64 {
        self.motor.GetEncoderPosition()
    }

    /// Sets if the motor and encoder should be reversed.
    pub fn set_reversed(&mut self, reversed: bool) {
        self.motor.pin_mut().SetReversed(reversed);
    }

    /// Sets the inversion state of the motor and encoder.
    pub fn set_inverted(&mut self, inverted: bool) {
        self.motor.pin_mut().SetInverted(inverted);
    }

    /// Gets the inversion state of the motor and encoder.
    pub fn get_inverted(&self) -> bool {
        self.motor.GetInverted()
    }

    /// Reset the encoder count to 0.
    pub fn reset_encoder(&mut self) {
        self.motor.pin_mut().ResetEncoder();
    }

    /// Gets the PID constants object for velocity PID.
    pub fn velocity_constants(&'_ mut self) -> ExpansionHubVelocityConstants<'_> {
        ExpansionHubVelocityConstants {
            constants: self.motor.pin_mut().GetVelocityConstants(),
        }
    }

    /// Gets the PID constants object for position PID.
    pub fn position_constants(&'_ mut self) -> ExpansionHubPositionConstants<'_> {
        ExpansionHubPositionConstants {
            constants: self.motor.pin_mut().GetPositionConstants(),
        }
    }

    /// Gets if the underlying [`ExpansionHub`] is connected.
    pub fn is_hub_connected(&mut self) -> bool {
        self.motor.pin_mut().IsHubConnected()
    }

    /// Sets this motor to follow another motor on the same hub.
    ///
    /// This does not support following motors that are also followers.
    /// Additionally, the direction of both motors will be the same.
    pub fn follow(&mut self, leader: &ExpansionHubMotor, direction: MotorFollowDirection) {
        self.motor
            .pin_mut()
            .Follow(&leader.motor, direction.to_ffi());
    }

    /// Stops following the currently set leader motor.
    pub fn unfollow(&mut self) {
        self.motor.pin_mut().Unfollow();
    }
}

/// This type controls a REV ExpansionHub plugged in over USB to Systemcore.
pub struct ExpansionHub {
    #[cfg(not(docsrs))]
    hub: cxx::UniquePtr<ffi::ExpansionHub>,
}

impl ExpansionHub {
    /// Number of USB ports on the expansion hub.
    pub const NUM_USB_PORTS: u32 = 4;
    /// Number of servo ports on the expansion hub.
    pub const NUM_SERVO_PORTS: u32 = 6;
    /// Number of motor ports on the expansion hub.
    pub const NUM_MOTOR_PORTS: u32 = 4;

    /// Constructs a new ExpansionHub for a given USB ID.
    ///
    /// Multiple instances can be constructed, but will point to the same object
    /// with a reference count.
    pub fn new(usb_id: i32) -> Self {
        Self {
            hub: ffi::ExpansionHub::new(autocxx::c_int(usb_id)).within_unique_ptr(),
        }
    }

    /// Constructs a servo at the requested channel on this hub.
    ///
    /// Only a single instance of each servo per hub can be constructed at a
    /// time.
    pub fn make_servo(&mut self, channel: i32) -> ExpansionHubServo {
        ExpansionHubServo {
            servo: self
                .hub
                .pin_mut()
                .MakeServo(autocxx::c_int(channel))
                .within_unique_ptr(),
        }
    }

    /// Constructs a continuous rotation servo at the requested channel on this
    /// hub.
    ///
    /// Only a single instance of each servo per hub can be constructed at a
    /// time.
    pub fn make_cr_servo(&mut self, channel: i32) -> ExpansionHubCRServo {
        ExpansionHubCRServo {
            servo: self
                .hub
                .pin_mut()
                .MakeCRServo(autocxx::c_int(channel))
                .within_unique_ptr(),
        }
    }

    /// Constructs a motr at the requested channel on this hub.
    ///
    /// Only a single instance of each motor per hub can be constructed at a
    /// time.
    pub fn make_motor(&mut self, channel: i32) -> ExpansionHubMotor {
        ExpansionHubMotor {
            motor: self
                .hub
                .pin_mut()
                .MakeMotor(autocxx::c_int(channel))
                .within_unique_ptr(),
        }
    }

    /// Gets if the hub is currently connected over USB.
    pub fn is_hub_connected(&self) -> bool {
        self.hub.IsHubConnected()
    }

    /// Gets the USB ID of this hub.
    pub fn usb_id(&self) -> i32 {
        self.hub.GetUsbId().0
    }
}
