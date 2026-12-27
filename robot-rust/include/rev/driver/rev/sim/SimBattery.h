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

#include <mutex>
#include <vector>

namespace rev::sim {

/// The one simulated battery every device shares.
///
/// A robot has a single battery, so the sag one mechanism causes is felt by
/// every other mechanism on the same bus. Modelling it per device would let two
/// stalled motors each see a full 12 V, which is precisely the failure mode
/// teams hit on the field and the reason this is worth simulating at all.
///
/// The model is the textbook one: an ideal source behind an internal
/// resistance, so `loaded = nominal - I*R` clamped at zero. It deliberately has
/// no state -- no charge, no recovery time constant -- because the interesting
/// effect at a 20 ms cycle is the instantaneous droop under load, and anything
/// slower is dominated by whatever the match is doing.
class SimBattery {
public:
    static SimBattery& GetInstance();

    static constexpr float kDefaultNominal = 12.0f;
    /// Roughly an MK ES17-12 at room temperature, which is the common FRC
    /// battery. Real internal resistance varies with age and temperature by
    /// more than this number's precision suggests.
    static constexpr float kDefaultResistance = 0.02f;

    void SetNominal(float volts);
    float GetNominal() const;

    void SetResistance(float ohms);
    float GetResistance() const;

    /// The terminal voltage under the last reported load. Equal to the nominal
    /// voltage until Update has been called.
    float GetLoaded() const;

    /// A draw REVLib does not simulate itself -- another vendor's motor, a
    /// compressor -- asked for once per update. Returns an id for RemoveLoad.
    using LoadFn = float (*)(void* context);
    int AddLoad(LoadFn fn, void* context);
    void RemoveLoad(int id);
    void ClearLoads();

    /// Every SPARK's draw plus every added load, as of the last update.
    float GetTotalCurrent() const;

    /// Whether this battery writes its loaded voltage to WPILib's simulated
    /// robot input voltage (on, the default), or instead takes that voltage
    /// as its own, as written by a team's own BatterySim plumbing (off).
    void SetAutoWriteRobotControllerVoltage(bool enabled);
    bool GetAutoWriteRobotControllerVoltage() const;

    /// Recomputes the terminal voltage for the SPARKs' total draw of
    /// `sparkAmps` plus every added load, and writes it to, or reads it from,
    /// WPILib's robot input voltage.
    void Update(float sparkAmps);

    void ResetForTest();

    SimBattery(const SimBattery&) = delete;
    SimBattery& operator=(const SimBattery&) = delete;

private:
    SimBattery() = default;

    mutable std::mutex m_mutex;
    float m_nominal = kDefaultNominal;
    float m_resistance = kDefaultResistance;
    float m_loaded = kDefaultNominal;
    float m_totalAmps = 0.0f;
    bool m_autoWrite = true;

    struct Load {
        int id;
        LoadFn fn;
        void* context;
    };
    std::vector<Load> m_loads;
    int m_nextLoadId = 1;
};

}  // namespace rev::sim

// C-linkage entry points, for the same reason SimCANBus has them: symbols.txt
// feeds both a Windows .def and a Unix version script from one name list, and a
// C++ mangled name cannot be written portably in either.
extern "C" {
/// Robot code's battery, which outranks the GUI's, the websocket's and the
/// saved one.
void c_SIM_Battery_SetNominal(float volts);
float c_SIM_Battery_GetNominal(void);
void c_SIM_Battery_SetResistance(float ohms);
float c_SIM_Battery_GetResistance(void);
/// The GUI's, the websocket's or the saved battery, each ignored once code has
/// set it.
void c_SIM_Battery_ApplyDefaultNominal(float volts);
void c_SIM_Battery_ApplyDefaultResistance(float ohms);
/// Whether robot code has set the nominal voltage or the resistance.
bool c_SIM_Battery_GetNominalChosenByCode(void);
bool c_SIM_Battery_GetResistanceChosenByCode(void);
/// The terminal voltage under the last reported load -- what a device with no
/// injected override sees as its bus voltage.
float c_SIM_Battery_GetLoaded(void);
/// Recomputes the terminal voltage for a total draw of `totalAmps`. Called once
/// per cycle from the auto-tick loop, not once per device.
///
/// Deliberately absent from symbols.txt: this is internal to REVLibDriver, and
/// the auto-tick loop is the only thing that knows the real total draw. An
/// out-of-process caller invoking it would leave the loaded voltage
/// desynchronised from what the devices are actually pulling.
void c_SIM_Battery_Update(float totalAmps);
void c_SIM_Battery_ResetForTest(void);
/// See SimBattery::AddLoad. `fn` is called on whichever thread steps the
/// simulation, once per step, with no REVLib lock held but the device lock.
int c_SIM_Battery_AddLoad(float (*fn)(void* context), void* context);
void c_SIM_Battery_RemoveLoad(int id);
float c_SIM_Battery_GetTotalCurrent(void);
void c_SIM_Battery_SetAutoWriteRobotControllerVoltage(bool enabled);
bool c_SIM_Battery_GetAutoWriteRobotControllerVoltage(void);
}  // extern "C"

#endif
