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

// A GoogleTest fixture, for robot projects whose tests use GoogleTest as
// WPILib's C++ template does. Header-only: REVLib itself does not depend on
// GoogleTest, and nothing here is compiled until a test includes it.

#include <gtest/gtest.h>

#include <wpi/hal/HAL.h>
#include <wpi/simulation/SimHooks.hpp>

#include "rev/sim/REVSim.h"

namespace rev::sim {

/// Makes each test a deterministic simulation: WPILib's clock is paused for
/// the test, so simulated time moves only when the test steps it with
/// REVSim::Step() or wpi::sim::StepTiming(), and the simulation starts from its
/// defaults.
///
///     class ShooterTest : public rev::sim::REVSimTest {};
///     TEST_F(ShooterTest, SpinsUp) { ... }
///
/// Tests that use it run one at a time: the simulation is shared by the whole
/// process.
class REVSimTest : public ::testing::Test {
protected:
    void SetUp() override {
        HAL_Initialize();
        wpi::sim::PauseTiming();
        REVSim::Reset();
    }

    void TearDown() override {
        REVSim::Reset();
        wpi::sim::ResumeTiming();
    }
};

}  // namespace rev::sim
