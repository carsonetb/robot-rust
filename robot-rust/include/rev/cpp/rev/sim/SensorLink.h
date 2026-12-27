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

#include <stdexcept>

namespace rev::sim {

/// A rule that drives one simulated sensor from another quantity of the same
/// device, every simulated millisecond: an external encoder that follows the
/// motor through a gear ratio, say, or a limit switch that closes past a
/// position. Set a device's links with SparkSim::SetSensorLinks().
///
/// Links run only while REVLib is driving the device itself. A device whose
/// robot code calls SparkSim::Iterate() supplies its own sensor values, and
/// its links are ignored.
class SensorLink {
public:
    /// What a link reads. The primary encoder is where the motor is, from
    /// its plant, every millisecond; the rest are what the device reports.
    enum class Source {
        kPrimaryPosition = 0,  ///< the motor's position, rotations
        kPrimaryVelocity = 1,  ///< the motor's velocity, RPM
        kAppliedOutput = 2,    ///< duty cycle, -1 to 1
        kBusVoltage = 3,       ///< volts
        kMotorCurrent = 4,     ///< amps
        kSetpoint = 5,         ///< the closed-loop setpoint, in its own unit,
                               ///< as status 8 reports it: 0 until robot
                               ///< code reads the setpoint
    };

    /// What a link drives. The secondary encoder is the alternate encoder on
    /// a SPARK MAX and the external encoder on a SPARK Flex; both names mean
    /// the same sensor.
    enum class Target {
        kAlternateEncoderPosition = 0,  ///< rotations
        kExternalEncoderPosition = 0,   ///< rotations
        kAlternateEncoderVelocity = 1,  ///< RPM
        kExternalEncoderVelocity = 1,   ///< RPM
        kAbsoluteEncoderPosition = 2,   ///< rotations
        kAbsoluteEncoderVelocity = 3,   ///< RPM
        kAnalogVoltage = 4,             ///< volts
        kForwardLimit = 5,              ///< pressed or not
        kReverseLimit = 6,              ///< pressed or not
    };

    /// How the source becomes the target. The values match the simulator's
    /// own.
    enum class Kind {
        kLinear = 0,     ///< target = source * scale + offset
        kWhenAbove = 1,  ///< pressed while source > threshold
        kWhenBelow = 2,  ///< pressed while source < threshold
    };

    /// `target` = `source` * `scale` + `offset`. For every target but the
    /// limit switches.
    static SensorLink Linear(Source source, Target target, double scale,
                             double offset = 0.0) {
        if (IsLimitSwitch(target)) {
            throw std::invalid_argument(
                "SensorLink::Linear drives a numeric sensor; use WhenAbove or "
                "WhenBelow for a limit switch");
        }
        return SensorLink{source, target, Kind::kLinear, scale, offset};
    }

    /// The limit switch `target` is pressed while `source` is above
    /// `threshold`.
    static SensorLink WhenAbove(Source source, Target target,
                                double threshold) {
        CheckLimitSwitch(target);
        return SensorLink{source, target, Kind::kWhenAbove, threshold, 0.0};
    }

    /// The limit switch `target` is pressed while `source` is below
    /// `threshold`.
    static SensorLink WhenBelow(Source source, Target target,
                                double threshold) {
        CheckLimitSwitch(target);
        return SensorLink{source, target, Kind::kWhenBelow, threshold, 0.0};
    }

    Source GetSource() const { return m_source; }
    Target GetTarget() const { return m_target; }
    Kind GetKind() const { return m_kind; }
    /// Linear links only; 1 otherwise.
    double GetScale() const { return m_kind == Kind::kLinear ? m_value : 1.0; }
    /// Linear links only; 0 otherwise.
    double GetOffset() const { return m_offset; }
    /// WhenAbove and WhenBelow links only; 0 otherwise.
    double GetThreshold() const {
        return m_kind == Kind::kLinear ? 0.0 : m_value;
    }

    bool operator==(const SensorLink&) const = default;

private:
    SensorLink(Source source, Target target, Kind kind, double value,
               double offset)
        : m_source{source},
          m_target{target},
          m_kind{kind},
          m_value{value},
          m_offset{offset} {}

    static bool IsLimitSwitch(Target target) {
        return target == Target::kForwardLimit ||
               target == Target::kReverseLimit;
    }
    static void CheckLimitSwitch(Target target) {
        if (!IsLimitSwitch(target)) {
            throw std::invalid_argument(
                "SensorLink::WhenAbove and WhenBelow drive a limit switch; use "
                "Linear for a numeric sensor");
        }
    }

    Source m_source;
    Target m_target;
    Kind m_kind;
    double m_value;  ///< the scale, or the threshold
    double m_offset;
};

}  // namespace rev::sim
