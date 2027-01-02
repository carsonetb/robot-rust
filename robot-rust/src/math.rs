//! Pure-rust math ports from WPILib, containing basic math types, controllers,
//! kinematics, odometry, pose estimation, and more.

use std::f64::consts::PI;
use std::ops::{Add, Div, Mul, Neg, Sub};

use std::sync::LazyLock;
use std::time::Instant;

use derive_more::{AddAssign, DivAssign, MulAssign, SubAssign};
#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};
use uom::typenum::P2;

use crate::logging::packed::PackedStruct;
use crate::prelude::*;

pub mod control;
pub mod dare;
pub mod estimator;
pub mod interpolation;
pub mod kinematics;
pub mod models;
pub mod odometry;
pub mod prelude;
pub mod system;
pub mod trajectory;

pub(crate) static START_TIME: LazyLock<Instant> = LazyLock::new(Instant::now);

/// Get the time since the program started. This is *not* the time since the
/// match started nor the time since the robot was enabled.
pub fn timestamp() -> Time {
    Instant::now()
        .duration_since(*START_TIME)
        .as_secs_f64()
        .seconds()
}

/// A rotation in a 2D coordinate frame represented by a point on the unit
/// circle (cosine and sine).
#[derive(Default, Debug, Clone, Copy, PartialEq, AddAssign, SubAssign, MulAssign, DivAssign)]
pub struct Rotation2D {
    /// Internal angle of the rotation.
    pub value: Angle,
}

impl Rotation2D {
    /// Constructs a `Rotation2D` with the given angle.
    pub fn new(value: Angle) -> Self {
        Self { value }
    }

    /// Constructs a `Rotation2D` with the given x and y (cosine and sine)
    /// components. The x and y don't have to be normalized.
    pub fn to(x: f64, y: f64) -> Self {
        if x.abs() <= 1e-6 && y.abs() <= 1e-6 {
            Self::new(0.0.radians())
        } else {
            Self::new(f64::atan2(y, x).radians())
        }
    }

    /// Adds the new rotation to the current rotation using a rotation matrix.
    pub fn rotate_by(&self, other: &Self) -> Self {
        let (cos, sin) = (self.cos(), self.sin());
        let (ocos, osin) = (other.cos(), other.sin());
        Self::to(cos * ocos - sin * osin, sin * ocos + cos * osin)
    }

    /// Current rotation relative to the given rotation.
    pub fn relative_to(&self, other: &Self) -> Self {
        self.rotate_by(&-*other) // LOL
    }

    /// Converts this rotation to a normalized vector in meters.
    pub fn to_vec2(&self) -> Vec2 {
        Vec2::new(self.cos().meters(), self.sin().meters())
    }

    /// Gets the sin (y) component of this rotation.
    pub fn sin(&self) -> f64 {
        self.value.get::<radian>().sin()
    }

    /// Gets the cos (x) component of this rotation.
    pub fn cos(&self) -> f64 {
        self.value.get::<radian>().cos()
    }

    /// Gets the tangent (slope) component of this rotation, which is the same
    /// as sin / cos.
    pub fn tan(&self) -> f64 {
        self.value.get::<radian>().tan()
    }
}

impl Add for Rotation2D {
    type Output = Self;

    fn add(self, rhs: Self) -> Self::Output {
        self.rotate_by(&rhs)
    }
}

impl Sub for Rotation2D {
    type Output = Self;

    fn sub(self, rhs: Self) -> Self::Output {
        self + -rhs
    }
}

impl Mul<f64> for Rotation2D {
    type Output = Self;

    fn mul(self, rhs: f64) -> Self::Output {
        Rotation2D::new(self.value * rhs)
    }
}

impl Div<f64> for Rotation2D {
    type Output = Self;

    fn div(self, rhs: f64) -> Self::Output {
        Rotation2D::new(self.value / rhs)
    }
}

impl Neg for Rotation2D {
    type Output = Self;

    fn neg(self) -> Self::Output {
        Rotation2D::to(self.cos(), -self.sin())
    }
}

impl PackedStruct for Rotation2D {
    const TYPE_NAME: &'static str = "Rotation2d";
    const SCHEMA: &'static str = "double value";

    fn pack(&self, buffer: &mut Vec<u8>) {
        buffer.extend_from_slice(&self.value.get::<radian>().to_le_bytes());
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
    }
}

/// Represents a translation in 2D space.
/// This type can be used to represent a point or a vector.
///
/// This  assumes that you are using conventional mathematical axes.
/// When the robot is at the origin facing in the positive X direction, forward
/// is positive X and left is positive Y.
///
/// Note that multiplying two vectors is unsafe unit-wise and so is not defined.
///
/// This type is equivilant to WPILib's `Translation2d`.
#[derive(
    Default,
    Debug,
    Clone,
    Copy,
    PartialEq,
    derive_more::Add,
    AddAssign,
    derive_more::Sub,
    SubAssign,
    MulAssign,
    DivAssign,
    derive_more::Neg,
)]
#[cfg_attr(feature = "serde", derive(Serialize, Deserialize))]
pub struct Vec2 {
    /// The X component.
    pub x: Length,
    /// The Y component.
    pub y: Length,
}

impl Vec2 {
    /// Constructs a `Vec2` with the X and Y components equal to the provided
    /// values.
    pub fn new(x: Length, y: Length) -> Self {
        Self { x, y }
    }

    /// Constructs a `Vec2` with the provided distance and angle. This is
    /// essentially converting from polar coordinates to Cartesian
    /// coordinates.
    pub fn polar(distance: Length, angle: Rotation2D) -> Self {
        Self::new(distance * angle.cos(), distance * angle.sin())
    }

    /// Calculates the distance between two vectors.
    ///
    /// The distance is based on the pythagorean theorum.
    pub fn distance_to(&self, other: &Vec2) -> Length {
        (other.x - self.x).hypot(other.y - self.y)
    }

    /// Calculates the square of the distance between the two vectors. This is
    /// equivilant to squaring the result of [`Self::distance_to`] but
    /// avoids computing a square root. Use this if you are **comparing** two
    /// distances!
    pub fn squared_distance_to(&self, other: &Vec2) -> f64 {
        (other.x - self.x).get::<meter>().powi(2) + (other.y - self.y).get::<meter>().powi(2)
    }

    /// Returns the length of this vector. This is the equivilant to the WPILib
    /// `Norm` function.
    pub fn length(&self) -> Length {
        self.x.hypot(self.y)
    }

    /// Returns squared length of this vector, avoids computing a square root.
    /// This is equivilant to the WPILib `SquaredNorm` function.
    pub fn length_squared(&self) -> f64 {
        self.x.get::<meter>().powi(2) + self.y.get::<meter>().powi(2)
    }

    /// Divides the vector by it's length, creating a vector of length one.
    pub fn normalized(&self) -> Self {
        Self::new(self.x / self.length().value, self.y / self.length().value)
    }

    /// Applies a rotation to the vector.
    ///
    /// This multiplies the translation vector by a counterclockwise rotation
    /// matrix of the given angle.
    ///
    /// For example, rotating a vector of <2, 0> by 90 degrees will return a
    /// vector of <0, 2>.
    pub fn rotate_by(&self, by: &Rotation2D) -> Self {
        let (cos, sin) = (by.cos(), by.sin());
        Self::new(self.x * cos - self.y * sin, self.x * sin + self.y * cos)
    }

    /// Rotates this translation around another.
    pub fn rotated_around(&self, other: &Vec2, by: &Rotation2D) -> Self {
        let (cos, sin) = (by.cos(), by.sin());
        Self::new(
            (self.x - other.x) * cos - (self.y - other.y) * sin + other.x,
            (self.x - other.x) * sin + (self.y - other.y) * cos + other.y,
        )
    }

    /// Computes the dot product between this vector and another vector.
    ///
    /// The dot product is x1 * x2 + y1 * y2.
    pub fn dot(&self, other: &Vec2) -> Area {
        self.x * other.x + self.y * other.y
    }

    /// Computes the cross product between this vector and another vector.
    ///
    /// The cross product is x1 * y2 - x2 * y1
    pub fn cross(&self, other: &Vec2) -> Area {
        self.x * other.y - self.y * other.x
    }

    /// Returns the angle this vector forms with the positive X axis.
    pub fn angle(&self) -> Rotation2D {
        Rotation2D::to(self.x.value, self.y.value)
    }
}

impl Mul<f64> for Vec2 {
    type Output = Vec2;

    fn mul(self, rhs: f64) -> Self::Output {
        Self::new(rhs * self.x, rhs * self.y)
    }
}

impl Div<f64> for Vec2 {
    type Output = Vec2;

    fn div(self, rhs: f64) -> Self::Output {
        Self::new(self.x / rhs, self.y / rhs)
    }
}

impl Div<Time> for Vec2 {
    type Output = Velocity2;

    fn div(self, rhs: Time) -> Self::Output {
        Velocity2::new(self.x / rhs, self.y / rhs)
    }
}

impl PackedStruct for Vec2 {
    const TYPE_NAME: &'static str = "Translation2d";
    const SCHEMA: &'static str = "double x;double y";

    fn pack(&self, buffer: &mut Vec<u8>) {
        buffer.extend_from_slice(&self.x.value.to_le_bytes());
        buffer.extend_from_slice(&self.y.value.to_le_bytes());
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
    }
}

/// Represents a 2D velocity.
#[derive(
    Default,
    Debug,
    Clone,
    Copy,
    PartialEq,
    derive_more::Add,
    AddAssign,
    derive_more::Sub,
    SubAssign,
    derive_more::Neg,
)]
pub struct Velocity2 {
    /// The X comopnent.
    pub x: Velocity,
    /// The Y component.
    pub y: Velocity,
}

impl Velocity2 {
    /// Create a new Velocity2.
    pub fn new(x: Velocity, y: Velocity) -> Self {
        Self { x, y }
    }
}

impl Mul<Time> for Velocity2 {
    type Output = Vec2;

    fn mul(self, rhs: Time) -> Self::Output {
        Vec2::new(self.x * rhs, self.y * rhs)
    }
}

impl Div<Time> for Velocity2 {
    type Output = Acceleration2;

    fn div(self, rhs: Time) -> Self::Output {
        Acceleration2::new(self.x / rhs, self.y / rhs)
    }
}

/// Represents a 2D acceleration.
#[derive(
    Default,
    Debug,
    Clone,
    Copy,
    PartialEq,
    derive_more::Add,
    AddAssign,
    derive_more::Sub,
    SubAssign,
    derive_more::Neg,
)]
pub struct Acceleration2 {
    /// The X component.
    pub x: Acceleration,
    /// The Y component.
    pub y: Acceleration,
}

impl Acceleration2 {
    /// Create a new Acceleration2.
    pub fn new(x: Acceleration, y: Acceleration) -> Self {
        Self { x, y }
    }
}

impl Mul<Time> for Acceleration2 {
    type Output = Velocity2;

    fn mul(self, rhs: Time) -> Self::Output {
        Velocity2::new(self.x * rhs, self.y * rhs)
    }
}

/// Represents a transformation for a [`Pose2D`] in the pose's frame.
///
/// Transforms are applied intrinsically, i.e. relative to the pose's own frame
/// rather than the global frame. This is in contrast to the rotation classes,
/// which apply rotations extrinsically.
#[derive(Default, Debug, Clone, Copy, PartialEq, AddAssign, SubAssign, MulAssign, DivAssign)]
pub struct Transform2D {
    /// Linear translation.
    pub translation: Vec2,
    /// Rotational component
    pub rotation: Rotation2D,
}

impl Transform2D {
    /// Constructs a transform with the given translation and rotation
    /// components.
    pub fn new(translation: Vec2, rotation: Rotation2D) -> Self {
        Self {
            translation,
            rotation,
        }
    }

    /// Constructs the transform that maps the initial pose to the final pose.
    pub fn from_offset(start: &Pose2D, end: &Pose2D) -> Self {
        Self {
            translation: (end.pos - start.pos).rotate_by(&-start.rotation),
            rotation: end.rotation.relative_to(&start.rotation),
        }
    }

    /// Returns a [`Twist2D`] of the current transform (pose delta). If b is the
    /// output of `a.log()` then `b.exp()` would yield a.
    pub fn log(&self) -> Twist2D {
        let dtheta = self.rotation.value.get::<radian>();
        let half_dtheta = dtheta / 2.0;

        let cos_m1 = self.rotation.cos() - 1.0;

        let htbtohdt = if cos_m1.abs() < 1e-9 {
            1.0 - 1.0 / 12.0 * dtheta * dtheta
        } else {
            -(half_dtheta * self.rotation.sin()) / cos_m1
        };

        let translation = self
            .translation
            .rotate_by(&Rotation2D::to(htbtohdt, -half_dtheta))
            * f64::hypot(htbtohdt, half_dtheta);

        Twist2D::new(translation.x, translation.y, dtheta.radians())
    }

    /// Get the inverse of the transform.
    pub fn inverse(&self) -> Self {
        Self::new(
            (-self.translation).rotate_by(&-self.rotation),
            -self.rotation,
        )
    }
}

impl Mul<f64> for Transform2D {
    type Output = Self;

    fn mul(self, rhs: f64) -> Self::Output {
        Self::new(self.translation * rhs, self.rotation * rhs)
    }
}

impl Div<f64> for Transform2D {
    type Output = Self;

    fn div(self, rhs: f64) -> Self::Output {
        Self::new(self.translation / rhs, self.rotation / rhs)
    }
}

impl Add for Transform2D {
    type Output = Self;

    fn add(self, rhs: Self) -> Self::Output {
        Self::from_offset(
            &Pose2D::default(),
            &Pose2D::default().transform_by(&self).transform_by(&rhs),
        )
    }
}

/// Represents a 2D pose containing translational and rotational elements.
///
/// When used as a field-relative pose, the origin is at the center of the
/// field, +X points toward the blue alliance wall, and +Y points to the left
/// when facing +X. Positive rotation is counterclockwise. A zero rotation faces
/// +X. Poses may also be expressed in other reference frames; pose operations
/// do not depend on field dimensions.
#[derive(Debug, Default, Clone, Copy, PartialEq, AddAssign, SubAssign, MulAssign, DivAssign)]
pub struct Pose2D {
    /// The underlying translation vector.
    pub pos: Vec2,
    /// The underlying rotation.
    pub rotation: Rotation2D,
}

impl Pose2D {
    /// Constructs a pose with the specified translation and rotation.
    pub fn new(pos: Vec2, rotation: Rotation2D) -> Self {
        Self { pos, rotation }
    }

    /// Rotates the pose around the origin and returns the new pose.
    pub fn rotate_by(&self, other: &Rotation2D) -> Self {
        Self::new(self.pos.rotate_by(other), self.rotation.rotate_by(other))
    }

    /// Transforms the pose by the given transform
    pub fn transform_by(&self, other: &Transform2D) -> Self {
        Self::new(
            self.pos + other.translation.rotate_by(&self.rotation),
            self.rotation.rotate_by(&other.rotation),
        )
    }

    /// Returns this pose relative to the given pose.
    pub fn relative_to(&self, other: &Self) -> Self {
        Self::new(
            (other.pos - self.pos).rotate_by(&-self.rotation),
            other.rotation.relative_to(&self.rotation),
        )
    }

    /// Rotates the current pose around a point in 2D space.
    pub fn rotate_around(&self, point: Vec2, rotation: Rotation2D) -> Self {
        Self::new(
            self.pos.rotated_around(&point, &rotation),
            self.rotation.rotate_by(&rotation),
        )
    }

    /// Interpolates from self to other with t, which is from 0.0-1.0.
    pub fn lerp(self, other: Self, t: f64) -> Self {
        if t < 0.0 {
            self
        } else if t >= 1.0 {
            other
        } else {
            let twist = (other - self).log() * t;
            self + twist.exp()
        }
    }
}

impl Add<Transform2D> for Pose2D {
    type Output = Self;

    fn add(self, rhs: Transform2D) -> Self::Output {
        self.transform_by(&rhs)
    }
}

impl Sub for Pose2D {
    type Output = Transform2D;

    fn sub(self, rhs: Self) -> Self::Output {
        let pose = self.relative_to(&rhs);
        Transform2D::new(pose.pos, pose.rotation)
    }
}

impl Mul<f64> for Pose2D {
    type Output = Self;

    fn mul(self, rhs: f64) -> Self::Output {
        Pose2D::new(self.pos * rhs, self.rotation * rhs)
    }
}

impl Div<f64> for Pose2D {
    type Output = Self;

    fn div(self, rhs: f64) -> Self::Output {
        Pose2D::new(self.pos / rhs, self.rotation / rhs)
    }
}

impl PackedStruct for Pose2D {
    const TYPE_NAME: &'static str = "Pose2d";
    const SCHEMA: &'static str = "Translation2d translation;Rotation2d rotation";

    fn pack(&self, buffer: &mut Vec<u8>) {
        self.pos.pack(buffer);
        self.rotation.pack(buffer);
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
        logger.register_packed::<Vec2>();
        logger.register_packed::<Rotation2D>();
    }
}

/// A change in distance along a 2D arc since the last pose update. We can use
/// ideas from differential calculus (me copying this documentation down like I
/// know what that is) to create new [`Pose2D`]s from a [`Twist2D`] and vice
/// versa.
///
/// A twist can be used to represent a difference between two poses.
#[derive(Debug, Clone, Copy, PartialEq, MulAssign)]
pub struct Twist2D {
    /// Linear dx component.
    pub dx: Length,
    /// Linear dy component.
    pub dy: Length,
    /// Angular dtheta component (radians).
    pub dtheta: Angle,
}

impl Twist2D {
    /// Create a `Twist2D`.
    pub fn new(dx: Length, dy: Length, dtheta: Angle) -> Self {
        Self { dx, dy, dtheta }
    }

    /// Obtain a new [`Transform2D`] from a (constant curvature) velocity.
    ///
    /// The twist is a change in pose in the robot's coordinate frame since the
    /// previous pose update. when the user runs `exp` on the twist, the
    /// user will receive the pose delta.
    ///
    /// `exp` means the pose exponential, which is solving a differential
    /// equation moving the pose forward in time.
    pub fn exp(&self) -> Transform2D {
        let theta = self.dtheta.get::<radian>();
        let sin_theta = theta.sin();
        let cos_theta = theta.cos();

        let (s, c) = if theta.abs() < 1e-9 {
            (1.0 - 1.0 / 6.0 * theta * theta, 0.5 * theta)
        } else {
            (sin_theta / theta, (1.0 - cos_theta) / theta)
        };

        Transform2D::new(
            Vec2::new(self.dx * s - self.dy * c, self.dx * c + self.dy * s),
            Rotation2D::to(cos_theta, sin_theta),
        )
    }
}

impl Mul<f64> for Twist2D {
    type Output = Self;

    fn mul(self, rhs: f64) -> Self::Output {
        Self::new(self.dx * rhs, self.dy * rhs, self.dtheta * rhs)
    }
}

impl PackedStruct for Twist2D {
    const TYPE_NAME: &'static str = "Twist2d";
    const SCHEMA: &'static str = "double dx;double dy;double dtheta";

    fn pack(&self, buffer: &mut Vec<u8>) {
        buffer.extend_from_slice(&self.dx.value.to_le_bytes());
        buffer.extend_from_slice(&self.dy.value.to_le_bytes());
        buffer.extend_from_slice(&self.dtheta.value.to_le_bytes());
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
    }
}

/// A Quaternion, which is just an alias for [`glam::DQuat`].
pub type Quaternion = glam::DQuat;

impl PackedStruct for Quaternion {
    const TYPE_NAME: &'static str = "Quaternion";
    const SCHEMA: &'static str = "double w;double x;double y;double z";

    fn pack(&self, buffer: &mut Vec<u8>) {
        buffer.extend_from_slice(&self.w.to_le_bytes());
        buffer.extend_from_slice(&self.x.to_le_bytes());
        buffer.extend_from_slice(&self.y.to_le_bytes());
        buffer.extend_from_slice(&self.z.to_le_bytes());
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
    }
}

/// A rotation in a 3D coordinate frame, represented by a quaternion. Note that
/// unlike 2D rotations, 3D rotations are not always commutative, so changing
/// the order of rotations changes the result.
///
/// Because order matters for 3D rotations, we need to distinguish between
/// *extrinsic* rotations and *intrinsic* rotations. Rotating extrinsically
/// means rotating around the global axes, while rotating intrinsically means
/// rotating from the perspective of the other rotation. A neat property is that
/// applying a series of rotations extrinsically is the same as applying the
/// same series in the opposite order intrinsically.
#[derive(
    Default,
    Debug,
    Clone,
    Copy,
    PartialEq,
    derive_more::Add,
    AddAssign,
    derive_more::Sub,
    SubAssign,
    derive_more::Mul,
    MulAssign,
    derive_more::Div,
    DivAssign,
    derive_more::Neg,
)]
pub struct Rotation3D {
    /// The underlying quaternion.
    pub quat: Quaternion,
}

impl Rotation3D {
    /// Constructs a `Rotation3D` from extrinsic roll, pitch, and yaw.
    ///
    /// Extrinsic rotations occur in that order around the axes in the fixed
    /// global frame rather than the body frame.
    ///
    /// Intrinsic rotations applied in the order yaw, then pitch, then roll are
    /// equivalent to these extrinsic rotations, so they can be passed to
    /// this constructor unchanged as (roll, pitch, yaw).
    ///
    /// Intrinsic rotations applied in the order roll, then pitch, then yaw
    /// cannot be passed directly. Instead, read the C++ documentation for
    /// this constructor.
    pub fn new(roll: Angle, pitch: Angle, yaw: Angle) -> Self {
        // https://en.wikipedia.org/wiki/Conversion_between_quaternions_and_Euler_angles#Euler_angles_to_quaternion_conversion
        let cr = (roll * 0.5).value.cos();
        let sr = (roll * 0.5).value.sin();

        let cp = (pitch * 0.5).value.cos();
        let sp = (pitch * 0.5).value.sin();

        let cy = (yaw * 0.5).value.cos();
        let sy = (yaw * 0.5).value.sin();

        let quat = Quaternion::from_xyzw(
            cr * cp * cy + sr * sp * sy,
            sr * cp * cy - cr * sp * sy,
            cr * sp * cy + sr * cp * sy,
            cr * cp * sy - sr * sp * cy,
        );

        Self { quat }
    }

    /// Construct a `Rotation3D` from a raw [`Quaternion`].
    pub fn from_quaternion(quat: Quaternion) -> Self {
        Self { quat }
    }

    /// Construct a 3D rotation from a 2D rotation in the X-Y plane.
    pub fn from_rotation2d(rotation: Rotation2D) -> Self {
        Self::new(0.0.radians(), 0.0.radians(), rotation.value)
    }

    /// Takes the inverse of the current rotation.
    pub fn inverse(&self) -> Self {
        Self::from_quaternion(self.quat.inverse())
    }

    /// Adds the new rotation to the current rotation. The other rotation is
    /// applied extrinsically, which means that it rotates around the global
    /// axes. For example, (90, 0, 0).rotate_by(0, 45, 0) rotates by 90
    /// degrees around the +X axis and then by 45 degrees around the gobal
    /// +Y axis.
    pub fn rotate_by(&self, other: Self) -> Self {
        Self::from_quaternion(other.quat * self.quat)
    }

    /// Returns the current rotation relative to the given rotation. Because the
    /// result is in the perspective of the given rotation, it must be
    /// applied intrinsically. See the class comment (in C++) for
    /// definitions of extrinsic and intrinsic rotations.
    pub fn relative_to(&self, other: Self) -> Self {
        Self::from_quaternion(other.quat.inverse() * self.quat)
    }

    /// Interpolates between this rotation and another using spherical linear
    /// interpolation (slerp).
    pub fn interpolate(&self, end: Self, t: f64) -> Self {
        Self::from_quaternion(self.quat.slerp(end.quat, t))
    }

    /// Rotation around the X axis.
    pub fn x(&self) -> Angle {
        self.quat.to_euler(glam::EulerRot::XYZ).0.radians()
    }

    /// Rotation around the Y axis.
    pub fn y(&self) -> Angle {
        self.quat.to_euler(glam::EulerRot::XYZ).1.radians()
    }

    /// Rotation around the Z axis.
    pub fn z(&self) -> Angle {
        self.quat.to_euler(glam::EulerRot::XYZ).2.radians()
    }

    /// Returns the angle in the axis-angle representation of this rotation.
    pub fn angle(&self) -> Angle {
        let norm = (self.quat.x.powi(2) + self.quat.y.powi(2) + self.quat.z.powi(2)).sqrt();
        (2.0 * norm.atan2(self.quat.w)).radians()
    }

    /// Returns a [`Rotation2D`] representing this projected into the X-Y plane.
    pub fn to_rotation2d(&self) -> Rotation2D {
        Rotation2D::new(self.z())
    }

    pub(crate) fn to_glam_vector(self) -> glam::DVec3 {
        let (axis, angle) = self.quat.to_axis_angle();
        axis * angle
    }
}

impl PackedStruct for Rotation3D {
    const TYPE_NAME: &'static str = "Rotation3d";
    const SCHEMA: &'static str = "Quaternion q";

    fn pack(&self, buffer: &mut Vec<u8>) {
        self.quat.pack(buffer);
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
        logger.register_packed::<Quaternion>();
    }
}

/// Represents a vector in 3D space, called `Translation3d` in WPILib.
///
/// This assumes that you are using conventional mathematical axes. When the
/// robot is at the origin facing in the positive X direction, forward is
/// positive X, left is positive Y, and up is positive Z.
#[derive(
    Default,
    Debug,
    Clone,
    Copy,
    PartialEq,
    derive_more::Add,
    AddAssign,
    derive_more::Sub,
    SubAssign,
    MulAssign,
    DivAssign,
    derive_more::Neg,
)]
pub struct Vec3 {
    /// The X component.
    pub x: Length,
    /// The Y component.
    pub y: Length,
    /// The Z component.
    pub z: Length,
}

impl Vec3 {
    /// Constructs a `Vec2` with the provided components.
    pub fn new(x: Length, y: Length, z: Length) -> Self {
        Self { x, y, z }
    }

    /// Constructs a `Vec2` with the provided distance and angle. This is
    /// essentially converting from polar coordiantes to Cartesian
    /// coordinates.
    pub fn from_polar(distance: Length, angle: Rotation3D) -> Self {
        Self::new(distance, 0.0.meters(), 0.0.meters()).rotate_by(angle)
    }

    /// Constructs a 3D translation from a 2D translation in the X-Y plane.
    pub fn from_vec2(vector: Vec2) -> Self {
        Self::new(vector.x, vector.y, 0.0.meters())
    }

    /// Calculates the distance between two translations in 3D space.
    pub fn distance(&self, other: Self) -> Length {
        ((other.x - self.x).powi(P2::new())
            + (other.y - self.y).powi(P2::new())
            + (other.z - self.z).powi(P2::new()))
        .sqrt()
    }

    /// Calculates the squared distance between two translations in 3D space.
    pub fn distance_squared(&self, other: Self) -> LengthSquared {
        (other.x - self.x).powi(P2::new())
            + (other.y - self.y).powi(P2::new())
            + (other.z - self.z).powi(P2::new())
    }

    /// Calculates the length of this vector, or the distance to the origin.
    /// This is the same as Norm in WPILib.
    pub fn length(&self) -> Length {
        (self.x * self.x + self.y * self.y + self.z * self.z).sqrt()
    }

    /// Calculates the squared length of this vector, or the distance to the
    /// origin. This is the same as SquaredNorm in WPILib.
    pub fn length_squared(&self) -> LengthSquared {
        self.x * self.x + self.y * self.y + self.z * self.z
    }

    /// Applies a rotation to the translation in 3D space.
    ///
    /// For example, rotating a Vec3 of <2, 0, 0> by 90 degrees around teh Z
    /// axis will return a Vec2 of <0, 2, 0>.
    pub fn rotate_by(&self, other: Rotation3D) -> Self {
        let p = Quaternion::from_xyzw(0.0, self.x.value, self.y.value, self.z.value);
        let qprime = other.quat * p * other.quat.inverse();
        let vec = qprime.to_euler(glam::EulerRot::XYZ);
        Self::new(vec.0.meters(), vec.1.meters(), vec.2.meters())
    }

    /// Rotates this translation around another translation in 3D space.
    pub fn rotate_around(&self, other: Self, rot: Rotation3D) -> Self {
        (*self - other).rotate_by(rot) + other
    }

    /// Computes the dot product between the vectors, which is
    /// x1 * x2 + y1 * y2 + z1 * z2.
    pub fn dot(&self, other: Self) -> LengthSquared {
        self.x * other.x + self.y * other.y + self.z * other.z
    }

    /// Convert this vector to a [`Vec2`], discarding the Z component.
    pub fn to_vec2(&self) -> Vec2 {
        Vec2::new(self.x, self.y)
    }
}

impl PackedStruct for Vec3 {
    const TYPE_NAME: &'static str = "Translation3d";
    const SCHEMA: &'static str = "double x;double y;double z";

    fn pack(&self, buffer: &mut Vec<u8>) {
        buffer.extend_from_slice(&self.x.value.to_le_bytes());
        buffer.extend_from_slice(&self.y.value.to_le_bytes());
        buffer.extend_from_slice(&self.z.value.to_le_bytes());
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
    }
}

impl Mul<f64> for Vec3 {
    type Output = Self;

    fn mul(self, rhs: f64) -> Self::Output {
        Self::new(self.x * rhs, self.y * rhs, self.z * rhs)
    }
}

impl Div<f64> for Vec3 {
    type Output = Self;

    fn div(self, rhs: f64) -> Self::Output {
        Self::new(self.x / rhs, self.y / rhs, self.z / rhs)
    }
}

/// Represents a transformation for a [`Pose3D`] in the pose's frame.
/// Translation is applied before rotation. (The translation is applied in the
/// pose's original frame, not the transformed frame).
///
/// Transforms are applied intrinsically, i.e. relative to the pose's own frame
/// rather than the global frame. This is in contrast to the rotation classes,
/// which apply rotations extrinsically.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Transform3D {
    /// The translation component.
    pub translation: Vec3,
    /// The rotation component.
    pub rotation: Rotation3D,
}

impl Transform3D {
    /// Construct a new `Transform3D` from components.
    pub fn new(translation: Vec3, rotation: Rotation3D) -> Self {
        Self {
            translation,
            rotation,
        }
    }

    /// Construct the transform that maps the start pose to the final pose.
    pub fn from_offset(start: &Pose3D, end: Pose3D) -> Self {
        Self::new(
            (end.pos - start.pos).rotate_by(start.rotation.inverse()),
            end.rotation.relative_to(start.rotation),
        )
    }

    /// Invert the transformation. This is useful for undoing a transformation.
    pub fn inverse(&self) -> Self {
        Transform3D::new(
            (-self.translation).rotate_by(self.rotation.inverse()),
            self.rotation.inverse(),
        )
    }

    /// Returns a [`Twist3D`] of the current transform (pose delta). If b is the
    /// output of `a.log()`, then `b.exp()` would yield a.
    pub fn log(&self) -> Twist3D {
        let u = glam::DVec3::new(
            self.translation.x.value,
            self.translation.y.value,
            self.translation.z.value,
        );
        let (raxis, rangle) = self.rotation.quat.to_axis_angle();
        let rvec = raxis * rangle;
        let omega = glam::DMat3::from_axis_angle(raxis, rangle);
        let omega_sq = omega * omega;
        let theta = rvec.length();
        let theta_sq = theta * theta;

        let c = if theta.abs() < 1e-7 {
            1.0 / 12.0 + theta_sq / 720.0 + theta_sq * theta_sq / 30240.0
        } else {
            let a = theta.sin() / theta;
            let b = (1.0 - theta.cos()) / theta_sq;
            (1.0 - a / (2.0 * b)) / theta_sq
        };

        let v_inv = glam::DMat3::IDENTITY - 0.5 * omega + c * omega_sq;

        let translation_component = v_inv * u;

        Twist3D::new(
            translation_component.x.meters(),
            translation_component.y.meters(),
            translation_component.z.meters(),
            rvec.x.radians(),
            rvec.y.radians(),
            rvec.z.radians(),
        )
    }
}

impl Mul<f64> for Transform3D {
    type Output = Self;

    fn mul(self, rhs: f64) -> Self::Output {
        Self::new(self.translation * rhs, self.rotation * rhs)
    }
}

impl Div<f64> for Transform3D {
    type Output = Self;

    fn div(self, rhs: f64) -> Self::Output {
        self * (1.0 / rhs)
    }
}

impl Add for Transform3D {
    type Output = Self;

    fn add(self, rhs: Self) -> Self::Output {
        Self::from_offset(
            &Pose3D::default(),
            Pose3D::default().transform_by(self).transform_by(rhs),
        )
    }
}

/// Represents a 3D pose containing translational and rotational elements.
///
/// When used as a field-relative pose, the origin is at the center of the
/// field, +X points toward the blue alliance wall, and +Y points to the left
/// when facing +X. +Z points up, and positive yaw is counterclockwise viewed
/// from above. A zero rotation faces +X. Poses may also be expressed in other
/// reference frames; pose operations do not depend on field dimensions.
#[derive(Default, Debug, Clone, Copy, PartialEq)]
pub struct Pose3D {
    /// The translation component.
    pub pos: Vec3,
    /// The rotation component.
    pub rotation: Rotation3D,
}

impl Pose3D {
    /// Constructs a pose with the specified components.
    pub fn new(pos: Vec3, rotation: Rotation3D) -> Self {
        Self { pos, rotation }
    }

    /// Rotates the pose around the origin and returns the new pose.
    pub fn rotate_by(&self, other: Rotation3D) -> Self {
        Self::new(self.pos.rotate_by(other), self.rotation.rotate_by(other))
    }

    /// Transforms the pose by the given transformation and returns the new
    /// transformed pose. The transform is applied relative to the pose's
    /// frame. Note that this differs from [`Pose3D::rotate_by`], which is
    /// applied relative to the global frame and around the origin.
    pub fn transform_by(&self, other: Transform3D) -> Self {
        Self::new(
            self.pos + other.translation.rotate_by(self.rotation),
            other.rotation.rotate_by(self.rotation),
        )
    }

    /// Returns the current pose relative to the given pose.
    ///
    /// This function can often be used for trajectory tracking or pose
    /// stabilization algorithms to get the error between the reference and
    /// the current pose.
    pub fn relative_to(&self, other: Self) -> Self {
        Self::new(
            (other.pos - self.pos).rotate_by(-self.rotation),
            other.rotation.relative_to(self.rotation),
        )
    }

    /// Rotates the current pose around a point in 3D space.
    pub fn rotate_around(&self, point: Vec3, rot: Rotation3D) -> Self {
        Self::new(
            self.pos.rotate_around(point, rot),
            self.rotation.rotate_by(rot),
        )
    }

    /// Converts the components to their 2D counterparts.
    pub fn to_pose2d(&self) -> Pose2D {
        Pose2D::new(self.pos.to_vec2(), self.rotation.to_rotation2d())
    }
}

impl Add<Transform3D> for Pose3D {
    type Output = Self;

    fn add(self, rhs: Transform3D) -> Self::Output {
        self.transform_by(rhs)
    }
}

impl Sub for Pose3D {
    type Output = Transform3D;

    fn sub(self, rhs: Self) -> Self::Output {
        let pose = self.relative_to(rhs);
        Transform3D::new(pose.pos, pose.rotation)
    }
}

impl Mul<f64> for Pose3D {
    type Output = Self;

    fn mul(self, rhs: f64) -> Self::Output {
        Self::new(self.pos * rhs, self.rotation * rhs)
    }
}

impl Div<f64> for Pose3D {
    type Output = Self;

    fn div(self, rhs: f64) -> Self::Output {
        Self::new(self.pos / rhs, self.rotation / rhs)
    }
}

impl PackedStruct for Pose3D {
    const TYPE_NAME: &'static str = "Pose3d";
    const SCHEMA: &'static str = "Translation3d pos;Rotation3d rotation";

    fn pack(&self, buffer: &mut Vec<u8>) {
        self.pos.pack(buffer);
        self.rotation.pack(buffer);
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
        logger.register_packed::<Vec3>();
        logger.register_packed::<Rotation3D>();
        logger.register_packed::<Quaternion>();
    }
}

/// A change in distance along a 3D arc since the last pose update. We can use
/// ideas from differential calculus to create new Pose3ds from a Twist3d and
/// vice versa.
///
/// A Twist can be used to represent a difference between two poses.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Twist3D {
    /// Linear dx component.
    pub dx: Length,
    /// Linear dy component.
    pub dy: Length,
    /// Linear dz component.
    pub dz: Length,
    /// Rotation vector x component.
    pub rx: Angle,
    /// Rotation vector y component.
    pub ry: Angle,
    /// Rotation vector z component.
    pub rz: Angle,
}

impl Twist3D {
    /// Create a new `Twist3D` from components.
    pub fn new(dx: Length, dy: Length, dz: Length, rx: Angle, ry: Angle, rz: Angle) -> Self {
        Self {
            dx,
            dy,
            dz,
            rx,
            ry,
            rz,
        }
    }

    /// Obtain a new Transform3D from a (constant curvature) velocity.
    ///
    /// See "https://file.tavsys.net/control/controls-engineering-in-frc.pdf"
    /// Controls Engineering in the FIRST Robotics Competition section 10.2
    /// "Pose exponential" for a derivation.
    ///
    /// The twist is a change in pose in the robot's coordinate frame since the
    /// previous pose update. When the user runs `exp` on the twist, the user
    /// will receive the pose delta.
    ///
    /// `exp` represents the pose exponential, which is solving a differential
    /// equation moving the pose forward in time.
    pub fn exp(self) -> Transform3D {
        let u = glam::DVec3::new(self.dx.value, self.dy.value, self.dz.value);
        let rvec = glam::DVec3::new(self.rx.value, self.ry.value, self.rz.value);
        let omega = glam::DMat3::from_euler(glam::EulerRot::XYZ, rvec.x, rvec.y, rvec.z);
        let omega_sq = omega * omega;
        let theta = rvec.length();
        let theta_sq = theta * theta;

        let a;
        let b;
        let c;

        if theta.abs() < 1e-7 {
            a = 1.0 - theta_sq / 6.0 + theta_sq * theta_sq / 120.0;
            b = 1.0 / 2.0 - theta_sq / 24.0 + theta_sq * theta_sq / 720.0;
            c = 1.0 / 6.0 - theta_sq / 120.0 + theta_sq * theta_sq / 5040.0;
        } else {
            a = theta.sin() / theta;
            b = (1.0 - theta.cos()) / theta_sq;
            c = (1.0 - a) / theta_sq;
        }

        let r = glam::DMat3::IDENTITY + a * omega + b * omega_sq;
        let v = glam::DMat3::IDENTITY + b * omega + c * omega_sq;

        let translation_component = v * u;

        let euler = r.to_euler(glam::EulerRot::XYZ);
        let transform = Transform3D::new(
            Vec3::new(
                translation_component.x.meters(),
                translation_component.y.meters(),
                translation_component.z.meters(),
            ),
            Rotation3D::new(euler.0.radians(), euler.1.radians(), euler.2.radians()),
        );

        transform
    }
}

impl Mul<f64> for Twist3D {
    type Output = Self;

    fn mul(self, rhs: f64) -> Self::Output {
        Self::new(
            self.dx * rhs,
            self.dy * rhs,
            self.dz * rhs,
            self.rx * rhs,
            self.ry * rhs,
            self.rz * rhs,
        )
    }
}

impl PackedStruct for Twist3D {
    const TYPE_NAME: &'static str = "Twist3d";
    const SCHEMA: &'static str = "double dx;double dy;double dz;double rx;double ry;double rz";

    fn pack(&self, buffer: &mut Vec<u8>) {
        buffer.extend_from_slice(&self.dx.value.to_le_bytes());
        buffer.extend_from_slice(&self.dy.value.to_le_bytes());
        buffer.extend_from_slice(&self.dz.value.to_le_bytes());
        buffer.extend_from_slice(&self.rx.value.to_le_bytes());
        buffer.extend_from_slice(&self.ry.value.to_le_bytes());
        buffer.extend_from_slice(&self.rz.value.to_le_bytes());
    }

    fn register(logger: &mut Logger) {
        logger.register_packed::<Self>();
    }
}

/// Gets the sign of a number. This is different than the standard
/// implementation, and instead returns 0.0 if the number is 0.0.
pub fn sgn(x: f64) -> f64 {
    if x > 0.0 {
        1.0
    } else if x < 0.0 {
        -1.0
    } else {
        0.0
    }
}

/// Performs 4th order Runge-Kutta integration of dx/dt = f(x) for dt.
pub fn rk4<T, F: Fn(T) -> T>(f: F, x: T, dt: Time) -> T
where
    T: Copy + Add<Output = T> + Mul<f64, Output = T> + Div<f64, Output = T>,
{
    let h = dt.value;

    let k1 = f(x);
    let k2 = f(x + k1 * h * 0.5);
    let k3 = f(x + k2 * h * 0.5);
    let k4 = f(x + k3 * h);

    x + (k1 + k2 * 2.0 + k3 * 2.0 + k4) * h / 6.0
}

/// Performs 4th order Runge-Kutta integration of dx/dt = f(x, u) for dt.
pub fn rk4_with_constant<T, U, F: Fn(T, &U) -> T>(f: F, x: T, u: &U, dt: Time) -> T
where
    T: Copy + Add<Output = T> + Mul<f64, Output = T> + Div<f64, Output = T>,
{
    let h = dt.value;

    let k1 = f(x, &u);
    let k2 = f(x + k1 * h * 0.5, &u);
    let k3 = f(x + k2 * h * 0.5, &u);
    let k4 = f(x + k3 * h, &u);

    x + (k1 + k2 * 2.0 + k3 * 2.0 + k4) * h / 6.0
}

/// Performs 4th order Runge-Kutta integration of dx/dt = f(t, y) for dt.
pub fn rk4_with_time<T, F: Fn(Time, T) -> T>(f: F, t: Time, y: T, dt: Time) -> T
where
    T: Copy + Add<Output = T> + Mul<f64, Output = T> + Div<f64, Output = T>,
{
    let h = dt.value;

    let k1 = f(t, y);
    let k2 = f(t + dt * 0.5, y + k1 * h * 0.5);
    let k3 = f(t + dt * 0.5, y + k2 * h * 0.5);
    let k4 = f(t + dt, y + k3 * h);

    y + (k1 + k2 * 2.0 + k3 * 2.0 + k4) * h / 6.0
}

/// Used for [`rkdp`], a type that can compute its magnitude, or length. This is
/// implemented already for [`nalgebra::SVector`], so you should use that.
pub trait Norm {
    /// Calculate the magnitude.
    fn norm(&self) -> f64;
}

impl Norm for f64 {
    fn norm(&self) -> f64 {
        self.abs()
    }
}

impl<const N: usize> Norm for nalgebra::SVector<f64, N> {
    fn norm(&self) -> f64 {
        nalgebra::SVector::norm(self)
    }
}

/// Performs adaptive Dormand-Prince integration of dx/dt = f(x, u) for `dt`.
///
/// # Parameters
///
/// - `f`: The function to integrate.
/// - `x`: Initial value of x.
/// - `u`: The value of u held constant over the integration period.
/// - `dt`: The time over which to integrate.
/// - `max_error`: The maximum acceptable truncation error. Usually a small
///   number like 1e-6.
pub fn rkdp<F, T, U>(mut f: F, mut x: T, u: U, dt: Time, max_error: f64) -> T
where
    F: FnMut(&T, &U) -> T,
    T: Clone + Add<Output = T> + Mul<f64, Output = T> + Norm,
{
    const A: [[f64; 6]; 6] = [
        [1.0 / 5.0, 0.0, 0.0, 0.0, 0.0, 0.0],
        [3.0 / 40.0, 9.0 / 40.0, 0.0, 0.0, 0.0, 0.0],
        [44.0 / 45.0, -56.0 / 15.0, 32.0 / 9.0, 0.0, 0.0, 0.0],
        [
            19372.0 / 6561.0,
            -25360.0 / 2187.0,
            64448.0 / 6561.0,
            -212.0 / 729.0,
            0.0,
            0.0,
        ],
        [
            9017.0 / 3168.0,
            -355.0 / 33.0,
            46732.0 / 5247.0,
            49.0 / 176.0,
            -5103.0 / 18656.0,
            0.0,
        ],
        [
            35.0 / 384.0,
            0.0,
            500.0 / 1113.0,
            125.0 / 192.0,
            -2187.0 / 6784.0,
            11.0 / 84.0,
        ],
    ];

    const B1: [f64; 7] = [
        35.0 / 384.0,
        0.0,
        500.0 / 1113.0,
        125.0 / 192.0,
        -2187.0 / 6784.0,
        11.0 / 84.0,
        0.0,
    ];

    const B2: [f64; 7] = [
        5179.0 / 57600.0,
        0.0,
        7571.0 / 16695.0,
        393.0 / 640.0,
        -92097.0 / 339200.0,
        187.0 / 2100.0,
        1.0 / 40.0,
    ];

    let mut dt_elapsed = 0.0;
    let mut h = dt.value;

    while dt_elapsed < dt.value {
        let k1 = f(&x, &u);
        let k2 = f(&(x.clone() + (k1.clone() * A[0][0]) * h), &u);
        let k3 = f(
            &(x.clone() + (k1.clone() * A[1][0] + k2.clone() * A[1][1]) * h),
            &u,
        );
        let k4 = f(
            &(x.clone() + (k1.clone() * A[2][0] + k2.clone() * A[2][1] + k3.clone() * A[2][2]) * h),
            &u,
        );
        let k5 = f(
            &(x.clone()
                + (k1.clone() * A[3][0]
                    + k2.clone() * A[3][1]
                    + k3.clone() * A[3][2]
                    + k4.clone() * A[3][3])
                    * h),
            &u,
        );
        let k6 = f(
            &(x.clone()
                + (k1.clone() * A[4][0]
                    + k2.clone() * A[4][1]
                    + k3.clone() * A[4][2]
                    + k4.clone() * A[4][3]
                    + k5.clone() * A[4][4])
                    * h),
            &u,
        );

        let new_x = x.clone()
            + (k1.clone() * A[5][0]
                + k2.clone() * A[5][1]
                + k3.clone() * A[5][2]
                + k4.clone() * A[5][3]
                + k5.clone() * A[5][4]
                + k6.clone() * A[5][5])
                * h;
        let k7 = f(&new_x, &u);

        let truncation_error = ((k1 * (B1[0] - B2[0])
            + k2 * (B1[1] - B2[1])
            + k3 * (B1[2] - B2[2])
            + k4 * (B1[3] - B2[3])
            + k5 * (B1[4] - B2[4])
            + k6 * (B1[5] - B2[5])
            + k7 * (B1[6] - B2[6]))
            * h)
            .norm();

        if truncation_error <= max_error {
            // Accept the step
            x = new_x;
            dt_elapsed += h;
        }

        if truncation_error == 0.0 {
            h = dt.value - dt_elapsed;
        } else {
            h = (0.9 * h * (max_error / truncation_error).powf(0.2)).min(dt.value - dt_elapsed);
        }
    }

    x
}

/// Creates a cost matrix from the given vector for use with LQR.
///
/// The cost matrix is constructed using Bryson's rule. The inverse square of
/// each element in the input is placed on the cost matrix diagonal. If a
/// tolerance is infinity, its cost matrix entry is set to zero.
pub fn cost_matrix<const N: usize>(costs: [f64; N]) -> nalgebra::SMatrix<f64, N, N> {
    let mut result: nalgebra::SMatrix<f64, N, N> = nalgebra::SMatrix::zeros();

    for row in 0..N {
        for col in 0..N {
            if row == col {
                if costs[row] == f64::INFINITY {
                    result[(row, col)] = 0.0;
                } else {
                    result[(row, col)] = 1.0 / (costs[row] * costs[row]);
                }
            } else {
                result[(row, col)] = 0.0;
            }
        }
    }

    result
}

/// Returns modulus of input.
pub fn input_modulus<T>(mut input: T, minimum_input: T, maximum_input: T) -> T
where
    T: Add<Output = T> + Sub<Output = T> + Mul<Output = T> + Div<Output = T> + Copy,
{
    let modulus = maximum_input - minimum_input;

    let num_max = (input - minimum_input) / modulus;
    input = input - num_max * modulus;

    let num_min = (input - maximum_input) / modulus;
    input = input - num_min * modulus;

    input
}

/// Wraps an angle to the range of -pi to pi radians (-180 to 180 degrees).
pub fn angle_modulus(angle: Angle) -> Angle {
    input_modulus(angle.value, -PI, PI).radians()
}
