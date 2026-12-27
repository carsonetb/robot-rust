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

namespace rev::sim::plot {

/// Records halsim_gui's glass-context getter, from its extension
/// announcement. Until it arrives, nothing is draggable.
void SetGlassContextGetter(void* getter);

/// Whether values can be dragged into glass plots: halsim_gui is running and
/// its WPILib is the one REVLib's GUI was built against. Another WPILib's glass
/// could lay its context out differently, and reading it would be reading
/// garbage, so a mismatch turns the feature off; the values stay plottable
/// from the simulation GUI's Other Devices panel.
bool Available();

/// Makes the ImGui item just drawn a drag source for the SimDevice value
/// `device`-`value`, which a glass plot accepts when it is dropped there.
/// Does nothing when Available() is false or the value is not a source yet.
void DragSource(const std::string& device, const char* value);

/// The WPILib version the robot program reported, or "" before it has.
std::string RunningWPILibVersion();

}  // namespace rev::sim::plot

extern "C" {
/// The WPILib version the robot program is running, from REVLib's Java or C++
/// library as it loads. Compared with the one the GUI was built against.
void c_SIM_SetRunningWPILibVersion(const char* version);
}  // extern "C"
