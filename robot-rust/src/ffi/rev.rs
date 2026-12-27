autocxx::include_cpp! {
    #include "rev/SparkMax.h"
    #include "rev/SparkRelativeEncoder.h"
    #include "rev/SparkAbsoluteEncoder.h"
    #include "rev/ClosedLoopTypes.h"
    #include "rev/ConfigureTypes.h"
    #include "rev/REVLibError.h"
    #include "rev/config/AbsoluteEncoderConfig.h"
    #include "rev/config/AnalogSensorConfig.h"
    #include "rev/config/EncoderConfig.h"
    #include "rev/config/LimitSwitchConfig.h"
    #include "rev/config/SoftLimitConfig.h"
    #include "rev/config/ClosedLoopConfig.h"
    #include "rev/config/SignalsConfig.h"
    #include "rev_helpers.hpp"

    safety!(unsafe)

    name!(rev_ffi)

    generate!("rev::spark::SparkMax")
    block_constructors!("rev::spark::SparkMax")
    generate!("rev::spark::SparkRelativeEncoder")
    block_constructors!("rev::spark::SparkRelativeEncoder")
    generate!("rev::spark::SparkAbsoluteEncoder")
    block_constructors!("rev::spark::SparkAbsoluteEncoder")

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
}

pub use rev_ffi::rev::spark::{
    AbsoluteEncoderConfig, AnalogSensorConfig, ClosedLoopConfig, ClosedLoopSlot, EncoderConfig,
    FeedbackSensor, LimitSwitchConfig, SignalsConfig, SoftLimitConfig, SparkAbsoluteEncoder,
    SparkMax, SparkRelativeEncoder,
};
pub use rev_ffi::rev::{PersistMode, REVLibError, ResetMode};
pub use rev_ffi::rev_helpers::spark::{
    absolute_get_position, absolute_get_velocity, create as sparkmax_create, get,
    get_absolute_encoder, get_applied_output, get_bus_voltage, get_encoder, get_motor_temperature,
    get_output_current, get_position, get_velocity, set, set_position, set_voltage, stop,
};
pub use rev_ffi::wpi::CANPort;
