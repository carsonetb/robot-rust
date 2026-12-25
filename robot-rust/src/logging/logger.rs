//! Contains the logger which is a high-level wrapper for logging
//! to NetworkTables and the log file.

use std::collections::{HashMap, HashSet};

#[cfg(not(docsrs))]
use crate::ffi;
use crate::logging::now;
use crate::logging::nt::*;
use crate::logging::packed::PackedStruct;
#[cfg(not(docsrs))]
use crate::logging::str_to_wpi;
use crate::prelude::*;

/// A logging system that logs to the log file and to (optionally)
/// NetworkTables.
pub struct Logger {
    #[cfg(not(docsrs))]
    datalog: *mut ffi::WPI_DataLog,
    nt: NetworkTablesInstance,
    // TODO: Looking up in hashmap is inefficient
    entries: HashMap<String, i32>,
    nt_publishers: HashMap<String, NetworkTablesPublisher>,
    published_schemas: HashSet<&'static str>,
    networktables: bool,
}

impl Logger {
    /// Create a new logger that logs to `filename`. If `networktables` is true,
    /// the logger will publish values to NetworkTables, which can be viewed in
    /// programs like AdvantageScope.
    pub fn new(filename: &str, networktables: bool) -> Self {
        #[cfg(not(docsrs))]
        {
            let filename = str_to_wpi(filename);
            let empty = str_to_wpi("");
            let mut error = 0;
            let datalog = unsafe { ffi::WPI_DataLog_CreateWriter(&filename, &mut error, &empty) };
            Self {
                datalog,
                nt: NetworkTablesInstance::default(),
                entries: HashMap::new(),
                nt_publishers: HashMap::new(),
                published_schemas: HashSet::new(),
                networktables,
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Add a value that implements [`Loggable`] at a path. This is for basic
    /// values which WPILib provides direct publish functions for. If the type
    /// instead derives [`AutoLog`], you should use [`Self::append`].
    pub fn append_value<T: Loggable>(&mut self, path: &str, value: T) {
        #[cfg(not(docsrs))]
        {
            let entry = *self.entries.entry(path.to_string()).or_insert_with(|| {
                let name = str_to_wpi(path);
                let typ = str_to_wpi(T::WPI_TYPE);
                let empty = str_to_wpi("");
                unsafe { ffi::WPI_DataLog_Start(self.datalog, &name, &typ, &empty, now()) }
            });
            unsafe {
                T::append(self.datalog, entry, now(), &value);
            }
            if self.networktables {
                let publisher = self
                    .nt_publishers
                    .entry(path.to_string())
                    .or_insert_with(|| {
                        let path = if path.starts_with("/") {
                            path.to_string()
                        } else {
                            format!("/{path}")
                        };
                        self.nt.get_topic(&path).publisher::<T>()
                    });
                T::set_nt(publisher.publisher, now(), &value);
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Append data that implements the [`PackedStruct`] trait. In general you
    /// should prefer using [`Logger::append`] function instead.
    pub fn append_packed<T: PackedStruct>(&mut self, path: &str, value: T) {
        if !self.networktables {
            // TODO: Packed structs in wpilog
            return;
        }

        T::register(self);

        let mut data = Vec::new();
        value.pack(&mut data);
        self.append_raw(path, &format!("struct:{}", T::TYPE_NAME), &data);
    }

    /// Append a slice of data that implements the [`PackedStruct`] trait. In
    /// general you should prefer using [`Logger::append`] function instead.
    pub fn append_packed_slice<T: PackedStruct>(&mut self, path: &str, values: &[T]) {
        if !self.networktables {
            return;
        }

        T::register(self);

        let mut data = Vec::new();
        for value in values {
            value.pack(&mut data);
        }
        self.append_raw(path, &format!("struct:{}[]", T::TYPE_NAME), &data);
    }

    pub(crate) fn append_raw(&mut self, path: &str, type_name: &str, data: &[u8]) {
        #[cfg(not(docsrs))]
        {
            let publisher = self
                .nt_publishers
                .entry(path.to_string())
                .or_insert_with(|| {
                    let path = if path.starts_with("/") {
                        path.to_string()
                    } else {
                        format!("/{path}")
                    };
                    let topic = self.nt.get_topic(&path);
                    unsafe {
                        let publisher = ffi::NT_Publish(
                            topic.topic,
                            ffi::NT_Type_NT_RAW,
                            &str_to_wpi(type_name),
                            &create_pub_sub_options(),
                        );
                        NetworkTablesPublisher { publisher }
                    }
                });
            unsafe {
                ffi::NT_SetRaw(publisher.publisher, now(), data.as_ptr(), data.len());
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Registers a packed type with network tables. Make sure to call this
    /// function with EVERY type that is a part of the parent one,
    /// recursively.
    ///
    /// Use this only if you are implementing [`PackedStruct`] for a custom
    /// item.
    pub fn register_packed<T: PackedStruct>(&mut self) {
        #[cfg(not(docsrs))]
        {
            if !self.published_schemas.contains(T::TYPE_NAME) {
                let topic = self
                    .nt
                    .get_topic(&format!("/.schema/struct:{}", T::TYPE_NAME));
                unsafe {
                    let publisher = ffi::NT_Publish(
                        topic.topic,
                        ffi::NT_Type_NT_RAW,
                        &str_to_wpi("structschema"),
                        &create_pub_sub_options(),
                    );
                    ffi::NT_SetRaw(
                        publisher,
                        now(),
                        T::SCHEMA.as_bytes().as_ptr(),
                        T::SCHEMA.len(),
                    );
                    ffi::NT_SetTopicRetained(topic.topic, 1);
                }
                self.published_schemas.insert(T::TYPE_NAME);
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    /// Add a value that implements [`AutoLog`] (or [`Loggable`]) at the path.
    pub fn append<T: AutoLog>(&mut self, path: &str, value: T) {
        value.append_to(self, path);
    }
}

impl Drop for Logger {
    fn drop(&mut self) {
        #[cfg(not(docsrs))]
        {
            unsafe {
                ffi::WPI_DataLog_Release(self.datalog);
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}
