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

#include <atomic>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#include <wpi/util/json.hpp>

#include "ISimDeviceWindow.h"

namespace rev::sim {

class SimDeviceWindowManager {
public:
    static SimDeviceWindowManager& GetInstance();

    void RegisterWindow(std::unique_ptr<ISimDeviceWindow> window);
    void RenderWindows();

    /// Drops the window for a destroyed device. While the GUI is up its state
    /// is remembered, so reconstructing the device restores it.
    void UnregisterWindowsForDevice(int busId, int deviceId);

    /*
     * Layout persistence. Window position and size come for free -- ImGui
     * already saves those by title in halsimgui's .ini, and REVLib's titles are
     * stable across runs. Only REVLib's own booleans need carrying, and they
     * are keyed by bus and device ID rather than by window pointer so a device
     * reconstructed on the next run gets its state back.
     *
     * Remembering is a GUI feature, so it is off until the GUI comes up. A
     * program without it -- a unit test above all -- must get the same device
     * every time it constructs one, not whatever an earlier test left behind.
     */
    void SetGuiActive(bool active);
    bool IsGuiActive() const { return m_guiActive; }

    void SetWindowVisible(int busId, int deviceId, bool visible);
    bool IsWindowVisible(int busId, int deviceId) const;

    /// Everything the GUI remembers, as the JSON document revlibsim.json
    /// holds: the bus, battery and noise settings, and one object per device
    /// keyed by bus and CAN ID. DeserializeState takes that text back; anything
    /// missing, mistyped or from an older version keeps its current value.
    std::string SerializeState() const;
    void DeserializeState(const std::string& state);

    /// Someone is watching: the sim GUI came up, or a websocket client
    /// connected. Turns on what only makes sense then -- Realistic bus timing
    /// and sensor noise as defaults, and revlibsim.json -- once per run.
    /// Without either, a unit test or headless run stays exact and remembers
    /// nothing, so every run starts from the same place.
    void StartInteractiveSession();

    /// Called once the GUI has loaded revlibsim.json: draws a new noise seed
    /// unless the user set one in the GUI, which is remembered instead.
    void StartGuiSession();
    /// Whether the user typed a noise seed into the GUI.
    bool SeedSetByUser() const { return m_seedSetByUser; }
    /// Marks the seed as the user's, as typing one into the GUI does.
    void SetSeedSetByUser(bool set) { m_seedSetByUser = set; }
    /// A seed drawn from the system's random source.
    static uint64_t RandomSeed();

private:
    SimDeviceWindowManager() = default;

    /// Per-bus load bars, with a per-device breakdown on hover.
    void DrawBusUtilization();

    /// Controls that act on every window at once.
    void DrawGlobalControls();

    /// Publishes each bus's utilization on a SimDevice of its own, so the
    /// simulation GUI can plot it. Created as each bus first carries traffic.
    void PublishBusUtilization();
    /// The bus's SimDevice name, "REVLib CAN Bus [0]".
    static std::string BusDeviceName(int busId);
    /// Bus ID to its SimDevice and Utilization value handles.
    std::map<int, std::pair<int32_t, int32_t>> m_busSimValues;

    using DeviceKey = std::pair<int, int>;  // (bus, device ID)

    /// revlibsim.json's format. A file with another version is ignored rather
    /// than misread.
    static constexpr int kStateVersion = 2;

    static DeviceKey KeyOf(const ISimDeviceWindow& window) {
        return {window.GetBusId(), window.GetDeviceId()};
    }

    /// Atomic because the GUI announces itself from halsimgui's thread.
    std::atomic<bool> m_guiActive{false};

    /// Remembered visibility per device. Outlives the windows themselves,
    /// which is the point: a device destroyed and reconstructed -- on the next
    /// run, or mid-session -- comes back the way the user left it.
    std::map<DeviceKey, bool> m_rememberedVisibility;

    /// Per-device simulation configuration, as the window saved it. Opaque
    /// here on purpose -- the manager should not need to know what a plant
    /// model is to persist one.
    std::map<DeviceKey, wpi::util::json> m_rememberedConfig;

    /// Whether the noise seed came from the user, in the GUI. Remembered with
    /// it; without it, every GUI launch draws a new seed.
    bool m_seedSetByUser = false;

    /// revlibsim.json's "websocket" section as read, written back unchanged:
    /// the port and remote access are set by hand or by robot code, never by
    /// the GUI.
    wpi::util::json m_websocketFileConfig;

    std::vector<std::unique_ptr<ISimDeviceWindow>> m_windows;

    /// Guards everything above. The GUI draws on halsimgui's main thread while
    /// robot code creates and destroys devices on its own, so without it a
    /// window could be erased -- and its device deleted -- mid-Draw.
    ///
    /// Lock order: this, then the device lock (CANSpark.cpp). A window's Draw
    /// and SerializeConfig reach device getters, which take the device lock;
    /// nothing holding the device lock calls in here. Recursive because
    /// DeserializeState goes through SetWindowVisible.
    mutable std::recursive_mutex m_mutex;
};

}  // namespace rev::sim

/*
 * C entry points for the window manager. Same reason as elsewhere on this
 * branch: a C++ mangled name cannot go in symbols.txt without differing between
 * the MSVC and Itanium ABIs, so anything reached from outside the driver
 * library gets a C wrapper.
 */
extern "C" {

void c_SIM_WindowManager_SetGuiActive(bool active);
bool c_SIM_WindowManager_IsGuiActive(void);

void c_SIM_WindowManager_SetVisible(int busId, int deviceId, bool visible);
bool c_SIM_WindowManager_IsVisible(int busId, int deviceId);

/// Writes at most bufLen bytes including the terminator; returns the length
/// that would have been written.
int c_SIM_WindowManager_SerializeState(char* buf, int bufLen);
void c_SIM_WindowManager_DeserializeState(const char* state);

}  // extern "C"
