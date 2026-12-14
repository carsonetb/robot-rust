use crate::ffi::limelight::*;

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

pub struct Limelight {
    pub name: String,
}

impl Limelight {
    pub fn new(name: impl Into<String>) -> Self {
        Self { name: name.into() }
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
    }

    pub fn get_raw_barcode_data(&self) -> Vec<String> {
        cxx::let_cxx_string!(name = self.name.clone());
        getRawBarcodeData(&name)
            .iter()
            .map(|s| s.to_string())
            .collect()
    }
}
