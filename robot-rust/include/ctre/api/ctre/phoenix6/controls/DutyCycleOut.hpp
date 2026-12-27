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
#include <wpi/units/dimensionless.hpp>

namespace ctre {
namespace phoenix6 {
namespace controls {

/**
 * Request a specified motor duty cycle.
 *
 * This control mode will output a proportion of the supplied voltage which is supplied by the user.
 */
class DutyCycleOut final : public ControlRequest {
    ctre::phoenix::StatusCode SendRequest(const char *network, uint32_t deviceHash, std::shared_ptr<ControlRequest> &req) const override;

public:
    /**
     * \brief Proportion of supply voltage to apply in fractional units between -1
     * and +1
     *
     * - Minimum Value: -1.0
     * - Maximum Value: 1.0
     * - Units: fractional
     *
     */
    wpi::units::scalar_t Output;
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
     * \brief Request a specified motor duty cycle.
     *
     * \details This control mode will output a proportion of the supplied voltage
     *          which is supplied by the user.
     *
     * \param Output Proportion of supply voltage to apply in fractional units
     *               between -1 and +1
     */
    constexpr DutyCycleOut(wpi::units::scalar_t Output) : ControlRequest{},
        Output{std::move(Output)}
    {}

    constexpr ~DutyCycleOut() override {}

    /**
     * \brief Gets the name of this control request.
     *
     * \returns Name of the control request
     */
    constexpr std::string_view GetName() const override
    {
        return "DutyCycleOut";
    }

    /**
     * \brief Modifies this Control Request's Output parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Proportion of supply voltage to apply in fractional units between -1 and +1
     *
     * - Minimum Value: -1.0
     * - Maximum Value: 1.0
     * - Units: fractional
     *
     *
     * \param newOutput Parameter to modify
     * \returns Itself
     */
    constexpr DutyCycleOut &WithOutput(wpi::units::scalar_t newOutput)
    {
        Output = std::move(newOutput);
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
    constexpr DutyCycleOut &WithEnableFOC(bool newEnableFOC)
    {
        EnableFOC = std::move(newEnableFOC);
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
    constexpr DutyCycleOut &WithOverrideBrakeDurNeutral(bool newOverrideBrakeDurNeutral)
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
    constexpr DutyCycleOut &WithLimitForwardMotion(bool newLimitForwardMotion)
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
    constexpr DutyCycleOut &WithLimitReverseMotion(bool newLimitReverseMotion)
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
    constexpr DutyCycleOut &WithIgnoreHardwareLimits(bool newIgnoreHardwareLimits)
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
    constexpr DutyCycleOut &WithIgnoreSoftwareLimits(bool newIgnoreSoftwareLimits)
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
    constexpr DutyCycleOut &WithUseTimesync(bool newUseTimesync)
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
    constexpr DutyCycleOut &WithFDCurrentLimits(params::FDCurrentLimitsParams newFDCurrentLimits)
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
    constexpr DutyCycleOut &WithUpdateFreqHz(wpi::units::hertz_t newUpdateFreqHz)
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

