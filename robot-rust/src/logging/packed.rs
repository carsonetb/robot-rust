use super::{AutoLog, Logger};
use crate::math::prelude::*;

pub trait PackedStruct: Sized {
    const TYPE_NAME: &'static str;
    const SCHEMA: &'static str;

    fn register(logger: &mut Logger);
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
