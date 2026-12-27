/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/controls/ControlRequest.hpp"
#include "ctre/phoenix6/signals/SpnEnums.hpp"
#include <wpi/units/frequency.hpp>
#include <wpi/units/time.hpp>
#include <wpi/units/dimensionless.hpp>

namespace ctre {
namespace phoenix6 {
namespace controls {

/**
 * Animation that looks similar to a flame flickering.
 */
class FireAnimation final : public ControlRequest {
    ctre::phoenix::StatusCode SendRequest(const char *network, uint32_t deviceHash, std::shared_ptr<ControlRequest> &req) const override;

public:
    /**
     * \brief The index of the first LED this animation controls (inclusive).
     * Indices 0-7 control the onboard LEDs, and 8-399 control an attached LED strip
     *
     * If the start index is greater than the end index, the direction will be
     * reversed. The direction can also be changed using the Direction parameter.
     *
     * - Minimum Value: 0
     * - Maximum Value: 399
     *
     */
    int LEDStartIndex;
    /**
     * \brief The index of the last LED this animation controls (inclusive). Indices
     * 0-7 control the onboard LEDs, and 8-399 control an attached LED strip.
     *
     * If the end index is less than the start index, the direction will be
     * reversed. The direction can also be changed using the Direction parameter.
     *
     * - Minimum Value: 0
     * - Maximum Value: 399
     *
     */
    int LEDEndIndex;
    /**
     * \brief The slot of this animation, within [0, 7]. Each slot on the CANdle®
     * can store and run one animation.
     *
     * - Minimum Value: 0
     * - Maximum Value: 7
     * - Default Value: 0
     *
     */
    int Slot = 0;
    /**
     * \brief The brightness of the animation, as a scalar from 0.0 to 1.0.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 1.0
     * - Default Value: 1.0
     *
     */
    wpi::units::scalar_t Brightness = 1.0;
    /**
     * \brief The direction of the animation.
     *
     * - Default Value: signals::AnimationDirectionValue::Forward
     *
     */
    signals::AnimationDirectionValue Direction = signals::AnimationDirectionValue::Forward;
    /**
     * \brief The proportion of time in which sparks reignite the fire, as a scalar
     * from 0.0 to 1.0.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 1.0
     * - Default Value: 0.6
     *
     */
    wpi::units::scalar_t Sparking = 0.6;
    /**
     * \brief The rate at which the fire cools along the travel, as a scalar from
     * 0.0 to 1.0.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 1.0
     * - Default Value: 0.3
     *
     */
    wpi::units::scalar_t Cooling = 0.3;
    /**
     * \brief The frame rate of the animation, from [2, 1000] Hz. This determines
     * the speed of the animation.
     *
     * A frame is defined as a transition in the state of the LEDs, advancing the
     * animation of the fire.
     *
     * - Minimum Value: 2
     * - Maximum Value: 1000
     * - Default Value: 60
     * - Units: Hz
     *
     */
    wpi::units::hertz_t FrameRate = 60_Hz;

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
    wpi::units::hertz_t UpdateFreqHz{20_Hz};

    /**
     * \brief Animation that looks similar to a flame flickering.
     *
     * \param LEDStartIndex The index of the first LED this animation controls
     *                      (inclusive). Indices 0-7 control the onboard LEDs, and
     *                      8-399 control an attached LED strip
     *
     *                      If the start index is greater than the end index, the
     *                      direction will be reversed. The direction can also be
     *                      changed using the Direction parameter.
     * \param LEDEndIndex The index of the last LED this animation controls
     *                    (inclusive). Indices 0-7 control the onboard LEDs, and
     *                    8-399 control an attached LED strip.
     *
     *                    If the end index is less than the start index, the
     *                    direction will be reversed. The direction can also be
     *                    changed using the Direction parameter.
     */
    constexpr FireAnimation(int LEDStartIndex, int LEDEndIndex) : ControlRequest{},
        LEDStartIndex{std::move(LEDStartIndex)},
        LEDEndIndex{std::move(LEDEndIndex)}
    {}

    constexpr ~FireAnimation() override {}

    /**
     * \brief Gets the name of this control request.
     *
     * \returns Name of the control request
     */
    constexpr std::string_view GetName() const override
    {
        return "FireAnimation";
    }

    /**
     * \brief Modifies this Control Request's LEDStartIndex parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The index of the first LED this animation controls (inclusive). Indices 0-7
     * control the onboard LEDs, and 8-399 control an attached LED strip
     *
     * If the start index is greater than the end index, the direction will be
     * reversed. The direction can also be changed using the Direction parameter.
     *
     * - Minimum Value: 0
     * - Maximum Value: 399
     *
     *
     * \param newLEDStartIndex Parameter to modify
     * \returns Itself
     */
    constexpr FireAnimation &WithLEDStartIndex(int newLEDStartIndex)
    {
        LEDStartIndex = std::move(newLEDStartIndex);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's LEDEndIndex parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The index of the last LED this animation controls (inclusive). Indices 0-7
     * control the onboard LEDs, and 8-399 control an attached LED strip.
     *
     * If the end index is less than the start index, the direction will be
     * reversed. The direction can also be changed using the Direction parameter.
     *
     * - Minimum Value: 0
     * - Maximum Value: 399
     *
     *
     * \param newLEDEndIndex Parameter to modify
     * \returns Itself
     */
    constexpr FireAnimation &WithLEDEndIndex(int newLEDEndIndex)
    {
        LEDEndIndex = std::move(newLEDEndIndex);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's Slot parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The slot of this animation, within [0, 7]. Each slot on the CANdle® can store
     * and run one animation.
     *
     * - Minimum Value: 0
     * - Maximum Value: 7
     * - Default Value: 0
     *
     *
     * \param newSlot Parameter to modify
     * \returns Itself
     */
    constexpr FireAnimation &WithSlot(int newSlot)
    {
        Slot = std::move(newSlot);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's Brightness parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The brightness of the animation, as a scalar from 0.0 to 1.0.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 1.0
     * - Default Value: 1.0
     *
     *
     * \param newBrightness Parameter to modify
     * \returns Itself
     */
    constexpr FireAnimation &WithBrightness(wpi::units::scalar_t newBrightness)
    {
        Brightness = std::move(newBrightness);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's Direction parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The direction of the animation.
     *
     * - Default Value: signals::AnimationDirectionValue::Forward
     *
     *
     * \param newDirection Parameter to modify
     * \returns Itself
     */
    constexpr FireAnimation &WithDirection(signals::AnimationDirectionValue newDirection)
    {
        Direction = std::move(newDirection);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's Sparking parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The proportion of time in which sparks reignite the fire, as a scalar from
     * 0.0 to 1.0.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 1.0
     * - Default Value: 0.6
     *
     *
     * \param newSparking Parameter to modify
     * \returns Itself
     */
    constexpr FireAnimation &WithSparking(wpi::units::scalar_t newSparking)
    {
        Sparking = std::move(newSparking);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's Cooling parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The rate at which the fire cools along the travel, as a scalar from 0.0 to
     * 1.0.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 1.0
     * - Default Value: 0.3
     *
     *
     * \param newCooling Parameter to modify
     * \returns Itself
     */
    constexpr FireAnimation &WithCooling(wpi::units::scalar_t newCooling)
    {
        Cooling = std::move(newCooling);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's FrameRate parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The frame rate of the animation, from [2, 1000] Hz. This determines the speed
     * of the animation.
     *
     * A frame is defined as a transition in the state of the LEDs, advancing the
     * animation of the fire.
     *
     * - Minimum Value: 2
     * - Maximum Value: 1000
     * - Default Value: 60
     * - Units: Hz
     *
     *
     * \param newFrameRate Parameter to modify
     * \returns Itself
     */
    constexpr FireAnimation &WithFrameRate(wpi::units::hertz_t newFrameRate)
    {
        FrameRate = std::move(newFrameRate);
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
    constexpr FireAnimation &WithUpdateFreqHz(wpi::units::hertz_t newUpdateFreqHz)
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

