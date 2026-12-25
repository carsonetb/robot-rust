//! Provides tools for logging to both the roboRIO `.wpilog` file as well as to
//! NetworkTables. The logger can be paired with tools like [AdvantageScope](https://docs.advantagescope.org/).
//!
//! See documentation for [`Logger`]. All basic types and units
//! are loggable, and all types that are made up of only those types can be made
//! loggable with [`AutoLog`].

pub use loggable::Loggable;
pub use logger::Logger;

#[cfg(not(docsrs))]
use crate::ffi;

pub mod loggable;
pub mod logger;
pub(crate) mod nt;
pub mod packed;

/// Trait for types that are structs of multiple [`Loggable`] types.
///
/// You can automatically implement this using the derive macro of the same
/// name.
pub trait AutoLog {
    /// Append this value to the logger at the path. Subpaths may be used.
    fn append_to(self, logger: &mut Logger, path: &str);
}

impl<T: Loggable> AutoLog for T {
    fn append_to(self, logger: &mut Logger, path: &str) {
        logger.append_value(path, self);
    }
}

#[cfg(not(docsrs))]
pub(super) fn str_to_wpi(s: &str) -> ffi::WPI_String {
    ffi::WPI_String {
        str_: s.as_ptr() as *const std::ffi::c_char,
        len: s.len(),
    }
}

#[allow(unused)]
#[cfg(not(docsrs))]
pub(super) fn wpi_to_str(s: &ffi::WPI_String) -> String {
    unsafe {
        let bytes = std::slice::from_raw_parts(s.str_, s.len);
        let bytes = bytes.iter().map(|&b| b as u8).collect::<Vec<_>>();
        str::from_utf8_unchecked(&bytes).to_owned()
    }
}

/// Return a value representing the current time in microseconds.
/// The epoch is not defined.
///
/// ## Example
///
/// ```
/// use robot_rust::prelude::*;
///
/// let time = (now() as f64).microseconds();
/// ```
///
/// ## Bound code
///
/// Code is bound to `WPI_Now` in `wpi/timestamp.h`.
pub fn now() -> i64 {
    now_nanoseconds() / 1000
}

pub fn now_nanoseconds() -> i64 {
    #[cfg(not(docsrs))]
    {
        unsafe { ffi::WPI_Now() as i64 }
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}
