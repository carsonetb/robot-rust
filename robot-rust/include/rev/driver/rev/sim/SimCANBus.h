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

#include <map>
#include <mutex>
#include <vector>

namespace rev::sim {

/// How faithfully the simulated CAN bus is modelled.
enum class BusFidelity {
    /// A frame is on every other node the moment it is sent. No latency, no
    /// arbitration, no bandwidth limit. What unit tests want: a test that
    /// asserts on applied output after a fixed number of iterations should not
    /// go flaky because a frame slipped a millisecond.
    kInstant = 0,
    /// Every frame a device transmits occupies the wire for exactly as many
    /// bits as it would on a 1 Mbps bus, in simulated time, and frames contend
    /// for the wire by arbitration ID. A frame reaches robot code and the
    /// other devices only once its last bit would have gone out, timestamped
    /// then; a saturated bus delays frames and, once a device's transmit
    /// queue is full, drops them -- all of which a real bus does and Instant
    /// hides.
    kRealistic = 1,
};

/// The simulated CAN wire, one per bus ID, clocked in simulated time.
///
/// This lives in the REVLib driver rather than the firmware simulator on
/// purpose. The firmware has no notion of a bus -- it sees a pair of FIFOs into
/// its own peripheral, exactly as the silicon does. Arbitration between devices
/// is a property of the wire they share, so it belongs to whatever owns the
/// wire, and that is this.
///
/// The bus advances a millisecond at a time, in step with the devices on it
/// (c_SIM_Spark_AutoTickAll). Under Realistic, what the devices transmitted
/// during a millisecond is offered here, transmitted in arbitration order from
/// whenever the wire is free, and handed back once complete. Robot code's own
/// frames are not scheduled: they reach the devices at once, so a blocking
/// call never waits on simulated time, and are charged to the wire so they
/// still hold everything else up. The ordering depends only on simulated time,
/// arbitration ID and source device, never on which thread ran first, so a
/// stepped run comes out the same every time.
class SimCANBus {
public:
    static SimCANBus& GetInstance();

    /// 1 Mbps, the FRC bus rate: one bit per microsecond.
    static constexpr uint64_t kMicrosecondsPerBit = 1;
    static constexpr uint64_t kMicrosecondsPerMillisecond = 1000;

    /// Source of a frame the robot controller sent, rather than a device.
    static constexpr int kRobotController = -1;

    /// Transmit buffers a device has. The STM32G4's FDCAN peripheral has three;
    /// a frame offered while all three are waiting for the wire is dropped, as
    /// the firmware's add-to-FIFO call fails on hardware.
    static constexpr size_t kDeviceTxBuffers = 3;
    /// The robot controller queues far deeper than a device can.
    static constexpr size_t kRobotControllerTxBuffers = 64;

    /// Bits the frame occupies on the wire, bit stuffing included: a CAN 2.0B
    /// extended data (or remote) frame, which is every frame on an FRC bus.
    /// Stuffing depends on the identifier, data and CRC, so it is computed
    /// rather than estimated, and is the same every time for the same frame.
    static int FrameBits(uint32_t arbId, const uint8_t* data, uint8_t len,
                         bool isRtr);

    /// Robot code's (or the user's) choice. Always wins over a default.
    void SetFidelity(BusFidelity fidelity);
    BusFidelity GetFidelity() const;

    /// A default, applied only if nothing has chosen a fidelity yet this run:
    /// Realistic when the sim GUI comes up, or whatever the user last left it
    /// at there. Without the GUI -- unit tests, headless simulation -- the bus
    /// stays Instant unless code asks otherwise.
    void ApplyDefaultFidelity(BusFidelity fidelity);

    /// One frame as it left the wire.
    struct Completed {
        int busId = 0;
        int sourceId = 0;
        uint32_t arbId = 0;
        bool isRtr = false;
        uint8_t len = 0;
        uint8_t data[8] = {};
        /// When its last bit went out, in simulated microseconds.
        uint64_t completedUs = 0;
    };

    /// Offers a frame to the wire, ready from `readyUs` -- the simulated time
    /// it was sent -- or the current bus time. Returns
    /// false under Instant, where the caller delivers it itself. Under
    /// Realistic returns true: the wire has it, and once it is ready either
    /// transmits it in turn or drops it for want of a free transmit buffer.
    bool Offer(int busId, int sourceId, uint32_t arbId, const uint8_t* data,
               uint8_t len, bool isRtr, uint64_t readyUs = kNow);

    /// For Offer: ready from the current bus time.
    static constexpr uint64_t kNow = ~0ULL;

    /// Charges the wire for a frame delivered without being scheduled --
    /// robot code's, which reaches the devices at once, and the devices'
    /// immediate replies to it. The wire is busy for its length from the
    /// current bus time or the end of whatever is ahead of it. Nothing under
    /// Instant.
    void Charge(int busId, uint32_t arbId, const uint8_t* data, uint8_t len,
                bool isRtr);

    /// Advances every bus by one millisecond of simulated time and returns
    /// the frames that finished within it, in completion order. Under Instant
    /// only the clock moves.
    std::vector<Completed> AdvanceMillisecond();

    /// Simulated time the buses have run up to, in microseconds.
    uint64_t ClockUs() const;

    /// Moves the bus clock forward to `us` if it has fallen at least a
    /// millisecond behind -- on first use, or after the simulation skipped
    /// time. Never moves it back.
    void CatchUpClock(uint64_t us);

    /// Moves the bus clock back to `us`, for simulated time that went
    /// backwards. What is waiting or in flight keeps its place relative to
    /// the clock, and the heartbeat falls due at once.
    void Rewind(uint64_t us);

    /// Whether the robot controller's 20 ms heartbeat is due at the current
    /// bus time; marks it sent if so.
    bool TakeHeartbeatDue();

    /// Discards frames a device has waiting that have not reached the wire,
    /// for a device that is going away. One already being transmitted
    /// finishes, as it would on hardware.
    void DropDevice(int busId, int deviceId);

    /// Frames waiting for or being transmitted on this bus. Under Instant,
    /// only what a switch from Realistic left, until the next step delivers
    /// it.
    size_t PendingCount(int busId) const;

    /// How far ahead of the bus clock the wire is already committed, in
    /// microseconds: the delay a frame offered now would see before it could
    /// start. Zero for an idle wire.
    uint64_t BacklogUs(int busId) const;

    /// Frames dropped on this bus because their sender's transmit buffers
    /// were all full.
    uint64_t DroppedCount(int busId) const;

    void ResetForTest();

    SimCANBus(const SimCANBus&) = delete;
    SimCANBus& operator=(const SimCANBus&) = delete;

private:
    SimCANBus() = default;

    void SetFidelityLocked(BusFidelity fidelity);

    struct Waiting {
        Completed frame;
        uint64_t readyUs = 0;
        int bits = 0;
        /// Breaks a tie between two frames from one source with one ID: the
        /// one offered first goes first.
        uint64_t sequence = 0;
        /// In a transmit buffer, competing for the wire. Decided once the
        /// frame becomes ready; see AdmitReadyFrames.
        bool admitted = false;
        bool dropped = false;
    };

    struct BusState {
        std::vector<Waiting> waiting;
        /// Started, in order of completion.
        std::vector<Completed> inFlight;
        /// When the wire is next free.
        uint64_t freeAtUs = 0;
        uint64_t dropped = 0;
    };

    void AdmitReadyFrames(BusState& bus, uint64_t endUs);

    mutable std::mutex m_mutex;
    std::map<int, BusState> m_buses;
    BusFidelity m_fidelity = BusFidelity::kInstant;
    /// Set by SetFidelity, so a default arriving later does not override it.
    bool m_fidelityChosen = false;
    uint64_t m_clockUs = 0;
    bool m_clockStarted = false;
    uint64_t m_nextHeartbeatUs = 0;
    uint64_t m_sequence = 0;
};

}  // namespace rev::sim

// C-linkage entry points, for the same reason CANBusUtilizationTracker has
// them: symbols.txt feeds both a Windows .def and a Unix version script from
// one name list, and a C++ mangled name cannot be written portably in either.
extern "C" {
/// 0 = Instant, 1 = Realistic. See rev::sim::BusFidelity.
void c_SIM_Bus_SetFidelity(int fidelity);
int c_SIM_Bus_GetFidelity(void);
/// Applies `fidelity` only if nothing has called c_SIM_Bus_SetFidelity yet.
void c_SIM_Bus_ApplyDefaultFidelity(int fidelity);
int c_SIM_Bus_GetPendingCount(int busId);
uint64_t c_SIM_Bus_GetBacklogUs(int busId);
uint64_t c_SIM_Bus_GetDroppedCount(int busId);
int c_SIM_Bus_FrameBits(uint32_t arbId, const uint8_t* data, uint8_t len,
                        bool isRtr);
/// For tests of the wire itself, without devices: offers a frame, and
/// advances the bus a millisecond, writing up to maxOut completed frames'
/// (arbId, completion time) pairs and returning how many completed.
bool c_SIM_Bus_OfferForTest(int busId, int sourceId, uint32_t arbId,
                            const uint8_t* data, uint8_t len);
int c_SIM_Bus_AdvanceForTest(uint32_t* outArbIds, uint64_t* outCompletedUs,
                             int maxOut);
uint64_t c_SIM_Bus_GetClockUs(void);
void c_SIM_Bus_ResetForTest(void);
}  // extern "C"

#endif
