use std::f64::consts::PI;

use robot_rust::{fields::FieldDimensions, prelude::*};

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum FlipperType {
    MirroredX,
    MirroredY,
    RotateAround,
}

impl FlipperType {
    pub fn flip_x(self, dimensions: FieldDimensions, x: Length) -> Length {
        match self {
            FlipperType::MirroredX => dimensions.length - x,
            FlipperType::MirroredY => x,
            FlipperType::RotateAround => dimensions.length - x,
        }
    }

    pub fn flip_y(self, dimensions: FieldDimensions, y: Length) -> Length {
        match self {
            FlipperType::MirroredX => y,
            FlipperType::MirroredY => dimensions.width - y,
            FlipperType::RotateAround => dimensions.width - y,
        }
    }

    pub fn flip_heading(self, heading: Angle) -> Angle {
        match self {
            FlipperType::MirroredX => PI.radians() - heading,
            FlipperType::MirroredY => -heading,
            FlipperType::RotateAround => PI.radians() + heading,
        }
    }
}

pub fn get_flipper_for_year(year: i32) -> FlipperType {
    match year {
        2022 => FlipperType::RotateAround,
        2023 => FlipperType::MirroredX,
        2024 => FlipperType::MirroredX,
        2025 => FlipperType::RotateAround,
        2026 => FlipperType::RotateAround,
        _ => FlipperType::RotateAround,
    }
}
