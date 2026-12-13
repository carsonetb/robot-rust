#pragma once

#include <memory>
#include "frc/motorcontrol/Koors40.h"
#include "frc/motorcontrol/PWMMotorController.h"
#include "frc/motorcontrol/PWMSparkFlex.h"
#include "frc/motorcontrol/PWMSparkMax.h"
#include "frc/motorcontrol/PWMTalonFX.h"
#include "frc/motorcontrol/PWMTalonSRX.h"
#include "frc/motorcontrol/PWMVenom.h"
#include "frc/motorcontrol/PWMVictorSPX.h"
#include "frc/motorcontrol/Spark.h"
#include "frc/motorcontrol/Talon.h"
#include "frc/motorcontrol/VictorSP.h"
#include "units/voltage.h"

namespace pwm {

inline std::unique_ptr<frc::PWMMotorController> create_spark(int channel) {
    return std::make_unique<frc::Spark>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_talon(int channel) {
    return std::make_unique<frc::Talon>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_koors40(int channel) {
    return std::make_unique<frc::Koors40>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_victorsp(int channel) {
    return std::make_unique<frc::VictorSP>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_victorspx(int channel) {
    return std::make_unique<frc::PWMVictorSPX>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_venom(int channel) {
    return std::make_unique<frc::PWMVenom>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_talonsrx(int channel) {
    return std::make_unique<frc::PWMTalonSRX>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_talonfx(int channel) {
    return std::make_unique<frc::PWMTalonFX>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_sparkmax(int channel) {
    return std::make_unique<frc::PWMSparkMax>(channel);
}

inline std::unique_ptr<frc::PWMMotorController> create_sparkflex(int channel) {
    return std::make_unique<frc::PWMSparkFlex>(channel);
}

inline void set_voltage(frc::PWMMotorController& motor, double output) {
    motor.SetVoltage(units::voltage::volt_t{output});
}

inline double get_voltage(const frc::PWMMotorController& motor) {
    return motor.GetVoltage().value();
}

}
