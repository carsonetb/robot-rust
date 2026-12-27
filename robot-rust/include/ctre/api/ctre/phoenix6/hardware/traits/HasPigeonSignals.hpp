/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/controls/ControlRequest.hpp"
#include "ctre/phoenix6/signals/SpnEnums.hpp"
#include "ctre/phoenix6/StatusSignal.hpp"
#include "ctre/phoenix6/hardware/traits/CommonDevice.hpp"

#include <wpi/units/acceleration.hpp>
#include <wpi/units/angle.hpp>
#include <wpi/units/angular_velocity.hpp>
#include <wpi/units/dimensionless.hpp>
#include <wpi/units/magnetic_field_strength.hpp>
#include <wpi/units/temperature.hpp>
#include <wpi/units/time.hpp>
#include <wpi/units/voltage.hpp>

namespace ctre {
namespace phoenix6 {
namespace hardware {
namespace traits {

/**
 * Contains all status signals available for devices that support Pigeon
 * signals.
 */
class HasPigeonSignals : public virtual CommonDevice
{
public:
    virtual ~HasPigeonSignals() = default;

    /**
     * \brief App Major Version number.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns VersionMajor Status Signal Object
     */
    virtual StatusSignal<int> &GetVersionMajor(bool refresh = true) = 0;

    /**
     * \brief App Minor Version number.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns VersionMinor Status Signal Object
     */
    virtual StatusSignal<int> &GetVersionMinor(bool refresh = true) = 0;

    /**
     * \brief App Bugfix Version number.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns VersionBugfix Status Signal Object
     */
    virtual StatusSignal<int> &GetVersionBugfix(bool refresh = true) = 0;

    /**
     * \brief App Build Version number.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns VersionBuild Status Signal Object
     */
    virtual StatusSignal<int> &GetVersionBuild(bool refresh = true) = 0;

    /**
     * \brief Full Version of firmware in device. The format is a four
     * byte value.
     *
     * - Minimum Value: 0
     * - Maximum Value: 4294967295
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Version Status Signal Object
     */
    virtual StatusSignal<int> &GetVersion(bool refresh = true) = 0;

    /**
     * \brief Whether CAN bus communication at the device has been good
     * since the last time the device sent this signal. This can be used
     * to identify temporary disconnects in the CAN bus.
     *
     * This signal is NOT equivalent to checking
     * CommonDevice#IsConnected(double), which reports whether the robot
     * program has seen the device recently. Instead, this reports the
     * state of the CAN bus at the device.
     *
     * Certain issues such as the robot controller dropping CAN receives
     * (which can happen on the Systemcore built-in CAN buses) may result
     * in the device reporting good CAN communication even though the
     * robot program cannot see the device. Similarly, an unstable CAN bus
     * from a wiring issue or duplicate device IDs may report devices as
     * connected but bad CAN communication at the devices.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns IsDeviceCANGood Status Signal Object
     */
    virtual StatusSignal<bool> &GetIsDeviceCANGood(bool refresh = true) = 0;

    /**
     * \brief Whether the device is Phoenix Pro licensed through a Season
     * Pass.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns IsSeasonPassLicensed Status Signal Object
     */
    virtual StatusSignal<bool> &GetIsSeasonPassLicensed(bool refresh = true) = 0;

    /**
     * \brief Whether the device is Phoenix Pro licensed.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns IsProLicensed Status Signal Object
     */
    virtual StatusSignal<bool> &GetIsProLicensed(bool refresh = true) = 0;

    /**
     * \brief Integer representing all fault flags reported by the device.
     *
     * \details These are device specific and are not used directly in
     * typical applications. Use the signal specific GetFault_*() methods
     * instead.
     *
     * - Minimum Value: 0
     * - Maximum Value: 4294967295
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns FaultField Status Signal Object
     */
    virtual StatusSignal<int> &GetFaultField(bool refresh = true) = 0;

    /**
     * \brief Integer representing all (persistent) sticky fault flags
     * reported by the device.
     *
     * \details These are device specific and are not used directly in
     * typical applications. Use the signal specific GetStickyFault_*()
     * methods instead.
     *
     * - Minimum Value: 0
     * - Maximum Value: 4294967295
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFaultField Status Signal Object
     */
    virtual StatusSignal<int> &GetStickyFaultField(bool refresh = true) = 0;

    /**
     * \brief Current reported yaw of the Pigeon®.
     *
     * - Minimum Value: -368640.0
     * - Maximum Value: 368639.99725341797
     * - Default Value: 0
     * - Units: deg
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Yaw Status Signal Object
     */
    virtual StatusSignal<wpi::units::degree_t> &GetYaw(bool refresh = true) = 0;

    /**
     * \brief Current reported pitch of the Pigeon®.
     *
     * - Minimum Value: -90.0
     * - Maximum Value: 89.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Pitch Status Signal Object
     */
    virtual StatusSignal<wpi::units::degree_t> &GetPitch(bool refresh = true) = 0;

    /**
     * \brief Current reported roll of the Pigeon®.
     *
     * - Minimum Value: -180.0
     * - Maximum Value: 179.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Roll Status Signal Object
     */
    virtual StatusSignal<wpi::units::degree_t> &GetRoll(bool refresh = true) = 0;

    /**
     * \brief The W component of the reported Quaternion.
     *
     * - Minimum Value: -1.0001220852154804
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns QuatW Status Signal Object
     */
    virtual StatusSignal<wpi::units::scalar_t> &GetQuatW(bool refresh = true) = 0;

    /**
     * \brief The X component of the reported Quaternion.
     *
     * - Minimum Value: -1.0001220852154804
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns QuatX Status Signal Object
     */
    virtual StatusSignal<wpi::units::scalar_t> &GetQuatX(bool refresh = true) = 0;

    /**
     * \brief The Y component of the reported Quaternion.
     *
     * - Minimum Value: -1.0001220852154804
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns QuatY Status Signal Object
     */
    virtual StatusSignal<wpi::units::scalar_t> &GetQuatY(bool refresh = true) = 0;

    /**
     * \brief The Z component of the reported Quaternion.
     *
     * - Minimum Value: -1.0001220852154804
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns QuatZ Status Signal Object
     */
    virtual StatusSignal<wpi::units::scalar_t> &GetQuatZ(bool refresh = true) = 0;

    /**
     * \brief The X component of the gravity vector.
     *
     * \details This is the X component of the reported gravity-vector.
     * The gravity vector is not the acceleration experienced by the
     * Pigeon®; rather, it is where the Pigeon® believes "Down" is. This
     * can be used for mechanisms that are linearly related to gravity,
     * such as an arm pivoting about a point, as the contribution of
     * gravity to the arm is directly proportional to the contribution of
     * gravity about one of these primary axis.
     *
     * - Minimum Value: -1.000030518509476
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns GravityVectorX Status Signal Object
     */
    virtual StatusSignal<wpi::units::scalar_t> &GetGravityVectorX(bool refresh = true) = 0;

    /**
     * \brief The Y component of the gravity vector.
     *
     * \details This is the X component of the reported gravity-vector.
     * The gravity vector is not the acceleration experienced by the
     * Pigeon®; rather, it is where the Pigeon® believes "Down" is. This
     * can be used for mechanisms that are linearly related to gravity,
     * such as an arm pivoting about a point, as the contribution of
     * gravity to the arm is directly proportional to the contribution of
     * gravity about one of these primary axis.
     *
     * - Minimum Value: -1.000030518509476
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns GravityVectorY Status Signal Object
     */
    virtual StatusSignal<wpi::units::scalar_t> &GetGravityVectorY(bool refresh = true) = 0;

    /**
     * \brief The Z component of the gravity vector.
     *
     * \details This is the Z component of the reported gravity-vector.
     * The gravity vector is not the acceleration experienced by the
     * Pigeon®; rather, it is where the Pigeon® believes "Down" is. This
     * can be used for mechanisms that are linearly related to gravity,
     * such as an arm pivoting about a point, as the contribution of
     * gravity to the arm is directly proportional to the contribution of
     * gravity about one of these primary axis.
     *
     * - Minimum Value: -1.000030518509476
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns GravityVectorZ Status Signal Object
     */
    virtual StatusSignal<wpi::units::scalar_t> &GetGravityVectorZ(bool refresh = true) = 0;

    /**
     * \brief Temperature of the Pigeon®.
     *
     * - Minimum Value: -128.0
     * - Maximum Value: 127.99609375
     * - Default Value: 0
     * - Units: ℃
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Temperature Status Signal Object
     */
    virtual StatusSignal<wpi::units::celsius_t> &GetTemperature(bool refresh = true) = 0;

    /**
     * \brief Whether the no-motion calibration feature is enabled.
     *
     * - Default Value: 0
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns NoMotionEnabled Status Signal Object
     */
    virtual StatusSignal<bool> &GetNoMotionEnabled(bool refresh = true) = 0;

    /**
     * \brief The number of times a no-motion event occurred, wraps at 15.
     *
     * - Minimum Value: 0
     * - Maximum Value: 15
     * - Default Value: 0
     * - Units:
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns NoMotionCount Status Signal Object
     */
    virtual StatusSignal<wpi::units::scalar_t> &GetNoMotionCount(bool refresh = true) = 0;

    /**
     * \brief Whether the temperature-compensation feature is disabled.
     *
     * - Default Value: 0
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns TemperatureCompensationDisabled Status Signal Object
     */
    virtual StatusSignal<bool> &GetTemperatureCompensationDisabled(bool refresh = true) = 0;

    /**
     * \brief How long the Pigeon® has been up in seconds, caps at 255
     * seconds.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units: s
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns UpTime Status Signal Object
     */
    virtual StatusSignal<wpi::units::second_t> &GetUpTime(bool refresh = true) = 0;

    /**
     * \brief The accumulated gyro about the X axis without any sensor
     * fusing.
     *
     * - Minimum Value: -23040.0
     * - Maximum Value: 23039.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccumGyroX Status Signal Object
     */
    virtual StatusSignal<wpi::units::degree_t> &GetAccumGyroX(bool refresh = true) = 0;

    /**
     * \brief The accumulated gyro about the Y axis without any sensor
     * fusing.
     *
     * - Minimum Value: -23040.0
     * - Maximum Value: 23039.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccumGyroY Status Signal Object
     */
    virtual StatusSignal<wpi::units::degree_t> &GetAccumGyroY(bool refresh = true) = 0;

    /**
     * \brief The accumulated gyro about the Z axis without any sensor
     * fusing.
     *
     * - Minimum Value: -23040.0
     * - Maximum Value: 23039.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccumGyroZ Status Signal Object
     */
    virtual StatusSignal<wpi::units::degree_t> &GetAccumGyroZ(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the X axis
     * with respect to the projected frame. This value is
     * mount-calibrated.
     *
     * The projected frame is the perspective of the device projected into
     * the coordinate system where the XY plane is perpendicular to
     * gravity (and Z is aligned with gravity). This projected frame
     * allows the X component to approximate the Roll angular velocity.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityXProj Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityXProj(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the Y axis
     * with respect to the projected frame. This value is
     * mount-calibrated.
     *
     * The projected frame is the perspective of the device projected into
     * the coordinate system where the XY plane is perpendicular to
     * gravity (and Z is aligned with gravity). This projected frame
     * allows the Y component to approximate the Pitch angular velocity.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityYProj Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityYProj(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the Z axis
     * with respect to the projected frame. This value is
     * mount-calibrated.
     *
     * The projected frame is the perspective of the device projected into
     * the coordinate system where the XY plane is perpendicular to
     * gravity (and Z is aligned with gravity). This projected frame
     * allows the Z component to always report the Yaw angular velocity.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityZProj Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityZProj(bool refresh = true) = 0;

    /**
     * \brief The acceleration measured by the Pigeon® in the X direction.
     *
     * \details This value includes the acceleration due to gravity. If
     * this is undesirable, get the gravity vector and subtract out the
     * contribution in this direction.
     *
     * - Minimum Value: -2.0
     * - Maximum Value: 1.99993896484375
     * - Default Value: 0
     * - Units: g
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccelerationX Status Signal Object
     */
    virtual StatusSignal<wpi::units::standard_gravity_t> &GetAccelerationX(bool refresh = true) = 0;

    /**
     * \brief The acceleration measured by the Pigeon® in the Y direction.
     *
     * \details This value includes the acceleration due to gravity. If
     * this is undesirable, get the gravity vector and subtract out the
     * contribution in this direction.
     *
     * - Minimum Value: -2.0
     * - Maximum Value: 1.99993896484375
     * - Default Value: 0
     * - Units: g
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccelerationY Status Signal Object
     */
    virtual StatusSignal<wpi::units::standard_gravity_t> &GetAccelerationY(bool refresh = true) = 0;

    /**
     * \brief The acceleration measured by the Pigeon® in the Z direction.
     *
     * \details This value includes the acceleration due to gravity. If
     * this is undesirable, get the gravity vector and subtract out the
     * contribution in this direction.
     *
     * - Minimum Value: -2.0
     * - Maximum Value: 1.99993896484375
     * - Default Value: 0
     * - Units: g
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccelerationZ Status Signal Object
     */
    virtual StatusSignal<wpi::units::standard_gravity_t> &GetAccelerationZ(bool refresh = true) = 0;

    /**
     * \brief Measured supply voltage to the Pigeon®.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 31.99951171875
     * - Default Value: 0
     * - Units: V
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns SupplyVoltage Status Signal Object
     */
    virtual StatusSignal<wpi::units::volt_t> &GetSupplyVoltage(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the device's X
     * axis.
     *
     * \details This value is not mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityXDevice Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityXDevice(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the device's Y
     * axis.
     *
     * \details This value is not mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityYDevice Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityYDevice(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the device's Z
     * axis.
     *
     * \details This value is not mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityZDevice Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityZDevice(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the X axis
     * with respect to the world frame. This value is mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityXWorld Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityXWorld(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the Y axis
     * with respect to the world frame. This value is mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityYWorld Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityYWorld(bool refresh = true) = 0;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the Z axis
     * with respect to the world frame. This value is mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityZWorld Status Signal Object
     */
    virtual StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityZWorld(bool refresh = true) = 0;

    /**
     * \brief The biased magnitude of the magnetic field measured by the
     * Pigeon® in the X direction. This is only valid after performing a
     * magnetometer calibration.
     *
     * - Minimum Value: -19660.8
     * - Maximum Value: 19660.2
     * - Default Value: 0
     * - Units: uT
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns MagneticFieldX Status Signal Object
     */
    virtual StatusSignal<wpi::units::microtesla_t> &GetMagneticFieldX(bool refresh = true) = 0;

    /**
     * \brief The biased magnitude of the magnetic field measured by the
     * Pigeon® in the Y direction. This is only valid after performing a
     * magnetometer calibration.
     *
     * - Minimum Value: -19660.8
     * - Maximum Value: 19660.2
     * - Default Value: 0
     * - Units: uT
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns MagneticFieldY Status Signal Object
     */
    virtual StatusSignal<wpi::units::microtesla_t> &GetMagneticFieldY(bool refresh = true) = 0;

    /**
     * \brief The biased magnitude of the magnetic field measured by the
     * Pigeon® in the Z direction. This is only valid after performing a
     * magnetometer calibration.
     *
     * - Minimum Value: -19660.8
     * - Maximum Value: 19660.2
     * - Default Value: 0
     * - Units: uT
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns MagneticFieldZ Status Signal Object
     */
    virtual StatusSignal<wpi::units::microtesla_t> &GetMagneticFieldZ(bool refresh = true) = 0;

    /**
     * \brief The raw magnitude of the magnetic field measured by the
     * Pigeon® in the X direction. This is only valid after performing a
     * magnetometer calibration.
     *
     * - Minimum Value: -19660.8
     * - Maximum Value: 19660.2
     * - Default Value: 0
     * - Units: uT
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns RawMagneticFieldX Status Signal Object
     */
    virtual StatusSignal<wpi::units::microtesla_t> &GetRawMagneticFieldX(bool refresh = true) = 0;

    /**
     * \brief The raw magnitude of the magnetic field measured by the
     * Pigeon® in the Y direction. This is only valid after performing a
     * magnetometer calibration.
     *
     * - Minimum Value: -19660.8
     * - Maximum Value: 19660.2
     * - Default Value: 0
     * - Units: uT
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns RawMagneticFieldY Status Signal Object
     */
    virtual StatusSignal<wpi::units::microtesla_t> &GetRawMagneticFieldY(bool refresh = true) = 0;

    /**
     * \brief The raw magnitude of the magnetic field measured by the
     * Pigeon® in the Z direction. This is only valid after performing a
     * magnetometer calibration.
     *
     * - Minimum Value: -19660.8
     * - Maximum Value: 19660.2
     * - Default Value: 0
     * - Units: uT
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns RawMagneticFieldZ Status Signal Object
     */
    virtual StatusSignal<wpi::units::microtesla_t> &GetRawMagneticFieldZ(bool refresh = true) = 0;

    /**
     * \brief Hardware fault occurred
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_Hardware Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_Hardware(bool refresh = true) = 0;

    /**
     * \brief Hardware fault occurred
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_Hardware Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_Hardware(bool refresh = true) = 0;

    /**
     * \brief Device supply voltage dropped to near brownout levels
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_Undervoltage Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_Undervoltage(bool refresh = true) = 0;

    /**
     * \brief Device supply voltage dropped to near brownout levels
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_Undervoltage Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_Undervoltage(bool refresh = true) = 0;

    /**
     * \brief Device boot while detecting the enable signal
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootDuringEnable Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_BootDuringEnable(bool refresh = true) = 0;

    /**
     * \brief Device boot while detecting the enable signal
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootDuringEnable Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_BootDuringEnable(bool refresh = true) = 0;

    /**
     * \brief An unlicensed feature is in use, device may not behave as
     * expected.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_UnlicensedFeatureInUse Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_UnlicensedFeatureInUse(bool refresh = true) = 0;

    /**
     * \brief An unlicensed feature is in use, device may not behave as
     * expected.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_UnlicensedFeatureInUse Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_UnlicensedFeatureInUse(bool refresh = true) = 0;

    /**
     * \brief Bootup checks failed: Accelerometer
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootupAccelerometer Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_BootupAccelerometer(bool refresh = true) = 0;

    /**
     * \brief Bootup checks failed: Accelerometer
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootupAccelerometer Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_BootupAccelerometer(bool refresh = true) = 0;

    /**
     * \brief Bootup checks failed: Gyroscope
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootupGyroscope Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_BootupGyroscope(bool refresh = true) = 0;

    /**
     * \brief Bootup checks failed: Gyroscope
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootupGyroscope Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_BootupGyroscope(bool refresh = true) = 0;

    /**
     * \brief Bootup checks failed: Magnetometer
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootupMagnetometer Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_BootupMagnetometer(bool refresh = true) = 0;

    /**
     * \brief Bootup checks failed: Magnetometer
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootupMagnetometer Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_BootupMagnetometer(bool refresh = true) = 0;

    /**
     * \brief Motion Detected during bootup.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootIntoMotion Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_BootIntoMotion(bool refresh = true) = 0;

    /**
     * \brief Motion Detected during bootup.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootIntoMotion Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_BootIntoMotion(bool refresh = true) = 0;

    /**
     * \brief Motion stack data acquisition was slower than expected
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_DataAcquiredLate Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_DataAcquiredLate(bool refresh = true) = 0;

    /**
     * \brief Motion stack data acquisition was slower than expected
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_DataAcquiredLate Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_DataAcquiredLate(bool refresh = true) = 0;

    /**
     * \brief Motion stack loop time was slower than expected.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_LoopTimeSlow Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_LoopTimeSlow(bool refresh = true) = 0;

    /**
     * \brief Motion stack loop time was slower than expected.
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_LoopTimeSlow Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_LoopTimeSlow(bool refresh = true) = 0;

    /**
     * \brief Magnetometer values are saturated
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_SaturatedMagnetometer Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_SaturatedMagnetometer(bool refresh = true) = 0;

    /**
     * \brief Magnetometer values are saturated
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_SaturatedMagnetometer Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_SaturatedMagnetometer(bool refresh = true) = 0;

    /**
     * \brief Accelerometer values are saturated
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_SaturatedAccelerometer Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_SaturatedAccelerometer(bool refresh = true) = 0;

    /**
     * \brief Accelerometer values are saturated
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_SaturatedAccelerometer Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_SaturatedAccelerometer(bool refresh = true) = 0;

    /**
     * \brief Gyroscope values are saturated
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_SaturatedGyroscope Status Signal Object
     */
    virtual StatusSignal<bool> &GetFault_SaturatedGyroscope(bool refresh = true) = 0;

    /**
     * \brief Gyroscope values are saturated
     *
     * - Default Value: False
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_SaturatedGyroscope Status Signal Object
     */
    virtual StatusSignal<bool> &GetStickyFault_SaturatedGyroscope(bool refresh = true) = 0;



    /**
     * \brief The yaw to set the Pigeon® to right now.
     *
     * \param newValue Value to set to. Units are in deg.
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode SetYaw(wpi::units::degree_t newValue, wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief The yaw to set the Pigeon® to right now.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \param newValue Value to set to. Units are in deg.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode SetYaw(wpi::units::degree_t newValue) = 0;

    /**
     * \brief Clear the sticky faults in the device.
     *
     * \details This typically has no impact on the device functionality.
     * Instead, it just clears telemetry faults that are accessible via
     * API and Tuner Self-Test.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFaults(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear the sticky faults in the device.
     *
     * \details This typically has no impact on the device functionality.
     * Instead, it just clears telemetry faults that are accessible via
     * API and Tuner Self-Test.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFaults() = 0;

    /**
     * \brief Clear sticky fault: Hardware fault occurred
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_Hardware(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Hardware fault occurred
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_Hardware() = 0;

    /**
     * \brief Clear sticky fault: Device supply voltage dropped to near
     * brownout levels
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_Undervoltage(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Device supply voltage dropped to near
     * brownout levels
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_Undervoltage() = 0;

    /**
     * \brief Clear sticky fault: Device boot while detecting the enable
     * signal
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootDuringEnable(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Device boot while detecting the enable
     * signal
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootDuringEnable() = 0;

    /**
     * \brief Clear sticky fault: An unlicensed feature is in use, device
     * may not behave as expected.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_UnlicensedFeatureInUse(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: An unlicensed feature is in use, device
     * may not behave as expected.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_UnlicensedFeatureInUse() = 0;

    /**
     * \brief Clear sticky fault: Bootup checks failed: Accelerometer
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootupAccelerometer(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Bootup checks failed: Accelerometer
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootupAccelerometer() = 0;

    /**
     * \brief Clear sticky fault: Bootup checks failed: Gyroscope
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootupGyroscope(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Bootup checks failed: Gyroscope
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootupGyroscope() = 0;

    /**
     * \brief Clear sticky fault: Bootup checks failed: Magnetometer
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootupMagnetometer(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Bootup checks failed: Magnetometer
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootupMagnetometer() = 0;

    /**
     * \brief Clear sticky fault: Motion Detected during bootup.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootIntoMotion(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Motion Detected during bootup.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_BootIntoMotion() = 0;

    /**
     * \brief Clear sticky fault: Motion stack data acquisition was slower
     * than expected
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_DataAcquiredLate(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Motion stack data acquisition was slower
     * than expected
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_DataAcquiredLate() = 0;

    /**
     * \brief Clear sticky fault: Motion stack loop time was slower than
     * expected.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_LoopTimeSlow(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Motion stack loop time was slower than
     * expected.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_LoopTimeSlow() = 0;

    /**
     * \brief Clear sticky fault: Magnetometer values are saturated
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_SaturatedMagnetometer(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Magnetometer values are saturated
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_SaturatedMagnetometer() = 0;

    /**
     * \brief Clear sticky fault: Accelerometer values are saturated
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_SaturatedAccelerometer(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Accelerometer values are saturated
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_SaturatedAccelerometer() = 0;

    /**
     * \brief Clear sticky fault: Gyroscope values are saturated
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_SaturatedGyroscope(wpi::units::second_t timeoutSeconds) = 0;
    /**
     * \brief Clear sticky fault: Gyroscope values are saturated
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    virtual ctre::phoenix::StatusCode ClearStickyFault_SaturatedGyroscope() = 0;
};

}
}
}
}

