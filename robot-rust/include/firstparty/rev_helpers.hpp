#pragma once

#include <memory>
#include "rev/REVLibError.h"
#include "rev/SparkAbsoluteEncoder.h"
#include "rev/SparkLowLevel.h"
#include "rev/SparkMax.h"
#include "rev/SparkRelativeEncoder.h"
#include "wpi/hardware/bus/CANPort.hpp"
#include "wpi/units/voltage.hpp"

namespace rev_helpers {

namespace spark {

inline std::unique_ptr<rev::spark::SparkMax> create(wpi::CANPort can_id, int device, int motor_type) {
    return std::make_unique<rev::spark::SparkMax>(can_id, device, rev::spark::SparkLowLevel::MotorType{motor_type});
}

inline void set(rev::spark::SparkMax& spark, double speed) {
    spark.SetThrottle(speed);
}

inline void set_voltage(rev::spark::SparkMax& spark, double voltage) {
    spark.SetVoltage(wpi::units::voltage::volt_t{voltage});
}

inline void stop(rev::spark::SparkMax& spark) {
    spark.StopMotor();
}

inline double get(rev::spark::SparkMax& spark) {
    return spark.GetThrottle();
}

inline rev::spark::SparkRelativeEncoder& get_encoder(rev::spark::SparkMax& spark) {
    return spark.GetEncoder();
}

inline rev::spark::SparkAbsoluteEncoder& get_absolute_encoder(rev::spark::SparkMax& spark) {
    return spark.GetAbsoluteEncoder();
}

inline double get_applied_output(rev::spark::SparkMax& spark) {
    return spark.GetAppliedOutput().Get();
}

inline double get_bus_voltage(rev::spark::SparkMax& spark) {
    return spark.GetBusVoltage().Get();
}

inline double get_output_current(rev::spark::SparkMax& spark) {
    return spark.GetOutputCurrent().Get();
}

inline double get_motor_temperature(rev::spark::SparkMax& spark) {
    return spark.GetMotorTemperature().Get();
}

inline double get_position(rev::spark::SparkRelativeEncoder& enc) {
    return enc.GetPosition().Get();
}

inline double get_velocity(rev::spark::SparkRelativeEncoder& enc) {
    return enc.GetVelocity().Get();
}

inline rev::REVLibError set_position(rev::spark::SparkRelativeEncoder& enc, double position) {
    return enc.SetPosition(position);
}

inline double absolute_get_position(rev::spark::SparkAbsoluteEncoder& enc) {
    return enc.GetPosition().Get();
}

inline double absolute_get_velocity(rev::spark::SparkAbsoluteEncoder& enc) {
    return enc.GetVelocity().Get();
}

}

}  // namespace rev_helpers