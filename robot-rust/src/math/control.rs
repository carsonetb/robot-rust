//! Types for precisely controlling mechanisms.
//!
//! These can generally be separated into two categories: Feedforward
//! controllers and feedback controllers.
//!
//! Feedforward controllers take a target and compute the inputs to the
//! mechanism (usually voltage) to reach that target.
//!
//! Feedback controllers take a target and the current state of the mechanism
//! and compute the inputs to the mechanism to account for the error. The most
//! common type of feedback controller is a PID controller.

use std::time::Instant;

#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};

use crate::{
    math::{
        Rotation3D, Vec3, angle_modulus, cost_matrix,
        dare::dare,
        kinematics::ChassisVelocities,
        rk4_with_constant, sgn,
        system::{LinearSystem, discretize_ab},
    },
    prelude::*,
};

#[inline]
fn signum_zero(val: f64) -> f64 {
    if val > 0.0 {
        1.0
    } else if val < 0.0 {
        -1.0
    } else {
        0.0
    }
}

/// PIDGains used in a [`PIDController`] or motor params.
///
/// The units in this type are obscured because they are mostly
/// unecessary, too complex, and would have to be generic over linear
/// and angular mechanisms.
#[derive(Debug, Default, Clone, Copy, PartialEq)]
#[cfg_attr(feature = "serde", derive(Serialize, Deserialize))]
pub struct PIDGains {
    /// Proportional component, also written as Kp.
    pub p: f64,
    /// Integral component, also written as Ki.
    pub i: f64,
    /// Derivative component, also written as Kd.
    pub d: f64,
}

impl PIDGains {
    /// Create a new gains, with Kp, Ki, and Kd.
    pub const fn new(p: f64, i: f64, d: f64) -> Self {
        Self { p, i, d }
    }
}

/// Feedforward gains used by a feedforward controller such as
/// [`SimpleMotorFeedforward`].
///
/// For information on how to use these see
/// [this page](https://docs.wpilib.org/en/stable/docs/software/advanced-controls/controllers/feedforward.html).
///
/// The units in this type are obscured because they are mostly
/// unecessary, too complex, and would have to be generic over linear
/// and angular mechanisms.
#[derive(Debug, Default, Clone, Copy, PartialEq)]
#[cfg_attr(feature = "serde", derive(Serialize, Deserialize))]
pub struct FFGains {
    /// The static friction coefficient, written as Ks. The unit for kS is
    /// simply `voltage`.
    pub s: f64,
    /// The velocity coefficient, written as Kv. The units for kV is `voltage /
    /// (distance / second)`
    pub v: f64,
    /// The acceleration coefficient, written as Ka. The units for kV is
    /// `voltage / (distance / second^2)`
    pub a: f64,
}

impl FFGains {
    /// Create new feedforward gains.
    pub const fn new(s: f64, v: f64, a: f64) -> Self {
        Self { s, v, a }
    }
}

/// A simple feedback controller. After setting the parameters, every update
/// you should call `with_current` and `with_setpoint` to update those
/// parameters, if necessary.
///
/// Want information on how these work and how to tune them effectively? Read
/// chapter 2 of https://file.tavsys.net/control/controls-engineering-in-frc.pdf.
///
/// This type isn't unit-ed because a PID controller can run on many different
/// types of units.
///
/// ## Warning
///
/// Ported manually from WPILib, this type may not work as intended.
#[derive(Debug, Clone)]
pub struct PIDController {
    /// The gains used by the controller.
    pub gains: PIDGains,
    /// The current physical value of the variable being controlled.
    pub current: f64,
    /// The target value of the variable being controlled.
    pub setpoint: f64,

    last_time: Instant,
    last_error: f64,
    error_accum: f64,
}

impl PIDController {
    /// Create a new controller from Kp, Ki, and Kd components.
    pub fn new(p: f64, i: f64, d: f64) -> Self {
        Self::from_gains(PIDGains::new(p, i, d))
    }

    /// Create a new controller from gains.
    pub fn from_gains(gains: PIDGains) -> Self {
        Self {
            gains,
            current: 0.0,
            setpoint: 0.0,

            last_time: Instant::now(),
            last_error: 0.0,
            error_accum: 0.0,
        }
    }

    /// Set the current physical value of the variable being controlled.
    pub fn with_current(&mut self, current: f64) -> &mut Self {
        self.current = current;
        self
    }

    /// Set the target value of the variable being controlled.
    pub fn with_setpoint(&mut self, setpoint: f64) -> &mut Self {
        self.setpoint = setpoint;
        self
    }

    /// Get the time since the past call to `process`, with microsecond
    /// precision.
    pub fn dt(&self) -> Time {
        (self.last_time.elapsed().as_micros() as f64).microseconds()
    }

    /// Get the error between the setpoint and the current value.
    pub fn error(&self) -> f64 {
        self.setpoint - self.current
    }

    /// Get the proportional component of the controller.
    pub fn proportional(&self) -> f64 {
        self.gains.p * self.error()
    }

    /// Get the derivative component of the controller.
    pub fn derivative(&mut self) -> f64 {
        let de = self.error() - self.last_error;
        let out = self.gains.d * (de / self.dt().get::<second>());

        self.last_time = Instant::now();
        self.last_error = self.error();

        out
    }

    /// Get the integral component of the controller.
    pub fn integral(&mut self) -> f64 {
        let out = self.gains.i * self.error_accum;
        self.error_accum += self.error() * self.dt().get::<second>();
        out
    }

    /// Process the controller and output the value that should be applied to
    /// the variable. The value is something that will create a force, most
    /// commonly voltage.
    pub fn process(&mut self) -> f64 {
        self.proportional() + self.integral() + self.derivative()
    }
}

/// Whereas a PID is a feedback controller (it accounts for the physical
/// mechanism's position), this type doesn't take feedback and so is called
/// a feedforward. It's values are the coefficients that correspond to the
/// voltage needed to set the motor to a velocity and the voltage needed to
/// set the motor to an acceleration, and some other values.
///
/// ## Warning
///
/// Ported manually from WPILib, this type may not work as intended.
#[derive(Debug, Clone)]
pub struct SimpleMotorFeedforward {
    /// Feedforward gains used.
    pub gains: FFGains,
    /// The timestep of the feedforward, typically 20ms.
    pub dt: Time,
    exponential: f64,
}

#[allow(missing_docs)]
impl SimpleMotorFeedforward {
    /// Create a new feedforward from feedforward gains. The timestep will be
    /// set to 20ms.
    pub fn new(gains: FFGains) -> Self {
        let dt = 20.0.milliseconds();
        let mut out = Self {
            gains,
            dt,
            exponential: 0.0,
        };
        out.calculate_exponential();
        out
    }

    /// Set the timestep of the feedforward to a custom value.
    pub fn with_dt(mut self, dt: Time) -> Self {
        self.dt = dt;
        self.calculate_exponential();
        self
    }

    /// Calculate the voltage required to meet a certain velocity and
    /// acceleration.
    pub fn calculate(&self, velocity: f64, acceleration: f64) -> Voltage {
        (self.gains.s * signum_zero(velocity)
            + self.gains.v * velocity
            + self.gains.a * acceleration)
            .volts()
    }

    /// Calculate the voltage required to get from the current setpoint to the
    /// next setpoint.
    pub fn setpoints(&self, current: f64, next: f64) -> Voltage {
        if self.gains.a < 1e-9 {
            self.gains.s * signum_zero(next) + self.gains.v * next
        } else {
            self.gains.s * signum_zero(current)
                + (self.gains.v * (next - self.exponential * current)) / (1.0 - self.exponential)
        }
        .volts()
    }

    pub fn max_achievable_velocity(&self, max_voltage: Voltage, acceleration: f64) -> f64 {
        (max_voltage.get::<volt>() - self.gains.s - self.gains.a * acceleration) / self.gains.v
    }

    pub fn min_achievable_velocity(&self, max_voltage: Voltage, acceleration: f64) -> f64 {
        (-max_voltage.get::<volt>() + self.gains.s - self.gains.a * acceleration) / self.gains.v
    }

    pub fn max_achievable_acceleration(&self, max_voltage: Voltage, velocity: f64) -> f64 {
        (max_voltage.get::<volt>() - self.gains.s * signum_zero(velocity) - self.gains.v * velocity)
            / self.gains.a
    }

    pub fn min_achievable_acceleration(&self, max_voltage: Voltage, velocity: f64) -> f64 {
        self.max_achievable_acceleration(-max_voltage, velocity)
    }

    fn calculate_exponential(&mut self) {
        if self.gains.a < 1e-9 {
            self.gains.a = 0.0;
        } else {
            self.exponential = (-(self.gains.v / self.gains.a) * self.dt.get::<second>()).exp();
        }
    }
}

/// Computes feedforward outputs for a simple elevator
/// (modeled as a motor acting against the force of gravity).
#[derive(Debug, Clone)]
pub struct ElevatorFeedfoward {
    /// Gains used for the feedforward, along with Kg.
    pub gains: FFGains,
    /// Kg, the gravity coefficient. This is the voltage required
    /// to counter the force of gravity in the mechanism.
    pub g: f64,
    /// The time between updates.
    pub dt: Time,
}

#[allow(missing_docs)]
impl ElevatorFeedfoward {
    /// Create a new elevator feedforward. The timestep will be set to 20
    /// milliseconds.
    pub fn new(gains: FFGains, gravity: f64) -> Self {
        Self {
            gains,
            g: gravity,
            dt: 20.0.milliseconds(),
        }
    }

    /// Calculate the voltage required to move from the current velocity to the
    /// next within the timestep.
    pub fn calculate(&self, current: Velocity, next: Velocity) -> Voltage {
        if self.gains.a < 1e-9 {
            (self.gains.s * next.signum().value + self.g + self.gains.v * next.value).volts()
        } else {
            let a = -self.gains.v / self.gains.a;
            let b = 1.0 / self.gains.a;
            let a_d = (a * self.dt.value).exp();
            let b_d = if a > -1e-9 {
                b * self.dt.value
            } else {
                1.0 / a * (a_d - 1.0) * b
            };
            (self.g
                + self.gains.s * current.signum().value
                + 1.0 / b_d * (next.value - a_d * current.value))
                .volts()
        }
    }

    pub fn max_achievable_velocity(
        &self,
        max_voltage: Voltage,
        acceleration: Acceleration,
    ) -> Velocity {
        ((max_voltage.value - self.gains.s - self.g - self.gains.a * acceleration.value)
            / self.gains.v)
            .meters_per_second()
    }

    pub fn min_achievable_velocity(
        &self,
        max_voltage: Voltage,
        acceleration: Acceleration,
    ) -> Velocity {
        ((-max_voltage.value + self.gains.s - self.g - self.gains.a * acceleration.value)
            / self.gains.v)
            .meters_per_second()
    }

    pub fn max_achievable_acceleration(
        &self,
        max_voltage: Voltage,
        velocity: Velocity,
    ) -> Acceleration {
        ((max_voltage.value
            - self.gains.s * velocity.signum().value
            - self.g
            - self.gains.v * velocity.value)
            / self.gains.a)
            .meters_per_second_squared()
    }

    pub fn min_achievable_acceleration(
        &self,
        max_voltage: Voltage,
        velocity: Velocity,
    ) -> Acceleration {
        self.max_achievable_acceleration(-max_voltage, velocity)
    }
}

/// A helper class that computes feedforward outputs for a simple arm (modeled
/// as a motor acting against the force of gravity on a beam suspended at an
/// angle).
#[derive(Debug, Clone)]
pub struct ArmFeedforward {
    /// The Feedforward gains used.
    pub gains: FFGains,
    /// The gravity gain.
    pub kg: f64,
    /// The period.
    pub dt: Time,
}

impl ArmFeedforward {
    /// Create a new [`ArmFeedforward`] with the specified gains.
    pub fn new(gains: FFGains, kg: f64) -> Self {
        Self {
            gains,
            kg,
            dt: 20.0.milliseconds(),
        }
    }

    /// Calculates the feedforward from the gains and references assuming
    /// discrete control.
    pub fn calculate(
        &self,
        current_angle: Angle,
        current_velocity: AngularVelocity,
        next_velocity: AngularVelocity,
    ) -> Voltage {
        let accel = (next_velocity - current_velocity) / self.dt;
        let mut u = self.gains.s * sgn(current_velocity.value)
            + self.gains.v * current_velocity.value
            + self.gains.a * accel.value
            + self.kg * current_angle.value.cos();

        if self.gains.a < 1e-1 {
            return u.volts();
        }

        let inv_ka = 1.0 / self.gains.a;
        let simulate_next_v = |u_val: f64| -> f64 {
            let x0 = nalgebra::vector![current_angle.value, current_velocity.value];
            let next_x = rk4_with_constant(
                |x, u| {
                    nalgebra::vector![
                        x[1],
                        (-self.gains.v * x[1] + u
                            - self.gains.s * sgn(x[1])
                            - self.kg * x[0].cos())
                            * inv_ka,
                    ]
                },
                x0,
                &u_val,
                self.dt,
            );
            next_x[1]
        };

        let mut err = next_velocity.value - simulate_next_v(u);
        let eps = 1e-6;

        for _ in 0..50 {
            if err.abs() < 1e-9 {
                break;
            }

            let dv_du = (simulate_next_v(u + eps) - simulate_next_v(u - eps)) / (2.0 * eps);
            if dv_du.abs() < 1e-6 {
                break;
            }

            let p_u = err / dv_du;

            let mut alpha = 1.0;
            let mut trial_u = u + alpha * p_u;
            let mut trial_err = next_velocity.value - simulate_next_v(trial_u);
            while trial_err.abs() > err.abs() && alpha > 1e-12 {
                alpha *= 0.5;
                trial_u = u + alpha * p_u;
                trial_err = next_velocity.value - simulate_next_v(trial_u);
            }

            if trial_err.abs() >= (1.0 - 1e-10) * err.abs() {
                break;
            }

            u = trial_u;
            err = trial_err;
        }

        u.volts()
    }

    /// Calculates the maximum achievable velocity given a maximum voltage
    /// supply, a position and an acceleration. Useful for ensuring that
    /// velocity and acceleration constraints for a trapezoidal profile are
    /// simultaneously achievable. Enter the acceleration constraint, and this
    /// will give you a simultaneously-achievable velocity constraint.
    pub fn max_achievable_velocity(
        &self,
        max_voltage: Voltage,
        angle: Angle,
        acceleration: AngularAcceleration,
    ) -> AngularVelocity {
        ((max_voltage.value
            - self.gains.s
            - self.kg * angle.value.cos()
            - self.gains.a * acceleration.value)
            / self.gains.v)
            .radians_per_second()
    }

    /// Calculates the minimum achievable velocity given a maximum voltage
    /// supply, a position and an acceleration. Useful for ensuring that
    /// velocity and acceleration constraints for a trapezoidal profile are
    /// simultaneously achievable. Enter the acceleration constraint, and this
    /// will give you a simultaneously-achievable velocity constraint.
    pub fn minimum_achievable_velocity(
        &self,
        max_voltage: Voltage,
        angle: Angle,
        acceleration: AngularAcceleration,
    ) -> AngularVelocity {
        ((-max_voltage.value + self.gains.s
            - self.kg * angle.value.cos()
            - self.gains.a * acceleration.value)
            / self.gains.v)
            .radians_per_second()
    }

    /// Calculates the maximum achievable acceleration given a maximum voltage
    /// supply, a position and an velocity. Useful for ensuring that
    /// acceleration and acceleration constraints for a trapezoidal profile are
    /// simultaneously achievable. Enter the velocity constraint, and this
    /// will give you a simultaneously-achievable acceleration constraint.
    pub fn max_achievable_acceleration(
        &self,
        max_voltage: Voltage,
        angle: Angle,
        velocity: AngularVelocity,
    ) -> AngularAcceleration {
        ((max_voltage.value
            - self.gains.s * sgn(velocity.value)
            - self.kg * angle.value.cos()
            - self.gains.v * velocity.value)
            / self.gains.a)
            .radians_per_second_squared()
    }

    /// Calculates the minimum achievable acceleration given a maximum voltage
    /// supply, a position and an velocity. Useful for ensuring that
    /// acceleration and acceleration constraints for a trapezoidal profile are
    /// simultaneously achievable. Enter the velocity constraint, and this
    /// will give you a simultaneously-achievable acceleration constraint.
    pub fn min_achievable_acceleration(
        &self,
        max_voltage: Voltage,
        angle: Angle,
        velocity: AngularVelocity,
    ) -> AngularAcceleration {
        self.max_achievable_acceleration(-max_voltage, angle, velocity)
    }
}

/// Motor voltages for a differential drive.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct DifferentialDriveWheelVoltages {
    /// Left wheel voltage.
    pub left: Voltage,
    /// Right wheel voltage.
    pub right: Voltage,
}

/// A feedback controller for differential drives.
///
/// The linear time-varying differential drive controller has a similar form to
/// the LQR, but the model used to compute the controller gain is the nonlinear
/// differential drive model linearized around the drivetrain's current state.
/// We precompute gains for important places in our state-space, then
/// interpolate between them with a lookup table to save computational
/// resources.
///
/// This controller has  flat hierarchy with pose and wheel velocity references
/// and voltage outputs. This is different from a unicycle controller's nested
/// hierarchy where the top-level controller has a pose reference and chassis
/// velocity command outputs, and the low-level controller has wheel velocity
/// references and voltage outputs. Flat hierarchies are easier to tune in one
/// shot.
#[derive(Debug, Clone)]
pub struct LTVDifferentialDriveController {
    track_width: Length,
    // Continuous velocity dynamics
    a: nalgebra::SMatrix<f64, 2, 2>,
    b: nalgebra::SMatrix<f64, 2, 2>,

    // LQR const matrices
    q: nalgebra::SMatrix<f64, 5, 5>,
    r: nalgebra::SMatrix<f64, 2, 2>,

    dt: Time,

    error: nalgebra::SVector<f64, 5>,
    tolerance: nalgebra::SVector<f64, 5>,
}

impl LTVDifferentialDriveController {
    /// Constructs a linear time-varying differential drive controller.
    ///
    /// See
    /// https://docs.wpilib.org/en/stable/docs/software/advanced-controls/state-space/state-space-intro.html#lqr-tuning
    /// for how to select the tolerances.
    pub fn new(
        plant: &LinearSystem<2, 2, 2>,
        track_width: Length,
        q_elems: [f64; 5],
        r_elems: [f64; 2],
        dt: Time,
    ) -> Self {
        Self {
            track_width,
            a: plant.a,
            b: plant.b,
            q: cost_matrix(q_elems),
            r: cost_matrix(r_elems),
            dt,
            error: nalgebra::SVector::default(),
            tolerance: nalgebra::vector![0.05, 0.05, 0.05, f64::INFINITY, f64::INFINITY],
        }
    }

    /// Returns true if the pose error is within tolerance of the reference.
    pub fn at_reference(&self) -> bool {
        self.error[0].abs() < self.tolerance[0]
            && self.error[1].abs() < self.tolerance[1]
            && self.error[2].abs() < self.tolerance[2]
            && self.error[3].abs() < self.tolerance[3]
            && self.error[4].abs() < self.tolerance[4]
    }

    /// Sets the pose error which is considered tolerable for use with
    /// [`Self::at_reference`].
    pub fn set_tolerance(
        &mut self,
        pose_tolerance: Pose2D,
        left_velocity_tolerance: Velocity,
        right_velocity_tolerance: Velocity,
    ) {
        self.tolerance = nalgebra::vector![
            pose_tolerance.pos.x.value,
            pose_tolerance.pos.y.value,
            pose_tolerance.rotation.value.value,
            left_velocity_tolerance.value,
            right_velocity_tolerance.value
        ];
    }

    /// Returns the left and right output voltages of the LTV controller.
    ///
    /// The reference pose, linear velocity, and angular velocity should come
    /// from a drivetrain trajectory.
    pub fn calculate(
        &self,
        current_pose: Pose2D,
        left_velocity: Velocity,
        right_velocity: Velocity,
        pose_ref: Pose2D,
        left_velocity_ref: Velocity,
        right_velocity_ref: Velocity,
    ) -> DifferentialDriveWheelVoltages {
        let velocity = (left_velocity + right_velocity) / 2.0;

        let r = nalgebra::vector![
            pose_ref.pos.x.value,
            pose_ref.pos.y.value,
            pose_ref.rotation.value.value,
            left_velocity_ref.value,
            right_velocity_ref.value
        ];
        let x = nalgebra::vector![
            current_pose.pos.x.value,
            current_pose.pos.y.value,
            current_pose.rotation.value.value,
            left_velocity.value,
            right_velocity.value
        ];

        let mut error = r - x;
        error[2] = angle_modulus(error[2].radians()).value;

        const TAU: f64 = 20.0;
        let a = nalgebra::matrix![
            0.0, 0.0, 0.0, 0.5, 0.5;
            0.0, -1.0 / TAU, velocity.value, 0.0, 0.0;
            0.0, 0.0, 0.0, -1.0 / self.track_width.value, 1.0 / self.track_width.value;
            0.0, 0.0, 0.0, self.a[(0, 0)], self.a[(0, 1)];
            0.0, 0.0, 0.0, self.a[(1, 0)], self.a[(1, 1)];
        ];
        let b = nalgebra::matrix![
            0.0, 0.0;
            0.0, 0.0;
            0.0, 0.0;
            self.b[(0, 0)], self.b[(0, 1)];
            self.b[(1, 0)], self.b[(1, 1)];
        ];

        let (disc_a, disc_b) = discretize_ab(a, b, self.dt);

        let s = dare(&disc_a, &disc_b, &self.q, &self.r, false).unwrap();

        let k = (disc_b.transpose() * s * disc_b + self.r)
            .cholesky()
            .unwrap()
            .solve(&(disc_b.transpose() * s * disc_a));

        let in_robot_frame = nalgebra::matrix![
            x[2].cos(), x[2].sin(), 0.0, 0.0, 0.0;
            -x[2].sin(), x[2].cos(), 0.0, 0.0, 0.0;
            0.0, 0.0, 1.0, 0.0, 0.0;
            0.0, 0.0, 0.0, 1.0, 0.0;
            0.0, 0.0, 0.0, 0.0, 1.0;
        ];

        let u = k * in_robot_frame * self.error;

        DifferentialDriveWheelVoltages {
            left: u[0].volts(),
            right: u[1].volts(),
        }
    }
}

/// Provides a proportional correction system to prevent the robot from tipping
/// over during operation.
///
/// It uses pitch and roll measurements to detect excessive inclination and
/// computes a correlation velocity in the opposite direction of the tilt. The
/// resulting correction can be added to the robot's translational velocity to
/// help stabilize it.
///
/// ## Usage
///
/// - Instantiate with initial configuration parameters.
/// - Call [`Self::calculate`] periodically.
/// - Add the resulting correction to your drive command.
pub struct AntiTipping {
    /// The correction speed is kp * sin(angle), so kp controls how aggressively
    /// the robot drives out from under a tilt. Start small and increase
    /// until recovery is brisk without overshooting or oscillating.
    pub kp: f64,
    /// The threshold at which the robot is considered tipping.
    pub threshold: Angle,
    /// Maximum velocity to use to correct the tipping.
    pub max_correction_speed: Velocity,
}

impl AntiTipping {
    /// Creates a new [`AntiTipping`] instance.
    pub fn new(kp: f64, tipping_threshold: Angle, max_correction_speed: Velocity) -> Self {
        Self {
            kp,
            threshold: tipping_threshold,
            max_correction_speed,
        }
    }

    /// Updates tipping detection and computes the proportional correction.
    pub fn calculate(&self, attitude: Rotation3D) -> ChassisVelocities {
        let mut correction = Vec3::new(0.0.meters(), 0.0.meters(), self.kp.meters())
            .rotate_by(attitude)
            .to_vec2();

        let speed = correction.length().value.meters_per_second();

        let inclination_angle = (speed.value / self.kp).asin().radians();

        if inclination_angle < self.threshold {
            return ChassisVelocities::default();
        } else if speed > self.max_correction_speed {
            correction = correction * (self.max_correction_speed.value / speed.value);
        }

        ChassisVelocities::new(
            correction.x.value.meters_per_second(),
            correction.y.value.meters_per_second(),
            0.0.radians_per_second(),
        )
    }
}
