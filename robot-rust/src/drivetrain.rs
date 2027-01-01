//! Experimental generic drivetrain types.

#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};

use crate::interface::*;
use crate::math::control::{LTVDifferentialDriveController, PIDController, PIDGains};
use crate::math::estimator::{
    DifferentialDrivePoseEstimator, PoseEstimate, SwerveDrivePoseEstimator,
};
use crate::math::kinematics::{
    ChassisVelocities, DifferentialDriveKinematics, DifferentialDriveWheelPositions,
    DifferentialDriveWheelSpeeds, Kinematics, SwerveDriveKinematics, SwerveModulePosition,
    SwerveModuleVelocity,
};
use crate::math::system::LinearSystem;
use crate::math::{Pose2D, Rotation2D, Vec2};
use crate::units::*;

/// Represents the initial state of a swerve drivetrain.
///
/// To construct this, use the gyro's measured angle and the vision's measured
/// pose.
pub struct DrivetrainState {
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
        initial_state: DrivetrainState,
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

    fn follow(&mut self, pose: Pose2D, speeds: Self::Speeds) {
        let velocity = self.kinematics.to_chassis_speeds(&speeds);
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

/// Physical parameters of a differential drivetrain.
#[cfg_attr(feature = "serde", derive(Serialize, Deserialize))]
pub struct DifferentialControllerParameters {
    /// The distance between the left and right wheels.
    pub track_width: Length,
    /// The radius of the wheels on the robot.
    pub wheel_radius: Length,
    /// PID gains for driving forwards and backwards. This is a **velocity**
    /// controller, not a voltage controller.
    pub linear_pid: PIDGains,
    /// Rotational PID gains for the chassis. This is a **velocity** controller,
    /// not a voltage controller.
    pub angular_pid: PIDGains,
    /// Plant modeling the differential drivetrain. You can use the functions in
    /// [`crate::math::models`] to build this.
    pub plant: LinearSystem<2, 2, 2>,
    /// Maximum distance from the target pose in the x dimension.
    pub x_tolerance: Length,
    /// Maximum distance from the target pose in the y dimension.
    pub y_tolerance: Length,
    /// Maximum distance from the target pose in terms of heading.
    pub heading_tolerance: Angle,
    /// Maximum difference between actual and target velocity for the left
    /// wheel.
    pub left_velocity_tolerance: Velocity,
    /// Maximum difference between actual and target velocity for the right
    /// wheel.
    pub right_velocity_tolerance: Velocity,
    /// Maximum voltage that can be applied to the wheel motors, typically 12V.
    pub maximum_voltage: Voltage,
}

/// Configuration trait for [`DifferentialControler`].
///
/// Create a configuration like so:
///
/// ```
/// struct TankDriveConfig;
///
/// impl DifferentialControllerConfig for TankDriveConfig {
///     type Motor = KrakenX60;
///     type Encoder = KrakenX60;
/// }
/// ```
pub trait DifferentialControllerConfig {
    /// The motor type used for driving a wheel.
    type Motor: MotorController + SetpointController<AngularVelocity>;
    /// The encoder type used for sensing a wheel's rotation.
    type Encoder: MotorEncoder;
}

/// Used to control and do odometry for a differential drivetrain.
pub struct DifferentialController<C: DifferentialControllerConfig> {
    /// The internal kinematics object.
    pub kinematics: DifferentialDriveKinematics,
    /// The internal pose estimator object.
    pub estimator: DifferentialDrivePoseEstimator,
    /// The internal left motor object.
    pub left_motor: C::Motor,
    /// The internal right motor object.
    pub right_motor: C::Motor,
    /// The internal left encoder object.
    pub left_encoder: C::Encoder,
    /// The internal right encoder object.
    pub right_encoder: C::Encoder,
    /// The internal parameters passed to the controller.
    pub parameters: DifferentialControllerParameters,
    controller: LTVDifferentialDriveController,
}

impl<C: DifferentialControllerConfig> DifferentialController<C> {
    /// Create a new controller from motors, parameters, and state.
    pub fn new(
        left_motor: C::Motor,
        right_motor: C::Motor,
        mut left_encoder: C::Encoder,
        mut right_encoder: C::Encoder,
        parameters: DifferentialControllerParameters,
        state: DrivetrainState,
    ) -> Self {
        Self {
            kinematics: DifferentialDriveKinematics::new(parameters.track_width),
            estimator: DifferentialDrivePoseEstimator::new(
                state.gyro_angle,
                left_encoder
                    .get_position()
                    .to_linear(parameters.wheel_radius),
                right_encoder
                    .get_position()
                    .to_linear(parameters.wheel_radius),
                state.pose,
            ),
            left_motor,
            right_motor,
            left_encoder,
            right_encoder,
            controller: LTVDifferentialDriveController::new(
                &parameters.plant,
                parameters.track_width,
                [
                    parameters.x_tolerance.value,
                    parameters.y_tolerance.value,
                    parameters.heading_tolerance.value,
                    parameters.left_velocity_tolerance.value,
                    parameters.right_velocity_tolerance.value,
                ],
                [
                    parameters.maximum_voltage.value,
                    parameters.maximum_voltage.value,
                ],
                20.0.milliseconds(),
            ),
            parameters,
        }
    }
}

impl<C: DifferentialControllerConfig> DrivetrainController for DifferentialController<C> {
    type Speeds = DifferentialDriveWheelSpeeds;
    type Positions = DifferentialDriveWheelPositions;

    fn update(&mut self, gyro_angle: Rotation2D) {
        self.estimator.update(
            gyro_angle,
            self.left_encoder
                .get_position()
                .to_linear(self.parameters.wheel_radius),
            self.right_encoder
                .get_position()
                .to_linear(self.parameters.wheel_radius),
        );
    }

    fn drive(&mut self, speeds: ChassisVelocities) {
        let speeds = self.kinematics.to_wheel_speeds(&speeds);

        self.left_motor
            .set_target(speeds.left.to_angular(self.parameters.wheel_radius));
        self.right_motor
            .set_target(speeds.right.to_angular(self.parameters.wheel_radius));
    }

    fn follow(&mut self, pose: Pose2D, speeds: Self::Speeds) {
        let current_speeds = self.get_speeds();
        let current_pose = self.get_pose();
        let voltages = self.controller.calculate(
            current_pose,
            current_speeds.left,
            current_speeds.right,
            pose,
            speeds.left,
            speeds.right,
        );

        self.left_motor.set_voltage(voltages.left);
        self.right_motor.set_voltage(voltages.right);
    }

    fn reset_pose(&mut self, pose: Pose2D) {
        self.estimator.reset_pose(pose);
    }

    fn get_positions(&mut self) -> Self::Positions {
        DifferentialDriveWheelPositions::new(
            self.left_encoder
                .get_position()
                .to_linear(self.parameters.wheel_radius),
            self.right_encoder
                .get_position()
                .to_linear(self.parameters.wheel_radius),
        )
    }

    fn get_speeds(&mut self) -> Self::Speeds {
        DifferentialDriveWheelSpeeds::new(
            self.left_encoder
                .get_velocity()
                .to_linear(self.parameters.wheel_radius),
            self.right_encoder
                .get_velocity()
                .to_linear(self.parameters.wheel_radius),
        )
    }

    fn get_pose(&mut self) -> Pose2D {
        self.estimator.pose_estimate
    }

    fn add_vision_measurement(&mut self, measurement: PoseEstimate) {
        self.estimator
            .add_vision_measurement(measurement.timestamp, measurement.pose);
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
