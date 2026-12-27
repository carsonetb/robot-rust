/*
 * Copyright (c) 2018-2026 REV Robotics
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of REV Robotics nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#pragma once

#include <atomic>

#include <wpi/hardware/bus/CANPort.hpp>

#include "rev/ConfigureTypes.h"
#include "rev/REVLibError.h"
#include "rev/SparkClosedLoopController.h"
#include "rev/SparkLowLevel.h"
#include "rev/SparkRelativeEncoder.h"
#include "rev/SparkSoftLimit.h"
#include "rev/util/Signal.h"

// Defined in HIL tester source
class ConfigBase;

namespace rev::spark {

class SparkBaseConfig;

class SparkBase : public SparkLowLevel {
    friend class SparkExtended;
    friend class SparkMax;
    friend class SparkFlex;
    friend class SparkLite;
    friend class SparkLimitSwitch;
    friend class SparkSoftLimit;
    friend class SparkRelativeEncoder;
    friend class SparkMaxAlternateEncoder;
    friend class SparkAbsoluteEncoder;
    friend class SparkSim;
    friend class SparkClosedLoopController;

    // Defined in HIL tester source
    friend class ::ConfigBase;

public:
    enum class IdleMode { kCoast = 0, kBrake = 1 };

    enum class SoftLimitDirection { kForward, kReverse };

    enum class ResetMode { kNoResetSafeParameters, kResetSafeParameters };

    enum class PersistMode { kNoPersistParameters, kPersistParameters };

    struct Faults {
        bool other{};
        bool motorType{};
        bool sensor{};
        bool can{};
        bool temperature{};
        bool gateDriver{};
        bool escEeprom{};
        bool firmware{};
        int rawBits{};

        Faults() = default;

        explicit Faults(uint16_t faults) {
            rawBits = faults;
            other = (faults & 0x1) != 0;
            motorType = (faults & 0x2) != 0;
            sensor = (faults & 0x4) != 0;
            can = (faults & 0x8) != 0;
            temperature = (faults & 0x10) != 0;
            gateDriver = (faults & 0x20) != 0;
            escEeprom = (faults & 0x40) != 0;
            firmware = (faults & 0x80) != 0;
        }
    };

    struct Warnings {
        bool brownout{};
        bool overcurrent{};
        bool escEeprom{};
        bool extEeprom{};
        bool sensor{};
        bool stall{};
        bool hasReset{};
        bool other{};
        int rawBits{};

        Warnings() = default;

        explicit Warnings(uint16_t warnings) {
            rawBits = warnings;
            brownout = (warnings & 0x1) != 0;
            overcurrent = (warnings & 0x2) != 0;
            escEeprom = (warnings & 0x4) != 0;
            extEeprom = (warnings & 0x8) != 0;
            sensor = (warnings & 0x10) != 0;
            stall = (warnings & 0x20) != 0;
            hasReset = (warnings & 0x40) != 0;
            other = (warnings & 0x80) != 0;
        }
    };

    /**
     * Closes the SPARK motor controller
     */
    ~SparkBase() override = default;

    /**** Speed Controller Interface ****/
    /**
     * Sets the throttle of the motor controller.
     *
     * @param throttle The throttle where -1 indicates full reverse and 1
     *     indicates full forward.
     */
    void SetThrottle(double throttle) override;

    /**
     * Sets the voltage output of the SpeedController.  This is equivalent to
     * a call to SetReference(output, SparkBase::ControlType::kVoltage). The
     * behavior of this call differs slightly from the WPILib documentation for
     * this call since the device internally sets the desired voltage (not a
     * compensation value). That means that this *can* be a 'set-and-forget'
     * call.
     *
     * @param output The voltage to output.
     */
    void SetVoltage(wpi::units::volt_t output) override;

    /**
     * Gets the throttle of the motor controller.
     *
     * @return The throttle where -1 represents full reverse and 1 represents
     * full forward.
     */
    double GetThrottle() const override;

    /**
     * Common interface for inverting direction of a speed controller.
     *
     * This call has no effect if the controller is a follower. To invert
     * a follower, see the follow() method.
     *
     * @param isInverted The state of inversion, true is inverted.
     * @deprecated Use SparkBaseConfig.Inverted() with Configure() instead
     */
    [[deprecated("Use SparkBaseConfig.Inverted() with Configure() instead")]]
    void SetInverted(bool isInverted) override;

    /**
     * Common interface for returning the inversion state of a speed controller.
     *
     * This call has no effect if the controller is a follower.
     *
     * @return isInverted The state of inversion, true is inverted.
     * @deprecated Use SparkBaseConfigAccessor.GetInverted() via
     * SparkMax.configAccessor or SparkFlex.configAccessor instead
     */
    [[deprecated(
        "Use SparkBaseConfigAccessor.GetInverted() via SparkMax.configAccessor "
        "or SparkFlex.configAccessor instead")]]
    bool GetInverted() const override;

    /**
     * Stops the motor by setting its throttle to 0, until a new setpoint is
     * sent.
     */
    void StopMotor();

    /* ***** Extended Functions ****** */

    /**
     * Set the configuration for the SPARK.
     *
     * <p>If @c resetMode is ResetMode::kResetSafeParameters, this
     * method will reset safe writable parameters to their default values before
     * setting the given configuration. The following parameters will not be
     * reset by this action: CAN ID, Motor Type, Idle Mode, PWM Input Deadband,
     * and Duty Cycle Offset.
     *
     * <p>If @c persistMode is PersistMode::kPersistParameters, this
     * method will save all parameters to the SPARK's non-volatile memory after
     * setting the given configuration. This will allow parameters to persist
     * across power cycles.
     *
     * @param config The desired SPARK configuration
     * @param resetMode Whether to reset safe parameters before setting the
     * configuration
     * @param persistMode Whether to persist the parameters after setting the
     * configuration
     * @return REVLibError::kOk if successful
     */
    virtual REVLibError Configure(SparkBaseConfig& config,
                                  rev::ResetMode resetMode,
                                  rev::PersistMode persistMode);

    /**
     * Set the configuration for the SPARK without waiting for a response.
     *
     * <p>If @c resetMode is ResetMode::kResetSafeParameters, this
     * method will reset safe writable parameters to their default values before
     * setting the given configuration. The following parameters will not be
     * reset by this action: CAN ID, Motor Type, Idle Mode, PWM Input Deadband,
     * and Duty Cycle Offset.
     *
     * <p>If @c persistMode is PersistMode::kPersistParameters, this
     * method will save all parameters to the SPARK's non-volatile memory after
     * setting the given configuration. This will allow parameters to persist
     * across power cycles.
     *
     * <p>NOTE: The configuration is checked before this method returns. If it
     * is invalid for this device, nothing is sent and the error is returned.
     * Otherwise this method immediately returns REVLibError::kOk and the
     * action will be done in the background. Any errors that occur will be
     * reported to the driver station.
     *
     * @param config The desired SPARK configuration
     * @param resetMode Whether to reset safe parameters before setting the
     * configuration
     * @param persistMode Whether to persist the parameters after setting the
     * configuration
     * @return REVLibError::kOk, or the error if the configuration is invalid
     * for this device (such as REVLibError::kParamUnsupportedByDevice)
     * @see Configure()
     */
    virtual REVLibError ConfigureAsync(SparkBaseConfig& config,
                                       rev::ResetMode resetMode,
                                       rev::PersistMode persistMode);

    /**
     * Returns an object for interfacing with the encoder connected to the
     * encoder pins or front port of the SPARK MAX or the motor interface of the
     * SPARK Flex.
     */
    SparkRelativeEncoder& GetEncoder();

    /**
     * Returns an object for interfacing with the integrated Closed Loop
     * Controller.
     */
    SparkClosedLoopController& GetClosedLoopController();

    /**
     * Returns an object for interfacing with the forward soft limit.
     */
    SparkSoftLimit& GetForwardSoftLimit();

    /**
     * Returns an object for interfacing with the reverse soft limit.
     */
    SparkSoftLimit& GetReverseSoftLimit();

    /**
     * Resume follower mode if the SPARK has a valid follower mode config.
     *
     * <p>NOTE: Follower mode will start automatically upon configuring follower
     * mode. If the SPARK experiences a power cycle and has follower mode
     * configured, follower mode will automatically restart. This method is only
     * useful after PauseFollowerMode() has been called.
     *
     * @return REVLibError::kOk if successful
     */
    rev::REVLibError ResumeFollowerMode();

    /**
     * Resume follower mode if the SPARK has a valid follower
     * mode config without waiting for a response.
     *
     * <p>NOTE: Follower mode will start automatically upon configuring follower
     * mode. If the SPARK experiences a power cycle and has follower mode
     * configured, follower mode will automatically restart. This method is only
     * useful after PauseFollowerMode() has been called.
     *
     * <p>NOTE: This method will immediately return REVLibError::kOk and the
     * action will be done in the background. Any errors that occur will be
     * reported to the driver station.
     *
     * @return REVLibError::kOk
     * @see ResumeFollowerMode()
     */
    rev::REVLibError ResumeFollowerModeAsync();

    /**
     * Pause follower mode.
     *
     * <p>NOTE: If the SPARK experiences a power cycle and has follower mode
     * configured, follower mode will automatically restart.
     *
     * @return REVLibError::kOk if successful
     */
    rev::REVLibError PauseFollowerMode();

    /**
     * Pause follower mode without waiting for a response.
     *
     * <p>NOTE: If the SPARK experiences a power cycle and has follower mode
     * configured, follower mode will automatically restart.
     *
     * <p>NOTE: This method will immediately return REVLibError::kOk and the
     * action will be done in the background. Any errors that occur will be
     * reported to the driver station.
     *
     * @return REVLibError::kOk
     * @see PauseFollowerMode()
     */
    rev::REVLibError PauseFollowerModeAsync();

    /**
     * Returns whether the controller is following another controller
     *
     * @return Signal containing True if this device is following another
     * controller false otherwise
     */
    rev::util::Signal<bool> IsFollower() const;

    /**
     * Get whether the SPARK has one or more active faults.
     *
     * @return Signal containing true if there is an active fault
     * @see GetFaults()
     */

    rev::util::Signal<bool> HasActiveFault() const;

    /**
     * Get whether the SPARK has one or more sticky faults.
     *
     * @return Signal containing true if there is a sticky fault
     * @see GetStickyFaults()
     */
    rev::util::Signal<bool> HasStickyFault() const;

    /**
     * Get whether the SPARK has one or more active warnings.
     *
     * @return Signal containing true if there is an active warning
     * @see GetWarnings()
     */
    rev::util::Signal<bool> HasActiveWarning() const;

    /**
     * Get whether the SPARK has one or more sticky warnings.
     *
     * @return Signal containing true if there is a sticky warning
     * @see GetStickyWarnings()
     */
    rev::util::Signal<bool> HasStickyWarning() const;

    /**
     * Get the active faults that are currently present on the SPARK. Faults
     * are fatal errors that prevent the motor from running.
     *
     * @return Signal containing each fault and their active value
     */
    rev::util::Signal<Faults> GetFaults() const;

    /**
     * Get the sticky faults that were present on the SPARK at one point
     * since the sticky faults were last cleared. Faults are fatal errors
     * that prevent the motor from running.
     *
     * <p>Sticky faults can be cleared with SparkBase::ClearFaults().
     *
     * @return Signal containing each fault and their sticky value
     */
    rev::util::Signal<Faults> GetStickyFaults() const;

    /**
     * Get the active warnings that are currently present on the SPARK.
     * Warnings are non-fatal errors.
     *
     * @return Signal containing each warning and their active value
     */
    rev::util::Signal<Warnings> GetWarnings() const;

    /**
     * Get the sticky warnings that were present on the SPARK at one point
     * since the sticky warnings were last cleared. Warnings are non-fatal
     * errors.
     *
     * <p>Sticky warnings can be cleared with SparkBase::clearFaults().
     *
     * @return Signal containing each warning and their sticky value
     */
    rev::util::Signal<Warnings> GetStickyWarnings() const;

    /**
     * Returns the voltage fed into the motor controller.
     *
     * @return Signal containing the bus voltage
     */
    rev::util::Signal<double> GetBusVoltage() const;

    /**
     * Returns motor controller's output duty cycle.
     *
     * @return Signal containing the applied output duty cycle
     */
    rev::util::Signal<double> GetAppliedOutput() const;

    /**
     * Returns motor controller's output current in Amps.
     *
     * @return Signal containing the output current in Amps
     */
    rev::util::Signal<double> GetOutputCurrent() const;

    /**
     * Returns the motor temperature in Celsius.
     *
     * @return Signal containing the motor temperature in Celsius
     */
    rev::util::Signal<double> GetMotorTemperature() const;

    /**
     * Clears all sticky faults.
     */
    REVLibError ClearFaults();

    /**
     * Sets the timeout duration for waiting for CAN responses from the device.
     *
     * @param milliseconds The timeout in milliseconds.
     */
    REVLibError SetCANTimeout(int milliseconds);

    /**
     * All device errors are tracked on a per thread basis for all
     * devices in that thread. This is meant to be called
     * immediately following another call that has the possibility
     * of throwing an error to validate if an  error has occurred.
     *
     * @return the last error that was generated.
     */
    REVLibError GetLastError();

protected:
    // Only used for Get() or Set() API
    double m_setpoint{0.0};

    /**
     * Create a new object to control a SPARK motor Controller
     *
     * @param canPort The CAN port this device is connected to.
     * @param deviceID The device ID.
     * @param type     The motor type connected to the controller. Brushless
     *                 motor wires must be connected to their matching
     *                 colors, and the hall sensor must be plugged in.
     *                 Brushed motors must be connected to the Red and Black
     *                 terminals only.
     * @param model    The model (kSparkMax, kSparkFlex or kSparkLite) of the
     *                 motor controller.
     */
    SparkBase(wpi::CANPort canPort, int deviceID, MotorType type,
              SparkModel model);

    // Used by the HIL tester
    SparkRelativeEncoder GetEncoderEvenIfAlreadyCreated();

    /**
     * Get the current motor interface for the SPARK.
     * @return
     */
    uint8_t GetMotorInterface();

    /**
     * Get the Model of this SPARK Device. Useful for determining if this
     * is a Flex, MAX, or other device
     *
     * @return the model of this device
     */
    SparkBase::SparkModel GetSparkModel();

protected:
    SparkRelativeEncoder m_RelativeEncoder;
    std::atomic<bool> m_relativeEncoderCreated{false};

    SparkClosedLoopController m_ClosedLoopController;
    std::atomic<bool> m_closedLoopControllerCreated{false};

    SparkSoftLimit m_ForwardSoftLimit;
    std::atomic<bool> m_forwardSoftLimitCreated{false};

    SparkSoftLimit m_ReverseSoftLimit;
    std::atomic<bool> m_reverseSoftLimitCreated{false};
};

}  // namespace rev::spark
