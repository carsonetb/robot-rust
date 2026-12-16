use std::marker::PhantomData;

use crate::interface::{DrivetrainController, Gyro, MotorController, SetpointController, Vision};
use crate::math::estimator::PoseEstimator;
use crate::math::kinematics::{
    ChassisSpeeds, DifferentialDriveKinematics, DifferentialDriveWheelPositions,
    DifferentialDriveWheelSpeeds, Kinematics, SwerveDriveKinematics,
};
use crate::math::{Rotation2D, Vec2};
use crate::units::*;

pub struct SwerveDrivetrainController<const N: usize, T, D>
where
    T: MotorController + SetpointController<Rotation2D>,
    D: MotorController + SetpointController<AngularVelocity>,
{
    kinematics: SwerveDriveKinematics<N>,
    rotation_center: Vec2,
    wheel_radius: Length,
    turning: [T; N],
    driving: [D; N],
}

impl<const N: usize, T, D> SwerveDrivetrainController<N, T, D>
where
    T: MotorController + SetpointController<Rotation2D>,
    D: MotorController + SetpointController<AngularVelocity>,
{
    pub fn new(
        rotation_center: Vec2,
        wheel_radius: Length,
        modules: [Vec2; N],
        turning: [T; N],
        driving: [D; N],
    ) -> Self {
        Self {
            kinematics: SwerveDriveKinematics::new(modules),
            rotation_center,
            wheel_radius,
            turning,
            driving,
        }
    }
}

impl<const N: usize, T, D> DrivetrainController for SwerveDrivetrainController<N, T, D>
where
    T: MotorController + SetpointController<Rotation2D>,
    D: MotorController + SetpointController<AngularVelocity>,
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
}

pub struct Drivetrain<C, S, P, K, G, V>
where
    C: DrivetrainController,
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
    C: DrivetrainController,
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
}

pub type SwerveDrivetrain<const N: usize, T, D, G, V> = Drivetrain<
    SwerveDrivetrainController<N, T, D>,
    DifferentialDriveWheelSpeeds,
    DifferentialDriveWheelPositions,
    DifferentialDriveKinematics,
    G,
    V,
>;
