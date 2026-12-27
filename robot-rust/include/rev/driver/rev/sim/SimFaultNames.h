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

namespace rev::sim {

/*
 * Fault bit names, in the order SparkBase::Faults unpacks them. This table has
 * to stay in step with that constructor -- if a bit is added there, add it
 * here. A raw 0x0044 in the GUI tells a student nothing; "Sensor" and
 * "ESC EEPROM" tell them where to look.
 */
inline constexpr const char* kFaultNames[] = {
    "Other",        // 0x01
    "Motor Type",   // 0x02
    "Sensor",       // 0x04
    "CAN",          // 0x08
    "Temperature",  // 0x10
    "Gate Driver",  // 0x20
    "ESC EEPROM",   // 0x40
    "Firmware",     // 0x80
};
inline constexpr int kFaultCount =
    static_cast<int>(sizeof(kFaultNames) / sizeof(kFaultNames[0]));

/// The first set fault bit's name, or nullptr if none are set. Shares
/// kFaultNames with the GUI's fault list rather than carrying a second
/// mapping that could drift from it.
inline const char* FirstActiveFaultName(uint16_t bits) {
    if (bits == 0) {
        return nullptr;
    }
    for (int i = 0; i < kFaultCount; i++) {
        if ((bits & (1u << i)) != 0) {
            return kFaultNames[i];
        }
    }
    // Set, but only in bits this build has no name for. Saying so beats
    // reporting no fault at all.
    return "an unrecognized firmware fault";
}

}  // namespace rev::sim
