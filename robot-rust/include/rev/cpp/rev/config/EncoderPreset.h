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

namespace rev {

/**
 * A known encoder model whose settings can be applied to any encoder config
 * (primary, alternate, external, absolute, or detached) with Apply().
 */
enum class EncoderPreset {
    /** REV Robotics - Through Bore Encoder */
    kREV_ThroughBoreEncoder,
    /** REV Robotics - Through Bore Encoder V2 */
    kREV_ThroughBoreEncoderV2,
    /** REV Robotics - MAXSpline Encoder (via 6-pin JST or CAN) */
    kREV_MAXSplineEncoder,
};

/**
 * The settings an EncoderPreset stands for. Each encoder config applies only
 * the fields its interface uses: relative inputs use countsPerRevolution,
 * absolute inputs use the pulse widths, and detached encoders use all of them.
 */
struct EncoderPresetSpec {
    int countsPerRevolution;
    double startPulseUs;
    double endPulseUs;
    double periodUs;
};

/**
 * Get the settings for an EncoderPreset.
 *
 * @param preset The encoder preset
 * @return The settings the preset stands for
 */
constexpr EncoderPresetSpec GetEncoderPresetSpec(EncoderPreset preset) {
    switch (preset) {
        case EncoderPreset::kREV_ThroughBoreEncoderV2:
            return {8192, 3.88443797, 1.94221899, 1100.0};
        case EncoderPreset::kREV_ThroughBoreEncoder:
        case EncoderPreset::kREV_MAXSplineEncoder:
            break;
    }
    return {8192, 1.0, 1.0, 1100.0};
}

}  // namespace rev
