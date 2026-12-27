/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/swerve/utility/Geometry.hpp"
#include <wpi/units/acceleration.hpp>
#include <wpi/units/angular_acceleration.hpp>
#include <wpi/units/angular_velocity.hpp>
#include <wpi/units/velocity.hpp>

namespace ctre {
namespace phoenix6 {
namespace swerve {

/**
 * \brief Represents the position of one swerve module.
 */
struct SwerveModulePosition final {
    /**
     * \brief Distance the wheel of a module has traveled
     */
    wpi::units::meter_t distance = 0_m;
    /**
     * \brief Angle of the module.
     */
    Rotation2d angle;

    constexpr SwerveModulePosition Interpolate(SwerveModulePosition const &endValue, double t) const
    {
        return {Lerp(distance, endValue.distance, t), Lerp(angle, endValue.angle, t)};
    }

    constexpr bool operator==(SwerveModulePosition const &other) const
    {
        return wpi::units::math::abs(distance - other.distance) < 1E-9_m &&
               angle == other.angle;
    }
};

/**
 * \brief Represents the velocity of one swerve module.
 */
struct SwerveModuleVelocity final {
    /**
     * \brief Velocity of the wheel of the module.
     */
    wpi::units::meters_per_second_t velocity = 0_mps;
    /**
     * \brief Angle of the module.
     */
    Rotation2d angle = 0_rad;

    /**
     * \brief Minimize the change in the heading this swerve module velocity would
     * require by potentially reversing the direction the wheel spins. If this is
     * used with the PIDController class's continuous input functionality, the
     * furthest a wheel will ever rotate is 90 degrees.
     *
     * \param currentAngle The current module angle.
     * \returns The optimized SwerveModuleVelocity.
     */
    [[nodiscard]]
    constexpr SwerveModuleVelocity Optimize(Rotation2d const &currentAngle) const
    {
        auto const delta = angle - currentAngle;
        if (wpi::units::math::abs(delta.Degrees()) > 90_deg) {
            return {-velocity, angle + Rotation2d{180_deg}};
        } else {
            return {velocity, angle};
        }
    }

    /**
     * \brief Scales velocity by cosine of angle error. This scales down movement
     * perpendicular to the desired direction of travel that can occur when
     * modules change directions. This results in smoother driving.
     *
     * \param currentAngle The current module angle.
     * \returns The scaled SwerveModuleVelocity.
     */
    [[nodiscard]]
    constexpr SwerveModuleVelocity CosineScale(Rotation2d const &currentAngle) const
    {
        return {velocity * (angle - currentAngle).Cos(), angle};
    }

    constexpr bool operator==(SwerveModuleVelocity const &other) const
    {
        return wpi::units::math::abs(velocity - other.velocity) < 1E-9_mps &&
               angle == other.angle;
    }
};

/**
 * \brief Represents the acceleration of one swerve module.
 */
struct SwerveModuleAcceleration final {
    /**
     * \brief Acceleration of the wheel of the module.
     */
    wpi::units::meters_per_second_squared_t acceleration = 0_mps_sq;
    /**
     * \brief Angle of the acceleration vector.
     */
    Rotation2d angle = 0_rad;

    constexpr SwerveModuleAcceleration operator-() const
    {
        return {acceleration, angle + Rotation2d{180_deg}};
    }
    constexpr SwerveModuleAcceleration operator+(SwerveModuleAcceleration const &other) const
    {
        // Convert to Cartesian coordinates, add, then convert back
        auto const thisX = acceleration * angle.Cos();
        auto const thisY = acceleration * angle.Sin();
        auto const otherX = other.acceleration * other.angle.Cos();
        auto const otherY = other.acceleration * other.angle.Sin();

        auto const sumX = thisX + otherX;
        auto const sumY = thisY + otherY;

        auto const resultAcceleration = wpi::units::math::hypot(sumX, sumY);
        auto const resultAngle = Rotation2d{sumX.value(), sumY.value()};

        return {resultAcceleration, resultAngle};
    }
    constexpr SwerveModuleAcceleration operator-(SwerveModuleAcceleration const &other) const
    {
        return *this + (-other);
    }
    constexpr SwerveModuleAcceleration operator*(double scalar) const
    {
        if (scalar < 0) {
            return {-scalar * acceleration, angle + Rotation2d{180_deg}};
        }
        return {scalar * acceleration, angle};
    }
    constexpr SwerveModuleAcceleration operator/(double scalar) const
    {
        return *this * (1.0 / scalar);
    }

    constexpr bool operator==(SwerveModuleAcceleration const &other) const
    {
        return wpi::units::math::abs(acceleration - other.acceleration) < 1E-9_mps_sq &&
               angle == other.angle;
    }
};

/**
 * \brief Represents robot chassis velocities.
 *
 * Although this struct contains similar members compared to a Twist2d, they do
 * NOT represent the same thing. Whereas a Twist2d represents a change in pose
 * w.r.t to the robot frame of reference, a ChassisVelocities struct represents
 * a robot's velocities.
 *
 * A strictly non-holonomic drivetrain, such as a differential drive, should
 * never have a dy component because it can never move sideways. Holonomic
 * drivetrains such as swerve and mecanum will often have all three components.
 */
struct ChassisVelocities final {
    /**
     * \brief Velocity along the x-axis. (Fwd is +)
     */
    wpi::units::meters_per_second_t vx = 0_mps;
    /**
     * \brief Velocity along the y-axis. (Left is +)
     */
    wpi::units::meters_per_second_t vy = 0_mps;
    /**
     * \brief Represents the angular velocity of the robot frame. (CCW is +)
     */
    wpi::units::radians_per_second_t omega = 0_rad_per_s;

    /**
     * \brief Creates a Twist2d from ChassisVelocities.
     *
     * \param dt The duration of the timestep.
     *
     * \returns Twist2d.
     */
    constexpr Twist2d ToTwist2d(wpi::units::second_t dt) const
    {
        return {vx * dt, vy * dt, omega * dt};
    }

    /**
     * \brief Discretizes continuous-time chassis velocities.
     *
     * This function converts continuous-time chassis velocities into
     * discrete-time ones such that when the discrete-time chassis velocities are
     * applied for one timestep, the robot moves as if the velocity components are
     * independent (i.e., the robot moves v_x * dt along the x-axis, v_y * dt
     * along the y-axis, and omega * dt around the z-axis).
     *
     * This is useful for compensating for translational skew when translating and
     * rotating a holonomic (swerve or mecanum) drivetrain. However, scaling down
     * the ChassisVelocities after discretizing (e.g., when desaturating swerve
     * module velocities) rotates the direction of net motion in the opposite
     * direction of rotational velocity, introducing a different translational
     * skew which is not accounted for by discretization.
     *
     * \param dt The duration of the timestep the velocities should be applied for.
     * \returns Discretized ChassisVelocities.
     */
    constexpr ChassisVelocities Discretize(wpi::units::second_t dt) const
    {
        // Construct the desired pose after a timestep, relative to the current
        // pose. The desired pose has decoupled translation and rotation.
        Transform2d desiredTransform{vx * dt, vy * dt, omega * dt};

        // Find the chassis translation/rotation deltas in the robot frame that move
        // the robot from its current pose to the desired pose
        auto const twist = desiredTransform.Log();

        // Turn the chassis translation/rotation deltas into average velocities
        return {twist.dx / dt, twist.dy / dt, twist.dtheta / dt};
    }

    /**
     * \brief Converts this field-relative set of velocities into a robot-relative
     * ChassisVelocities object.
     *
     * \param robotAngle The angle of the robot as measured by a gyroscope. The
     * robot's angle is considered to be zero when it is facing directly away
     * from your alliance station wall. Remember that this should be CCW positive.
     * \returns ChassisVelocities object representing the velocities in the robot's
     * frame of reference.
     */
    constexpr ChassisVelocities ToRobotRelative(Rotation2d const &robotAngle) const
    {
        // CW rotation into chassis frame
        auto const rotated = Translation2d{
            wpi::units::meter_t{vx.value()},
            wpi::units::meter_t{vy.value()}
        }.RotateBy(-robotAngle);
        return {
            wpi::units::meters_per_second_t{rotated.X().value()},
            wpi::units::meters_per_second_t{rotated.Y().value()},
            omega
        };
    }

    /**
     * \brief Converts this robot-relative set of velocities into a field-relative
     * ChassisVelocities object.
     *
     * \param robotAngle The angle of the robot as measured by a gyroscope. The
     * robot's angle is considered to be zero when it is facing directly away
     * from your alliance station wall. Remember that this should be CCW positive.
     * \returns ChassisVelocities object representing the velocities in the field's
     * frame of reference.
     */
    constexpr ChassisVelocities ToFieldRelative(Rotation2d const &robotAngle) const
    {
        // CCW rotation out of chassis frame
        auto const rotated = Translation2d{
            wpi::units::meter_t{vx.value()},
            wpi::units::meter_t{vy.value()}
        }.RotateBy(robotAngle);
        return {
            wpi::units::meters_per_second_t{rotated.X().value()},
            wpi::units::meters_per_second_t{rotated.Y().value()},
            omega
        };
    }

    constexpr ChassisVelocities operator-() const { return {-vx, -vy, -omega}; }
    constexpr ChassisVelocities operator+(ChassisVelocities const &other) const
    {
        return {vx + other.vx, vy + other.vy, omega + other.omega};
    }
    constexpr ChassisVelocities operator-(ChassisVelocities const &other) const
    {
        return *this + -other;
    }
    constexpr ChassisVelocities operator*(double scalar) const
    {
        return {scalar * vx, scalar * vy, scalar * omega};
    }
    constexpr ChassisVelocities operator/(double scalar) const
    {
        return *this * (1.0 / scalar);
    }

    constexpr bool operator==(ChassisVelocities const &) const = default;
};

/**
 * \brief Represents robot chassis accelerations.
 *
 * A strictly non-holonomic drivetrain, such as a differential drive, should
 * never have an ay component because it can never move sideways. Holonomic
 * drivetrains such as swerve and mecanum will often have all three components.
 */
struct ChassisAccelerations final {
    /**
     * \brief Acceleration along the x-axis. (Fwd is +)
     */
    wpi::units::meters_per_second_squared_t ax = 0_mps_sq;
    /**
     * \brief Acceleration along the y-axis. (Left is +)
     */
    wpi::units::meters_per_second_squared_t ay = 0_mps_sq;
    /**
     * \brief Angular acceleration of the robot frame. (CCW is +)
     */
    wpi::units::radians_per_second_squared_t alpha = 0_rad_per_s_sq;

    /**
     * \brief Converts this field-relative set of accelerations into a robot-relative
     * ChassisAccelerations object.
     *
     * \param robotAngle The angle of the robot as measured by a gyroscope. The
     * robot's angle is considered to be zero when it is facing directly away
     * from your alliance station wall. Remember that this should be CCW positive.
     * \returns ChassisAccelerations object representing the accelerations in the
     * robot's frame of reference.
     */
    constexpr ChassisAccelerations ToRobotRelative(Rotation2d const &robotAngle) const
    {
        // CW rotation into chassis frame
        auto const rotated = Translation2d{
            wpi::units::meter_t{ax.value()},
            wpi::units::meter_t{ay.value()}
        }.RotateBy(-robotAngle);
        return {
            wpi::units::meters_per_second_squared_t{rotated.X().value()},
            wpi::units::meters_per_second_squared_t{rotated.Y().value()},
            alpha
        };
    }

    /**
     * \brief Converts this robot-relative set of accelerations into a field-relative
     * ChassisAccelerations object.
     *
     * \param robotAngle The angle of the robot as measured by a gyroscope. The
     * robot's angle is considered to be zero when it is facing directly away
     * from your alliance station wall. Remember that this should be CCW positive.
     * \returns ChassisAccelerations object representing the accelerations in the
     * field's frame of reference.
     */
    constexpr ChassisAccelerations ToFieldRelative(Rotation2d const &robotAngle) const
    {
        // CCW rotation out of chassis frame
        auto const rotated = Translation2d{
            wpi::units::meter_t{ax.value()},
            wpi::units::meter_t{ay.value()}
        }.RotateBy(robotAngle);
        return {
            wpi::units::meters_per_second_squared_t{rotated.X().value()},
            wpi::units::meters_per_second_squared_t{rotated.Y().value()},
            alpha
        };
    }

    constexpr ChassisAccelerations operator-() const { return {-ax, -ay, -alpha}; }
    constexpr ChassisAccelerations operator+(ChassisAccelerations const &other) const
    {
        return {ax + other.ax, ay + other.ay, alpha + other.alpha};
    }
    constexpr ChassisAccelerations operator-(ChassisAccelerations const &other) const
    {
        return *this + -other;
    }
    constexpr ChassisAccelerations operator*(double scalar) const
    {
        return {scalar * ax, scalar * ay, scalar * alpha};
    }
    constexpr ChassisAccelerations operator/(double scalar) const
    {
        return *this * (1.0 / scalar);
    }

    constexpr bool operator==(ChassisAccelerations const &) const = default;
};

}
}
}
