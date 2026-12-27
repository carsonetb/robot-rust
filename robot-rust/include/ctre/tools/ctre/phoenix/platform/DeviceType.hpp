/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include <array>

namespace ctre {
namespace phoenix {
namespace platform {

    /** Enumeration of all supported device types. */
    enum class DeviceType {
        TalonSRXType,
        VictorSPXType,
        PigeonIMUType,
        RibbonPigeonIMUType,
        P6_TalonFXType,
        P6_CANcoderType,
        P6_Pigeon2Type,
        P6_TalonFXSType,
        P6_CANrangeType,
        P6_CANdiType,
        P6_CANdleType,
        P6_Pigeon3Type
    };

    /** Array of all supported device types. */
    constexpr std::array<DeviceType, 12> DEVICE_TYPES{{
        DeviceType::TalonSRXType,
        DeviceType::VictorSPXType,
        DeviceType::PigeonIMUType,
        DeviceType::RibbonPigeonIMUType,
        DeviceType::P6_TalonFXType,
        DeviceType::P6_CANcoderType,
        DeviceType::P6_Pigeon2Type,
        DeviceType::P6_TalonFXSType,
        DeviceType::P6_CANrangeType,
        DeviceType::P6_CANdiType,
        DeviceType::P6_CANdleType,
        DeviceType::P6_Pigeon3Type
    }};

}
}
}
