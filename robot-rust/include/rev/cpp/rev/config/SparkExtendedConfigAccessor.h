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

#include "rev/config/AbsoluteEncoderConfigAccessor.h"
#include "rev/config/AnalogSensorConfigAccessor.h"
#include "rev/config/LimitSwitchConfigAccessor.h"
#include "rev/config/SparkBaseConfigAccessor.h"

namespace rev::spark {

/**
 * Base class for the config accessors of SPARKs that have the extended
 * feature set (SPARK MAX and SPARK Flex).
 */
class SparkExtendedConfigAccessor : public SparkBaseConfigAccessor {
    friend class SparkExtended;

protected:
    explicit SparkExtendedConfigAccessor(void* sparkHandle);

private:
    void* m_sparkHandle;

public:
    /**
     * Accessor for parameters relating to the absolute encoder. To configure
     * these values, use AbsoluteEncoderConfig and call SparkBase::Configure.
     *
     * <p>NOTE: This uses calls that are blocking to retrieve parameters and
     * should be used infrequently.
     */
    AbsoluteEncoderConfigAccessor absoluteEncoder;

    /**
     * Accessor for parameters relating to the analog sensor. To configure
     * these values, use AnalogSensorConfig and call SparkBase::Configure.
     *
     * <p>NOTE: This uses calls that are blocking to retrieve parameters and
     * should be used infrequently.
     */
    AnalogSensorConfigAccessor analogSensor;

    /**
     * Accessor for parameters relating to the hardware limit switches. To
     * configure these values, use LimitSwitchConfig and call
     * SparkBase::Configure.
     *
     * <p>NOTE: This uses calls that are blocking to retrieve parameters and
     * should be used infrequently.
     */
    LimitSwitchConfigAccessor limitSwitch;

    int GetSmartCurrentFreeLimit();
    int GetSmartCurrentRPMLimit();
    double GetSecondaryCurrentLimit();
    int GetSecondaryCurrentLimitChopCycles();
};  // class SparkExtendedConfigAccessor

}  // namespace rev::spark
