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
#include <map>
#include <mutex>
#include <utility>
#include <vector>

#include <wpi/hal/CAN.h>
#include <wpi/hal/CANAPITypes.h>

namespace rev::sim {

/// Puts the simulated firmware on WPILib's simulated CAN bus.
///
/// REVLib's driver talks to a SPARK the same way in simulation as on hardware:
/// HAL_CAN_SendMessage out, HAL_CAN_ReceiveMessage back. WPILib's simulated CAN
/// has no devices on it -- a send goes nowhere and a receive finds nothing --
/// so this registers the HAL's simulation callbacks and answers them from the
/// firmware simulator:
///
/// - A send that robot code waits on a reply to is delivered to the simulated
///   devices it addresses at once (c_SIM_Spark_DeliverHostFrame). A command
///   that gets no reply -- a setpoint, say -- is held until the devices next
///   step (TakeHeldFrames), so it lands at a point fixed by simulated time
///   rather than whenever the sending thread happened to run. Either is
///   repeated if it was sent with a period.
/// - Every frame a device transmits is posted to a per-ID mailbox, and a
///   receive takes the newest unread one, as the hardware HAL does. Open stream
///   sessions get a copy too.
/// - The same frames go into a per-bus log, which each device consumes when it
///   ticks: its own frames feed its status cache, everyone else's go into its
///   firmware -- the shared wire a follower listens to its leader on.
///
/// Lock order: this class's mutex is a leaf. Nothing here calls back into a
/// device while holding it, so CANSpark.cpp may call in while holding its own
/// device-list lock.
class SimCANBridge {
public:
    static SimCANBridge& GetInstance();

    /// One frame as it crossed the wire.
    struct Frame {
        uint64_t sequence = 0;
        /// Device number of the simulated device that transmitted it.
        int sourceDeviceId = 0;
        uint32_t arbId = 0;
        bool isRtr = false;
        uint8_t len = 0;
        uint8_t data[64] = {};
        /// When it finished crossing the wire, in the clock REVLib's driver
        /// times CAN with (REVLibDriver::getCANPacketBaseTime), in
        /// microseconds.
        uint64_t timestampUs = 0;
    };

    /// A frame robot code asked to have repeated.
    struct RepeatingFrame {
        int busId = 0;
        uint32_t arbId = 0;
        bool isRtr = false;
        uint8_t len = 0;
        uint8_t data[64] = {};
        int32_t periodMs = 0;
        uint64_t lastSentUs = 0;
    };

    /// Registers the HAL callbacks, once per process. Called when the first
    /// simulated device is created, so a program with no REV devices never
    /// touches WPILib's simulated CAN.
    void EnsureRegistered();

    /// Posts a frame that crossed the wire to its bus's log, and -- unless it
    /// is a reply to the simulator's own request, or the robot controller's
    /// own frame, neither of which robot code reads back -- to the mailbox and
    /// any open stream session it matches.
    ///
    /// `timestampUs` is when the frame finished crossing the wire; zero means
    /// now. Never later than now: REVLib's driver treats a frame from the
    /// future as stale.
    void Publish(int busId, int sourceDeviceId, uint32_t arbId,
                 const uint8_t* data, uint8_t len, bool robotVisible = true,
                 uint64_t timestampUs = 0, bool isRtr = false);

    /// The sequence number the next Publish on `busId` will get. A new device
    /// starts consuming from here, so it does not replay traffic from before it
    /// existed.
    uint64_t NextSequence(int busId);

    /// Appends every logged frame on `busId` from `cursor` onward to `out` and
    /// advances `cursor` past them. Frames already trimmed from the log are
    /// skipped.
    void Collect(int busId, uint64_t& cursor, std::vector<Frame>& out);

    /// A frame robot code sent that waits for the devices' next step.
    struct HeldFrame {
        int busId = 0;
        uint32_t arbId = 0;
        bool isRtr = false;
        uint8_t len = 0;
        uint8_t data[64] = {};
    };

    /// Everything held since the last call, in the order it was sent. Not by
    /// arbitration ID: each control mode has its own setpoint ID, so sorting
    /// would let an earlier position setpoint override a later duty-cycle one,
    /// where the roboRIO's transmit queue -- and so the device -- takes the
    /// last command last. Send order is fixed for any one thread.
    std::vector<HeldFrame> TakeHeldFrames();

    /// Frames held at most. Something steps the devices every robot cycle;
    /// this only bounds a program that sends without ever stepping them.
    static constexpr size_t kMaxHeldFrames = 4096;

    /// Repeating frames whose period has elapsed at `nowUs`, marked as sent.
    /// `nowUs` is simulated bus time, which can trail the time a frame was
    /// registered at by up to a robot cycle; such a frame is not yet due.
    std::vector<RepeatingFrame> TakeDueRepeatingFrames(uint64_t nowUs);

    /// For simulated time that went backwards: repeating frames restart their
    /// periods from `nowUs`, and nothing remembers a post or request from
    /// what is now the future.
    void Rewind(uint64_t nowUs);

    /// Forgets a SPARK that has been closed: its unread frames, when its frames
    /// were last posted and requested, and what robot code asked to have
    /// repeated to it. A device opened later on the same bus and CAN ID then
    /// starts clean, rather than reading the old device's last status or
    /// receiving its last setpoint.
    void DropDevice(int busId, int deviceId);
    /// Clears the mailbox, log, repeating frames and stream sessions. The HAL
    /// registration is kept.
    void ResetForTest();

    /// Log entries kept per bus. A device that has not ticked for longer than
    /// it takes the bus to post this many frames misses the oldest ones -- at
    /// the scale of a robot loop that is seconds of traffic.
    static constexpr size_t kMaxLogFrames = 8192;

private:
    SimCANBridge() = default;

    struct StreamSession {
        int busId = 0;
        uint32_t arbId = 0;
        uint32_t mask = 0;
        uint32_t maxMessages = 0;
        std::deque<Frame> frames;
    };

    struct BusLog {
        uint64_t nextSequence = 1;
        std::deque<Frame> frames;
    };

    static void OnSend(const char* name, void* param, int32_t busId,
                       uint32_t messageId, const HAL_CANMessage* message,
                       int32_t periodMs, int32_t* status);
    static void OnReceive(const char* name, void* param, int32_t busId,
                          uint32_t messageId, HAL_CANReceiveMessage* message,
                          int32_t* status);
    static void OnOpenStream(const char* name, void* param,
                             HAL_CANStreamHandle* streamHandle, int32_t busId,
                             uint32_t messageId, uint32_t messageIDMask,
                             uint32_t maxMessages, int32_t* status);
    static void OnCloseStream(const char* name, void* param,
                              HAL_CANStreamHandle sessionHandle);
    static void OnReadStream(const char* name, void* param,
                             HAL_CANStreamHandle sessionHandle,
                             HAL_CANStreamMessage* messages,
                             uint32_t messagesToRead, uint32_t* messagesRead,
                             int32_t* status);

    std::mutex m_mutex;
    bool m_registered = false;
    /// Newest unread frame per (bus, arbitration ID).
    std::map<std::pair<int, uint32_t>, Frame> m_mailbox;
    std::map<std::pair<int, uint32_t>, RepeatingFrame> m_repeating;
    std::map<HAL_CANStreamHandle, StreamSession> m_streams;
    HAL_CANStreamHandle m_nextStreamHandle = 1;
    std::map<int, BusLog> m_logs;
    std::deque<HeldFrame> m_held;
};

}  // namespace rev::sim

#endif
