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

#include "rev/config/SparkBaseConfig.h"

namespace rev::spark {

/**
 * Config for a SPARK Lite motor controller.
 */
class SparkLiteConfig : public SparkBaseConfig {
public:
    SparkLiteConfig() = default;
    ~SparkLiteConfig() override = default;

    SparkLiteConfig(const SparkLiteConfig&) = delete;
    SparkLiteConfig& operator=(const SparkLiteConfig&) = delete;
    SparkLiteConfig(SparkLiteConfig&&) noexcept = delete;
    SparkLiteConfig& operator=(SparkLiteConfig&&) noexcept = delete;

    using SparkBaseConfig::Apply;

    /**
     * Applies settings from a SparkBaseConfig to this one.
     *
     * <p>Use this to apply the settings that every SPARK supports from a
     * SparkMaxConfig or a SparkFlexConfig to this SparkLiteConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The SparkBaseConfig to copy settings from
     * @return The updated SparkLiteConfig for method chaining
     */
    SparkLiteConfig& Apply(SparkBaseConfig& config) override;

    /**
     * Applies settings from another  SparkLiteConfig to this one,
     * including all of its nested configurations.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The SparkLiteConfig to copy settings from
     * @return The updated SparkLiteConfig for method chaining
     */
    SparkLiteConfig& Apply(SparkLiteConfig& config);

    /**
     * Applies the settings of a known motor model to this config.
     *
     * <p>Sets the smart current limit, and the advance commutation for motors
     * that need one. Settings the preset does not cover remain unchanged.
     *
     * @param preset The motor model to apply
     * @return The updated SparkLiteConfig for method chaining
     */
    SparkLiteConfig& Apply(MotorPreset preset) override;

    /**
     * Applies settings from an EncoderConfig to this SparkLiteConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The EncoderConfig to copy settings from
     * @return The updated SparkLiteConfig for method chaining
     */
    SparkLiteConfig& Apply(EncoderConfig& config) override;

    /**
     * Applies settings from a ClosedLoopConfig to this SparkLiteConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The ClosedLoopConfig to copy settings from
     * @return The updated SparkLiteConfig for method chaining
     */
    SparkLiteConfig& Apply(ClosedLoopConfig& config) override;

    /**
     * Applies settings from a SignalsConfig to this SparkLiteConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The SignalsConfig to copy settings from
     * @return The updated SparkLiteConfig for method chaining
     */
    SparkLiteConfig& Apply(SignalsConfig& config) override;

    /**
     * Applies settings from a SoftLimitConfig to this SparkLiteConfig.
     *
     * <p>Settings in the provided config will overwrite existing values in this
     * object. Settings not specified in the provided config remain unchanged.
     *
     * @param config The SoftLimitConfig to copy settings from
     * @return The updated SparkLiteConfig for method chaining
     */
    SparkLiteConfig& Apply(SoftLimitConfig& config) override;

    std::string Flatten() override;
};  // class SparkLiteConfig

}  // namespace rev::spark
