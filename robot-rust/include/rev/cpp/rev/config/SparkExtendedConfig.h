/*
 * Copyright (c) 2026 REV Robotics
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

#include <string>

#include "rev/config/AbsoluteEncoderConfig.h"
#include "rev/config/AnalogSensorConfig.h"
#include "rev/config/LimitSwitchConfig.h"
#include "rev/config/SparkBaseConfig.h"

namespace rev::spark {

/**
 * Base class for the configs of SPARKs that have the extended feature set
 * (SPARK MAX and SPARK Flex): an absolute encoder input, an analog sensor
 * input and hardware limit switches.
 *
 * <p>This class cannot be instantiated. Use SparkMaxConfig or SparkFlexConfig.
 */
class SparkExtendedConfig : public SparkBaseConfig {
public:
    ~SparkExtendedConfig() override = default;

    SparkExtendedConfig& operator=(const SparkExtendedConfig&) = delete;
    SparkExtendedConfig(SparkExtendedConfig&&) noexcept = delete;
    SparkExtendedConfig& operator=(SparkExtendedConfig&&) noexcept = delete;

    using SparkBaseConfig::Apply;

    /**
     * Applies settings from another SparkExtendedConfig to this one,
     * including all of its nested configurations that SPARK MAX and SPARK
     * Flex have in common.
     *
     * <p>Use this to share settings between a SparkMaxConfig and a
     * SparkFlexConfig. The SPARK MAX alternate encoder and the SPARK Flex
     * external encoder settings are not copied.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The SparkExtendedConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    virtual SparkExtendedConfig& Apply(SparkExtendedConfig& config);

    /**
     * Applies settings from an AbsoluteEncoderConfig to this
     * SparkExtendedConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The AbsoluteEncoderConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    virtual SparkExtendedConfig& Apply(AbsoluteEncoderConfig& config);

    /**
     * Applies settings from an AnalogSensorConfig to this
     * SparkExtendedConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The AnalogSensorConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    virtual SparkExtendedConfig& Apply(AnalogSensorConfig& config);

    /**
     * Applies settings from a LimitSwitchConfig to this
     * SparkExtendedConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The LimitSwitchConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    virtual SparkExtendedConfig& Apply(LimitSwitchConfig& config);

    /**
     * Applies settings from a SoftLimitConfig to this SparkExtendedConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The SoftLimitConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    SparkExtendedConfig& Apply(SoftLimitConfig& config) override;

    /**
     * Applies settings from a SparkBaseConfig to this SparkExtendedConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The SparkBaseConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    SparkExtendedConfig& Apply(SparkBaseConfig& config) override;

    /**
     * Applies the settings of a known motor model to this config.
     *
     * <p>Sets the smart current limit, and the advance commutation for motors
     * that need one. Settings the preset does not cover remain unchanged.
     *
     * @param preset The motor model to apply
     * @return The updated SparkExtendedConfig for method chaining
     */
    SparkExtendedConfig& Apply(MotorPreset preset) override;

    /**
     * Applies settings from an EncoderConfig to this SparkExtendedConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The EncoderConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    SparkExtendedConfig& Apply(EncoderConfig& config) override;

    /**
     * Applies settings from a ClosedLoopConfig to this SparkExtendedConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The ClosedLoopConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    SparkExtendedConfig& Apply(ClosedLoopConfig& config) override;

    /**
     * Applies settings from a SignalsConfig to this SparkExtendedConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The SignalsConfig to copy settings from
     * @return The updated SparkExtendedConfig for method chaining
     */
    SparkExtendedConfig& Apply(SignalsConfig& config) override;

    /**
     * Sets the current limit in Amps.
     *
     * <p>The motor controller will reduce the controller voltage output to
     * avoid surpassing this limit. This limit is enabled by default and used
     * for brushless only. This limit is highly recommended when using the NEO
     * brushless motor.
     *
     * <p>The NEO Brushless Motor has a low internal resistance, which can mean
     * large current spikes that could be enough to cause damage to the motor
     * and controller. This current limit provides a smarter strategy to deal
     * with high current draws and keep the motor and controller operating in a
     * safe region.
     *
     * <p>This also sets the free limit to 0 and the limit RPM to 20000, so the
     * limit does not change with motor RPM.
     *
     * @param stallLimit The current limit in Amps.
     * @return The modified SparkExtendedConfig object for method chaining
     */
    SparkExtendedConfig& SmartCurrentLimit(int stallLimit) override;

    /**
     * Sets the current limit in Amps.
     *
     * <p>The motor controller will reduce the controller voltage output to
     * avoid surpassing this limit. This limit is enabled by default and used
     * for brushless only. This limit is highly recommended when using the NEO
     * brushless motor.
     *
     * <p>The NEO Brushless Motor has a low internal resistance, which can mean
     * large current spikes that could be enough to cause damage to the motor
     * and controller. This current limit provides a smarter strategy to deal
     * with high current draws and keep the motor and controller operating in a
     * safe region.
     *
     * <p>The controller can also limit the current based on the RPM of the
     * motor in a linear fashion to help with controllability in closed loop
     * control. For a response that is linear the entire RPM range leave limit
     * RPM at 0.
     *
     * @param stallLimit The current limit in Amps at 0 RPM.
     * @param freeLimit The current limit at free speed (5700RPM for NEO).
     * @param limitRpm RPM less than this value will be set to the stallLimit,
     * RPM values greater than limitRpm will scale linearly to freeLimit
     * @return The modified SparkExtendedConfig object for method chaining
     */
    SparkExtendedConfig& SmartCurrentLimit(int stallLimit, int freeLimit,
                                           int limitRpm = 20000);

    /**
     * Sets the secondary current limit in Amps.
     *
     * <p>The motor controller will disable the output of the controller briefly
     * if the current limit is exceeded to reduce the current. This limit is a
     * simplified 'on/off' controller. This limit is enabled by default but is
     * set higher than the default Smart Current Limit.
     *
     * <p>The time the controller is off after the current limit is reached is
     * determined by the parameter limitCycles, which is the number of PWM
     * cycles (20kHz). The recommended value is the default of 0 which is the
     * minimum time and is part of a PWM cycle from when the over current is
     * detected. This allows the controller to regulate the current close to the
     * limit value.
     *
     * <p>The total time is set by the equation <code>
     * t = (50us - t0) + 50us * limitCycles
     * t = total off time after over current
     * t0 = time from the start of the PWM cycle until over current is detected
     * </code>
     *
     * @param limit The current limit in Amps.
     * @param chopCycles The number of additional PWM cycles to turn the driver
     * off after overcurrent is detected.
     * @return The modified SparkExtendedConfig object for method chaining
     */
    SparkExtendedConfig& SecondaryCurrentLimit(double limit,
                                               int chopCycles = 0);

    // Pure virtual with a body: keeps this class abstract while letting
    // subclasses call SparkExtendedConfig::Flatten().
    std::string Flatten() override = 0;

    AbsoluteEncoderConfig absoluteEncoder;
    AnalogSensorConfig analogSensor;
    LimitSwitchConfig limitSwitch;

protected:
    SparkExtendedConfig() = default;
    SparkExtendedConfig(const SparkExtendedConfig&) = default;
};  // class SparkExtendedConfig

}  // namespace rev::spark
