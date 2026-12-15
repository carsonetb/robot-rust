use crate::units::*;

pub trait MotorController {
    fn set(&mut self, speed: f64);
    fn set_voltage(&mut self, voltage: Voltage);
    fn get(&self) -> f64;
    fn set_inverted(&mut self, inverted: bool);
    fn get_inverted(&self) -> bool;
    fn disable(&mut self);
    fn stop_motor(&mut self);
}
