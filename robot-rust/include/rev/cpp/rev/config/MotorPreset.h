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

#include <optional>

namespace rev::spark {

/**
 * A known motor model whose settings can be applied to any SPARK config with
 * Apply().
 */
enum class MotorPreset {
    /** REV Robotics - NEO Brushless Motor V1.1 */
    kREV_NEO,
    /** REV Robotics - NEO Brushless Motor 2.0 */
    kREV_NEO_2,
    /** REV Robotics - NEO 550 Brushless Motor */
    kREV_NEO_550,
    /** REV Robotics - NEO Vortex Brushless Motor */
    kREV_Vortex,
    /** CTRE - Minion: Standalone Brushless Motor */
    kCTRE_Minion,
};

/**
 * The settings a MotorPreset stands for. A setting with no value is left
 * unchanged when the preset is applied.
 */
struct MotorPresetSpec {
    int smartCurrentLimit;
    std::optional<double> advanceCommutation;
};

/**
 * Get the settings for a MotorPreset.
 *
 * @param preset The motor preset
 * @return The settings the preset stands for
 */
constexpr MotorPresetSpec GetMotorPresetSpec(MotorPreset preset) {
    switch (preset) {
        case MotorPreset::kREV_NEO:
        case MotorPreset::kREV_NEO_2:
            return {60, std::nullopt};
        case MotorPreset::kREV_NEO_550:
            return {15, std::nullopt};
        case MotorPreset::kREV_Vortex:
            return {80, std::nullopt};
        case MotorPreset::kCTRE_Minion:
            return {30, 120.0};
    }
    return {60, std::nullopt};
}

}  // namespace rev::spark
