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

#ifndef FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SIM_SPARKRELATIVEENCODERSIM_H_
#define FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SIM_SPARKRELATIVEENCODERSIM_H_

#include <string>

#include <wpi/hal/SimDevice.h>
#include <wpi/simulation/SimDeviceSim.hpp>

#include "rev/SparkBase.h"
#include "rev/SparkFlex.h"
#include "rev/SparkLite.h"
#include "rev/SparkMax.h"
#include "rev/sim/SensorNoise.h"

namespace rev::spark {

class SparkRelativeEncoderSim {
public:
    explicit SparkRelativeEncoderSim(SparkMax* motor);
    explicit SparkRelativeEncoderSim(SparkFlex* motor);
    explicit SparkRelativeEncoderSim(SparkLite* motor);

    void SetPosition(double position);
    double GetPosition() const;

    void SetVelocity(double velocity);

    /// While SparkSim::iterate() is driving the device this tracks the velocity
    /// handed to that call, which is the state the simulated firmware was
    /// given. Note that this is a change: it previously reported the internally
    /// filtered velocity -- hall-sensor noise and moving average applied --
    /// rather than the input. The filtered value is still what the device
    /// reports through spark.GetEncoder().GetVelocity().
    double GetVelocity() const;

    void iterate(double velocity, double dt);

    /// Sets how this primary encoder's position departs from the truth, every
    /// simulated millisecond, before the firmware sees it. Takes noise in any
    /// angle unit. Starts at SensorNoise::ByDefault().
    template <class Unit>
    void SetNoise(const rev::sim::SensorNoise<Unit>& noise) {
        static_assert(wpi::units::traits::is_angle_unit<Unit>::value,
                      "an encoder's noise is an angle");
        rev::sim::detail::SetSensorNoise(m_spark, 0, noise.GetConfig());
    }
    /// How this primary encoder's position departs from the truth.
    rev::sim::SensorNoise<wpi::units::turn_t> GetNoise() const {
        return rev::sim::SensorNoise<wpi::units::turn_t>::FromConfig(
            rev::sim::detail::GetSensorNoise(m_spark, 0));
    }

private:
    void SetupSimDevice();

    wpi::hal::SimDouble m_position;
    wpi::hal::SimDouble m_velocity;
    SparkBase* m_spark;
    std::string simDeviceName;
};

}  // namespace rev::spark

#endif  // FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SIM_SPARKRELATIVEENCODERSIM_H_
