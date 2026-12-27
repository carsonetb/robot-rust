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

#include <wpi/units/angle.hpp>
#include <wpi/units/length.hpp>
#include <wpi/units/mass.hpp>
#include <wpi/units/moment_of_inertia.hpp>

namespace rev::sim {

/// One of REVLib's built-in physics models: a mechanism a simulated SPARK
/// drives with no simulation code to write. Set it with SparkSim::SetPlant();
/// the simulation steps it with the device, every millisecond.
///
/// These are deliberately simple: a few parameters, opinionated defaults,
/// nothing to plumb. For a fuller model, use one of WPILib's (FlywheelSim,
/// ElevatorSim, SingleJointedArmSim, DCMotorSim) and hand its state to
/// SparkSim::Iterate(), which takes the device off its REVPlant.
///
/// Gear ratios are motor rotations per mechanism rotation. A device with no
/// model set drives MotorShaft(), so it moves when commanded.
class REVPlant {
public:
    /// Which model. The values match the simulator's own.
    enum class Kind {
        kNone = 0,       ///< Nothing moves the device but robot code.
        kFlywheel = 1,   ///< A flywheel.
        kElevator = 2,   ///< An elevator lifting a carriage against gravity.
        kArm = 3,        ///< A single-jointed arm swinging against gravity.
        kMotorShaft = 4  ///< The motor's own rotor and nothing else.
    };

    /// The motor's own rotor and nothing else: the default for a device with
    /// no model set. It spins up in about 20 ms to the free speed the applied
    /// voltage allows.
    static REVPlant MotorShaft() { return REVPlant{Kind::kMotorShaft}; }

    /// No model: the device moves only when robot code moves it.
    static REVPlant None() { return REVPlant{Kind::kNone}; }

    /// A flywheel. `gearRatio` is motor rotations per flywheel rotation.
    static REVPlant Flywheel(wpi::units::kilogram_square_meter_t moi,
                             double gearRatio) {
        REVPlant plant{Kind::kFlywheel};
        plant.m_inertia = moi;
        plant.m_gearRatio = gearRatio;
        return plant;
    }

    /// An elevator lifting a carriage against gravity, with no travel limits.
    /// `gearRatio` is motor rotations per drum rotation.
    static REVPlant Elevator(wpi::units::kilogram_t carriageMass,
                             wpi::units::meter_t drumRadius, double gearRatio) {
        REVPlant plant{Kind::kElevator};
        plant.m_mass = carriageMass;
        plant.m_radius = drumRadius;
        plant.m_gearRatio = gearRatio;
        return plant;
    }

    /// An elevator that stops dead at either end of its travel. Height is
    /// measured from where the device's position reads zero.
    static REVPlant Elevator(wpi::units::kilogram_t carriageMass,
                             wpi::units::meter_t drumRadius, double gearRatio,
                             wpi::units::meter_t minHeight,
                             wpi::units::meter_t maxHeight) {
        REVPlant plant = Elevator(carriageMass, drumRadius, gearRatio);
        plant.m_limits = true;
        plant.m_minTravel = minHeight.value();
        plant.m_maxTravel = maxHeight.value();
        return plant;
    }

    /// A single-jointed arm swinging against gravity, modelled as a uniform
    /// rod, with no travel limits. Its angle is zero when horizontal, and is
    /// where the device's position reads zero.
    static REVPlant Arm(wpi::units::kilogram_t armMass,
                        wpi::units::meter_t armLength, double gearRatio) {
        REVPlant plant{Kind::kArm};
        plant.m_mass = armMass;
        plant.m_length = armLength;
        plant.m_gearRatio = gearRatio;
        return plant;
    }

    /// An arm that stops dead at either end of its travel.
    static REVPlant Arm(wpi::units::kilogram_t armMass,
                        wpi::units::meter_t armLength, double gearRatio,
                        wpi::units::degree_t minAngle,
                        wpi::units::degree_t maxAngle) {
        REVPlant plant = Arm(armMass, armLength, gearRatio);
        plant.m_limits = true;
        plant.m_minTravel = minAngle.value();
        plant.m_maxTravel = maxAngle.value();
        return plant;
    }

    Kind GetKind() const { return m_kind; }
    double GetGearRatio() const { return m_gearRatio; }
    bool HasTravelLimits() const { return m_limits; }
    /// The flywheel's moment of inertia; zero for other models.
    wpi::units::kilogram_square_meter_t GetMomentOfInertia() const {
        return m_kind == Kind::kFlywheel
                   ? m_inertia
                   : wpi::units::kilogram_square_meter_t{0};
    }
    /// The elevator's carriage mass or the arm's mass; zero otherwise.
    wpi::units::kilogram_t GetMass() const {
        return (m_kind == Kind::kElevator || m_kind == Kind::kArm)
                   ? m_mass
                   : wpi::units::kilogram_t{0};
    }
    /// The elevator's drum radius; zero otherwise.
    wpi::units::meter_t GetDrumRadius() const {
        return m_kind == Kind::kElevator ? m_radius : wpi::units::meter_t{0};
    }
    /// The arm's length; zero otherwise.
    wpi::units::meter_t GetArmLength() const {
        return m_kind == Kind::kArm ? m_length : wpi::units::meter_t{0};
    }
    /// The elevator's travel, if it has limits; zeros otherwise.
    wpi::units::meter_t GetMinHeight() const {
        return wpi::units::meter_t{IsLimited(Kind::kElevator) ? m_minTravel
                                                              : 0};
    }
    wpi::units::meter_t GetMaxHeight() const {
        return wpi::units::meter_t{IsLimited(Kind::kElevator) ? m_maxTravel
                                                              : 0};
    }
    /// The arm's travel, if it has limits; zeros otherwise.
    wpi::units::degree_t GetMinAngle() const {
        return wpi::units::degree_t{IsLimited(Kind::kArm) ? m_minTravel : 0};
    }
    wpi::units::degree_t GetMaxAngle() const {
        return wpi::units::degree_t{IsLimited(Kind::kArm) ? m_maxTravel : 0};
    }

private:
    explicit REVPlant(Kind kind) : m_kind{kind} {}
    bool IsLimited(Kind kind) const { return m_kind == kind && m_limits; }

    Kind m_kind;
    wpi::units::kilogram_square_meter_t m_inertia{0};
    wpi::units::kilogram_t m_mass{0};
    wpi::units::meter_t m_radius{0};
    wpi::units::meter_t m_length{0};
    double m_gearRatio = 1.0;
    bool m_limits = false;
    double m_minTravel = 0;  // metres for an elevator, degrees for an arm
    double m_maxTravel = 0;
};

}  // namespace rev::sim
