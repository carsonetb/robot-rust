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

#ifndef FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SIM_SPARKANALOGSENSORSIM_H_
#define FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SIM_SPARKANALOGSENSORSIM_H_

#include <string>

#include <wpi/hal/SimDevice.h>
#include <wpi/simulation/SimDeviceSim.hpp>

#include "rev/SparkExtended.h"
#include "rev/sim/SensorNoise.h"

namespace rev::spark {

class SparkAnalogSensorSim {
public:
    explicit SparkAnalogSensorSim(SparkExtended* motor);

    void SetVoltage(double voltage);
    double GetVoltage() const;

    /// What the device derives from the voltage, from its status frames.
    double GetPosition() const;
    double GetVelocity() const;

    /// Sets how this analog sensor's voltage departs from the truth, every
    /// simulated millisecond, before the firmware sees it. Takes noise in any
    /// voltage unit. Starts at SensorNoise::ByDefault().
    template <class Unit>
    void SetNoise(const rev::sim::SensorNoise<Unit>& noise) {
        static_assert(wpi::units::traits::is_voltage_unit<Unit>::value,
                      "an analog sensor's noise is a voltage");
        rev::sim::detail::SetSensorNoise(m_spark, 3, noise.GetConfig());
    }
    /// How this analog sensor's voltage departs from the truth.
    rev::sim::SensorNoise<wpi::units::volt_t> GetNoise() const {
        return rev::sim::SensorNoise<wpi::units::volt_t>::FromConfig(
            rev::sim::detail::GetSensorNoise(m_spark, 3));
    }

private:
    void SetupSimDevice();

    wpi::hal::SimDouble m_voltage;
    wpi::hal::SimDouble m_position;
    wpi::hal::SimDouble m_velocity;
    SparkExtended* m_spark;
    std::string simDeviceName;
};

}  // namespace rev::spark

#endif  // FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SIM_SPARKANALOGSENSORSIM_H_
