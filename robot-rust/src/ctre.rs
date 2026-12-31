//! Wrappers for Cross The Road Electronics (CTRE) devices.
//!
//! This module has a seperate prelude that you can import with:
//!
//! ```
//! use robot_rust::ctre::prelude::*;
//! ```
//!
//! ## Currently supported devices
//!
//! * [KrakenX60], [KrakenX44], and [Falcon500] via the [TalonFX] motor
//!   controller (configs incomplete).
//! * [CANCoder] motor encoder.
//! * [Pigeon2] gyro.
#![allow(missing_docs)]

use autocxx::WithinUniquePtr;
#[cfg(feature = "experimental")]
use std::cell::RefCell;
use std::ffi::CStr;
use std::fmt::Display;
use std::pin::Pin;
#[cfg(feature = "experimental")]
use std::rc::Rc;

#[cfg(not(docsrs))]
use crate::ffi::ctre as ffi;
#[cfg(feature = "experimental")]
use crate::interface::{Gyro, MotorController, MotorEncoder, SetpointController};
use crate::prelude::*;
use crate::sim::io::MotorType;

use prelude::*;

pub mod configuration;
pub mod control;
pub mod enums;
pub mod prelude;

/// A KrakenX60 motor controller, equivilant to [TalonFX].
pub type KrakenX60 = TalonFX;
/// A KrakenX44 motor controller, equivilant to [TalonFX].
pub type KrakenX44 = TalonFX;
/// A Falcon500 motor controller, equivilant to [TalonFX].
pub type Falcon500 = TalonFX;

/// Possible states of the CAN bus.
#[non_exhaustive]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum CANState {
    /// The controller is in normal operation.
    ErrorActive,
    /// The controller has detected errors and is approaching the
    /// [`CANState::ErrorPassive`] state.
    ErrorWarning,
    /// The controller is in the "Error Passive" state and has detected many
    /// errors.
    ErrorPassive,
    /// The controller is in the "Bus Off" state after detecting too many
    /// errors.
    BusOff,
    /// The controller has been manually stopped.
    Stopped,
    /// The controller has entered low-power sleep mode.
    Sleeping,
    /// Invalid/default CANBus state.
    Other,
}

impl CANState {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: &ffi::CANState) -> Self {
        match ffi.value {
            0 => Self::ErrorActive,
            1 => Self::ErrorWarning,
            2 => Self::ErrorPassive,
            3 => Self::BusOff,
            4 => Self::Stopped,
            5 => Self::Sleeping,
            _ => Self::Other,
        }
    }
}

/// Contains status information about a CAN bus.
#[non_exhaustive]
#[allow(missing_docs)]
#[derive(Debug, Clone)]
pub struct CANBusStatus {
    /// Status code response of getting the data.
    pub status: StatusCode,
    /// CAN bus utilization from 0.0 to 1.0.
    pub bus_utilization: f64,
    pub bus_error_count: u32,
    pub arbitration_lost_count: u32,
    pub restart_count: u32,
    pub bus_off_count: u32,
    /// Transmit buffer full count.
    pub tx_full_count: u32,
    /// Receive error counter.
    pub rec: u16,
    /// Transmit error counter.
    pub tec: u16,
    pub state: CANState,
}

impl CANBusStatus {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: cxx::UniquePtr<ffi::CANBusStatus>) -> Self {
        Self {
            status: StatusCode::new(ffi.Status().clone()),
            bus_utilization: ffi::can_bus_status_bus_utilization(&ffi),
            bus_error_count: ffi.BusErrorCount(),
            arbitration_lost_count: ffi.ArbitrationLostCount(),
            restart_count: ffi.RestartCount(),
            bus_off_count: ffi.BusOffCount(),
            tx_full_count: ffi.TxFullCount(),
            rec: ffi.REC(),
            tec: ffi.TEC(),
            state: CANState::from_ffi(ffi.State()),
        }
    }
}

/// Class for getting information about an available CAN bus.
pub struct CANBus {
    #[cfg(not(docsrs))]
    bus: cxx::UniquePtr<ffi::CANBus>,
}

impl CANBus {
    /// Creates a new CAN bus with the given name. Possible names are:
    ///
    /// - CANivore name or serial number
    /// - SocketCAN interface (non-FRC Linux only)
    /// - "*" for any CANivore seen by the program
    /// - empty string (default) to select the default for the system:
    ///     - "can0" on Linux
    ///     - "*" on Windows
    pub fn new(name: &'static str) -> Self {
        Self {
            bus: ffi::CANBus::new(name).within_unique_ptr(),
        }
    }

    /// Get the name used to construct this CAN bus.
    pub fn name(&self) -> String {
        ffi::can_bus_get_name(&self.bus).to_string()
    }

    /// Gets whether the CAN bus is a CAN FD network.
    pub fn is_network_fd(&self) -> bool {
        self.bus.IsNetworkFD()
    }

    /// Gets the status of the CAN bus, including the bus utilization and error
    /// counters.
    ///
    /// This can block for up to 1ms.
    pub fn status(&self) -> CANBusStatus {
        CANBusStatus::from_ffi(self.bus.GetStatus().within_unique_ptr())
    }
}

impl Default for CANBus {
    fn default() -> Self {
        Self {
            bus: ffi::CANBus::new_omit1().within_unique_ptr(),
        }
    }
}

impl From<&'static str> for CANBus {
    fn from(value: &'static str) -> Self {
        Self::new(value)
    }
}

/// The status returned by some functions.
#[derive(Debug, Clone)]
pub struct StatusCode {
    #[cfg(not(docsrs))]
    status: ffi::StatusCode,
}

#[allow(missing_docs)]
impl StatusCode {
    #[cfg(not(docsrs))]
    pub(crate) fn new(status: ffi::StatusCode) -> Self {
        Self { status }
    }

    pub fn is_error(&self) -> bool {
        self.status.IsError()
    }

    pub fn is_warning(&self) -> bool {
        self.status.IsWarning()
    }

    pub fn is_ok(&self) -> bool {
        self.status.IsOK()
    }

    pub fn get_name(&self) -> &'static str {
        let name = self.status.GetName();
        let name = unsafe { CStr::from_ptr(name) };
        name.to_str().unwrap()
    }

    pub fn get_description(&self) -> &'static str {
        let name = self.status.GetDescription();
        let name = unsafe { CStr::from_ptr(name) };
        name.to_str().unwrap()
    }

    /// Returns Ok if the status is a warning or ok, and an Err if the status
    /// is an error.
    pub fn result(self) -> Result<(), StatusCode> {
        if self.is_error() { Err(self) } else { Ok(()) }
    }

    /// Returns Ok(T) if the status is a warning or ok, and an Err if the status
    /// is an error.
    pub fn result_with<T>(self, with: T) -> Result<T, StatusCode> {
        if self.is_error() { Err(self) } else { Ok(with) }
    }
}

impl Display for StatusCode {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "{}: {}", self.get_name(), self.get_description())
    }
}

#[derive(Debug, Default, Clone, Copy)]
pub enum TalonFXMotorType {
    #[default]
    KrakenX60,
    KrakenX60FOC,
    KrakenX44,
    KrakenX44FOC,
}

/// Wrapper for any motor powered by the TalonFX system.
#[allow(unused)]
pub struct TalonFX {
    bus: String,
    id: i32,
    motor_type: MotorType,
    gearing: f64,
    moi: MomentOfInertia,
    #[cfg(not(docsrs))]
    motor: cxx::UniquePtr<ffi::talon::TalonFX>,
    stored_position: Angle,
    stored_velocity: AngularVelocity,
    stored_acceleration: AngularAcceleration,
    velocity: VelocityVoltage,
    position: PositionVoltage,
}

impl TalonFX {
    /// Create a new motor object. Specify the CAN ID and the CAN bus of the
    /// motor.
    pub fn new(id: i32, bus: impl Into<CANBus>) -> Self {
        let bus = bus.into();
        let name = bus.name();
        let motor = ffi::talon::TalonFX::new(autocxx::c_int(id), bus.bus).within_unique_ptr();

        Self {
            id,
            bus: name,
            motor,
            motor_type: MotorType::KrakenX60,
            gearing: 1.0,
            moi: 1.0.moment_of_inertia(),
            stored_position: 0.0.degrees(),
            stored_velocity: 0.0.degrees_per_second(),
            stored_acceleration: 0.0.degrees_per_second_squared(),
            velocity: VelocityVoltage::new(0.0.radians_per_second()),
            position: PositionVoltage::new(0.0.radians()),
        }
    }

    /// Provide simulation parameters. This is necessary to call for simulation.
    /// Does nothing when running on the roboRIO.
    pub fn with_simulation_params(
        #[allow(unused)] mut self,
        #[allow(unused)] motor_type: TalonFXMotorType,
        #[allow(unused)] gearing: f64,
        #[allow(unused)] moi: MomentOfInertia,
    ) -> Self {
        #[cfg(simulation)]
        {
            let _ = self.simulator().SetMotorType(match motor_type {
                TalonFXMotorType::KrakenX44 => ffi::sim::TalonFXSimState_MotorType::KrakenX44,
                TalonFXMotorType::KrakenX44FOC => ffi::sim::TalonFXSimState_MotorType::KrakenX44,
                TalonFXMotorType::KrakenX60 => ffi::sim::TalonFXSimState_MotorType::KrakenX60,
                TalonFXMotorType::KrakenX60FOC => ffi::sim::TalonFXSimState_MotorType::KrakenX60,
            });
            self.motor_type = match motor_type {
                TalonFXMotorType::KrakenX44 => MotorType::KrakenX44,
                TalonFXMotorType::KrakenX44FOC => MotorType::KrakenX44,
                TalonFXMotorType::KrakenX60 => MotorType::KrakenX60,
                TalonFXMotorType::KrakenX60FOC => MotorType::KrakenX60,
            };
            self.gearing = gearing;
            self.moi = moi;
        }
        self
    }

    fn update_stored(&mut self) {
        self.stored_position = self.get_position_direct();
        self.stored_velocity = self.get_velocity_direct();
        self.stored_acceleration = self.get_acceleration_direct();
    }

    /// Allows the motor to simulate when running in simulation mode. This
    /// function does nothing when running on the roboRIO and can be called at
    /// no performance cost.
    pub fn simulate(&mut self) {
        #[cfg(simulation)]
        {
            let mut inputs = SimulatorInputs::get();
            let mut outputs = SimulatorOutputs::get();

            let inputs = inputs.motor(self.bus, self.id);
            inputs.motor_type = self.motor_type;
            inputs.gearing = self.gearing;
            inputs.moi = self.moi;
            inputs.applied_voltage = ffi::sim::talonfx_get_voltage(self.motor.pin_mut()).volts();
            inputs.torque_current =
                ffi::sim::talonfx_get_torque_current(self.motor.pin_mut()).amps();

            let outputs = outputs.motor(self.bus, self.id);
            ffi::sim::talonfx_set_physics(
                self.motor.pin_mut(),
                outputs.supply_voltage.value,
                outputs.position.get::<revolution>() / self.gearing,
                outputs.velocity.get::<revolution_per_second>(),
            );
        }
        self.update_stored();
    }

    pub fn configurator(&'_ mut self) -> TalonFXConfigurator<'_> {
        TalonFXConfigurator::new(ffi::talon::get_configurator(self.motor.pin_mut()))
    }

    /// Set the speed of the motor. The range is -1.0 to 1.0. Alternatively,
    /// you can use the `set_voltage` function to specify the exact voltage.
    pub fn set(&mut self, speed: f64) {
        ffi::talon::set(self.motor.pin_mut(), speed);
        self.update_stored();
    }

    /// Supply a voltage to the motor. This should generally be somewheremewhere
    /// from -12.0 volts to 12.0 volts.
    pub fn set_voltage(&mut self, voltage: ElectricPotential) {
        ffi::talon::set_voltage(self.motor.pin_mut(), voltage.get::<volt>());
        self.update_stored();
    }

    /// Set this motor to use a MotionMagic controller.
    pub fn set_motionmagic_voltage(&mut self, control: &MotionMagicVoltage) {
        ffi::talon::set_motionmagic_voltage(self.motor.pin_mut(), control.to_ffi().pin_mut());
        self.update_stored();
    }

    pub fn set_velocity_voltage(&mut self, control: &mut VelocityVoltage) {
        ffi::talon::set_velocity_voltage(self.motor.pin_mut(), control.get_ffi().pin_mut());
        self.update_stored();
    }

    pub fn set_velocity_voltage_value(&mut self, control: AngularVelocity) {
        self.velocity.velocity = control;
        ffi::talon::set_velocity_voltage(self.motor.pin_mut(), self.velocity.get_ffi().pin_mut());
        self.update_stored();
    }

    pub fn set_position_voltage(&mut self, control: &mut PositionVoltage) {
        ffi::talon::set_position_voltage(self.motor.pin_mut(), control.get_ffi().pin_mut());
        self.update_stored();
    }

    pub fn set_position_voltage_value(&mut self, control: Angle) {
        self.position.position = control;
        ffi::talon::set_position_voltage(self.motor.pin_mut(), self.position.get_ffi().pin_mut());
        self.update_stored();
    }

    /// Resets the position of the encoder on this motor.
    pub fn set_position(&mut self, position: Angle) -> StatusCode {
        StatusCode::new(ffi::talon::set_position(
            self.motor.pin_mut(),
            position.get::<revolution>(),
        ))
    }

    /// Get the current set speed of the motor controller. The value returned
    /// will be between -1.0 and 1.0.
    pub fn get_duty_cycle(&mut self) -> f64 {
        ffi::talon::get_duty_cycle(self.motor.pin_mut())
    }

    pub fn get_position_direct(&mut self) -> Angle {
        ffi::talon::get_position(self.motor.pin_mut()).rotations()
    }

    /// This value was only updated during the last call to `set_*` or
    /// `simulate`. If you want to get a more time-precise position, use
    /// `get_position_direct`.
    pub fn get_position(&self) -> Angle {
        self.stored_position
    }

    pub fn get_velocity_direct(&mut self) -> AngularVelocity {
        ffi::talon::get_velocity(self.motor.pin_mut()).rotations_per_second()
    }

    /// This value was only updated during the last call to `set_*` or
    /// `simulate`. If you want to get a more time-precise velocity, use
    /// `get_velocity_direct`.
    pub fn get_velocity(&self) -> AngularVelocity {
        self.stored_velocity
    }

    pub fn get_acceleration_direct(&mut self) -> AngularAcceleration {
        ffi::talon::get_acceleration(self.motor.pin_mut()).rotations_per_second_squared()
    }

    /// This value was only updated during the last call to `set_*` or
    /// `simulate`. If you want to get a more time-precise acceleration, use
    /// `get_acceleration_direct`.
    pub fn get_acceleration(&self) -> AngularAcceleration {
        self.stored_acceleration
    }

    /// Stops applying voltage to the motor, but leaves it free-spinning.
    pub fn coast(&mut self) {
        ffi::talon::coast(self.motor.pin_mut())
    }

    /// Brake mode.
    pub fn neutral(&mut self) {
        ffi::talon::neutral(self.motor.pin_mut())
    }

    #[allow(unused)]
    #[cfg(not(docsrs))]
    fn simulator(&mut self) -> Pin<&mut ffi::sim::TalonFXSimState> {
        ffi::sim::talonfx_sim_state(self.motor.pin_mut())
    }
}

#[cfg(feature = "experimental")]
impl MotorController for TalonFX {
    fn set(&mut self, speed: f64) {
        self.set(speed);
    }

    fn set_voltage(&mut self, voltage: Voltage) {
        self.set_voltage(voltage);
    }

    fn get(&mut self) -> f64 {
        self.get_duty_cycle()
    }
}

#[cfg(feature = "experimental")]
impl MotorEncoder for TalonFX {
    fn get_position(&mut self) -> Angle {
        self.get_position_direct()
    }

    fn get_velocity(&mut self) -> AngularVelocity {
        self.get_velocity_direct()
    }
}

#[cfg(feature = "experimental")]
impl SetpointController<Angle> for TalonFX {
    fn set_target(&mut self, target: Angle) {
        self.set_position_voltage_value(target);
    }
}

#[cfg(feature = "experimental")]
impl SetpointController<Rotation2D> for TalonFX {
    fn set_target(&mut self, target: Rotation2D) {
        self.set_position_voltage_value(target.value);
    }
}

#[cfg(feature = "experimental")]
impl SetpointController<AngularVelocity> for TalonFX {
    fn set_target(&mut self, target: AngularVelocity) {
        self.set_velocity_voltage_value(target);
    }
}

#[cfg(feature = "experimental")]
impl MotorController for Rc<RefCell<TalonFX>> {
    fn set(&mut self, speed: f64) {
        self.borrow_mut().set(speed);
    }

    fn set_voltage(&mut self, voltage: Voltage) {
        self.borrow_mut().set_voltage(voltage);
    }

    fn get(&mut self) -> f64 {
        self.borrow_mut().get()
    }
}

#[cfg(feature = "experimental")]
impl MotorEncoder for Rc<RefCell<TalonFX>> {
    fn get_position(&mut self) -> Angle {
        self.borrow_mut().get_position_direct()
    }

    fn get_velocity(&mut self) -> AngularVelocity {
        self.borrow_mut().get_velocity_direct()
    }
}

#[cfg(feature = "experimental")]
impl SetpointController<Angle> for Rc<RefCell<TalonFX>> {
    fn set_target(&mut self, target: Angle) {
        self.borrow_mut().set_position_voltage_value(target);
    }
}

#[cfg(feature = "experimental")]
impl SetpointController<Rotation2D> for Rc<RefCell<TalonFX>> {
    fn set_target(&mut self, target: Rotation2D) {
        self.borrow_mut().set_position_voltage_value(target.value);
    }
}

#[cfg(feature = "experimental")]
impl SetpointController<AngularVelocity> for Rc<RefCell<TalonFX>> {
    fn set_target(&mut self, target: AngularVelocity) {
        self.borrow_mut().set_velocity_voltage_value(target);
    }
}

/// A CAN based magnetic encoder that provides absolute and relative position
/// along with filtered velocity.
///
/// ## Bound code
///
/// This type contains bound code, safety of some functions is not guaranteed.
pub struct CANCoder {
    #[cfg(not(docsrs))]
    coder: cxx::UniquePtr<ffi::cancoder::CANcoder>,
}

impl CANCoder {
    pub fn new(id: i32, bus: impl Into<CANBus>) -> Self {
        Self {
            coder: ffi::cancoder::CANcoder::new(autocxx::c_int(id), bus.into().bus)
                .within_unique_ptr(),
        }
    }

    pub fn configurator(&'_ mut self) -> CANCoderConfigurator<'_> {
        CANCoderConfigurator::new(ffi::cancoder::get_configurator(self.coder.pin_mut()))
    }

    pub fn get_position(&mut self, refresh: bool) -> Angle {
        ffi::cancoder::get_position(self.coder.pin_mut(), refresh).rotations()
    }

    pub fn get_absolute_position(&mut self, refresh: bool) -> Angle {
        ffi::cancoder::get_absolute_position(self.coder.pin_mut(), refresh).rotations()
    }

    pub fn get_position_since_boot(&mut self, refresh: bool) -> Angle {
        ffi::cancoder::get_position_since_boot(self.coder.pin_mut(), refresh).rotations()
    }

    pub fn get_velocity(&mut self, refresh: bool) -> AngularVelocity {
        ffi::cancoder::get_velocity(self.coder.pin_mut(), refresh).rotations_per_second()
    }

    pub fn get_unfiltered_velocity(&mut self, refresh: bool) -> AngularVelocity {
        ffi::cancoder::get_unfiltered_velocity(self.coder.pin_mut(), refresh).rotations_per_second()
    }

    pub fn get_supply_voltage(&mut self, refresh: bool) -> ElectricPotential {
        ffi::cancoder::get_velocity(self.coder.pin_mut(), refresh).volts()
    }

    pub fn set_position(&mut self, angle: Angle) -> StatusCode {
        StatusCode::new(ffi::cancoder::set_position(
            self.coder.pin_mut(),
            angle.get::<revolution>(),
        ))
    }
}

#[cfg(feature = "experimental")]
impl MotorEncoder for CANCoder {
    fn get_position(&mut self) -> Angle {
        self.get_position(true)
    }

    fn get_velocity(&mut self) -> AngularVelocity {
        self.get_velocity(true)
    }
}

pub struct Pigeon2 {
    #[allow(unused)]
    bus: String,
    #[allow(unused)]
    id: i32,
    #[cfg(not(docsrs))]
    gyro: cxx::UniquePtr<ffi::pigeon2::Pigeon2>,
}

impl Pigeon2 {
    pub fn new(id: i32, bus: impl Into<CANBus>) -> Self {
        let bus = bus.into();
        Self {
            bus: bus.name(),
            id,
            // TODO: Deprecated CANBus string intialization.
            #[allow(deprecated)]
            gyro: ffi::pigeon2::Pigeon2::new(autocxx::c_int(id), bus.bus).within_unique_ptr(),
        }
    }

    /// Allows the gyro to simulate when running in simulation mode. This
    /// function does nothing when running on the roboRIO and can be called at
    /// no performance cost.
    pub fn simulate(&mut self) {
        #[cfg(simulation)]
        {
            let mut inputs = SimulatorInputs::get();
            let mut outputs = SimulatorOutputs::get();

            let outputs = outputs.gyro(self.bus, self.id);
            ffi::sim::pigeon2_set_physics(
                self.gyro.pin_mut(),
                outputs.supply_voltage.value,
                outputs.xvel.get::<degree_per_second>(),
                outputs.yvel.get::<degree_per_second>(),
                outputs.zvel.get::<degree_per_second>(),
            );

            let inputs = inputs.gyro(self.bus, self.id);
            inputs.gyro_type = GyroType::Pigeon2;
        }
    }

    pub fn configurator(&'_ mut self) -> Pigeon2Configurator<'_> {
        Pigeon2Configurator::new(ffi::pigeon2::get_configurator(self.gyro.pin_mut()))
    }

    pub fn get_yaw(&mut self) -> Angle {
        ffi::pigeon2::get_yaw(self.gyro.pin_mut()).degrees()
    }

    pub fn get_pitch(&mut self) -> Angle {
        ffi::pigeon2::get_pitch(self.gyro.pin_mut()).degrees()
    }

    pub fn get_roll(&mut self) -> Angle {
        ffi::pigeon2::get_roll(self.gyro.pin_mut()).degrees()
    }

    pub fn get_temperature(&mut self) -> ThermodynamicTemperature {
        ffi::pigeon2::get_temperature(self.gyro.pin_mut()).celsius()
    }

    pub fn get_acceleration_x(&mut self) -> Acceleration {
        ffi::pigeon2::get_acceleration_x(self.gyro.pin_mut()).meters_per_second_squared()
    }

    pub fn get_acceleration_y(&mut self) -> Acceleration {
        ffi::pigeon2::get_acceleration_y(self.gyro.pin_mut()).meters_per_second_squared()
    }

    pub fn get_acceleration_z(&mut self) -> Acceleration {
        ffi::pigeon2::get_acceleration_z(self.gyro.pin_mut()).meters_per_second_squared()
    }

    pub fn get_velocity_z_world(&mut self) -> AngularVelocity {
        ffi::pigeon2::get_velocity_z_world(self.gyro.pin_mut()).degrees_per_second()
    }

    pub fn get_velocity_z_device(&mut self) -> AngularVelocity {
        ffi::pigeon2::get_velocity_z_device(self.gyro.pin_mut()).degrees_per_second()
    }

    pub fn get_supply_voltage(&mut self) -> ElectricPotential {
        ffi::pigeon2::get_supply_voltage(self.gyro.pin_mut()).volts()
    }

    pub fn set_yaw(&mut self, yaw: Angle) -> StatusCode {
        StatusCode::new(ffi::pigeon2::set_yaw(
            self.gyro.pin_mut(),
            yaw.get::<degree>(),
        ))
    }
}

#[cfg(feature = "experimental")]
impl Gyro for Pigeon2 {
    fn get_yaw(&mut self) -> Angle {
        self.get_yaw()
    }

    fn get_pitch(&mut self) -> Angle {
        self.get_pitch()
    }

    fn get_roll(&mut self) -> Angle {
        self.get_roll()
    }

    fn get_yaw_rate(&mut self) -> AngularVelocity {
        self.get_velocity_z_world()
    }

    fn get_pitch_rate(&mut self) -> AngularVelocity {
        0.0.radians_per_second() // TODO
    }

    fn get_roll_rate(&mut self) -> AngularVelocity {
        0.0.radians_per_second() // TODO
    }

    fn set_yaw(&mut self, yaw: Angle) {
        self.set_yaw(yaw);
    }
}
