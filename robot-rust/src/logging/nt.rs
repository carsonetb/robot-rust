use num_enum::TryFromPrimitive;

#[cfg(not(docsrs))]
use super::str_to_wpi;
#[cfg(not(docsrs))]
use crate::ffi;
use crate::logging::Loggable;

pub struct NetworkTablesInstance {
    #[cfg(not(docsrs))]
    pub(crate) inst: ffi::NT_Inst,
}

impl NetworkTablesInstance {
    /// Create an instance. Use `default` for the default instance.
    #[allow(unused)]
    pub fn new() -> Self {
        #[cfg(not(docsrs))]
        {
            let inst = unsafe { ffi::NT_CreateInstance() };
            unsafe {
                ffi::NT_StartServer(
                    inst,
                    &str_to_wpi("networktables.json"),
                    &str_to_wpi(""),
                    &str_to_wpi(""),
                    5810,
                );
            }
            Self { inst }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    pub fn get_topic(&self, name: &str) -> NetworkTablesTopic {
        #[cfg(not(docsrs))]
        {
            NetworkTablesTopic::new(
                unsafe { ffi::NT_GetTopic(self.inst, &str_to_wpi(name)) },
                name.to_string(),
            )
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    // pub fn get_entry(&'_ self, name: &str) -> NetworkTablesEntry<'_> {
    //     NetworkTablesEntry::new(unsafe { NT_GetEntry(self.inst,
    // &str_to_wpi(name)) }) }
}

impl Default for NetworkTablesInstance {
    fn default() -> Self {
        #[cfg(not(docsrs))]
        {
            let inst = unsafe { ffi::NT_GetDefaultInstance() };
            unsafe {
                ffi::NT_StartServer(
                    inst,
                    &str_to_wpi("networktables.json"),
                    &str_to_wpi(""),
                    &str_to_wpi(""),
                    5810,
                );
            }
            Self { inst }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

impl Drop for NetworkTablesInstance {
    fn drop(&mut self) {
        #[cfg(not(docsrs))]
        {
            unsafe {
                ffi::NT_DestroyInstance(self.inst);
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

pub struct NetworkTablesTopic {
    #[cfg(not(docsrs))]
    pub(crate) topic: ffi::NT_Topic,
    pub name: String,
}

impl NetworkTablesTopic {
    #[cfg(not(docsrs))]
    pub(crate) fn new(topic: ffi::NT_Topic, name: String) -> Self {
        Self { topic, name }
    }

    #[allow(unused)]
    pub fn get_type(&self) -> NetworkTablesType {
        #[cfg(not(docsrs))]
        {
            let typ = unsafe { ffi::NT_GetTopicType(self.topic) };
            NetworkTablesType::try_from_primitive(typ).unwrap_or({
                crate::ds::alert(
                    crate::ds::AlertType::Error,
                    &format!(
                        "Failed to derive NetworkTables type for topic {}, type was {typ}",
                        self.name
                    ),
                );
                NetworkTablesType::Unassigned
            })
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }

    pub fn publisher<T: Loggable>(&'_ self) -> NetworkTablesPublisher {
        #[cfg(not(docsrs))]
        {
            NetworkTablesPublisher::new(unsafe {
                ffi::NT_Publish(
                    self.topic,
                    T::NT_TYPE as u32,
                    &str_to_wpi(T::NT_TYPE.to_str()),
                    &create_pub_sub_options(),
                )
            })
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

pub struct NetworkTablesPublisher {
    #[cfg(not(docsrs))]
    pub(crate) publisher: ffi::NT_Publisher,
}

impl NetworkTablesPublisher {
    #[cfg(not(docsrs))]
    pub(crate) fn new(publisher: ffi::NT_Publisher) -> Self {
        Self { publisher }
    }
}

impl Drop for NetworkTablesPublisher {
    fn drop(&mut self) {
        #[cfg(not(docsrs))]
        {
            unsafe {
                ffi::NT_Unpublish(self.publisher);
            }
        }
        #[cfg(docsrs)]
        {
            unimplemented!("stub")
        }
    }
}

// pub struct NetworkTablesEntry<'t> {
//     _phantom: PhantomData<&'t NetworkTablesInstance>,
//     entry: NT_Entry,
// }
//
// impl<'t> NetworkTablesEntry<'t> {
//     pub(crate) fn new(entry: NT_Entry) -> Self {
//         Self {
//             _phantom: PhantomData,
//             entry,
//         }
//     }
//
//     pub fn value(&self) -> NetworkTablesValue<'t> {
//         unsafe {
//             let value = MaybeUninit::zeroed();
//             NT_GetEntryValue(self.entry, value.as_mut_ptr());
//             NetworkTablesValue::new(value.assume_init())
//         }
//     }
// }
//
// impl<'t> Drop for NetworkTablesEntry<'t> {
//     fn drop(&mut self) {
//         unsafe {
//             NT_ReleaseEntry(self.entry);
//         }
//     }
// }

//
#[derive(Debug, PartialEq, Eq, TryFromPrimitive)]
#[repr(u32)]
pub enum NetworkTablesType {
    Unassigned = 0,
    Boolean = 0x01,
    Double = 0x02,
    String = 0x04,
    Raw = 0x08,
    BooleanArray = 0x10,
    DoubleArray = 0x20,
    StringArray = 0x40,
    RPC = 0x80,
    Integer = 0x100,
    Float = 0x200,
    IntegerArray = 0x400,
    FloatArray = 0x800,
}

impl NetworkTablesType {
    pub const fn to_str(&self) -> &'static str {
        match self {
            NetworkTablesType::Unassigned => "unassigned",
            NetworkTablesType::Boolean => "boolean",
            NetworkTablesType::Double => "double",
            NetworkTablesType::String => "string",
            NetworkTablesType::Raw => "raw",
            NetworkTablesType::BooleanArray => "boolean[]",
            NetworkTablesType::DoubleArray => "double[]",
            NetworkTablesType::StringArray => "string[]",
            NetworkTablesType::RPC => "rpc",
            NetworkTablesType::Integer => "int",
            NetworkTablesType::Float => "float",
            NetworkTablesType::IntegerArray => "int[]",
            NetworkTablesType::FloatArray => "float[]",
        }
    }
}

#[cfg(not(docsrs))]
pub(crate) fn create_pub_sub_options() -> ffi::NT_PubSubOptions {
    ffi::NT_PubSubOptions {
        structSize: std::mem::size_of::<ffi::NT_PubSubOptions>() as u32,
        periodic: 0.02,
        sendAll: 1,
        pollStorage: 0,
        excludePublisher: 0,
        topicsOnly: 0,
        prefixMatch: 0,
        keepDuplicates: 0,
        disableRemote: 0,
        disableLocal: 0,
        excludeSelf: 0,
        hidden: 0,
        disableSignal: 0,
    }
}

// pub struct NetworkTablesValue<'t> {
//     _phantom: PhantomData<&'t NetworkTablesInstance>,
//     pub(crate) value: NT_Value,
// }
//
// impl<'t> NetworkTablesValue<'t> {
//     pub(crate) fn new(value: NT_Value) -> Self {
//         Self {
//             _phantom: PhantomData,
//             value,
//         }
//     }
//
//     pub fn get_type(&self) -> NetworkTablesType {
//         NetworkTablesType::try_from_primitive(self.value.type_).unwrap_or({
//             crate::ds::alert(
//                 crate::ds::AlertType::Error,
//                 "Failed to derive NetworkTables type.",
//             );
//             NetworkTablesType::Unassigned
//         })
//     }
//
//     pub fn get<'r, T: FromNTValue<'r, 't>>(&'r self) -> Option<T> {
//         T::from_nt_value(self)
//     }
// }
//
// impl<'t> Drop for NetworkTablesValue<'t> {
//     fn drop(&mut self) {
//         unsafe {
//             NT_DisposeValue(&mut self.value);
//         }
//     }
// }
//
// pub trait FromNTValue<'r, 't: 'r>: Sized {
//     fn from_nt_value(value: &'r NetworkTablesValue<'t>) -> Option<Self>;
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for bool {
//     fn from_nt_value(value: &NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::Boolean {
//             None
//         } else {
//             Some(unsafe { value.value.data.v_boolean } != 0)
//         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for i64 {
//     fn from_nt_value(value: &NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::Integer {
//             None
//         } else {
//             Some(unsafe { value.value.data.v_int })
//         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for f32 {
//     fn from_nt_value(value: &NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::Float {
//             None
//         } else {
//             Some(unsafe { value.value.data.v_float })
//         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for f64 {
//     fn from_nt_value(value: &NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::Double {
//             None
//         } else {
//             Some(unsafe { value.value.data.v_double })
//         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for &'r str {
//     fn from_nt_value(value: &'r NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::String {
//             None
//         } else {
//             Some(wpi_to_str(unsafe { &value.value.data.v_string }))
//         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for String {
//     fn from_nt_value(value: &'r NetworkTablesValue) -> Option<Self> {
//         value.get::<&str>().map(|s| s.to_string())
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for &'r [bool] {
//     fn from_nt_value(value: &'r NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::BooleanArray {
//             None
//         } else {
//             let data = unsafe { value.value.data.arr_boolean };
//             Some(unsafe { std::slice::from_raw_parts(data.arr as *const bool,
// data.size) })         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for &'r [f64] {
//     fn from_nt_value(value: &'r NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::DoubleArray {
//             None
//         } else {
//             let data = unsafe { value.value.data.arr_double };
//             Some(unsafe { std::slice::from_raw_parts(data.arr as *const f64,
// data.size) })         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for &'r [f32] {
//     fn from_nt_value(value: &'r NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::FloatArray {
//             None
//         } else {
//             let data = unsafe { value.value.data.arr_float };
//             Some(unsafe { std::slice::from_raw_parts(data.arr as *const f32,
// data.size) })         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for &'r [i64] {
//     fn from_nt_value(value: &'r NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::IntegerArray {
//             None
//         } else {
//             let data = unsafe { value.value.data.arr_int };
//             Some(unsafe { std::slice::from_raw_parts(data.arr as *const i64,
// data.size) })         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for Vec<&'r str> {
//     fn from_nt_value(value: &'r NetworkTablesValue) -> Option<Self> {
//         if value.get_type() != NetworkTablesType::BooleanArray {
//             None
//         } else {
//             let data = unsafe { value.value.data.arr_string };
//             let wpi_strings =
//                 unsafe { std::slice::from_raw_parts(data.arr as *const
// WPI_String, data.size) };             let output = wpi_strings
//                 .iter()
//                 .map(|string| wpi_to_str(&string))
//                 .collect::<Vec<_>>();
//             Some(output)
//         }
//     }
// }
//
// impl<'r, 't: 'r> FromNTValue<'r, 't> for Vec<String> {
//     fn from_nt_value(value: &'r NetworkTablesValue) -> Option<Self> {
//         value
//             .get::<Vec<&str>>()
//             .map(|v| v.iter().map(|s| s.to_string()).collect())
//     }
// }
