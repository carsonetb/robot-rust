//! Human interface devices.

use std::borrow::Borrow;
use std::ops::Deref;

use autocxx::WithinUniquePtr;
use bevy_ecs::schedule::SystemCondition;
use bevy_ecs::system::IntoSystem;

use crate::docsrs_optional;
#[cfg(not(docsrs))]
use crate::ffi;
use crate::prelude::*;

/// Touchpad finger data from a joystick.
#[derive(Debug, Default, Clone, PartialEq)]
pub struct TouchpadFinger {
    /// Whether the finger is touching the touchpad.
    pub down: bool,
    /// The x position of the finger on the touchpad.
    pub x: f32,
    /// The y position of the finger on the touchpad.
    pub y: f32,
}

impl TouchpadFinger {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: ffi::TouchpadFinger) -> Self {
        Self {
            down: ffi.down,
            x: ffi.x,
            y: ffi.y,
        }
    }
}

/// A controller POV direction.
#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum POVDirection {
    Center,
    Up,
    UpRight,
    Right,
    DownRight,
    Down,
    DownLeft,
    Left,
    UpLeft,
}

impl POVDirection {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: ffi::POVDirection) -> Self {
        match ffi {
            ffi::POVDirection::CENTER => Self::Center,
            ffi::POVDirection::UP => Self::Up,
            ffi::POVDirection::UP_RIGHT => Self::UpRight,
            ffi::POVDirection::RIGHT => Self::Right,
            ffi::POVDirection::DOWN_RIGHT => Self::DownRight,
            ffi::POVDirection::DOWN => Self::Down,
            ffi::POVDirection::DOWN_LEFT => Self::DownLeft,
            ffi::POVDirection::LEFT => Self::Left,
            ffi::POVDirection::UP_LEFT => Self::UpLeft,
        }
    }

    /// Get sthe angle. The angle is clockwise from straight up, or None if the
    /// direction is [`POVDirection::Center`].
    pub fn angle(self) -> Option<Rotation2D> {
        match self {
            POVDirection::Center => None,
            POVDirection::Up => Some(Rotation2D::new(0.0.degrees())),
            POVDirection::UpRight => Some(Rotation2D::new(45.0.degrees())),
            POVDirection::Right => Some(Rotation2D::new(90.0.degrees())),
            POVDirection::DownRight => Some(Rotation2D::new(135.0.degrees())),
            POVDirection::Down => Some(Rotation2D::new(180.0.degrees())),
            POVDirection::DownLeft => Some(Rotation2D::new(225.0.degrees())),
            POVDirection::Left => Some(Rotation2D::new(270.0.degrees())),
            POVDirection::UpLeft => Some(Rotation2D::new(315.0.degrees())),
        }
    }
}

/// Represents a rumble output of the Joystick.
#[non_exhaustive]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum HIDRumbleType {
    /// Left rumble motor. On most controllers, this is the low-frequency
    /// motor.
    LeftRumble,
    /// Right rumble motor. On most controllers, this is the high-frequency
    /// motor.
    RightRumble,
    /// Left trigger rumble motor, on controllers that have one.
    LeftTriggerRumble,
    /// Right trigger rumble motor, on controllers that have one.
    RightTriggerRumble,
}

impl HIDRumbleType {
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(self) -> ffi::GenericHID_RumbleType {
        match self {
            Self::LeftRumble => ffi::GenericHID_RumbleType::LEFT_RUMBLE,
            Self::RightRumble => ffi::GenericHID_RumbleType::RIGHT_RUMBLE,
            Self::LeftTriggerRumble => ffi::GenericHID_RumbleType::LEFT_TRIGGER_RUMBLE,
            Self::RightTriggerRumble => ffi::GenericHID_RumbleType::RIGHT_TRIGGER_RUMBLE,
        }
    }
}

/// Represents the various outputs that an HID may support.
#[non_exhaustive]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum HIDSupportedOutputs {
    /// No outputs supported.
    None,
    /// Mono LED support.
    MonoLED,
    /// RGB LED support.
    RGBLED,
    /// Player LED support.
    PlayerLED,
    /// Rumble support.
    Rumble,
    /// Trigger rumble support.
    TriggerRumble,
}

impl HIDSupportedOutputs {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: ffi::GenericHID_SupportedOutputs) -> Self {
        match ffi {
            ffi::GenericHID_SupportedOutputs::NONE => Self::None,
            ffi::GenericHID_SupportedOutputs::MONO_LED => Self::MonoLED,
            ffi::GenericHID_SupportedOutputs::RGB_LED => Self::RGBLED,
            ffi::GenericHID_SupportedOutputs::PLAYER_LED => Self::PlayerLED,
            ffi::GenericHID_SupportedOutputs::RUMBLE => Self::Rumble,
            ffi::GenericHID_SupportedOutputs::TRIGGER_RUMBLE => Self::TriggerRumble,
        }
    }
}

/// USB HID interface type.
#[non_exhaustive]
#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum HIDType {
    Unknown,
    Standard,
    Xbox360,
    XboxOne,
    PS3,
    PS4,
    PS5,
    SwitchPro,
    SwitchJoyconLeft,
    SwitchJoyconRight,
    SwitchJoyconPair,
    Gamecube,
    Steam,
    /// Count of HID types.
    Count,
}

impl HIDType {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: ffi::GenericHID_HIDType) -> Self {
        match ffi {
            ffi::GenericHID_HIDType::UNKNOWN => Self::Unknown,
            ffi::GenericHID_HIDType::STANDARD => Self::Standard,
            ffi::GenericHID_HIDType::XBOX_360 => Self::Xbox360,
            ffi::GenericHID_HIDType::XBOX_ONE => Self::XboxOne,
            ffi::GenericHID_HIDType::PS3 => Self::PS3,
            ffi::GenericHID_HIDType::PS4 => Self::PS4,
            ffi::GenericHID_HIDType::PS5 => Self::PS5,
            ffi::GenericHID_HIDType::SWITCH_PRO => Self::SwitchPro,
            ffi::GenericHID_HIDType::SWITCH_JOYCON_LEFT => Self::SwitchJoyconLeft,
            ffi::GenericHID_HIDType::SWITCH_JOYCON_RIGHT => Self::SwitchJoyconRight,
            ffi::GenericHID_HIDType::SWITCH_JOYCON_PAIR => Self::SwitchJoyconPair,
            ffi::GenericHID_HIDType::GAMECUBE => Self::Gamecube,
            ffi::GenericHID_HIDType::STEAM => Self::Steam,
            ffi::GenericHID_HIDType::COUNT => Self::Count,
        }
    }
}

/// Handle input from standard HID devices connected to the Driver Station.
///
/// Each time a value is requested the most recent value is returned. There is a
/// single class instance for each device and the mapping of ports to hardware
/// buttons depends on the code in the Driver Station.
pub struct GenericHID {
    #[cfg(not(docsrs))]
    hid: cxx::UniquePtr<ffi::GenericHID>,
}

impl GenericHID {
    /// Get the button value (starting at button 1).
    ///
    /// The buttons are returned in a single 16 bit value with one bit
    /// representing the state of each button. The appropriate button is
    /// returned as a boolean value.
    ///
    /// This method returns true if the button is being held down at the time
    /// that this method is being called.
    pub fn raw_button(&self, button: i32) -> bool {
        docsrs_optional! {{
            self.hid.GetRawButton(autocxx::c_int(button))
        }}
    }

    /// Whether the button was pressed since the last check. Button indexes
    /// begin at 1.
    ///
    /// This method returns true if the button went from not pressed to held
    /// down since the last time this method was called. This is useful if
    /// you only want to call a function once when you press the button.
    pub fn raw_button_pressed(&mut self, button: i32) -> bool {
        docsrs_optional! {{
            self.hid.pin_mut().GetRawButtonPressed(autocxx::c_int(button))
        }}
    }

    /// Whether the button was released since the last check. Button indexes
    /// begin at 1.
    ///
    /// This method returns true if the button went from pressed to not pressed
    /// since the last time this method was called. This is useful if
    /// you only want to call a function once when you release the button.
    pub fn raw_button_released(&mut self, button: i32) -> bool {
        docsrs_optional! {{
            self.hid.pin_mut().GetRawButtonReleased(autocxx::c_int(button))
        }}
    }

    /// Constructs a trigger that is activated when the supplied button is
    /// pressed.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `GenericHID`,
    /// for example:
    ///
    /// ```rust
    /// #[derive(Deref, DerefMut)]
    /// struct Wrapper(GenericHID);
    ///
    /// // Then, constrain a system:
    /// system.run_if(GenericHID::raw_button_trigger::<Wrapper>(3))
    /// ```
    pub fn raw_button_trigger<T: Deref<Target = Self> + 'static>(
        button: i32,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.raw_button(button))
        }}
    }

    /// Get the value of the axis.
    pub fn raw_axis(&self, axis: i32) -> f64 {
        docsrs_optional! {{
            self.hid.GetRawAxis(autocxx::c_int(axis))
        }}
    }

    /// Constructs a trigger that is activated when the supplied axis is less
    /// than threshold.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `GenericHID`
    /// (see documentation for [`GenericHID::raw_button_trigger`] for
    /// examples).
    pub fn axis_less_than_trigger<T: Deref<Target = Self> + 'static>(
        axis: i32,
        threshold: f64,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.raw_axis(axis) < threshold)
        }}
    }

    /// Constructs a trigger that is activated when the supplied axis is greater
    /// than threshold.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `GenericHID`
    /// (see documentation for [`GenericHID::raw_button_trigger`] for
    /// examples).
    pub fn axis_greater_than_trigger<T: Deref<Target = Self> + 'static>(
        axis: i32,
        threshold: f64,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.raw_axis(axis) > threshold)
        }}
    }

    /// Get the angle of a POV on the HID.
    pub fn pov(&self, pov: i32) -> POVDirection {
        docsrs_optional! {{
            POVDirection::from_ffi(self.hid.GetPOV(autocxx::c_int(pov)))
        }}
    }

    /// Constructs a trigger that is activated when the supplied pov is
    /// pressed.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `GenericHID`,
    /// for example:
    ///
    /// ```rust
    /// #[derive(Deref, DerefMut)]
    /// struct Wrapper(GenericHID);
    ///
    /// // Then, constrain a system:
    /// system.run_if(GenericHID::pov_trigger::<Wrapper>(3, POVDirection::Right))
    /// ```
    pub fn pov_trigger<T: Deref<Target = Self> + 'static>(
        pov: i32,
        angle: POVDirection,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.pov(pov) == angle)
        }}
    }

    /// Get the maximum index that can be supplied to a function like
    /// [`GenericHID::raw_axis`].
    pub fn axes_maximum_index(&self) -> i32 {
        docsrs_optional! {{
            self.hid.GetAxesMaximumIndex().0
        }}
    }

    /// Get the number of axes for the HID.
    pub fn axes_available(&self) -> i32 {
        docsrs_optional! {{
            self.hid.GetAxesAvailable().0
        }}
    }

    /// Get the maximum index that can be supplied to a function like
    /// [`GenericHID::pov`].
    pub fn povs_maximum_index(&self) -> i32 {
        docsrs_optional! {{
            self.hid.GetPOVsMaximumIndex().0
        }}
    }

    /// Get the number of povs for the HID.
    pub fn povs_available(&self) -> i32 {
        docsrs_optional! {{
            self.hid.GetPOVsAvailable().0
        }}
    }

    /// Get the maximum index that can be supplied to a function like
    /// [`GenericHID::raw_button`].
    pub fn buttons_maximum_index(&self) -> i32 {
        docsrs_optional! {{
            self.hid.GetAxesMaximumIndex().0
        }}
    }

    /// Get the number of buttons for the HID.
    pub fn buttons_available(&self) -> i32 {
        docsrs_optional! {{
            self.hid.GetAxesAvailable().0
        }}
    }

    /// Get if the HID is connected.
    pub fn is_connected(&self) -> bool {
        docsrs_optional! {{
            self.hid.IsConnected()
        }}
    }

    /// Get the type of the HID.
    pub fn gamepad_type(&self) -> HIDType {
        docsrs_optional! {{
            HIDType::from_ffi(self.hid.GetGamepadType())
        }}
    }

    /// Get the supported outputs of the HID.
    pub fn supported_outputs(&self) -> HIDSupportedOutputs {
        docsrs_optional! {{
            HIDSupportedOutputs::from_ffi(self.hid.GetSupportedOutputs())
        }}
    }

    /// Get the name of the HID.
    pub fn name(&self) -> String {
        docsrs_optional! {{
            self.hid.GetName().to_string()
        }}
    }

    /// Get the port number of the HID.
    pub fn port(&self) -> i32 {
        docsrs_optional! {{
            self.hid.GetPort().0
        }}
    }

    /// Sets the LEDs on the controller. If only mono is supported, the system
    /// will use the highest value passed in.
    pub fn set_leds(&mut self, r: i32, g: i32, b: i32) {
        docsrs_optional! {{
            self.hid.pin_mut().SetLeds(autocxx::c_int(r), autocxx::c_int(g), autocxx::c_int(b));
        }}
    }

    /// Set the rumble output for the HID.
    ///
    /// The DS currently supports 4 rumble values: left rumble, right rumble,
    /// left trigger rumble, and right trigger rumble.
    pub fn set_rumble(&mut self, rumble_type: HIDRumbleType, value: f64) {
        docsrs_optional! {{
            self.hid.pin_mut().SetRumble(rumble_type.to_ffi(), value);
        }}
    }

    /// Set the raw rumble for the HID.
    ///
    /// The DS currently supports 4 rumble ovalues: left rumble, right rumble,
    /// left trigger rumble, and right trigger rumble.
    pub fn set_raw_rumble(&mut self, rumble_type: HIDRumbleType, value: i32) {
        docsrs_optional! {{
            self.hid.pin_mut().SetRawRumble(rumble_type.to_ffi(), autocxx::c_int(value));
        }}
    }

    /// Get the touchpad finger data.
    pub fn touchpad_finger(&self, touchpad: i32, finger: i32) -> TouchpadFinger {
        docsrs_optional! {{
            TouchpadFinger::from_ffi(self.hid.GetTouchpadFinger(autocxx::c_int(touchpad), autocxx::c_int(finger)))
        }}
    }
}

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

    /// Constructs a trigger that is activated when the supplied button is
    /// pressed.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `Gamepad`,
    /// for example:
    ///
    /// ```rust
    /// #[derive(Deref, DerefMut)]
    /// struct Wrapper(Gamepad);
    ///
    /// // Then, constrain a system:
    /// system.run_if(Gamepad::button_trigger::<Wrapper>(GamepadButton::DpadUp))
    /// ```
    pub fn button_trigger<T: Borrow<Self> + 'static>(
        button: GamepadButton,
    ) -> impl SystemCondition<()> + Clone {
        #[cfg(not(docsrs))]
        {
            IntoSystem::into_system(move |cont: Resource<T>| (*cont).borrow().button(button))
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

    /// Constructs a trigger that is activated when the supplied axis is less
    /// than threshold.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `Gamepad`
    /// (see documentation for [`Gamepad::button_trigger`] for
    /// examples).
    pub fn axis_less_than_trigger<T: Deref<Target = Self> + 'static>(
        axis: GamepadAxis,
        threshold: f64,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.axis(axis) < threshold)
        }}
    }

    /// Constructs a trigger that is activated when the supplied axis is greater
    /// than threshold.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `Gamepad`
    /// (see documentation for [`Gamepad::button_trigger`] for
    /// examples).
    pub fn axis_greater_than_trigger<T: Deref<Target = Self> + 'static>(
        axis: GamepadAxis,
        threshold: f64,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.axis(axis) > threshold)
        }}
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

    /// Constructs a trigger that is activated when the supplied button is
    /// pressed.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into
    /// `XboxController`, for example:
    ///
    /// ```rust
    /// #[derive(Deref, DerefMut)]
    /// struct Wrapper(XboxController);
    ///
    /// // Then, constrain a system:
    /// system.run_if(XboxController::button_trigger::<Wrapper>(
    ///     XboxControllerButton::A,
    /// ))
    /// ```
    pub fn button_trigger<T: Deref<Target = Self> + 'static>(
        button: XboxControllerButton,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.button(button))
        }}
    }

    /// Get the value of an axis on the gamepad, like a trigger, from -1.0-1.0.
    pub fn axis(&self, axis: XboxControllerAxis) -> f64 {
        docsrs_optional! {{self.cont.GetAxis(axis.to_ffi())}}
    }

    /// Constructs a trigger that is activated when the supplied axis is less
    /// than threshold.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into
    /// `XboxController` (see documentation for
    /// [`XboxController::button_trigger`] for examples).
    pub fn axis_less_than_trigger<T: Deref<Target = Self> + 'static>(
        axis: XboxControllerAxis,
        threshold: f64,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.axis(axis) < threshold)
        }}
    }

    /// Constructs a trigger that is activated when the supplied axis is greater
    /// than threshold.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into
    /// `XboxController` (see documentation for
    /// [`XboxController::button_trigger`] for examples).
    pub fn axis_greater_than_trigger<T: Deref<Target = Self> + 'static>(
        axis: XboxControllerAxis,
        threshold: f64,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.axis(axis) > threshold)
        }}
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

    /// Constructs a trigger that is activated when the supplied pov is
    /// pressed.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into
    /// `DualSenseController`, for example:
    ///
    /// ```rust
    /// #[derive(Deref, DerefMut)]
    /// struct Wrapper(DualSenseController);
    ///
    /// // Then, constrain a system:
    /// system.run_if(DualSenseController::pov_trigger::<Wrapper>(
    ///     3,
    ///     DualSenseControllerButton::Cross,
    /// ))
    /// ```
    pub fn button_trigger<T: Deref<Target = Self> + 'static>(
        button: DualSenseControllerButton,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.button(button))
        }}
    }

    /// Get the value of an axis on the gamepad, like a trigger, from -1.0-1.0.
    pub fn axis(&self, axis: DualSenseControllerAxis) -> f64 {
        docsrs_optional! {{self.cont.GetAxis(axis.to_ffi())}}
    }

    /// Constructs a trigger that is activated when the supplied axis is less
    /// than threshold.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into
    /// `DualSenseController` (see documentation for
    /// [`DualSenseController::button_trigger`] for examples).
    pub fn axis_less_than_trigger<T: Deref<Target = Self> + 'static>(
        axis: DualSenseControllerAxis,
        threshold: f64,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.axis(axis) < threshold)
        }}
    }

    /// Constructs a trigger that is activated when the supplied axis is greater
    /// than threshold.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into
    /// `DualSenseController` (see documentation for
    /// [`DualSenseController::button_trigger`] for examples).
    pub fn axis_greater_than_trigger<T: Deref<Target = Self> + 'static>(
        axis: DualSenseControllerAxis,
        threshold: f64,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.axis(axis) > threshold)
        }}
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

    pub fn button_trigger<T: Deref<Target = Self> + 'static>(
        button: i32,
    ) -> impl SystemCondition<()> {
        docsrs_optional! {{
            IntoSystem::into_system(move |cont: Resource<T>| cont.button(button))
        }}
    }

    pub fn raw_axis(&self, axis: i32) -> f64 {
        docsrs_optional! {{self.cont.GetRawAxis(autocxx::c_int(axis))}}
    }

    pub fn pov(&self, pov: i32) -> POVDirection {
        docsrs_optional! {{
            POVDirection::from_ffi(self.cont.GetPOV(autocxx::c_int(pov)))
        }}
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

    /// A trigger that is activated when the trigger is pressed.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `Joystick`,
    /// for example:
    ///
    /// ```rust
    /// #[derive(Deref, DerefMut)]
    /// struct Wrapper(Joystick);
    ///
    /// // Then, constrain a system:
    /// system.run_if(GenericHID::trigger_trigger::<Wrapper>) // Note no parenthases, this doesn't take any arguments.
    /// ```
    pub fn trigger_trigger<T: Deref<Target = Self> + 'static>(cont: Resource<T>) -> bool {
        docsrs_optional! {{
            cont.trigger()
        }}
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

    /// A trigger that is activated when the top button is pressed.
    ///
    /// The generic parameter `T` must be able to [`Deref`] into `Joystick`,
    /// for example:
    ///
    /// ```rust
    /// #[derive(Deref, DerefMut)]
    /// struct Wrapper(Joystick);
    ///
    /// // Then, constrain a system:
    /// system.run_if(GenericHID::top_trigger::<Wrapper>) // Note no parenthases, this doesn't take any arguments.
    /// ```
    pub fn top_trigger<T: Deref<Target = Self> + 'static>(cont: Resource<T>) -> bool {
        docsrs_optional! {{
            cont.top()
        }}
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
