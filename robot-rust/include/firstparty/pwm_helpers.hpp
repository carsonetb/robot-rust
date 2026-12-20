#pragma once

#include <memory>
#include "wpi/hardware/motor/PWMMotorController.hpp"
#include "wpi/drivers/motor/Koors40.hpp"
#include "wpi/drivers/motor/PWMSparkFlex.hpp"
#include "wpi/drivers/motor/PWMSparkMax.hpp"
#include "wpi/drivers/motor/PWMTalonFX.hpp"
#include "wpi/drivers/motor/PWMTalonSRX.hpp"
#include "wpi/drivers/motor/PWMVenom.hpp"
#include "wpi/drivers/motor/PWMVictorSPX.hpp"
#include "wpi/drivers/motor/Spark.hpp"
#include "wpi/units/voltage.hpp"

namespace pwm {

inline std::unique_ptr<wpi::PWMMotorController> create_spark(int channel) {
    return std::make_unique<wpi::Spark>(channel);
}

inline std::unique_ptr<wpi::PWMMotorController> create_koors40(int channel) {
    return std::make_unique<wpi::Koors40>(channel);
}

inline std::unique_ptr<wpi::PWMMotorController> create_victorspx(int channel) {
    return std::make_unique<wpi::PWMVictorSPX>(channel);
}

inline std::unique_ptr<wpi::PWMMotorController> create_venom(int channel) {
    return std::make_unique<wpi::PWMVenom>(channel);
}

inline std::unique_ptr<wpi::PWMMotorController> create_talonsrx(int channel) {
    return std::make_unique<wpi::PWMTalonSRX>(channel);
}

inline std::unique_ptr<wpi::PWMMotorController> create_talonfx(int channel) {
    return std::make_unique<wpi::PWMTalonFX>(channel);
}

inline std::unique_ptr<wpi::PWMMotorController> create_sparkmax(int channel) {
    return std::make_unique<wpi::PWMSparkMax>(channel);
}

inline std::unique_ptr<wpi::PWMMotorController> create_sparkflex(int channel) {
    return std::make_unique<wpi::PWMSparkFlex>(channel);
}

inline void set_voltage(wpi::PWMMotorController& motor, double output) {
    motor.SetVoltage(wpi::units::voltage::volt_t{output});
}

inline double get_voltage(const wpi::PWMMotorController& motor) {
    return motor.GetVoltage().value();
}

}