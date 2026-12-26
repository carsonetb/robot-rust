//! Classes for motor controllers connected to the PWM ports on the RIO.

#[cfg(not(docsrs))]
use crate::ffi;
#[cfg(feature = "experimental")]
use crate::interface::MotorController;
use crate::{docsrs_optional, units::*};

/// Used to control motors over PWM.
pub struct PWMMotorController {
    #[cfg(not(docsrs))]
    motor: cxx::UniquePtr<ffi::PWMMotorController>,
}

#[allow(missing_docs)]
impl PWMMotorController {
    pub fn spark(channel: i32) -> Self {
        docsrs_optional! {{Self {
            motor: ffi::pwm::create_spark(autocxx::c_int(channel)),
        }}}
    }

    pub fn koors40(channel: i32) -> Self {
        docsrs_optional! {{Self {
            motor: ffi::pwm::create_koors40(autocxx::c_int(channel)),
        }}}
    }

    pub fn victor_spx(channel: i32) -> Self {
        docsrs_optional! {{Self {
            motor: ffi::pwm::create_victorspx(autocxx::c_int(channel)),
        }}}
    }

    pub fn venom(channel: i32) -> Self {
        docsrs_optional! {{Self {
            motor: ffi::pwm::create_venom(autocxx::c_int(channel)),
        }}}
    }

    pub fn talon_srx(channel: i32) -> Self {
        docsrs_optional! {{Self {
            motor: ffi::pwm::create_talonsrx(autocxx::c_int(channel)),
        }}}
    }

    pub fn talon_fx(channel: i32) -> Self {
        docsrs_optional! {{Self {
            motor: ffi::pwm::create_talonfx(autocxx::c_int(channel)),
        }}}
    }

    pub fn spark_max(channel: i32) -> Self {
        docsrs_optional! {{Self {
            motor: ffi::pwm::create_sparkmax(autocxx::c_int(channel)),
        }}}
    }

    pub fn spark_flex(channel: i32) -> Self {
        docsrs_optional! {{Self {
            motor: ffi::pwm::create_sparkflex(autocxx::c_int(channel)),
        }}}
    }

    /// Gets the voltage output of the motor controller, nominally between -12 V
    /// and 12 V.
    pub fn get_voltage(&self) -> Voltage {
        docsrs_optional! {{ffi::pwm::get_voltage(&self.motor).volts()}}
    }

    pub fn get_channel(&self) -> i32 {
        docsrs_optional! {{self.motor.GetChannel().0}}
    }

    /// Optionally eliminate the deadband from a motr controller.
    ///
    /// If true, set the motor curve on the motor controller to eliminate the
    /// deadband in the middle of the range. Otherwise, keep the full range
    /// without modifying any values.
    pub fn enable_deadband_elimination(&mut self, enabled: bool) {
        docsrs_optional! {{self.motor.pin_mut().EnableDeadbandElimination(enabled);}}
    }

    /// Make the given PWM controller follow the output of this one.
    pub fn add_follower(&mut self, follower: &mut PWMMotorController) {
        docsrs_optional! {{self.motor.pin_mut().AddFollower(follower.motor.pin_mut());}}
    }
}

#[cfg(feature = "experimental")]
impl MotorController for PWMMotorController {
    fn set(&mut self, value: f64) {
        docsrs_optional! {{self.motor.pin_mut().SetThrottle(value);}}
    }

    fn set_voltage(&mut self, voltage: Voltage) {
        docsrs_optional! {{ffi::pwm::set_voltage(self.motor.pin_mut(), voltage.value);}}
    }

    fn get(&mut self) -> f64 {
        docsrs_optional! {{self.motor.GetThrottle()}}
    }

    fn set_inverted(&mut self, inverted: bool) {
        docsrs_optional! {{self.motor.pin_mut().SetInverted(inverted);}}
    }

    fn get_inverted(&self) -> bool {
        docsrs_optional! {{self.motor.GetInverted()}}
    }
}
