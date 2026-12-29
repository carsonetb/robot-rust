use std::fmt::Display;

use autocxx::WithinUniquePtr;
use cxx::CxxVector;
#[cfg(feature = "serde")]
use serde::Deserialize;

use crate::interface::Vision;
use crate::math::{Pose2D, Rotation2D};
use crate::units::*;
use crate::{ffi::limelight::*, math::Vec2};

pub use crate::ffi::limelight::{IMUData, RawDetection, RawFiducial, RawTarget};

macro_rules! limelight_functions {
    {
        $(
            $rust_name:ident -> $return:ident = $cxx_name:ident$(.$field:tt)?,
        )*
    } => {
        $(
            pub fn $rust_name(&self) -> $return {
                cxx::let_cxx_string!(name = self.name.clone());
                $cxx_name(&name)$(.$field)?
            }
        )*
    };
}

macro_rules! limelight_string_functions {
    {
        $(
            $rust_name:ident = $cxx_name:ident$(.$field:tt)?,
        )*
    } => {
        $(
            pub fn $rust_name(&self) -> String {
                cxx::let_cxx_string!(name = self.name.clone());
                $cxx_name(&name)$(.$field)?.to_string()
            }
        )*
    };
}

macro_rules! limelight_vec_functions {
    {
        $(
            $rust_name:ident<$item:ty> = $cxx_name:ident$(.$field:tt)?,
        )*
    } => {
        $(
            pub fn $rust_name(&self) -> Vec<$item> {
                cxx::let_cxx_string!(name = self.name.clone());
                $cxx_name(&name)$(.$field)?.into_iter().cloned().collect()
            }
        )*
    };
}

macro_rules! limelight_setter_functions {
    {
        $(
            $rust_name:ident$(($($param:ident: $param_type:ty),+))? = $cxx_name:ident$(($($pass:expr),+))?,
        )*
    } => {
        $(
            pub fn $rust_name(&mut self$(, $($param: $param_type),+)?) {
                cxx::let_cxx_string!(name = self.name.clone());
                $cxx_name(&name$(, $($pass),+)?);
            }
        )+
    };
}

pub struct Limelight {
    pub name: String,
    pub latest_timestamp: Time,
    pub latest_timestamp_mt2: Time,
}

impl Limelight {
    pub fn new(name: impl Into<String>) -> Self {
        Self {
            name: name.into(),
            latest_timestamp: 0.0.seconds(),
            latest_timestamp_mt2: 0.0.seconds(),
        }
    }

    limelight_functions! {
        get_tv -> bool = getTV,
        get_tx -> f64 = getTX,
        get_ty -> f64 = getTY,
        get_txnc -> f64 = getTXNC,
        get_tync -> f64 = getTYNC,
        get_ta -> f64 = getTA,
        get_target_count -> i32 = getTargetCount.0,
        get_classifier_class_index -> i32 = getClassifierClassIndex.0,
        get_detector_class_index -> i32 = getDetectorClassIndex.0,
        get_latency_pipeline -> f64 = getLatency_Pipeline,
        get_latency_capture -> f64 = getLatency_Capture,
        get_current_pipeline_index -> f64 = getCurrentPipelineIndex,
        get_fiducial_id -> f64 = getFiducialID,
        get_heartbeat -> f64 = getHeartbeat,
        get_imu_data -> IMUData = getIMUData,
    }

    limelight_string_functions! {
        get_classifier_class = getClassifierClass,
        get_detector_class = getDetectorClass,
        get_current_pipeline_type = getCurrentPipelineType,
        get_json_dump = getJSONDump,
        get_neural_class_id = getNeuralClassID,
    }

    limelight_vec_functions! {
        get_t2d_array<f64> = getT2DArray,
        get_botpose<f64> = getBotpose,
        get_botpose_wpired<f64> = getBotpose_wpiRed,
        get_botpose_wpiblue<f64> = getBotpose_wpiBlue,
        get_botpose_target_space<f64> = getBotpose_TargetSpace,
        get_camera_pose_target_space<f64> = getCameraPose_TargetSpace,
        get_camera_pose_robot_space<f64> = getCameraPose_RobotSpace,
        get_target_pose_camera_space<f64> = getTargetPose_CameraSpace,
        get_target_pose_robot_space<f64> = getTargetPose_RobotSpace,
        get_target_color<f64> = getTargetColor,
        get_corner_coordinates<f64> = getCornerCoordinates,
        get_raw_fiducials<RawFiducial> = getRawFiducials,
        get_raw_detections<RawDetection> = getRawDetections,
        get_raw_targets<RawTarget> = getRawTargets,
    }

    limelight_setter_functions! {
        set_pipeline_index(index: i32) = setPipelineIndex(autocxx::c_int(index)),
        set_priority_tag_id(id: i32) = setPriorityTagID(autocxx::c_int(id)),
        set_led_mode_pipeline_control = setLEDMode_PipelineControl,
        set_led_mode_force_blink = setLEDMode_ForceBlink,
        set_led_mode_force_on = setLEDMode_ForceOn,
        set_stream_mode_standard = setStreamMode_Standard,
        set_stream_mode_pip_main = setStreamMode_PiPMain,
        set_stream_mode_pip_secondary = setStreamMode_PiPSecondary,
        set_crop_window(x_min: f64, x_max: f64, y_min: f64, y_max: f64) = setCropWindow(x_min, x_max, y_min, y_max),
        set_robot_orientation(yaw: f64, yaw_rate: f64, pitch: f64, pitch_rate: f64, roll: f64, roll_rate: f64) = SetRobotOrientation(yaw, yaw_rate, pitch, pitch_rate, roll, roll_rate),
        set_robot_orientation_no_flush(yaw: f64, yaw_rate: f64, pitch: f64, pitch_rate: f64, roll: f64, roll_rate: f64) = SetRobotOrientation_NoFlush(yaw, yaw_rate, pitch, pitch_rate, roll, roll_rate),
        set_keystone(horizontal: f64, vertical: f64) = setKeystone(horizontal, vertical),
        set_imu_mode(mode: i32) = SetIMUMode(autocxx::c_int(mode)),
        set_imu_assist_alpha(alpha: f64) = SetIMUAssistAlpha(alpha),
        set_throttle(throttle: i32) = SetThrottle(autocxx::c_int(throttle)),
        set_fiducial_3d_offset(x: f64, y: f64, z: f64) = SetFiducial3DOffset(x, y, z),
        set_fiducial_downscaling_override(downscale: f64) = SetFiducialDownscalingOverride(downscale as f32),
        set_camera_pose_robot_space(forward: f64, side: f64, up: f64, roll: f64, pitch: f64, yaw: f64) = setCameraPose_RobotSpace(forward, side, up, roll, pitch, yaw),
        trigger_snapshot = triggerSnapshot,
        set_rewind_enabled(enabled: bool) = setRewindEnabled(enabled),
        trigger_rewind_capture(duration: f64) = triggerRewindCapture(duration),
        setup_port_forwarding = SetupPortForwarding,
    }

    pub fn get_raw_barcode_data(&self) -> Vec<String> {
        cxx::let_cxx_string!(name = self.name.clone());
        getRawBarcodeData(&name)
            .iter()
            .map(|s| s.to_string())
            .collect()
    }

    pub fn set_fiducial_id_filters_override(&mut self, valid_ids: &Vec<i32>) {
        cxx::let_cxx_string!(name = self.name.clone());
        let mut vector = CxxVector::new();
        for &id in valid_ids {
            vector.pin_mut().push(id as f64);
        }
        SetFiducialIDFiltersOverride(&name, &vector)
    }

    pub fn get_bot_pose_estimate_wpiblue(&self) -> LimelightPoseEstimate {
        cxx::let_cxx_string!(name = self.name.clone());
        LimelightPoseEstimate::from_cxx(
            getBotLimelightPoseEstimate_wpiBlue(&name).within_unique_ptr(),
        )
    }

    pub fn get_bot_pose_estimate_wpired(&self) -> LimelightPoseEstimate {
        cxx::let_cxx_string!(name = self.name.clone());
        LimelightPoseEstimate::from_cxx(
            getBotLimelightPoseEstimate_wpiRed(&name).within_unique_ptr(),
        )
    }

    pub fn get_bot_pose_estimate_wpiblue_megatag2(&self) -> LimelightPoseEstimate {
        cxx::let_cxx_string!(name = self.name.clone());
        LimelightPoseEstimate::from_cxx(
            getBotLimelightPoseEstimate_wpiBlue_MegaTag2(&name).within_unique_ptr(),
        )
    }

    pub fn get_bot_pose_estimate_wpired_megatag2(&self) -> LimelightPoseEstimate {
        cxx::let_cxx_string!(name = self.name.clone());
        LimelightPoseEstimate::from_cxx(
            getBotLimelightPoseEstimate_wpiRed_MegaTag2(&name).within_unique_ptr(),
        )
    }
}

impl Vision for Limelight {
    fn update_gyro_measurements(
        &mut self,
        yaw: Angle,
        pitch: Angle,
        roll: Angle,
        yaw_rate: AngularVelocity,
        pitch_rate: AngularVelocity,
        roll_rate: AngularVelocity,
    ) {
        self.set_robot_orientation(yaw, yaw_rate, pitch, pitch_rate, roll, roll_rate);
    }

    fn pose_absolute(&mut self) -> Option<LimelightPoseEstimate> {
        let estimate = self.get_bot_pose_estimate_wpiblue();
        if estimate.timestamp != self.latest_timestamp {
            self.latest_timestamp = estimate.timestamp;
            Some(estimate)
        } else {
            None
        }
    }

    fn pose_gyro_compensated(&mut self) -> Option<LimelightPoseEstimate> {
        let estimate = self.get_bot_pose_estimate_wpiblue_megatag2();
        if estimate.timestamp != self.latest_timestamp_mt2 {
            self.latest_timestamp_mt2 = estimate.timestamp;
            Some(estimate)
        } else {
            None
        }
    }
}

#[cfg(feature = "serde")]
#[derive(Deserialize)]
pub struct SerializedLimelight {
    name: String,
}

#[cfg(feature = "serde")]
impl<'de> Deserialize<'de> for Limelight {
    fn deserialize<D>(deserializer: D) -> Result<Self, D::Error>
    where
        D: serde::Deserializer<'de>,
    {
        let val = SerializedLimelight::deserialize(deserializer)?;
        Ok(Limelight::new(&val.name))
    }
}

#[derive(Default)]
pub struct LimelightPoseEstimate {
    pub pose: Pose2D,
    pub timestamp: Time,
    pub latency: Time,
    pub tag_count: i32,
    pub tag_span: Length,
    pub avg_tag_dist: Length,
    pub avg_tag_area: f64,
    pub raw_fiducials: Vec<RawFiducial>,
    pub is_megatag2: bool,
}

impl Display for LimelightPoseEstimate {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        writeln!(f, "Pose Estimate Information:")?;
        writeln!(f, "Timestamp (seconds): {}", self.timestamp.value)?;
        writeln!(f, "Latency: {} ms", self.latency.get::<millisecond>())?;
        writeln!(f, "Tag Count: {}", self.tag_count)?;
        writeln!(f, "Tag Span: {} meters", self.tag_span.value)?;
        writeln!(
            f,
            "Average Tag Distance: {} meters",
            self.avg_tag_dist.value
        )?;
        writeln!(f, "Average Tag Area: {}% of image", self.avg_tag_area)?;
        writeln!(f, "Is MegaTag2: {}", self.is_megatag2)?;
        writeln!(f)?;

        if self.raw_fiducials.is_empty() {
            writeln!(f, "No RawFiducials data available.")?;
            return Ok(());
        }

        writeln!(f, "Raw Fiducials Details:")?;
        for (i, fiducial) in self.raw_fiducials.iter().enumerate() {
            writeln!(f, " Fiducial #{}:", i + 1)?;
            writeln!(f, "  ID: {}", fiducial.id)?;
            writeln!(f, "  TXNC: {}", fiducial.txnc)?;
            writeln!(f, "  TYNC: {}", fiducial.tync)?;
            writeln!(f, "  TA: {}", fiducial.ta)?;
            writeln!(f, "  Distance to Camera: {} meters", fiducial.distToCamera)?;
            writeln!(f, "  Distance to Robot: {} meters", fiducial.distToRobot)?;
            writeln!(f, "  Ambiguity: {}", fiducial.ambiguity)?;
            writeln!(f)?;
        }

        Ok(())
    }
}

impl LimelightPoseEstimate {
    pub fn is_valid(&self) -> bool {
        !self.raw_fiducials.is_empty()
    }

    fn from_cxx(cxx: cxx::UniquePtr<crate::ffi::limelight::LimelightPoseEstimate>) -> Self {
        let ffi_pos = pose_estimate_pose2d(&cxx);
        Self {
            pose: Pose2D::new(
                Vec2::new(ffi_pos.x.meters(), ffi_pos.y.meters()),
                Rotation2D::new(ffi_pos.rot.radians()),
            ),
            timestamp: pose_estimate_timestamp(&cxx).seconds(),
            latency: cxx.latency().milliseconds(),
            tag_count: cxx.tagCount().0,
            tag_span: cxx.tagSpan().meters(),
            avg_tag_dist: cxx.avgTagDist().meters(),
            avg_tag_area: cxx.avgTagArea(),
            raw_fiducials: cxx.rawFiducials().into_iter().cloned().collect::<Vec<_>>(),
            is_megatag2: cxx.isMegaTag2(),
        }
    }
}

pub fn setup_port_forwaring_usb(usb_index: i32) {
    SetupPortForwardingUSB(autocxx::c_int(usb_index));
}
