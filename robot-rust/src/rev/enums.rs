use num_derive::FromPrimitive;
use num_traits::FromPrimitive;

use crate::ffi::rev as ffi;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum MotorType {
    Brushed = 0,
    Brushless = 1,
}

impl MotorType {
    pub(crate) fn to_ffi(self) -> ffi::SparkLowLevel_MotorType {
        match self {
            MotorType::Brushed => ffi::SparkLowLevel_MotorType::kBrushed,
            MotorType::Brushless => ffi::SparkLowLevel_MotorType::kBrushless,
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum ClosedLoopSlot {
    Slot0,
    Slot1,
    Slot2,
    Slot3,
}

impl ClosedLoopSlot {
    pub(crate) fn to_ffi(self) -> ffi::ClosedLoopSlot {
        match self {
            ClosedLoopSlot::Slot0 => ffi::ClosedLoopSlot::kSlot0,
            ClosedLoopSlot::Slot1 => ffi::ClosedLoopSlot::kSlot1,
            ClosedLoopSlot::Slot2 => ffi::ClosedLoopSlot::kSlot2,
            ClosedLoopSlot::Slot3 => ffi::ClosedLoopSlot::kSlot3,
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum FeedbackSensor {
    NoSensor,
    PrimaryEncoder,
    AnalogSensor,
    AlternateOrExternalEncoder,
    AbsoluteEncoder,
    DetachedAbsoluteEncoder,
    DetachedRelativeEncoder,
}

impl FeedbackSensor {
    pub(crate) fn to_ffi(self) -> ffi::FeedbackSensor {
        match self {
            Self::NoSensor => ffi::FeedbackSensor::kNoSensor,
            Self::PrimaryEncoder => ffi::FeedbackSensor::kPrimaryEncoder,
            Self::AnalogSensor => ffi::FeedbackSensor::kAnalogSensor,
            Self::AlternateOrExternalEncoder => ffi::FeedbackSensor::kAlternateOrExternalEncoder,
            Self::AbsoluteEncoder => ffi::FeedbackSensor::kAbsoluteEncoder,
            Self::DetachedAbsoluteEncoder => ffi::FeedbackSensor::kDetachedAbsoluteEncoder,
            Self::DetachedRelativeEncoder => ffi::FeedbackSensor::kDetachedRelativeEncoder,
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum ResetMode {
    NoResetSafeParameters,
    ResetSafeParameters,
}

impl ResetMode {
    #[allow(unused)]
    pub(crate) fn to_ffi(self) -> ffi::ResetMode {
        match self {
            Self::NoResetSafeParameters => ffi::ResetMode::kNoResetSafeParameters,
            Self::ResetSafeParameters => ffi::ResetMode::kResetSafeParameters,
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum PersistMode {
    NoPersistParameters,
    PersistParameters,
}

impl PersistMode {
    #[allow(unused)]
    pub(crate) fn to_ffi(self) -> ffi::PersistMode {
        match self {
            Self::NoPersistParameters => ffi::PersistMode::kNoPersistParameters,
            Self::PersistParameters => ffi::PersistMode::kPersistParameters,
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum IdleMode {
    Coast = 0,
    Brake = 1,
}

impl IdleMode {
    pub(crate) fn to_ffi(self) -> ffi::SparkBaseConfig_IdleMode {
        match self {
            Self::Coast => ffi::SparkBaseConfig_IdleMode::kCoast,
            Self::Brake => ffi::SparkBaseConfig_IdleMode::kBrake,
        }
    }
}

#[derive(FromPrimitive, Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum REVLibError {
    Ok = 0,
    Error = 1,
    Timeout = 2,
    NotImplemented = 3,
    HALError = 4,
    CantFindFirmware = 5,
    FirmwareTooOld = 6,
    FirmwareTooNew = 7,
    ParamInvalidID = 8,
    ParamMismatchType = 9,
    ParamAccessMode = 10,
    ParamInvalid = 11,
    ParamNotImplementedDeprecated = 12,
    FollowConfigMismatch = 13,
    Invalid = 14,
    SetpointOutOfRange = 15,
    Unknown = 16,
    CANDisconnected = 17,
    DuplicateCANId = 18,
    InvalidCANId = 19,
    SparkMaxDataPortAlreadyConfiguredDifferently = 20,
    SparkFlexBrushedWithoutDock = 21,
    InvalidBrushlessEncoderConfiguration = 22,
    FeedbackSensorIncompatibleWithDataPortConfig = 23,
    ParamInvalidChannel = 24,
    ParamInvalidValue = 25,
    CannotPersistParametersWhileEnabled = 26,
}

impl REVLibError {
    pub(crate) fn from_ffi(ffi: ffi::REVLibError) -> Self {
        Self::from_i32(ffi.0 as i32).unwrap()
    }
}
