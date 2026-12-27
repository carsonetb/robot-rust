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

#include <wpi/hardware/bus/CANPort.hpp>

#include "SparkBase.h"
#include "rev/config/SparkLiteConfigAccessor.h"

namespace rev::spark {

class SparkExtendedConfig;

class SparkLite : public SparkBase {
public:
    /**
     * Accessor for SPARK parameter values. This object contains fields and
     * methods to retrieve parameters that have been applied to the device. To
     * set parameters, see SparkBaseConfig and SparkBase::Configure.
     *
     * NOTE: This uses calls that are blocking to retrieve parameters and should
     * be used infrequently.
     */
    SparkLiteConfigAccessor configAccessor;

    /**
     * Create a new object to control a SPARK Lite motor Controller
     *
     * @param canPort The CAN port this device is connected to.
     * @param deviceID The device ID.
     * @param type     The motor type connected to the controller. Brushless
     *                 motor wires must be connected to their matching colors,
     *                 and the hall sensor must be plugged in. Brushed motors
     *                 must be connected to the Red and Black terminals only.
     */
    SparkLite(wpi::CANPort canPort, int deviceID, MotorType type);

    /**
     * Closes the SPARK Lite Controller
     */
    ~SparkLite() override = default;

    using SparkBase::Configure;
    using SparkBase::ConfigureAsync;

    /**
     * SPARK Lite does not support the extended feature set, so a SparkMaxConfig
     * or SparkFlexConfig cannot be applied to it. Use a SparkLiteConfig, or
     * apply the other config to a SparkLiteConfig with
     * SparkLiteConfig::Apply(SparkBaseConfig&) first.
     */
    REVLibError Configure(SparkExtendedConfig& config, rev::ResetMode resetMode,
                          rev::PersistMode persistMode) = delete;

    /**
     * SPARK Lite does not support the extended feature set, so a SparkMaxConfig
     * or SparkFlexConfig cannot be applied to it. Use a SparkLiteConfig, or
     * apply the other config to a SparkLiteConfig with
     * SparkLiteConfig::Apply(SparkBaseConfig&) first.
     */
    REVLibError ConfigureAsync(SparkExtendedConfig& config,
                               rev::ResetMode resetMode,
                               rev::PersistMode persistMode) = delete;
};

}  // namespace rev::spark
