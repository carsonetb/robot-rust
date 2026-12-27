/*
 * Copyright (c) 2024-2026 REV Robotics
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

#ifndef FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SPARKSIM_H_
#define FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SPARKSIM_H_

#include <memory>
#include <string>
#include <vector>

#include <wpi/math/system/DCMotor.hpp>
#include <wpi/units/angle.hpp>
#include <wpi/units/angular_velocity.hpp>
#include <wpi/units/force.hpp>
#include <wpi/units/torque.hpp>
#include <wpi/units/voltage.hpp>

#include "rev/SparkBase.h"
#include "rev/SparkExtended.h"
#include "rev/sim/REVPlant.h"
#include "rev/sim/SensorLink.h"
#include "rev/sim/SparkAbsoluteEncoderSim.h"
#include "rev/sim/SparkAnalogSensorSim.h"
#include "rev/sim/SparkLimitSwitchSim.h"
#include "rev/sim/SparkRelativeEncoderSim.h"

// Forward-declared rather than pulling in rev/sim/CANSpark.h: that header
// drags in REVLibDevices.h, whose unscoped REVDevice enum has its own
// "SparkMax" enumerator, and a header this widely included cannot risk that
// name colliding with rev::spark::SparkMax wherever some other translation
// unit says `using namespace rev::spark`.
extern "C" {
typedef struct c_SIM_Spark_Obj* c_SIM_Spark_handle;
}  // extern "C"

namespace rev::spark {

/// What a simulated SPARK reported, all from the same moment. Values are in the
/// device's own reported units: exactly what robot code reads from the
/// SparkMax or SparkFlex itself.
struct SparkSimState {
    double appliedOutput = 0;     ///< -1 to 1
    double busVoltage = 0;        ///< what the device measures, volts
    double outputCurrent = 0;     ///< amps
    double motorTemperature = 0;  ///< degrees C
    double position = 0;          ///< primary encoder
    double velocity = 0;          ///< primary encoder
    double setpoint = 0;          ///< the closed-loop setpoint held
    int closedLoopSlot = 0;
    bool atSetpoint = false;
    double iAccumulation = 0;
    double maxMotionPositionSetpoint = 0;  ///< MAXMotion's intermediate target
    double maxMotionVelocitySetpoint = 0;
    int faults = 0;        ///< bit-packed as SparkBase::Faults
    int stickyFaults = 0;  ///< bit-packed as SparkBase::Faults
    bool hardForwardLimit = false;
    bool hardReverseLimit = false;
    bool softForwardLimit = false;
    bool softReverseLimit = false;
    bool follower = false;
};

/// Drives a simulated SPARK from your own physics model.
///
/// **SparkSim is the write side of simulation:** it drives the device and
/// injects state. Read telemetry from the SparkMax or SparkFlex object itself
/// -- spark.GetAppliedOutput(), spark.GetBusVoltage() -- exactly as you would
/// on hardware.
///
/// **You may not need this class.** Simulation works with no additional code at
/// all: run your robot program in the simulator and every SPARK it constructs
/// appears in the REV Robotics Sim Hub window, where you can pick a built-in
/// physics model (flywheel, elevator or arm), configure it, watch telemetry and
/// faults, and tune the device's PID against it. That is the whole workflow for
/// most mechanisms, and none of it involves writing simulation code.
///
/// Reach for SparkSim when you already model your mechanism yourself -- with
/// WPILib's FlywheelSim, ElevatorSim, SingleJointedArmSim, or a state-space
/// model of your own -- and want that model driving the device instead of the
/// built-in one.
///
/// The contract is: **you own position and velocity, the firmware owns
/// everything else.** Each periodic cycle, feed your model the device's applied
/// output, advance it, and hand the resulting state back through iterate().
/// Control mode, closed-loop gains, feedforward, voltage compensation, limits,
/// current limiting and faults are all decided by the same firmware that runs
/// on the hardware.
///
/// The choice is per device, not per robot: a drivetrain can run your own plant
/// while a mechanism you have not modelled yet uses the built-in one. REVLib
/// stops auto-ticking any device whose iterate() you call, so the two never
/// fight over the same device.
///
/// In a plain unit test there is no driver station, so the simulated robot
/// controller sends no heartbeat, nothing enables the device, and the firmware
/// correctly holds output at zero. Call enable(): the device then hears an
/// enabled heartbeat of its own, so it reaches the firmware, not just this
/// object's reported output.
class SparkSim {
public:
    /// How faithfully the simulated CAN bus is modelled.
    ///
    /// This is a property of the simulated wire, not of any one device, so it
    /// applies to every simulated SPARK in the process. Devices constructed
    /// with different bus IDs are still on different wires and do not contend
    /// with each other.
    enum class BusFidelity {
        /// A frame is on the bus the moment it is sent: no latency, no
        /// arbitration, no bandwidth limit. The default without the simulation
        /// GUI, and what unit tests want -- a test asserting on applied output
        /// after a fixed number of iterations should not go flaky because a
        /// frame slipped a millisecond.
        kInstant = 0,
        /// Every frame a device sends occupies a 1 Mbps wire for its exact
        /// length in simulated time, and frames contend by arbitration ID.
        /// Status frames reach robot code, stamped with when their last bit
        /// went out, and other devices -- a follower's leader, say -- only
        /// once transmitted; a busy bus delays them, and a device whose
        /// transmit buffers fill drops them. Robot code's own frames still
        /// arrive at once, so blocking calls never wait on simulated time, but
        /// they occupy the wire. Deterministic: a stepped run repeats exactly.
        kRealistic = 1
    };

    SparkSim(SparkBase* spark, wpi::math::DCMotor* motor);

    /// Sets how faithfully the simulated CAN bus is modelled. Defaults to
    /// kRealistic when the simulation GUI is running and kInstant otherwise,
    /// so unit tests are deterministic; calling this overrides either default,
    /// including the one the GUI remembers. May be changed at any point during
    /// a run; anything queued is discarded when switching, so a mode whose
    /// contract is "never late" never delivers a late frame.
    static void SetBusFidelity(BusFidelity fidelity);
    /// The bus model currently in use.
    static BusFidelity GetBusFidelity();

    /// Hands over your plant's state at the motor shaft; returns the voltage
    /// the device applied on the latest simulation step.
    ///
    /// Call it once a cycle from SimulationPeriodic(), after updating your
    /// plant with the voltage the previous call returned. It only records
    /// state: the simulation's own clock runs the firmware, every device
    /// together, a millisecond at a time, advancing position from this
    /// velocity until the next call. Calling it takes the device off its
    /// REVPlant. Secondary sensors are not mirrored from this; drive them
    /// through their own sims. Zero while disabled, and on a real robot.
    wpi::units::volt_t Iterate(
        wpi::units::revolutions_per_minute_t motorVelocity);

    /// As Iterate(motorVelocity), with the position as well, for plants that
    /// track it (arms, elevators): the device's position follows the plant's
    /// exactly rather than drifting from it.
    wpi::units::volt_t Iterate(
        wpi::units::revolutions_per_minute_t motorVelocity,
        wpi::units::turn_t motorPosition);

    /// Hands over your plant's velocity in RPM. `vbus` and `dt` are ignored:
    /// the simulated battery supplies the bus voltage and the simulation's
    /// clock steps the device. No longer adds noise, re-checks the enable
    /// state, or mirrors the selected secondary sensor.
    [[deprecated("Use Iterate(motorVelocity)")]]
    wpi::units::volt_t iterate(double velocity, double vbus, double dt);

    /// Sets the built-in model this device drives, replacing the one before.
    /// It carries on from where the device is. On a device robot code drives
    /// with Iterate(), it hands the device back to the model until Iterate()
    /// is called again.
    void SetPlant(const rev::sim::REVPlant& plant);
    /// The built-in model this device drives, however it was set: from code
    /// or from the simulation GUI. REVPlant::None() on a real robot.
    rev::sim::REVPlant GetPlant() const;
    /// A constant torque a flywheel, arm or motor shaft works against, on the
    /// mechanism after the gearing. Positive opposes positive motion. On an
    /// elevator it is reported and ignored: set the plant first.
    void SetLoad(wpi::units::newton_meter_t torque);
    /// A constant force an elevator's carriage works against, beyond its
    /// weight. Positive pushes down. On any other plant it is reported and
    /// ignored: set the plant first.
    void SetLoad(wpi::units::newton_t force);

    /// Replaces this device's sensor links: rules that drive one simulated
    /// sensor from another quantity of the device, every simulated
    /// millisecond. The simulation GUI's sensor-link editor shows and edits the
    /// same rules. Links are ignored while robot code calls Iterate().
    void SetSensorLinks(const std::vector<rev::sim::SensorLink>& links);
    /// This device's sensor links, however they were set: from code or from
    /// the simulation GUI. Empty on a real robot.
    std::vector<rev::sim::SensorLink> GetSensorLinks() const;

    /// Injects a bus voltage, overriding the built-in battery for this device.
    /// Not the same as iterating: the device stays auto-ticked.
    void SetBusVoltage(double volts);
    /// Hands bus voltage back to the built-in battery model.
    void UseSimulatedBattery();

    /// Simulate motor heating from the device's current draw. The simulated
    /// temperature is injected into the firmware, so the firmware's own
    /// over-temperature fault is what trips. Off by default.
    void SetTemperatureSimEnabled(bool enabled);
    /// Whether motor heating is being simulated for this device.
    bool GetTemperatureSimEnabled() const;

    /// What the simulated device reported, all from the same moment, in the
    /// device's own units. It reads the status frames it is built from through
    /// the device, as robot code does, which turns on any that are off: REVLib
    /// enables them within about 100 ms of simulated time. All zero on a real
    /// robot.
    SparkSimState GetState() const;

    void enable();
    void disable();
    void useDriverStationEnable();

    SparkRelativeEncoderSim GetRelativeEncoderSim();
    SparkAbsoluteEncoderSim GetAbsoluteEncoderSim();
    SparkAnalogSensorSim GetAnalogSensorSim();
    SparkLimitSwitchSim GetForwardLimitSwitchSim();
    SparkLimitSwitchSim GetReverseLimitSwitchSim();

    /*
     * The value-based simulator's getters. The simulated firmware is now the
     * device, so each of these reads what it reports, through the same calls
     * robot code makes. Kept so existing simulation code compiles; prefer
     * GetState() or the replacements named in each.
     */

    /// The device's applied output, as it reports it.
    [[deprecated("Use spark.GetAppliedOutput(), which this reads")]]
    double GetAppliedOutput() const;
    /// The setpoint the device is running, as it reports it.
    [[deprecated("Use spark.GetClosedLoopController().GetSetpoint()")]]
    double GetSetpoint() const;
    /// The closed-loop slot the device is using, as it reports it.
    [[deprecated("Use spark.GetClosedLoopController().GetSelectedSlot()")]]
    ClosedLoopSlot GetClosedLoopSlot() const;
    /// The primary encoder's velocity in RPM, as the device reports it.
    [[deprecated("Use spark.GetEncoder().GetVelocity(), which this reads")]]
    double GetVelocity() const;
    /// The primary encoder's position in rotations, as the device reports it.
    [[deprecated("Use spark.GetEncoder().GetPosition(), which this reads")]]
    double GetPosition() const;
    /// The bus voltage the device reports.
    [[deprecated("Use spark.GetBusVoltage(), which this reads")]]
    double GetBusVoltage() const;
    /// The output current the device reports.
    [[deprecated("Use spark.GetOutputCurrent(), which this reads")]]
    double GetMotorCurrent() const;

private:
    SparkBase* m_spark;
    wpi::math::DCMotor* m_dcMotor;

    /// This device's sim handle, resolved once at construction from its
    /// bus/CAN identity rather than re-resolved on every sim call.
    c_SIM_Spark_handle m_simHandle;

    /// Pushes the enable choice down to the simulated firmware's heartbeat.
    /// Takes a c_SIM_Spark_EnableSource.
    void SetFirmwareEnableSource(int source);

    /**
     * The simulated SPARK as a SparkExtended. Reports an error and throws if
     * the SPARK does not have the extended feature set (for example a SPARK
     * Lite), since it has no @p feature to simulate.
     */
    SparkExtended* GetExtendedOrThrow(const char* feature) const;

    std::string m_deviceName;

    /// False on a real robot, where every function of this class does nothing.
    bool m_live = true;
};

}  // namespace rev::spark

#endif  // FRC_REVLIB_SRC_MAIN_NATIVE_INCLUDE_REV_SPARKSIM_H_
