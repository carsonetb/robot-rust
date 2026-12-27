#pragma once

#include <cstdio>
#include "ctre/phoenix/StatusCodes.h"
#include "ctre/phoenix6/CANBus.hpp"
#include "ctre/phoenix6/CANcoder.hpp"
#include "ctre/phoenix6/Pigeon2.hpp"
#include "ctre/phoenix6/TalonFX.hpp"
#include "ctre/phoenix6/configs/CurrentLimitsConfigs.hpp"
#include "ctre/phoenix6/configs/TorqueCurrentConfigs.hpp"
#include "ctre/phoenix6/controls/CoastOut.hpp"
#include "ctre/phoenix6/controls/DutyCycleOut.hpp"
#include "ctre/phoenix6/controls/MotionMagicVoltage.hpp"
#include "ctre/phoenix6/controls/NeutralOut.hpp"
#include "ctre/phoenix6/controls/PositionVoltage.hpp"
#include "ctre/phoenix6/controls/VelocityVoltage.hpp"
#include "ctre/phoenix6/controls/VoltageOut.hpp"
#include "ctre/phoenix6/core/CoreCANcoder.hpp"
#include "ctre/phoenix6/core/CorePigeon2.hpp"
#include "ctre/phoenix6/core/CoreTalonFX.hpp"
#include "ctre/unit/pid_ff.h"
#include "wpi/units/angle.hpp"
#include "wpi/units/angular_acceleration.hpp"
#include "wpi/units/angular_jerk.hpp"
#include "wpi/units/angular_velocity.hpp"
#include "wpi/units/base.hpp"
#include "wpi/units/current.hpp"
#include "wpi/units/frequency.hpp"
#include "wpi/units/time.hpp"
#include "wpi/units/voltage.hpp"

// This file was fried to make ):

namespace ctre_helpers {

inline std::string can_bus_get_name(const ctre::phoenix6::CANBus& bus) {
    return std::string(bus.GetName());
}

inline double can_bus_status_bus_utilization(const ctre::phoenix6::CANBusStatus& status) {
    return status.BusUtilization.value();
}

namespace talonfx {

inline void set(ctre::phoenix6::hardware::TalonFX& motor, double speed) {
    motor.SetControl(ctre::phoenix6::controls::DutyCycleOut(speed));
}

inline void set_voltage(ctre::phoenix6::hardware::TalonFX& motor, double volts) {
    motor.SetControl(ctre::phoenix6::controls::VoltageOut(wpi::units::voltage::volt_t{volts}));
}

inline void neutral(ctre::phoenix6::hardware::TalonFX& motor) {
    motor.SetControl(ctre::phoenix6::controls::NeutralOut());
}

inline void coast(ctre::phoenix6::hardware::TalonFX& motor) {
    motor.SetControl(ctre::phoenix6::controls::CoastOut());
}

inline void set_motionmagic_voltage(ctre::phoenix6::hardware::TalonFX& motor, ctre::phoenix6::controls::MotionMagicVoltage& voltage) {
    motor.SetControl(voltage);
}

inline void set_velocity_voltage(ctre::phoenix6::hardware::TalonFX& motor, ctre::phoenix6::controls::VelocityVoltage& voltage) {
    motor.SetControl(voltage);
}

inline void set_position_voltage(ctre::phoenix6::hardware::TalonFX& motor, ctre::phoenix6::controls::PositionVoltage& voltage) {
    motor.SetControl(voltage);
}

inline ctre::phoenix::StatusCode set_position(ctre::phoenix6::hardware::TalonFX& motor, double value_rotations) {
    return motor.SetPosition(wpi::units::angle::turn_t{value_rotations});
}

inline double get_duty_cycle(ctre::phoenix6::hardware::TalonFX& motor) {
    return motor.GetDutyCycle().GetValueAsDouble();
}

inline double get_output_voltage(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetMotorVoltage().GetValueAsDouble(); }

inline double get_supply_voltage(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetSupplyVoltage().GetValueAsDouble(); }

inline double get_torque_current(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetTorqueCurrent().GetValueAsDouble(); }

inline double get_stator_current(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetStatorCurrent().GetValueAsDouble(); }

inline double get_supply_current(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetSupplyCurrent().GetValueAsDouble(); }

/** Device temperature in celsius */
inline double get_device_temp(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetDeviceTemp().GetValueAsDouble(); }

/** Velocity in turns/rotations per second */
inline double get_velocity(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetVelocity().GetValueAsDouble(); }

/** Position in turns/rotations */
inline double get_position(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetPosition().GetValueAsDouble(); }

/** Acceleration in turns/rotations per second squared. */
inline double get_acceleration(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetAcceleration().GetValueAsDouble(); }

/** Motor kT in newton meters per ampere. */
inline double get_kt(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetMotorKT().GetValueAsDouble(); }

/** Motor kV in rpm per volt. */
inline double get_kv(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetMotorKV().GetValueAsDouble(); }

inline double get_stall_current(ctre::phoenix6::hardware::TalonFX& motor) { return motor.GetMotorStallCurrent().GetValueAsDouble(); }

inline ctre::phoenix6::configs::TalonFXConfigurator& get_configurator(ctre::phoenix6::hardware::TalonFX& motor) {
    return motor.GetConfigurator();
}

namespace slot0 {

inline void set_kP(ctre::phoenix6::configs::Slot0Configs& conf, double value) {
    conf.kP = value;
}

inline void set_kI(ctre::phoenix6::configs::Slot0Configs& conf, double value) {
    conf.kI = value;
}

inline void set_kD(ctre::phoenix6::configs::Slot0Configs& conf, double value) {
    conf.kD = value;
}

inline void set_kS(ctre::phoenix6::configs::Slot0Configs& conf, double value) {
    conf.kS = value;
}

inline void set_kV(ctre::phoenix6::configs::Slot0Configs& conf, double value) {
    conf.kV = value;
}

inline void set_kA(ctre::phoenix6::configs::Slot0Configs& conf, double value) {
    conf.kA = value;
}

inline void set_kG(ctre::phoenix6::configs::Slot0Configs& conf, double value) {
    conf.kG = value;
}

} // namespace slot0

namespace motionmagic {

inline ctre::phoenix6::controls::MotionMagicVoltage create_control(double position, bool enable_foc, double feed_forward, int slot, bool override_brake_dur_neutral, bool limit_forward_motion, bool limit_reverse_motion, bool ignore_hardware_limits, bool ignore_software_limits, bool use_timesync, double update_freq_hz) {
    return ctre::phoenix6::controls::MotionMagicVoltage(wpi::units::angle::turn_t{position})
        .WithEnableFOC(enable_foc)
        .WithFeedForward(wpi::units::voltage::volt_t{feed_forward})
        .WithSlot(slot)
        .WithOverrideBrakeDurNeutral(override_brake_dur_neutral)
        .WithLimitForwardMotion(limit_forward_motion)
        .WithLimitReverseMotion(limit_reverse_motion)
        .WithIgnoreHardwareLimits(ignore_hardware_limits)
        .WithIgnoreSoftwareLimits(ignore_software_limits)
        .WithUseTimesync(use_timesync)
        .WithUpdateFreqHz(wpi::units::frequency::hertz_t{update_freq_hz});
}

inline void set_cruise_velocity(ctre::phoenix6::configs::MotionMagicConfigs& conf, double rps) {
    conf.MotionMagicCruiseVelocity = wpi::units::angular_velocity::turns_per_second_t{rps};
}

inline void set_acceleration(ctre::phoenix6::configs::MotionMagicConfigs& conf, double rps_squared) {
    conf.MotionMagicAcceleration = wpi::units::angular_acceleration::turns_per_second_squared_t{rps_squared};
}

inline void set_jerk(ctre::phoenix6::configs::MotionMagicConfigs& conf, double rps_cubed) {
    conf.MotionMagicJerk = wpi::units::angular_jerk::turns_per_second_cubed_t{rps_cubed};
}

inline void set_expo_kv(ctre::phoenix6::configs::MotionMagicConfigs& conf, double volts_per_rps) {
    conf.MotionMagicExpo_kV = ctre::unit::volts_per_turn_per_second_t{volts_per_rps};
}

inline void set_expo_ka(ctre::phoenix6::configs::MotionMagicConfigs& conf, double volts_per_rps_squared) {
    conf.MotionMagicExpo_kA = ctre::unit::volts_per_turn_per_second_squared_t{volts_per_rps_squared};
}

} // namespace motionmagic

inline ctre::phoenix6::controls::VelocityVoltage velocityvoltage_create(double velocity_rps) {
    return ctre::phoenix6::controls::VelocityVoltage(wpi::units::angular_velocity::turns_per_second_t{velocity_rps});
}

inline void velocityvoltage_update(ctre::phoenix6::controls::VelocityVoltage& voltage, double velocity_rps, double acceleration_rps, bool enable_foc, double feedforward_volts, int slot, double update_freq_hz) {
    voltage.WithVelocity(wpi::units::angular_velocity::turns_per_second_t{velocity_rps})
        .WithAcceleration(wpi::units::angular_acceleration::turns_per_second_squared_t{acceleration_rps})
        .WithEnableFOC(enable_foc)
        .WithFeedForward(wpi::units::voltage::volt_t{feedforward_volts})
        .WithSlot(slot);
}

inline ctre::phoenix6::controls::PositionVoltage positionvoltage_create(double position_rotations) {
    return ctre::phoenix6::controls::PositionVoltage(wpi::units::angle::turn_t{position_rotations});
}

inline void positionvoltage_update(ctre::phoenix6::controls::PositionVoltage& voltage, double position_rotations, double velocity_rps, bool enable_foc, double feedforward_volts, int slot, double update_freq_hz) {
    voltage.WithPosition(wpi::units::angle::turn_t{position_rotations}).WithVelocity(wpi::units::angular_velocity::turns_per_second_t{velocity_rps}).WithEnableFOC(enable_foc).WithFeedForward(wpi::units::voltage::volt_t{feedforward_volts}).WithSlot(slot).WithUpdateFreqHz(wpi::units::frequency::hertz_t{update_freq_hz});
}

namespace feedback {

inline void set_rotor_offset(ctre::phoenix6::configs::FeedbackConfigs& conf, double rotations) {
    conf.FeedbackRotorOffset = wpi::units::angle::turn_t{rotations};
}

inline void set_sensor_to_mechanism_ratio(ctre::phoenix6::configs::FeedbackConfigs& conf, double value) {
    conf.SensorToMechanismRatio = value;
}

inline void set_rotor_to_sensor_ratio(ctre::phoenix6::configs::FeedbackConfigs& conf, double value) {
    conf.RotorToSensorRatio = value;
}

inline void set_remote_sensor_id(ctre::phoenix6::configs::FeedbackConfigs& conf, int value) {
    conf.FeedbackRemoteSensorID = value;
}

inline void set_velocity_filter_time_constant(ctre::phoenix6::configs::FeedbackConfigs& conf, double seconds) {
    conf.VelocityFilterTimeConstant = wpi::units::time::second_t{seconds};
}

}  // namespace feedback

}  // namespace talonfx

namespace cancoder {

inline ctre::phoenix6::configs::CANcoderConfigurator& get_configurator(ctre::phoenix6::hardware::CANcoder& coder) {
    return coder.GetConfigurator();
}

/** rps */
inline double get_velocity(ctre::phoenix6::hardware::CANcoder& coder, bool refresh) {
    return coder.GetVelocity(refresh).GetValueAsDouble();
}

/** rps */
inline double get_unfiltered_velocity(ctre::phoenix6::hardware::CANcoder& coder, bool refresh) {
    return coder.GetUnfilteredVelocity(refresh).GetValueAsDouble();
}

/** rotations */
inline double get_position(ctre::phoenix6::hardware::CANcoder& coder, bool refresh) {
    return coder.GetPosition(refresh).GetValueAsDouble();
}

/** rotations */
inline double get_absolute_position(ctre::phoenix6::hardware::CANcoder& coder, bool refresh) {
    return coder.GetAbsolutePosition(refresh).GetValueAsDouble();
}

/** rotations */
inline double get_position_since_boot(ctre::phoenix6::hardware::CANcoder& coder, bool refresh) {
    return coder.GetPositionSinceBoot(refresh).GetValueAsDouble();
}

/** volts */
inline double get_supply_voltage(ctre::phoenix6::hardware::CANcoder& coder, bool refresh) {
    return coder.GetSupplyVoltage(refresh).GetValueAsDouble();
}

inline ctre::phoenix::StatusCode set_position(ctre::phoenix6::hardware::CANcoder& coder, double rotations) {
    return coder.SetPosition(wpi::units::angle::turn_t{rotations});
}

}  // namespace cancoder

namespace magnetsensor {

inline void set_magnet_offset(ctre::phoenix6::configs::MagnetSensorConfigs& conf, double rotations) {
    conf.MagnetOffset = wpi::units::angle::turn_t{rotations};
}

inline void set_discontinuity_point(ctre::phoenix6::configs::MagnetSensorConfigs& conf, double rotations) {
    conf.AbsoluteSensorDiscontinuityPoint = wpi::units::dimensionless::scalar_t{rotations};
}

}  // namespace mangetsensor

namespace currentlimits {

inline void set_stator(ctre::phoenix6::configs::CurrentLimitsConfigs& conf, double amperes) {
    conf.StatorCurrentLimit = wpi::units::current::ampere_t{amperes};
}

inline void set_supply(ctre::phoenix6::configs::CurrentLimitsConfigs& conf, double amps) {
    conf.SupplyCurrentLimit = wpi::units::current::ampere_t{amps};
}

inline void set_supply_lower(ctre::phoenix6::configs::CurrentLimitsConfigs& conf, double amps) {
    conf.SupplyCurrentLowerLimit = wpi::units::current::ampere_t{amps};
}

inline void set_supply_lower_time(ctre::phoenix6::configs::CurrentLimitsConfigs& conf, double seconds) {
    conf.SupplyCurrentLowerTime = wpi::units::time::second_t{seconds};
}

}

namespace torquecurrent {

inline void set_peak_forward(ctre::phoenix6::configs::TorqueCurrentConfigs& conf, double amps) {
    conf.PeakForwardTorqueCurrent = wpi::units::current::ampere_t{amps};
}

inline void set_peak_reverse(ctre::phoenix6::configs::TorqueCurrentConfigs& conf, double amps) {
    conf.PeakReverseTorqueCurrent = wpi::units::current::ampere_t{amps};
}

inline void set_neutral_deadband(ctre::phoenix6::configs::TorqueCurrentConfigs& conf, double amps) {
    conf.TorqueNeutralDeadband = wpi::units::current::ampere_t{amps};
}

}

namespace pigeon2 {

inline ctre::phoenix6::configs::Pigeon2Configurator& get_configurator(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetConfigurator();
}

/** degrees */
inline double get_yaw(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetYaw().GetValueAsDouble();
}

/** degrees */
inline double get_pitch(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetPitch().GetValueAsDouble();
}

/** degrees */
inline double get_roll(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetRoll().GetValueAsDouble();
}

/** degrees celsius */
inline double get_temperature(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetTemperature().GetValueAsDouble();
}

/** meters per second squared */
inline double get_acceleration_x(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetAccelerationX().GetValueAsDouble();
}

/** meters per second squared */
inline double get_acceleration_y(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetAccelerationY().GetValueAsDouble();
}

/** meters per second squared */
inline double get_acceleration_z(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetAccelerationZ().GetValueAsDouble();
}

inline double get_velocity_z_world(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetAngularVelocityZWorld().GetValueAsDouble();
}

inline double get_velocity_z_device(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetAngularVelocityZDevice().GetValueAsDouble();
}

/** volts */
inline double get_supply_voltage(ctre::phoenix6::hardware::Pigeon2& gyro) {
    return gyro.GetSupplyVoltage().GetValueAsDouble();
}

inline ctre::phoenix::StatusCode set_yaw(ctre::phoenix6::hardware::Pigeon2& gyro, double degrees) {
    return gyro.SetYaw(wpi::units::angle::degree_t{degrees});
}

}  // namespace pigeon2

namespace mountpose {

inline void set_yaw(ctre::phoenix6::configs::MountPoseConfigs& conf, double degrees) {
    conf.MountPoseYaw = wpi::units::angle::degree_t{degrees};
}

inline void set_pitch(ctre::phoenix6::configs::MountPoseConfigs& conf, double degrees) {
    conf.MountPosePitch = wpi::units::angle::degree_t{degrees};
}

inline void set_roll(ctre::phoenix6::configs::MountPoseConfigs& conf, double degrees) {
    conf.MountPoseRoll = wpi::units::angle::degree_t{degrees};
}

}  // namespace mountpose

namespace gyrotrim {

inline void set_scalar_x(ctre::phoenix6::configs::GyroTrimConfigs& conf, double value) {
    conf.GyroScalarX = value;
}

inline void set_scalar_y(ctre::phoenix6::configs::GyroTrimConfigs& conf, double value) {
    conf.GyroScalarY = value;
}

inline void set_scalar_z(ctre::phoenix6::configs::GyroTrimConfigs& conf, double value) {
    conf.GyroScalarZ = value;
}

}  // namespace gyrotrim

}  // namespace ctre_helpers