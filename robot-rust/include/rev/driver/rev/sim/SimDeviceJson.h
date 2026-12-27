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

#include "rev/sim/CANSpark.h"

namespace rev::sim::device_json {

/// A simulated SPARK's configuration as JSON, in the shape revlibsim.json saves
/// and the websocket's control channel carries: "plant", "simulateHeating",
/// "noise" and "links". Read from the device, which is authoritative.
wpi::util::json Save(c_SIM_Spark_handle handle);

/// Applies whichever of those members `config` has, leaving the rest alone.
/// Anything missing or mistyped keeps its current value. A sensor whose noise
/// robot code set to a custom function keeps it. As defaults -- a saved
/// file's -- it also leaves alone whatever robot code has chosen
/// (c_SIM_Spark_GetChosenByCode); as an edit -- the websocket's -- it applies.
void Load(c_SIM_Spark_handle handle, const wpi::util::json& config,
          bool asDefaults);

}  // namespace rev::sim::device_json
