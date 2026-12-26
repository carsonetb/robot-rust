//! Human interface devices.

use autocxx::WithinUniquePtr;
use bevy_ecs::schedule::SystemCondition;
use bevy_ecs::system::IntoSystem;

use crate::docsrs_optional;
#[cfg(not(docsrs))]
use crate::ffi;
use crate::prelude::*;

/// Represents a digital btuton on a Gamepad.
#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum GamepadButton {
    FaceDown,
    FaceRight,
    FaceLeft,
    FaceUp,
    Back,
    Guide,
    Start,
    LeftStick,
    RightStick,
    LeftBumper,
    RightBumper,
    DpadUp,
    DpadDown,
    DpadLeft,
    DpadRight,
    Misc1,
    RightPaddle1,
    LeftPaddle1,
    RightPaddle2,
    LeftPaddle2,
    Touchpad,
    Misc2,
    Misc3,
    Misc4,
    Misc5,
    Misc6,
}

impl GamepadButton {
    #[cfg(not(docsrs))]
    fn to_ffi(self) -> ffi::Gamepad_Button {
        match self {
            GamepadButton::FaceDown => ffi::Gamepad_Button::FACE_DOWN,
            GamepadButton::FaceRight => ffi::Gamepad_Button::FACE_RIGHT,
            GamepadButton::FaceLeft => ffi::Gamepad_Button::FACE_LEFT,
            GamepadButton::FaceUp => ffi::Gamepad_Button::FACE_UP,
            GamepadButton::Back => ffi::Gamepad_Button::BACK,
            GamepadButton::Guide => ffi::Gamepad_Button::GUIDE,
            GamepadButton::Start => ffi::Gamepad_Button::START,
            GamepadButton::LeftStick => ffi::Gamepad_Button::LEFT_STICK,
            GamepadButton::RightStick => ffi::Gamepad_Button::RIGHT_STICK,
            GamepadButton::LeftBumper => ffi::Gamepad_Button::LEFT_BUMPER,
            GamepadButton::RightBumper => ffi::Gamepad_Button::RIGHT_BUMPER,
            GamepadButton::DpadUp => ffi::Gamepad_Button::DPAD_UP,
            GamepadButton::DpadDown => ffi::Gamepad_Button::DPAD_DOWN,
            GamepadButton::DpadLeft => ffi::Gamepad_Button::DPAD_LEFT,
            GamepadButton::DpadRight => ffi::Gamepad_Button::DPAD_RIGHT,
            GamepadButton::Misc1 => ffi::Gamepad_Button::MISC_1,
            GamepadButton::RightPaddle1 => ffi::Gamepad_Button::RIGHT_PADDLE_1,
            GamepadButton::LeftPaddle1 => ffi::Gamepad_Button::LEFT_PADDLE_1,
            GamepadButton::RightPaddle2 => ffi::Gamepad_Button::RIGHT_PADDLE_2,
            GamepadButton::LeftPaddle2 => ffi::Gamepad_Button::LEFT_PADDLE_2,
            GamepadButton::Touchpad => ffi::Gamepad_Button::TOUCHPAD,
            GamepadButton::Misc2 => ffi::Gamepad_Button::MISC_2,
            GamepadButton::Misc3 => ffi::Gamepad_Button::MISC_3,
            GamepadButton::Misc4 => ffi::Gamepad_Button::MISC_4,
            GamepadButton::Misc5 => ffi::Gamepad_Button::MISC_5,
            GamepadButton::Misc6 => ffi::Gamepad_Button::MISC_6,
        }
    }
}

/// Represents an axis on a Gamepad.
#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum GamepadAxis {
    LeftX,
    LeftY,
    RightX,
    RightY,
    LeftTrigger,
    RightTrigger,
}

impl GamepadAxis {
    #[cfg(not(docsrs))]
    fn to_ffi(self) -> ffi::Gamepad_Axis {
        match self {
            GamepadAxis::LeftX => ffi::Gamepad_Axis::LEFT_X,
            GamepadAxis::LeftY => ffi::Gamepad_Axis::LEFT_Y,
            GamepadAxis::RightX => ffi::Gamepad_Axis::RIGHT_X,
            GamepadAxis::RightY => ffi::Gamepad_Axis::RIGHT_Y,
            GamepadAxis::LeftTrigger => ffi::Gamepad_Axis::LEFT_TRIGGER,
            GamepadAxis::RightTrigger => ffi::Gamepad_Axis::RIGHT_TRIGGER,
        }
    }
}

/// Handle input from Gamepad controllers connected to the Driver Station.
///
/// This class handles Gamepad input that comes from the Driver Station. Each
/// time a value is requested the most recent value is returned. There is a
/// single class instance for each controller and the mapping of ports to
/// hardware buttons depends on the code in the Driver Station.
///
/// Only first party controller from Generic are guaranteed to have the correct
/// mapping, and only through the official Driver Station. Thrid party
/// controllers are not guaranteed to have the same or correct amppings.
pub struct Gamepad {
    #[cfg(not(docsrs))]
    pub(crate) cont: cxx::UniquePtr<ffi::Gamepad>,
}

impl Gamepad {
    /// Construct an instance of a controller.
    ///
    /// The index is the USB port on the Driver Station.
    pub fn new(port: i32) -> Self {
        #[cfg(not(docsrs))]
        {
            Self {
                cont: ffi::Gamepad::new(autocxx::c_int(port)).within_unique_ptr(),
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Get the port number of the gamepad.
    pub fn port(&self) -> i32 {
        #[cfg(not(docsrs))]
        {
            self.cont.GetPort().0
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Get if the device is connected.
    pub fn connected(&self) -> bool {
        docsrs_optional! {{self.cont.IsConnected()}}
    }

    /// Set the deadband for a particular axis, which is clamped from [0, 1).
    pub fn set_axis_deadband(&mut self, axis: GamepadAxis, deadband: f64) {
        docsrs_optional! {{match axis {
            GamepadAxis::LeftX => self.cont.pin_mut().SetLeftXDeadband(deadband),
            GamepadAxis::LeftY => self.cont.pin_mut().SetLeftYDeadband(deadband),
            GamepadAxis::RightX => self.cont.pin_mut().SetRightXDeadband(deadband),
            GamepadAxis::RightY => self.cont.pin_mut().SetRightYDeadband(deadband),
            GamepadAxis::LeftTrigger => self.cont.pin_mut().SetLeftTriggerDeadband(deadband),
            GamepadAxis::RightTrigger => self.cont.pin_mut().SetRightTriggerDeadband(deadband),
        }}}
    }

    /// Is a button pressed?
    pub fn button(&self, button: GamepadButton) -> bool {
        #[cfg(not(docsrs))]
        {
            self.cont.GetButton(button.to_ffi())
        }

        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Was a button just pressed?
    pub fn button_pressed(&mut self, button: GamepadButton) -> bool {
        #[cfg(not(docsrs))]
        {
            self.cont.pin_mut().GetButtonPressed(button.to_ffi())
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Was a button just released?
    pub fn button_released(&mut self, button: GamepadButton) -> bool {
        #[cfg(not(docsrs))]
        {
            self.cont.pin_mut().GetButtonReleased(button.to_ffi())
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Trigger for a button, used for commands and systems.
    ///
    /// The trigger is true when the button is pressed.
    pub fn button_trigger(button: GamepadButton) -> impl SystemCondition<()> {
        #[cfg(not(docsrs))]
        {
            IntoSystem::into_system(move |cont: Resource<Self>| cont.button(button))
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Get the value of an axis on the gamepad, like a trigger, from -1.0-1.0.
    pub fn axis(&self, axis: GamepadAxis) -> f64 {
        #[cfg(not(docsrs))]
        {
            self.cont.GetAxis(axis.to_ffi())
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum XboxControllerButton {
    A,
    B,
    X,
    Y,
    View,
    Xbox,
    Menu,
    LeftStick,
    RightStick,
    LeftBumper,
    RightBumper,
    DpadUp,
    DpadDown,
    DpadLeft,
    DpadRight,
}

impl XboxControllerButton {
    #[cfg(not(docsrs))]
    fn to_ffi(self) -> ffi::XboxController_Button {
        match self {
            XboxControllerButton::A => ffi::XboxController_Button::A,
            XboxControllerButton::B => ffi::XboxController_Button::B,
            XboxControllerButton::X => ffi::XboxController_Button::X,
            XboxControllerButton::Y => ffi::XboxController_Button::Y,
            XboxControllerButton::View => ffi::XboxController_Button::VIEW,
            XboxControllerButton::Xbox => ffi::XboxController_Button::XBOX,
            XboxControllerButton::Menu => ffi::XboxController_Button::MENU,
            XboxControllerButton::LeftStick => ffi::XboxController_Button::LEFT_STICK,
            XboxControllerButton::RightStick => ffi::XboxController_Button::RIGHT_STICK,
            XboxControllerButton::LeftBumper => ffi::XboxController_Button::LEFT_BUMPER,
            XboxControllerButton::RightBumper => ffi::XboxController_Button::RIGHT_BUMPER,
            XboxControllerButton::DpadUp => ffi::XboxController_Button::DPAD_UP,
            XboxControllerButton::DpadDown => ffi::XboxController_Button::DPAD_DOWN,
            XboxControllerButton::DpadLeft => ffi::XboxController_Button::DPAD_LEFT,
            XboxControllerButton::DpadRight => ffi::XboxController_Button::DPAD_RIGHT,
        }
    }
}

#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum XboxControllerAxis {
    LeftX = 0,
    LeftY = 1,
    RightX = 2,
    RightY = 3,
    LeftTrigger = 4,
    RightTrigger = 5,
}

impl XboxControllerAxis {
    #[cfg(not(docsrs))]
    fn to_ffi(self) -> ffi::XboxController_Axis {
        match self {
            XboxControllerAxis::LeftX => ffi::XboxController_Axis::LEFT_X,
            XboxControllerAxis::LeftY => ffi::XboxController_Axis::LEFT_Y,
            XboxControllerAxis::RightX => ffi::XboxController_Axis::RIGHT_X,
            XboxControllerAxis::RightY => ffi::XboxController_Axis::RIGHT_Y,
            XboxControllerAxis::LeftTrigger => ffi::XboxController_Axis::LEFT_TRIGGER,
            XboxControllerAxis::RightTrigger => ffi::XboxController_Axis::RIGHT_TRIGGER,
        }
    }
}

/// An XBox controller connected to the driver station. `*_trigger` functions
/// can be used with systems if this is present as a resource.
///
/// Consider using the generic [`Gamepad`] interface if you want your controller
/// options to be more flexible.
pub struct XboxController {
    #[cfg(not(docsrs))]
    cont: cxx::UniquePtr<ffi::XboxController>,
}

impl XboxController {
    /// Construct an instance of a controller.
    ///
    /// The index is the USB port on the Driver Station.
    pub fn new(port: i32) -> Self {
        docsrs_optional! {{Self {
            cont: ffi::XboxController::new(autocxx::c_int(port)).within_unique_ptr(),
        }}}
    }

    /// Get the port number of the gamepad.
    pub fn port(&self) -> i32 {
        #[cfg(not(docsrs))]
        {
            self.cont.GetPort().0
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Get if the device is connected.
    pub fn connected(&self) -> bool {
        docsrs_optional! {{self.cont.IsConnected()}}
    }

    /// Set the deadband for a particular axis, which is clamped from [0, 1).
    pub fn set_axis_deadband(&mut self, axis: XboxControllerAxis, deadband: f64) {
        docsrs_optional! {{match axis {
            XboxControllerAxis::LeftX => self.cont.pin_mut().SetLeftXDeadband(deadband),
            XboxControllerAxis::LeftY => self.cont.pin_mut().SetLeftYDeadband(deadband),
            XboxControllerAxis::RightX => self.cont.pin_mut().SetRightXDeadband(deadband),
            XboxControllerAxis::RightY => self.cont.pin_mut().SetRightYDeadband(deadband),
            XboxControllerAxis::LeftTrigger => self.cont.pin_mut().SetLeftTriggerDeadband(deadband),
            XboxControllerAxis::RightTrigger => self.cont.pin_mut().SetRightTriggerDeadband(deadband),
        }}}
    }

    /// Is a button pressed?
    pub fn button(&self, button: XboxControllerButton) -> bool {
        docsrs_optional! {{self.cont.GetButton(button.to_ffi())}}
    }

    /// Was a button just pressed?
    pub fn button_pressed(&mut self, button: XboxControllerButton) -> bool {
        docsrs_optional! {{self.cont.pin_mut().GetButtonPressed(button.to_ffi())}}
    }

    /// Was a button just released?
    pub fn button_released(&mut self, button: XboxControllerButton) -> bool {
        docsrs_optional! {{self.cont.pin_mut().GetButtonReleased(button.to_ffi())}}
    }

    /// Trigger for a button, used for commands and systems.
    ///
    /// The trigger is true when the button is pressed.
    pub fn button_trigger(button: XboxControllerButton) -> impl SystemCondition<()> {
        docsrs_optional! {{IntoSystem::into_system(move |cont: Resource<Self>| cont.button(button))}}
    }

    /// Get the value of an axis on the gamepad, like a trigger, from -1.0-1.0.
    pub fn axis(&self, axis: XboxControllerAxis) -> f64 {
        docsrs_optional! {{self.cont.GetAxis(axis.to_ffi())}}
    }
}

#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum DualSenseControllerButton {
    Cross,
    Circle,
    Square,
    Triangle,
    Create,
    PS,
    Options,
    L3,
    R3,
    L1,
    R1,
    DpadUp,
    DpadDown,
    DpadLeft,
    DpadRight,
    Microphone,
    Touchpad,
}

impl DualSenseControllerButton {
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(self) -> ffi::DualSenseController_Button {
        match self {
            DualSenseControllerButton::Cross => ffi::DualSenseController_Button::CROSS,
            DualSenseControllerButton::Circle => ffi::DualSenseController_Button::CIRCLE,
            DualSenseControllerButton::Square => ffi::DualSenseController_Button::SQUARE,
            DualSenseControllerButton::Triangle => ffi::DualSenseController_Button::TRIANGLE,
            DualSenseControllerButton::Create => ffi::DualSenseController_Button::CREATE,
            DualSenseControllerButton::PS => ffi::DualSenseController_Button::PS,
            DualSenseControllerButton::Options => ffi::DualSenseController_Button::OPTIONS,
            DualSenseControllerButton::L3 => ffi::DualSenseController_Button::L3,
            DualSenseControllerButton::R3 => ffi::DualSenseController_Button::R3,
            DualSenseControllerButton::L1 => ffi::DualSenseController_Button::L1,
            DualSenseControllerButton::R1 => ffi::DualSenseController_Button::R1,
            DualSenseControllerButton::DpadUp => ffi::DualSenseController_Button::DPAD_UP,
            DualSenseControllerButton::DpadDown => ffi::DualSenseController_Button::DPAD_DOWN,
            DualSenseControllerButton::DpadLeft => ffi::DualSenseController_Button::DPAD_LEFT,
            DualSenseControllerButton::DpadRight => ffi::DualSenseController_Button::DPAD_RIGHT,
            DualSenseControllerButton::Microphone => ffi::DualSenseController_Button::MICROPHONE,
            DualSenseControllerButton::Touchpad => ffi::DualSenseController_Button::TOUCHPAD,
        }
    }
}

#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum DualSenseControllerAxis {
    LeftX,
    LeftY,
    RightX,
    RightY,
    L2,
    R2,
}

impl DualSenseControllerAxis {
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(self) -> ffi::DualSenseController_Axis {
        match self {
            DualSenseControllerAxis::LeftX => ffi::DualSenseController_Axis::LEFT_X,
            DualSenseControllerAxis::LeftY => ffi::DualSenseController_Axis::LEFT_Y,
            DualSenseControllerAxis::RightX => ffi::DualSenseController_Axis::RIGHT_X,
            DualSenseControllerAxis::RightY => ffi::DualSenseController_Axis::RIGHT_Y,
            DualSenseControllerAxis::L2 => ffi::DualSenseController_Axis::L2,
            DualSenseControllerAxis::R2 => ffi::DualSenseController_Axis::R2,
        }
    }
}

/// A DualSense controller connected to the driver station. `*_trigger`
/// functions can be used with systems if this is present as a resource.
///
/// Consider using the generic [`Gamepad`] interface if you want your controller
/// options to be more flexible.
pub struct DualSenseController {
    #[cfg(not(docsrs))]
    cont: cxx::UniquePtr<ffi::DualSenseController>,
}

impl DualSenseController {
    /// Construct an instance of a controller.
    ///
    /// The index is the USB port on the Driver Station.
    pub fn new(port: i32) -> Self {
        Self {
            #[cfg(not(docsrs))]
            cont: ffi::DualSenseController::new(autocxx::c_int(port)).within_unique_ptr(),
        }
    }

    /// Get the port number of the controller.
    pub fn port(&self) -> i32 {
        docsrs_optional! {{self.cont.GetPort().0}}
    }

    /// Get if the device is connected.
    pub fn connected(&self) -> bool {
        docsrs_optional! {{self.cont.IsConnected()}}
    }

    /// Set the deadband for a particular axis, which is clamped from [0, 1).
    pub fn set_axis_deadband(&mut self, axis: DualSenseControllerAxis, deadband: f64) {
        docsrs_optional! {{match axis {
            DualSenseControllerAxis::LeftX => self.cont.pin_mut().SetLeftXDeadband(deadband),
            DualSenseControllerAxis::LeftY => self.cont.pin_mut().SetLeftYDeadband(deadband),
            DualSenseControllerAxis::RightX => self.cont.pin_mut().SetRightXDeadband(deadband),
            DualSenseControllerAxis::RightY => self.cont.pin_mut().SetRightYDeadband(deadband),
            DualSenseControllerAxis::L2 => self.cont.pin_mut().SetL2Deadband(deadband),
            DualSenseControllerAxis::R2 => self.cont.pin_mut().SetR2Deadband(deadband),
        }}}
    }

    /// Get the value of an axis on the gamepad, like a trigger, from -1.0-1.0.
    pub fn axis(&self, axis: DualSenseControllerAxis) -> f64 {
        docsrs_optional! {{self.cont.GetAxis(axis.to_ffi())}}
    }

    /// Is a button pressed?
    pub fn button(&self, button: DualSenseControllerButton) -> bool {
        docsrs_optional! {{self.cont.GetButton(button.to_ffi())}}
    }

    /// Was a button just pressed?
    pub fn button_pressed(&mut self, button: DualSenseControllerButton) -> bool {
        docsrs_optional! {{self.cont.pin_mut().GetButtonPressed(button.to_ffi())}}
    }

    /// Was a button just released?
    pub fn button_released(&mut self, button: DualSenseControllerButton) -> bool {
        docsrs_optional! {{self.cont.pin_mut().GetButtonReleased(button.to_ffi())}}
    }

    /// Trigger for a button, used for commands and systems.
    ///
    /// The trigger is true when the button is pressed.
    pub fn button_trigger(button: DualSenseControllerButton) -> impl SystemCondition<()> {
        docsrs_optional! {{IntoSystem::into_system(move |cont: Resource<Self>| cont.button(button))}}
    }
}

/// Handle input from standard Joysticks connected to the Driver Station.
///
/// This class handles standard input that comes from the Driver Station. Each
/// time a value is requested the most recent value is returned. There is a
/// single class instance for each joystick and hte mapping of ports to hardware
/// buttons depends on the code in the Driver Station.
///
/// - Setting a channel associates an axis with a channel.
/// - Buttons follow the standard interface used in other controllers (button =
///   is it pressed, button_pressed = is it just pressed, button_released = is
///   it just released, etc).
pub struct Joystick {
    #[cfg(not(docsrs))]
    cont: cxx::UniquePtr<ffi::Joystick>,
}

#[allow(missing_docs)]
impl Joystick {
    pub fn set_x_channel(&mut self, channel: i32) {
        docsrs_optional! {{self.cont.pin_mut().SetXChannel(autocxx::c_int(channel));}}
    }

    pub fn set_y_channel(&mut self, channel: i32) {
        docsrs_optional! {{self.cont.pin_mut().SetYChannel(autocxx::c_int(channel));}}
    }

    pub fn set_z_channel(&mut self, channel: i32) {
        docsrs_optional! {{self.cont.pin_mut().SetZChannel(autocxx::c_int(channel));}}
    }

    pub fn set_twist_channel(&mut self, channel: i32) {
        docsrs_optional! {{self.cont.pin_mut().SetTwistChannel(autocxx::c_int(channel));}}
    }

    pub fn set_throttle_channel(&mut self, channel: i32) {
        docsrs_optional! {{self.cont
        .pin_mut()
        .SetThrottleChannel(autocxx::c_int(channel));}}
    }

    pub fn button(&self, button: i32) -> bool {
        docsrs_optional! {{self.cont.GetRawButton(autocxx::c_int(button))}}
    }

    pub fn button_pressed(&mut self, button: i32) -> bool {
        docsrs_optional! {{self.cont
        .pin_mut()
        .GetRawButtonPressed(autocxx::c_int(button))}}
    }

    pub fn button_released(&mut self, button: i32) -> bool {
        docsrs_optional! {{self.cont
        .pin_mut()
        .GetRawButtonReleased(autocxx::c_int(button))}}
    }

    pub fn button_trigger(button: i32) -> impl SystemCondition<()> {
        docsrs_optional! {{IntoSystem::into_system(move |cont: Resource<Self>| cont.button(button))}}
    }

    pub fn axis(&self, axis: i32) -> f64 {
        docsrs_optional! {{self.cont.GetRawAxis(autocxx::c_int(axis))}}
    }

    pub fn x(&self) -> f64 {
        docsrs_optional! {{self.cont.GetX()}}
    }

    pub fn y(&self) -> f64 {
        docsrs_optional! {{self.cont.GetY()}}
    }

    pub fn z(&self) -> f64 {
        docsrs_optional! {{self.cont.GetZ()}}
    }

    pub fn twist(&self) -> f64 {
        docsrs_optional! {{self.cont.GetTwist()}}
    }

    pub fn trigger(&self) -> bool {
        docsrs_optional! {{self.cont.GetTrigger()}}
    }

    pub fn trigger_pressed(&mut self) -> bool {
        docsrs_optional! {{self.cont.pin_mut().GetTriggerPressed()}}
    }

    pub fn trigger_released(&mut self) -> bool {
        docsrs_optional! {{self.cont.pin_mut().GetTriggerReleased()}}
    }

    pub fn trigger_trigger(cont: Resource<Self>) -> bool {
        docsrs_optional! {{cont.trigger()}}
    }

    pub fn top(&self) -> bool {
        docsrs_optional! {{self.cont.GetTop()}}
    }

    pub fn top_pressed(&mut self) -> bool {
        docsrs_optional! {{self.cont.pin_mut().GetTopPressed()}}
    }

    pub fn top_released(&mut self) -> bool {
        docsrs_optional! {{self.cont.pin_mut().GetTopReleased()}}
    }

    /// Get the magnitude of the vector formed by the joystick's current
    /// position relative to the origin.
    pub fn magnitude(&self) -> f64 {
        docsrs_optional! {{self.cont.GetMagnitude()}}
    }

    /// Get the angle of the vector formed by the joystick's current position
    /// relative.
    pub fn direction(&self) -> Angle {
        docsrs_optional! {{ffi::joystick_get_direction_radians(&self.cont).radians()}}
    }
}
