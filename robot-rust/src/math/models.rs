//! Linear system factories.

use crate::math::system::{DCMotor, LinearSystem};
use crate::units::*;

/// Creates an angular velocity state-space model from physical constants.
///
/// This model applies to rotating mechanisms whose angular velocity is
/// controlled, such as flywheels, shooter wheels, and rollers.
///
/// The states are [angular velocity], the inputs are [voltage], and the outputs
/// are [angular velocity].
pub fn angular_velocity_from_physical_constants(
    motor: DCMotor,
    j: MomentOfInertia,
    gearing: f64,
) -> LinearSystem<1, 1, 1> {
    let a =
        nalgebra::matrix![(-gearing.powi(2) * motor.kt / (motor.kv * motor.resistance * j)).value];
    let b = nalgebra::matrix![(gearing * motor.kt / (motor.resistance * j)).value];
    let c = nalgebra::matrix![1.0];
    let d = nalgebra::matrix![0.0];

    LinearSystem::new(a, b, c, d)
}

/// Creates an angular velocity state-space model from SysId constants.
pub fn angular_velocity_from_sysid(kv: f64, ka: f64) -> LinearSystem<1, 1, 1> {
    let a = nalgebra::matrix![-kv / ka];
    let b = nalgebra::matrix![1.0 / ka];
    let c = nalgebra::matrix![1.0];
    let d = nalgebra::matrix![0.0];

    LinearSystem::new(a, b, c, d)
}

/// Creates a linear position state-space model from physical constraints.
///
/// This model applies to mechanisms whose linear position is controlled, such
/// as elevators, linear slides, and telescoping arms. Gravity is not modeled;
/// compensate for it with a feedforward (e.g., kG) if needed.
///
/// The states are [position, velocity], the inputs are [voltage], and the
/// outputs are [position, velocity];
pub fn linear_position_from_physical_constants(
    motor: DCMotor,
    mass: Mass,
    radius: Length,
    gearing: f64,
) -> LinearSystem<2, 1, 2> {
    let a = nalgebra::matrix![
        0.0, 1.0;
        0.0, (-gearing.powi(2) * motor.kt / (motor.resistance * radius * radius * mass * motor.kv)).value;
    ];
    let b = nalgebra::matrix![
        0.0;
        (gearing * motor.kt / (motor.resistance * radius * mass)).value;
    ];
    let c = nalgebra::matrix![
        1.0, 0.0;
        0.0, 1.0;
    ];
    let d = nalgebra::matrix![0.0; 0.0];

    LinearSystem::new(a, b, c, d)
}

/// Creates a linear position state-space model from SysId constants.
pub fn linear_position_from_sys_id(kv: f64, ka: f64) -> LinearSystem<2, 1, 2> {
    let a = nalgebra::matrix![
        0.0, 1.0;
        0.0, -kv / ka;
    ];
    let b = nalgebra::matrix![0.0; 1.0 / ka];
    let c = nalgebra::matrix![
        1.0, 0.0;
        0.0, 1.0;
    ];
    let d = nalgebra::matrix![0.0; 0.0];

    LinearSystem::new(a, b, c, d)
}

/// Creates an angular position state-space model from physical constants.
///
/// This model applies to rotating mechanisms whose angle is controlled, such as
/// single-jointed arms, wrists, and turrets. Gravity is not modeled; compensate
/// for it with a feedforward (e.g., kG cos(theta)) if needed.
pub fn angular_position_from_physical_constants(
    motor: DCMotor,
    j: MomentOfInertia,
    gearing: f64,
) -> LinearSystem<2, 1, 2> {
    let a = nalgebra::matrix![
        0.0, 1.0;
        0.0, (-gearing.powi(2) * motor.kt / (motor.kv * motor.resistance * j)).value;
    ];
    let b = nalgebra::matrix![
        0.0;
        (gearing * motor.kt / (motor.resistance * j)).value;
    ];
    let c = nalgebra::matrix![
        1.0, 0.0;
        0.0, 1.0;
    ];
    let d = nalgebra::matrix![0.0; 0.0];

    LinearSystem::new(a, b, c, d)
}

/// Creates an angular position state-space model from SysId constants.
pub fn angular_position_from_sysid(kv: f64, ka: f64) -> LinearSystem<2, 1, 2> {
    let a = nalgebra::matrix![
        0.0, 1.0;
        0.0, -kv / ka;
    ];
    let b = nalgebra::matrix![0.0; 1.0 / ka];
    let c = nalgebra::matrix![
        1.0, 0.0;
        0.0, 1.0;
    ];
    let d = nalgebra::matrix![0.0; 0.0];

    LinearSystem::new(a, b, c, d)
}

/// Creates a differential drive state-space model from physical constants.
///
/// The states are [left velocity, right velocity], the inputs are [left
/// voltage, right voltage], and the outputs are [left velocity, right
/// velocity].
///
/// ## Parameters
///
/// - `motor`: The motor driving the drivetrain.
/// - `mass`: The mass of the robot in kilograms.
/// - `r`: The radius of the wheels.
/// - `rb`: The radius of the base (half of the trackwidth), in meters.
/// - `J`: The moment of inertia of the robot.
/// - `gearing`: Gear ratio from motor to wheel (greater than 1 is a reduction).
pub fn differential_drive_from_physical_constants(
    motor: DCMotor,
    mass: Mass,
    r: Length,
    rb: Length,
    j: MomentOfInertia,
    gearing: f64,
) -> LinearSystem<2, 2, 2> {
    let c1 = -gearing.powi(2) * motor.kt / (motor.kv * motor.resistance * r * r);
    let c2 = gearing * motor.kt / (motor.resistance * r);

    let a = nalgebra::matrix![
        ((1.0 / mass + rb * rb / j) * c1).value, ((1.0 / mass - rb * rb / j) * c1).value;
        ((1.0 / mass - rb * rb / j) * c1).value, ((1.0 / mass + rb * rb / j) * c1).value;
    ];
    let b = nalgebra::matrix![
        ((1.0 / mass + rb * rb / j) * c2).value, ((1.0 / mass - rb * rb / j) * c2).value;
        ((1.0 / mass - rb * rb / j) * c2).value, ((1.0 / mass + rb * rb / j) * c2).value;
    ];
    let c = nalgebra::matrix![
        1.0, 0.0;
        0.0, 1.0;
    ];
    let d = nalgebra::matrix![
        0.0, 0.0;
        0.0, 0.0;
    ];

    LinearSystem::new(a, b, c, d)
}

/// Creates a differential drive state-space model from SysId constants.
pub fn differential_drive_from_sysid(
    kv_linear: f64,
    ka_linear: f64,
    kv_angular: f64,
    ka_angular: f64,
) -> LinearSystem<2, 2, 2> {
    let a1 = -0.5 * (kv_linear / ka_linear + kv_angular / ka_angular);
    let a2 = -0.5 * (kv_linear / ka_linear - kv_angular / ka_angular);
    let b1 = 0.5 / ka_linear + 0.5 / ka_angular;
    let b2 = 0.5 / ka_linear - 0.5 / ka_angular;

    let a = nalgebra::matrix![
        a1, a2;
        a2, a1;
    ];
    let b = nalgebra::matrix![
        b1, b2;
        b2, b1;
    ];
    let c = nalgebra::matrix![
        1.0, 0.0;
        0.0, 1.0;
    ];
    let d = nalgebra::matrix![
        0.0, 0.0;
        0.0, 0.0;
    ];

    LinearSystem::new(a, b, c, d)
}
