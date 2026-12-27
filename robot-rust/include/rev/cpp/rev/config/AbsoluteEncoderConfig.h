/*
 * Copyright (c) 2024-2026 REV Robotics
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

#include "rev/config/BaseConfig.h"
#include "rev/config/EncoderPreset.h"

namespace rev::spark {

class AbsoluteEncoderConfig : public BaseConfig {
public:
    AbsoluteEncoderConfig() = default;
    ~AbsoluteEncoderConfig() override = default;

    AbsoluteEncoderConfig(const AbsoluteEncoderConfig&) = default;
    AbsoluteEncoderConfig& operator=(const AbsoluteEncoderConfig&) = delete;
    AbsoluteEncoderConfig(AbsoluteEncoderConfig&&) noexcept = delete;
    AbsoluteEncoderConfig& operator=(AbsoluteEncoderConfig&&) noexcept = delete;

    /**
     * Applies the settings of a known encoder model to this config.
     *
     * <p>Sets the start and end pulse widths. Settings the preset does not
     * cover remain unchanged.
     *
     * @param preset The encoder model to apply
     * @return The updated AbsoluteEncoderConfig for method chaining
     */
    AbsoluteEncoderConfig& Apply(rev::EncoderPreset preset);

    /**
     * Applies settings from another AbsoluteEncoderConfig to this one.
     *
     * <p>Settings in the provided config will overwrite existing values in
     * this object. Settings not specified in the provided config remain
     * unchanged.
     *
     * @param config The AbsoluteEncoderConfig to copy settings from
     * @return The updated AbsoluteEncoderConfig for method chaining
     */
    AbsoluteEncoderConfig& Apply(AbsoluteEncoderConfig& config);

    /**
     * Configures the data port to use the absolute encoder, which is
     * specifically required for SPARK MAX.
     *
     * <p>NOTE: This method is only necessary when using an absolute encoder
     * with a SPARK MAX without configuring any of its settings
     *
     * <p>IMPORTANT: SPARK MAX does not support using an absolute encoder in
     * conjunction with an alternate encoder.
     *
     * @return The modified AbsoluteEncoderConfig object for method
     * chaining
     */
    AbsoluteEncoderConfig& SetSparkMaxDataPortConfig();

    /**
     * Set the phase of the absolute encoder so that it is in phase with the
     * motor itself.
     *
     * @param inverted The phase of the encoder
     * @return The modified AbsoluteEncoderConfig object for method
     * chaining
     */
    AbsoluteEncoderConfig& Inverted(bool inverted);

    /**
     * Set the zero offset of the absolute encoder, the position that is
     * reported as zero.
     *
     * <p>The zero offset is specified as the reported position of the
     * encoder in the desired zero position as if the zero offset was set to
     * 0 and inverted was set to false.
     *
     * @param offset The zero offset in the range [0, 1)
     * @return The modified AbsoluteEncoderConfig object for method
     * chaining
     */
    AbsoluteEncoderConfig& ZeroOffset(double offset);

    /**
     * Set the average sampling depth of the absolute encoder. This is a bit
     * size and should be either 1, 2, 4, 8, 16, 32, 64, or 128 (default).
     *
     * @param depth The average sampling depth of 1, 2, 4, 8, 16, 32, 64, or
     * 128
     * @return The modified AbsoluteEncoderConfig object for method
     * chaining
     */
    AbsoluteEncoderConfig& AverageDepth(int depth);

    /**
     * Set the length of the start pulse for this encoder. This pulse will
     * be treated as the 0.0 position.
     *
     * @param startPulseUs The minimum high pulse in microseconds
     * @return The modified AbsoluteEncoderConfig object for method
     * chaining
     */
    AbsoluteEncoderConfig& StartPulseUs(double startPulseUs);

    /**
     * Set the length of the end pulse for this encoder. This pulse will be
     * treated as the 1.0 position.
     *
     * @param endPulseUs The minimum low pulse in microseconds
     * @return The modified AbsoluteEncoderConfig object for method
     * chaining
     */
    AbsoluteEncoderConfig& EndPulseUs(double endPulseUs);

    /**
     * Set whether to enable zero-centering for the absolute encoder. If
     * enabled, the position will be reported in the range (-0.5, 0.5], instead
     * of the default range [0, 1), assuming the default units of rotations.
     *
     * @param zeroCentered Whether to enable zero centering
     * @return The modified AbsoluteEncoderConfig object for method
     * chaining
     *
     * @deprecated Use RangeOffset() instead: RangeOffset(0.0) replaces
     * ZeroCentered(true) and RangeOffset(0.5) replaces ZeroCentered(false).
     * This function will be completely removed after the 2027 season.
     */
    [[deprecated(
        "Use RangeOffset(0.0) instead of ZeroCentered(true), or "
        "RangeOffset(0.5) instead of ZeroCentered(false).")]]
    AbsoluteEncoderConfig& ZeroCentered(bool zeroCentered);

    /**
     * Set the offset of the center of the range, about zero, of the
     * absolute encoder. Moves the range between (-1, 0] and [0, 1),
     * instead of the default range [0, 1), assuming the default units of
     * rotations.
     *
     * offset = -0.5 -> range = (-1.0, 0.0]
     * offset =  0.0 -> range = (-0.5, 0.5]
     * offset = +0.5 -> range = [ 0.0, 1.0) <- default
     *
     * @param offset Fraction of a rotation [-0.5, 0.5] to shift from 0
     * @return The modified AbsoluteEncoderConfig object for method
     * chaining
     */
    AbsoluteEncoderConfig& RangeOffset(double offset);
};

}  // namespace rev::spark
