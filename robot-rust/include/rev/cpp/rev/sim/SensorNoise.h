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

#include <functional>
#include <type_traits>
#include <utility>

#include <wpi/units/angle.hpp>
#include <wpi/units/voltage.hpp>

namespace rev::spark {
class SparkBase;
}  // namespace rev::spark

namespace rev::sim {

/// What kind of noise a SensorNoise is. The values match the simulator's own.
enum class SensorNoiseMode {
    kByDefault = 0,  ///< follow the global default
    kOff = 1,        ///< none, even when noise is on by default
    kGaussian = 2,   ///< zero-mean Gaussian
    kCustom = 3,     ///< a function of the true reading
};

/// SensorNoise without its unit, as the simulator takes it.
struct SensorNoiseConfig {
    SensorNoiseMode mode = SensorNoiseMode::kByDefault;
    /// In the sensor's base unit: rotations, or volts.
    double stdDev = 0.0;
    std::function<double(double)> fn;
};

/// How a simulated sensor's reading departs from the truth. Applied to what
/// the sensor produces, every simulated millisecond, before the firmware sees
/// it, so the device's own velocity estimate and closed-loop control see it as
/// they would on hardware.
///
/// `Unit` is the sensor's unit: any angle unit for an encoder, any voltage
/// unit for an analog sensor. Set it with a sensor sim's SetNoise(). The
/// default, ByDefault(), follows REVSim::Noise(): on with the simulation GUI,
/// off in headless runs.
template <class Unit>
class SensorNoise {
    static_assert(wpi::units::traits::is_angle_unit<Unit>::value ||
                      wpi::units::traits::is_voltage_unit<Unit>::value,
                  "SensorNoise is in an angle unit (encoders) or a voltage "
                  "unit (analog sensors)");

public:
    /// Zero-mean Gaussian noise with this standard deviation.
    static SensorNoise Gaussian(Unit stdDev) {
        SensorNoise noise;
        noise.m_config.mode = SensorNoiseMode::kGaussian;
        if constexpr (wpi::units::traits::is_angle_unit<Unit>::value) {
            noise.m_config.stdDev = wpi::units::turn_t{stdDev}.value();
        } else {
            noise.m_config.stdDev = wpi::units::volt_t{stdDev}.value();
        }
        if (noise.m_config.stdDev < 0) {
            noise.m_config.stdDev = -noise.m_config.stdDev;
        }
        return noise;
    }

    /// No noise, even when noise is on by default.
    static SensorNoise Off() {
        SensorNoise noise;
        noise.m_config.mode = SensorNoiseMode::kOff;
        return noise;
    }

    /// Follow the global default. Every sensor starts here.
    static SensorNoise ByDefault() { return SensorNoise{}; }

    /// Full freedom: `fn` takes the true reading and returns the one the
    /// sensor reports, as plain numbers in the sensor's own unit before
    /// conversion factors (rotations for encoders, volts for an analog
    /// sensor). Called every simulated millisecond on the simulation's thread.
    /// Not covered by REVSimNoise::SetSeed(): a function that draws random
    /// numbers should seed its own generator.
    static SensorNoise Custom(std::function<double(double)> fn) {
        SensorNoise noise;
        noise.m_config.mode = SensorNoiseMode::kCustom;
        noise.m_config.fn = std::move(fn);
        return noise;
    }

    /// Wraps a configuration read back from the simulator.
    static SensorNoise FromConfig(SensorNoiseConfig config) {
        SensorNoise noise;
        noise.m_config = std::move(config);
        return noise;
    }

    SensorNoiseMode GetMode() const { return m_config.mode; }
    /// The Gaussian standard deviation; zero for other modes.
    Unit GetStandardDeviation() const {
        if constexpr (wpi::units::traits::is_angle_unit<Unit>::value) {
            return Unit{wpi::units::turn_t{m_config.stdDev}};
        } else {
            return Unit{wpi::units::volt_t{m_config.stdDev}};
        }
    }
    const SensorNoiseConfig& GetConfig() const { return m_config; }

private:
    SensorNoiseConfig m_config;
};

namespace detail {
/// `sensor` is the simulator's sensor index; see the sensor sims.
void SetSensorNoise(rev::spark::SparkBase* spark, int sensor,
                    const SensorNoiseConfig& config);
SensorNoiseConfig GetSensorNoise(rev::spark::SparkBase* spark, int sensor);
}  // namespace detail

}  // namespace rev::sim
