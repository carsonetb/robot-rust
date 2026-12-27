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

/// Decoded state from the firmware's periodic status frames. This is the single
/// read path for firmware-computed values: faults, temperatures, currents,
/// limit state, and applied output all arrive here rather than through direct
/// getters.
class SimStatusCache {
public:
    void Ingest(uint32_t frameId, const uint8_t* data, uint8_t len);

    // Status 0
    float AppliedOutput() const { return m_appliedOutput; }
    float BusVoltage() const { return m_busVoltage; }
    float OutputCurrent() const { return m_outputCurrent; }
    uint8_t MotorTemperature() const { return m_motorTemperature; }
    bool HardForwardLimitReached() const { return m_hardForwardLimit; }
    bool HardReverseLimitReached() const { return m_hardReverseLimit; }
    bool SoftForwardLimitReached() const { return m_softForwardLimit; }
    bool SoftReverseLimitReached() const { return m_softReverseLimit; }
    bool Inverted() const { return m_inverted; }
    uint8_t SparkModel() const { return m_sparkModel; }
    bool PrimaryHeartbeatLock() const { return m_primaryHeartbeatLock; }
    bool HasReceivedStatus0() const { return m_receivedStatus0; }

    // Status 1 -- faults and sticky faults, bit-packed identically to
    // SparkBase::GetFaults()/GetStickyFaults() (see c_Spark_Fault in
    // CANSparkDriver.h): bit 0 = other, 1 = motor type, 2 = sensor, 3 = CAN,
    // 4 = temperature, 5 = DRV, 6 = ESC EEPROM, 7 = firmware.
    uint16_t Faults() const { return m_faults; }
    uint16_t StickyFaults() const { return m_stickyFaults; }
    // Status 1 also carries IS_FOLLOWER. The device decides whether it is
    // following -- START_FOLLOWER_MODE can be refused when the leader-ID
    // parameter is unset -- so this is the only honest source for it.
    bool IsFollower() const { return m_isFollower; }
    bool HasReceivedStatus1() const { return m_receivedStatus1; }

    // Status 2 — the firmware's own position/velocity estimate
    float Position() const { return m_position; }
    float Velocity() const { return m_velocity; }
    bool HasReceivedStatus2() const { return m_receivedStatus2; }

    // Status 3 — the analog sensor. The firmware derives position and velocity
    // from the injected voltage through its own conversion factors; these are
    // that derivation's result, not the numbers anyone typed in.
    float AnalogVoltage() const { return m_analogVoltage; }
    float AnalogVelocity() const { return m_analogVelocity; }
    float AnalogPosition() const { return m_analogPosition; }
    bool HasReceivedStatus3() const { return m_receivedStatus3; }

    // Status 4 — the external/alternate encoder, after the firmware has applied
    // its inversion and conversion factors.
    float ExternalOrAltEncoderPosition() const {
        return m_extOrAltEncoderPosition;
    }
    float ExternalOrAltEncoderVelocity() const {
        return m_extOrAltEncoderVelocity;
    }
    bool HasReceivedStatus4() const { return m_receivedStatus4; }

    // Status 5 — the duty-cycle (absolute) encoder, likewise after the
    // firmware's inversion and zero offset.
    float DutyCycleEncoderPosition() const {
        return m_dutyCycleEncoderPosition;
    }
    float DutyCycleEncoderVelocity() const {
        return m_dutyCycleEncoderVelocity;
    }
    bool HasReceivedStatus5() const { return m_receivedStatus5; }

    // Status 6 — the duty-cycle encoder's raw signal, with no inversion or
    // conversion applied.
    float UnadjustedDutyCycle() const { return m_unadjustedDutyCycle; }
    float DutyCyclePeriod() const { return m_dutyCyclePeriod; }
    uint8_t DutyCycleNoSignal() const { return m_dutyCycleNoSignal; }
    bool HasReceivedStatus6() const { return m_receivedStatus6; }

    // Status 7 — the closed-loop integrator's accumulated error.
    float IAccumulation() const { return m_iAccumulation; }
    bool HasReceivedStatus7() const { return m_receivedStatus7; }

    // Status 8 — the setpoint the firmware is actually running, which is not
    // necessarily the last one REVLib sent: the firmware times a setpoint out
    // when it stops hearing it, and clamps what it keeps.
    float Setpoint() const { return m_setpoint; }
    bool IsAtSetpoint() const { return m_isAtSetpoint; }
    uint8_t SelectedPidSlot() const { return m_selectedPidSlot; }
    bool HasReceivedStatus8() const { return m_receivedStatus8; }

    // Status 9 — MAXMotion's internal, intermediate profile targets.
    float MAXMotionPositionSetpoint() const {
        return m_maxMotionPositionSetpoint;
    }
    float MAXMotionVelocitySetpoint() const {
        return m_maxMotionVelocitySetpoint;
    }
    bool HasReceivedStatus9() const { return m_receivedStatus9; }

private:
    float m_appliedOutput = 0.0f;
    float m_busVoltage = 0.0f;
    float m_outputCurrent = 0.0f;
    uint8_t m_motorTemperature = 0;
    bool m_hardForwardLimit = false;
    bool m_hardReverseLimit = false;
    bool m_softForwardLimit = false;
    bool m_softReverseLimit = false;
    bool m_inverted = false;
    uint8_t m_sparkModel = 0;
    bool m_primaryHeartbeatLock = false;
    bool m_receivedStatus0 = false;

    uint16_t m_faults = 0;
    uint16_t m_stickyFaults = 0;
    bool m_isFollower = false;
    bool m_receivedStatus1 = false;

    float m_position = 0.0f;
    float m_velocity = 0.0f;
    bool m_receivedStatus2 = false;

    float m_analogVoltage = 0.0f;
    float m_analogVelocity = 0.0f;
    float m_analogPosition = 0.0f;
    bool m_receivedStatus3 = false;

    float m_extOrAltEncoderPosition = 0.0f;
    float m_extOrAltEncoderVelocity = 0.0f;
    bool m_receivedStatus4 = false;

    float m_dutyCycleEncoderPosition = 0.0f;
    float m_dutyCycleEncoderVelocity = 0.0f;
    bool m_receivedStatus5 = false;

    float m_unadjustedDutyCycle = 0.0f;
    float m_dutyCyclePeriod = 0.0f;
    uint8_t m_dutyCycleNoSignal = 0;
    bool m_receivedStatus6 = false;

    float m_iAccumulation = 0.0f;
    bool m_receivedStatus7 = false;

    float m_setpoint = 0.0f;
    bool m_isAtSetpoint = false;
    uint8_t m_selectedPidSlot = 0;
    bool m_receivedStatus8 = false;

    float m_maxMotionPositionSetpoint = 0.0f;
    float m_maxMotionVelocitySetpoint = 0.0f;
    bool m_receivedStatus9 = false;
};

}  // namespace rev::sim

// C-linkage entry point for the test suite. symbols.txt (the allow-list that
// controls what REVLibDriver exports on every platform) cannot portably name a
// C++ mangled symbol: MSVC and the Itanium ABI decorate names differently, and
// one text file feeds both a Windows .def EXPORTS list and a Unix linker
// version-script. Ingest() is the only out-of-line member -- every accessor is
// inline in this header and so needs no export -- so this single wrapper is
// all test code needs to reach the cache across the shared-library boundary.
extern "C" {
void c_SIM_SimStatusCache_Ingest(rev::sim::SimStatusCache* cache,
                                 uint32_t frameId, const uint8_t* data,
                                 uint8_t len);
}  // extern "C"

#endif
