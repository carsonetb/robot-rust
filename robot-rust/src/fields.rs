//! Tools for getting information about the current field.

use autocxx::WithinUniquePtr;
use glam::{DQuat, EulerRot};

#[cfg(not(docsrs))]
use crate::ffi;
use crate::{
    docsrs_optional,
    math::{Pose3D, Rotation3D, Vec3},
    units::*,
};

/// Base resource directory for built-in field data.
pub const BASE_RESOURCE_DIR: &'static str = "/org/wpilib/fields/";

/// Built-in FIRST field identifier.
#[non_exhaustive]
#[allow(missing_docs)]
#[derive(Debug, Default, Clone, Copy, PartialEq, Eq, Hash)]
pub enum FieldID {
    Frc2018PowerUp = 0,
    Frc2019DeepSpace = 1,
    Frc2020InfiniteRecharge = 2,
    Frc2021Infiniterecharge = 3,
    Frc2021Barrel = 4,
    Frc2021Bounce = 5,
    Frc2021GalacticSearchA = 6,
    Frc2021GalacticSearchB = 7,
    Frc2021Slalom = 8,
    Frc2022RapidReact = 9,
    Frc2023ChargedUp = 10,
    Frc2024Crescendo = 11,
    Ftc2024_2025IntoTheDeep = 12,
    Frc2025ReefscapeWelded = 13,
    Frc2025ReefscapeAndyMark = 14,
    Frc2025_2026Decode = 15,
    Frc2026RebuiltWelded = 16,
    Frc2026RebuiltAndyMark = 17,
    #[default]
    Default,
}

impl FieldID {
    #[cfg(not(docsrs))]
    pub(crate) fn to_ffi(self) -> ffi::FieldId {
        match self {
            Self::Default => ffi::FieldId::DEFAULT_FIELD,
            other => ffi::FieldId(other as u32),
        }
    }
}

/// Field image metadata.
#[derive(Debug, Clone)]
pub struct FieldImage {
    /// The field image path.
    ///
    /// This should be relative to [`BASE_RESOURCE_DIR`].
    pub path: String,
    /// The top field boundary in image pixels.
    pub top: i32,
    /// The left field boundary in image pixels.
    pub left: i32,
    /// The bottom field boundary in image pixels.
    pub bottom: i32,
    /// The right field boundary in image pixels.
    pub right: i32,
}

impl FieldImage {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: cxx::UniquePtr<ffi::FieldImage>) -> Self {
        Self {
            path: ffi::field_image_get_path(&ffi).to_string(),
            top: ffi.GetTop().0,
            left: ffi.GetLeft().0,
            bottom: ffi.GetBottom().0,
            right: ffi.GetRight().0,
        }
    }
}

/// Represents a field tag's metadata.
#[derive(Debug, Clone)]
pub struct FieldTag {
    /// The tag's ID.
    pub id: i32,
    /// The tag's pose.
    pub pose: Pose3D,
}

impl FieldTag {
    #[cfg(not(docsrs))]
    pub(crate) fn from_ffi(ffi: &ffi::FieldTag) -> Self {
        Self {
            id: ffi.ID().0,
            pose: Pose3D::new(
                Vec3::new(
                    ffi::field_tag_get_origin_x(ffi).meters(),
                    ffi::field_tag_get_origin_y(ffi).meters(),
                    ffi::field_tag_get_origin_z(ffi).meters(),
                ),
                Rotation3D::from_quaternion(DQuat::from_euler(
                    EulerRot::XYZ,
                    ffi::field_tag_get_origin_angle_x(ffi),
                    ffi::field_tag_get_origin_angle_y(ffi),
                    ffi::field_tag_get_origin_angle_z(ffi),
                )),
            ),
        }
    }
}

/// Dimensions of the field.
#[derive(Debug, Clone, Copy)]
pub struct FieldDimensions {
    /// Field length, along the X axis.
    pub length: Length,
    /// Field width, along the Y axis.
    pub width: Length,
}

/// A FIRST field with optional field image metadata and optional tag poses.
///
/// Tag poses use the field coordinate system: the origin is at field center on
/// the floor, +X points toward the blue alliance wall, +Y points left when
/// facing +X, and +Z points up. A tag pose locates the center of the tag; zero
/// rotation is upright and faces +X. Positive yaw is counterclockwise viewed
/// from above.
#[derive(Debug, Clone)]
pub struct Field {
    /// The human-readable field name.
    pub name: String,
    /// The field season.
    pub season: String,
    /// The game name.
    pub game: String,
    /// If field image metadata.
    pub image: Option<FieldImage>,
    /// The length of the field.
    pub dimensions: FieldDimensions,
    /// The FIRST program.
    pub program: String,
    /// The JSON resource path for this field relative to
    pub resource_file: String,
    /// True if this field has tag metadata.
    pub has_tags: bool,
    /// A vector of all the [`FieldTag`]s used by this field.
    pub tags: Vec<FieldTag>,
    /// The origin used for tag pose transformation.
    pub origin: Pose3D,
}

impl Field {
    /// Gets a built-in field.
    pub fn new(field: FieldID) -> Self {
        docsrs_optional! {{
            let field = ffi::GetField(field.to_ffi()).within_unique_ptr();
            Self {
                name: ffi::field_get_name(&field).to_string(),
                season: ffi::field_get_season(&field).to_string(),
                game: ffi::field_get_game(&field).to_string(),
                image: if field.HasImage() {
                    Some(FieldImage::from_ffi(
                        ffi::field_get_image_unchecked(&field).within_unique_ptr(),
                    ))
                } else {
                    None
                },
                dimensions: FieldDimensions {
                    length: ffi::field_get_length(&field).meters(),
                    width: ffi::field_get_width(&field).meters(),
                },
                program: ffi::field_get_get_program(&field).to_string(),
                resource_file: ffi::field_get_resource_file(&field).to_string(),
                has_tags: field.HasTags(),
                tags: field
                    .GetTags()
                    .iter()
                    .map(|tag| FieldTag::from_ffi(tag))
                    .collect(),
                origin: Pose3D::new(
                    Vec3::new(
                        ffi::field_get_origin_x(&field).meters(),
                        ffi::field_get_origin_y(&field).meters(),
                        ffi::field_get_origin_z(&field).meters(),
                    ),
                    Rotation3D::from_quaternion(DQuat::from_euler(
                        EulerRot::XYZ,
                        ffi::field_get_origin_angle_x(&field),
                        ffi::field_get_origin_angle_y(&field),
                        ffi::field_get_origin_angle_z(&field),
                    )),
                ),
            }
        }}
    }
}

impl Default for Field {
    fn default() -> Self {
        Self::new(FieldID::default())
    }
}
