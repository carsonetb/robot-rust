#pragma once

#include <memory>
#include "rev/REVLibError.h"
#include "rev/SparkAbsoluteEncoder.h"
#include "rev/SparkLowLevel.h"
#include "rev/SparkMax.h"
#include "rev/SparkRelativeEncoder.h"
#include "rev/config/AbsoluteEncoderConfig.h"
#include "rev/config/AlternateEncoderConfig.h"
#include "rev/config/AnalogSensorConfig.h"
#include "rev/config/ClosedLoopConfig.h"
#include "rev/config/EncoderConfig.h"
#include "rev/config/EncoderConfigAccessor.h"
#include "rev/config/LimitSwitchConfig.h"
#include "rev/config/MotorPreset.h"
#include "rev/config/SignalsConfig.h"
#include "rev/config/SoftLimitConfig.h"
#include "rev/config/SparkBaseConfig.h"
#include "rev/config/SparkExtendedConfig.h"
#include "rev/config/SparkMaxConfig.h"
#include "rev/util/Signal.h"
#include "wpi/hardware/bus/CANPort.hpp"
#include "wpi/units/voltage.hpp"

namespace rev_helpers {

inline double double_signal_get(const rev::util::Signal<double>& signal) {
    return signal.Get();
}

inline bool bool_signal_get(const rev::util::Signal<bool>& signal) {
    return signal.Get();
}

inline rev::spark::SparkBase::Faults faults_signal_get(const rev::util::Signal<rev::spark::SparkBase::Faults>& signal) {
    return signal.Get();
}

inline rev::spark::SparkBase::Warnings warnings_signal_get(const rev::util::Signal<rev::spark::SparkBase::Warnings>& signal) {
    return signal.Get();
}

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

inline double get_applied_output(const rev::spark::SparkMax& spark) {
    return spark.GetAppliedOutput().Get();
}

inline double get_bus_voltage(const rev::spark::SparkMax& spark) {
    return spark.GetBusVoltage().Get();
}

inline double get_output_current(const rev::spark::SparkMax& spark) {
    return spark.GetOutputCurrent().Get();
}

inline double get_motor_temperature(const rev::spark::SparkMax& spark) {
    return spark.GetMotorTemperature().Get();
}

inline double get_position(const rev::spark::SparkRelativeEncoder& enc) {
    return enc.GetPosition().Get();
}

inline double get_velocity(const rev::spark::SparkRelativeEncoder& enc) {
    return enc.GetVelocity().Get();
}

inline rev::REVLibError set_position(rev::spark::SparkRelativeEncoder& enc, double position) {
    return enc.SetPosition(position);
}

inline double absolute_get_position(const rev::spark::SparkAbsoluteEncoder& enc) {
    return enc.GetPosition().Get();
}

inline double absolute_get_velocity(const rev::spark::SparkAbsoluteEncoder& enc) {
    return enc.GetVelocity().Get();
}

}

namespace configs {

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::SparkBaseConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::SparkExtendedConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::SparkMaxConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::AlternateEncoderConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::MotorPreset apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::EncoderConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::ClosedLoopConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::SignalsConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::SoftLimitConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::AbsoluteEncoderConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::AnalogSensorConfig& apply) {
        config.Apply(apply);
    }

    inline void spark_max_config_apply(rev::spark::SparkMaxConfig& config, rev::spark::LimitSwitchConfig& apply) {
        config.Apply(apply);
    }

    inline rev::spark::SparkBaseConfig& spark_max_to_base(rev::spark::SparkMaxConfig& conf) {
        return conf;
    }

    inline rev::spark::SparkExtendedConfig& spark_max_to_extended(rev::spark::SparkMaxConfig& conf) {
        return conf;
    }

    inline void signals_config_apply(rev::spark::SignalsConfig& conf, rev::spark::SignalsConfig& config) {
        conf.Apply(config);
    }

    inline void soft_limit_config_apply(rev::spark::SoftLimitConfig& conf, rev::spark::SoftLimitConfig& config) {
        conf.Apply(config);
    }

    inline void limit_switch_config_apply(rev::spark::LimitSwitchConfig& conf, rev::spark::LimitSwitchConfig& config) {
        conf.Apply(config);
    }

}

}  // namespace rev_helpers