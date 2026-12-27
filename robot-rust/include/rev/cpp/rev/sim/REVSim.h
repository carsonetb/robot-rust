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

#include <functional>

#include <wpi/units/current.hpp>
#include <wpi/units/impedance.hpp>
#include <wpi/units/time.hpp>
#include <wpi/units/voltage.hpp>

#include "rev/SparkSim.h"

namespace rev::sim {

/// A load added with REVSimBattery::AddLoad. Remove() takes it off the battery.
class REVSimLoad {
public:
    explicit REVSimLoad(int id = 0) : m_id(id) {}
    /// Takes the load off the battery.
    void Remove();

private:
    int m_id;
};

/// The battery every simulated SPARK draws from, shared because a robot has
/// one battery.
class REVSimBattery {
public:
    /// The open-circuit voltage; zero or less means unconfigured (12 V).
    void SetNominalVoltage(wpi::units::volt_t volts);
    wpi::units::volt_t GetNominalVoltage() const;

    /// The internal resistance; zero or less applies no sag.
    void SetResistance(wpi::units::ohm_t ohms);
    wpi::units::ohm_t GetResistance() const;

    /// The voltage under the last step's load.
    wpi::units::volt_t GetLoadedVoltage() const;

    /// Every simulated SPARK's draw plus every added load, as of the last
    /// step. A team using its own BatterySim passes this in as one load.
    wpi::units::ampere_t GetTotalCurrent() const;

    /// Adds a draw REVLib does not simulate itself: another vendor's motor, a
    /// compressor, lights. Asked for once per simulation step, on whichever
    /// thread steps it.
    REVSimLoad AddLoad(std::function<wpi::units::ampere_t()> current);
};

/// The simulated CAN bus.
class REVSimBus {
public:
    /// How faithfully the bus is modelled. Realistic times every frame on a
    /// 1 Mbps wire; Instant delivers each at once. Realistic is the default
    /// with the simulation GUI or a websocket client, Instant otherwise.
    /// Code's choice wins over either.
    void SetFidelity(rev::spark::SparkSim::BusFidelity fidelity);
    rev::spark::SparkSim::BusFidelity GetFidelity() const;

    /// Under Realistic, how long a frame offered now would wait for the wire.
    wpi::units::microsecond_t GetBacklog(int busId) const;

    /// Under Realistic, frames dropped because a device's transmit buffers were
    /// full, since the bus was last reset.
    uint64_t GetDroppedCount(int busId) const;
};

/// Sensor noise for the whole simulation: what sensors left at
/// SensorNoise::ByDefault() do, and the seed every built-in distribution draws
/// from.
class REVSimNoise {
public:
    /// Whether sensors left at their default are noisy. On when the
    /// simulation GUI is running and off otherwise; code's choice wins over
    /// either. The default levels are tuned to measured hardware for the
    /// SPARKs' built-in encoders; other sensors are exact unless given noise.
    void SetOnByDefault(bool on);
    bool IsOnByDefault() const;

    /// One seed for every built-in distribution. Each sensor's stream comes
    /// from the seed and the sensor's device and kind, so adding a device
    /// never shifts another's noise. REVSim::Reset() restores the default.
    void SetSeed(uint64_t seed);
    uint64_t GetSeed() const;
};

/// REVLib's simulator websocket: a JSON control channel over this API and a
/// CAN tunnel onto the simulated bus, for tools outside the robot program. It
/// listens in every simulation, from the first simulated SPARK, on localhost
/// port 5411. A client that connects turns on what the simulation GUI does, so
/// it can stand in for it. Settings here win over revlibsim.json's
/// "websocket" section; changing one moves the listener and keeps connected
/// clients.
class REVSimWebSocket {
public:
    void SetPort(int port);
    int GetPort() const;
    /// Listen on every network interface, not just this computer. Off by
    /// default: anyone on the network could then drive the simulation.
    void SetAllowRemote(bool allow);
    bool GetAllowRemote() const;
    bool IsListening() const;
    int GetClientCount() const;
};

/// The simulation as a whole: the battery every simulated device shares, the
/// simulated CAN bus, and the clock.
///
/// On a real robot every function does nothing, and the first call reports one
/// warning, so simulation code left in a robot project cannot affect a match.
class REVSim {
public:
    REVSim() = delete;

    /// Whether there is a simulation to act on; see the class comment.
    static bool IsAvailable();

    static REVSimBattery& Battery();
    static REVSimBus& Bus();
    static REVSimNoise& Noise();
    static REVSimWebSocket& WebSocket();

    /// Who owns WPILib's simulated robot input voltage, the value
    /// RobotController::GetBatteryVoltage() returns. On (the default):
    /// REVLib's battery writes its loaded voltage there every step. Off: a
    /// team's own BatterySim plumbing writes it, passing in
    /// Battery().GetTotalCurrent(), and REVLib's battery follows it.
    static void AutoWriteRobotControllerVoltage(bool enabled);
    static bool GetAutoWriteRobotControllerVoltage();

    /// Advances simulated time, and with it every simulated device, plant
    /// model and the bus, 1 ms at a time. The same as
    /// wpi::sim::StepTiming(), which works too. WPILib's clock must be paused
    /// first (wpi::sim::PauseTiming(), or REVSimTest in a test); otherwise
    /// this reports an error and does nothing.
    static void Step(wpi::units::second_t dt);

    /// Puts the simulation back to its defaults between tests: the battery
    /// and its added loads, the bus and its fidelity, and who writes the
    /// robot controller's input voltage. A simulated device still open is
    /// reported, not closed.
    static void Reset();
};

}  // namespace rev::sim
