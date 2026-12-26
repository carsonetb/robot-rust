//! Driver station utility functions.
use std::backtrace::Backtrace;

#[cfg(not(docsrs))]
use crate::ffi;
#[cfg(not(docsrs))]
use crate::logging::str_to_wpi;
use crate::units::*;

/// Type of alert to be sent to the driver station in the `alert` function.
#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum AlertType {
    Warning,
    Error,
}

/// Refresh the DS control word.
pub fn refresh() -> bool {
    #[cfg(not(docsrs))]
    {
        ffi::HAL_RefreshDSData() != 0
    }
}

/// Send an error or warning to the driver station. If you want to print a
/// non-error message, you can just use `println`.
pub fn alert(typ: AlertType, message: &str) {
    #[cfg(not(docsrs))]
    {
        let details = str_to_wpi(message);
        let empty = str_to_wpi("");
        let stack = str_to_wpi(&Backtrace::force_capture().to_string());
        let is_error = match typ {
            AlertType::Warning => 0,
            AlertType::Error => 1,
        };

        unsafe {
            ffi::HAL_SendError(is_error, 1, &details, &empty, &stack, 1);
        }
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// The type of match that the robot is part of, sent by the FMS.
#[allow(missing_docs)]
#[derive(Debug, Clone, Default)]
pub enum MatchType {
    /// Probably not using an FMS, and instead connected directly to a driver
    /// station.
    #[default]
    None,
    Practice,
    Qualification,
    Elimination,
}

impl MatchType {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: ffi::MatchType) -> Self {
        match ffi {
            ffi::MatchType::NONE => MatchType::None,
            ffi::MatchType::PRACTICE => MatchType::Practice,
            ffi::MatchType::QUALIFICATION => MatchType::Qualification,
            ffi::MatchType::ELIMINATION => MatchType::Elimination,
        }
    }
}

/// Provides access to match state information from the Driver Station.
///
/// Don't mutate any values in here!
#[derive(Debug, Clone, Default)]
#[non_exhaustive]
pub struct MatchState {
    /// The approximate match time. The FMS does not send an official match
    /// time to the robots, but does send an approximate match time. The value
    /// will count down the time remaining in the current period (auto or
    /// teleop).
    ///
    /// This number onnly changes in full integer increments (seconds) and
    /// always counts down, both when connected to the real field and when
    /// the DS is in match mode.
    ///
    /// When the DS is in teleop or autonomous mode, this number is -1.0
    /// seconds.
    ///
    /// Simulation matches DS behavior without an FMS connected.
    ///
    /// ## Warning
    ///
    /// This is not an official time (so it cannot be used to dispute ref
    /// calls or guarantee that a function will trigger before the match ends)
    pub match_time: Time,
    /// The number of times the current match has been replayed from the FMS.
    pub replay_number: i32,
    /// The match number provided by the FMS.
    pub match_number: i32,
    /// The type of match being played provided by the FMS.
    pub match_type: MatchType,
    /// The name of the competition event provided by the FMS.
    pub event_name: String,
    /// The game specific message provided by the FMS.
    ///
    /// If the FMS is not connected, it is set from the game data setting on
    /// the DS.
    pub game_data: Option<String>,
}

impl MatchState {
    /// Get a match state from the driver staiton.
    pub fn get() -> Self {
        #[cfg(not(docsrs))]
        {
            let game_data = ffi::match_state_get_game_data();
            let game_data = if game_data.is_null() {
                None
            } else {
                Some(game_data.to_string())
            };
            Self {
                match_time: ffi::match_state_get_match_time().seconds(),
                replay_number: ffi::MatchState::GetReplayNumber().0,
                match_number: ffi::MatchState::GetMatchNumber().0,
                match_type: MatchType::from_ffi(ffi::MatchState::GetMatchType()),
                event_name: ffi::MatchState::GetEventName().to_string(),
                game_data,
            }
        }
        #[cfg(docsrs)]
        Self::default()
    }
}

/// Provides access to the Driver Station display.
///
/// Lines mode is the default display mode.
pub mod display {
    #[cfg(not(docsrs))]
    use super::ffi;

    /// Driver station display mode.
    #[non_exhaustive]
    #[derive(Debug, Default, Clone, Copy, PartialEq, Eq, Hash)]
    pub enum Mode {
        /// Display line mode. This is the default display mode.
        #[default]
        Line,
        /// Raw ANSI text mode.
        RawAnsi,
    }

    impl Mode {
        #[cfg(not(docsrs))]
        pub(crate) fn to_ffi(self) -> ffi::DriverStationDisplay_Mode {
            match self {
                Mode::Line => ffi::DriverStationDisplay_Mode::Line,
                Mode::RawAnsi => ffi::DriverStationDisplay_Mode::RawAnsi,
            }
        }
    }

    /// Sets the display mode.
    ///
    /// [`Mode::Line`] is the default display mode. Setting [`Mode::Line`]
    /// clears any pending display lines. Setting [`Mode::RawAnsi`] clears
    /// the display.
    pub fn set_mode(mode: Mode) {
        #[cfg(not(docsrs))]
        ffi::DriverStationDisplay::SetMode(mode.to_ffi());
    }

    /// Adds display data in line mode, keyed by an identifier that is not
    /// displayed.
    ///
    /// Repeated calls with the same key before [`update_lines`] replace the
    /// previous line. The key is used only to identify the line for
    /// replacement and is not displayed. Empty or whitespace-only keys
    /// always append a new line.
    pub fn add_keyed_line(key: &str, line: &str) {
        #[cfg(not(docsrs))]
        ffi::DriverStationDisplay::AddKeyedLine(key, line);
    }

    /// Adds display data in line mode.
    ///
    /// Repeated calls with the same caption before [`update_lines`] replace the
    /// previous line. The caption is displayed before the line contents,
    /// separated by " : ". Empty or whitespace-only captions always append a
    /// new line and are not displayed.
    pub fn add_data(caption: &str, line: &str) {
        #[cfg(not(docsrs))]
        ffi::DriverStationDisplay::AddData(caption, line);
    }

    /// Adds an uncaptioned display line in line mode.
    ///
    /// This is equivilant to calling [`add_keyed_line`] with an empty key,
    /// which always appends a new line.
    pub fn add_line(line: &str) {
        #[cfg(not(docsrs))]
        ffi::DriverStationDisplay::AddLine(line);
    }

    /// Updates the display with all pending lines and clears the pending lines.
    ///
    /// Updates are sent at most once every 230ms. If called before 230ms has
    /// elapsed since hte last update, the pending lines are cleared without
    /// sending.
    pub fn update_lines() {
        #[cfg(not(docsrs))]
        ffi::DriverStationDisplay::UpdateLines();
    }

    /// Writes ANSI text directly to the display in raw ANSI mode.
    ///
    /// This call is ignored unless the display is in raw ANSI mode.
    pub fn write_raw_ansi(data: &str) {
        #[cfg(not(docsrs))]
        ffi::DriverStationDisplay::WriteRawAnsi(data);
    }

    /// Clears the display in raw ANSI mode.
    ///
    /// This call is ignored unless the display is in raw ANSI mode.
    pub fn clear_raw() {
        #[cfg(not(docsrs))]
        ffi::DriverStationDisplay::ClearRaw();
    }
}

// pub struct GamepadSelectable {
//     pub name: String,
//     pub options: Vec<String>,
//     pub selected: String,
//     pub selected_index: i32,
// }
//
// impl GamepadSelectable {
//     pub(crate) fn new(select: Pin<&mut
// ffi::DSGamepadChooser_GamepadSelectable>) -> Self {         Self {
//             name: ffi::gamepad_selectable_get_name(&select).to_string(),
//             options: select.GetOptions().iter().map(|s|
// s.to_string()).collect(),             selected:
// ffi::gamepad_selectable_get_selected(&select).to_string(),
// selected_index: select.GetSelectedIndex().0,         }
//     }
//
//     pub(crate) fn new_ref(select: &ffi::DSGamepadChooser_GamepadSelectable)
// -> Self {         Self {
//             name: ffi::gamepad_selectable_get_name(&select).to_string(),
//             options: select.GetOptions().iter().map(|s|
// s.to_string()).collect(),             selected:
// ffi::gamepad_selectable_get_selected(&select).to_string(),
// selected_index: select.GetSelectedIndex().0,         }
//     }
// }
//
// pub struct GamepadChooser {
//     chooser: cxx::UniquePtr<ffi::DSGamepadChooser>,
//     gamepad: Option<Gamepad>,
// }
//
// impl GamepadChooser {
//     pub fn new(port: i32) -> Self {
//         Self {
//             chooser:
// ffi::DSGamepadChooser::new(autocxx::c_int(port)).within_unique_ptr(),
//             gamepad: None,
//         }
//     }
//
//     pub fn from_gamepad(mut gamepad: Gamepad) -> Self {
//         Self {
//             chooser:
// ffi::DSGamepadChooser::new1(gamepad.cont.pin_mut()).within_unique_ptr(),
//             gamepad: Some(gamepad),
//         }
//     }
//
//     pub fn add_options(&mut self, name: &str, options: Vec<String>) ->
// GamepadSelectable {         GamepadSelectable::new(
//             self.chooser
//                 .pin_mut()
//                 .AddOptions(name, vec_string_to_ffi(options)),
//         )
//     }
//
//     pub fn add_integer_options(
//         &mut self,
//         name: &str,
//         min: i32,
//         max: i32,
//         delta: i32,
//     ) -> GamepadSelectable {
//         GamepadSelectable::new(self.chooser.pin_mut().AddIntegerOptions(
//             name,
//             autocxx::c_int(min),
//             autocxx::c_int(max),
//             autocxx::c_int(delta),
//         ))
//     }
//
//     pub fn add_float_options(
//         &mut self,
//         name: &str,
//         min: f64,
//         max: f64,
//         delta: f64,
//     ) -> GamepadSelectable {
//         GamepadSelectable::new(
//             self.chooser
//                 .pin_mut()
//                 .AddDoubleOptions(name, min, max, delta),
//         )
//     }
//
//     pub fn update(&mut self) {
//         self.chooser.pin_mut().Update();
//     }
//
//     pub fn get_selected(&self, name: &str) -> String {
//         ffi::gamepad_chooser_get_selected(&self.chooser, name).to_string()
//     }
//
//     pub fn get_selected_integer(&self, name: &str) -> i32 {
//         self.chooser.GetSelectedInteger(name).0
//     }
//
//     pub fn get_selected_float(&self, name: &str) -> f64 {
//         self.chooser.GetSelectedDouble(name)
//     }
//
//     pub fn get_selected_index(&self, name: &str) -> i32 {
//         self.chooser.GetSelectedIndex(name).0
//     }
//
//     pub fn get_selectable_names(&self) -> Vec<String> {
//         self.chooser
//             .GetSelectableNames()
//             .iter()
//             .map(|s| s.to_string())
//             .collect()
//     }
//
//     pub fn get_selected_selectable(&self) -> Option<GamepadSelectable> {
//         unsafe { self.chooser.GetSelectedSelectable1().as_ref() }
//             .map(|s| GamepadSelectable::new_ref(s))
//     }
// }

// fn vec_string_to_ffi(vec: Vec<String>) ->
// cxx::UniquePtr<cxx::CxxVector<cxx::CxxString>> {     let mut out =
// cxx::CxxVector::new();     for s in vec {
//         cxx::let_cxx_string!(cxx_s = s);
//         ffi::push_string(out.pin_mut(), &cxx_s);
//     }
//     out
// }
