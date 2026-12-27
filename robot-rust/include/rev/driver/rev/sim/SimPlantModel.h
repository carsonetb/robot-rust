/*
 * Copyright (c) 2020-2026 REV Robotics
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

#include <cmath>

#if defined(_WIN32) || defined(__APPLE__) || \
    (defined(__linux__) && !defined(__FRC_ROBORIO__))

#include <memory>

namespace rev::sim {

/// MotorShaft is the default: the motor's own rotor and nothing else, so a
/// device nobody has described still moves when commanded.
enum class PlantModelKind {
    None = 0,
    Flywheel = 1,
    Elevator = 2,
    Arm = 3,
    MotorShaft = 4
};

/// Rotor inertia the motor-shaft model uses, in kg m^2. DCMotor carries no
/// rotor inertia, so this is a nominal value for REV's brushless motors,
/// giving a free spin-up time constant of about 20 ms.
inline constexpr float kNominalRotorInertia = 1.0e-4f;

/// Static configuration for a plant model, edited from the Physics tab.
struct PlantConfig {
    float mass = 1.0f;       // kg
    float gearRatio = 1.0f;  // motor rotations per mechanism rotation
    float radius = 0.05f;    // m -- drum or wheel radius
    float length = 0.5f;     // m -- arm length
    /// Flywheel moment of inertia, kg m^2, at the mechanism. When positive it
    /// replaces the solid disc that mass and radius describe.
    float inertia = 0.0f;
    float freeSpeedRPM = 6784.0f;     // motor free speed at nominal voltage
    float stallTorqueNm = 3.6f;       // motor stall torque
    float stallCurrentAmps = 211.0f;  // NEO Vortex; a NEO is 105 A

    /// Physical end stops for the elevator and arm models. Off by default, so a
    /// mechanism nobody has described the extent of travels freely rather than
    /// silently sticking somewhere the user did not ask for.
    ///
    /// Units are mechanism-side and depend on the model, the same way `radius`
    /// means the drum for an elevator and the wheel for a flywheel:
    ///
    ///   Elevator -- metres of carriage travel.
    ///   Arm      -- degrees of arm rotation, measured the same way the model's
    ///               own gravity term measures the angle, so 0 is horizontal.
    ///
    /// The flywheel has no meaningful travel limit and ignores these.
    bool hardLimitsEnabled = false;
    float minTravel = 0.0f;
    float maxTravel = 1.0f;
};

/// Per-step inputs. Named rather than positional so a future node-graph
/// evaluator can source any of these from another device's PlantState.
///
/// All rotational values in PlantInputs/PlantState are motor-shaft-side,
/// before any gear reduction -- i.e. the same convention as the primary
/// encoder. AutoTickAll (CANSpark.cpp) feeds PlantState directly into the
/// firmware's RelativeEncoder_Set(), which expects motor-shaft/primary
/// encoder values, so a SimPlantModel implementation must never report
/// mechanism-side (post-gear-reduction) values here. gearRatio should only
/// be applied inside a model where a mechanism-level physical quantity
/// (torque, inertia, linear force) is being converted to or from a
/// motor-shaft quantity -- never to scale positionRotations/velocityRPM
/// themselves once they are already in motor-shaft terms.
struct PlantInputs {
    float appliedOutput = 0.0f;  // [-1, 1] from the firmware
    float busVoltage = 12.0f;
    float externalLoad = 0.0f;  // N or Nm depending on model
};

/// Per-step outputs, fed back into the firmware as sensor state. Motor-shaft
/// side -- see the note on PlantInputs above.
struct PlantState {
    double positionRotations = 0.0;
    float velocityRPM = 0.0f;

    /// Motor current draw in amps, signed with the direction of current flow.
    /// Owned by the model rather than derived by callers, so every consumer --
    /// the GUI, the thermal model, the firmware's current limiter -- agrees on
    /// one number.
    float currentAmps = 0.0f;
};

/// Current draw for a brushed-equivalent DC motor model.
///
/// Winding resistance is derived from the stall point (R = V_nominal /
/// I_stall) and back EMF scales linearly with speed -- the same first-order
/// model WPILib's DCMotor uses. Returns 0 rather than a NaN when the
/// configuration cannot support the calculation.
///
/// Defined inline, like SimStatusCache's accessors: the tests and the sim
/// driver both call this directly, and a C++ mangled name cannot go in
/// symbols.txt without differing between the MSVC and Itanium ABIs. It is
/// small and pure, so a wrapper would cost more than it saves.
inline float MotorCurrentAmps(const PlantConfig& config, float appliedOutput,
                              float busVoltage, float velocityRPM) {
    // The reference the motor's published stall current and free speed are
    // quoted at, not whatever the bus happens to be sagging to.
    constexpr float kNominalVoltage = 12.0f;

    if (config.stallCurrentAmps <= 0.0f || config.freeSpeedRPM <= 0.0f ||
        busVoltage == 0.0f) {
        return 0.0f;
    }

    const float resistance = kNominalVoltage / config.stallCurrentAmps;
    const float appliedVolts = appliedOutput * busVoltage;
    const float backEmfVolts =
        (velocityRPM / config.freeSpeedRPM) * kNominalVoltage;

    return (appliedVolts - backEmfVolts) / resistance;
}

class SimPlantModel {
public:
    virtual ~SimPlantModel() = default;

    /// Takes `config` with every quantity that has to be positive and finite
    /// made so (see Sanitized). A gear ratio of 0 typed into the GUI, or read
    /// back from a damaged state file, otherwise divides the plant into NaN,
    /// and the NaN is injected into the firmware every millisecond after.
    virtual void Configure(const PlantConfig& config) {
        m_config = Sanitized(config);
    }

    /// `config` with each physical quantity that is zero, negative or not a
    /// number replaced by its default.
    /// Inline: test code instantiates plant models directly, and the driver
    /// library exports no C++ symbols.
    static PlantConfig Sanitized(const PlantConfig& config) {
        const PlantConfig defaults;
        PlantConfig out = config;
        auto positive = [](float& value, float fallback) {
            if (!std::isfinite(value) || value <= 0.0f) {
                value = fallback;
            }
        };
        positive(out.mass, defaults.mass);
        positive(out.gearRatio, defaults.gearRatio);
        positive(out.radius, defaults.radius);
        positive(out.length, defaults.length);
        positive(out.freeSpeedRPM, defaults.freeSpeedRPM);
        positive(out.stallTorqueNm, defaults.stallTorqueNm);
        positive(out.stallCurrentAmps, defaults.stallCurrentAmps);
        if (!std::isfinite(out.inertia) || out.inertia < 0.0f) {
            out.inertia = 0.0f;
        }
        if (!std::isfinite(out.minTravel) || !std::isfinite(out.maxTravel)) {
            out.minTravel = defaults.minTravel;
            out.maxTravel = defaults.maxTravel;
        }
        return out;
    }

    /// Advances the plant by dt seconds and returns the new state.
    virtual PlantState Step(const PlantInputs& inputs, double dt) = 0;

    /// Re-seeds internal state when the user edits hardware state in the GUI,
    /// so the model resumes from the new value instead of fighting it.
    virtual void Reset(const PlantState& state) { m_state = state; }

    const PlantState& State() const { return m_state; }

protected:
    PlantConfig m_config{};
    PlantState m_state{};
};

std::unique_ptr<SimPlantModel> MakePlantModel(PlantModelKind kind);

}  // namespace rev::sim

// C-linkage entry points for the test suite. symbols.txt (the allow-list that
// controls what REVLibDriver exports on every platform) cannot portably name a
// C++ mangled symbol: MSVC and the Itanium ABI decorate names differently, and
// one text file feeds both a Windows .def EXPORTS list and a Unix linker
// version-script. MakePlantModel() is the only symbol test code needs -- the
// model's own methods are virtual and dispatch through the vtable stored in the
// object, so they need no export. Ownership transfers to the caller, which must
// release it with c_SIM_DestroyPlantModel so the allocating and freeing sides
// stay matched.
extern "C" {
rev::sim::SimPlantModel* c_SIM_MakePlantModel(int kind);
void c_SIM_DestroyPlantModel(rev::sim::SimPlantModel* model);
}  // extern "C"

#endif
