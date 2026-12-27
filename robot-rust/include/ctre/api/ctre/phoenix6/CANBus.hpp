/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/StatusCodes.h"
#include <wpi/units/dimensionless.hpp>
#include <iosfwd>
#include <string>

namespace ctre {
namespace phoenix6 {

/**
 * \brief Possible states of the CAN bus.
 */
struct CANState {
    /** \brief Unique integer value of this CANState. */
    int value;

    /**
     * \brief The controller is in normal operation.
     */
    static constexpr int ErrorActive = 0;
    /**
     * \brief The controller has detected errors and is approaching the Error Passive state.
     */
    static constexpr int ErrorWarning = 1;
    /**
     * \brief The controller is in the "Error Passive" state and has detected many errors.
     */
    static constexpr int ErrorPassive = 2;
    /**
     * \brief The controller is in the "Bus Off" state after detecting too many errors.
     */
    static constexpr int BusOff = 3;
    /**
     * \brief The controller has been manually stopped.
     */
    static constexpr int Stopped = 4;
    /**
     * \brief The controller has entered low-power sleep mode.
     */
    static constexpr int Sleeping = 5;

    constexpr CANState(int value) :
        value{value}
    {}

    constexpr CANState() :
        value{-1}
    {}

    constexpr bool operator==(CANState other) const
    {
        return value == other.value;
    }
    constexpr auto operator<=>(CANState other) const
    {
        return value <=> other.value;
    }

    /**
     * \brief Gets the string representation of this enum
     *
     * \returns String representation of this enum
     */
    constexpr std::string_view ToString() const
    {
        switch (value) {
            case CANState::ErrorActive: return "ErrorActive";
            case CANState::ErrorWarning: return "ErrorWarning";
            case CANState::ErrorPassive: return "ErrorPassive";
            case CANState::BusOff: return "BusOff";
            case CANState::Stopped: return "Stopped";
            case CANState::Sleeping: return "Sleeping";
            default: return "Invalid Value";
        }
    }

    friend std::ostream &operator<<(std::ostream &os, CANState state);
};

/**
 * \brief Contains status information about a CAN bus.
 */
struct CANBusStatus {
    /**
     * \brief Status code response of getting the data
     */
    ctre::phoenix::StatusCode Status;

    /**
     * \brief CAN bus utilization, from 0.0 to 1.0
     */
    wpi::units::unit_t<wpi::units::scalar, float> BusUtilization;
    /**
     * \brief Bus error count
     */
    uint32_t BusErrorCount;
    /**
     * \brief Arbitration lost count
     */
    uint32_t ArbitrationLostCount;
    /**
     * \brief Restart count
     */
    uint32_t RestartCount;
    /**
     * \brief Bus off count
     */
    uint32_t BusOffCount;
    /**
     * \brief Transmit buffer full count
     */
    uint32_t TxFullCount;
    /**
     * \brief Receive Error Counter (REC)
     */
    uint16_t REC;
    /**
     * \brief Transmit Error Counter (TEC)
     */
    uint16_t TEC;
    /**
     * \brief CAN state
     */
    CANState State;

    friend std::ostream &operator<<(std::ostream &os, CANBusStatus const &status);
    std::string ToString() const;
};

/**
 * \brief Class for getting information about an available CAN bus.
 */
class CANBus {
private:
    std::string_view _name;

public:
    /**
     * \brief Creates a new CAN bus with the given name.
     *
     * \param canbus    Name of the CAN bus. Possible CAN bus strings are:
     *                  - CANivore® name or serial number
     *                  - SocketCAN interface (non-FRC Linux only)
     *                  - "*" for any CANivore® seen by the program
     *                  - empty string (default) to select the default for the system:
     *                    - "can0" on Linux
     *                    - "*" on Windows
     */
    constexpr CANBus(std::string_view canbus = "") :
        _name{canbus}
    {}

    /**
     * \brief Get the name used to construct this CAN bus.
     *
     * \returns Name of the CAN bus
     */
    constexpr std::string_view GetName() const
    {
        return _name;
    }

    /**
     * \brief Gets whether the CAN bus is a CAN FD network.
     *
     * \returns True if the CAN bus is CAN FD
     */
    bool IsNetworkFD() const;
    /**
     * \brief Gets the status of the CAN bus, including the
     * bus utilization and the error counters.
     *
     * This can block for up to 0.001 seconds (1 ms).
     *
     * \returns Status of the CAN bus
     */
    CANBusStatus GetStatus() const;

    friend std::ostream &operator<<(std::ostream &os, CANBus const &canbus);

    constexpr friend bool operator==(CANBus const &, CANBus const &) = default;
    constexpr friend auto operator<=>(CANBus const &, CANBus const &) = default;
};

}
}

template <>
struct std::hash<ctre::phoenix6::CANBus> {
    size_t operator()(ctre::phoenix6::CANBus const &canbus) const noexcept
    {
        return std::hash<std::string_view>{}(canbus.GetName());
    }
};
