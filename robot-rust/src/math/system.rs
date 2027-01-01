//! Contains plants like linear systems and gearboxes.

use crate::{prelude::*, sim::io::MotorType};
use nalgebra::{DMatrix, SMatrix, SVector};
#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};

/// Discretizes the given continuous A and B matrices.
pub fn discretize_ab<const STATES: usize, const INPUTS: usize>(
    cont_a: SMatrix<f64, STATES, STATES>,
    cont_b: SMatrix<f64, STATES, INPUTS>,
    dt: Time,
) -> (SMatrix<f64, STATES, STATES>, SMatrix<f64, STATES, INPUTS>) {
    let mut m = DMatrix::zeros(STATES + INPUTS, STATES + INPUTS);
    m.view_mut((0, 0), (STATES, STATES)).copy_from(&cont_a);
    m.view_mut((0, STATES), (STATES, INPUTS)).copy_from(&cont_b);
    m.view_mut((STATES, 0), (INPUTS, STATES + INPUTS)).fill(0.0);

    let phi = (m * dt.value).exp();

    (
        phi.fixed_view::<STATES, STATES>(0, 0).clone_owned(),
        phi.fixed_view::<STATES, INPUTS>(0, STATES).clone_owned(),
    )
}

/// A plant defined using state-space notation.
///
/// A plant is a mathematical model of a system's dynamics.
///
/// For more on the underlying math, read
/// https://file.tavsys.net/control/controls-engineering-in-frc.pdf.
///
/// ## Warning
///
/// Using this type requires you to add the
/// [nalgebra](https://crates.io/crates/nalgebra) crate.
#[derive(Debug, Clone, PartialEq)]
#[cfg_attr(feature = "serde", derive(Serialize, Deserialize))]
pub struct LinearSystem<const STATES: usize, const INPUTS: usize, const OUTPUTS: usize> {
    /// System matrix A.
    pub a: SMatrix<f64, STATES, STATES>,
    /// System matrix B.
    pub b: SMatrix<f64, STATES, INPUTS>,
    /// System matrix C.
    pub c: SMatrix<f64, OUTPUTS, STATES>,
    /// System matrix D.
    pub d: SMatrix<f64, OUTPUTS, INPUTS>,
}

impl<const STATES: usize, const INPUTS: usize, const OUTPUTS: usize>
    LinearSystem<STATES, INPUTS, OUTPUTS>
{
    /// Constructs a descrete plant with the given continuous system
    /// coefficients.
    ///
    /// ## Panics
    ///
    /// If any matrix element isn't finite.
    ///
    /// ## Parameters
    ///
    /// * a: System matrix.
    /// * b: Input matrix.
    /// * c: Output matrix.
    /// * d: Feedthrough matrix.
    pub fn new(
        a: SMatrix<f64, STATES, STATES>,
        b: SMatrix<f64, STATES, INPUTS>,
        c: SMatrix<f64, OUTPUTS, STATES>,
        d: SMatrix<f64, OUTPUTS, INPUTS>,
    ) -> Self {
        assert!(
            a.iter().all(|n| n.is_finite()),
            "Elements of A aren't finite, this is usually due to model implementation errors."
        );
        assert!(
            b.iter().all(|n| n.is_finite()),
            "Elements of A aren't finite, this is usually due to model implementation errors."
        );
        assert!(
            c.iter().all(|n| n.is_finite()),
            "Elements of A aren't finite, this is usually due to model implementation errors."
        );
        assert!(
            d.iter().all(|n| n.is_finite()),
            "Elements of A aren't finite, this is usually due to model implementation errors."
        );

        Self { a, b, c, d }
    }

    /**
     * Create a state-space model of a DC motor system from its kV
     * (volts/(unit/sec)) and kA (volts/(unit/sec²)). These constants can be
     * found using SysId. the states of the system are [angular position,
     * angular velocity]ᵀ, inputs are [voltage], and outputs are
     * [angular position, angular velocity]ᵀ.
     *
     * The parameters provided by the user are from this feedforward model:
     *
     * u = K_v v + K_a a
     *
     * ## Parameters
     *
     * * kV: The velocity gain, in volts/(unit/sec).
     * * kA: The acceleration gain, in volts/(unit/sec²).
     *
     * ## Panics
     *
     * If kV < 0 or Ka <= 0
     */
    pub fn dc_motor_system(kv: f64, ka: f64) -> Self {
        assert!(kv >= 0.0, "Kv must be greater than or equal to zero.");
        assert!(ka > 0.0, "Ka must be greater than zero.");

        let a = SMatrix::from_row_slice(&[0.0, 1.0, 0.0, -kv / ka]);
        let b = SMatrix::from_row_slice(&[0.0, 1.0 / ka]);
        let c = SMatrix::from_row_slice(&[1.0, 0.0, 0.0, 1.0]);
        let d = SMatrix::from_row_slice(&[0.0, 0.0]);

        Self::new(a, b, c, d)
    }

    /// Create a lienar system from DC motor variables.
    pub fn from_dc_motor(motor: DCMotor, moi: MomentOfInertia, gearing: f64) -> Self {
        assert!(
            moi > 0.0.kilogram_square_meters(),
            "MOI (J) must be greater than zero."
        );
        assert!(gearing > 0.0, "Gearing must be greater than zero.");

        let a = SMatrix::from_row_slice(&[
            0.0,
            1.0,
            0.0,
            (-gearing.powi(2) * motor.kt / (motor.kv * motor.resistance * moi)).value,
        ]);
        let b =
            SMatrix::from_row_slice(&[0.0, (gearing * motor.kt / (motor.resistance * moi)).value]);
        let c = SMatrix::from_row_slice(&[1.0, 0.0, 0.0, 1.0]);
        let d = SMatrix::from_row_slice(&[0.0, 0.0]);

        Self::new(a, b, c, d)
    }

    /// Computes the new x given the old x and the control input.
    ///
    /// This is used by state observers directly to run updates based on state
    /// estimate.
    pub fn calculate_x(
        &self,
        x: SVector<f64, STATES>,
        clamped_u: SVector<f64, INPUTS>,
        dt: Time,
    ) -> SVector<f64, STATES> {
        let (disc_a, disc_b) = discretize_ab(self.a, self.b, dt);
        disc_a * x + disc_b * clamped_u
    }

    /// Computes the new y given the old y and the control input.
    ///
    /// This is used by state observers directly to run updates based on state
    /// estimate.
    pub fn calculate_y(
        &self,
        x: SVector<f64, STATES>,
        clamped_u: SVector<f64, INPUTS>,
    ) -> SVector<f64, OUTPUTS> {
        self.c * x + self.d * clamped_u
    }
}

/// Holds the variables for a DC motor.
#[derive(Debug, Clone)]
pub struct DCMotor {
    /// Motor torque constant.
    pub kt: MotorTorqueConstant,
    /// Motor velocity constant.
    pub kv: MotorVelocityConstant,
    /// Voltage at which the motor constants were measured.
    pub nominal_voltage: Voltage,
    /// Torque when stalled.
    pub stall_torque: Torque,
    /// Current draw when stalled.
    pub stall_current: Current,
    /// Current draw under no load.
    pub free_current: Current,
    /// Angular velocity under no load.
    pub free_speed: AngularVelocity,
    /// Motor internal resistance.
    pub resistance: Ohms,
}

impl DCMotor {
    /// Constructs a `DCMotor`.
    pub fn new(
        nominal_voltage: Voltage,
        stall_torque: Torque,
        stall_current: Current,
        free_current: Current,
        free_speed: AngularVelocity,
    ) -> Self {
        let resistance = nominal_voltage / stall_current;
        Self {
            kt: stall_torque / stall_current,
            kv: free_speed / (nominal_voltage - resistance * free_current),
            nominal_voltage,
            stall_torque,
            stall_current,
            free_current,
            free_speed,
            resistance,
        }
    }

    /// Return a gearbox of a CIM motor.
    pub fn cim() -> Self {
        Self::new(
            12.0.volts(),
            2.42.newton_meters(),
            133.0.amps(),
            2.7.amps(),
            5310.0.rpm(),
        )
    }

    /// Return a gearbox of a MiniCIM motor.
    pub fn mini_cim() -> Self {
        Self::new(
            12.0.volts(),
            1.41.newton_meters(),
            89.0.amps(),
            3.0.amps(),
            5840.0.rpm(),
        )
    }

    /// Return a gearbox of a BAG motor.
    pub fn bag() -> Self {
        Self::new(
            12.0.volts(),
            0.43.newton_meters(),
            53.0.amps(),
            1.8.amps(),
            13180.0.rpm(),
        )
    }

    /// Return a gearbox of a Vex 755 Pro motor.
    pub fn vex_755_pro() -> Self {
        Self::new(
            12.0.volts(),
            0.71.newton_meters(),
            134.0.amps(),
            0.7.amps(),
            18730.0.rpm(),
        )
    }

    /// Return a gearbox of an Andymark RS 755-125 motor.
    pub fn andymark_rs_755_125() -> Self {
        Self::new(
            12.0.volts(),
            0.28.newton_meters(),
            18.0.amps(),
            1.6.amps(),
            5800.0.rpm(),
        )
    }

    /// Return a gearbox of a Banebots RS755 motor.
    pub fn banebots_rs_755() -> Self {
        Self::new(
            12.0.volts(),
            0.72.newton_meters(),
            97.0.amps(),
            2.7.amps(),
            13050.0.rpm(),
        )
    }

    /// Return a gearbox of an Andymark 9015 motor.
    pub fn andymark_9015() -> Self {
        Self::new(
            12.0.volts(),
            0.36.newton_meters(),
            71.0.amps(),
            3.7.amps(),
            14270.0.rpm(),
        )
    }

    /// Return a gearbox of a Banebots RS550 motor.
    pub fn banebots_rs_550() -> Self {
        Self::new(
            12.0.volts(),
            0.38.newton_meters(),
            84.0.amps(),
            0.4.amps(),
            19000.0.rpm(),
        )
    }

    /// Return a gearbox of a NEO motor.
    pub fn neo() -> Self {
        Self::new(
            12.0.volts(),
            2.6.newton_meters(),
            105.0.amps(),
            1.8.amps(),
            5676.0.rpm(),
        )
    }

    /// Return a gearbox of a NEO 550 motor.
    pub fn neo_550() -> Self {
        Self::new(
            12.0.volts(),
            0.97.newton_meters(),
            100.0.amps(),
            1.4.amps(),
            11000.0.rpm(),
        )
    }

    /// Return a gearbox of a NEO Vortex motor.
    pub fn neo_vortex() -> Self {
        Self::new(
            12.0.volts(),
            3.6.newton_meters(),
            211.0.amps(),
            3.615.amps(),
            6784.0.rpm(),
        )
    }

    /// Return a gearbox of a Falcon 500 motor.
    pub fn falcon_500() -> Self {
        Self::new(
            12.0.volts(),
            4.69.newton_meters(),
            257.0.amps(),
            1.5.amps(),
            6380.0.rpm(),
        )
    }

    /// Return a gearbox of a Falcon 500 FOC motor.
    pub fn falcon_500_foc() -> Self {
        Self::new(
            12.0.volts(),
            5.84.newton_meters(),
            304.0.amps(),
            1.5.amps(),
            6080.0.rpm(),
        )
    }

    /// Return a gearbox of a Kraken X60 motor.
    pub fn kraken_x60() -> Self {
        Self::new(
            12.0.volts(),
            7.09.newton_meters(),
            366.0.amps(),
            2.0.amps(),
            6000.0.rpm(),
        )
    }

    /// Return a gearbox of a Kraken X60 FOC motor.
    pub fn kraken_x60_foc() -> Self {
        Self::new(
            12.0.volts(),
            9.37.newton_meters(),
            483.0.amps(),
            2.0.amps(),
            5800.0.rpm(),
        )
    }

    /// Return a gearbox of a Kraken X44 motor.
    pub fn kraken_x44() -> Self {
        Self::new(
            12.0.volts(),
            4.11.newton_meters(),
            279.0.amps(),
            2.0.amps(),
            7758.0.rpm(),
        )
    }

    /// Return a gearbox of a Kraken X44 FOC motor.
    pub fn kraken_x44_foc() -> Self {
        Self::new(
            12.0.volts(),
            5.01.newton_meters(),
            329.0.amps(),
            2.0.amps(),
            7368.0.rpm(),
        )
    }

    /// Construct a motor from a [`MotorType`].
    pub fn from_motor_type(motor: MotorType) -> Self {
        match motor {
            MotorType::Neo => Self::neo(),
            MotorType::Neo550 => Self::neo_550(),
            MotorType::NeoVortex => Self::neo_vortex(),
            MotorType::Falcon500 => Self::falcon_500(),
            MotorType::Falcon500FOC => Self::falcon_500_foc(),
            MotorType::KrakenX60 => Self::kraken_x60(),
            MotorType::KrakenX60FOC => Self::kraken_x60_foc(),
            MotorType::KrakenX44 => Self::kraken_x44(),
            MotorType::KrakenX44FOC => Self::kraken_x44_foc(),
            MotorType::CIM => Self::cim(),
            MotorType::MiniCIM => Self::mini_cim(),
            MotorType::Bag => Self::bag(),
            MotorType::Vex775Pro => Self::vex_755_pro(),
            MotorType::AndymarkRs775_125 => Self::andymark_rs_755_125(),
            MotorType::BanebotsRs775 => Self::banebots_rs_755(),
            MotorType::Andymark9015 => Self::andymark_9015(),
            MotorType::BanebotsRs550 => Self::banebots_rs_550(),
            MotorType::None => panic!("Cannot have None motor type."),
        }
    }

    /// Returns current drawn by the motor with the given velocity and input
    /// voltage.
    ///
    /// This function does not give the current drawn from the battery. To get
    /// the current drawn from the battery, multiply the output of this
    /// function by the duty cycle applied to the motor (`voltageInput /
    /// supplyvoltage`).
    pub fn current(&self, speed: AngularVelocity, input_voltage: Voltage) -> Current {
        -1.0 / self.kv / self.resistance * speed + 1.0 / self.resistance * input_voltage
    }

    /// Returns current drawn by the motor for a given torque.
    ///
    /// This function does not give the current drawn from the battery. To get
    /// the current drawn from the battery, multiply the output of this
    /// function by the duty cycle applied to the motor (`voltageInput /
    /// supplyvoltage`).
    pub fn torque_to_current(&self, torque: Torque) -> Current {
        torque / self.kt
    }

    /// Returns the torque produced by the motor with a given current.
    pub fn torque(&self, current: Current) -> Torque {
        let energy: Energy = current * self.kt;
        energy.value.newton_meters()
    }

    /// Returns the voltage provided to the motor for a given torque and
    /// angular velocity.
    pub fn voltage(&self, torque: Torque, speed: AngularVelocity) -> Voltage {
        1.0 / self.kv * speed + 1.0 / self.kt * self.resistance * torque
    }

    /// Returns the angular velocity produced by the motor with a given torque
    /// and input voltage.
    pub fn velocity(&self, torque: Torque, input_voltage: Voltage) -> AngularVelocity {
        let torque = torque.value.joules();
        let frequency =
            input_voltage * self.kv - 1.0 / self.kt * torque * self.resistance * self.kv;
        frequency.value.radians_per_second()
    }
}
