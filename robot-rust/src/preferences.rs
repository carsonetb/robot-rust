//! The preferences module provides a relatively simple way to save important
//! values to the Systemcore to access the next time the Systemcore is booted.
//!
//! These functions load and save from a file inside the Systemcore. The user
//! cannot access the file directly, but may modify values at specific fields
//! which will then be automatically periodically saved to the file by the
//! NetworkTable server.
//!
//! These functions are thread safe.
//!
//! This will also interact with NetworkTables by creating a table called
//! "Preferences" with all the key-value pairs.

use crate::docsrs_optional;
#[cfg(not(docsrs))]
use crate::ffi;

/// Returns a vector of all the keys.
pub fn get_keys() -> Vec<String> {
    #[cfg(not(docsrs))]
    {
        ffi::Preferences::GetKeys()
            .iter()
            .map(|s| s.to_string())
            .collect()
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Returns the value at the given key, if it exists.
pub fn get_string(key: &str) -> Option<String> {
    #[cfg(not(docsrs))]
    {
        if ffi::Preferences::ContainsKey(key) {
            Some(ffi::Preferences::GetString(key, "[NONE]").to_string())
        } else {
            None
        }
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Returns the value at the given key, if it exists.
pub fn get_i32(key: &str) -> Option<i32> {
    #[cfg(not(docsrs))]
    {
        if ffi::Preferences::ContainsKey(key) {
            Some(ffi::Preferences::GetInt(key, autocxx::c_int(i32::MAX)).0)
        } else {
            None
        }
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Returns the value at the given key, if it exists.
pub fn get_i64(key: &str) -> Option<i64> {
    #[cfg(not(docsrs))]
    {
        if ffi::Preferences::ContainsKey(key) {
            Some(ffi::Preferences::GetLong(key, i64::MAX))
        } else {
            None
        }
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Returns the value at the given key, if it exists.
pub fn get_f64(key: &str) -> Option<f64> {
    #[cfg(not(docsrs))]
    {
        if ffi::Preferences::ContainsKey(key) {
            Some(ffi::Preferences::GetDouble(key, f64::MAX))
        } else {
            None
        }
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Returns the value at the given key, if it exists.
pub fn get_f32(key: &str) -> Option<f32> {
    #[cfg(not(docsrs))]
    {
        if ffi::Preferences::ContainsKey(key) {
            Some(ffi::Preferences::GetFloat(key, f32::MAX))
        } else {
            None
        }
    }
    #[cfg(docsrs)]
    {
        unimplemented!("stub")
    }
}

/// Returns the value at the given key, if it exists.
pub fn get_bool(key: &str) -> Option<bool> {
    if ffi::Preferences::ContainsKey(key) {
        Some(ffi::Preferences::GetBoolean(key, false))
    } else {
        None
    }
}

macro_rules! setters {
    {
        $(
            pub fn ($set:ident, $init:ident)($value:ident: $value_ty:ty) = ($ffi_set:ident, $ffi_init:ident)($pass:expr);
        )*
    } => {
        $(
            /// Puts the given value into the preferences table.
            ///
            /// The key may not have any whitespace nor an equals sign.
            pub fn $set(key: &str, $value: $value_ty) {
                docsrs_optional! {{
                    ffi::Preferences::$ffi_set(key, $pass);
                }}
            }

            /// Puts the given value into the preferences table if it
            /// doesn't already exist.
            pub fn $init(key: &str, $value: $value_ty) {
                docsrs_optional! {{
                    ffi::Preferences::$ffi_init(key, $pass);
                }}
            }
        )*
    };
}

setters! {
    pub fn (set_string, init_string)(value: String) = (SetString, InitString)(value);
    pub fn (set_i32, init_i32)(value: i32) = (SetInt, InitInt)(autocxx::c_int(value));
    pub fn (set_i64, init_i64)(value: i64) = (SetLong, InitLong)(value);
    pub fn (set_f64, init_f64)(value: f64) = (SetDouble, InitDouble)(value);
    pub fn (set_f32, init_f32)(value: f32) = (SetFloat, InitFloat)(value);
    pub fn (set_bool, init_bool)(value: bool) = (SetBoolean, InitBoolean)(value);
}

/// Returns whether or not there is a key with the given name.
pub fn contains_key(key: &str) -> bool {
    docsrs_optional! {{
        ffi::Preferences::ContainsKey(key)
    }}
}

/// Remove a preference from storage.
pub fn remove(key: &str) {
    docsrs_optional! {{
        ffi::Preferences::Remove(key)
    }}
}

/// Remove all preferences.
pub fn remove_all() {
    docsrs_optional! {{
        ffi::Preferences::RemoveAll()
    }}
}
