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

#include <stdint.h>

#if defined(_WIN32) || defined(__APPLE__) || \
    (defined(__linux__) && !defined(__FRC_ROBORIO__))

#include <random>

namespace rev::sim {

/// The sensors noise applies to, by what each produces.
enum class NoiseSensor {
    kPrimaryEncoder = 0,    ///< position, rotations
    kAlternateEncoder = 1,  ///< alternate or external encoder position
    kAbsoluteEncoder = 2,   ///< duty-cycle encoder angle, rotations
    kAnalog = 3,            ///< analog sensor voltage, volts
};
inline constexpr int kNoiseSensorCount = 4;

enum class NoiseMode {
    kByDefault = 0,  ///< follow the global default
    kOff = 1,
    kGaussian = 2,
    kCustom = 3,
};

/// A custom noise function: takes the true reading and returns the one the
/// sensor reports, both in the sensor's own unit.
using NoiseFn = double (*)(void* context, double truth);
/// Frees a custom function's context once nothing will call it again.
using NoiseRelease = void (*)(void* context);

/// One sensor's noise and its random stream. Lives on its device; the tick
/// reads it under the device lock.
class SensorNoiseState {
public:
    SensorNoiseState() = default;
    SensorNoiseState(const SensorNoiseState&) = delete;
    SensorNoiseState& operator=(const SensorNoiseState&) = delete;
    ~SensorNoiseState() { ReleaseCustom(); }

    void Set(NoiseMode mode, double stdDev, NoiseFn fn, void* context,
             NoiseRelease release);
    NoiseMode Mode() const { return m_mode; }
    double StdDev() const { return m_stdDev; }

    /// The reading the sensor reports for `truth` this millisecond, while it
    /// changes at `ratePerSecond` (in the same unit per second).
    /// `defaultJitterSec` is what kByDefault means for this sensor while noise
    /// is on by default: timing jitter, in seconds, so the error is the rate
    /// times a random time and a sensor at rest reads steady. `streamKey`
    /// identifies the sensor for seeding.
    double Apply(double truth, double ratePerSecond, double defaultJitterSec,
                 uint64_t streamKey);

    /// Whether Apply could change anything, so the tick can skip rewriting a
    /// sensor nothing is perturbing.
    bool Active(double defaultJitterSec) const;

private:
    void ReleaseCustom();

    NoiseMode m_mode = NoiseMode::kByDefault;
    double m_stdDev = 0.0;
    NoiseFn m_fn = nullptr;
    void* m_context = nullptr;
    NoiseRelease m_release = nullptr;
    std::mt19937_64 m_rng;
    uint64_t m_seededGeneration = 0;  // 0: never seeded
};

/// Every sensor on one device.
struct DeviceNoise {
    SensorNoiseState sensors[kNoiseSensorCount];
};

/// The stream key for a sensor: its device's bus and CAN ID and which sensor,
/// so adding a device or sensor never shifts another's noise.
inline uint64_t NoiseStreamKey(int busId, int deviceId, NoiseSensor sensor) {
    return (static_cast<uint64_t>(busId) << 32) |
           (static_cast<uint64_t>(deviceId & 0xFF) << 8) |
           static_cast<uint64_t>(sensor);
}

/// The timing jitter, in seconds, kByDefault means for a sensor while noise is
/// on by default; zero when there is no default for it. `sparkModel` is a
/// c_Spark_SparkModel.
double DefaultNoiseJitterSec(NoiseSensor sensor, int sparkModel);

}  // namespace rev::sim

extern "C" {

/// What sensors left at their default do: noisy or not. Off until code or the
/// GUI turns it on; code's choice outranks the GUI's default.
void c_SIM_Noise_SetOnByDefault(bool on);
bool c_SIM_Noise_GetOnByDefault(void);
/// The GUI's default, ignored once code has chosen.
void c_SIM_Noise_ApplyDefaultOn(bool on);
/// Whether robot code has chosen, so the GUI shows its choice as fixed.
bool c_SIM_Noise_GetChosenByCode(void);

/// One seed for every built-in distribution. Changing it restarts every
/// sensor's stream. Robot code's, which outranks the GUI's and the saved one.
void c_SIM_Noise_SetSeed(uint64_t seed);
uint64_t c_SIM_Noise_GetSeed(void);
/// The GUI's, the websocket's or the saved seed, ignored once code has chosen.
void c_SIM_Noise_ApplyDefaultSeed(uint64_t seed);
/// Whether robot code has set the seed.
bool c_SIM_Noise_GetSeedChosenByCode(void);

/// Back to off, the default seed, and nobody having chosen.
void c_SIM_Noise_ResetForTest(void);

}  // extern "C"

#endif
