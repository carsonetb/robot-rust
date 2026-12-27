/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/controls/ControlRequest.hpp"
#include "ctre/phoenix6/controls/params/FDCurrentLimitsParams.hpp"
#include <wpi/units/frequency.hpp>
#include <wpi/units/time.hpp>
#include <wpi/units/angular_velocity.hpp>
#include <wpi/units/angular_acceleration.hpp>
#include <wpi/units/dimensionless.hpp>

namespace ctre {
namespace phoenix6 {
namespace controls {

/**
 * Requests Motion Magic® to target a final velocity using a motion profile.
 * This allows smooth transitions between velocity set points. Users can
 * optionally provide a duty cycle feedforward.
 *
 * Motion Magic® Velocity produces a motion profile in real-time while attempting to honor the specified
 * Acceleration and (optional) Jerk. This control mode does not use the CruiseVelocity, Expo_kV, or Expo_kA
 * configs.
 *
 * If the specified acceleration is zero, the Acceleration under Motion Magic® configuration parameter is used
 * instead. This allows for runtime adjustment of acceleration for advanced users. Jerk is also specified in
 * the Motion Magic® persistent configuration values. If Jerk is set to zero, Motion Magic® will produce a
 * trapezoidal acceleration profile.
 *
 * Target velocity can also be changed on-the-fly and Motion Magic® will do its best to adjust the profile.
 * This control mode is duty cycle based, so relevant closed-loop gains will use fractional duty cycle for the
 * numerator:  +1.0 represents full forward output.
 */
class MotionMagicVelocityDutyCycle final : public ControlRequest {
    ctre::phoenix::StatusCode SendRequest(const char *network, uint32_t deviceHash, std::shared_ptr<ControlRequest> &req) const override;

public:
    /**
     * \brief Target velocity to drive toward in rotations per second. This can be
     * changed on-the fly.
     *
     * - Minimum Value: -4000.0
     * - Maximum Value: 4000.0
     * - Units: rotations per second
     *
     */
    wpi::units::turns_per_second_t Velocity;
    /**
     * \brief This is the absolute Acceleration to use generating the profile. If
     * this parameter is zero, the Acceleration persistent configuration parameter
     * is used instead. Acceleration is in rotations per second squared. If nonzero,
     * the signage does not matter as the absolute value is used.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 2000.0
     * - Default Value: 0.0
     * - Units: rotations per second²
     *
     */
    wpi::units::turns_per_second_squared_t Acceleration = 0.0_tr_per_s_sq;
    /**
     * \brief Set to true to use FOC commutation (requires Phoenix Pro), which
     * increases peak power by ~15% on supported devices (see
     * hardware#traits#SupportsFOC). Set to false to use trapezoidal commutation.
     *
     * FOC improves motor performance by leveraging torque (current) control.
     * However, this may be inconvenient for applications that require specifying
     * duty cycle or voltage. CTR-Electronics has developed a hybrid method that
     * combines the performances gains of FOC while still allowing applications to
     * provide duty cycle or voltage demand. This not to be confused with simple
     * sinusoidal control or phase voltage control which lacks the performance
     * gains.
     *
     * - Default Value: true
     *
     */
    bool EnableFOC = true;
    /**
     * \brief Feedforward to apply in fractional units between -1 and +1. This is
     * added to the output of the onboard feedforward terms.
     *
     * - Minimum Value: -1.0
     * - Maximum Value: 1.0
     * - Default Value: 0.0
     * - Units: fractional
     *
     */
    wpi::units::scalar_t FeedForward = 0.0;
    /**
     * \brief Select which gains are applied by selecting the slot. Use the
     * configuration api to set the gain values for the selected slot before
     * enabling this feature. Slot must be within [0,2].
     *
     * - Minimum Value: 0
     * - Maximum Value: 2
     * - Default Value: 0
     *
     */
    int Slot = 0;
    /**
     * \brief Set to true to static-brake the rotor when output is zero (or within
     * deadband). Set to false to use the NeutralMode configuration setting
     * (default). This flag exists to provide the fundamental behavior of this
     * control when output is zero, which is to provide 0V to the motor.
     *
     * - Default Value: false
     *
     */
    bool OverrideBrakeDurNeutral = false;
    /**
     * \brief Set to true to force forward limiting. This allows users to use other
     * limit switch sensors connected to robot controller. This also allows use of
     * active sensors that require external power.
     *
     * - Default Value: false
     *
     */
    bool LimitForwardMotion = false;
    /**
     * \brief Set to true to force reverse limiting. This allows users to use other
     * limit switch sensors connected to robot controller. This also allows use of
     * active sensors that require external power.
     *
     * - Default Value: false
     *
     */
    bool LimitReverseMotion = false;
    /**
     * \brief Set to true to ignore hardware limit switches and the
     * LimitForwardMotion and LimitReverseMotion parameters, instead allowing
     * motion.
     *
     * This can be useful on mechanisms such as an intake/feeder, where a limit
     * switch stops motion while intaking but should be ignored when feeding to a
     * shooter.
     *
     * The hardware limit faults and Forward/ReverseLimit signals will still report
     * the values of the limit switches regardless of this parameter.
     *
     * - Default Value: false
     *
     */
    bool IgnoreHardwareLimits = false;
    /**
     * \brief Set to true to ignore software limits, instead allowing motion.
     *
     * This can be useful when calibrating the zero point of a mechanism such as an
     * elevator.
     *
     * The software limit faults will still report the values of the software limits
     * regardless of this parameter.
     *
     * - Default Value: false
     *
     */
    bool IgnoreSoftwareLimits = false;
    /**
     * \brief Set to true to delay applying this control request until a Timesync®
     * boundary (requires Phoenix Pro and CANivore). This eliminates the impact of
     * nondeterministic network delays in exchange for a larger but deterministic
     * control latency.
     *
     * This requires setting the ControlTimesyncFreqHz config in MotorOutputConfigs.
     * Additionally, when this is enabled, the UpdateFreqHz of this request should
     * be set to 0 Hz.
     *
     * - Default Value: false
     *
     */
    bool UseTimesync = false;
    /**
     * \brief CAN FD control request parameters to manage dynamic current limits.
     * Dynamic current limiting is only active while the device is running this
     * control request.
     *
     * These parameters are ignored on CAN 2.0B.
     *
     * - Default Value: params::FDCurrentLimitsParams{}
     *
     */
    params::FDCurrentLimitsParams FDCurrentLimits = params::FDCurrentLimitsParams{};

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
     * \brief Requests Motion Magic® to target a final velocity using a motion
     *        profile. This allows smooth transitions between velocity set points.
     *        Users can optionally provide a duty cycle feedforward.
     *
     * \details Motion Magic® Velocity produces a motion profile in real-time while
     *          attempting to honor the specified Acceleration and (optional) Jerk.
     *          This control mode does not use the CruiseVelocity, Expo_kV, or
     *          Expo_kA configs.
     *
     *          If the specified acceleration is zero, the Acceleration under Motion
     *          Magic® configuration parameter is used instead. This allows for
     *          runtime adjustment of acceleration for advanced users. Jerk is also
     *          specified in the Motion Magic® persistent configuration values. If
     *          Jerk is set to zero, Motion Magic® will produce a trapezoidal
     *          acceleration profile.
     *
     *          Target velocity can also be changed on-the-fly and Motion Magic®
     *          will do its best to adjust the profile. This control mode is duty
     *          cycle based, so relevant closed-loop gains will use fractional duty
     *          cycle for the numerator:  +1.0 represents full forward output.
     *
     * \param Velocity Target velocity to drive toward in rotations per second. This
     *                 can be changed on-the fly.
     */
    constexpr MotionMagicVelocityDutyCycle(wpi::units::turns_per_second_t Velocity) : ControlRequest{},
        Velocity{std::move(Velocity)}
    {}

    constexpr ~MotionMagicVelocityDutyCycle() override {}

    /**
     * \brief Gets the name of this control request.
     *
     * \returns Name of the control request
     */
    constexpr std::string_view GetName() const override
    {
        return "MotionMagicVelocityDutyCycle";
    }

    /**
     * \brief Modifies this Control Request's Velocity parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Target velocity to drive toward in rotations per second. This can be changed
     * on-the fly.
     *
     * - Minimum Value: -4000.0
     * - Maximum Value: 4000.0
     * - Units: rotations per second
     *
     *
     * \param newVelocity Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithVelocity(wpi::units::turns_per_second_t newVelocity)
    {
        Velocity = std::move(newVelocity);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's Acceleration parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * This is the absolute Acceleration to use generating the profile. If this
     * parameter is zero, the Acceleration persistent configuration parameter is
     * used instead. Acceleration is in rotations per second squared. If nonzero,
     * the signage does not matter as the absolute value is used.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 2000.0
     * - Default Value: 0.0
     * - Units: rotations per second²
     *
     *
     * \param newAcceleration Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithAcceleration(wpi::units::turns_per_second_squared_t newAcceleration)
    {
        Acceleration = std::move(newAcceleration);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's EnableFOC parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Set to true to use FOC commutation (requires Phoenix Pro), which increases
     * peak power by ~15% on supported devices (see hardware#traits#SupportsFOC).
     * Set to false to use trapezoidal commutation.
     *
     * FOC improves motor performance by leveraging torque (current) control.
     * However, this may be inconvenient for applications that require specifying
     * duty cycle or voltage. CTR-Electronics has developed a hybrid method that
     * combines the performances gains of FOC while still allowing applications to
     * provide duty cycle or voltage demand. This not to be confused with simple
     * sinusoidal control or phase voltage control which lacks the performance
     * gains.
     *
     * - Default Value: true
     *
     *
     * \param newEnableFOC Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithEnableFOC(bool newEnableFOC)
    {
        EnableFOC = std::move(newEnableFOC);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's FeedForward parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Feedforward to apply in fractional units between -1 and +1. This is added to
     * the output of the onboard feedforward terms.
     *
     * - Minimum Value: -1.0
     * - Maximum Value: 1.0
     * - Default Value: 0.0
     * - Units: fractional
     *
     *
     * \param newFeedForward Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithFeedForward(wpi::units::scalar_t newFeedForward)
    {
        FeedForward = std::move(newFeedForward);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's Slot parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Select which gains are applied by selecting the slot. Use the configuration
     * api to set the gain values for the selected slot before enabling this
     * feature. Slot must be within [0,2].
     *
     * - Minimum Value: 0
     * - Maximum Value: 2
     * - Default Value: 0
     *
     *
     * \param newSlot Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithSlot(int newSlot)
    {
        Slot = std::move(newSlot);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's OverrideBrakeDurNeutral parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Set to true to static-brake the rotor when output is zero (or within
     * deadband). Set to false to use the NeutralMode configuration setting
     * (default). This flag exists to provide the fundamental behavior of this
     * control when output is zero, which is to provide 0V to the motor.
     *
     * - Default Value: false
     *
     *
     * \param newOverrideBrakeDurNeutral Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithOverrideBrakeDurNeutral(bool newOverrideBrakeDurNeutral)
    {
        OverrideBrakeDurNeutral = std::move(newOverrideBrakeDurNeutral);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's LimitForwardMotion parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Set to true to force forward limiting. This allows users to use other limit
     * switch sensors connected to robot controller. This also allows use of active
     * sensors that require external power.
     *
     * - Default Value: false
     *
     *
     * \param newLimitForwardMotion Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithLimitForwardMotion(bool newLimitForwardMotion)
    {
        LimitForwardMotion = std::move(newLimitForwardMotion);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's LimitReverseMotion parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Set to true to force reverse limiting. This allows users to use other limit
     * switch sensors connected to robot controller. This also allows use of active
     * sensors that require external power.
     *
     * - Default Value: false
     *
     *
     * \param newLimitReverseMotion Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithLimitReverseMotion(bool newLimitReverseMotion)
    {
        LimitReverseMotion = std::move(newLimitReverseMotion);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's IgnoreHardwareLimits parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Set to true to ignore hardware limit switches and the LimitForwardMotion and
     * LimitReverseMotion parameters, instead allowing motion.
     *
     * This can be useful on mechanisms such as an intake/feeder, where a limit
     * switch stops motion while intaking but should be ignored when feeding to a
     * shooter.
     *
     * The hardware limit faults and Forward/ReverseLimit signals will still report
     * the values of the limit switches regardless of this parameter.
     *
     * - Default Value: false
     *
     *
     * \param newIgnoreHardwareLimits Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithIgnoreHardwareLimits(bool newIgnoreHardwareLimits)
    {
        IgnoreHardwareLimits = std::move(newIgnoreHardwareLimits);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's IgnoreSoftwareLimits parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Set to true to ignore software limits, instead allowing motion.
     *
     * This can be useful when calibrating the zero point of a mechanism such as an
     * elevator.
     *
     * The software limit faults will still report the values of the software limits
     * regardless of this parameter.
     *
     * - Default Value: false
     *
     *
     * \param newIgnoreSoftwareLimits Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithIgnoreSoftwareLimits(bool newIgnoreSoftwareLimits)
    {
        IgnoreSoftwareLimits = std::move(newIgnoreSoftwareLimits);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's UseTimesync parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Set to true to delay applying this control request until a Timesync® boundary
     * (requires Phoenix Pro and CANivore). This eliminates the impact of
     * nondeterministic network delays in exchange for a larger but deterministic
     * control latency.
     *
     * This requires setting the ControlTimesyncFreqHz config in MotorOutputConfigs.
     * Additionally, when this is enabled, the UpdateFreqHz of this request should
     * be set to 0 Hz.
     *
     * - Default Value: false
     *
     *
     * \param newUseTimesync Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithUseTimesync(bool newUseTimesync)
    {
        UseTimesync = std::move(newUseTimesync);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's FDCurrentLimits parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * CAN FD control request parameters to manage dynamic current limits. Dynamic
     * current limiting is only active while the device is running this control
     * request.
     *
     * These parameters are ignored on CAN 2.0B.
     *
     * - Default Value: params::FDCurrentLimitsParams{}
     *
     *
     * \param newFDCurrentLimits Parameter to modify
     * \returns Itself
     */
    constexpr MotionMagicVelocityDutyCycle &WithFDCurrentLimits(params::FDCurrentLimitsParams newFDCurrentLimits)
    {
        FDCurrentLimits = std::move(newFDCurrentLimits);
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
    constexpr MotionMagicVelocityDutyCycle &WithUpdateFreqHz(wpi::units::hertz_t newUpdateFreqHz)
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

