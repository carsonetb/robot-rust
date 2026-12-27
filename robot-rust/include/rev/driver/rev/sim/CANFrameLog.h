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

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <deque>
#include <mutex>

#include "rev/CANSparkFrames.h"

namespace rev::sim {

namespace detail {

struct FrameName {
    uint32_t id;
    const char* name;
};

/*
 * The frames worth naming: the ones someone watching this log is trying to
 * correlate. Anything else falls through to its raw arbitration ID, which is
 * more honest than inventing a label.
 */
inline constexpr FrameName kFrameNames[] = {
    {SPARK_STATUS_0_FRAME_ID, "Status 0"},
    {SPARK_STATUS_1_FRAME_ID, "Status 1"},
    {SPARK_STATUS_2_FRAME_ID, "Status 2"},
    {SPARK_STATUS_3_FRAME_ID, "Status 3"},
    {SPARK_STATUS_4_FRAME_ID, "Status 4"},
    {SPARK_STATUS_5_FRAME_ID, "Status 5"},
    {SPARK_STATUS_6_FRAME_ID, "Status 6"},
    {SPARK_STATUS_7_FRAME_ID, "Status 7"},
    {SPARK_DUTY_CYCLE_SETPOINT_FRAME_ID, "Duty Cycle Setpoint"},
    {SPARK_VELOCITY_SETPOINT_FRAME_ID, "Velocity Setpoint"},
    {SPARK_POSITION_SETPOINT_FRAME_ID, "Position Setpoint"},
    {SPARK_CURRENT_SETPOINT_FRAME_ID, "Current Setpoint"},
    {SPARK_VOLTAGE_SETPOINT_FRAME_ID, "Voltage Setpoint"},
    {SPARK_CLEAR_FAULTS_FRAME_ID, "Clear Faults"},
    {SPARK_IDENTIFY_FRAME_ID, "Identify"},
    {SPARK_ACK_FRAME_ID, "Ack"},
};

}  // namespace detail

/// Human-readable name for a known SPARK arbitration ID, or "" if unrecognized.
/// The device ID in the low 6 bits is ignored.
inline const char* DescribeFrameId(uint32_t frameId) {
    const uint32_t withoutDevice = frameId & ~0x3Fu;
    for (const detail::FrameName& candidate : detail::kFrameNames) {
        if ((candidate.id & ~0x3Fu) == withoutDevice) {
            return candidate.name;
        }
    }
    return "";
}

/// Bounded record of the frames crossing the firmware sim boundary for one
/// device. Bounded because a device transmits several status frames every
/// 20 ms and nobody is going to scroll back through an hour of them -- but the
/// last second or two is exactly what you want when a command is not taking
/// effect.
class CANFrameLog {
public:
    static constexpr size_t kMaxEntries = 1000;

    struct Entry {
        double timestamp;
        bool isTx;
        uint32_t arbId;
        uint8_t data[8];
        uint8_t dataLen;
    };

    // Defined inline, like SimStatusCache's accessors: the tests and the sim
    // driver both use this type directly, and a C++ mangled name cannot go in
    // symbols.txt without differing between the MSVC and Itanium ABIs.
    void Append(double timestamp, bool isTx, uint32_t arbId,
                const uint8_t* data, uint8_t dataLen) {
        Entry entry{};
        entry.timestamp = timestamp;
        entry.isTx = isTx;
        entry.arbId = arbId;
        entry.dataLen = (std::min)(dataLen, static_cast<uint8_t>(8));
        if (data != nullptr && entry.dataLen > 0) {
            std::memcpy(entry.data, data, entry.dataLen);
        }

        std::lock_guard<std::mutex> lock(m_mutex);
        if (isTx) {
            m_txCount++;
        } else {
            m_rxCount++;
        }
        m_entries.push_back(entry);
        // The counters deliberately keep counting past the window: "1000 shown
        // of 84213" is more useful than a total that silently stops.
        while (m_entries.size() > kMaxEntries) {
            m_entries.pop_front();
        }
    }

    void Clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_entries.clear();
        m_txCount = 0;
        m_rxCount = 0;
    }

    /// Returns a snapshot copy, so the GUI can iterate without holding the lock
    /// while it draws.
    std::deque<Entry> Entries() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_entries;
    }

    size_t TxCount() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_txCount;
    }

    size_t RxCount() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_rxCount;
    }

private:
    mutable std::mutex m_mutex;
    std::deque<Entry> m_entries;
    size_t m_txCount = 0;
    size_t m_rxCount = 0;
};

}  // namespace rev::sim

#endif
