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

#include <atomic>

#include <wpi/hardware/bus/CANPort.hpp>

#include "rev/SparkAbsoluteEncoder.h"
#include "rev/SparkAnalogSensor.h"
#include "rev/SparkBase.h"
#include "rev/SparkLimitSwitch.h"
#include "rev/config/SparkExtendedConfigAccessor.h"

namespace rev::spark {

/**
 * Base class for SPARK motor controllers with the extended feature set
 * (SPARK MAX and SPARK Flex): an absolute encoder, an analog sensor and limit
 * switches.
 */
class SparkExtended : public SparkBase {
    friend class SparkMax;
    friend class SparkFlex;
    friend class SparkSim;

public:
    /**
     * Accessor for the parameters shared by every SPARK with the extended
     * feature set. SparkMax and SparkFlex hide this with an accessor for
     * their own model.
     *
     * NOTE: This uses calls that are blocking to retrieve parameters and should
     * be used infrequently.
     */
    SparkExtendedConfigAccessor configAccessor;

    ~SparkExtended() override = default;

    /**
     * Returns an object for interfacing with a connected analog sensor.
     * By default, the mode is set to kAbsolute, thus treating the
     * sensor as an absolute sensor.
     */
    SparkAnalogSensor& GetAnalog();

    /**
     * Returns an object for interfacing with a connected absolute encoder.
     *
     * The default encoder type is assumed to be a duty cycle sensor.
     */
    virtual SparkAbsoluteEncoder& GetAbsoluteEncoder();

    /**
     * Returns an object for interfacing with the forward limit switch connected
     * to the appropriate pins on the data port.
     *
     * This call will disable support for the alternate encoder.
     */
    virtual SparkLimitSwitch& GetForwardLimitSwitch();

    /**
     * Returns an object for interfacing with the reverse limit switch connected
     * to the appropriate pins on the data port.
     *
     * This call will disable support for the alternate encoder.
     */
    virtual SparkLimitSwitch& GetReverseLimitSwitch();

protected:
    /**
     * Create a new object to control a SPARK motor controller with the
     * extended feature set.
     *
     * @param canPort The CAN port this device is connected to.
     * @param deviceID The device ID.
     * @param type     The motor type connected to the controller.
     * @param model    The model (kSparkMax or kSparkFlex) of the controller.
     */
    SparkExtended(wpi::CANPort canPort, int deviceID, MotorType type,
                  SparkModel model);

    SparkAnalogSensor m_AnalogSensor;
    std::atomic<bool> m_analogSensorCreated{false};

    SparkAbsoluteEncoder m_AbsoluteEncoder;
    std::atomic<bool> m_absoluteEncoderCreated{false};

    SparkLimitSwitch m_ForwardLimitSwitch;
    std::atomic<bool> m_forwardLimitSwitchCreated{false};

    SparkLimitSwitch m_ReverseLimitSwitch;
    std::atomic<bool> m_reverseLimitSwitchCreated{false};
};

}  // namespace rev::spark
