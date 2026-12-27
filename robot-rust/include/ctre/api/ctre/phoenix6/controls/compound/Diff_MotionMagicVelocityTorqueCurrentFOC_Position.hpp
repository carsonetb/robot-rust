/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/controls/ControlRequest.hpp"
#include "ctre/phoenix6/controls/MotionMagicVelocityTorqueCurrentFOC.hpp"
#include "ctre/phoenix6/controls/PositionTorqueCurrentFOC.hpp"

namespace ctre {
namespace phoenix6 {
namespace controls {
namespace compound {

/**
 * Requires Phoenix Pro and CANivore®;
 * Differential control with Motion Magic® Velocity average target and position
 * difference target using torque current control.
 * \private
 */
class Diff_MotionMagicVelocityTorqueCurrentFOC_Position final : public ControlRequest {
    ctre::phoenix::StatusCode SendRequest(const char *network, uint32_t deviceHash, std::shared_ptr<ControlRequest> &req) const override;

public:
    /**
     * \brief Average MotionMagicVelocityTorqueCurrentFOC request of the mechanism.
     */
    MotionMagicVelocityTorqueCurrentFOC AverageRequest;
    /**
     * \brief Differential PositionTorqueCurrentFOC request of the mechanism.
     */
    PositionTorqueCurrentFOC DifferentialRequest;

    /**
     * \brief The frequency at which this control will update.
     * This is designated in Hertz, with a minimum of 20 Hz
     * (every 50 ms) and a maximum of 1000 Hz (every 1 ms).
     * Some update frequencies are not supported and will be
     * promoted up to the next highest supported frequency.
     *
     * If this field is set to a positive value, the control
     * request will be automatically sent to the device at the
     * specified update frequency. Calls to SetControl will
     * not immediately take effect, nor will more frequent
     * calls impact CAN bus utilization. SetControl will
     * instead update the data that will next be sent to the
     * device. Note that changes to this object have no effect
     * until it is re-applied to the device.
     *
     * If this field is set to 0 Hz, the control request will
     * be sent immediately as a one-shot frame. This is useful
     * for advanced applications that require outputs to be
     * synchronized with data acquisition. In this case, the
     * control request must be sent periodically in robot code
     * to keep the device enabled, recommended no slower than
     * 20 Hz (50 ms). Additionally, more frequent calls to
     * SetControl will increase CAN bus utilization.
     */
    wpi::units::hertz_t UpdateFreqHz{100_Hz};

    /**
     * \brief Requires Phoenix Pro and CANivore®;
     *        Differential control with Motion Magic® Velocity average target and
     *        position difference target using torque current control.
     *
     * \param AverageRequest Average MotionMagicVelocityTorqueCurrentFOC request of
     *                       the mechanism.
     * \param DifferentialRequest Differential PositionTorqueCurrentFOC request of
     *                            the mechanism.
     */
    constexpr Diff_MotionMagicVelocityTorqueCurrentFOC_Position(MotionMagicVelocityTorqueCurrentFOC AverageRequest, PositionTorqueCurrentFOC DifferentialRequest) : ControlRequest{},
        AverageRequest{std::move(AverageRequest)},
        DifferentialRequest{std::move(DifferentialRequest)}
    {}

    constexpr ~Diff_MotionMagicVelocityTorqueCurrentFOC_Position() override {}

    /**
     * \brief Gets the name of this control request.
     *
     * \returns Name of the control request
     */
    constexpr std::string_view GetName() const override
    {
        return "Diff_MotionMagicVelocityTorqueCurrentFOC_Position";
    }

    /**
     * \brief Modifies this Control Request's AverageRequest parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Average MotionMagicVelocityTorqueCurrentFOC request of the mechanism.
     *
     * \param newAverageRequest Parameter to modify
     * \returns Itself
     */
    constexpr Diff_MotionMagicVelocityTorqueCurrentFOC_Position &WithAverageRequest(MotionMagicVelocityTorqueCurrentFOC newAverageRequest)
    {
        AverageRequest = std::move(newAverageRequest);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's DifferentialRequest parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Differential PositionTorqueCurrentFOC request of the mechanism.
     *
     * \param newDifferentialRequest Parameter to modify
     * \returns Itself
     */
    constexpr Diff_MotionMagicVelocityTorqueCurrentFOC_Position &WithDifferentialRequest(PositionTorqueCurrentFOC newDifferentialRequest)
    {
        DifferentialRequest = std::move(newDifferentialRequest);
        return *this;
    }

    /**
     * \brief Sets the frequency at which this control will update.
     * This is designated in Hertz, with a minimum of 20 Hz
     * (every 50 ms) and a maximum of 1000 Hz (every 1 ms).
     * Some update frequencies are not supported and will be
     * promoted up to the next highest supported frequency.
     *
     * If this field is set to a positive value, the control
     * request will be automatically sent to the device at the
     * specified update frequency. Calls to SetControl will
     * not immediately take effect, nor will more frequent
     * calls impact CAN bus utilization. SetControl will
     * instead update the data that will next be sent to the
     * device. Note that changes to this object have no effect
     * until it is re-applied to the device.
     *
     * If this field is set to 0 Hz, the control request will
     * be sent immediately as a one-shot frame. This is useful
     * for advanced applications that require outputs to be
     * synchronized with data acquisition. In this case, the
     * control request must be sent periodically in robot code
     * to keep the device enabled, recommended no slower than
     * 20 Hz (50 ms). Additionally, more frequent calls to
     * SetControl will increase CAN bus utilization.
     *
     * \param newUpdateFreqHz Parameter to modify
     * \returns Itself
     */
    constexpr Diff_MotionMagicVelocityTorqueCurrentFOC_Position &WithUpdateFreqHz(wpi::units::hertz_t newUpdateFreqHz)
    {
        UpdateFreqHz = newUpdateFreqHz;
        return *this;
    }

    /**
     * \brief Returns a string representation of the object.
     *
     * \returns a string representation of the object.
     */
    std::string ToString() const override;

    /**
     * \brief Gets information about this control request.
     *
     * \returns Map of control parameter names and corresponding applied values
     */
    std::map<std::string_view, std::string> GetControlInfo() const override;
};

}
}
}
}

