//! Provides types that help determine the robot's position on the field using
//! the change in wheel positions.

use std::marker::PhantomData;

use super::prelude::*;

/// Class for odometry. Robot code should not use this directly---Instead, use
/// the particular type for your drivetrain (e.g., DifferentialDriveOdometry).
/// Odometry allows you to track the robot's position on the field over a course
/// of a match using readings from your wheel encoders.
///
/// Teams can use odometry during the autonomous period for complex tasks like
/// path following. Furthermore, odometry can be used for latency compensation
/// when using computer-vision systems.
///
/// ## Type parameters:
///
/// * S: Wheel speeds representation.
/// * P: Wheel positions representation.
/// * K: Kinematics implementation.
#[derive(Debug, Clone)]
pub struct Odometry<S, P, K: Kinematics<S, P>> {
    kinematics: K,
    /// Estimated position of the robot.
    pub pose: Pose2D,
    previous_wheel_positions: P,
    previous_angle: Rotation2D,
    gyro_offset: Rotation2D,
    _speeds: PhantomData<S>,
}

impl<S, P, K: Kinematics<S, P>> Odometry<S, P, K> {
    /// Constructs an Odometry object.
    ///
    /// ## Parameters:
    ///
    /// * kinematics: The kinematics for your drivetrain.
    /// * gyro_angle: The angle reported by the gyroscope.
    /// * wheel_positions: The current distances measured by each wheel.
    /// * initial_pose: The starting position of the robot on the field.
    pub fn new(
        kinematics: K,
        gyro_angle: Rotation2D,
        wheel_positions: P,
        initial_pose: Pose2D,
    ) -> Self {
        Self {
            kinematics,
            pose: initial_pose,
            previous_wheel_positions: wheel_positions,
            previous_angle: initial_pose.rotation,
            gyro_offset: (-gyro_angle).rotate_by(&initial_pose.rotation),
            _speeds: PhantomData,
        }
    }

    /// Resets the robot's position on the field.
    ///
    /// The gyroscope angle does not need to be reset here on the user's robot
    /// code. The library automatically takes care of offsetting the gyro angle.
    ///
    /// ## Parameters
    ///
    /// * gyro_angle: The angle reported by the gyroscope.
    /// * wheel_positions: The current distances measured by each wheel.
    /// * pose: The position on the field that your robot is at.
    pub fn reset_position(&mut self, gyro_angle: Rotation2D, wheel_positions: P, pose: Pose2D) {
        self.pose = pose;
        self.previous_angle = pose.rotation;
        self.gyro_offset = (-gyro_angle).rotate_by(&pose.rotation);
        self.previous_wheel_positions = wheel_positions;
    }

    /// Resets the robot's pose on the field.
    pub fn reset_pose(&mut self, pose: Pose2D) {
        self.gyro_offset = self
            .gyro_offset
            .rotate_by(&-self.pose.rotation)
            .rotate_by(&pose.rotation);
        self.pose = pose;
        self.previous_angle = pose.rotation;
    }

    /// Resets the translation of the odometry pose.
    pub fn reset_translation(&mut self, translation: Vec2) {
        self.pose = Pose2D::new(translation, self.pose.rotation);
    }

    /// Resets the rotation of the odometry pose.
    pub fn reset_rotation(&mut self, rotation: Rotation2D) {
        self.gyro_offset = self
            .gyro_offset
            .rotate_by(&self.pose.rotation)
            .rotate_by(&rotation);
        self.pose = Pose2D::new(self.pose.pos, rotation);
        self.previous_angle = rotation;
    }

    /// Updates the robot's position on the field using forward kinematics and
    /// integration of the pose over time. This method takes in an angle
    /// parameter which is used instead of the angular rate that is
    /// calculated from forward kinematics, in addition to the current
    /// distance measurement at each wheel.
    ///
    /// Returns the new pose of the robot.
    ///
    /// ## Parameters
    ///
    /// * gyro_angle: The angle reported by the gyroscope.
    /// * wheel_positions: The current distances measured by each wheel.
    pub fn update(&mut self, gyro_angle: Rotation2D, wheel_positions: P) -> Pose2D {
        let angle = gyro_angle.rotate_by(&self.gyro_offset);
        let mut twist = self
            .kinematics
            .to_twist2d(&self.previous_wheel_positions, &wheel_positions);
        twist.dtheta = (angle - self.previous_angle).value;

        let new_pose = self.pose + twist.exp();

        self.previous_angle = angle;
        self.previous_wheel_positions = wheel_positions;
        self.pose = Pose2D::new(new_pose.pos, angle);

        self.pose
    }
}

/// Class for differential drive odometry. Odometry allows you to track the
/// robot's position on the field over the course of a match using readings from
/// 2 encoders and a gyroscope.
///
/// Teams can use odometry during the autonomous period for complex tasks like
/// path following. Furthermore, odometry can be used for latency compensation
/// when using computer-vision systems.
///
/// It is important that you reset your encoders to zero before using this
/// class. Any subsequent pose resets also require the encoders to be reset to
/// zero.
#[derive(Debug, Clone, Deref, DerefMut)]
pub struct DifferentialDriveOdometry(
    pub  Odometry<
        DifferentialDriveWheelSpeeds,
        DifferentialDriveWheelPositions,
        DifferentialDriveKinematics,
    >,
);

impl DifferentialDriveOdometry {
    #[allow(missing_docs)]
    pub fn new(gyro_angle: Rotation2D, left: Length, right: Length, start_pose: Pose2D) -> Self {
        Self(Odometry::new(
            DifferentialDriveKinematics::new(1.0.meters()),
            gyro_angle,
            DifferentialDriveWheelPositions::new(left, right),
            start_pose,
        ))
    }

    /// Resets the robot's position on the field.
    ///
    /// IF leftDistance and rightDistance are unspecified,
    /// You NEED to reset your encoders (to zero).
    ///
    /// The gyroscope angle does not need to be reset here on the user's robot
    /// code. The library automatically takes care of offsetting the gyro angle.
    ///
    /// ## Parameters
    ///
    /// * gyro_angle: The angle reported by the gyroscope.
    /// * left: The distance traveled by the left encoder.
    /// * right: The distance traveled by the right encoder.
    /// * pose: The position on the field that your robot is at.
    pub fn reset_position(
        &mut self,
        gyro_angle: Rotation2D,
        left: Length,
        right: Length,
        pose: Pose2D,
    ) {
        self.0.reset_position(
            gyro_angle,
            DifferentialDriveWheelPositions::new(left, right),
            pose,
        );
    }

    /// Updates the robot position on the field using distance measurements from
    /// encoders. This method is more numerically accurate than using velocities
    /// to integrate the pose and is also advantageous for teams that are
    /// using lower CPR encoders.
    ///
    /// Returns the new pose of the robot.
    ///
    /// ## Parameters
    ///
    /// * gyro_angle: The angle reported by the gyroscope.
    /// * left: The distance traveled by the left encoder.
    /// * right: The distance traveled by the right encoder.
    pub fn update(&mut self, gyro_angle: Rotation2D, left: Length, right: Length) -> Pose2D {
        self.0.update(
            gyro_angle,
            DifferentialDriveWheelPositions::new(left, right),
        )
    }
}

/// Class for swerve drive odometry. Odometry allows you to track the robot's
/// position on the field over a course of a match using readings from your
/// swerve drive encoders and swerve azimuth encoders.
///
/// Teams can use odometry during the autonomous period for complex tasks like
/// path following. Furthermore, odometry can be used for latency compensation
/// when using computer-vision systems.
///
/// ## Type parameters
///
/// * N: Number of swerve modules to use, typically 4.
#[derive(Debug, Clone, Deref, DerefMut)]
pub struct SwerveDriveOdometry<const N: usize>(
    pub Odometry<[SwerveModuleVelocity; N], [SwerveModulePosition; N], SwerveDriveKinematics<N>>,
);

impl<const N: usize> SwerveDriveOdometry<N> {
    /// Constructs a SwerveDriveOdometry object.
    ///
    /// ## Parameters
    ///
    /// * kinematics The swerve drive kinematics for your drivetrain.
    /// * gyro_angle The angle reported by the gyroscope.
    /// * module_positions The wheel positions reported by each module.
    /// * initial_pose The starting position of the robot on the field.
    pub fn new(
        kinematics: SwerveDriveKinematics<N>,
        gyro_angle: Rotation2D,
        module_positions: [SwerveModulePosition; N],
        initial_pose: Pose2D,
    ) -> Self {
        Self(Odometry::new(
            kinematics,
            gyro_angle,
            module_positions,
            initial_pose,
        ))
    }
}

/// Odometry for a mecanum drivetrain. See the documentation for [`Odometry`].
#[derive(Debug, Clone, Deref, DerefMut)]
pub struct MecanumDriveOdometry(
    pub Odometry<MecanumDriveWheelSpeeds, MecanumDriveWheelPositions, MecanumDriveKinematics>,
);

impl MecanumDriveOdometry {
    #[allow(missing_docs)]
    pub fn new(
        kinematics: MecanumDriveKinematics,
        gyro_angle: Rotation2D,
        wheel_positions: MecanumDriveWheelPositions,
        initial_pose: Pose2D,
    ) -> Self {
        Self(Odometry::new(
            kinematics,
            gyro_angle,
            wheel_positions,
            initial_pose,
        ))
    }
}

/// See documentation for [`Odometry`].
#[derive(Debug, Clone)]
pub struct Odometry3D<S, P, K: Kinematics<S, P>> {
    kinematics: K,
    /// Estimated position of the robot.
    pub pose: Pose3D,
    previous_wheel_positions: P,
    previous_angle: Rotation3D,
    gyro_offset: Rotation3D,
    _speeds: PhantomData<S>,
}

#[allow(missing_docs)]
impl<S, P, K: Kinematics<S, P>> Odometry3D<S, P, K> {
    pub fn new(
        kinematics: K,
        gyro_angle: Rotation3D,
        wheel_positions: P,
        initial_pose: Pose3D,
    ) -> Self {
        Self {
            kinematics,
            pose: initial_pose,
            previous_wheel_positions: wheel_positions,
            previous_angle: initial_pose.rotation,
            gyro_offset: (-gyro_angle).rotate_by(initial_pose.rotation),
            _speeds: PhantomData,
        }
    }

    pub fn reset_position(&mut self, gyro_angle: Rotation3D, wheel_positions: P, pose: Pose3D) {
        self.pose = pose;
        self.previous_angle = pose.rotation;
        self.gyro_offset = (-gyro_angle).rotate_by(pose.rotation);
        self.previous_wheel_positions = wheel_positions;
    }

    pub fn reset_pose(&mut self, pose: Pose3D) {
        self.gyro_offset = self
            .gyro_offset
            .rotate_by(-self.pose.rotation)
            .rotate_by(pose.rotation);
    }

    pub fn reset_translation(&mut self, pos: Vec3) {
        self.pose = Pose3D::new(pos, self.pose.rotation);
    }

    pub fn reset_rotation(&mut self, rot: Rotation3D) {
        self.gyro_offset = self
            .gyro_offset
            .rotate_by(-self.pose.rotation)
            .rotate_by(rot);
        self.pose = Pose3D::new(self.pose.pos, rot);
        self.previous_angle = rot;
    }

    pub fn update(&mut self, gyro_angle: Rotation3D, wheel_positions: P) -> Pose3D {
        let angle = gyro_angle.rotate_by(self.gyro_offset);
        let angle_difference = (angle - self.previous_angle).to_glam_vector();

        let twist2d = self
            .kinematics
            .to_twist2d(&self.previous_wheel_positions, &wheel_positions);
        let twist = Twist3D::new(
            twist2d.dx,
            twist2d.dy,
            0.0.meters(),
            angle_difference.x.radians(),
            angle_difference.y.radians(),
            angle_difference.z.radians(),
        );

        let new_pose = self.pose + twist.exp();

        self.previous_wheel_positions = wheel_positions;
        self.previous_angle = angle;
        self.pose = Pose3D::new(new_pose.pos, angle);

        self.pose
    }
}

/// Odometry for a differential drivetrain. See the documentation for
/// [`Odometry3D`].
#[derive(Debug, Clone, Deref, DerefMut)]
pub struct DifferentialDriveOdometry3D(
    pub  Odometry3D<
        DifferentialDriveWheelSpeeds,
        DifferentialDriveWheelPositions,
        DifferentialDriveKinematics,
    >,
);

#[allow(missing_docs)]
impl DifferentialDriveOdometry3D {
    pub fn new(gyro_angle: Rotation3D, left: Length, right: Length, start_pose: Pose3D) -> Self {
        Self(Odometry3D::new(
            DifferentialDriveKinematics::new(1.0.meters()),
            gyro_angle,
            DifferentialDriveWheelPositions::new(left, right),
            start_pose,
        ))
    }

    pub fn reset_position(
        &mut self,
        gyro_angle: Rotation3D,
        left: Length,
        right: Length,
        pose: Pose3D,
    ) {
        self.0.reset_position(
            gyro_angle,
            DifferentialDriveWheelPositions::new(left, right),
            pose,
        );
    }

    pub fn update(&mut self, gyro_angle: Rotation3D, left: Length, right: Length) -> Pose3D {
        self.0.update(
            gyro_angle,
            DifferentialDriveWheelPositions::new(left, right),
        )
    }
}

/// Odometry for a swerve drivetrain. See the documentation for [`Odometry3D`].
#[derive(Debug, Clone, Deref, DerefMut)]
pub struct SwerveDriveOdometry3D<const N: usize>(
    pub Odometry3D<[SwerveModuleVelocity; N], [SwerveModulePosition; N], SwerveDriveKinematics<N>>,
);

impl<const N: usize> SwerveDriveOdometry3D<N> {
    #[allow(missing_docs)]
    pub fn new(
        kinematics: SwerveDriveKinematics<N>,
        gyro_angle: Rotation3D,
        module_positions: [SwerveModulePosition; N],
        initial_pose: Pose3D,
    ) -> Self {
        Self(Odometry3D::new(
            kinematics,
            gyro_angle,
            module_positions,
            initial_pose,
        ))
    }
}

/// Odometry for a mecanum drivetrain. See the documentation for [`Odometry3D`].
#[derive(Debug, Clone, Deref, DerefMut)]
pub struct MecanumDriveOdometry3D(
    pub Odometry3D<MecanumDriveWheelSpeeds, MecanumDriveWheelPositions, MecanumDriveKinematics>,
);

impl MecanumDriveOdometry3D {
    #[allow(missing_docs)]
    pub fn new(
        kinematics: MecanumDriveKinematics,
        gyro_angle: Rotation3D,
        wheel_positions: MecanumDriveWheelPositions,
        initial_pose: Pose3D,
    ) -> Self {
        Self(Odometry3D::new(
            kinematics,
            gyro_angle,
            wheel_positions,
            initial_pose,
        ))
    }
}
