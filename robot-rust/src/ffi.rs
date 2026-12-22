#![allow(non_upper_case_globals)]
#![allow(non_camel_case_types)]
#![allow(non_snake_case)]
#![allow(clippy::all)]
#![allow(unused)]

#[allow(warnings)]
#[allow(dead_code)]
#[allow(unused_variables)]
#[allow(non_snake_case)]
#[allow(non_camel_case_types)]
#[allow(non_upper_case_globals)]
#[allow(improper_ctypes)]
#[allow(clippy::all)]
pub mod bindings {
    include!(concat!(env!("OUT_DIR"), "/bindings.rs"));
}

#[cfg(feature = "ctre")]
pub mod ctre;
#[cfg(feature = "limelight")]
pub mod limelight;
#[cfg(feature = "rev")]
pub mod rev;

pub use bindings::*;

autocxx::include_cpp! {
    #include "wpi/hal/simulation/MockHooks.h"
    #include "wpi/hal/simulation/DriverStationData.h"
    #include "wpi/hal/DriverStation.h"

    #include "wpi/driverstation/Joystick.hpp"
    #include "wpi/driverstation/Gamepad.hpp"
    #include "wpi/driverstation/XboxController.hpp"

    #include "wpi/math/kinematics/ChassisVelocities.hpp"

    #include "pwm_helpers.hpp"
    #include "wpi/hardware/motor/PWMMotorController.hpp"

    #include "helpers.hpp"

    safety!(unsafe)

    generate!("wpi::Joystick")
    generate!("wpi::Joystick_AxisType")
    generate!("wpi::Joystick_ButtonType")
    generate!("helpers::joystick_get_direction_radians")
    generate!("wpi::Gamepad")
    generate!("wpi::Gamepad_Axis")
    generate!("wpi::Gamepad_Button")
    generate!("wpi::XboxController")
    generate!("wpi::XboxController_Axis")
    generate!("wpi::XboxController_Button")
    block!("wpi::EventLoop")

    generate!("wpi::math::ChassisVelocities")

    generate!("pwm::set_voltage")
    generate!("pwm::get_voltage")
    generate!("pwm::create_spark")
    generate!("pwm::create_koors40")
    generate!("pwm::create_victorspx")
    generate!("pwm::create_venom")
    generate!("pwm::create_talonsrx")
    generate!("pwm::create_talonfx")
    generate!("pwm::create_sparkmax")
    generate!("pwm::create_sparkflex")
    generate!("wpi::PWMMotorController")

    generate_pod!("HAL_JoystickAxes")
    generate_pod!("HAL_JoystickButtons")
    generate_pod!("HAL_JoystickPOVs")
    generate!("HALSIM_PauseTiming")
    generate!("HALSIM_StepTiming")
    generate!("HALSIM_SetJoystickAxes")
    generate!("HALSIM_SetJoystickButtons")
    generate!("HALSIM_SetJoystickPOVs")
    generate!("HALSIM_NotifyDriverStationNewData")
    generate!("HALSIM_SetDriverStationDsAttached")
    generate!("HAL_RefreshDSData")
    generate!("HAL_GetJoystickAxes")
    // block!("wpi::SendableRegistry")
}

pub mod sim {
    use super::ffi;

    pub use ffi::{
        HALSIM_NotifyDriverStationNewData, HALSIM_PauseTiming, HALSIM_SetDriverStationDsAttached,
        HALSIM_SetJoystickAxes, HALSIM_SetJoystickButtons, HALSIM_SetJoystickPOVs,
        HALSIM_StepTiming,
    };
}
pub use ffi::{
    HAL_GetJoystickAxes, HAL_JoystickAxes, HAL_JoystickButtons, HAL_JoystickPOVs, HAL_RefreshDSData,
};

pub use ffi::wpi::PWMMotorController;
pub use ffi::wpi::{
    Gamepad, Gamepad_Axis, Gamepad_Button, Joystick, Joystick_AxisType, Joystick_ButtonType,
    XboxController, XboxController_Axis, XboxController_Button,
};

pub use ffi::helpers::joystick_get_direction_radians;

pub mod pwm {
    use super::ffi;

    pub use ffi::pwm::*;
}
