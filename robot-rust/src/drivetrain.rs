//! Experimental generic drivetrain types.

use std::marker::PhantomData;

use crate::interface::{
    DrivetrainController, Gyro, MotorController, MotorEncoder, SetpointController, Vision,
};
use crate::math::estimator::PoseEstimator;
use crate::math::kinematics::{
    ChassisSpeeds, Kinematics, SwerveDriveKinematics, SwerveModulePosition, SwerveModuleVelocity,
};
use crate::math::{Pose2D, Rotation2D, Vec2};
use crate::units::*;

pub struct SwerveDrivetrainController<const N: usize, T, D, TE, DE>
where
    T: MotorController + SetpointController<Rotation2D>,
    D: MotorController + SetpointController<AngularVelocity>,
    TE: MotorEncoder,
    DE: MotorEncoder,
{
    kinematics: SwerveDriveKinematics<N>,
    rotation_center: Vec2,
    wheel_radius: Length,
    turning: [T; N],
    driving: [D; N],
    turning_encoders: [TE; N],
    driving_encoders: [DE; N],
}

impl<const N: usize, T, D, TE, DE> SwerveDrivetrainController<N, T, D, TE, DE>
where
    T: MotorController + SetpointController<Rotation2D>,
    D: MotorController + SetpointController<AngularVelocity>,
    TE: MotorEncoder,
    DE: MotorEncoder,
{
    pub fn new(
        rotation_center: Vec2,
        wheel_radius: Length,
        modules: [Vec2; N],
        turning: [T; N],
        driving: [D; N],
        turning_encoders: [TE; N],
        driving_encoders: [DE; N],
    ) -> Self {
        Self {
            kinematics: SwerveDriveKinematics::new(modules),
            rotation_center,
            wheel_radius,
            turning,
            driving,
            turning_encoders,
            driving_encoders,
        }
    }
}

impl<const N: usize, T, D, TE, DE>
    DrivetrainController<[SwerveModuleVelocity; N], [SwerveModulePosition; N]>
    for SwerveDrivetrainController<N, T, D, TE, DE>
where
    T: MotorController + SetpointController<Rotation2D>,
    D: MotorController + SetpointController<AngularVelocity>,
    TE: MotorEncoder,
    DE: MotorEncoder,
{
    fn drive(&mut self, speeds: ChassisSpeeds) {
        let states = self
            .kinematics
            .to_swerve_module_states(speeds, self.rotation_center);

        for ((state, turning), driving) in
            states.iter().zip(&mut self.turning).zip(&mut self.driving)
        {
            turning.set_target(state.angle);
            driving.set_target(state.speed.to_angular(self.wheel_radius));
        }
    }

    fn get_positions(&mut self) -> [SwerveModulePosition; N] {
        std::array::from_fn(|i| {
            SwerveModulePosition::new(
                self.driving_encoders[i]
                    .get_position()
                    .to_linear(self.wheel_radius),
                Rotation2D::new(self.turning_encoders[i].get_position()),
            )
        })
    }

    fn get_speeds(&mut self) -> [SwerveModuleVelocity; N] {
        std::array::from_fn(|i| {
            SwerveModuleVelocity::new(
                self.driving_encoders[i]
                    .get_velocity()
                    .to_linear(self.wheel_radius),
                Rotation2D::new(self.turning_encoders[i].get_position()),
            )
        })
    }
}

pub struct Drivetrain<C, S, P, K, G, V>
where
    C: DrivetrainController<S, P>,
    K: Kinematics<S, P>,
    G: Gyro,
    V: Vision,
{
    controller: C,
    estimator: PoseEstimator<S, P, K>,
    gyro: G,
    vision: V,
    _phantom: PhantomData<P>,
}

impl<C, S, P, K, G, V> Drivetrain<C, S, P, K, G, V>
where
    C: DrivetrainController<S, P>,
    K: Kinematics<S, P>,
    G: Gyro,
    V: Vision,
{
    pub fn new(
        controller: C,
        estimator: impl Into<PoseEstimator<S, P, K>>,
        gyro: G,
        vision: V,
    ) -> Self {
        Self {
            controller,
            estimator: estimator.into(),
            gyro,
            vision,
            _phantom: PhantomData,
        }
    }

    pub fn drive(&mut self, vx: Velocity, vy: Velocity, omega: AngularVelocity) {
        self.controller.drive(ChassisSpeeds::from_field_relative(
            vx,
            vy,
            omega,
            Rotation2D::new(self.gyro.get_yaw()),
        ));
    }

    pub fn update(&mut self) -> Pose2D {
        if let Some(estimate) = self.vision.pose_gyro_compensated() {
            self.estimator
                .add_vision_measurement(estimate.timestamp, estimate.pose);
        }
        self.estimator.update(
            Rotation2D::new(self.gyro.get_yaw()),
            self.controller.get_positions(),
        )
    }
}

pub type SwerveDrivetrain<const N: usize, T, D, TE, TD, G, V> = Drivetrain<
    SwerveDrivetrainController<N, T, D, TE, TD>,
    [SwerveModuleVelocity; 4],
    [SwerveModulePosition; 4],
    SwerveDriveKinematics<N>,
    G,
    V,
>;
