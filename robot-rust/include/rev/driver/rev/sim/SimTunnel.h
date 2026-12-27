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

#include <cstddef>
#include <functional>
#include <mutex>
#include <span>
#include <vector>

namespace rev::sim {

/// One CAN frame through the websocket's CAN tunnel.
struct TunnelFrame {
    uint8_t bus = 0;
    bool isRtr = false;
    uint8_t len = 0;
    uint32_t arbId = 0;
    /// When it crossed the wire, in the simulated CAN time base robot code's
    /// frames carry, in microseconds. Ignored on frames a client sends.
    uint64_t timestampUs = 0;
    uint8_t data[8] = {};
};

/// A frame on the wire is 24 bytes, little-endian, and a binary message holds
/// any number of them back to back:
///
///   0      bus
///   1      flags: bit 0 set for a remote (RTR) frame
///   2      data length, 0 to 8
///   3      reserved, 0
///   4-7    29-bit extended arbitration ID
///   8-15   timestamp, microseconds
///   16-23  data, unused bytes 0
inline constexpr size_t kTunnelRecordBytes = 24;

std::vector<uint8_t> EncodeTunnelFrames(std::span<const TunnelFrame> frames);
/// False, leaving `out` empty, if the message is not a whole number of valid
/// records.
bool DecodeTunnelFrames(std::span<const uint8_t> bytes,
                        std::vector<TunnelFrame>* out);

/// The CAN tunnel: an outside client as one more node on the simulated bus.
///
/// What a client sends is held until the next simulated millisecond and then
/// goes out like any device's transmission -- arbitrated and timed on the
/// wire under Realistic, at once under Instant -- so the devices and robot
/// code see it as traffic from another node. While anyone listens, every frame
/// that crosses the wire is kept for them, except the tunnel's own.
class SimTunnel {
public:
    /// Source ID of the tunnel's frames on the simulated bus.
    static constexpr int kSource = -2;
    /// Frames kept for listeners before the oldest are dropped, so a stalled
    /// client cannot grow memory without bound.
    static constexpr size_t kMaxOutbound = 16384;

    static SimTunnel& GetInstance();

    /// From a client, for the next simulated millisecond.
    void Enqueue(std::span<const TunnelFrame> frames);
    /// What clients sent since the last call. The simulation's tick takes it.
    std::vector<TunnelFrame> TakeInbound();

    /// A frame crossed the wire.
    void OnWire(int busId, int sourceId, uint32_t arbId, const uint8_t* data,
                uint8_t len, bool isRtr, uint64_t timestampUs);
    void AddListener();
    void RemoveListener();
    std::vector<TunnelFrame> TakeOutbound();
    /// Called, from the simulation's thread, when outbound frames are waiting
    /// and none were before. The websocket wakes its own thread with it.
    void SetOutboundNotifier(std::function<void()> notifier);

    SimTunnel(const SimTunnel&) = delete;
    SimTunnel& operator=(const SimTunnel&) = delete;

private:
    SimTunnel() = default;

    std::mutex m_mutex;
    std::vector<TunnelFrame> m_inbound;
    std::vector<TunnelFrame> m_outbound;
    int m_listeners = 0;
    std::function<void()> m_notifier;
};

}  // namespace rev::sim

extern "C" {
/// Puts encoded frames on the bus as the tunnel does. Returns how many, or -1
/// for a malformed message.
int c_SIM_Tunnel_Send(const uint8_t* bytes, int length);
/// For tests: listen as a client would, and read what was kept, encoded.
/// Returns the bytes written; a call with capacity 0 reports how many wait.
void c_SIM_Tunnel_ListenForTest(bool listen);
int c_SIM_Tunnel_ReadForTest(uint8_t* out, int capacity);
}  // extern "C"
