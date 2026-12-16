use crate::math::Pose2D;
use crate::math::kinematics::ChassisSpeeds;
use crate::units::*;

pub trait MotorController {
    fn set(&mut self, speed: f64);
    fn set_voltage(&mut self, voltage: Voltage);
    fn get(&mut self) -> f64;
    fn set_inverted(&mut self, inverted: bool);
    fn get_inverted(&self) -> bool;
    fn disable(&mut self);
    fn stop_motor(&mut self);
}

pub trait Gyro {
    fn get_yaw(&mut self) -> Angle;
    fn get_pitch(&mut self) -> Angle;
    fn get_roll(&mut self) -> Angle;
}

pub trait SetpointController<U> {
    fn set_target(&mut self, target: U);
}

pub trait DrivetrainController {
    fn drive(&mut self, speeds: ChassisSpeeds);
}

pub trait Vision {
    fn pose_absolute(&self) -> Pose2D;
    fn pose_gyro_compensated(&self) -> Pose2D;
}
