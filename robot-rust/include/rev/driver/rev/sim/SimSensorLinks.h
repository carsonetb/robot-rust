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

#if defined(_WIN32) || defined(__APPLE__) || \
    (defined(__linux__) && !defined(__FRC_ROBORIO__))

#include <stdint.h>

#include <string>
#include <vector>

#include <wpi/util/json.hpp>

namespace rev::sim {

/// A quantity a link can read.
enum class LinkSource {
    kPrimaryPosition = 0,
    kPrimaryVelocity = 1,
    kAppliedOutput = 2,
    kBusVoltage = 3,
    kMotorCurrent = 4,
    kSetpoint = 5,
    kCount
};

/// A sensor a link can drive.
enum class LinkTarget {
    kAltEncoderPosition = 0,
    kAltEncoderVelocity = 1,
    kDutyCyclePosition = 2,
    kDutyCycleVelocity = 3,
    kAnalogVoltage = 4,
    kForwardLimit = 5,
    kReverseLimit = 6,
    kCount
};

/// How the source is turned into the target's value.
enum class LinkOp {
    /// target = source * scale + offset. For the numeric sensors.
    kScaleOffset = 0,
    /// For the limit switches, which are booleans: target = source > threshold,
    /// and so on. `scale` carries the threshold; `offset` is unused.
    kGreaterThan = 1,
    kLessThan = 2,
    kCount
};

const char* LinkSourceName(LinkSource source);
const char* LinkTargetName(LinkTarget target);
/// True when the target is a boolean, so the editor offers comparisons rather
/// than a scale and offset.
bool LinkTargetIsBoolean(LinkTarget target);

/// One rule: a target sensor, the quantity it follows, and the arithmetic
/// between them.
struct LinkRule {
    LinkTarget target = LinkTarget::kAltEncoderPosition;
    LinkSource source = LinkSource::kPrimaryPosition;
    LinkOp op = LinkOp::kScaleOffset;
    double scale = 1.0;
    double offset = 0.0;
    /// Where the editor drew this link's node. Carried here rather than in the
    /// window because it has to persist with the rule it belongs to.
    float nodeX = 0.0f;
    float nodeY = 0.0f;
};

/// The set of rules attached to one device.
///
/// Rules are evaluated once per tick, in order, and only for devices REVLib is
/// driving itself. A device whose robot code calls iterate() supplies its own
/// sensor values, and quietly overwriting them from here would make the user's
/// own physics silently wrong.
class SensorLinkSet {
public:
    const std::vector<LinkRule>& Links() const { return m_links; }
    std::vector<LinkRule>& Links() { return m_links; }

    /// Serialises to a form that round-trips exactly.
    ///
    /// Floats go through %.17g, which is enough decimal digits to recover any
    /// double bit-for-bit. Anything shorter loses the low bits, and a gear
    /// ratio that comes back as 8.3333330154 rather than what was typed is the
    /// kind of thing that gets blamed on the simulator years later. Uses no
    /// ',', ';' or
    /// '|', since all three delimit the layers this is embedded in.
    std::string Serialize() const;
    void Deserialize(const std::string& text);

    /// As a JSON array, one object per rule, with sources, targets and
    /// operations by name rather than number.
    wpi::util::json ToJson() const;
    /// Replaces the rules with those in `array`. Rules naming something
    /// unknown are skipped.
    void FromJson(const wpi::util::json& array);

private:
    std::vector<LinkRule> m_links;
};

}  // namespace rev::sim

#endif
