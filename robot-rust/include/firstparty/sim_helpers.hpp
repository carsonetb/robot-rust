#pragma once

#include "ctre/phoenix6/TalonFX.hpp"
#include "ctre/phoenix6/Pigeon2.hpp"
#include "ctre/phoenix6/sim/TalonFXSimState.hpp"
#include "wpi/units/angle.hpp"
#include "wpi/units/angular_velocity.hpp"
#include "wpi/units/voltage.hpp"

namespace sim_helpers {

inline ctre::phoenix6::sim::TalonFXSimState& talonfx_sim_state(ctre::phoenix6::hardware::TalonFX& motor) {
    return motor.GetSimState();
}

inline double talonfx_get_voltage(ctre::phoenix6::hardware::TalonFX& motor) {
    return motor.GetSimState().GetMotorVoltage().value();
}

inline double talonfx_get_torque_current(ctre::phoenix6::hardware::TalonFX& motor) {
    return motor.GetSimState().GetTorqueCurrent().value();
}

inline void talonfx_set_physics(ctre::phoenix6::hardware::TalonFX& motor, double supply_volts, double mechanism_rotations, double mechanism_rps) {
    auto& sim = motor.GetSimState();
    sim.SetSupplyVoltage(wpi::units::voltage::volt_t{supply_volts});
    sim.SetRawRotorPosition(wpi::units::angle::turn_t{mechanism_rotations});
    sim.SetRotorVelocity(wpi::units::angular_velocity::turns_per_second_t{mechanism_rps});
}

inline void pigeon2_set_physics(ctre::phoenix6::hardware::Pigeon2& gyro, double supply_volts, double xdps, double ydps, double zdps) {
    auto& sim = gyro.GetSimState();
    sim.SetSupplyVoltage(wpi::units::voltage::volt_t{supply_volts});
    sim.SetAngularVelocityXProj(wpi::units::angular_velocity::degrees_per_second_t{xdps});
    sim.SetAngularVelocityYProj(wpi::units::angular_velocity::degrees_per_second_t{ydps});
    sim.SetAngularVelocityZProj(wpi::units::angular_velocity::degrees_per_second_t{zdps});
}

}