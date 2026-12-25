use crate::{prelude::*, sim::io::MotorType};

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
            MotorType::None => panic!("Library issue, cannot have None motor type."),
        }
    }

    pub fn current(&self, speed: AngularVelocity, input_voltage: Voltage) -> Current {
        -1.0 / self.kv / self.resistance * speed + 1.0 / self.resistance * input_voltage
    }

    pub fn torque_to_current(&self, torque: Torque) -> Current {
        torque / self.kt
    }

    pub fn torque(&self, current: Current) -> Torque {
        let energy: Energy = current * self.kt;
        energy.value.newton_meters()
    }

    pub fn voltage(&self, torque: Torque, speed: AngularVelocity) -> Voltage {
        1.0 / self.kv * speed + 1.0 / self.kt * self.resistance * torque
    }

    pub fn speed(&self, torque: Torque, input_voltage: Voltage) -> AngularVelocity {
        let torque = torque.value.joules();
        let frequency =
            input_voltage * self.kv - 1.0 / self.kt * torque * self.resistance * self.kv;
        frequency.value.radians_per_second()
    }
}
