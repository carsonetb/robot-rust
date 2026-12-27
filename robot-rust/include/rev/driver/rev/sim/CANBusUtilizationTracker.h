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

#include <deque>
#include <functional>
#include <map>
#include <mutex>
#include <vector>

namespace rev::sim {

/// Tracks every CAN frame crossing the firmware sim boundary and reports
/// per-bus load against a 1 Mbps bus.
class CANBusUtilizationTracker {
public:
    static CANBusUtilizationTracker& GetInstance();

    void RecordFrame(int busId, int deviceId, uint8_t dataLen, bool isTx);
    /// A frame whose exact length on the wire, bit stuffing included, is
    /// already known (SimCANBus::FrameBits).
    void RecordBits(int busId, int deviceId, int bitsOnWire);

    float GetBusUtilization(int busId);
    float GetDeviceContribution(int busId, int deviceId);
    std::vector<int> GetActiveBusIds();

    void SetClockForTest(std::function<double()> clock);
    void ResetForTest();

    /// Restores the simulated-time clock installed by the
    /// constructor. Call this at the end of any test that used
    /// SetClockForTest() with a lambda capturing a local/stack variable --
    /// otherwise the singleton keeps a dangling reference to that variable
    /// after the test function returns.
    void ResetClockForTest();

    CANBusUtilizationTracker(const CANBusUtilizationTracker&) = delete;
    CANBusUtilizationTracker& operator=(const CANBusUtilizationTracker&) =
        delete;

private:
    CANBusUtilizationTracker();

    /// Standard CAN 2.0 per-frame overhead: SOF, arbitration, control, CRC,
    /// ACK, EOF, and IFS.
    static constexpr int kFrameOverheadBits = 47;
    static constexpr float kBusBitsPerSecond = 1'000'000.0f;
    static constexpr double kWindowSeconds = 1.0;

    struct FrameRecord {
        double timestamp;
        int bitsOnWire;
        int deviceId;
    };

    void PruneLocked(int busId, double now);
    void TrimLocked(std::deque<FrameRecord>& records);

    /// About 1.5 s of a saturated 1 Mbps bus at the shortest frame length.
    static constexpr size_t kMaxRecordsPerBus = 16384;

    std::mutex m_mutex;
    std::map<int, std::deque<FrameRecord>> m_busRecords;
    std::function<double()> m_clock;
};

}  // namespace rev::sim

// C-linkage entry points for the test suite. symbols.txt (the allow-list
// that controls what REVLibDriver exports on every platform -- see
// PrivateExportsGenerationTask, which emits a Windows .def EXPORTS list and
// a Unix linker version-script from the same name list) has no reliable way
// to name a C++ mangled symbol: MSVC and Itanium ABI decorate names
// differently, and one text file feeds both. Test code that needs to reach
// CANBusUtilizationTracker across the REVLibDriver shared-library boundary
// must therefore go through plain C functions like these, not the C++ API
// directly.
extern "C" {
void c_SIM_CANBusUtilizationTracker_ResetForTest(void);
void c_SIM_CANBusUtilizationTracker_ResetClockForTest(void);
void c_SIM_CANBusUtilizationTracker_SetTestTime(double seconds);
void c_SIM_CANBusUtilizationTracker_RecordFrame(int busId, int deviceId,
                                                uint8_t dataLen, bool isTx);
float c_SIM_CANBusUtilizationTracker_GetBusUtilization(int busId);
float c_SIM_CANBusUtilizationTracker_GetDeviceContribution(int busId,
                                                           int deviceId);
/// Writes up to maxCount active bus IDs into outBusIds and returns the true
/// count (which may exceed maxCount).
int c_SIM_CANBusUtilizationTracker_GetActiveBusIds(int* outBusIds,
                                                   int maxCount);
}  // extern "C"

#endif
