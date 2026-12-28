//! Tools for interfacing with CAN devices.

#[cfg(not(docsrs))]
use crate::ffi;

// /// High level type for interfacing with CAN devices conforming to
// /// the standard CAN spec.
// ///
// /// No packet that can be sent gets blocked by Systemcore, so all work
// /// identically in all robot modes.
// ///
// /// All methods are thread safe, however the buffer objects passed in by
// /// the user can't be modified for the duration of their calls.
// pub struct CAN {
//     can: cxx::UniquePtr<ffi::CAN>,
// }
//
// impl CAN {
//     pub fn new(bus: CANPort, device: i32) -> Self {
//         Self {
//             can: ffi::CAN::new(bus.to_ffi(),
// autocxx::c_int(device)).within_unique_ptr(),         }
//     }
//
//     pub fn from_device_info(
//         bus: CANPort,
//         device: i32,
//         device_manufacturer: i32,
//         device_type: i32,
//     ) -> Self {
//         Self {
//             can: ffi::CAN::new1(
//                 bus.to_ffi(),
//                 autocxx::c_int(device),
//                 autocxx::c_int(device_manufacturer),
//                 autocxx::c_int(device_type),
//             )
//             .within_unique_ptr(),
//         }
//     }
// }

/// CAN Ports.
///
/// S0-S4 are Systemcore CAN buses. D0-D19 are Motioncore CAN buses.
#[non_exhaustive]
#[allow(missing_docs)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum CANPort {
    S0,
    S1,
    S2,
    S3,
    S4,
    D0,
    D1,
    D2,
    D3,
    D4,
    D5,
    D6,
    D7,
    D8,
    D9,
    D10,
    D11,
    D12,
    D13,
    D14,
    D15,
    D16,
    D17,
    D18,
    D19,
}

impl CANPort {
    #[allow(unused)]
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(self) -> ffi::CANPort {
        #[cfg(not(docsrs))]
        match self {
            CANPort::S0 => ffi::CANPort::CAN_S0,
            CANPort::S1 => ffi::CANPort::CAN_S1,
            CANPort::S2 => ffi::CANPort::CAN_S2,
            CANPort::S3 => ffi::CANPort::CAN_S3,
            CANPort::S4 => ffi::CANPort::CAN_S4,
            CANPort::D0 => ffi::CANPort::CAN_D0,
            CANPort::D1 => ffi::CANPort::CAN_D1,
            CANPort::D2 => ffi::CANPort::CAN_D2,
            CANPort::D3 => ffi::CANPort::CAN_D3,
            CANPort::D4 => ffi::CANPort::CAN_D4,
            CANPort::D5 => ffi::CANPort::CAN_D5,
            CANPort::D6 => ffi::CANPort::CAN_D6,
            CANPort::D7 => ffi::CANPort::CAN_D7,
            CANPort::D8 => ffi::CANPort::CAN_D8,
            CANPort::D9 => ffi::CANPort::CAN_D9,
            CANPort::D10 => ffi::CANPort::CAN_D10,
            CANPort::D11 => ffi::CANPort::CAN_D11,
            CANPort::D12 => ffi::CANPort::CAN_D12,
            CANPort::D13 => ffi::CANPort::CAN_D13,
            CANPort::D14 => ffi::CANPort::CAN_D14,
            CANPort::D15 => ffi::CANPort::CAN_D15,
            CANPort::D16 => ffi::CANPort::CAN_D16,
            CANPort::D17 => ffi::CANPort::CAN_D17,
            CANPort::D18 => ffi::CANPort::CAN_D18,
            CANPort::D19 => ffi::CANPort::CAN_D19,
        }
    }

    #[allow(unused)]
    #[cfg(not(docsrs))]
    #[cfg(feature = "rev")]
    pub(crate) fn to_rev_ffi(self) -> ffi::rev::CANPort {
        match self {
            CANPort::S0 => ffi::rev::CANPort::CAN_S0,
            CANPort::S1 => ffi::rev::CANPort::CAN_S1,
            CANPort::S2 => ffi::rev::CANPort::CAN_S2,
            CANPort::S3 => ffi::rev::CANPort::CAN_S3,
            CANPort::S4 => ffi::rev::CANPort::CAN_S4,
            CANPort::D0 => ffi::rev::CANPort::CAN_D0,
            CANPort::D1 => ffi::rev::CANPort::CAN_D1,
            CANPort::D2 => ffi::rev::CANPort::CAN_D2,
            CANPort::D3 => ffi::rev::CANPort::CAN_D3,
            CANPort::D4 => ffi::rev::CANPort::CAN_D4,
            CANPort::D5 => ffi::rev::CANPort::CAN_D5,
            CANPort::D6 => ffi::rev::CANPort::CAN_D6,
            CANPort::D7 => ffi::rev::CANPort::CAN_D7,
            CANPort::D8 => ffi::rev::CANPort::CAN_D8,
            CANPort::D9 => ffi::rev::CANPort::CAN_D9,
            CANPort::D10 => ffi::rev::CANPort::CAN_D10,
            CANPort::D11 => ffi::rev::CANPort::CAN_D11,
            CANPort::D12 => ffi::rev::CANPort::CAN_D12,
            CANPort::D13 => ffi::rev::CANPort::CAN_D13,
            CANPort::D14 => ffi::rev::CANPort::CAN_D14,
            CANPort::D15 => ffi::rev::CANPort::CAN_D15,
            CANPort::D16 => ffi::rev::CANPort::CAN_D16,
            CANPort::D17 => ffi::rev::CANPort::CAN_D17,
            CANPort::D18 => ffi::rev::CANPort::CAN_D18,
            CANPort::D19 => ffi::rev::CANPort::CAN_D19,
        }
    }

    #[allow(unused)]
    #[cfg(not(docsrs))]
    #[cfg(feature = "rev")]
    pub(crate) fn from_rev_ffi(ffi: ffi::rev::CANPort) -> Self {
        match ffi {
            ffi::rev::CANPort::CAN_S0 => Self::S0,
            ffi::rev::CANPort::CAN_S1 => Self::S1,
            ffi::rev::CANPort::CAN_S2 => Self::S2,
            ffi::rev::CANPort::CAN_S3 => Self::S3,
            ffi::rev::CANPort::CAN_S4 => Self::S4,
            ffi::rev::CANPort::CAN_D0 => Self::D0,
            ffi::rev::CANPort::CAN_D1 => Self::D1,
            ffi::rev::CANPort::CAN_D2 => Self::D2,
            ffi::rev::CANPort::CAN_D3 => Self::D3,
            ffi::rev::CANPort::CAN_D4 => Self::D4,
            ffi::rev::CANPort::CAN_D5 => Self::D5,
            ffi::rev::CANPort::CAN_D6 => Self::D6,
            ffi::rev::CANPort::CAN_D7 => Self::D7,
            ffi::rev::CANPort::CAN_D8 => Self::D8,
            ffi::rev::CANPort::CAN_D9 => Self::D9,
            ffi::rev::CANPort::CAN_D10 => Self::D10,
            ffi::rev::CANPort::CAN_D11 => Self::D11,
            ffi::rev::CANPort::CAN_D12 => Self::D12,
            ffi::rev::CANPort::CAN_D13 => Self::D13,
            ffi::rev::CANPort::CAN_D14 => Self::D14,
            ffi::rev::CANPort::CAN_D15 => Self::D15,
            ffi::rev::CANPort::CAN_D16 => Self::D16,
            ffi::rev::CANPort::CAN_D17 => Self::D17,
            ffi::rev::CANPort::CAN_D18 => Self::D18,
            ffi::rev::CANPort::CAN_D19 => Self::D19,
        }
    }
}
