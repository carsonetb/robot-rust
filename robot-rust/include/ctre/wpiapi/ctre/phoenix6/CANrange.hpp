/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/core/CoreCANrange.hpp"

#include <wpi/hal/SimDevice.hpp>
#include <wpi/telemetry/TelemetryLoggable.hpp>

namespace ctre {
namespace phoenix6 {
namespace hardware {

#if defined(_WIN32) || defined(_WIN64)
#pragma warning(push)
#pragma warning(disable : 4250)
#endif

/**
 * Class for CANrange®, a CAN based Time of Flight (ToF) sensor that measures the
 * distance to the front of the device.
 */
class CANrange : public core::CoreCANrange, public wpi::telemetry::TelemetryLoggable {
    /*
     * The StatusSignal getters are copies so that calls
     * to the WPI interface do not update any references
     *
     * These are also mutable so the const getter methods are
     * properly managed.
     */
    mutable StatusSignal<wpi::units::meter_t> m_distance = GetDistance(false);
    mutable StatusSignal<bool> m_isDetected = GetIsDetected(false);

    wpi::hal::SimDevice m_simCANrange;
    wpi::hal::SimDouble m_simSupplyVoltage;
    wpi::hal::SimDouble m_simDistance;
    wpi::hal::SimBoolean m_simIsDetected;

    int32_t m_simPeriodicUid{-1};
    std::vector<int32_t> m_simValueChangedUids;

    static void OnValueChanged(
        const char *name, void *param, HAL_SimValueHandle handle,
        HAL_Bool readonly, const struct HAL_Value *value
    );
    static void OnPeriodic(void *param);

public:
    /**
     * Constructs a new CANrange object.
     *
     * \param deviceId    ID of the device, as configured in Phoenix Tuner
     * \param canbus      The CAN bus this device is on
     */
    CANrange(int deviceId, CANBus canbus);

    ~CANrange();

    /**
     * \brief Constructs a stubbed-out CANrange, where all status signals, controls,
     * configs, etc. perform no action and immediately return OK. This can be used to
     * silence error messages for devices that have been completely removed from the robot.
     *
     * \returns Stubbed-out CANrange
     */
    static CANrange None()
    {
        return CANrange{-1, CANBus{}};
    }

    /**
     * \brief Logs the object to a wpi::telemetry::TelemetryTable.
     *
     * \param table Telemetry table
     */
    void LogTo(wpi::telemetry::TelemetryTable &table) const override;

    /**
     * \brief Gets the telemetry table type.
     *
     * \returns Table type
     */
    std::string_view GetTelemetryType() const override { return "CANrange"; }
};

#if defined(_WIN32) || defined(_WIN64)
#pragma warning(pop)
#endif

}
}
}