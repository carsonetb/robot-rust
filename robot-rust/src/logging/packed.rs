//! Contains the [`PackedStruct`] trait which is used for data that can be
//! packed onto a buffer of bytes, and some of its implementations.

use super::{AutoLog, Logger};
use crate::math::prelude::*;

/// Trait for data that can be packed onto a buffer of bytes.
pub trait PackedStruct: Sized {
    /// The name of the type that NetworkTables uses. This is often not the
    /// same as the type name in Rust.
    ///
    /// For example [`Vec2`] becomes `Translation2d`.
    const TYPE_NAME: &'static str;
    /// The layout of this data. A member types (and their member types) must
    /// be registered in the register function.
    ///
    /// See implementations of this trait for examples.
    const SCHEMA: &'static str;

    /// Register this type and all nested ones with the logger. This function is
    /// called once when the logger first sees the type.
    fn register(logger: &mut Logger);

    /// Pack this type into a buffer of bytes. This needs to be in the same
    /// order as the schema.
    fn pack(&self, buffer: &mut Vec<u8>);
}

macro_rules! impl_autologs {
    (
        $( $Type:ty ),*
    ) => {
        $(
            impl AutoLog for $Type {
                fn append_to(self, logger: &mut Logger, path: &str) {
                    logger.append_packed(path, self);
                }
            }

            impl AutoLog for Vec<$Type> {
                fn append_to(self, logger: &mut Logger, path: &str) {
                    logger.append_packed_slice(path, self.as_slice());
                }
            }

            impl<const N: usize> AutoLog for [$Type; N] {
                fn append_to(self, logger: &mut Logger, path: &str) {
                    logger.append_packed_slice(path, self.as_slice());
                }
            }

            impl AutoLog for &[$Type] {
                fn append_to(self, logger: &mut Logger, path: &str) {
                    logger.append_packed_slice(path, self);
                }
            }
        )*
    };
}

impl_autologs!(
    Rotation2D,
    Vec2,
    Pose2D,
    Twist2D,
    Quaternion,
    Rotation3D,
    Vec3,
    Pose3D,
    Twist3D,
    SwerveModuleVelocity
);
