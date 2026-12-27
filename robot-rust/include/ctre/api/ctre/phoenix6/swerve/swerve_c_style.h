/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _pose_t {
    double x;
    double y;
    double theta;
} pose_t;

typedef struct _chassis_velocities_t {
    double vx;
    double vy;
    double omega;
} chassis_velocities_t;

typedef struct _swerve_module_position_t {
    double distance;
    double angle;
} swerve_module_position_t;

typedef struct _swerve_module_velocity_t {
    double velocity;
    double angle;
} swerve_module_velocity_t;

typedef struct _swerve_drive_state_t {
    pose_t pose;
    chassis_velocities_t velocity;
    swerve_module_position_t *modulePositions;
    swerve_module_velocity_t *moduleVelocities;
    swerve_module_velocity_t *moduleTargets;
    double rawHeading;
    double timestamp;
    double odometryPeriod;
    int32_t successfulDaqs;
    int32_t failedDaqs;
} swerve_drive_state_t;

typedef struct _swerve_control_params_t {
    double kMaxSpeedMps;
    double operatorForwardDirection;
    chassis_velocities_t currentChassisVelocity;
    pose_t currentPose;
    double timestamp;
    double updatePeriod;
} swerve_control_params_t;

typedef struct _swerve_module_request_t {
    swerve_module_velocity_t velocity;
    double wheelForceFeedforwardX;
    double wheelForceFeedforwardY;
    int driveRequest;
    int steerRequest;
    double updatePeriod;
    bool enableFOC;
} swerve_module_request_t;

int c_ctre_phoenix6_swerve_create_drivetrain(void const *drivetrainConstantsPtr, void const *moduleConstantsArr, size_t numModules);
int c_ctre_phoenix6_swerve_create_drivetrain_with_freq(void const *drivetrainConstantsPtr,
        double odometryUpdateFreqHz, void const *moduleConstantsArr, size_t numModules);
int c_ctre_phoenix6_swerve_create_drivetrain_with_stddev(void const *drivetrainConstantsPtr,
        double odometryUpdateFreqHz, double odometryStandardDeviation[3], double visionStandardDeviation[3],
        void const *moduleConstantsArr, size_t numModules);
void c_ctre_phoenix6_swerve_destroy_drivetrain(int id);

bool c_ctre_phoenix6_swerve_drivetrain_is_on_can_fd(int id);
double c_ctre_phoenix6_swerve_drivetrain_get_odometry_frequency(int id);
bool c_ctre_phoenix6_swerve_drivetrain_is_odometry_valid(int id);
void c_ctre_phoenix6_swerve_drivetrain_set_control(int id, void *param, int32_t(*setControl)(void *param, swerve_control_params_t const *controlParams));
void c_ctre_phoenix6_swerve_drivetrain_get_state(int id, swerve_drive_state_t *state);
void c_ctre_phoenix6_swerve_drivetrain_register_telemetry(int id, void *param, void(*telemetryFunc)(void *param, swerve_drive_state_t const *state));
void c_ctre_phoenix6_swerve_drivetrain_set_drive_dynamic_current_limits(
        int id,
        bool enableDynamicStatorCurrentLimit,
        bool enableDynamicSupplyCurrentLimit,
        bool statorCurrentLimitEnable,
        bool supplyCurrentLimitEnable,
        double statorCurrentLimit,
        double supplyCurrentLimit,
        double supplyCurrentLowerLimit,
        double supplyCurrentLowerTime);
int32_t c_ctre_phoenix6_swerve_drivetrain_config_neutral_mode(int id, int neutralMode);
int32_t c_ctre_phoenix6_swerve_drivetrain_config_neutral_mode_with_timeout(int id, int neutralMode, double timeoutSeconds);
void c_ctre_phoenix6_swerve_drivetrain_tare_everything(int id);
void c_ctre_phoenix6_swerve_drivetrain_seed_field_centric(int id, double rotationRad);
void c_ctre_phoenix6_swerve_drivetrain_reset_pose(int id, double xMeters, double yMeters, double rotationRad);
void c_ctre_phoenix6_swerve_drivetrain_reset_translation(int id, double xMeters, double yMeters);
void c_ctre_phoenix6_swerve_drivetrain_reset_rotation(int id, double rotationRad);
void c_ctre_phoenix6_swerve_drivetrain_set_operator_forward_direction(int id, double rotationRad);
double c_ctre_phoenix6_swerve_drivetrain_get_operator_forward_direction(int id);
void c_ctre_phoenix6_swerve_drivetrain_add_vision_measurement(int id, double xMeters, double yMeters, double rotationRad, double timestampSeconds);
void c_ctre_phoenix6_swerve_drivetrain_add_vision_measurement_with_stddev(int id, double xMeters, double yMeters, double rotationRad,
        double timestampSeconds, double visionMeasurementStdDevs[3]);
void c_ctre_phoenix6_swerve_drivetrain_set_vision_measurement_stddevs(int id, double visionMeasurementStdDevs[3]);
void c_ctre_phoenix6_swerve_drivetrain_set_state_stddevs(int id, double stateStdDevs[3]);
bool c_ctre_phoenix6_swerve_drivetrain_sample_pose_at(int id, double timestampSeconds, pose_t *pose);

void c_ctre_phoenix6_swerve_drivetrain_odom_start(int id);
void c_ctre_phoenix6_swerve_drivetrain_odom_stop(int id);
void c_ctre_phoenix6_swerve_drivetrain_odom_set_thread_priority(int id, int priority);

void c_ctre_phoenix6_swerve_module_apply(int id, size_t idx, swerve_module_request_t const *moduleRequest);
void c_ctre_phoenix6_swerve_module_set_drive_dynamic_current_limits(
        int id, size_t idx,
        bool enableDynamicStatorCurrentLimit,
        bool enableDynamicSupplyCurrentLimit,
        bool statorCurrentLimitEnable,
        bool supplyCurrentLimitEnable,
        double statorCurrentLimit,
        double supplyCurrentLimit,
        double supplyCurrentLowerLimit,
        double supplyCurrentLowerTime);
int32_t c_ctre_phoenix6_swerve_module_config_neutral_mode(int id, size_t idx, int neutralMode);
int32_t c_ctre_phoenix6_swerve_module_config_neutral_mode_with_timeout(int id, size_t idx, int neutralMode, double timeoutSeconds);
swerve_module_position_t c_ctre_phoenix6_swerve_module_get_position(int id, size_t idx, bool refresh);
swerve_module_position_t c_ctre_phoenix6_swerve_module_get_cached_position(int id, size_t idx);
swerve_module_velocity_t c_ctre_phoenix6_swerve_module_get_current_velocity(int id, size_t idx);
swerve_module_velocity_t c_ctre_phoenix6_swerve_module_get_target_velocity(int id, size_t idx);
void c_ctre_phoenix6_swerve_module_reset_target_velocity(int id, size_t idx);
void c_ctre_phoenix6_swerve_module_reset_position(int id, size_t idx);

void const *c_ctre_phoenix6_swerve_create_drivetrain_constants(
        char const* network,
        int pigeonType,
        int pigeonId);
void *c_ctre_phoenix6_swerve_create_module_constants_arr(size_t numModules);
void c_ctre_phoenix6_swerve_set_module_constants(
        void *constantsArr,
        size_t moduleIdx,
        int steerMotorId,
        int driveMotorId,
        int encoderId,
        double encoderOffset_tr,
        double locationX_m,
        double locationY_m,
        bool driveMotorInverted,
        bool steerMotorInverted,
        bool encoderInverted,
        double driveMotorGearRatio,
        double steerMotorGearRatio,
        double couplingGearRatio,
        double wheelRadius_m,
        int steerMotorClosedLoopOutput,
        int driveMotorClosedLoopOutput,
        double slipCurrent_A,
        double speedAt12Volts_mps,
        int driveMotorType,
        int steerMotorType,
        int feedbackSource,
        double steerMotionMagicExpo_kV_V_per_tps,
        double steerMotionMagicExpo_kA_V_per_tr_per_s_sq,
        double steerInertia_kg_sq_m,
        double driveInertia_kg_sq_m,
        double steerFrictionVoltage_V,
        double driveFrictionVoltage_V);

void c_ctre_phoenix6_swerve_drivetrain_set_control_idle(
        int id);
int32_t c_ctre_phoenix6_swerve_request_apply_idle(
        int id);
void c_ctre_phoenix6_swerve_drivetrain_set_control_coast(
        int id);
int32_t c_ctre_phoenix6_swerve_request_apply_coast(
        int id);
void c_ctre_phoenix6_swerve_drivetrain_set_control_swerve_drive_brake(
        int id,
        int driveRequestType,
        int steerRequestType);
int32_t c_ctre_phoenix6_swerve_request_apply_swerve_drive_brake(
        int id,
        int driveRequestType,
        int steerRequestType);
void c_ctre_phoenix6_swerve_drivetrain_set_control_field_centric(
        int id,
        double velocityX_mps,
        double velocityY_mps,
        double rotationalRate_rad_per_s,
        double deadband_mps,
        double rotationalDeadband_rad_per_s,
        double centerOfRotationX,
        double centerOfRotationY,
        int driveRequestType,
        int steerRequestType,
        bool desaturateWheelVelocities,
        int forwardPerspective);
int32_t c_ctre_phoenix6_swerve_request_apply_field_centric(
        int id,
        double velocityX_mps,
        double velocityY_mps,
        double rotationalRate_rad_per_s,
        double deadband_mps,
        double rotationalDeadband_rad_per_s,
        double centerOfRotationX,
        double centerOfRotationY,
        int driveRequestType,
        int steerRequestType,
        bool desaturateWheelVelocities,
        int forwardPerspective);
void c_ctre_phoenix6_swerve_drivetrain_set_control_robot_centric(
        int id,
        double velocityX_mps,
        double velocityY_mps,
        double rotationalRate_rad_per_s,
        double deadband_mps,
        double rotationalDeadband_rad_per_s,
        double centerOfRotationX,
        double centerOfRotationY,
        int driveRequestType,
        int steerRequestType,
        bool desaturateWheelVelocities);
int32_t c_ctre_phoenix6_swerve_request_apply_robot_centric(
        int id,
        double velocityX_mps,
        double velocityY_mps,
        double rotationalRate_rad_per_s,
        double deadband_mps,
        double rotationalDeadband_rad_per_s,
        double centerOfRotationX,
        double centerOfRotationY,
        int driveRequestType,
        int steerRequestType,
        bool desaturateWheelVelocities);
void c_ctre_phoenix6_swerve_drivetrain_set_control_point_wheels_at(
        int id,
        double moduleDirection,
        int driveRequestType,
        int steerRequestType);
int32_t c_ctre_phoenix6_swerve_request_apply_point_wheels_at(
        int id,
        double moduleDirection,
        int driveRequestType,
        int steerRequestType);
void c_ctre_phoenix6_swerve_drivetrain_set_control_sys_id_swerve_translation(
        int id,
        double voltage_V);
int32_t c_ctre_phoenix6_swerve_request_apply_sys_id_swerve_translation(
        int id,
        double voltage_V);
void c_ctre_phoenix6_swerve_drivetrain_set_control_sys_id_swerve_rotation(
        int id,
        double rotationalRate_rad_per_s);
int32_t c_ctre_phoenix6_swerve_request_apply_sys_id_swerve_rotation(
        int id,
        double rotationalRate_rad_per_s);
void c_ctre_phoenix6_swerve_drivetrain_set_control_sys_id_swerve_steer_gains(
        int id,
        double voltage_V);
int32_t c_ctre_phoenix6_swerve_request_apply_sys_id_swerve_steer_gains(
        int id,
        double voltage_V);
void c_ctre_phoenix6_swerve_drivetrain_set_control_apply_robot_velocity(
        int id,
        double velocityVx,
        double velocityVy,
        double velocityOmega,
        double const *wheelForceFeedforwardsX_N_ptr,
        size_t wheelForceFeedforwardsX_N_cnt,
        double const *wheelForceFeedforwardsY_N_ptr,
        size_t wheelForceFeedforwardsY_N_cnt,
        double centerOfRotationX,
        double centerOfRotationY,
        int driveRequestType,
        int steerRequestType,
        bool desaturateWheelVelocities);
int32_t c_ctre_phoenix6_swerve_request_apply_apply_robot_velocity(
        int id,
        double velocityVx,
        double velocityVy,
        double velocityOmega,
        double const *wheelForceFeedforwardsX_N_ptr,
        size_t wheelForceFeedforwardsX_N_cnt,
        double const *wheelForceFeedforwardsY_N_ptr,
        size_t wheelForceFeedforwardsY_N_cnt,
        double centerOfRotationX,
        double centerOfRotationY,
        int driveRequestType,
        int steerRequestType,
        bool desaturateWheelVelocities);
void c_ctre_phoenix6_swerve_drivetrain_set_control_apply_field_velocity(
        int id,
        double velocityVx,
        double velocityVy,
        double velocityOmega,
        double const *wheelForceFeedforwardsX_N_ptr,
        size_t wheelForceFeedforwardsX_N_cnt,
        double const *wheelForceFeedforwardsY_N_ptr,
        size_t wheelForceFeedforwardsY_N_cnt,
        double centerOfRotationX,
        double centerOfRotationY,
        int driveRequestType,
        int steerRequestType,
        bool desaturateWheelVelocities,
        int forwardPerspective);
int32_t c_ctre_phoenix6_swerve_request_apply_apply_field_velocity(
        int id,
        double velocityVx,
        double velocityVy,
        double velocityOmega,
        double const *wheelForceFeedforwardsX_N_ptr,
        size_t wheelForceFeedforwardsX_N_cnt,
        double const *wheelForceFeedforwardsY_N_ptr,
        size_t wheelForceFeedforwardsY_N_cnt,
        double centerOfRotationX,
        double centerOfRotationY,
        int driveRequestType,
        int steerRequestType,
        bool desaturateWheelVelocities,
        int forwardPerspective);

#ifdef __cplusplus
}
#endif
