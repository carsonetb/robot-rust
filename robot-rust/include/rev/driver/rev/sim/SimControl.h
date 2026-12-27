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

#include <string>
#include <string_view>

namespace rev::sim::control {

/// The control channel's protocol version, in every hello. Bumped when a
/// method changes in a way an existing client would misread.
inline constexpr int kProtocolVersion = 1;

/// Handles one control-channel request and returns its response, both JSON
/// text. A request is {"id": ..., "method": "...", "params": {...}}; the
/// response echoes the id with either "result" or "error" {"code", "message"}.
/// Every method calls the public simulation API, so a client can do nothing
/// robot code cannot. "tunnel.open" and "tunnel.close" belong to the websocket
/// connection and are answered there, not here.
std::string Handle(std::string_view request);

/// The message a client gets as it connects: {"type": "hello", "protocol",
/// "revlib", "wpilib"}.
std::string Hello();

/// {"type": "event", "event": "deviceAdded" or "deviceRemoved", "bus",
/// "canId"}, sent to every client as devices come and go.
std::string DeviceEvent(const char* event, int bus, int canId);

}  // namespace rev::sim::control

extern "C" {
/// Handle(), for tests and other languages. Runs the request once, writes as
/// much of the response as fits (NUL-terminated) and returns its full length,
/// so a result of capacity or more means it was cut short.
int c_SIM_Control_Handle(const char* request, char* out, int capacity);
}  // extern "C"
