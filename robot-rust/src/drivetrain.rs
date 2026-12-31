//! Experimental generic drivetrain types.

#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};

use crate::interface::*;
use crate::math::control::{PIDController, PIDGains};
use crate::math::estimator::{PoseEstimate, SwerveDrivePoseEstimator};
use crate::math::kinematics::{
    ChassisAccelerations, ChassisVelocities, SwerveDriveKinematics, SwerveModulePosition,
    SwerveModuleVelocity,
};
use crate::math::{Pose2D, Rotation2D, Vec2};
use crate::units::*;

/// Represents the initial state of a swerve drivetrain.
///
/// To construct this, use the gyro's measured angle and the vision's measured
/// pose.
pub struct SwerveDriveState<const N: usize> {
    /// They gyro's measured angle.
    pub gyro_angle: Rotation2D,
    /// The vision's measured pose.
    pub pose: Pose2D,
}

/// Physical parameters of a swerve drivetrain.
#[cfg_attr(feature = "serde", derive(Serialize, Deserialize))]
pub struct SwerveControllerParameters<const N: usize> {
    /// The center of rotation of the drivetrain, usually the average of the
    /// swerve module positions.
    pub rotation_center: Vec2,
    /// An array of the positions of all the modules on the drivetrain.
    #[cfg_attr(feature = "serde", serde(with = "serde_arrays"))]
    pub module_positions: [Vec2; N],
    /// The radius of the wheels on the robot.
    pub wheel_radius: Length,
    /// PID gains for the X and Y dimensions. This is a **velocity** controller,
    /// not a voltage controller.
    pub linear_pid: PIDGains,
    /// Rotational PID gains for the chassis. This is a **velocity** controller,
    /// not a voltage controller.
    pub angular_pid: PIDGains,
}

/// Configuration trait for [`SwerveController`].
///
/// Create a configuration like so:
///
/// ```
/// struct Mk5nDrivetrainControllerConfig;
///
/// impl SwerveControllerConfig for Mk5nDrivetrainControllerConfig {
///     type TurningMotor = KrakenX44;
///     type TurningEncoder = KrakenX44;
///     type DrivingMotor = KrakenX60;
///     type DrivingEncoder = KrakenX60;
/// }
/// ```
pub trait SwerveControllerConfig {
    /// The motor used for turning the swerve modules.
    type TurningMotor: SetpointController<Rotation2D>;
    /// The encoder used for turning motor on the swerve modules.
    type TurningEncoder: MotorEncoder;
    /// The motor used for driving the swerve modules.
    type DrivingMotor: SetpointController<AngularVelocity>;
    /// The encoder used for driving motor on the swerve modules.
    type DrivingEncoder: MotorEncoder;
}

/// Used to control and do odometry for a swerve drivetrain.
///
/// This type is generic over any number of modules, and over any motor and
/// encoder types.
pub struct SwerveController<const N: usize, C: SwerveControllerConfig> {
    /// The internal kinematics object.
    pub kinematics: SwerveDriveKinematics<N>,
    /// The internal pose estimator object.
    pub estimator: SwerveDrivePoseEstimator<N>,
    /// The internal turning motor objects.
    pub turning_motors: [C::TurningMotor; N],
    /// The internal turning encoder objects.
    pub turning_encoders: [C::TurningEncoder; N],
    /// The internal driving motor objects.
    pub driving_motors: [C::DrivingMotor; N],
    /// The internal driving encoder objects.
    pub driving_encoders: [C::DrivingEncoder; N],
    /// Parameters for this controller.
    pub parameters: SwerveControllerParameters<N>,
    x_pid: PIDController,
    y_pid: PIDController,
    angular_pid: PIDController,
}

impl<const N: usize, C: SwerveControllerConfig> SwerveController<N, C> {
    /// Create a new controller, given parameters and initial state.
    pub fn new(
        turning_motors: [C::TurningMotor; N],
        mut turning_encoders: [C::TurningEncoder; N],
        driving_motors: [C::DrivingMotor; N],
        mut driving_encoders: [C::DrivingEncoder; N],
        parameters: SwerveControllerParameters<N>,
        initial_state: SwerveDriveState<N>,
    ) -> Self {
        let kinematics = SwerveDriveKinematics::new(parameters.module_positions);
        Self {
            kinematics: kinematics.clone(),
            estimator: SwerveDrivePoseEstimator::new(
                kinematics,
                initial_state.gyro_angle,
                std::array::from_fn(|i| SwerveModulePosition {
                    distance: driving_encoders[i]
                        .get_position()
                        .to_linear(parameters.wheel_radius),
                    angle: Rotation2D::new(turning_encoders[i].get_position()),
                }),
                initial_state.pose,
            ),
            turning_motors,
            turning_encoders,
            driving_motors,
            driving_encoders,
            x_pid: PIDController::from_gains(parameters.linear_pid),
            y_pid: PIDController::from_gains(parameters.linear_pid),
            angular_pid: PIDController::from_gains(parameters.angular_pid),
            parameters,
        }
    }
}

impl<const N: usize, C: SwerveControllerConfig> DrivetrainController for SwerveController<N, C> {
    type Speeds = [SwerveModuleVelocity; N];
    type Positions = [SwerveModulePosition; N];

    fn update(&mut self, gyro_angle: Rotation2D) {
        let positions = self.get_positions();
        self.estimator.update(gyro_angle, positions);
    }

    fn drive(&mut self, speeds: ChassisVelocities) {
        let states = self
            .kinematics
            .to_swerve_module_velocities(speeds, self.parameters.rotation_center);

        let iterator = self
            .driving_motors
            .iter_mut()
            .zip(self.turning_motors.iter_mut())
            .zip(states.iter());

        for ((driving, turning), state) in iterator {
            driving.set_target(state.speed.to_angular(self.parameters.wheel_radius));
            turning.set_target(state.angle);
        }
    }

    fn get_positions(&mut self) -> Self::Positions {
        std::array::from_fn(|i| SwerveModulePosition {
            distance: self.driving_encoders[i]
                .get_position()
                .to_linear(self.parameters.wheel_radius),
            angle: Rotation2D::new(self.turning_encoders[i].get_position()),
        })
    }

    fn get_speeds(&mut self) -> Self::Speeds {
        std::array::from_fn(|i| SwerveModuleVelocity {
            speed: self.driving_encoders[i]
                .get_velocity()
                .to_linear(self.parameters.wheel_radius),
            angle: Rotation2D::new(self.turning_encoders[i].get_position()),
        })
    }

    fn get_pose(&mut self) -> crate::prelude::Pose2D {
        self.estimator.pose_estimate
    }

    fn add_vision_measurement(&mut self, measurement: PoseEstimate) {
        self.estimator
            .add_vision_measurement(measurement.timestamp, measurement.pose);
    }

    fn follow(
        &mut self,
        pose: Pose2D,
        velocity: ChassisVelocities,
        _acceleration: ChassisAccelerations,
    ) {
        let current = self.get_pose();
        let vx = self
            .x_pid
            .with_current(current.pos.x.value)
            .with_setpoint(pose.pos.x.value)
            .process()
            .meters_per_second();
        let vy = self
            .y_pid
            .with_current(current.pos.y.value)
            .with_setpoint(pose.pos.y.value)
            .process()
            .meters_per_second();
        let omega = self
            .angular_pid
            .with_current(current.rotation.value.value)
            .with_setpoint(pose.rotation.value.value)
            .process()
            .radians_per_second();

        self.drive(ChassisVelocities::new(
            velocity.vx + vx,
            velocity.vy + vy,
            velocity.omega + omega,
        ));
    }

    fn reset_pose(&mut self, pose: Pose2D) {
        self.estimator.reset_pose(pose);
    }
}

/// Configurations for a [`Drivetrain`].
pub trait DrivetrainConfig {
    /// The type of controller used, for example [`SwerveController`].
    type Controller: DrivetrainController;
    /// The type of gyro used.
    type Gyro: Gyro;
    /// The type of vision used. If you don't have vision, the unit type `()`
    /// implements [`Vision`].
    type Vision: Vision;
}

/// Used to control a drivetrain.
///
/// This is generic over any drivetrain type (swerve, mecanum, and tank), gyro,
/// and vision. Vision is optional.
pub struct Drivetrain<C: DrivetrainConfig> {
    /// The controller used for driving and odometry.
    pub controller: C::Controller,
    /// The internal gyro object.
    pub gyro: C::Gyro,
    /// The internal vision object.
    pub vision: C::Vision,
}

impl<C: DrivetrainConfig> Drivetrain<C> {
    /// Create a new drivetrain.
    pub fn new(controller: C::Controller, gyro: C::Gyro, vision: C::Vision) -> Self {
        Self {
            controller,
            gyro,
            vision,
        }
    }

    /// Update the drivetrain odometry and vision.
    pub fn update(&mut self) {
        if let Some(estimate) = self.vision.pose_gyro_compensated() {
            self.controller.add_vision_measurement(estimate);
        }
        self.controller.update(Rotation2D::new(self.gyro.get_yaw()));
    }

    /// Drive with the specified speeds, relative to the robot.
    pub fn drive(&mut self, speeds: ChassisVelocities) {
        self.controller.drive(speeds);
    }

    /// Drive with the specified speeds, relative to the field.
    pub fn drive_field_relative(&mut self, speeds: ChassisVelocities) {
        self.controller
            .drive(ChassisVelocities::from_robot_relative_speeds(
                speeds,
                Rotation2D::new(self.gyro.get_yaw()),
            ));
    }

    /// Zeros the gyro.
    pub fn zero_gyro(&mut self) {
        self.gyro.set_yaw(0.0.radians());
    }
}
