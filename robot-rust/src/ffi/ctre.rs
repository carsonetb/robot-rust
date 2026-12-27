autocxx::include_cpp! {
    #include "ctre/phoenix6/sim/TalonFXSimState.hpp"
    #include "sim_helpers.hpp"

    #include "ctre/phoenix6/TalonFX.hpp"
    #include "ctre/phoenix6/CANcoder.hpp"
    #include "ctre/phoenix6/Pigeon2.hpp"
    #include "ctre/phoenix6/CANBus.hpp"

    #include "ctre_helpers.hpp"

    safety!(unsafe)

    name!(ctre_ffi)

    generate_pod!("ctre::phoenix::StatusCode")
    derive!("ctre::phoenix::StatusCode", "Debug", "Clone")

    generate!("ctre::phoenix6::hardware::TalonFX")
    generate!("ctre::phoenix6::hardware::CANcoder")
    generate!("ctre::phoenix6::hardware::Pigeon2")

    generate!("ctre::phoenix6::signals::FeedbackSensorSourceValue")
    generate!("ctre::phoenix6::signals::NeutralModeValue")
    generate!("ctre::phoenix6::signals::InvertedValue")
    generate!("ctre::phoenix6::signals::SensorDirectionValue")

    generate!("ctre::phoenix6::configs::TalonFXConfigurator")
    generate!("ctre::phoenix6::configs::TalonFXConfiguration")
    generate!("ctre::phoenix6::configs::Slot0Configs")
    generate!("ctre::phoenix6::configs::MotionMagicConfigs")
    generate!("ctre::phoenix6::configs::FeedbackConfigs")
    generate!("ctre::phoenix6::configs::MotorOutputConfigs")
    generate!("ctre::phoenix6::configs::ClosedLoopGeneralConfigs")
    generate!("ctre::phoenix6::configs::CurrentLimitsConfigs")
    generate!("ctre::phoenix6::configs::TorqueCurrentConfigs")

    generate!("ctre::phoenix6::configs::CANcoderConfigurator")
    generate!("ctre::phoenix6::configs::CANcoderConfiguration")
    generate!("ctre::phoenix6::configs::MagnetSensorConfigs")

    generate!("ctre::phoenix6::configs::Pigeon2Configurator")
    generate!("ctre::phoenix6::configs::Pigeon2Configuration")
    generate!("ctre::phoenix6::configs::MountPoseConfigs")
    generate!("ctre::phoenix6::configs::GyroTrimConfigs")
    generate!("ctre::phoenix6::configs::PigeonFeaturesConfigs")

    generate!("ctre::phoenix6::CANBus")
    generate!("ctre::phoenix6::CANBusStatus")
    generate_pod!("ctre::phoenix6::CANState")

    generate!("ctre_helpers::can_bus_get_name")
    generate!("ctre_helpers::can_bus_status_bus_utilization")

    generate!("ctre_helpers::talonfx::set")
    generate!("ctre_helpers::talonfx::set_voltage")
    generate!("ctre_helpers::talonfx::set_position")
    generate!("ctre_helpers::talonfx::neutral")
    generate!("ctre_helpers::talonfx::coast")
    generate!("ctre_helpers::talonfx::set_motionmagic_voltage")
    generate!("ctre_helpers::talonfx::set_velocity_voltage")
    generate!("ctre_helpers::talonfx::set_position_voltage")
    generate!("ctre_helpers::talonfx::get_duty_cycle")
    generate!("ctre_helpers::talonfx::get_output_voltage")
    generate!("ctre_helpers::talonfx::get_supply_voltage")
    generate!("ctre_helpers::talonfx::get_torque_current")
    generate!("ctre_helpers::talonfx::get_stator_current")
    generate!("ctre_helpers::talonfx::get_supply_current")
    generate!("ctre_helpers::talonfx::get_device_temp")
    generate!("ctre_helpers::talonfx::get_velocity")
    generate!("ctre_helpers::talonfx::get_position")
    generate!("ctre_helpers::talonfx::get_acceleration")
    generate!("ctre_helpers::talonfx::get_kt")
    generate!("ctre_helpers::talonfx::get_kv")
    generate!("ctre_helpers::talonfx::get_stall_current")
    generate!("ctre_helpers::talonfx::get_configurator")

    generate!("ctre_helpers::talonfx::slot0::set_kP")
    generate!("ctre_helpers::talonfx::slot0::set_kI")
    generate!("ctre_helpers::talonfx::slot0::set_kD")
    generate!("ctre_helpers::talonfx::slot0::set_kS")
    generate!("ctre_helpers::talonfx::slot0::set_kV")
    generate!("ctre_helpers::talonfx::slot0::set_kA")
    generate!("ctre_helpers::talonfx::slot0::set_kG")

    generate!("ctre_helpers::talonfx::motionmagic::create_control")
    generate!("ctre_helpers::talonfx::motionmagic::set_cruise_velocity")
    generate!("ctre_helpers::talonfx::motionmagic::set_acceleration")
    generate!("ctre_helpers::talonfx::motionmagic::set_jerk")
    generate!("ctre_helpers::talonfx::motionmagic::set_expo_kv")
    generate!("ctre_helpers::talonfx::motionmagic::set_expo_ka")

    generate!("ctre_helpers::talonfx::velocityvoltage_create")
    generate!("ctre_helpers::talonfx::velocityvoltage_update")
    generate!("ctre_helpers::talonfx::positionvoltage_create")
    generate!("ctre_helpers::talonfx::positionvoltage_update")

    generate!("ctre_helpers::talonfx::feedback::set_rotor_offset")
    generate!("ctre_helpers::talonfx::feedback::set_sensor_to_mechanism_ratio")
    generate!("ctre_helpers::talonfx::feedback::set_rotor_to_sensor_ratio")
    generate!("ctre_helpers::talonfx::feedback::set_remote_sensor_id")
    generate!("ctre_helpers::talonfx::feedback::set_velocity_filter_time_constant")

    generate!("ctre_helpers::cancoder::get_configurator")
    generate!("ctre_helpers::cancoder::get_velocity")
    generate!("ctre_helpers::cancoder::get_unfiltered_velocity")
    generate!("ctre_helpers::cancoder::get_position")
    generate!("ctre_helpers::cancoder::get_absolute_position")
    generate!("ctre_helpers::cancoder::get_position_since_boot")
    generate!("ctre_helpers::cancoder::get_supply_voltage")
    generate!("ctre_helpers::cancoder::set_position")

    generate!("ctre_helpers::magnetsensor::set_magnet_offset")
    generate!("ctre_helpers::magnetsensor::set_discontinuity_point")

    generate!("ctre_helpers::currentlimits::set_stator")
    generate!("ctre_helpers::currentlimits::set_supply")
    generate!("ctre_helpers::currentlimits::set_supply_lower")
    generate!("ctre_helpers::currentlimits::set_supply_lower_time")

    generate!("ctre_helpers::torquecurrent::set_peak_forward")
    generate!("ctre_helpers::torquecurrent::set_peak_reverse")
    generate!("ctre_helpers::torquecurrent::set_neutral_deadband")

    generate!("ctre_helpers::pigeon2::get_configurator")
    generate!("ctre_helpers::pigeon2::get_yaw")
    generate!("ctre_helpers::pigeon2::get_pitch")
    generate!("ctre_helpers::pigeon2::get_roll")
    generate!("ctre_helpers::pigeon2::get_temperature")
    generate!("ctre_helpers::pigeon2::get_acceleration_x")
    generate!("ctre_helpers::pigeon2::get_acceleration_y")
    generate!("ctre_helpers::pigeon2::get_acceleration_z")
    generate!("ctre_helpers::pigeon2::get_supply_voltage")
    generate!("ctre_helpers::pigeon2::get_velocity_z_world")
    generate!("ctre_helpers::pigeon2::get_velocity_z_device")
    generate!("ctre_helpers::pigeon2::set_yaw")

    generate!("ctre_helpers::mountpose::set_yaw")
    generate!("ctre_helpers::mountpose::set_pitch")
    generate!("ctre_helpers::mountpose::set_roll")

    generate!("ctre_helpers::gyrotrim::set_scalar_x")
    generate!("ctre_helpers::gyrotrim::set_scalar_y")
    generate!("ctre_helpers::gyrotrim::set_scalar_z")

    generate!("sim_helpers::talonfx_sim_state")
    generate!("sim_helpers::talonfx_get_voltage")
    generate!("sim_helpers::talonfx_get_torque_current")
    generate!("sim_helpers::talonfx_set_physics")
    generate!("sim_helpers::pigeon2_set_physics")

    block!("ctre::phoenix6::hardware::core::CoreTalonFX")
    generate!("ctre::phoenix6::sim::TalonFXSimState")
    block_constructors!("ctre::phoenix6::sim::TalonFXSimState")

    block!("ctre::phoenix6::AlertableCollection")
}

pub mod talon {
    use super::ctre_ffi as ffi;

    pub use ffi::ctre::phoenix6::controls::{MotionMagicVoltage, PositionVoltage, VelocityVoltage};
    pub use ffi::ctre::phoenix6::hardware::TalonFX;
    pub use ffi::ctre_helpers::currentlimits::{
        set_stator, set_supply, set_supply_lower, set_supply_lower_time,
    };
    pub use ffi::ctre_helpers::talonfx::feedback::{
        set_remote_sensor_id, set_rotor_offset, set_rotor_to_sensor_ratio,
        set_sensor_to_mechanism_ratio, set_velocity_filter_time_constant,
    };
    pub use ffi::ctre_helpers::talonfx::motionmagic::{
        create_control as create_motionmagic_control, set_acceleration, set_cruise_velocity,
        set_expo_ka, set_expo_kv, set_jerk,
    };
    pub use ffi::ctre_helpers::talonfx::slot0::{
        set_kA, set_kD, set_kG, set_kI, set_kP, set_kS, set_kV,
    };
    pub use ffi::ctre_helpers::talonfx::{
        coast, get_acceleration, get_configurator, get_device_temp, get_duty_cycle, get_kt, get_kv,
        get_output_voltage, get_position, get_stall_current, get_stator_current,
        get_supply_current, get_supply_voltage, get_torque_current, get_velocity, neutral,
        positionvoltage_create, positionvoltage_update, set, set_motionmagic_voltage, set_position,
        set_position_voltage, set_velocity_voltage, set_voltage, velocityvoltage_create,
        velocityvoltage_update,
    };
    pub use ffi::ctre_helpers::torquecurrent::{
        set_neutral_deadband, set_peak_forward, set_peak_reverse,
    };
}

pub mod cancoder {
    use super::ctre_ffi as ffi;

    pub use ffi::ctre::phoenix6::hardware::CANcoder;
    pub use ffi::ctre_helpers::cancoder::{
        get_absolute_position, get_configurator, get_position, get_position_since_boot,
        get_supply_voltage, get_unfiltered_velocity, get_velocity, set_position,
    };
    pub use ffi::ctre_helpers::magnetsensor::{set_discontinuity_point, set_magnet_offset};
}

pub mod pigeon2 {
    use super::ctre_ffi as ffi;

    pub use ffi::ctre::phoenix6::hardware::Pigeon2;
    pub use ffi::ctre_helpers::gyrotrim::{set_scalar_x, set_scalar_y, set_scalar_z};
    pub use ffi::ctre_helpers::pigeon2::{
        get_acceleration_x, get_acceleration_y, get_acceleration_z, get_configurator, get_pitch,
        get_roll, get_supply_voltage, get_temperature, get_velocity_z_device, get_velocity_z_world,
        get_yaw, set_yaw,
    };

    pub mod mountpose {
        use super::ffi;

        pub use ffi::ctre_helpers::mountpose::{set_pitch, set_roll, set_yaw};
    }
}

pub mod sim {
    use super::ctre_ffi as ffi;

    pub use ffi::ctre::phoenix6::sim::{TalonFXSimState, TalonFXSimState_MotorType};
    pub use ffi::sim_helpers::*;
}

pub use ctre_ffi::ctre::phoenix::StatusCode;
pub use ctre_ffi::ctre::phoenix6::configs::{
    CANcoderConfiguration, CANcoderConfigurator, ClosedLoopGeneralConfigs, CurrentLimitsConfigs,
    FeedbackConfigs, GyroTrimConfigs, MagnetSensorConfigs, MotionMagicConfigs, MotorOutputConfigs,
    MountPoseConfigs, Pigeon2Configuration, Pigeon2Configurator, PigeonFeaturesConfigs,
    Slot0Configs, TalonFXConfiguration, TalonFXConfigurator, TorqueCurrentConfigs,
};
pub use ctre_ffi::ctre::phoenix6::signals::{
    FeedbackSensorSourceValue, InvertedValue, NeutralModeValue, SensorDirectionValue,
};
pub use ctre_ffi::ctre::phoenix6::{CANBus, CANBusStatus, CANState};
pub use ctre_ffi::ctre_helpers::{can_bus_get_name, can_bus_status_bus_utilization};
