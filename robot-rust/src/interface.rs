//! Experimental generic interface for devices.

use crate::math::estimator::PoseEstimate;
use crate::math::kinematics::{ChassisAccelerations, ChassisVelocities};
use crate::math::{Pose2D, Rotation2D};
use crate::units::*;

/// Trait for types which control a motor.
pub trait MotorController {
    /// Set the speed (duty cycle) of the motor, from -1.0 to 1.0.
    fn set(&mut self, speed: f64);
    /// Set the voltage applied to the motor.
    fn set_voltage(&mut self, voltage: Voltage);
    /// Get the duty cycle applied to the motor, from -1.0 to 1.0.
    fn get(&mut self) -> f64;
}

/// Trait for types which report the physical state of a motor. The encoder is
/// expected to compensate for the gear ratio between the encoder and the
/// mechanism.
pub trait MotorEncoder {
    /// Gets the position of the mechanism.
    fn get_position(&mut self) -> Angle;
    /// Gets the velocity of the mechanism.
    fn get_velocity(&mut self) -> AngularVelocity;
}

/// Trait for types which report their rotation in space.
pub trait Gyro {
    /// Gets the yaw of the device.
    fn get_yaw(&mut self) -> Angle;
    /// Gets the pitch of the device.
    fn get_pitch(&mut self) -> Angle;
    /// Gets the roll of the device.
    fn get_roll(&mut self) -> Angle;
    /// Gets the rate of change of the yaw of the device.
    fn get_yaw_rate(&mut self) -> AngularVelocity;
    /// Gets the rate of change of the pitch of the device.
    fn get_pitch_rate(&mut self) -> AngularVelocity;
    /// Gets the rate of change of the roll of the device.
    fn get_roll_rate(&mut self) -> AngularVelocity;
    /// Resets the yaw of the device.
    fn set_yaw(&mut self, yaw: Angle);
}

/// Trait for types which control a setpoint. The type parameter `U` is the unit
/// which is being controlled.
pub trait SetpointController<U> {
    /// Set the target value.
    fn set_target(&mut self, target: U);
}

/// Trait for types that control a drivetrain and do odometry.
pub trait DrivetrainController {
    /// The type that represents the speeds of the wheels in the drivetrain.
    type Speeds;
    /// The type that represents the positions of the wheels in the drivetrain.
    type Positions;

    /// Update the odometry with the provided gyro angle.
    fn update(&mut self, gyro_angle: Rotation2D);
    /// Drive the chassis at the speeds.
    fn drive(&mut self, speeds: ChassisVelocities);
    /// Follow a pose, velocity, and acceleration.
    fn follow(
        &mut self,
        pose: Pose2D,
        velocity: ChassisVelocities,
        acceleration: ChassisAccelerations,
    );
    /// Reset the odometry to this pose.
    fn reset_pose(&mut self, pose: Pose2D);
    /// Get the current positions of the drivetrain.
    fn get_positions(&mut self) -> Self::Positions;
    /// Get the current speeds of the drivetrain.
    fn get_speeds(&mut self) -> Self::Speeds;
    /// Get the estimated pose of the drivetrain.
    fn get_pose(&mut self) -> Pose2D;
    /// Add a vision measurement to the pose estimator.
    fn add_vision_measurement(&mut self, measurement: PoseEstimate);
}

/// Trait for types that provide position estimates whose accuracy does not
/// degrade over time, but that may not be precise.
pub trait Vision {
    /// Updates the gyro measurements used by the vision system when it is gyro
    /// compensated.
    fn update_gyro_measurements(
        &mut self,
        yaw: Angle,
        pitch: Angle,
        roll: Angle,
        yaw_rate: AngularVelocity,
        pitch_rate: AngularVelocity,
        roll_rate: AngularVelocity,
    );
    /// Get the absolute measured pose, which is not compensated by the gyro.
    fn pose_absolute(&mut self) -> Option<PoseEstimate>;
    /// Get the measured pose, using the gyro's rotation to make the estimate
    /// more precise. This comes with the tradeoff that accuracy may degrade
    /// over time as the gyro's angle drifts. You should use the average
    /// absolute pose measurement over time to compensate for this drift.
    fn pose_gyro_compensated(&mut self) -> Option<PoseEstimate>;
}

impl Vision for () {
    fn update_gyro_measurements(
        &mut self,
        yaw: Angle,
        pitch: Angle,
        roll: Angle,
        yaw_rate: AngularVelocity,
        pitch_rate: AngularVelocity,
        roll_rate: AngularVelocity,
    ) {
        let _ = (yaw, pitch, roll, yaw_rate, pitch_rate, roll_rate);
    }

    fn pose_absolute(&mut self) -> Option<PoseEstimate> {
        None
    }

    fn pose_gyro_compensated(&mut self) -> Option<PoseEstimate> {
        None
    }
}
