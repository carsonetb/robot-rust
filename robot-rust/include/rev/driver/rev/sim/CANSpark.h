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

#include <stdint.h>

#include "rev/CANSparkDriver.h"
#include "rev/REVLibErrors.h"
#include "rev/REVUtils.h"
#include "rev/sim/CANFrameLog.h"
#include "rev/sim/SimSensorLinks.h"
#include "rev/sim/SimStatusCache.h"

// These C functions are only ever called from C++, and some return C++ types:
// the status cache, the sensor links, the frame log. Clang and MSVC warn about
// that (as errors under -Werror) and GCC does not.
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4190)
#elif defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
#endif

extern "C" {

typedef struct c_SIM_Spark_Obj* c_SIM_Spark_handle;

typedef struct c_SIM_Spark_ExtOrAltEncoder_Obj*
    c_SIM_Spark_ExtOrAltEncoder_handle;
typedef struct c_SIM_Spark_AbsoluteEncoder_Obj*
    c_SIM_Spark_AbsoluteEncoder_handle;
typedef struct c_SIM_Spark_AnalogSensor_Obj* c_SIM_Spark_AnalogSensor_handle;
typedef struct c_SIM_Spark_LimitSwitch_Obj* c_SIM_Spark_LimitSwitch_handle;
typedef struct c_SIM_Spark_RelativeEncoder_Obj*
    c_SIM_Spark_RelativeEncoder_handle;

c_SIM_Spark_handle c_SIM_Spark_Create(int busId, int deviceId,
                                      c_Spark_SparkModel sparkModel);
/// Puts a SPARK of `sparkModel` on this bus and CAN ID, whatever model robot
/// code later opens it as: c_SIM_Spark_Create simulates this model in place of
/// the one it is asked for, as hardware would be what it is. c_Spark_Unknown
/// takes the override away. For testing a model mismatch.
void c_SIM_Spark_SetPhysicalModel(int busId, int deviceId,
                                  c_Spark_SparkModel sparkModel);
void c_SIM_Spark_Close(c_SIM_Spark_handle handle);
void c_SIM_Spark_Destroy(c_SIM_Spark_handle handle);
bool c_SIM_Spark_IsSim(c_SIM_Spark_handle handle);

void c_SIM_Spark_ForEachDevice(void (*fn)(c_SIM_Spark_handle, void*),
                               void* ctx);
int32_t c_SIM_Spark_GetFirmwareHandle(c_SIM_Spark_handle handle);

/// The simulated device on this bus and CAN ID, or nullptr if there is none.
/// Callers that hold a device pointer across calls must not outlive
/// c_SIM_Spark_Destroy for that device.
c_SIM_Spark_handle c_SIM_Spark_GetDevice(int busId, int deviceId);

void c_SIM_Spark_TickFirmware(c_SIM_Spark_handle handle, uint32_t dt_ms);
/// Puts a dock on the simulated device's motor interface, or a NEO Vortex.
/// A brushed motor needs a dock: REVLib refuses to construct a brushed SPARK
/// Flex without one, and the firmware faults.
void c_SIM_Spark_SetDocked(c_SIM_Spark_handle handle, bool docked);

/// Delivers a frame robot code sent on WPILib's simulated CAN bus to every
/// simulated device on `busId` it reaches, and lets each act on it at once: a
/// device answers a request in its receive interrupt on hardware, so a
/// zero-length tick runs it without advancing the firmware's clock. Whatever
/// the devices transmit in reply is posted to rev::sim::SimCANBridge at once,
/// and under Realistic fidelity the frame and the replies are charged to the
/// wire. Takes the device-list lock, and first steps the devices up to now
/// as c_SIM_Spark_AfterCatchingUp does. Called by SimCANBridge's HAL send
/// callback.
void c_SIM_Spark_DeliverHostFrame(int busId, uint32_t arbId,
                                  const uint8_t* data, uint8_t len, bool isRtr);

/// Under the device-list lock, steps the devices up to the current simulated
/// time if the headless clock is due to (c_SIM_Clock_CatchUp), then calls
/// `fn`. A frame robot code sends at simulated time t is handed over in `fn`
/// after the step for t, whichever thread got there first: another notifier
/// firing at t -- REVLib's frame manager, a robot loop's thread -- wakes
/// together with the headless clock's, in no fixed order.
void c_SIM_Spark_AfterCatchingUp(void (*fn)(void* context), void* context);

/// Whether a frame robot code sends is a command no reply is expected to --
/// a setpoint, an encoder position, clear faults. SimCANBridge holds these
/// until the devices next step, so they land at a point fixed by simulated
/// time. Anything else may have robot code blocked on its reply and is
/// delivered at once.
bool c_SIM_Spark_IsFireAndForget(uint32_t arbId);
void c_SIM_Spark_InjectSensorState(c_SIM_Spark_handle handle, float positionRot,
                                   float velocityRPM, float busVoltage);
/// A snapshot, taken under the device lock.
rev::sim::SimStatusCache c_SIM_Spark_GetStatusCache(c_SIM_Spark_handle handle);
void c_SIM_Spark_SetUserCalledIterate(c_SIM_Spark_handle handle, bool called);
bool c_SIM_Spark_GetUserCalledIterate(c_SIM_Spark_handle handle);
/// What iterate() hands over: the plant's velocity at the motor shaft and,
/// for a position-based plant, its position. Marks the device iterate-driven
/// for good. The tick advances the position from the velocity each
/// millisecond until the next call re-anchors it.
void c_SIM_Spark_SetIterateState(c_SIM_Spark_handle handle, float velocityRPM,
                                 bool hasPosition, double positionRot);

/// Hardware-state edits, as made from the sim GUI. Each writes into the
/// firmware and re-seeds the active plant model, so an edit is honored rather
/// than immediately overwritten by the model's own integration.
void c_SIM_Spark_SetSimPosition(c_SIM_Spark_handle handle, float rotations);
void c_SIM_Spark_SetSimVelocity(c_SIM_Spark_handle handle, float rpm);

/// What a SPARK MAX's data port is wired for, from its configuration: the
/// alternate encoder, or the limit switches and absolute encoder. Both for a
/// SPARK Flex. What it is not wired for reads as disconnected.
void c_SIM_Spark_GetDataPortWiring(c_SIM_Spark_handle handle, bool* altEncoder,
                                   bool* limitsAndAbsolute);

/// Whether a limit switch is pressed. The firmware's input follows from this
/// and the switch's configured type: a pressed normally closed switch opens.
void c_SIM_Spark_SetSimForwardLimit(c_SIM_Spark_handle handle, bool pressed);
bool c_SIM_Spark_GetSimForwardLimit(c_SIM_Spark_handle handle);
void c_SIM_Spark_SetSimReverseLimit(c_SIM_Spark_handle handle, bool pressed);
bool c_SIM_Spark_GetSimReverseLimit(c_SIM_Spark_handle handle);

/// Writes a parameter by sending the same generated frame the hardware path
/// sends, so a GUI edit is subject to whatever validation the firmware applies.
/// What the firmware accepted reads back through
/// c_SIM_Spark_GetFirmwareParameter.
void c_SIM_Spark_WriteParameterViaCAN(c_SIM_Spark_handle handle,
                                      uint8_t parameterId, uint32_t value);

/// Reads a parameter by asking the device over CAN, with the same remote
/// frame robot code's parameter reads send, and decoding its reply. Nothing is
/// cached: every call asks. Returns false for a device with no firmware or one
/// that did not answer. Reads come in pairs, so the pair form halves the
/// traffic for a caller reading the whole table.
bool c_SIM_Spark_GetFirmwareParameter(c_SIM_Spark_handle handle,
                                      uint8_t parameterId, uint32_t* value);
/// The control type the device is running (c_Spark_ControlType), read from
/// its parameter table directly: nothing goes on the bus.
int c_SIM_Spark_GetControlType(c_SIM_Spark_handle handle);
bool c_SIM_Spark_GetFirmwareParameterPair(c_SIM_Spark_handle handle,
                                          uint8_t pairIndex, uint32_t* first,
                                          uint32_t* second);

/// For the GUI's Parameters tab: reads the firmware's own table directly,
/// without a request on the bus. Returns false for an ID the firmware does not
/// have. Anything acting as robot code would should use
/// c_SIM_Spark_GetFirmwareParameter instead.
bool c_SIM_Spark_PeekFirmwareParameter(c_SIM_Spark_handle handle,
                                       uint8_t parameterId, uint32_t* value);

/// The display name of a SPARK model ("SPARK MAX", "SPARK Flex",
/// "SPARK Lite"), or "UNKNOWN" for a model this sim does not recognize.
const char* c_SIM_Spark_ModelName(c_Spark_SparkModel sparkModel);

/// The device's display name, as registered with the HAL -- "SPARK Flex [0,3]"
/// rather than a generic label.
const char* c_SIM_Spark_GetDeviceName(c_SIM_Spark_handle handle);

/// CAN bus this device was constructed on; -1 for a null handle.
int c_SIM_Spark_GetBusId(c_SIM_Spark_handle handle);
/// CAN ID of this device; -1 for a null handle.
int c_SIM_Spark_GetDeviceIdOf(c_SIM_Spark_handle handle);

/// The color the firmware is currently driving its status LED, as 0x00RRGGBB.
/// This is the firmware's own decision -- fault state, idle mode, enable state
/// -- rather than anything REVLib infers, so the GUI shows what the real
/// hardware would. Returns 0 when there is no firmware behind the handle.
uint32_t c_SIM_Spark_GetFirmwareLEDColor(c_SIM_Spark_handle handle);

/// The colour the LED is showing at this instant, blink phase included.
/// This is what to render; GetFirmwareLEDColor answers the different
/// question of what state the device is in, and holds still while the LED
/// blinks.
uint32_t c_SIM_Spark_GetFirmwareLEDDisplayColor(c_SIM_Spark_handle handle);

/// Why the LED is showing what it shows: which branch of the firmware's LED
/// state machine chose the colour, as SparkFlexSim_LEDCode
/// (spark_flex_sim_api.h). Several states share a colour, so this, not the
/// colour, says what state the device is in. -1 when there is no firmware
/// behind the handle.
int32_t c_SIM_Spark_GetFirmwareLEDCode(c_SIM_Spark_handle handle);

/// What c_SIM_Spark_GetFirmwareLEDCode's code means, in a few words. Static
/// strings; the caller does not own them.
const char* c_SIM_Spark_DescribeFirmwareLEDCode(int32_t code);

/// Injects a temperature for the firmware to measure. The firmware converts it
/// back through its own NTC/ADC path, so its over-temperature logic behaves as
/// it does on hardware, and the value surfaces in status frame 0.
void c_SIM_Spark_SetSimMotorTemperature(c_SIM_Spark_handle handle,
                                        float celsius);

/// The secondary sensors, injected into the firmware so their readings come
/// back through the status frames REVLib decodes -- the same path the primary
/// encoder takes, rather than a value REVLib makes up on the device's behalf.
///
/// One write persists: the firmware re-reads its own copy every simulated
/// millisecond, so unlike a setpoint there is nothing to re-send per tick.
///
/// Known gap: the firmware's set-position path for these two shifts its
/// estimator history by the same delta, so their *velocities* read zero no
/// matter what is injected. Positions track correctly. The primary encoder had
/// the identical defect and was fixed by driving quadrature counts instead; the
/// same fix shape applies here and has not been done.
void c_SIM_Spark_SetSimAltEncoder(c_SIM_Spark_handle handle, float positionRot,
                                  float velocityRPM);
void c_SIM_Spark_GetSimAltEncoder(c_SIM_Spark_handle handle, float* positionRot,
                                  float* velocityRPM);
void c_SIM_Spark_SetSimDutyCycleEncoder(c_SIM_Spark_handle handle,
                                        float positionRot, float velocityRPM);
void c_SIM_Spark_GetSimDutyCycleEncoder(c_SIM_Spark_handle handle,
                                        float* positionRot, float* velocityRPM);

/// Applies this device's sensor-link rules for the current tick. A no-op while
/// robot code is driving the device with iterate(): it supplies its own sensor
/// values, and overwriting them would make the user's own physics wrong.
/// `dt` is the tick length in seconds, used to derive an encoder's second
/// reading from the one a rule drives: a rule on position differentiates to get
/// velocity, a rule on velocity integrates to get position. Pass 0 to leave the
/// other reading alone.
void c_SIM_Spark_ApplySensorLinks(c_SIM_Spark_handle handle, double dt);

/// The rules themselves, for the editor to read and write.
/// A copy of the device's links; change them with SetSensorLinks or
/// AddSensorLink, which take the device lock.
rev::sim::SensorLinkSet c_SIM_Spark_GetSensorLinks(c_SIM_Spark_handle handle);
void c_SIM_Spark_SetSensorLinks(c_SIM_Spark_handle handle,
                                const rev::sim::SensorLinkSet& links);
void c_SIM_Spark_AddSensorLink(c_SIM_Spark_handle handle,
                               const rev::sim::LinkRule& link);

/// Round-trippable text form of the rules. Returns the length that would be
/// written, so a caller can size a buffer with out=nullptr first.
int c_SIM_Spark_SerializeSensorLinks(c_SIM_Spark_handle handle, char* out,
                                     int capacity);
void c_SIM_Spark_DeserializeSensorLinks(c_SIM_Spark_handle handle,
                                        const char* text);
int c_SIM_Spark_GetSensorLinkCount(c_SIM_Spark_handle handle);

/// The rules as plain numbers, for the public SensorLink API and its JNI:
/// c_SIM_Spark_kSensorLinkStride doubles per rule, in the order source,
/// target, op, scale, offset, each enum by its value (rev::sim::LinkSource,
/// LinkTarget, LinkOp). Setting replaces every rule; a rule naming something
/// unknown, or an operation its target does not take, is skipped. Each rule
/// keeps the editor's node position of the rule it replaces.
#define c_SIM_Spark_kSensorLinkStride 5
void c_SIM_Spark_SetSensorLinksPacked(c_SIM_Spark_handle handle,
                                      const double* values, int count);
/// Writes up to `capacity` rules to `out` and returns how many the device
/// has, so a caller can size `out` with a first call where capacity is 0.
int c_SIM_Spark_GetSensorLinksPacked(c_SIM_Spark_handle handle, double* out,
                                     int capacity);

/// The analog sensor's input voltage. The firmware derives position and
/// velocity from it through its own ADC path.
void c_SIM_Spark_SetSimAnalog(c_SIM_Spark_handle handle, float volts);
float c_SIM_Spark_GetSimAnalog(c_SIM_Spark_handle handle);

/// Opt-in simulation of motor heating from the plant's current draw, integrated
/// by the auto-tick loop. Off by default.
///
/// The result is injected through c_SIM_Spark_SetSimMotorTemperature, so the
/// firmware's own over-temperature fault is what trips -- REVLib supplies a
/// temperature and does not decide when the motor is too hot. Switching the
/// model off returns the reading to ambient rather than leaving it frozen at
/// whatever it had reached, which would look like a stuck sensor.
void c_SIM_Spark_SetTempSimEnabled(c_SIM_Spark_handle handle, bool enabled);

/// What robot code has chosen for a device through the simulation API. A saved
/// revlibsim.json entry, applied when the GUI or a websocket client starts a
/// session, leaves these alone: robot code's choices win.
enum c_SIM_Spark_CodeChoice {
    c_SIM_Spark_CodeChose_plant = 1 << 0,
    c_SIM_Spark_CodeChose_load = 1 << 1,
    c_SIM_Spark_CodeChose_heating = 1 << 2,
    c_SIM_Spark_CodeChose_links = 1 << 3,
    /// Shifted left by the sensor's index (rev::sim::NoiseSensor).
    c_SIM_Spark_CodeChose_noise = 1 << 4,
};
void c_SIM_Spark_MarkChosenByCode(c_SIM_Spark_handle handle, uint32_t choices);
uint32_t c_SIM_Spark_GetChosenByCode(c_SIM_Spark_handle handle);
bool c_SIM_Spark_GetTempSimEnabled(c_SIM_Spark_handle handle);

/// Supplies this device's bus voltage from outside, overriding the shared
/// simulated battery.
///
/// Injecting a voltage is not the same as iterating: the device keeps being
/// auto-ticked and its plant keeps being stepped, only the source of its bus
/// voltage changes. An injected voltage is not sagged -- the caller is stating
/// what the device sees, and second-guessing that would make the number
/// unusable. The device still contributes its own current to the battery's
/// load, because it is still on the same battery as everything else.
void c_SIM_Spark_SetSimBusVoltage(c_SIM_Spark_handle handle, float volts);
/// The voltage the device is given: the injected one while it overrides the
/// battery, the battery's loaded voltage otherwise.
float c_SIM_Spark_GetSimBusVoltage(c_SIM_Spark_handle handle);

/// Returns this device to the shared simulated battery.
void c_SIM_Spark_UseSimulatedBattery(c_SIM_Spark_handle handle);

/// Whether an injected bus voltage is currently in effect for this device.
bool c_SIM_Spark_GetBusVoltageOverride(c_SIM_Spark_handle handle);

/// Where the enable bit in this device's heartbeat comes from.
///
/// SparkSim::enable()/disable() let a unit test drive a device with no driver
/// station in the loop. Since the firmware is what computes applied output now,
/// that choice has to reach the heartbeat as well -- gating only SparkSim's own
/// reported output would leave the firmware disabled and the output stuck at
/// zero regardless.
enum c_SIM_Spark_EnableSource {
    /// Follow the robot's real enable state via HAL_GetOutputsEnabled(). The
    /// default, and what a robot program running against the sim GUI wants.
    c_SIM_Spark_Enable_DriverStation = -1,
    /// Forced disabled, whatever the driver station says.
    c_SIM_Spark_Enable_ForceDisabled = 0,
    /// Forced enabled, whatever the driver station says.
    c_SIM_Spark_Enable_ForceEnabled = 1,
};

void c_SIM_Spark_SetEnableSource(c_SIM_Spark_handle handle, int source);
int c_SIM_Spark_GetEnableSource(c_SIM_Spark_handle handle);

/// Whether this device's next heartbeat will say "enabled": the driver
/// station's view unless SparkSim::enable()/disable() has overridden it. This
/// is the resolved answer, which GetEnableSource is not -- it returns the
/// policy.
bool c_SIM_Spark_IsEnabled(c_SIM_Spark_handle handle);

/// Sends one heartbeat in the device's configured mode, taking the enable state
/// from the HAL via areOutputsEnabled(). Called automatically by
/// c_SIM_Spark_TickFirmware; exposed for callers that drive timing themselves.
void c_SIM_Spark_SendHeartbeat(c_SIM_Spark_handle handle);

/// Send a specific heartbeat with an explicit enable state, bypassing both the
/// configured mode and the HAL. Mainly for tests exercising one mechanism.
void c_SIM_Spark_SendUniversalHeartbeat(c_SIM_Spark_handle handle,
                                        bool enabled);

/// Why this device is not moving, or nullptr if it is doing what it was told.
///
/// A device sitting at zero is otherwise indistinguishable from a broken one,
/// and the reason is always knowable from state already decoded. Reasons are
/// ordered most-fundamental first, so a device that is both disabled and
/// faulted reports "not enabled" -- that is what has to be fixed before the
/// fault means anything.
///
/// Returns a static string; the caller does not own it. Implemented in
/// SimStoppedReason.cpp, beside the fault-name table it uses.
const char* c_SIM_Spark_StoppedReason(c_SIM_Spark_handle handle);

/// Asks the firmware to start transmitting a periodic status frame, via a
/// SET_STATUSES_ENABLED command. Idempotent, and out-of-range indices are
/// dropped.
///
/// Mirrors enableFrameIfNeeded() on the hardware path (CANSparkDriver.cpp),
/// which queues a frame after a read of it times out. The simulated firmware
/// likewise sends only what it is asked for, and enables only Status 0 and 1 of
/// its own accord.
///
/// Note this is *not* a period parameter write -- writing kStatus<N>Period sets
/// a period for a frame that stays off. Enablement and period are separate.
void c_SIM_Spark_EnableStatusFrame(c_SIM_Spark_handle handle, int frameIndex);
bool c_SIM_Spark_IsStatusFrameEnabled(c_SIM_Spark_handle handle,
                                      int frameIndex);

void c_SIM_Spark_SetPlantModel(c_SIM_Spark_handle handle, int kind);
int c_SIM_Spark_GetPlantModel(c_SIM_Spark_handle handle);
void c_SIM_Spark_SetPlantConfig(c_SIM_Spark_handle handle, float mass,
                                float gearRatio, float radius, float length,
                                float externalLoad);
/// The motor this device is actually driving. PlantConfig defaults describe a
/// NEO Vortex; SparkSim's constructor supplies the user's real DCMotor so a
/// SPARK MAX driving a NEO does not simulate as a Vortex.
/// Physical end stops for the elevator and arm models. Off by default.
///
/// Units are mechanism-side and depend on the model, the same way `radius` in
/// SetPlantConfig means the drum for an elevator and the wheel for a flywheel:
/// metres of carriage travel for the elevator, degrees of arm rotation for the
/// arm, with zero horizontal so they line up with the model's gravity term. The
/// flywheel has no meaningful travel limit and ignores them.
///
/// Separate from SetPlantConfig rather than more arguments on it, so existing
/// callers and their saved configurations keep working unchanged.
void c_SIM_Spark_SetPlantLimits(c_SIM_Spark_handle handle, bool enabled,
                                float minTravel, float maxTravel);
void c_SIM_Spark_GetPlantLimits(c_SIM_Spark_handle handle, bool* enabled,
                                float* minTravel, float* maxTravel);

/// `stallCurrentAmps` drives both the current model and the thermal model.
void c_SIM_Spark_SetMotorCharacteristics(c_SIM_Spark_handle handle,
                                         float freeSpeedRPM,
                                         float stallTorqueNm,
                                         float stallCurrentAmps);
float c_SIM_Spark_GetPlantFreeSpeed(c_SIM_Spark_handle handle);

/// Reads back what SetPlantConfig last stored. Any pointer may be null.
void c_SIM_Spark_GetPlantConfig(c_SIM_Spark_handle handle, float* mass,
                                float* gearRatio, float* radius, float* length,
                                float* externalLoad);

float c_SIM_Spark_GetPlantPosition(c_SIM_Spark_handle handle);

/// Sets the built-in model and everything that describes it at once, so the
/// tick never steps a half-configured model. `kind` is a PlantModelKind.
/// `inertia` (kg m^2) is the flywheel's moment of inertia; zero uses mass and
/// radius. Travel limits are as c_SIM_Spark_SetPlantLimits takes them.
void c_SIM_Spark_SetPlant(c_SIM_Spark_handle handle, int kind, float mass,
                          float inertia, float gearRatio, float radius,
                          float length, bool limitsEnabled, float minTravel,
                          float maxTravel);
/// Reads back what c_SIM_Spark_SetPlant stored. Any pointer may be null.
void c_SIM_Spark_GetPlant(c_SIM_Spark_handle handle, int* kind, float* mass,
                          float* inertia, float* gearRatio, float* radius,
                          float* length, bool* limitsEnabled, float* minTravel,
                          float* maxTravel);
/// The load on the mechanism: newton metres for a flywheel, arm or motor
/// shaft, newtons for an elevator's carriage.
void c_SIM_Spark_SetPlantLoad(c_SIM_Spark_handle handle, float load);
float c_SIM_Spark_GetPlantLoad(c_SIM_Spark_handle handle);
/// Robot code's load: a force for an elevator, a torque for anything else.
/// The wrong one for the device's plant is reported and ignored.
void c_SIM_Spark_SetLoadFromCode(c_SIM_Spark_handle handle, float load,
                                 bool isForce);
/// The voltage the device applied on the latest step: its applied output times
/// the bus voltage it saw. What iterate() hands back.
float c_SIM_Spark_GetAppliedVoltage(c_SIM_Spark_handle handle);

/// One sensor's noise. `sensor` is a rev::sim::NoiseSensor and `mode` a
/// rev::sim::NoiseMode; `stdDev` is in the sensor's unit (rotations, or volts
/// for the analog sensor) and used by kGaussian only. For kCustom, `fn` is
/// called every simulated millisecond with `context`, under the simulation's
/// lock, and `release(context)` once it is replaced or its device goes away.
void c_SIM_Spark_SetSensorNoise(c_SIM_Spark_handle handle, int sensor, int mode,
                                double stdDev,
                                double (*fn)(void* context, double truth),
                                void* context, void (*release)(void* context));
/// Reads back a sensor's noise mode and Gaussian deviation. Either pointer may
/// be null.
void c_SIM_Spark_GetSensorNoise(c_SIM_Spark_handle handle, int sensor,
                                int* mode, double* stdDev);
/// The HALSIM "before" hook: measures the simulated time since the last cycle
/// in whole milliseconds, carrying any remainder. Returns the milliseconds
/// measured.
uint32_t c_SIM_Spark_BeginRobotCycle(void);
/// One step of the headless clock: everything simulated time has moved since
/// the last step, unless a robot loop has begun a cycle in the last 100 ms of
/// simulated time, in which case that loop is driving and this does nothing.
/// Takes the device-list lock before measuring the time, so a frame delivered
/// under that lock comes wholly before or wholly after the step.
void c_SIM_Spark_HeadlessTick(void);
/// How many simulated SPARKs exist right now.
int c_SIM_Spark_GetDeviceCount(void);
/// Starts the step clock from now: time that passed while nothing was
/// simulated is not owed to the first device that appears.
void c_SIM_Spark_RestartCycleClock(void);
/// Forgets any robot loop and restarts the step clock from now, so the next
/// test's devices are stepped by the headless clock from its first step.
void c_SIM_Spark_ResetClockForTest(void);
/// References on the headless clock (SimClock.cpp). The first starts it, with
/// its first alarm already armed; the last stops it. Called outside every
/// device lock.
void c_SIM_Clock_Retain(void);
void c_SIM_Clock_Release(void);
/// The headless clock's step, taken now rather than at its next alarm, while
/// the clock is running and WPILib's time is paused; otherwise nothing. The
/// clock's own step at the same time then finds nothing left to do.
void c_SIM_Clock_CatchUp(void);

/// The HALSIM "after" hook: auto-ticks every device not driven by iterate()
/// through the time c_SIM_Spark_BeginRobotCycle measured.
void c_SIM_Spark_EndRobotCycle(void);

void c_SIM_Spark_AutoTickAll(uint32_t dt_ms);

void c_SIM_Spark_RecordFrame(c_SIM_Spark_handle handle, uint32_t frameId,
                             const uint8_t* data, uint8_t len, bool isTx);

/// This device's bounded record of frames crossing the firmware boundary.
const rev::sim::CANFrameLog& c_SIM_Spark_GetFrameLog(c_SIM_Spark_handle handle);
void c_SIM_Spark_ClearFrameLog(c_SIM_Spark_handle handle);
uint8_t c_SIM_Spark_GetSparkModel(c_SIM_Spark_handle handle);

/// The setpoint REVLib last *commanded*, not the one the device says it is
/// running. The GUI shows the two side by side; the device's own answer comes
/// off status 8, through SimStatusCache.
float c_SIM_Spark_GetSetpoint(c_SIM_Spark_handle handle);

c_SIM_Spark_ExtOrAltEncoder_handle c_SIM_Spark_GetOrCreateSimExtOrAltEncoder(
    c_SIM_Spark_handle handle);
c_SIM_Spark_AbsoluteEncoder_handle c_SIM_Spark_GetOrCreateSimAbsoluteEncoder(
    c_SIM_Spark_handle handle);
c_SIM_Spark_AnalogSensor_handle c_SIM_Spark_GetOrCreateSimAnalogSensor(
    c_SIM_Spark_handle handle);
c_SIM_Spark_LimitSwitch_handle c_SIM_Spark_GetOrCreateSimForwardLimitSwitch(
    c_SIM_Spark_handle handle);
c_SIM_Spark_LimitSwitch_handle c_SIM_Spark_GetOrCreateSimReverseLimitSwitch(
    c_SIM_Spark_handle handle);
c_SIM_Spark_RelativeEncoder_handle c_SIM_Spark_GetOrCreateSimRelativeEncoder(
    c_SIM_Spark_handle handle);

void c_SIM_Spark_SetSimRelativeEncoderPosition(
    c_SIM_Spark_RelativeEncoder_handle handle, double position);
double c_SIM_Spark_GetSimRelativeEncoderPosition(
    c_SIM_Spark_RelativeEncoder_handle handle);
void c_SIM_Spark_SetSimRelativeEncoderVelocity(
    c_SIM_Spark_RelativeEncoder_handle handle, double velocity);
double c_SIM_Spark_GetSimRelativeEncoderVelocity(
    c_SIM_Spark_RelativeEncoder_handle handle);

void c_SIM_Spark_SetSimExtOrAltEncoderPosition(
    c_SIM_Spark_ExtOrAltEncoder_handle handle, double position);
double c_SIM_Spark_GetSimExtOrAltEncoderPosition(
    c_SIM_Spark_ExtOrAltEncoder_handle handle);
void c_SIM_Spark_SetSimExtOrAltEncoderVelocity(
    c_SIM_Spark_ExtOrAltEncoder_handle handle, double velocity);
double c_SIM_Spark_GetSimExtOrAltEncoderVelocity(
    c_SIM_Spark_ExtOrAltEncoder_handle handle);

void c_SIM_Spark_SetSimAbsoluteEncoderPosition(
    c_SIM_Spark_AbsoluteEncoder_handle handle, double position);
double c_SIM_Spark_GetSimAbsoluteEncoderPosition(
    c_SIM_Spark_AbsoluteEncoder_handle handle);
void c_SIM_Spark_SetSimAbsoluteEncoderVelocity(
    c_SIM_Spark_AbsoluteEncoder_handle handle, double velocity);
double c_SIM_Spark_GetSimAbsoluteEncoderVelocity(
    c_SIM_Spark_AbsoluteEncoder_handle handle);

void c_SIM_Spark_SetSimAnalogSensorVoltage(
    c_SIM_Spark_AnalogSensor_handle handle, double voltage);
double c_SIM_Spark_GetSimAnalogSensorVoltage(
    c_SIM_Spark_AnalogSensor_handle handle);

}  // extern "C"

#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__clang__)
#pragma clang diagnostic pop
#endif
#include <functional>

namespace rev::sim {

/// Told when a simulated SPARK is created and when it is retired. The
/// simulation GUI listens to give each device a window; the simulator itself
/// needs no listener.
///
/// Both are called outside the device lock. `retired` returns only once the
/// listener is done with the handle, so the device can be freed after it.
struct SparkDeviceObserver {
    std::function<void(int deviceId, c_SIM_Spark_handle handle)> created;
    std::function<void(int busId, int deviceId)> retired;
};

/// Adds an observer for the life of the process. Devices that already exist
/// are not replayed to it.
void AddSparkDeviceObserver(SparkDeviceObserver observer);

}  // namespace rev::sim
