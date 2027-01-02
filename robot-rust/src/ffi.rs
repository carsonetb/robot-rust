#![allow(non_upper_case_globals)]
#![allow(non_camel_case_types)]
#![allow(non_snake_case)]
#![allow(clippy::all)]
#![allow(unused)]
#![allow(clashing_extern_declarations)]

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
    #include "wpi/hal/UsageReporting.hpp"

    #include "wpi/driverstation/MatchState.hpp"
    #include "wpi/driverstation/MatchType.hpp"
    #include "wpi/driverstation/POVDirection.hpp"
    #include "wpi/driverstation/TouchpadFinger.hpp"
    #include "wpi/driverstation/GenericHID.hpp"
    #include "wpi/driverstation/Joystick.hpp"
    #include "wpi/driverstation/Gamepad.hpp"
    #include "wpi/driverstation/XboxController.hpp"
    #include "wpi/driverstation/DualSenseController.hpp"
    #include "wpi/driverstation/DriverStationDisplay.hpp"
    #include "wpi/driverstation/DSGamepadChooser.hpp"

    #include "wpi/hardware/discrete/AnalogInput.hpp"
    #include "wpi/hardware/discrete/DigitalInput.hpp"
    #include "wpi/hardware/discrete/DigitalOutput.hpp"
    #include "wpi/hardware/discrete/DutyCycle.hpp"
    #include "wpi/hardware/discrete/PWM.hpp"
    #include "wpi/hardware/expansionhub/ExpansionHub.hpp"
    #include "wpi/hardware/expansionhub/ExpansionHubCRServo.hpp"
    #include "wpi/hardware/expansionhub/ExpansionHubMotor.hpp"
    #include "wpi/hardware/expansionhub/ExpansionHubPositionConstants.hpp"
    #include "wpi/hardware/expansionhub/ExpansionHubServo.hpp"
    #include "wpi/hardware/expansionhub/ExpansionHubVelocityConstants.hpp"
    #include "pwm_helpers.hpp"
    #include "wpi/hardware/motor/PWMMotorController.hpp"
    #include "wpi/hardware/bus/CANPort.hpp"
    #include "wpi/hardware/bus/CAN.hpp"
    #include "wpi/hal/CANAPITypes.h"

    #include "wpi/preferences/Preferences.hpp"

    #include "wpi/sysid/SysIdRoutineLog.hpp"

    #include "wpi/fields/fields.hpp"
    #include "wpi/fields/Field.hpp"
    #include "wpi/fields/FieldImage.hpp"

    #include "helpers.hpp"

    safety!(unsafe)

    enum_style!(RustifiedEnum, "wpi::POVDirection")
    generate_pod!("wpi::TouchpadFinger")
    generate!("wpi::GenericHID")
    enum_style!(RustifiedEnum, "wpi::GenericHID_RumbleType")
    enum_style!(RustifiedEnum, "wpi::GenericHID_SupportedOutputs")
    enum_style!(RustifiedEnum, "wpi::GenericHID_HIDType")
    generate!("wpi::Joystick")
    generate!("wpi::Joystick_AxisType")
    generate!("wpi::Joystick_ButtonType")
    generate!("helpers::joystick_get_direction_radians")
    generate!("wpi::Gamepad")
    enum_style!(RustifiedEnum, "wpi::Gamepad_Axis")
    enum_style!(RustifiedEnum, "wpi::Gamepad_Button")
    generate!("wpi::XboxController")
    enum_style!(RustifiedEnum, "wpi::XboxController_Axis")
    enum_style!(RustifiedEnum, "wpi::XboxController_Button")
    generate!("wpi::DualSenseController")
    enum_style!(RustifiedEnum, "wpi::DualSenseController_Button")
    enum_style!(RustifiedEnum, "wpi::DualSenseController_Axis")

    generate!("wpi::MatchState")
    enum_style!(RustifiedEnum, "wpi::MatchType")
    generate!("helpers::match_state_get_match_time")
    generate!("helpers::match_state_get_game_data")
    generate!("wpi::DriverStationDisplay")
    generate!("wpi::DriverStationDisplay_Mode")
    // generate!("wpi::DSGamepadChooser")
    // block_constructors!("wpi::DSGamepadChooser")
    // block!("wpi::DSGamepadChooser::AddOptions")
    // block!("wpi::DSGamepadChooser::AddIntegerOptions")
    // block!("wpi::DSGamepadChooser::AddDoubleOptions")
    // generate!("helpers::gamepad_chooser_get_selected")
    // generate!("helpers::gamepad_chooser_add_options")
    // generate!("helpers::gamepad_chooser_add_integer_options")
    // generate!("helpers::gamepad_chooser_add_double_options")
    // generate!("wpi::DSGamepadChooser_GamepadSelectable")
    // generate!("helpers::gamepad_selectable_get_name")
    // generate!("helpers::gamepad_selectable_get_selected")

    generate!("wpi::AnalogInput")
    generate!("wpi::DigitalInput")
    generate!("wpi::DigitalOutput")
    generate!("wpi::DutyCycle")
    generate!("wpi::PWM")
    generate!("wpi::ExpansionHub")
    generate!("wpi::ExpansionHubServo")
    generate!("wpi::ExpansionHubCRServo")
    generate!("wpi::ExpansionHubMotor")
    generate!("wpi::ExpansionHubVelocityConstants")
    generate!("wpi::ExpansionHubPositionConstants")
    generate!("wpi::ExpansionHubMotor_FollowDirection")
    generate!("wpi::ExpansionHubMotor_NeutralMode")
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
    generate!("wpi::CANPort")
    generate!("wpi::CAN")
    generate!("HAL_CANMessage")
    generate!("HAL_CANReceiveMessage")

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

    generate!("HAL_ReportUsage")
    generate!("HAL_PublishCanVersion")
    generate!("HAL_PublishVersion")
    generate!("HAL_PublishWpilibVersion")

    generate!("wpi::Preferences")

    generate!("wpi::sysid::State")
    generate!("wpi::sysid::SysIdRoutineLog")
    generate!("wpi::sysid::SysIdRoutineLog_MotorLog")
    block_functions!("wpi::sysid::SysIdRoutineLog_MotorLog::value")

    generate!("wpi::fields::Field")
    generate!("wpi::fields::FieldImage")
    generate!("wpi::fields::FieldTag")
    generate!("wpi::fields::FieldId")
    generate!("wpi::fields::GetField")

    generate_ns!("helpers")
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
    HAL_CANMessage, HAL_CANReceiveMessage, HAL_GetJoystickAxes, HAL_JoystickAxes,
    HAL_JoystickButtons, HAL_JoystickPOVs, HAL_PublishCanVersion1, HAL_PublishVersion1,
    HAL_PublishWpilibVersion1, HAL_RefreshDSData, HAL_ReportUsage1,
};

pub use ffi::wpi::*;

pub use ffi::wpi::fields::*;

pub use ffi::helpers::*;

pub mod pwm {
    use super::ffi;

    pub use ffi::pwm::*;
}

pub mod sysid {
    use super::ffi;

    pub use ffi::wpi::sysid::*;
}
