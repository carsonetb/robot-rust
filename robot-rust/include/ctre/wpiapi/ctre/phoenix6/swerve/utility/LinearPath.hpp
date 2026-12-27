/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/swerve/utility/Kinematics.hpp"
#include <wpi/math/trajectory/HolonomicTrajectory.hpp>
#include <wpi/math/trajectory/TrapezoidProfile.hpp>

namespace ctre {
namespace phoenix6 {
namespace swerve {

/** Constraints for a linear path. */
struct LinearPathConstraints {
    using TranslationConstraints = wpi::math::TrapezoidProfileConstraints<wpi::units::meters>;
    using RotationConstraints = wpi::math::TrapezoidProfileConstraints<wpi::units::radians>;

    /** \brief The constraints on the profiled translational motion. */
    TranslationConstraints translation;
    /** \brief The constraints on the profiled rotational motion. */
    RotationConstraints rotation;

    /**
     * \brief Constructs constraints for a linear path.
     *
     * \param translation The constraints on the profiled translational motion
     * \param rotation The constraints on the profiled rotational motion
     */
    constexpr LinearPathConstraints(
        TranslationConstraints translation,
        RotationConstraints rotation
    ) :
        translation{translation},
        rotation{rotation}
    {}
};

/**
 * \brief A linear path generator for a holonomic drivetrain (i.e. swerve or mechanum).
 * This generates profiled setpoints for the robot along a straight line
 * based on trapezoidal velocity constraints (using wpi#math#TrapezoidProfile).
 *
 * Initialization:
 * ```
 * LinearPathConstraints constraints{
 *     wpi::math::TrapezoidProfile::Constraints{kMaxV, kMaxA},
 *     wpi::math::TrapezoidProfile::Constraints{kMaxOmega, kMaxAlpha}
 * };
 * wpi::math::HolonomicTrajectory path = LinearPath::Generate(
 *     constraints,
 *     LinearPath::State{initialPose, initialFieldVelocity},
 *     LinearPath::State{targetPose, targetFieldVelocity}
 * );
 * ```
 *
 * Run on update:
 * ```
 * auto const sample = path.SampleAt(time);
 * ```
 */
class LinearPath {
public:
    using Constraints = LinearPathConstraints;
    using Sample = wpi::math::HolonomicSample;

    /** \brief Path state. */
    struct State {
        /** \brief The pose at this state. */
        Pose2d pose{};
        /** \brief The field-centric velocity at this state. */
        ChassisVelocities velocity{};

        constexpr bool operator==(State const &) const = default;
    };

private:
    using TranslationProfile = wpi::math::TrapezoidProfile<wpi::units::meters>;
    using RotationProfile = wpi::math::TrapezoidProfile<wpi::units::radians>;

    /**
     * \brief Calculates the component of the velocity in the direction of travel.
     *
     * \param velocity The field-centric chassis velocity
     * \param heading The heading of the direction of travel
     * \returns Component of velocity in the direction of the heading
     */
    static constexpr wpi::units::meters_per_second_t CalculateVelocityAtHeading(ChassisVelocities const &velocity, Rotation2d const &heading)
    {
        // vel = <vx, vy> ⋅ <cos(heading), sin(heading)>
        // vel = vx * cos(heading) + vy * sin(heading)
        return velocity.vx * heading.Cos() + velocity.vy * heading.Sin();
    }

    static Sample CreateSample(
        wpi::units::second_t time,
        TranslationProfile::Sample const &linearSample,
        RotationProfile::Sample const &angularSample,
        Pose2d const &initialPose,
        Rotation2d const &heading
    ) {
        return Sample{
            time,
            Pose2d{
                initialPose.X() + linearSample.position * heading.Cos(),
                initialPose.Y() + linearSample.position * heading.Sin(),
                Rotation2d{angularSample.position}
            },
            ChassisVelocities{
                linearSample.velocity * heading.Cos(),
                linearSample.velocity * heading.Sin(),
                angularSample.velocity
            },
            ChassisAccelerations{
                linearSample.acceleration * heading.Cos(),
                linearSample.acceleration * heading.Sin(),
                angularSample.acceleration
            }
        };
    }

public:
    LinearPath() = delete;

    /**
     * \brief Generates a holonomic trajectory following a linear path.
     *
     * \param constraints The constraints on the path
     * \param current The current state
     * \param goal The desired state when the path is complete
     * \returns The trajectory from the current state to the goal state
     */
    static wpi::math::HolonomicTrajectory Generate(Constraints const &constraints, State const &current, State const &goal)
    {
        auto const initialPose = current.pose;

        Rotation2d heading;
        TranslationProfile::State linearStart;
        TranslationProfile::State linearGoal;
        {
            // pull out the translation from our initial pose to the target
            auto const translation = goal.pose.Translation() - current.pose.Translation();
            // pull out distance and heading to the target
            auto const distance = translation.Norm();
            auto const headingOpt = translation.Angle();
            heading = headingOpt.value_or(Rotation2d{});

            if (headingOpt) {
                // start at current velocity in the direction of travel
                auto const startVel = CalculateVelocityAtHeading(current.velocity, heading);
                linearStart = TranslationProfile::State{0_m, startVel};

                // end at goal velocity in the direction of travel
                auto const goalVel = CalculateVelocityAtHeading(goal.velocity, heading);
                linearGoal = TranslationProfile::State{distance, goalVel};
            } else {
                // no valid heading, assume 0 velocity
                linearStart = TranslationProfile::State{0_m, 0_mps};
                linearGoal = TranslationProfile::State{distance, 0_mps};
            }
        }

        RotationProfile::State const angularStart{
            current.pose.Rotation().Radians(),
            current.velocity.omega
        };
        // wrap the angular goal so we take the shortest path
        RotationProfile::State const angularGoal{
            current.pose.Rotation().Radians() +
                (goal.pose.Rotation() - current.pose.Rotation()).Radians(),
            goal.velocity.omega
        };

        auto const linearProfile = TranslationProfile::Generate(constraints.translation, linearStart, linearGoal);
        auto const angularProfile = RotationProfile::Generate(constraints.rotation, angularStart, angularGoal);

        std::vector<Sample> samples;
        samples.reserve(linearProfile.Samples().size() + angularProfile.Samples().size() - 1);
        // insert samples based on the linear profile
        for (auto const &linearSample : linearProfile.Samples()) {
            auto const angularSample = angularProfile.SampleAt(linearSample.time);
            samples.emplace_back(CreateSample(
                linearSample.time,
                linearSample,
                angularSample,
                initialPose,
                heading
            ));
        }
        // insert samples based on the angular profile
        for (auto const &angularSample : angularProfile.Samples()) {
            // check if we've already inserted a sample with the same time
            if (
                angularSample.time == 0_s ||
                std::ranges::binary_search(
                    samples.begin(), samples.end(), angularSample.time, {}, &Sample::time
                )
            ) [[unlikely]] {
                continue;
            }

            auto const linearSample = linearProfile.SampleAt(angularSample.time);
            samples.emplace_back(CreateSample(
                angularSample.time,
                linearSample,
                angularSample,
                initialPose,
                heading
            ));
        }

        return wpi::math::HolonomicTrajectory{std::move(samples)};
    }
};

}
}
}
