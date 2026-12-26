//! Unit helpers.

pub use revolution_per_second_cubed_mod::revolution_per_second_cubed;
pub use revolution_per_second_squared_mod::revolution_per_second_squared;
use rpm::rpm as rpm_;
use std::marker::PhantomData;
pub use uom::si::acceleration::{
    foot_per_second_squared, meter_per_second_squared, standard_gravity,
};
pub use uom::si::angle::{degree, radian, revolution};
pub use uom::si::angular_acceleration::{degree_per_second_squared, radian_per_second_squared};
pub use uom::si::angular_jerk::{degree_per_second_cubed, radian_per_second_cubed};
pub use uom::si::angular_velocity::{degree_per_second, radian_per_second, revolution_per_second};
pub use uom::si::area::square_meter;
pub use uom::si::electric_current::{ampere, milliampere};
pub use uom::si::electric_potential::{millivolt, volt};
pub use uom::si::electrical_resistance::ohm;
pub use uom::si::energy::joule;
pub use uom::si::f64::{
    Acceleration, Angle, AngularAcceleration, AngularJerk, AngularVelocity, Area, ElectricCurrent,
    ElectricPotential, ElectricalResistance, Energy, Force, Frequency, Length, Mass,
    MomentOfInertia, ThermodynamicTemperature, Time, Torque, Velocity,
};
pub use uom::si::force::newton;
pub use uom::si::frequency::{hertz, millihertz};
pub use uom::si::length::{centimeter, foot, inch, meter, millimeter};
pub use uom::si::mass::{gram, kilogram, ounce, pound};
pub use uom::si::moment_of_inertia::kilogram_square_meter;
pub use uom::si::thermodynamic_temperature::{degree_celsius, degree_fahrenheit, kelvin};
use uom::si::time::nanosecond;
pub use uom::si::time::{microsecond, millisecond, minute, second};
pub use uom::si::torque::newton_meter;
pub use uom::si::velocity::{foot_per_second, inch_per_second, meter_per_second};
use uom::si::{Dimension, Quantity, Units};
use uom::typenum::*;

use crate::prelude::*;

#[allow(missing_docs)]
pub mod revolution_per_second_squared_mod {
    unit! {
        system: uom::si;
        quantity: uom::si::angular_acceleration;
        @revolution_per_second_squared: 6.283_185_5;
        "rev/s^2", "revolution per second squared", "revolutions per second squared";
    }
}

#[allow(missing_docs)]
pub mod revolution_per_second_cubed_mod {
    unit! {
        system: uom::si;
        quantity: uom::si::angular_jerk;
        @revolution_per_second_cubed: 6.283_185_5;
        "rev/s^3", "revolution per second cubed", "revolutions per second cubed";
    }
}

#[allow(missing_docs)]
pub mod rpm {
    unit! {
        system: uom::si;
        quantity: uom::si::angular_velocity;
        @rpm: 1.047_197_6E-1;
        "rpm", "rotation per minute", "rotations per minute";
    }
}

macro_rules! define_unit_helpers {
    (
        pub trait $TraitName:ident for $Type:ty {
            $(
                fn $method:ident -> $RetType:ident<$Unit:ident>;
            )+

            $(
                custom: {
                    $(
                        fn $custom_method:ident -> $CustomUnit:ident;
                    )+
                }
            )?
        }
    ) => {
        #[allow(missing_docs)]
        pub trait $TraitName {
            $(
                fn $method(self) -> $RetType;
            )+

            $($(
                fn $custom_method(self) -> $CustomUnit;
            )+)?
        }

        impl $TraitName for $Type {
            $(
                fn $method(self) -> $RetType {
                    $RetType::new::<$Unit>(self)
                }
            )+

            $($(
                fn $custom_method(self) -> $CustomUnit {
                    $CustomUnit {
                        dimension: PhantomData,
                        units: PhantomData,
                        value: self,
                    }
                }
            )+)?
        }
    };
}

/// Equivilant to [`ElectricPotential`].
pub type Voltage = ElectricPotential;
/// Equivilant to [`ElectricCurrent`].
pub type Amps = ElectricCurrent;
/// Equivilant to [`ElectricCurrent`].
pub type Current = ElectricCurrent;
/// Equivilant to [`ThermodynamicTemperature`].
pub type Temperature = ThermodynamicTemperature;
/// Equivilant to [`Area`].
pub type LengthSquared = Area;
/// Equivilant to [`ElectricalResistance`].
pub type Ohms = ElectricalResistance;

/// The motor velocity constant.
pub type MotorVelocityConstant =
    Quantity<uom::si::ISQ<N2, N1, P2, P1, Z0, Z0, Z0>, uom::si::SI<f64>, f64>;

/// The motor torque constant.
pub type MotorTorqueConstant =
    Quantity<uom::si::ISQ<P2, P1, N2, N1, Z0, Z0, Z0>, uom::si::SI<f64>, f64>;

define_unit_helpers! {
    pub trait UnitHelpers for f64 {
        fn meters -> Length<meter>;
        fn centimeters -> Length<centimeter>;
        fn millimeters -> Length<millimeter>;
        fn inches -> Length<inch>;
        fn feet -> Length<foot>;

        fn square_meters -> Area<square_meter>;

        fn seconds -> Time<second>;
        fn milliseconds -> Time<millisecond>;
        fn microseconds -> Time<microsecond>;
        fn nanoseconds -> Time<nanosecond>;
        fn minutes -> Time<minute>;

        fn radians -> Angle<radian>;
        fn rotations -> Angle<revolution>;
        fn degrees -> Angle<degree>;

        fn meters_per_second -> Velocity<meter_per_second>;
        fn feet_per_second -> Velocity<foot_per_second>;
        fn inches_per_second -> Velocity<inch_per_second>;

        fn rotations_per_second -> AngularVelocity<revolution_per_second>;
        fn radians_per_second -> AngularVelocity<radian_per_second>;
        fn degrees_per_second -> AngularVelocity<degree_per_second>;
        fn rpm -> AngularVelocity<rpm_>;

        fn meters_per_second_squared -> Acceleration<meter_per_second_squared>;
        fn feet_per_second_squared -> Acceleration<foot_per_second_squared>;
        fn gravities -> Acceleration<standard_gravity>;

        fn degrees_per_second_squared -> AngularAcceleration<degree_per_second_squared>;
        fn rotations_per_second_squared -> AngularAcceleration<revolution_per_second_squared>;
        fn radians_per_second_squared -> AngularAcceleration<radian_per_second_squared>;

        fn degrees_per_second_cubed -> AngularJerk<degree_per_second_cubed>;
        fn rotations_per_second_cubed -> AngularJerk<revolution_per_second_cubed>;
        fn radians_per_second_cubed -> AngularJerk<radian_per_second_cubed>;

        fn hertz -> Frequency<hertz>;
        fn millihertz -> Frequency<millihertz>;

        fn kilograms -> Mass<kilogram>;
        fn grams -> Mass<gram>;
        fn pounds -> Mass<pound>;
        fn ounces -> Mass<ounce>;

        fn newtons -> Force<newton>;

        fn volts -> ElectricPotential<volt>;
        fn millivolts -> ElectricPotential<millivolt>;

        fn amps -> ElectricCurrent<ampere>;
        fn milliamps -> ElectricCurrent<milliampere>;

        fn ohms -> ElectricalResistance<ohm>;

        fn kelvin -> ThermodynamicTemperature<kelvin>;
        fn celsius -> ThermodynamicTemperature<degree_celsius>;
        fn fahrenheit -> ThermodynamicTemperature<degree_fahrenheit>;

        fn kilogram_square_meters -> MomentOfInertia<kilogram_square_meter>;
        fn moment_of_inertia -> MomentOfInertia<kilogram_square_meter>;

        fn newton_meters -> Torque<newton_meter>;

        fn joules -> Energy<joule>;

        custom: {
            fn newton_meters_per_amp -> MotorTorqueConstant;
            fn radians_per_second_per_volt -> MotorVelocityConstant;
        }
    }
}

impl<D: ?Sized + Dimension, U: ?Sized + Units<f64>> AutoLog for Quantity<D, U, f64> {
    fn append_to(self, logger: &mut Logger, path: &str) {
        self.value.append_to(logger, path);
    }
}

/// Helper trait for linearizing angular values.
pub trait LinearizeHelpers: Sized {
    /// The linear type.
    type Output;

    /// Convert self to a linear value around a spool with a radius.
    fn to_linear(&self, radius: Length) -> Self::Output;
}

impl LinearizeHelpers for Angle {
    type Output = Length;

    fn to_linear(&self, radius: Length) -> Self::Output {
        (self.value * radius.value).meters()
    }
}

impl LinearizeHelpers for AngularVelocity {
    type Output = Velocity;

    fn to_linear(&self, radius: Length) -> Self::Output {
        (self.value * radius.value).meters_per_second()
    }
}

impl LinearizeHelpers for AngularAcceleration {
    type Output = Acceleration;

    fn to_linear(&self, radius: Length) -> Self::Output {
        (self.value * radius.value).meters_per_second_squared()
    }
}

/// Helper trait for angularizing linear values.
pub trait AngularizeHelpers: Sized {
    /// The angular type.
    type Output;

    /// Convert self to an angular value around a spool with a radius.
    fn to_angular(&self, radius: Length) -> Self::Output;
}

impl AngularizeHelpers for Length {
    type Output = Angle;

    fn to_angular(&self, radius: Length) -> Self::Output {
        (self.value / radius.value).radians()
    }
}

impl AngularizeHelpers for Velocity {
    type Output = AngularVelocity;

    fn to_angular(&self, radius: Length) -> Self::Output {
        (self.value / radius.value).radians_per_second()
    }
}

impl AngularizeHelpers for Acceleration {
    type Output = AngularAcceleration;

    fn to_angular(&self, radius: Length) -> Self::Output {
        (self.value / radius.value).radians_per_second_squared()
    }
}
