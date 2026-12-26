//! Simulated motors for the builtin simulator.

use crate::math::system::{DCMotor, LinearSystem};
use crate::prelude::*;
use crate::sim::system::LinearSystemSim;

/// Represents a simulated DC motor mechanism.
#[derive(Debug, Clone)]
pub struct DCMotorSim {
    /// The plant representing the motor's systme.
    pub plant: LinearSystemSim<2, 1, 2>,
    /// The underlying gearbox.
    pub gearbox: DCMotor,
    /// The gear ratio from the motor to the mechanism.
    pub gearing: f64,
    /// The moment of inertia of the mechanism.
    pub moi: MomentOfInertia,
}

#[allow(missing_docs)]
impl DCMotorSim {
    /// Creates a simulated DC motor mechanism.
    pub fn new(kv: f64, ka: f64, gearbox: DCMotor) -> Self {
        Self::from_plant(LinearSystem::dc_motor_system(kv, ka), gearbox)
    }

    /// Creates a simulated DC motor mechanism from a custom plant.
    pub fn from_plant(plant: LinearSystem<2, 1, 2>, gearbox: DCMotor) -> Self {
        let gearing = -gearbox.kv.value * plant.a[(1, 1)] / plant.b[(1, 0)];
        let moi = (gearing * gearbox.kt.value / (gearbox.resistance.value * plant.b[(1, 0)]))
            .moment_of_inertia();
        Self {
            plant: LinearSystemSim::new(plant),
            gearbox,
            gearing,
            moi,
        }
    }

    /// Set the standard deviation of the measurement noise.
    pub fn with_std_devs(mut self, measurement_std_devs: [f64; 2]) -> Self {
        self.plant.measurement_std_devs = measurement_std_devs;
        self
    }

    pub fn set_state(&mut self, position: Angle, velocity: AngularVelocity) {
        self.plant
            .set_state(nalgebra::vector![position.value, velocity.value]);
    }

    pub fn set_angle(&mut self, position: Angle) {
        self.set_state(position, self.plant.x[1].radians_per_second());
    }

    pub fn set_velocity(&mut self, velocity: AngularVelocity) {
        self.set_state(self.plant.x[1].radians(), velocity);
    }

    pub fn get_position(&self) -> Angle {
        self.plant.get_output(0).radians()
    }

    pub fn get_velocity(&self) -> AngularVelocity {
        self.plant.get_output(1).radians_per_second()
    }

    pub fn get_acceleration(&self) -> AngularAcceleration {
        (self.plant.a * self.plant.x + self.plant.b * self.plant.u)[(1, 0)]
            .radians_per_second_squared()
    }

    pub fn get_torque(&self) -> Torque {
        (self.get_acceleration().value * self.moi.value).newton_meters()
    }

    /// Returns the current drawn by the DC motor from its motor controller. A
    /// positive value corresponds to torque output in the positive
    /// (forward) direction, while a negative value corresponds to torque
    /// output in the negative (reverse) direction.
    pub fn get_motor_current(&self) -> Current {
        self.gearbox.current(
            self.plant.x[1].radians_per_second() * self.gearing,
            self.plant.u[0].volts(),
        ) * self.plant.u[0].signum()
    }

    /// Returns the current drawn by the DC motor controller from the battery. A
    /// positive value corresponds to torque output in the positive
    /// (forward) direction, while a negative value corresponds to torque
    /// output in the negative (reverse) direction.
    pub fn get_supply_current(&self, battery_voltage: Voltage) -> Current {
        if battery_voltage < 1e-6.volts() {
            0.0.amps()
        } else {
            self.get_motor_current() * (self.plant.u[0].volts() / battery_voltage)
        }
    }

    pub fn get_input_voltage(&self) -> Voltage {
        self.plant.get_input(0).volts()
    }

    pub fn set_input_voltage(&mut self, voltage: Voltage, battery_voltage: Voltage) {
        self.plant.u = nalgebra::vector![voltage.value];
        self.plant.clamp_input(battery_voltage.value);
    }

    pub fn update(&mut self, dt: Time) {
        self.plant.update(dt);
    }
}
