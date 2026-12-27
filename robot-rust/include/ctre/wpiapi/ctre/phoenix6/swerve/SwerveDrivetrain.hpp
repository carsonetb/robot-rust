/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/hardware/ParentDevice.hpp"
#include "ctre/phoenix6/swerve/impl/SwerveDrivetrainImpl.hpp"
#include "ctre/phoenix6/swerve/SimSwerveDrivetrain.hpp"
#include "ctre/phoenix6/swerve/SwerveModule.hpp"
#include "ctre/phoenix6/swerve/SwerveRequest.hpp"
#include <wpi/driverstation/Alliance.hpp>
#include <wpi/math/geometry/Rotation3d.hpp>

namespace ctre {
namespace phoenix6 {

/* forward decls */
namespace hardware {
    class Pigeon2;
    class Pigeon3;
}

namespace swerve {

/**
 * \brief Swerve Drive class utilizing the CTR Electronics Phoenix 6 API.
 *
 * This class handles the kinematics, configuration, and odometry of a
 * swerve drive utilizing CTR Electronics devices. We recommend using
 * the Swerve Project Generator in Tuner X to create a template project
 * that demonstrates how to use this class.
 *
 * This class performs pose estimation internally using a separate odometry
 * thread. Vision measurements can be added using AddVisionMeasurement.
 * Other odometry APIs such as ResetPose are also available. The resulting
 * pose estimate can be retrieved along with module states and other
 * information using GetState. Additionally, the odometry thread synchronously
 * provides all new state updates to a telemetry function registered with
 * RegisterTelemetry.
 *
 * This class will construct the hardware devices internally, so the user
 * only specifies the constants (IDs, PID gains, gear ratios, etc).
 * Getters for these hardware devices are available.
 *
 * If using the generator, the order in which modules are constructed is
 * Front Left, Front Right, Back Left, Back Right. This means if you need
 * the Back Left module, call \c GetModule(2); to get the third (0-indexed)
 * module.
 *
 * \tparam DriveMotorT Type of the drive motor
 * \tparam SteerMotorT Type of the steer motor
 * \tparam EncoderT Type of the steer encoder
 * \tparam PigeonT Type of the Pigeon®
 */
template <
    std::derived_from<hardware::traits::CommonTalon> DriveMotorT,
    std::derived_from<hardware::traits::CommonTalon> SteerMotorT,
    typename EncoderT,
    std::derived_from<hardware::traits::CommonPigeon> PigeonT
>
    requires std::same_as<EncoderT, hardware::CANcoder> ||
        std::same_as<EncoderT, hardware::CANdi> ||
        std::same_as<EncoderT, hardware::TalonFXS>
class SwerveDrivetrain {
public:
    /** \brief Performs swerve module updates in a separate thread to minimize latency. */
    using OdometryThread = impl::SwerveDrivetrainImpl::OdometryThread;

    /**
     * \brief Plain-Old-Data class holding the state of the swerve drivetrain.
     * This encapsulates most data that is relevant for telemetry or
     * decision-making from the Swerve Drive.
     */
    using SwerveDriveState = impl::SwerveDrivetrainImpl::SwerveDriveState;

    /**
     * \brief Swerve Module class that encapsulates a swerve module powered by
     * CTR Electronics devices.
     *
     * This class handles the hardware devices and configures them for
     * swerve module operation using the Phoenix 6 API.
     *
     * This class constructs hardware devices internally, so the user
     * only specifies the constants (IDs, PID gains, gear ratios, etc).
     * Getters for these hardware devices are available.
     */
    using SwerveModule = swerve::SwerveModule<DriveMotorT, SteerMotorT, EncoderT>;

    /**
     * \brief Common constants for a swerve drivetrain.
     */
    using SwerveDrivetrainConstants = swerve::SwerveDrivetrainConstants<typename PigeonT::Configuration>;

    /**
     * \brief All constants for a swerve module.
     */
    using SwerveModuleConstants = SwerveModule::Constants;

protected:
    /** \brief Number of times to attempt config applies. */
    static constexpr int kNumConfigAttempts = 2;

    /** \brief The underlying drivetrain instance. */
    impl::SwerveDrivetrainImpl _drivetrain;

private:
    std::vector<std::unique_ptr<SwerveModule>> _modules;

    PigeonT _pigeon;
    SimSwerveDrivetrain<DriveMotorT, SteerMotorT, EncoderT, PigeonT> _simDrive;

public:
    /**
     * \brief Constructs a CTRE SwerveDrivetrain using the specified constants.
     *
     * This constructs the underlying hardware devices, so users should not construct
     * the devices themselves. If they need the devices, they can access them
     * through getters in the classes.
     *
     * \param drivetrainConstants Drivetrain-wide constants for the swerve drive
     * \param modules             Constants for each specific module
     */
    template <std::same_as<SwerveModuleConstants>... ModuleConstants>
    SwerveDrivetrain(SwerveDrivetrainConstants const &drivetrainConstants, ModuleConstants const &... modules) :
        SwerveDrivetrain{drivetrainConstants, 0_Hz, modules...}
    {}

    /**
     * \brief Constructs a CTRE SwerveDrivetrain using the specified constants.
     *
     * This constructs the underlying hardware devices, so users should not construct
     * the devices themselves. If they need the devices, they can access them
     * through getters in the classes.
     *
     * \param drivetrainConstants        Drivetrain-wide constants for the swerve drive
     * \param odometryUpdateFrequency    The frequency to run the odometry loop. If
     *                                   unspecified or set to 0 Hz, this is 250 Hz on
     *                                   CAN FD, and 100 Hz on CAN 2.0.
     * \param modules                    Constants for each specific module
     */
    template <std::same_as<SwerveModuleConstants>... ModuleConstants>
    SwerveDrivetrain(
        SwerveDrivetrainConstants const &drivetrainConstants,
        wpi::units::hertz_t odometryUpdateFrequency,
        ModuleConstants const &... modules
    ) :
        SwerveDrivetrain{drivetrainConstants, odometryUpdateFrequency, std::array{0.1, 0.1, 0.1}, std::array{0.9, 0.9, 0.9}, modules...}
    {}

    /**
     * \brief Constructs a CTRE SwerveDrivetrain using the specified constants.
     *
     * This constructs the underlying hardware devices, so users should not construct
     * the devices themselves. If they need the devices, they can access them
     * through getters in the classes.
     *
     * \param drivetrainConstants        Drivetrain-wide constants for the swerve drive
     * \param odometryUpdateFrequency    The frequency to run the odometry loop. If
     *                                   unspecified or set to 0 Hz, this is 250 Hz on
     *                                   CAN FD, and 100 Hz on CAN 2.0.
     * \param odometryStandardDeviation  The standard deviation for odometry calculation
     *                                   in the form [x, y, theta]ᵀ, with units in meters
     *                                   and radians
     * \param visionStandardDeviation    The standard deviation for vision calculation
     *                                   in the form [x, y, theta]ᵀ, with units in meters
     *                                   and radians
     * \param modules                    Constants for each specific module
     */
    template <std::same_as<SwerveModuleConstants>... ModuleConstants>
    SwerveDrivetrain(
        SwerveDrivetrainConstants const &drivetrainConstants,
        wpi::units::hertz_t odometryUpdateFrequency,
        std::array<double, 3> const &odometryStandardDeviation,
        std::array<double, 3> const &visionStandardDeviation,
        ModuleConstants const &... modules
    ) :
        _drivetrain{
            drivetrainConstants, odometryUpdateFrequency,
            odometryStandardDeviation, visionStandardDeviation,
            std::span<SwerveModuleConstants const>{std::array{modules...}}
        },
        _modules{CreateModuleArray(drivetrainConstants.Network, modules...)},
        _pigeon{drivetrainConstants.PigeonId, drivetrainConstants.Network},
        _simDrive{_drivetrain.GetModuleLocations(), _pigeon.GetSimState(), modules...}
    {
        if constexpr (std::same_as<hardware::Pigeon3, PigeonT>) {
            if (drivetrainConstants.PigeonType != PigeonArrangement::Pigeon3) {
                throw std::invalid_argument{"[phoenix] SwerveDrivetrain Pigeon® type does not match the SwerveDrivetrainConstants PigeonType. Ensure that the SwerveDrivetrain and SwerveDrivetrainConstants instances are both constructed with the same Pigeon® type."};
            }
        } else if constexpr (std::same_as<hardware::Pigeon2, PigeonT>) {
            if (drivetrainConstants.PigeonType != PigeonArrangement::Pigeon2) {
                throw std::invalid_argument{"[phoenix] SwerveDrivetrain Pigeon® type does not match the SwerveDrivetrainConstants PigeonType. Ensure that the SwerveDrivetrain and SwerveDrivetrainConstants instances are both constructed with the same Pigeon® type."};
            }
        }

        if (drivetrainConstants.PigeonConfigs) {
            ctre::phoenix::StatusCode retval{};
            for (int i = 0; i < kNumConfigAttempts; ++i) {
                retval = GetPigeon().GetConfigurator().Apply(*drivetrainConstants.PigeonConfigs);
                if (retval.IsOK()) break;
            }
            if (!retval.IsOK()) {
                printf("Pigeon ID %d failed config with error: %s\n", GetPigeon().GetDeviceID(), retval.GetName());
            }
        }
        /* do not start thread until after applying Pigeon configs */
        GetOdometryThread().Start();
    }

    virtual ~SwerveDrivetrain() = default;

private:
    template <typename... ModuleConstants>
    std::vector<std::unique_ptr<SwerveModule>> CreateModuleArray(
        CANBus canbus,
        ModuleConstants const &... constants
    ) {
        std::vector<std::unique_ptr<SwerveModule>> modules;
        modules.reserve(sizeof...(ModuleConstants));

        [&]<size_t... Idxs>(std::index_sequence<Idxs...>) {
            (modules.emplace_back(std::make_unique<SwerveModule>(constants, canbus, _drivetrain.GetModule(Idxs))), ...);
        }(std::index_sequence_for<ModuleConstants...>{});

        return modules;
    }

public:
    /**
     * \brief Updates all the simulation state variables for this
     * drivetrain class. User provides the update variables for the simulation.
     *
     * \param dt time since last update call
     * \param supplyVoltage voltage as seen at the motor controllers
     */
    virtual void UpdateSimState(wpi::units::second_t dt, wpi::units::volt_t supplyVoltage)
    {
        _simDrive.Update(dt, supplyVoltage, _modules);
    }

    /**
     * \brief Optimizes the bus utilization of all devices in the swerve drivetrain by
     * reducing the update frequencies of their status signals. All signals necessary
     * for drivetrain functionality will remain enabled.
     *
     * This is equivalent to calling hardware#ParentDevice#OptimizeBusUtilizationForAll
     * with all devices in the drivetrain.
     *
     * This will wait up to 0.100 seconds (100ms) for each status frame.
     *
     * \returns Status code of the first failed optimize call, or OK if all succeeded
     */
    ctre::phoenix::StatusCode OptimizeBusUtilization()
    {
        std::vector<hardware::traits::CommonDevice *> devices;
        devices.reserve(_modules.size() * 3 + 1);
        devices.push_back(&GetPigeon());
        for (auto &module : _modules) {
            devices.push_back(&module->GetDriveMotor());
            devices.push_back(&module->GetSteerMotor());
            devices.push_back(&module->GetEncoder());
        }
        return hardware::ParentDevice::OptimizeBusUtilizationForAll(devices);
    }

    /**
     * \brief Optimizes the bus utilization of all devices in the swerve drivetrain by
     * reducing the update frequencies of their status signals. All signals necessary
     * for drivetrain functionality will remain enabled.
     *
     * This is equivalent to calling hardware#ParentDevice#OptimizeBusUtilizationForAll
     * with all devices in the drivetrain.
     *
     * This will wait up to 0.100 seconds (100ms) for each status frame.
     *
     * \param optimizedFreqHz The update frequency to apply to the optimized status signals. A frequency
     *                        of 0 Hz will turn off the signals. Otherwise, the minimum supported signal
     *                        frequency is 4 Hz.
     * \returns Status code of the first failed optimize call, or OK if all succeeded
     */
    ctre::phoenix::StatusCode OptimizeBusUtilization(wpi::units::hertz_t optimizedFreqHz)
    {
        std::vector<hardware::traits::CommonDevice *> devices;
        devices.reserve(_modules.size() * 3 + 1);
        devices.push_back(&GetPigeon());
        for (auto &module : _modules) {
            devices.push_back(&module->GetDriveMotor());
            devices.push_back(&module->GetSteerMotor());
            devices.push_back(&module->GetEncoder());
        }
        return hardware::ParentDevice::OptimizeBusUtilizationForAll(optimizedFreqHz, devices);
    }

    /**
     * \brief Gets whether the drivetrain is on a CAN FD bus.
     *
     * \returns true if on CAN FD
     */
    bool IsOnCANFD() const
    {
        return _drivetrain.IsOnCANFD();
    }

    /**
     * \brief Gets the target odometry update frequency.
     *
     * \returns Target odometry update frequency
     */
    wpi::units::hertz_t GetOdometryFrequency() const
    {
        return _drivetrain.GetOdometryFrequency();
    }

    /**
     * \brief Gets a reference to the odometry thread.
     *
     * \returns Odometry thread
     */
    OdometryThread &GetOdometryThread()
    {
        return _drivetrain.GetOdometryThread();
    }

    /**
     * \brief Check if the odometry is currently valid.
     *
     * \returns True if odometry is valid
     */
    virtual bool IsOdometryValid() const
    {
        return _drivetrain.IsOdometryValid();
    }

    /**
     * \brief Gets a reference to the kinematics used for the drivetrain.
     *
     * \returns Swerve kinematics
     */
    impl::SwerveDriveKinematics const &GetKinematics() const
    {
        return _drivetrain.GetKinematics();
    }

    /**
     * \brief Applies the specified control request to this swerve drivetrain.
     *
     * This captures the swerve request by reference, so it must live for
     * at least as long as the drivetrain. This can be done by storing the
     * request as a member variable of your drivetrain subsystem or robot.
     *
     * \param request Request to apply
     */
    template <std::derived_from<requests::SwerveRequest> Request>
        requires (!std::is_const_v<Request>)
    void SetControl(Request &request)
    {
        _drivetrain.SetControl(
            [&request](auto const &params, auto modules) mutable {
                return request.Apply(params, modules);
            }
        );
    }

    /**
     * \brief Applies the specified control request to this swerve drivetrain.
     *
     * \param request Request to apply
     */
    template <std::derived_from<requests::SwerveRequest> Request>
        requires (!std::is_const_v<Request>)
    void SetControl(Request &&request)
    {
        _drivetrain.SetControl(
            [request=std::move(request)](auto const &params, auto modules) mutable {
                return request.Apply(params, modules);
            }
        );
    }

    /**
     * \brief Gets the current state of the swerve drivetrain.
     * This includes information such as the pose estimate,
     * module states, and chassis velocity.
     *
     * \returns Current state of the drivetrain
     */
    SwerveDriveState GetState() const
    {
        return _drivetrain.GetState();
    }

    /**
     * \brief Register the specified lambda to be executed whenever the SwerveDriveState
     * is updated in the odometry thread.
     *
     * It is imperative that this function is cheap, as it will be executed synchronously
     * with the odometry call; if this takes a long time, it may negatively impact the
     * odometry of this stack.
     *
     * This can also be used for logging data if the function performs logging instead of telemetry.
     * Additionally, the SwerveDriveState object can be cloned and stored for later processing.
     *
     * \param telemetryFunction Function to call for telemetry or logging
     */
    virtual void RegisterTelemetry(std::function<void(SwerveDriveState const &)> telemetryFunction)
    {
        _drivetrain.RegisterTelemetry(std::move(telemetryFunction));
    }

    /**
     * \brief Sets the dynamic current limits for all modules' drive motors.
     *
     * These parameters are ignored on CAN 2.0.
     *
     * \param currentLimits The dynamic current limits for the drive motors
     */
    virtual void SetDriveDynamicCurrentLimits(controls::params::FDCurrentLimitsParams const &currentLimits)
    {
        _drivetrain.SetDriveDynamicCurrentLimits(currentLimits);
    }

    /**
     * \brief Configures the neutral mode to use for all modules' drive motors.
     *
     * \param neutralMode The drive motor neutral mode
     * \param timeoutSeconds Maximum amount of time to wait when performing each configuration
     * \returns Status code of the first failed config call, or OK if all succeeded
     */
    virtual ctre::phoenix::StatusCode ConfigNeutralMode(signals::NeutralModeValue neutralMode, wpi::units::second_t timeoutSeconds = 100_ms)
    {
        return _drivetrain.ConfigNeutralMode(neutralMode, timeoutSeconds);
    }

    /**
     * \brief Zeroes this swerve drive's odometry entirely. To quickly reset
     * the pose of the robot, use #ResetPose instead.
     *
     * This will zero the entire odometry, placing the robot at (0 m, 0 m, 0 rad).
     *
     * This will wait up to 0.100 seconds (100ms) for each drive motor.
     */
    virtual void TareEverything()
    {
        _drivetrain.TareEverything();
    }

    /**
     * \brief Resets the rotation of the robot pose to the given value
     * from the requests#ForwardPerspectiveValue#OperatorPerspective
     * perspective. This makes the current orientation of the robot minus
     * `rotation` the X forward for field-centric maneuvers.
     *
     * This is equivalent to calling ResetRotation with `rotation +
     * GetOperatorForwardDirection()`.
     *
     * \param rotation Rotation to make the current rotation
     */
    virtual void SeedFieldCentric(Rotation2d const &rotation = Rotation2d{})
    {
        _drivetrain.SeedFieldCentric(rotation);
    }

    /**
     * \brief Resets the pose of the robot. The pose should be from the
     * requests#ForwardPerspectiveValue#RedAlliance perspective.
     *
     * \param pose Pose to make the current pose
     */
    virtual void ResetPose(Pose2d const &pose)
    {
        _drivetrain.ResetPose(pose);
    }

    /**
     * \brief Resets the translation of the robot pose without affecting rotation.
     * The translation should be from the requests#ForwardPerspectiveValue#RedAlliance
     * perspective.
     *
     * \param translation Translation to make the current translation
     */
    virtual void ResetTranslation(Translation2d const &translation)
    {
        _drivetrain.ResetTranslation(translation);
    }

    /**
     * \brief Resets the rotation of the robot pose without affecting translation.
     * The rotation should be from the requests#ForwardPerspectiveValue#RedAlliance
     * perspective.
     *
     * \param rotation Rotation to make the current rotation
     */
    virtual void ResetRotation(Rotation2d const &rotation)
    {
        _drivetrain.ResetRotation(rotation);
    }

    /**
     * \brief Sets the forward direction for requests#ForwardPerspectiveValue#OperatorPerspective
     * based on the alliance of the robot. The forward direction corresponds to the direction the
     * operator is facing, not the robot.
     *
     * - If the operator is in the Red Alliance Station, this will be set to 0 degrees.
     *
     * - If the operator is in the Blue Alliance Station, this will be set to 180 degrees.
     *
     * This does not change the robot pose, which is in the
     * requests#ForwardPerspectiveValue#RedAlliance perspective.
     * As a result, the robot pose may need to be reset using ResetPose.
     *
     * \param alliance The alliance of the robot
     */
    virtual void SetOperatorForwardDirection(wpi::Alliance alliance)
    {
        switch (alliance) {
            case wpi::Alliance::RED:
            default:
                SetOperatorForwardDirectionCustom(0_deg);
                break;
            case wpi::Alliance::BLUE:
                SetOperatorForwardDirectionCustom(180_deg);
                break;
        }
    }

    /**
     * \brief Takes the requests#ForwardPerspectiveValue#RedAlliance perpective
     * direction and treats it as the forward direction for
     * requests#ForwardPerspectiveValue#OperatorPerspective.
     * This corresponds to the direction the operator is facing, not the robot.
     *
     * - If the operator is in the Red Alliance Station, this should be 0 degrees.
     *
     * - If the operator is in the Blue Alliance Station, this should be 180 degrees.
     *
     * This does not change the robot pose, which is in the
     * requests#ForwardPerspectiveValue#RedAlliance perspective.
     * As a result, the robot pose may need to be reset using ResetPose.
     *
     * \param fieldDirection Heading indicating which direction is forward from
     *                       the requests#ForwardPerspectiveValue#RedAlliance perspective
     */
    virtual void SetOperatorForwardDirectionCustom(Rotation2d const &fieldDirection)
    {
        _drivetrain.SetOperatorForwardDirection(fieldDirection);
    }

    /**
     * \brief Returns the requests#ForwardPerspectiveValue#RedAlliance perpective
     * direction that is treated as the forward direction for
     * requests#ForwardPerspectiveValue#OperatorPerspective.
     *
     * If the operator is in the Red Alliance Station, this should be 0 degrees.
     * If the operator is in the Blue Alliance Station, this should be 180 degrees.
     *
     * \returns Heading indicating which direction is forward from
     *          the requests#ForwardPerspectiveValue#RedAlliance perspective
     */
    Rotation2d GetOperatorForwardDirection() const
    {
        return _drivetrain.GetOperatorForwardDirection();
    }

    /**
     * \brief Adds a vision measurement to the Kalman Filter. This will correct the
     * odometry pose estimate while still accounting for measurement noise.
     *
     * This method can be called as infrequently as you want
     *
     * To promote stability of the pose estimate and make it robust to bad vision
     * data, we recommend only adding vision measurements that are already within
     * one meter or so of the current pose estimate.
     *
     * \param visionRobotPose The pose of the robot as measured by the
     *                        vision camera.
     * \param timestamp       The timestamp of the vision measurement in
     *                        seconds. Note that you must use a timestamp with an
     *                        epoch since system startup (i.e., the epoch of this
     *                        timestamp is the same epoch as utils#GetCurrentTime).
     *                        This means that you should use utils#GetCurrentTime
     *                        as your time source in this case.
     */
    virtual void AddVisionMeasurement(Pose2d visionRobotPose, wpi::units::second_t timestamp)
    {
        _drivetrain.AddVisionMeasurement(std::move(visionRobotPose), timestamp);
    }

    /**
     * \brief Adds a vision measurement to the Kalman Filter. This will correct the
     * odometry pose estimate while still accounting for measurement noise.
     *
     * This method can be called as infrequently as you want.
     *
     * To promote stability of the pose estimate and make it robust to bad vision
     * data, we recommend only adding vision measurements that are already within
     * one meter or so of the current pose estimate.
     *
     * Note that the vision measurement standard deviations passed into this method
     * will continue to apply to future measurements until a subsequent call to
     * #SetVisionMeasurementStdDevs or this method.
     *
     * \param visionRobotPose          The pose of the robot as measured by the
     *                                 vision camera.
     * \param timestamp                The timestamp of the vision measurement in
     *                                 seconds. Note that you must use a timestamp with an
     *                                 epoch since system startup (i.e., the epoch of this
     *                                 timestamp is the same epoch as utils#GetCurrentTime).
     *                                 This means that you should use utils#GetCurrentTime
     *                                 as your time source in this case.
     * \param visionMeasurementStdDevs Standard deviations of the vision pose
     *                                 measurement (x position in meters, y position
     *                                 in meters, and heading in radians). Increase
     *                                 these numbers to trust the vision pose
     *                                 measurement less.
     */
    virtual void AddVisionMeasurement(
        Pose2d visionRobotPose,
        wpi::units::second_t timestamp,
        std::array<double, 3> visionMeasurementStdDevs)
    {
        _drivetrain.AddVisionMeasurement(std::move(visionRobotPose), timestamp, visionMeasurementStdDevs);
    }

    /**
     * \brief Sets the pose estimator's trust of global measurements. This might be used to
     * change trust in vision measurements after the autonomous period, or to change
     * trust as distance to a vision target increases.
     *
     * \param visionMeasurementStdDevs Standard deviations of the vision
     *                                 measurements. Increase these
     *                                 numbers to trust global measurements from
     *                                 vision less. This matrix is in the form [x,
     *                                 y, theta]ᵀ, with units in meters and radians.
     */
    virtual void SetVisionMeasurementStdDevs(std::array<double, 3> visionMeasurementStdDevs)
    {
        _drivetrain.SetVisionMeasurementStdDevs(visionMeasurementStdDevs);
    }

    /**
     * \brief Sets the pose estimator's trust in robot odometry. This might be used
     * to change trust in odometry after an impact with the wall or traversing a bump.
     *
     * \param stateStdDevs Standard deviations of the pose estimate. Increase these
     *                     numbers to trust your state estimate less. This matrix is
     *                     in the form [x, y, theta]ᵀ, with units in meters and radians.
     */
    virtual void SetStateStdDevs(std::array<double, 3> const &stateStdDevs)
    {
        _drivetrain.SetStateStdDevs(stateStdDevs);
    }

    /**
     * \brief Return the pose at a given timestamp, if the buffer is not empty.
     *
     * \param timestamp The pose's timestamp. Note that you must use a timestamp
     *                  with an epoch since system startup (i.e., the epoch of
     *                  this timestamp is the same epoch as utils#GetCurrentTime).
     *                  This means that you should use utils#GetCurrentTime
     *                  as your time source in this case.
     * \returns The pose at the given timestamp (or std::nullopt if the buffer is
     *          empty).
     */
    virtual std::optional<Pose2d> SamplePoseAt(wpi::units::second_t timestamp) const
    {
        return _drivetrain.SamplePoseAt(timestamp);
    }

    /**
     * \brief Get a reference to the module at the specified index.
     * The index corresponds to the module described in the constructor.
     *
     * \param index Which module to get
     * \returns Reference to SwerveModule
     */
    SwerveModule &GetModule(size_t index)
    {
        return *_modules.at(index);
    }
    /**
     * \brief Get a reference to the module at the specified index.
     * The index corresponds to the module described in the constructor.
     *
     * \param index Which module to get
     * \returns Reference to SwerveModule
     */
    SwerveModule const &GetModule(size_t index) const
    {
        return *_modules.at(index);
    }
    /**
     * \brief Get a reference to the full array of modules.
     * The indexes correspond to the module described in the constructor.
     *
     * \returns Reference to the SwerveModule array
     */
    std::span<std::unique_ptr<SwerveModule> const> GetModules() const
    {
        return _modules;
    }

    /**
     * \brief Gets the locations of the swerve modules.
     *
     * \returns Reference to the array of swerve module locations
     */
    std::vector<Translation2d> const &GetModuleLocations() const { return _drivetrain.GetModuleLocations(); }

    /**
     * \brief Gets the current orientation of the robot as a wpi#math#Rotation3d from
     * the Pigeon® quaternion values.
     *
     * \returns The robot orientation as a wpi#math#Rotation3d
     */
    virtual wpi::math::Rotation3d GetRotation3d() const
    {
        return _pigeon.GetRotation3d();
    }
    /**
     * \brief Gets the current orientation of the robot as a wpi#math#Quaternion.
     *
     * \returns The robot orientation as a wpi#math#Quaternion
     */
    virtual wpi::math::Quaternion GetQuaternion() const
    {
        return _pigeon.GetQuaternion();
    }

    /**
     * \brief Gets this drivetrain's Pigeon® reference.
     *
     * This should be used only to access signals and change configurations that the
     * swerve drivetrain does not configure itself.
     *
     * \returns This drivetrain's Pigeon® reference
     */
    PigeonT &GetPigeon()
    {
        return _pigeon;
    }
    /**
     * \brief Gets this drivetrain's Pigeon® reference.
     *
     * This should be used only to access signals and change configurations that the
     * swerve drivetrain does not configure itself.
     *
     * \returns This drivetrain's Pigeon® reference
     */
    PigeonT const &GetPigeon() const
    {
        return _pigeon;
    }
};

}
}
}

#include <wpi/util/struct/Struct.hpp>

/** \brief WPILib Struct implementation for ctre#phoenix6#swerve#impl#SwerveDrivetrainImpl#SwerveDriveState. */
template <>
struct wpi::util::Struct<ctre::phoenix6::swerve::impl::SwerveDrivetrainImpl::SwerveDriveState, size_t> final {
private:
    using SwerveDriveState = ctre::phoenix6::swerve::impl::SwerveDrivetrainImpl::SwerveDriveState;

public:
    static std::string_view GetTypeName(size_t numModules);
    static constexpr size_t GetSize(size_t numModules)
    {
        return wpi::util::GetStructSize<ctre::phoenix6::swerve::Pose2d>() +
            wpi::util::GetStructSize<ctre::phoenix6::swerve::ChassisVelocities>() +
            numModules * (
                wpi::util::GetStructSize<ctre::phoenix6::swerve::SwerveModulePosition>() +
                2 * wpi::util::GetStructSize<ctre::phoenix6::swerve::SwerveModuleVelocity>()
            ) +
            wpi::util::GetStructSize<ctre::phoenix6::swerve::Rotation2d>() +
            2 * wpi::util::GetStructSize<double>() +
            2 * wpi::util::GetStructSize<int32_t>();
    }
    static std::string_view GetSchema(size_t numModules);

    static SwerveDriveState Unpack(std::span<uint8_t const> data, size_t numModules);
    static void Pack(std::span<uint8_t> data, SwerveDriveState const &value, size_t numModules);

    static void ForEachNested(std::invocable<std::string_view, std::string_view> auto fn, size_t numModules)
    {
        wpi::util::ForEachStructSchema<ctre::phoenix6::swerve::Pose2d>(fn);
        wpi::util::ForEachStructSchema<ctre::phoenix6::swerve::ChassisVelocities>(fn);
        wpi::util::ForEachStructSchema<ctre::phoenix6::swerve::SwerveModulePosition>(fn);
        wpi::util::ForEachStructSchema<ctre::phoenix6::swerve::SwerveModuleVelocity>(fn);
        wpi::util::ForEachStructSchema<ctre::phoenix6::swerve::Rotation2d>(fn);
    }
};

static_assert(wpi::util::StructSerializable<ctre::phoenix6::swerve::impl::SwerveDrivetrainImpl::SwerveDriveState, size_t>);
static_assert(wpi::util::HasNestedStruct<ctre::phoenix6::swerve::impl::SwerveDrivetrainImpl::SwerveDriveState, size_t>);
