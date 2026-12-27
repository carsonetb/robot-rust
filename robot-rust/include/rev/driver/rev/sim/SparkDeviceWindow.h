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

#include "ISimDeviceWindow.h"
#include "rev/sim/CANSpark.h"

#if defined(_WIN32) || defined(__APPLE__) || \
    (defined(__linux__) && !defined(__FRC_ROBORIO__))
#include <stdint.h>
#include <functional>
#include <utility>
#include <vector>
#endif

namespace rev::sim {

class SparkDeviceWindow : public ISimDeviceWindow {
public:
    SparkDeviceWindow(int deviceId, c_SIM_Spark_handle handle);
    void Draw() override;
    const char* GetName() const override;
    bool IsVisible() const override;
    void SetVisible(bool visible) override;

    int GetDeviceId() const override { return m_deviceId; }
    int GetBusId() const override;
    uint32_t GetLEDColor() const override;
    const char* GetLEDReason() const override;

    wpi::util::json SaveConfig() const override;
    void LoadConfig(const wpi::util::json& config) override;

private:
    static std::string BuildTitle(int deviceId, c_SIM_Spark_handle handle);

    int m_deviceId;
    c_SIM_Spark_handle m_handle;
    std::string m_title;

#if defined(_WIN32) || defined(__APPLE__) || \
    (defined(__linux__) && !defined(__FRC_ROBORIO__))
    /// Hidden until the user asks for it from the hub. A robot with a dozen
    /// SPARKs would otherwise open a dozen windows on first launch. Remembered
    /// visibility (SimDeviceWindowManager::RegisterWindow) overrides this for
    /// any device the user has already made a choice about.
    bool m_visible = false;

    /// A tab can be torn off into its own window. REVLib adopts halsimgui's
    /// ImGui context and cannot turn on docking for it, so a popped-out tab is
    /// a plain floating window rather than a dock node.
    struct TabState {
        const char* name;
        bool poppedOut = false;
    };
    TabState m_tabStatus{"Status"};
    TabState m_tabSensors{"Sensors"};
    TabState m_tabPhysics{"Physics"};
    TabState m_tabPid{"PID"};
    TabState m_tabParameters{"Parameters"};
    TabState m_tabCanLog{"CAN Log"};
    /// Not a tab, but pops out the same way: right-click its header.
    TabState m_tabVisualization{"Visualization"};
    /// Every tab, in tab-bar order, then the visualization.
    std::vector<TabState*> Tabs() {
        return {&m_tabStatus,     &m_tabSensors, &m_tabPhysics,      &m_tabPid,
                &m_tabParameters, &m_tabCanLog,  &m_tabVisualization};
    }
    std::vector<const TabState*> Tabs() const {
        return {&m_tabStatus,     &m_tabSensors, &m_tabPhysics,      &m_tabPid,
                &m_tabParameters, &m_tabCanLog,  &m_tabVisualization};
    }

    /// The visualization is pinned above the tab bar rather than being a tab of
    /// its own, so the mechanism stays visible while working in any tab. It
    /// lives in a collapsing header for when the vertical space is wanted back.
    bool m_visualsOpen = true;
    /// The highest an elevator without travel limits has been, so its drawing
    /// scales to the mechanism rather than wrapping.
    float m_elevatorViewMax = 0.0f;

    int m_pidSlot = 0;
    float m_pidGains[9] = {0};  // P I D V IZone kS kA kG kCos
    float m_targetHistory[100] = {0};
    float m_actualHistory[100] = {0};
    int m_historyIndex = 0;
    /// Whether the history holds positions -- under position control -- or
    /// velocities.
    bool m_historyIsPosition = false;

    /// Parameters tab: what was last read from the firmware's table, for
    /// display. Refreshed a few times a second; see LoadAllParameters.
    /// (ID, raw 32 bits) per parameter. Raw, because the type differs per
    /// parameter: c_Spark_GetParameterType says how to read and write it.
    std::vector<std::pair<uint8_t, uint32_t>> m_parameterCache;
    bool m_paramsLoaded = false;
    double m_paramsLoadedAt = 0.0;
    char m_paramFilter[32] = {};

    /// Physics tab. Mirrors of the driver-side PlantConfig, since the C API
    /// sets the whole config at once and ImGui needs somewhere to edit into.
    /// Re-read from the device every frame unless one is being edited, so a
    /// plant robot code, the websocket or a loaded file set is what an edit
    /// starts from.
    bool m_plantEditing = false;
    float m_plantInertia = 0.0f;
    float m_plantMass = 1.0f;
    float m_plantGearRatio = 1.0f;
    float m_plantRadius = 0.05f;
    float m_plantLength = 0.5f;
    float m_plantExternalLoad = 0.0f;
    /// Mechanism-side end stops: metres for an elevator, degrees for an arm.
    float m_plantMinTravel = 0.0f;
    float m_plantMaxTravel = 1.0f;

    /// CAN Log filters.
    bool m_logShowTx = true;
    bool m_logShowRx = true;
    bool m_logAutoScroll = true;
    /// 0 = Latest (one row per arbitration ID), 1 = Stream (every frame, in
    /// order). Latest is the default: at several status frames per 20 ms, a
    /// stream scrolls the current state off screen faster than it can be read.
    int m_logViewMode = 0;

    /// Sensors tab: what the secondary sensors were last set to, for editing.
    float m_altEncPosition = 0.0f;
    float m_altEncVelocity = 0.0f;
    float m_dutyCyclePosition = 0.0f;
    float m_dutyCycleVelocity = 0.0f;
    float m_analogVoltage = 0.0f;

    /// Links tab: index of the node being dragged, or -1. Held across frames
    /// because a drag spans them.
    int m_draggingNode = -1;
    bool m_linksOpen = false;

    void DrawTabContent(TabState* tab, const std::function<void()>& drawFn);
    void DrawPoppedOutTab(TabState* tab, const std::function<void()>& drawFn);
    void DrawStatusTab();
    void DrawSensorsTab();
    /// The sensor-link editor, in its own window opened from the Sensors
    /// tab: it needs more room than a tab has.
    void DrawLinksWindow();
    void DrawLinksEditor();
    /// One sensor's noise: Default, Off or Gaussian with its deviation in
    /// `unit`; a custom function set by robot code shows as such.
    void DrawNoiseControl(int sensor, const char* unit, double step);
    void DrawFaults();
    void DrawVisuals();
    /// The drawing and its readouts, wherever the visualization is shown.
    void DrawVisualsBody();
    void DrawCanLogTab();
    void DrawPhysicsTab();
    void DrawParametersTab();
    void DrawPidTab();
    /// For a value carried by a status frame that has not arrived: says so,
    /// with a button to turn the frame on as REV Hardware Client would.
    /// Returns true if the frame has arrived.
    bool StatusFrameArrived(int frame, bool arrived);
    void LoadAllParameters();
#endif
};

}  // namespace rev::sim
