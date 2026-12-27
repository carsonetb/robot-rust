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

#include <wpi/util/json.hpp>

extern "C" {

/// REVLib's simulator websocket: a JSON control channel over the simulation
/// API and a CAN tunnel onto the simulated bus. It listens in every desktop
/// simulation, from the first simulated SPARK, on port 5411 of localhost; a
/// client that connects turns on what the simulation GUI does, so it can stand
/// in for it. Settings from robot code win over revlibsim.json's "websocket"
/// section, which wins over the defaults; changing one while listening moves
/// the listener and keeps connected clients.
void c_SIM_WebSocket_SetPort(int port);
int c_SIM_WebSocket_GetPort(void);
/// Listen on every interface rather than localhost only. Off by default.
void c_SIM_WebSocket_SetAllowRemote(bool allow);
bool c_SIM_WebSocket_GetAllowRemote(void);
bool c_SIM_WebSocket_IsListening(void);
int c_SIM_WebSocket_GetClientCount(void);
/// The port actually bound, which differs from GetPort() only for port 0; 0
/// while not listening.
int c_SIM_WebSocket_GetBoundPort(void);
/// Starts listening if it is not yet. The first simulated SPARK calls it.
void c_SIM_WebSocket_EnsureStarted(void);

}  // extern "C"

namespace rev::sim {
/// revlibsim.json's "websocket" section: {"port", "allowRemote"}. Applied for
/// whatever robot code has not set.
void ApplyWebSocketFileConfig(const wpi::util::json& config);
}  // namespace rev::sim
