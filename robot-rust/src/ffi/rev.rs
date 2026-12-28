autocxx::include_cpp! {
    #include "rev/SparkBase.h"
    #include "rev/SparkMax.h"
    #include "rev/SparkRelativeEncoder.h"
    #include "rev/SparkAbsoluteEncoder.h"
    #include "rev/SparkMaxAlternateEncoder.h"
    #include "rev/SparkLimitSwitch.h"
    #include "rev/SparkClosedLoopController.h"
    #include "rev/ClosedLoopTypes.h"
    #include "rev/ConfigureTypes.h"

    #include "rev/REVLibError.h"

    #include "rev/config/MotorPreset.h"
    #include "rev/config/SparkMaxConfig.h"
    #include "rev/config/AbsoluteEncoderConfig.h"
    #include "rev/config/AnalogSensorConfig.h"
    #include "rev/config/EncoderConfig.h"
    #include "rev/config/LimitSwitchConfig.h"
    #include "rev/config/SoftLimitConfig.h"
    #include "rev/config/ClosedLoopConfig.h"
    #include "rev/config/SignalsConfig.h"

    #include "rev/util/Signal.h"

    #include "rev_helpers.hpp"

    safety!(unsafe)

    name!(rev_ffi)

    enum_style!(RustifiedEnum, "wpi::CANPort")

    generate_pod!("rev::spark::SparkBase_Faults")
    generate_pod!("rev::spark::SparkBase_Warnings")
    generate!("rev::spark::SparkMax")
    generate!("rev::spark::SparkRelativeEncoder")
    generate!("rev::spark::SparkAbsoluteEncoder")
    generate!("rev::spark::SparkMaxAlternateEncoder")
    generate!("rev::spark::SparkLimitSwitch")
    generate!("rev::spark::SparkAnalogSensor")
    generate!("rev::spark::SparkSoftLimit")
    generate!("rev::spark::SparkClosedLoopController")
    generate!("rev::spark::SparkClosedLoopController_ArbFFUnits")
    generate!("rev::spark::SparkLowLevel_MotorType")
    generate!("rev::spark::SparkLowLevel_ControlType")

    generate!("rev::spark::MotorPreset")
    generate!("rev::spark::SparkMaxConfig")
    generate!("rev::spark::AbsoluteEncoderConfig")
    generate!("rev::spark::AnalogSensorConfig")
    generate!("rev::spark::EncoderConfig")
    generate!("rev::spark::LimitSwitchConfig")
    generate!("rev::spark::SoftLimitConfig")
    generate!("rev::spark::ClosedLoopConfig")
    generate!("rev::spark::SignalsConfig")

    generate!("rev::spark::ClosedLoopSlot")
    generate!("rev::spark::FeedbackSensor")
    generate!("rev::ResetMode")
    generate!("rev::PersistMode")

    generate!("rev::REVLibError")

    generate!("rev_helpers::double_signal_get")
    generate!("rev_helpers::bool_signal_get")
    generate!("rev_helpers::faults_signal_get")
    generate!("rev_helpers::warnings_signal_get")

    generate!("rev_helpers::spark::create")
    generate!("rev_helpers::spark::set")
    generate!("rev_helpers::spark::set_voltage")
    generate!("rev_helpers::spark::stop")
    generate!("rev_helpers::spark::get")
    generate!("rev_helpers::spark::get_encoder")
    generate!("rev_helpers::spark::get_absolute_encoder")
    generate!("rev_helpers::spark::get_applied_output")
    generate!("rev_helpers::spark::get_bus_voltage")
    generate!("rev_helpers::spark::get_output_current")
    generate!("rev_helpers::spark::get_motor_temperature")

    generate!("rev_helpers::spark::get_position")
    generate!("rev_helpers::spark::get_velocity")
    generate!("rev_helpers::spark::set_position")

    generate!("rev_helpers::spark::absolute_get_position")
    generate!("rev_helpers::spark::absolute_get_velocity")

    generate!("rev_helpers::configs::spark_max_config_apply")
    generate!("rev_helpers::configs::spark_max_to_base")
    generate!("rev_helpers::configs::spark_max_to_extended")
    generate!("rev_helpers::configs::signals_config_apply")
    generate!("rev_helpers::configs::soft_limit_config_apply")
    generate!("rev_helpers::configs::limit_switch_config_apply")
}

pub use rev_ffi::rev::spark::*;
pub use rev_ffi::rev::{PersistMode, REVLibError, ResetMode};
pub use rev_ffi::rev_helpers::configs::*;
pub use rev_ffi::rev_helpers::spark::{
    absolute_get_position, absolute_get_velocity, create as sparkmax_create, get,
    get_absolute_encoder, get_applied_output, get_bus_voltage, get_encoder, get_motor_temperature,
    get_output_current, get_position, get_velocity, set, set_position, set_voltage, stop,
};
pub use rev_ffi::rev_helpers::{
    bool_signal_get, double_signal_get, faults_signal_get, warnings_signal_get,
};
pub use rev_ffi::wpi::CANPort;
