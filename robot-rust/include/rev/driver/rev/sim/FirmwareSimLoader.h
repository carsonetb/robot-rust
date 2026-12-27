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

#if defined(_WIN32) || defined(__APPLE__) || \
    (defined(__linux__) && !defined(__FRC_ROBORIO__))

#include <stdint.h>

namespace rev::sim {

/// Function pointers into spark_flex_sim. Mirrors
/// ../REV-Firmware/spark_flex/Sim/include/spark_flex_sim_api.h exactly.
struct SparkFlexSimAPI {
    /// canId is fixed for the handle's lifetime -- there is no separate
    /// SetCANId entry point.
    int32_t (*Create)(uint8_t canId) = nullptr;
    void (*Destroy)(int32_t handle) = nullptr;
    void (*Init)(int32_t handle) = nullptr;
    /// The model status 0 reports: 1 SPARK Flex, 2 SPARK MAX. The firmware is
    /// the Flex's either way; this is what REVLib's model checks read.
    void (*SetSparkModel)(int32_t handle, uint8_t model) = nullptr;
    /// What is on the motor interface, as the get-motor-interface frame
    /// encodes it: 1 a dock, 2 a NEO Vortex. Outlasts Init.
    void (*SetMotorInterface)(int32_t handle, uint8_t motorInterface) = nullptr;
    void (*Tick)(int32_t handle, uint32_t dt_ms) = nullptr;

    /// isRtr folds what used to be a separate PushCANFrameRtr entry point
    /// into this one. A parameter read is only answered as an RTR.
    void (*PushCANFrame)(int32_t handle, uint32_t id, const uint8_t* data,
                         uint8_t len, bool isRtr) = nullptr;
    bool (*PopCANFrame)(int32_t handle, uint32_t* id, uint8_t* data,
                        uint8_t* len) = nullptr;

    /// Each sensor's position and velocity are one physical state, set
    /// together: the velocity drives the position from here until the next
    /// call replaces both, so a caller that wants to hold position still
    /// passes the sensor's own current velocity back rather than 0.
    void (*RelativeEncoder_Set)(int32_t handle, float rotations,
                                float rpm) = nullptr;
    float (*RelativeEncoder_GetPosition)(int32_t handle) = nullptr;
    float (*RelativeEncoder_GetVelocity)(int32_t handle) = nullptr;

    /// voltsPerSecond is the rate the pin voltage sweeps at until the next
    /// call; 0 holds it steady at `voltage`.
    void (*AnalogSensor_Set)(int32_t handle, float voltage,
                             float voltsPerSecond) = nullptr;
    void (*AlternateEncoder_Set)(int32_t handle, float rotations,
                                 float rpm) = nullptr;
    void (*DutyCycleEncoder_Set)(int32_t handle, float rotations,
                                 float rpm) = nullptr;
    void (*ForwardLimitSwitch_Set)(int32_t handle, bool closed) = nullptr;
    void (*ReverseLimitSwitch_Set)(int32_t handle, bool closed) = nullptr;
    void (*BusVoltage_Set)(int32_t handle, float voltage) = nullptr;
    /// Asked for the phase current before every drive loop iteration, given
    /// the applied output about to be driven. Called with the device's
    /// context held: it must not call back into this API.
    void (*SetPhaseCurrentCallback)(int32_t handle,
                                    float (*fn)(void* context,
                                                float appliedOutput),
                                    void* context) = nullptr;
    void (*MotorTemperature_Set)(int32_t handle, float celsius) = nullptr;

    float (*GetAppliedOutput)(int32_t handle) = nullptr;
    uint32_t (*GetLEDColor)(int32_t handle) = nullptr;
    /// The colour the LED shows at this instant, blink phase included.
    /// GetLEDColor above is phase-independent by design, so a two-colour
    /// blink reads through it as a solid colour.
    uint32_t (*GetLEDDisplayColor)(int32_t handle) = nullptr;
    /// Which branch of the LED state machine chose the current colour --
    /// see spark_flex_sim_api.h's SparkFlexSim_LEDCode for the values.
    int32_t (*GetLEDCode)(int32_t handle) = nullptr;

    bool (*GetParameter)(int32_t handle, uint8_t id, uint32_t* rawValue,
                         int32_t* type) = nullptr;
};

class FirmwareSimLoader {
public:
    static FirmwareSimLoader& GetInstance();

    bool IsLoaded() const { return m_loaded; }

    /// Aborts if the library never loaded.
    const SparkFlexSimAPI& GetAPI() const;

    FirmwareSimLoader(const FirmwareSimLoader&) = delete;
    FirmwareSimLoader& operator=(const FirmwareSimLoader&) = delete;

private:
    FirmwareSimLoader();
    ~FirmwareSimLoader();

    void Load();
    void ResolveSymbol(void** target, const char* name);

    void* m_libHandle = nullptr;
    SparkFlexSimAPI m_api{};
    bool m_loaded = false;
};

}  // namespace rev::sim

// C-linkage entry points for the test suite. symbols.txt (the allow-list
// that controls what REVLibDriver exports on every platform -- a Windows
// .def EXPORTS list and a Unix linker version-script are both generated
// from that one file) cannot portably name a C++ mangled symbol: MSVC and
// Itanium ABI decorate names differently. Test code that needs to reach
// FirmwareSimLoader across the REVLibDriver shared-library boundary must go
// through plain C functions like these instead of the C++ API directly.
extern "C" {
bool c_SIM_FirmwareSimLoader_IsLoaded(void);

/// True only if every function pointer in the resolved API is non-null.
bool c_SIM_FirmwareSimLoader_AllSymbolsResolved(void);

int32_t c_SIM_FirmwareSimLoader_Create(uint8_t canId);
void c_SIM_FirmwareSimLoader_Destroy(int32_t handle);
void c_SIM_FirmwareSimLoader_Init(int32_t handle);
void c_SIM_FirmwareSimLoader_Tick(int32_t handle, uint32_t dt_ms);
float c_SIM_FirmwareSimLoader_GetAppliedOutput(int32_t handle);
}  // extern "C"

#endif
