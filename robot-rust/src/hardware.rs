//! Hardware support built-in to WPILib.

use autocxx::WithinUniquePtr;

#[cfg(not(docsrs))]
use crate::ffi;
use crate::units::*;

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
