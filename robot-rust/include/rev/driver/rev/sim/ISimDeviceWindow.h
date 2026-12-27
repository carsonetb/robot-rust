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

#include <string>

#include <wpi/util/json.hpp>

namespace rev::sim {

class ISimDeviceWindow {
public:
    virtual ~ISimDeviceWindow() = default;
    virtual void Draw() = 0;
    virtual const char* GetName() const = 0;
    virtual bool IsVisible() const = 0;
    virtual void SetVisible(bool visible) = 0;

    /// CAN device ID this window represents.
    virtual int GetDeviceId() const = 0;

    /// CAN bus ID this device is on.
    virtual int GetBusId() const = 0;

    /// Firmware-computed LED color as 0x00RRGGBB. The hub renders this so a
    /// device's state in the GUI matches the color the real hardware would be
    /// showing.
    virtual uint32_t GetLEDColor() const = 0;

    /// Why the LED shows that colour, in a few words, for its tooltip.
    virtual const char* GetLEDReason() const = 0;

    /*
     * Per-window state that has to outlive the process: not just whether the
     * window is open, but how the user configured the simulation in it. Losing
     * a plant model and its mass, gear ratio and load on every restart makes
     * the GUI tiring to use for anything real.
     *
     * One JSON object per window, stored under its device in revlibsim.json.
     * LoadConfig takes what SaveConfig wrote, or an older or damaged version
     * of it: anything missing or mistyped keeps its current value.
     */
    virtual wpi::util::json SaveConfig() const = 0;
    virtual void LoadConfig(const wpi::util::json& config) = 0;
};

}  // namespace rev::sim
