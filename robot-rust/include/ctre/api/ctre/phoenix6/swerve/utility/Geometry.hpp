/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include <gcem.hpp>
#include <wpi/units/angle.hpp>
#include <wpi/units/area.hpp>
#include <wpi/units/length.hpp>
#include <wpi/units/math.hpp>
#include <optional>
#include <span>

namespace ctre {
namespace phoenix6 {
namespace swerve {

/**
 * \brief Linearly interpolates between two values.
 *
 * \param startValue The start value.
 * \param endValue The end value.
 * \param t The fraction for interpolation.
 *
 * \returns The interpolated value.
 */
template <typename T>
static constexpr T Lerp(T const &startValue, T const &endValue, double t)
{
    return startValue + (endValue - startValue) * t;
}

/**
 * \brief A rotation in a 2D coordinate frame represented by a point on the unit circle
 * (cosine and sine).
 *
 * The angle is continuous, that is if a Rotation2d is constructed with 361
 * degrees, it will return 361 degrees. This allows algorithms that wouldn't
 * want to see a discontinuity in the rotations as it sweeps past from 360 to 0
 * on the second time around.
 */
class Rotation2d final {
    double m_cos = 1.0;
    double m_sin = 0.0;

public:
    /**
     * \brief Constructs a Rotation2d with a default angle of 0 degrees.
     */
    constexpr Rotation2d() = default;

    /**
     * \brief Constructs a Rotation2d with the given angle.
     *
     * \param value The value of the angle.
     */
    constexpr Rotation2d(wpi::units::angle_unit auto value) :
        m_cos{wpi::units::math::cos(value)},
        m_sin{wpi::units::math::sin(value)}
    {}

    /**
     * \brief Constructs a Rotation2d with the given x and y (cosine and sine)
     * components. The x and y don't have to be normalized.
     *
     * \param x The x component or cosine of the rotation.
     * \param y The y component or sine of the rotation.
     */
    constexpr Rotation2d(double x, double y)
    {
        double magnitude = gcem::hypot(x, y);
        if (magnitude > 1e-6) {
            m_sin = y / magnitude;
            m_cos = x / magnitude;
        } else {
            m_sin = 0.0;
            m_cos = 1.0;
        }
    }

    /**
     * \brief Returns the radian value of the rotation.
     *
     * \returns The radian value of the rotation.
     */
    constexpr wpi::units::radian_t Radians() const
    {
        return wpi::units::math::atan2(wpi::units::scalar_t{m_sin}, wpi::units::scalar_t{m_cos});
    }
    /**
     * \brief Returns the degree value of the rotation.
     *
     * \returns The degree value of the rotation.
     */
    constexpr wpi::units::degree_t Degrees() const { return Radians(); }
    /**
     * \brief Returns the rotation value of the rotation.
     *
     * \returns The rotation value of the rotation.
     */
    constexpr wpi::units::turn_t Rotations() const { return Radians(); }

    /**
     * \brief Returns the cosine of the rotation.
     *
     * \returns The cosine of the rotation.
     */
    constexpr double Cos() const { return m_cos; }
    /**
     * \brief Returns the sine of the rotation.
     *
     * \returns The sine of the rotation.
     */
    constexpr double Sin() const { return m_sin; }
    /**
     * \brief Returns the tangent of the rotation.
     *
     * \returns The tangent of the rotation.
     */
    constexpr double Tan() const { return Sin() / Cos(); }

    /**
     * \brief Adds the new rotation to the current rotation using a rotation matrix.
     *
     * <pre>
     * [cos_new]   [other.cos, -other.sin][cos]
     * [sin_new] = [other.sin,  other.cos][sin]
     * value_new = std::atan2(sin_new, cos_new)
     * </pre>
     *
     * \param other The rotation to rotate by.
     *
     * \returns The new rotated Rotation2d.
     */
    constexpr Rotation2d RotateBy(Rotation2d const &other) const
    {
        return {
            Cos() * other.Cos() - Sin() * other.Sin(),
            Cos() * other.Sin() + Sin() * other.Cos()
        };
    }

    /**
     * \brief Returns the current rotation relative to the given rotation.
     *
     * \param other The rotation describing the orientation of the new coordinate
     * frame that the current rotation will be converted into.
     *
     * \returns The current rotation relative to the new orientation of the
     * coordinate frame.
     */
    constexpr Rotation2d RelativeTo(Rotation2d const &other) const
    {
        return RotateBy(-other);
    }

    constexpr Rotation2d operator-() const { return Rotation2d{m_cos, -m_sin}; }
    constexpr Rotation2d operator+(Rotation2d const &other) const { return RotateBy(other); }
    constexpr Rotation2d operator-(Rotation2d const &other) const { return *this + (-other); }
    constexpr Rotation2d operator*(double scalar) const { return Rotation2d{Radians() * scalar}; }
    constexpr Rotation2d operator/(double scalar) const { return *this * (1.0 / scalar); }

    constexpr bool operator==(Rotation2d const &other) const
    {
        return gcem::hypot(m_cos - other.m_cos, m_sin - other.m_sin) < 1E-9;
    }
};

/**
 * \brief Represents a translation in 2D space.
 * This object can be used to represent a point or a vector.
 *
 * This assumes that you are using conventional mathematical axes.
 * When the robot is at the origin facing in the positive X direction, forward
 * is positive X and left is positive Y.
 */
class Translation2d final {
    wpi::units::meter_t x = 0_m;
    wpi::units::meter_t y = 0_m;

public:
    /**
     * \brief Constructs a Translation2d with X and Y components equal to zero.
     */
    constexpr Translation2d() = default;

    /**
     * \brief Constructs a Translation2d with the X and Y components equal to the
     * provided values.
     *
     * \param x The x component of the translation.
     * \param y The y component of the translation.
     */
    constexpr Translation2d(wpi::units::meter_t x, wpi::units::meter_t y) :
        x{x}, y{y}
    {}

    /**
     * \brief Constructs a Translation2d with the provided distance and angle. This is
     * essentially converting from polar coordinates to Cartesian coordinates.
     *
     * \param distance The distance from the origin to the end of the translation.
     * \param angle The angle between the x-axis and the translation vector.
     */
    constexpr Translation2d(wpi::units::meter_t distance, Rotation2d const &angle) :
        x{distance * angle.Cos()},
        y{distance * angle.Sin()}
    {}

    /**
     * \brief Returns the X component of the translation.
     *
     * \returns The X component of the translation.
     */
    constexpr wpi::units::meter_t X() const { return x; }
    /**
     * \brief Returns the Y component of the translation.
     *
     * \returns The Y component of the translation.
     */
    constexpr wpi::units::meter_t Y() const { return y; }

    /**
     * \brief Returns the norm, or distance from the origin to the translation.
     *
     * \returns The norm of the translation.
     */
    constexpr wpi::units::meter_t Norm() const
    {
        return wpi::units::math::hypot(x, y);
    }

    /**
     * \brief Returns the squared norm, or squared distance from the origin to the
     * translation. This is equivalent to squaring the result of Norm(), but
     * avoids computing a square root.
     *
     * \returns The squared norm of the translation.
     */
    constexpr wpi::units::square_meter_t SquaredNorm() const
    {
        return wpi::units::math::pow<2>(x) + wpi::units::math::pow<2>(y);
    }

    /**
     * \brief Returns the angle this translation forms with the positive X axis.
     *
     * \returns The angle of the translation
     */
    constexpr std::optional<Rotation2d> Angle() const
    {
        if (wpi::units::math::hypot(x, y) > 1e-6_m) {
            return Rotation2d{x.value(), y.value()};
        } else {
            return std::nullopt;
        }
    }

    /**
     * \brief Calculates the distance between two translations in 2D space.
     *
     * The distance between translations is defined as √((x₂−x₁)²+(y₂−y₁)²).
     *
     * \param other The translation to compute the distance to.
     *
     * \returns The distance between the two translations.
     */
    constexpr wpi::units::meter_t Distance(Translation2d const &other) const
    {
        return wpi::units::math::hypot(other.x - x, other.y - y);
    }

    /**
     * \brief Calculates the square of the distance between two translations in 2D
     * space. This is equivalent to squaring the result of Distance(Translation2d),
     * but avoids computing a square root.
     *
     * The square of the distance between translations is defined as
     * (x₂−x₁)²+(y₂−y₁)².
     *
     * \param other The translation to compute the squared distance to.
     * \returns The square of the distance between the two translations.
     */
    constexpr wpi::units::square_meter_t SquaredDistance(Translation2d const &other) const
    {
        return wpi::units::math::pow<2>(other.x - x) +
            wpi::units::math::pow<2>(other.y - y);
    }

    /**
     * \brief Applies a rotation to the translation in 2D space.
     *
     * This multiplies the translation vector by a counterclockwise rotation
     * matrix of the given angle.
     *
     * <pre>
     * [x_new]   [other.cos, -other.sin][x]
     * [y_new] = [other.sin,  other.cos][y]
     * </pre>
     *
     * For example, rotating a Translation2d of &lt;2, 0&gt; by 90 degrees will
     * return a Translation2d of &lt;0, 2&gt;.
     *
     * \param other The rotation to rotate the translation by.
     *
     * \returns The new rotated translation.
     */
    constexpr Translation2d RotateBy(Rotation2d const &angle) const
    {
        return {
            x * angle.Cos() - y * angle.Sin(),
            x * angle.Sin() + y * angle.Cos()
        };
    }

    /**
     * \brief Rotates this translation around another translation in 2D space.
     *
     * <pre>
     * [x_new]   [rot.cos, -rot.sin][x - other.x]   [other.x]
     * [y_new] = [rot.sin,  rot.cos][y - other.y] + [other.y]
     * </pre>
     *
     * \param other The other translation to rotate around.
     * \param rot The rotation to rotate the translation by.
     * \returns The new rotated translation.
     */
    constexpr Translation2d RotateAround(Translation2d const &other, Rotation2d const &angle) const
    {
        return {
            (x - other.x) * angle.Cos() - (y - other.y) * angle.Sin() + other.x,
            (x - other.x) * angle.Sin() + (y - other.y) * angle.Cos() + other.y
        };
    }

    /**
     * \brief Computes the dot product between this translation and another translation
     * in 2D space.
     *
     * The dot product between two translations is defined as x₁x₂+y₁y₂.
     *
     * \param other The translation to compute the dot product with.
     * \returns The dot product between the two translations.
     */
    constexpr wpi::units::square_meter_t Dot(Translation2d const &other) const
    {
        return x * other.X() + y * other.Y();
    }

    /**
     * \brief Computes the cross product between this translation and another translation
     * in 2D space.
     *
     * The 2D cross product between two translations is defined as x₁y₂-x₂y₁.
     *
     * \param other The translation to compute the cross product with.
     * \returns The cross product between the two translations.
     */
    constexpr wpi::units::square_meter_t Cross(Translation2d const &other) const
    {
        return x * other.Y() - y * other.X();
    }

    /**
     * \brief Returns the nearest Translation2d from a collection of translations
     *
     * \param translations The collection of translations.
     * \returns The nearest Translation2d from the collection.
     */
    constexpr Translation2d Nearest(std::span<Translation2d const> translations) const
    {
        return *std::min_element(
            translations.begin(), translations.end(),
            [this](Translation2d const &a, Translation2d const &b) {
                return this->Distance(a) < this->Distance(b);
            }
        );
    }

    constexpr Translation2d operator-() const { return {-x, -y}; }
    constexpr Translation2d operator+(Translation2d const &other) const
    {
        return {x + other.x, y + other.y};
    }
    constexpr Translation2d operator-(Translation2d const &other) const
    {
        return *this + -other;
    }
    constexpr Translation2d operator*(double scalar) const
    {
        return {scalar * x, scalar * y};
    }
    constexpr Translation2d operator/(double scalar) const
    {
        return *this * (1.0 / scalar);
    }

    constexpr bool operator==(Translation2d const &other) const
    {
        return wpi::units::math::abs(x - other.x) < 1E-9_m &&
               wpi::units::math::abs(y - other.y) < 1E-9_m;
    }
};

class Pose2d;
struct Twist2d;

/**
 * \brief Represents a transformation for a Pose2d in the pose's frame.
 */
class Transform2d final {
    Translation2d translation;
    Rotation2d rotation;

public:
    /**
     * \brief Constructs the identity transform -- maps an initial pose to itself.
     */
    constexpr Transform2d() = default;

    /**
     * \brief Constructs a transform with the given translation and rotation components.
     *
     * \param translation Translational component of the transform.
     * \param rotation Rotational component of the transform.
     */
    constexpr Transform2d(Translation2d translation, Rotation2d rotation) :
        translation{std::move(translation)},
        rotation{std::move(rotation)}
    {}

    /**
     * \brief Constructs a transform with x and y translations instead of a separate
     * Translation2d.
     *
     * \param x The x component of the translational component of the transform.
     * \param y The y component of the translational component of the transform.
     * \param rotation The rotational component of the transform.
     */
    constexpr Transform2d(wpi::units::meter_t x, wpi::units::meter_t y, Rotation2d rotation)
        : translation{x, y}, rotation{std::move(rotation)} {}

    /**
     * \brief Constructs the transform that maps the initial pose to the final pose.
     *
     * \param initial The initial pose for the transformation.
     * \param final The final pose for the transformation.
     */
    constexpr Transform2d(Pose2d const &initial, Pose2d const &final);

    /**
     * \brief Returns the translation component of the transformation.
     *
     * \returns Reference to the translational component of the transform.
     */
    constexpr Translation2d const &Translation() const { return translation; }
    /**
     * \brief Returns the X component of the transformation's translation.
     *
     * \returns The x component of the transformation's translation.
     */
    constexpr wpi::units::meter_t X() const { return translation.X(); }
    /**
     * \brief Returns the Y component of the transformation's translation.
     *
     * \returns The y component of the transformation's translation.
     */
    constexpr wpi::units::meter_t Y() const { return translation.Y(); }
    /**
     * \brief Returns the rotational component of the transformation.
     *
     * \returns Reference to the rotational component of the transform.
     */
    constexpr Rotation2d const &Rotation() const { return rotation; }

    /**
     * \brief Returns a Twist2d of the current transform (pose delta). If b is the
     * output of a.Log(), then b.Exp() would yield a.
     *
     * \return The twist that maps the current transform.
     */
    constexpr Twist2d Log() const;

    /**
     * \brief Invert the transformation. This is useful for undoing a transformation.
     *
     * \returns The inverted transformation.
     */
    constexpr Transform2d Inverse() const
    {
        return Transform2d{-translation.RotateBy(-rotation), -rotation};
    }

    constexpr Transform2d operator+(Transform2d const &other) const;
    constexpr Transform2d operator*(double scalar) const
    {
        return {translation * scalar, rotation * scalar};
    }
    constexpr Transform2d operator/(double scalar) const
    {
        return *this * (1.0 / scalar);
    }

    constexpr bool operator==(Transform2d const &) const = default;
};

/**
 * \brief A change in distance along a 2D arc since the last pose update. We can use
 * ideas from differential calculus to create new Pose2ds from a Twist2d and
 * vice versa.
 *
 * A Twist can be used to represent a difference between two poses.
 */
struct Twist2d final {
    /**
     * \brief Linear "dx" component
     */
    wpi::units::meter_t dx = 0_m;
    /**
     * \brief Linear "dy" component
     */
    wpi::units::meter_t dy = 0_m;
    /**
     * \brief Angular "dtheta" component
     */
    wpi::units::radian_t dtheta = 0_rad;

    /**
     * \brief Obtain a new Transform2d from a (constant curvature) velocity.
     *
     * See https://file.tavsys.net/control/controls-engineering-in-frc.pdf section
     * 10.2 "Pose exponential" for a derivation.
     *
     * The twist is a change in pose in the robot's coordinate frame since the
     * previous pose update. When the user runs Exp() on the twist, the user will
     * receive the pose delta.
     *
     * "Exp" represents the pose exponential, which is solving a differential
     * equation moving the pose forward in time.
     *
     * \returns The pose delta of the robot.
     */
    constexpr Transform2d Exp() const;

    constexpr Twist2d operator*(double factor) const
    {
        return {dx * factor, dy * factor, dtheta * factor};
    }

    constexpr bool operator==(Twist2d const &other) const
    {
        return wpi::units::math::abs(dx - other.dx) < 1E-9_m &&
               wpi::units::math::abs(dy - other.dy) < 1E-9_m &&
               wpi::units::math::abs(dtheta - other.dtheta) < 1E-9_rad;
    }
};

/**
 * \brief Represents a 2D pose containing translational and rotational elements.
 */
class Pose2d final {
    Translation2d translation;
    Rotation2d rotation;

public:
    /**
     * \brief Constructs a pose at the origin facing toward the positive X axis.
     */
    constexpr Pose2d() = default;

    /**
     * \brief Constructs a pose with the specified translation and rotation.
     *
     * \param translation The translational component of the pose.
     * \param rotation The rotational component of the pose.
     */
    constexpr Pose2d(Translation2d translation, Rotation2d rotation) :
        translation{std::move(translation)},
        rotation{std::move(rotation)}
    {}

    /**
     * \brief Constructs a pose with x and y translations instead of a separate
     * Translation2d.
     *
     * \param x The x component of the translational component of the pose.
     * \param y The y component of the translational component of the pose.
     * \param rotation The rotational component of the pose.
     */
    constexpr Pose2d(wpi::units::meter_t x, wpi::units::meter_t y, Rotation2d rotation) :
        Pose2d{{x, y}, std::move(rotation)}
    {}

    /**
     * \brief Returns the underlying translation.
     *
     * \returns Reference to the translational component of the pose.
     */
    constexpr Translation2d const &Translation() const { return translation; }
    /**
     * \brief Returns the X component of the pose's translation.
     *
     * \returns The x component of the pose's translation.
     */
    constexpr wpi::units::meter_t X() const { return translation.X(); }
    /**
     * \brief Returns the Y component of the pose's translation.
     *
     * \returns The y component of the pose's translation.
     */
    constexpr wpi::units::meter_t Y() const { return translation.Y(); }
    /**
     * \brief Returns the underlying rotation.
     *
     * \returns Reference to the rotational component of the pose.
     */
    constexpr Rotation2d const &Rotation() const { return rotation; }

    /**
     * \brief Rotates the pose around the origin and returns the new pose.
     *
     * \param other The rotation to transform the pose by.
     *
     * \returns The rotated pose.
     */
    constexpr Pose2d RotateBy(Rotation2d const &angle) const
    {
        return {translation.RotateBy(angle), rotation.RotateBy(angle)};
    }

    /**
     * \brief Transforms the pose by the given transformation and returns the new pose.
     *
     * <pre>
     * [x_new]    [cos, -sin, 0][transform.x]
     * [y_new] += [sin,  cos, 0][transform.y]
     * [t_new]    [  0,    0, 1][transform.t]
     * </pre>
     *
     * \param other The transform to transform the pose by.
     *
     * \returns The transformed pose.
     */
    constexpr Pose2d TransformBy(Transform2d const &other) const
    {
        return {translation + (other.Translation().RotateBy(rotation)), other.Rotation().RotateBy(rotation)};
    }

    /**
     * \brief Returns the current pose relative to the given pose.
     *
     * This function can often be used for trajectory tracking or pose
     * stabilization algorithms to get the error between the reference and the
     * current pose.
     *
     * \param other The pose that is the origin of the new coordinate frame that
     * the current pose will be converted into.
     *
     * \returns The current pose relative to the new origin pose.
     */
    constexpr Pose2d RelativeTo(Pose2d const &other) const
    {
        Transform2d const transform{other, *this};
        return {transform.Translation(), transform.Rotation()};
    }

    /**
     * \brief Rotates the current pose around a point in 2D space.
     *
     * \param point The point in 2D space to rotate around.
     * \param rot The rotation to rotate the pose by.
     *
     * \returns The new rotated pose.
     */
    constexpr Pose2d RotateAround(Translation2d const &point, Rotation2d const &rot) const
    {
        return {translation.RotateAround(point, rot), rotation.RotateBy(rot)};
    }

    /**
     * \brief Returns the nearest Pose2d from a collection of poses.
     *
     * If two or more poses in the collection have the same distance from this
     * pose, return the one with the closest rotation component.
     *
     * \param poses The collection of poses.
     * \returns The nearest Pose2d from the collection.
     */
    constexpr Pose2d Nearest(std::span<Pose2d const> poses) const
    {
        return *std::min_element(
            poses.begin(), poses.end(),
            [this](Pose2d const &a, Pose2d const &b) {
                auto aDistance = this->Translation().Distance(a.Translation());
                auto bDistance = this->Translation().Distance(b.Translation());

                // If the distances are equal sort by difference in rotation
                if (aDistance == bDistance) {
                    return wpi::units::math::abs(
                        (this->Rotation() - a.Rotation()).Radians()
                    ) < wpi::units::math::abs(
                        (this->Rotation() - b.Rotation()).Radians()
                    );
                }
                return aDistance < bDistance;
            }
        );
    }

    constexpr Pose2d operator+(Transform2d const &other) const
    {
        return TransformBy(other);
    }
    constexpr Transform2d operator-(Pose2d const &other) const
    {
        auto const pose = RelativeTo(other);
        return Transform2d{pose.translation, pose.rotation};
    }
    constexpr Pose2d operator*(double scalar) const
    {
        return {translation * scalar, rotation * scalar};
    }
    constexpr Pose2d operator/(double scalar) const
    {
        return *this * (1.0 / scalar);
    }

    constexpr bool operator==(Pose2d const &) const = default;
};

constexpr Transform2d::Transform2d(Pose2d const &initial, Pose2d const &final) :
    translation{(final.Translation() - initial.Translation()).RotateBy(-initial.Rotation())},
    rotation{final.Rotation().RelativeTo(initial.Rotation())}
{}

constexpr Twist2d Transform2d::Log() const
{
    auto const dtheta = rotation.Radians().value();
    auto const halfDtheta = dtheta / 2.0;

    auto const cosMinusOne = rotation.Cos() - 1;

    double halfThetaByTanOfHalfDtheta;

    if (gcem::abs(cosMinusOne) < 1E-9) {
        halfThetaByTanOfHalfDtheta = 1.0 - 1.0 / 12.0 * dtheta * dtheta;
    } else {
        halfThetaByTanOfHalfDtheta = -(halfDtheta * rotation.Sin()) / cosMinusOne;
    }

    Translation2d const translationPart =
        translation.RotateBy({halfThetaByTanOfHalfDtheta, -halfDtheta}) *
        gcem::hypot(halfThetaByTanOfHalfDtheta, halfDtheta);

    return {translationPart.X(), translationPart.Y(), wpi::units::radian_t{dtheta}};
}

constexpr Transform2d Transform2d::operator+(Transform2d const &other) const
{
    return Transform2d{Pose2d{}, Pose2d{}.TransformBy(*this).TransformBy(other)};
}

constexpr Transform2d Twist2d::Exp() const
{
    auto const theta = dtheta.value();
    auto const sinTheta = gcem::sin(theta);
    auto const cosTheta = gcem::cos(theta);

    double s, c;
    if (gcem::abs(theta) < 1E-9) {
        s = 1.0 - 1.0 / 6.0 * theta * theta;
        c = 0.5 * theta;
    } else {
        s = sinTheta / theta;
        c = (1 - cosTheta) / theta;
    }

    return Transform2d{
        Translation2d{dx * s - dy * c, dx * c + dy * s},
        Rotation2d{cosTheta, sinTheta}
    };
}

}
}
}
