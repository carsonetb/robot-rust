/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/controls/ControlRequest.hpp"
#include <wpi/units/frequency.hpp>
#include <wpi/units/time.hpp>

namespace ctre {
namespace phoenix6 {
namespace controls {

/**
 * Plays a single tone at the user specified frequency.
 */
class MusicTone final : public ControlRequest {
    ctre::phoenix::StatusCode SendRequest(const char *network, uint32_t deviceHash, std::shared_ptr<ControlRequest> &req) const override;

public:
    /**
     * \brief Sound frequency to play. A value of zero will silence the device. The
     * effective frequency range is 10-20000 Hz. Any nonzero frequency less than 10
     * Hz will be capped to 10 Hz. Any frequency above 20 kHz will be capped to 20
     * kHz.
     *
     * - Minimum Value: 0
     * - Maximum Value: 20000
     * - Units: Hz
     *
     */
    wpi::units::hertz_t AudioFrequency;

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
     * \brief Plays a single tone at the user specified frequency.
     *
     * \param AudioFrequency Sound frequency to play. A value of zero will silence
     *                       the device. The effective frequency range is 10-20000
     *                       Hz. Any nonzero frequency less than 10 Hz will be
     *                       capped to 10 Hz. Any frequency above 20 kHz will be
     *                       capped to 20 kHz.
     */
    constexpr MusicTone(wpi::units::hertz_t AudioFrequency) : ControlRequest{},
        AudioFrequency{std::move(AudioFrequency)}
    {}

    constexpr ~MusicTone() override {}

    /**
     * \brief Gets the name of this control request.
     *
     * \returns Name of the control request
     */
    constexpr std::string_view GetName() const override
    {
        return "MusicTone";
    }

    /**
     * \brief Modifies this Control Request's AudioFrequency parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Sound frequency to play. A value of zero will silence the device. The
     * effective frequency range is 10-20000 Hz. Any nonzero frequency less than 10
     * Hz will be capped to 10 Hz. Any frequency above 20 kHz will be capped to 20
     * kHz.
     *
     * - Minimum Value: 0
     * - Maximum Value: 20000
     * - Units: Hz
     *
     *
     * \param newAudioFrequency Parameter to modify
     * \returns Itself
     */
    constexpr MusicTone &WithAudioFrequency(wpi::units::hertz_t newAudioFrequency)
    {
        AudioFrequency = std::move(newAudioFrequency);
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
    constexpr MusicTone &WithUpdateFreqHz(wpi::units::hertz_t newUpdateFreqHz)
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

