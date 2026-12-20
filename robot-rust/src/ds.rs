//! Driver station utility functions.
use std::backtrace::Backtrace;

use crate::{ffi, logging::str_to_wpi};

/// Type of alert to be sent to the driver station in the `alert` function.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum AlertType {
    Warning,
    Error,
}

/// Refresh the DS control word.
pub fn refresh() -> bool {
    ffi::HAL_RefreshDSData() != 0
}

/// Send an error or warning to the driver station. If you want to print a
/// non-error message, you can just use `println`.
pub fn alert(typ: AlertType, message: &str) {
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
