/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/hardware/ParentDevice.hpp"
#include "ctre/phoenix6/configs/Configuration.hpp"
#include "ctre/phoenix6/configs/Configurator.hpp"
#include "ctre/phoenix6/signals/SpnEnums.hpp"
#include "ctre/phoenix6/hardware/traits/CommonPigeon.hpp"
#include "ctre/phoenix6/configs/MountPoseConfigs.hpp"
#include "ctre/phoenix6/configs/GyroTrimConfigs.hpp"
#include "ctre/phoenix6/configs/PigeonFeaturesConfigs.hpp"
#include "ctre/phoenix6/configs/CustomParamsConfigs.hpp"

#include "ctre/phoenix6/sim/Pigeon2SimState.hpp"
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
namespace core {
    class CorePigeon2;
}
}

namespace configs {

/**
 * All configurations for the hardware#Pigeon2.
 */
class Pigeon2Configuration : public ParentConfiguration
{
public:
    constexpr Pigeon2Configuration() = default;

    /**
     * \brief True if we should factory default newer unsupported configs,
     *        false to leave newer unsupported configs alone.
     *
     * \details This flag addresses a corner case where the device may have
     *          firmware with newer configs that didn't exist when this
     *          version of the API was built. If this occurs and this
     *          flag is true, unsupported new configs will be factory
     *          defaulted to avoid unexpected behavior.
     *
     *          This is also the behavior in Phoenix 5, so this flag
     *          is defaulted to true to match.
     */
    bool FutureProofConfigs{true};


    /**
     * \brief Configs for Pigeon® Mount Pose configuration.
     *
     * \details These configs allow the Pigeon® to be mounted in whatever
     *          orientation that's desired and ensure the reported
     *          Yaw/Pitch/Roll is from the robot's reference.
     *
     * Parameter list:
     *
     * - MountPoseConfigs#MountPoseYaw
     * - MountPoseConfigs#MountPosePitch
     * - MountPoseConfigs#MountPoseRoll
     *
     */
    MountPoseConfigs MountPose;

    /**
     * \brief Configs to trim the Pigeon® gyroscope.
     *
     * \details The Pigeon® allows the user to trim the gyroscope's
     *          sensitivity. While this isn't necessary for the Pigeon®,
     *          as it comes calibrated out-of-the-box, users can make use
     *          of this to make the Pigeon® even more accurate for their
     *          application.
     *
     * Parameter list:
     *
     * - GyroTrimConfigs#GyroScalarX
     * - GyroTrimConfigs#GyroScalarY
     * - GyroTrimConfigs#GyroScalarZ
     *
     */
    GyroTrimConfigs GyroTrim;

    /**
     * \brief Configs to enable/disable various features of the Pigeon®.
     *
     * \details These configs allow the user to enable or disable various
     *          aspects of the Pigeon®.
     *
     * Parameter list:
     *
     * - PigeonFeaturesConfigs#EnableCompass
     * - PigeonFeaturesConfigs#DisableTemperatureCompensation
     * - PigeonFeaturesConfigs#DisableNoMotionCalibration
     *
     */
    PigeonFeaturesConfigs PigeonFeatures;

    /**
     * \brief Custom Params.
     *
     * \details Custom paramaters that have no real impact on controller.
     *
     * Parameter list:
     *
     * - CustomParamsConfigs#CustomParam0
     * - CustomParamsConfigs#CustomParam1
     *
     */
    CustomParamsConfigs CustomParams;

    /**
     * \brief Modifies this configuration's MountPose parameter and returns itself for
     *        method-chaining and easier to use config API.
     *
     * Configs for Pigeon® Mount Pose configuration.
     *
     * \details These configs allow the Pigeon® to be mounted in whatever
     *          orientation that's desired and ensure the reported
     *          Yaw/Pitch/Roll is from the robot's reference.
     *
     * Parameter list:
     *
     * - MountPoseConfigs#MountPoseYaw
     * - MountPoseConfigs#MountPosePitch
     * - MountPoseConfigs#MountPoseRoll
     *
     *
     * \param newMountPose Parameter to modify
     * \returns Itself
     */
    constexpr Pigeon2Configuration &WithMountPose(MountPoseConfigs newMountPose)
    {
        MountPose = std::move(newMountPose);
        return *this;
    }

    /**
     * \brief Modifies this configuration's GyroTrim parameter and returns itself for
     *        method-chaining and easier to use config API.
     *
     * Configs to trim the Pigeon® gyroscope.
     *
     * \details The Pigeon® allows the user to trim the gyroscope's
     *          sensitivity. While this isn't necessary for the Pigeon®,
     *          as it comes calibrated out-of-the-box, users can make use
     *          of this to make the Pigeon® even more accurate for their
     *          application.
     *
     * Parameter list:
     *
     * - GyroTrimConfigs#GyroScalarX
     * - GyroTrimConfigs#GyroScalarY
     * - GyroTrimConfigs#GyroScalarZ
     *
     *
     * \param newGyroTrim Parameter to modify
     * \returns Itself
     */
    constexpr Pigeon2Configuration &WithGyroTrim(GyroTrimConfigs newGyroTrim)
    {
        GyroTrim = std::move(newGyroTrim);
        return *this;
    }

    /**
     * \brief Modifies this configuration's PigeonFeatures parameter and returns itself for
     *        method-chaining and easier to use config API.
     *
     * Configs to enable/disable various features of the Pigeon®.
     *
     * \details These configs allow the user to enable or disable various
     *          aspects of the Pigeon®.
     *
     * Parameter list:
     *
     * - PigeonFeaturesConfigs#EnableCompass
     * - PigeonFeaturesConfigs#DisableTemperatureCompensation
     * - PigeonFeaturesConfigs#DisableNoMotionCalibration
     *
     *
     * \param newPigeonFeatures Parameter to modify
     * \returns Itself
     */
    constexpr Pigeon2Configuration &WithPigeonFeatures(PigeonFeaturesConfigs newPigeonFeatures)
    {
        PigeonFeatures = std::move(newPigeonFeatures);
        return *this;
    }

    /**
     * \brief Modifies this configuration's CustomParams parameter and returns itself for
     *        method-chaining and easier to use config API.
     *
     * Custom Params.
     *
     * \details Custom paramaters that have no real impact on controller.
     *
     * Parameter list:
     *
     * - CustomParamsConfigs#CustomParam0
     * - CustomParamsConfigs#CustomParam1
     *
     *
     * \param newCustomParams Parameter to modify
     * \returns Itself
     */
    constexpr Pigeon2Configuration &WithCustomParams(CustomParamsConfigs newCustomParams)
    {
        CustomParams = std::move(newCustomParams);
        return *this;
    }

    /**
     * \brief Get the string representation of this configuration
     */
    std::string ToString() const override;

    /**
     * \brief Get the serialized form of this configuration
     */
    std::string Serialize() const final;
    /**
     * \brief Take a string and deserialize it to this configuration
     */
    ctre::phoenix::StatusCode Deserialize(std::string const &to_deserialize) final;
};

/**
 * Handles applying and refreshing configurations for the hardware#Pigeon2.
 */
class Pigeon2Configurator : public ParentConfigurator
{
private:
    Pigeon2Configurator(hardware::DeviceIdentifier id) :
        ParentConfigurator{std::move(id)}
    {}

    friend hardware::core::CorePigeon2;

public:
    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const Pigeon2Configuration &configs)
    {
        return Apply(configs, DefaultTimeoutSeconds);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const Pigeon2Configuration &configs, wpi::units::second_t timeoutSeconds)
    {
        return SetConfigsPrivate(configs.Serialize(), timeoutSeconds, configs.FutureProofConfigs, false);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const MountPoseConfigs &configs)
    {
        return Apply(configs, DefaultTimeoutSeconds);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const MountPoseConfigs &configs, wpi::units::second_t timeoutSeconds)
    {
        return SetConfigsPrivate(configs.Serialize(), timeoutSeconds, false, false);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const GyroTrimConfigs &configs)
    {
        return Apply(configs, DefaultTimeoutSeconds);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const GyroTrimConfigs &configs, wpi::units::second_t timeoutSeconds)
    {
        return SetConfigsPrivate(configs.Serialize(), timeoutSeconds, false, false);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const PigeonFeaturesConfigs &configs)
    {
        return Apply(configs, DefaultTimeoutSeconds);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const PigeonFeaturesConfigs &configs, wpi::units::second_t timeoutSeconds)
    {
        return SetConfigsPrivate(configs.Serialize(), timeoutSeconds, false, false);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const CustomParamsConfigs &configs)
    {
        return Apply(configs, DefaultTimeoutSeconds);
    }

    /**
     * \brief Applies the contents of the specified config to the device.
     *
     * \details Call to apply the selected configs.
     *
     * \param configs Configs to apply against.
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of applying the configs
     */
    ctre::phoenix::StatusCode Apply(const CustomParamsConfigs &configs, wpi::units::second_t timeoutSeconds)
    {
        return SetConfigsPrivate(configs.Serialize(), timeoutSeconds, false, false);
    }

    /**
     * \brief Refreshes the values of the specified config group.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(Pigeon2Configuration &configs) const
    {
        return Refresh(configs, DefaultTimeoutSeconds);
    }

    /**
     * \brief Refreshes the values of the specified config group.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(Pigeon2Configuration &configs, wpi::units::second_t timeoutSeconds) const
    {
        std::string ref;
        ctre::phoenix::StatusCode ret = GetConfigsPrivate(ref, timeoutSeconds);
        configs.Deserialize(ref);
        return ret;
    }

    /**
     * \brief Refreshes the values of the specified config group.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(MountPoseConfigs &configs) const
    {
        return Refresh(configs, DefaultTimeoutSeconds);
    }
    /**
     * \brief Refreshes the values of the specified config group.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(MountPoseConfigs &configs, wpi::units::second_t timeoutSeconds) const
    {
        std::string ref;
        ctre::phoenix::StatusCode ret = GetConfigsPrivate(ref, timeoutSeconds);
        configs.Deserialize(ref);
        return ret;
    }

    /**
     * \brief Refreshes the values of the specified config group.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(GyroTrimConfigs &configs) const
    {
        return Refresh(configs, DefaultTimeoutSeconds);
    }
    /**
     * \brief Refreshes the values of the specified config group.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(GyroTrimConfigs &configs, wpi::units::second_t timeoutSeconds) const
    {
        std::string ref;
        ctre::phoenix::StatusCode ret = GetConfigsPrivate(ref, timeoutSeconds);
        configs.Deserialize(ref);
        return ret;
    }

    /**
     * \brief Refreshes the values of the specified config group.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(PigeonFeaturesConfigs &configs) const
    {
        return Refresh(configs, DefaultTimeoutSeconds);
    }
    /**
     * \brief Refreshes the values of the specified config group.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(PigeonFeaturesConfigs &configs, wpi::units::second_t timeoutSeconds) const
    {
        std::string ref;
        ctre::phoenix::StatusCode ret = GetConfigsPrivate(ref, timeoutSeconds);
        configs.Deserialize(ref);
        return ret;
    }

    /**
     * \brief Refreshes the values of the specified config group.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(CustomParamsConfigs &configs) const
    {
        return Refresh(configs, DefaultTimeoutSeconds);
    }
    /**
     * \brief Refreshes the values of the specified config group.
     *
     * \details Call to refresh the selected configs from the device.
     *
     * \param configs The configs to refresh
     * \param timeoutSeconds Maximum amount of time to wait when performing configuration
     * \returns Status code of refreshing the configs
     */
    ctre::phoenix::StatusCode Refresh(CustomParamsConfigs &configs, wpi::units::second_t timeoutSeconds) const
    {
        std::string ref;
        ctre::phoenix::StatusCode ret = GetConfigsPrivate(ref, timeoutSeconds);
        configs.Deserialize(ref);
        return ret;
    }


    /**
     * \brief The yaw to set the Pigeon® to right now.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param newValue Value to set to. Units are in deg.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode SetYaw(wpi::units::degree_t newValue)
    {
        return SetYaw(newValue, DefaultTimeoutSeconds);
    }
    /**
     * \brief The yaw to set the Pigeon® to right now.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param newValue Value to set to. Units are in deg.
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode SetYaw(wpi::units::degree_t newValue, wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear the sticky faults in the device.
     *
     * \details This typically has no impact on the device functionality.
     * Instead, it just clears telemetry faults that are accessible via
     * API and Tuner Self-Test.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFaults()
    {
        return ClearStickyFaults(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear the sticky faults in the device.
     *
     * \details This typically has no impact on the device functionality.
     * Instead, it just clears telemetry faults that are accessible via
     * API and Tuner Self-Test.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFaults(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Hardware fault occurred
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_Hardware()
    {
        return ClearStickyFault_Hardware(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Hardware fault occurred
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_Hardware(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Device supply voltage dropped to near
     * brownout levels
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_Undervoltage()
    {
        return ClearStickyFault_Undervoltage(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Device supply voltage dropped to near
     * brownout levels
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_Undervoltage(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Device boot while detecting the enable
     * signal
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootDuringEnable()
    {
        return ClearStickyFault_BootDuringEnable(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Device boot while detecting the enable
     * signal
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootDuringEnable(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: An unlicensed feature is in use, device
     * may not behave as expected.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_UnlicensedFeatureInUse()
    {
        return ClearStickyFault_UnlicensedFeatureInUse(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: An unlicensed feature is in use, device
     * may not behave as expected.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_UnlicensedFeatureInUse(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Bootup checks failed: Accelerometer
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupAccelerometer()
    {
        return ClearStickyFault_BootupAccelerometer(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Bootup checks failed: Accelerometer
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupAccelerometer(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Bootup checks failed: Gyroscope
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupGyroscope()
    {
        return ClearStickyFault_BootupGyroscope(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Bootup checks failed: Gyroscope
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupGyroscope(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Bootup checks failed: Magnetometer
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupMagnetometer()
    {
        return ClearStickyFault_BootupMagnetometer(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Bootup checks failed: Magnetometer
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupMagnetometer(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Motion Detected during bootup.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootIntoMotion()
    {
        return ClearStickyFault_BootIntoMotion(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Motion Detected during bootup.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootIntoMotion(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Motion stack data acquisition was slower
     * than expected
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_DataAcquiredLate()
    {
        return ClearStickyFault_DataAcquiredLate(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Motion stack data acquisition was slower
     * than expected
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_DataAcquiredLate(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Motion stack loop time was slower than
     * expected.
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_LoopTimeSlow()
    {
        return ClearStickyFault_LoopTimeSlow(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Motion stack loop time was slower than
     * expected.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_LoopTimeSlow(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Magnetometer values are saturated
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedMagnetometer()
    {
        return ClearStickyFault_SaturatedMagnetometer(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Magnetometer values are saturated
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedMagnetometer(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Accelerometer values are saturated
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedAccelerometer()
    {
        return ClearStickyFault_SaturatedAccelerometer(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Accelerometer values are saturated
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedAccelerometer(wpi::units::second_t timeoutSeconds);

    /**
     * \brief Clear sticky fault: Gyroscope values are saturated
     *
     * This will wait up to #DefaultTimeoutSeconds.
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedGyroscope()
    {
        return ClearStickyFault_SaturatedGyroscope(DefaultTimeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Gyroscope values are saturated
     *
     * This is available in the configurator in case the user wants
     * to initialize their device entirely without passing a device
     * reference down to the code that performs the initialization.
     * In this case, the user passes down the configurator object
     * and performs all the initialization code on the object.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedGyroscope(wpi::units::second_t timeoutSeconds);
};

}

namespace hardware {
namespace core {

#if defined(_WIN32) || defined(_WIN64)
#pragma warning(push)
#pragma warning(disable : 4250)
#endif

/**
 * Class for the Pigeon® 2.0 IMU sensor that measures orientation.
 */
class CorePigeon2 : public ParentDevice, public traits::CommonPigeon
{
private:
    configs::Pigeon2Configurator _configs;

public:
    /**
     * \brief The configuration class for this device.
     */
    using Configuration = configs::Pigeon2Configuration;

    /**
     * Constructs a new Pigeon2 sensor object.
     *
     * \param deviceId    ID of the device, as configured in Phoenix Tuner
     * \param canbus      The CAN bus this device is on
     */
    CorePigeon2(int deviceId, CANBus canbus);

    /**
     * \brief Constructs a stubbed-out CorePigeon2, where all status signals, controls,
     * configs, etc. perform no action and immediately return OK. This can be used to
     * silence error messages for devices that have been completely removed from the robot.
     *
     * \returns Stubbed-out CorePigeon2
     */
    static CorePigeon2 None()
    {
        return CorePigeon2{-1, CANBus{}};
    }

    /**
     * \brief Gets the configurator for this Pigeon2. Users may use this to refresh
     * and apply configs.
     *
     * \returns Configurator for this Pigeon2
     */
    configs::Pigeon2Configurator &GetConfigurator()
    {
        return _configs;
    }

    /**
     * \brief Gets the configurator for this Pigeon2
     *
     * \details Gets the configurator for this Pigeon2
     *
     * \returns Configurator for this Pigeon2
     */
    configs::Pigeon2Configurator const &GetConfigurator() const
    {
        return _configs;
    }

private:
    std::unique_ptr<sim::Pigeon2SimState> _simState{};

public:
    /**
     * \brief The simulation state class for this device.
     */
    using SimState = sim::Pigeon2SimState;

    /**
     * \brief Get the simulation state for this device.
     *
     * \details This function reuses an allocated simulation
     * state object, so it is safe to call this function multiple
     * times in a robot loop.
     *
     * \returns Simulation state
     */
    sim::Pigeon2SimState &GetSimState()
    {
        if (_simState == nullptr) [[unlikely]] {
            _simState = std::make_unique<sim::Pigeon2SimState>(*this);
        }
        return *_simState;
    }


    /**
     * \brief App Major Version number.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns VersionMajor Status Signal Object
     */
    StatusSignal<int> &GetVersionMajor(bool refresh = true) final;

    /**
     * \brief App Minor Version number.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns VersionMinor Status Signal Object
     */
    StatusSignal<int> &GetVersionMinor(bool refresh = true) final;

    /**
     * \brief App Bugfix Version number.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns VersionBugfix Status Signal Object
     */
    StatusSignal<int> &GetVersionBugfix(bool refresh = true) final;

    /**
     * \brief App Build Version number.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns VersionBuild Status Signal Object
     */
    StatusSignal<int> &GetVersionBuild(bool refresh = true) final;

    /**
     * \brief Full Version of firmware in device. The format is a four
     * byte value.
     *
     * - Minimum Value: 0
     * - Maximum Value: 4294967295
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Version Status Signal Object
     */
    StatusSignal<int> &GetVersion(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns IsDeviceCANGood Status Signal Object
     */
    StatusSignal<bool> &GetIsDeviceCANGood(bool refresh = true) final;

    /**
     * \brief Whether the device is Phoenix Pro licensed through a Season
     * Pass.
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns IsSeasonPassLicensed Status Signal Object
     */
    StatusSignal<bool> &GetIsSeasonPassLicensed(bool refresh = true) final;

    /**
     * \brief Whether the device is Phoenix Pro licensed.
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns IsProLicensed Status Signal Object
     */
    StatusSignal<bool> &GetIsProLicensed(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns FaultField Status Signal Object
     */
    StatusSignal<int> &GetFaultField(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFaultField Status Signal Object
     */
    StatusSignal<int> &GetStickyFaultField(bool refresh = true) final;

    /**
     * \brief Current reported yaw of the Pigeon®.
     *
     * - Minimum Value: -368640.0
     * - Maximum Value: 368639.99725341797
     * - Default Value: 0
     * - Units: deg
     *
     * Default Rates:
     * - CAN 2.0: 100.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Yaw Status Signal Object
     */
    StatusSignal<wpi::units::degree_t> &GetYaw(bool refresh = true) final;

    /**
     * \brief Current reported pitch of the Pigeon®.
     *
     * - Minimum Value: -90.0
     * - Maximum Value: 89.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * Default Rates:
     * - CAN 2.0: 100.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Pitch Status Signal Object
     */
    StatusSignal<wpi::units::degree_t> &GetPitch(bool refresh = true) final;

    /**
     * \brief Current reported roll of the Pigeon®.
     *
     * - Minimum Value: -180.0
     * - Maximum Value: 179.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * Default Rates:
     * - CAN 2.0: 100.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Roll Status Signal Object
     */
    StatusSignal<wpi::units::degree_t> &GetRoll(bool refresh = true) final;

    /**
     * \brief The W component of the reported Quaternion.
     *
     * - Minimum Value: -1.0001220852154804
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN 2.0: 50.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns QuatW Status Signal Object
     */
    StatusSignal<wpi::units::scalar_t> &GetQuatW(bool refresh = true) final;

    /**
     * \brief The X component of the reported Quaternion.
     *
     * - Minimum Value: -1.0001220852154804
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN 2.0: 50.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns QuatX Status Signal Object
     */
    StatusSignal<wpi::units::scalar_t> &GetQuatX(bool refresh = true) final;

    /**
     * \brief The Y component of the reported Quaternion.
     *
     * - Minimum Value: -1.0001220852154804
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN 2.0: 50.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns QuatY Status Signal Object
     */
    StatusSignal<wpi::units::scalar_t> &GetQuatY(bool refresh = true) final;

    /**
     * \brief The Z component of the reported Quaternion.
     *
     * - Minimum Value: -1.0001220852154804
     * - Maximum Value: 1.0
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN 2.0: 50.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns QuatZ Status Signal Object
     */
    StatusSignal<wpi::units::scalar_t> &GetQuatZ(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns GravityVectorX Status Signal Object
     */
    StatusSignal<wpi::units::scalar_t> &GetGravityVectorX(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns GravityVectorY Status Signal Object
     */
    StatusSignal<wpi::units::scalar_t> &GetGravityVectorY(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns GravityVectorZ Status Signal Object
     */
    StatusSignal<wpi::units::scalar_t> &GetGravityVectorZ(bool refresh = true) final;

    /**
     * \brief Temperature of the Pigeon®.
     *
     * - Minimum Value: -128.0
     * - Maximum Value: 127.99609375
     * - Default Value: 0
     * - Units: ℃
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Temperature Status Signal Object
     */
    StatusSignal<wpi::units::celsius_t> &GetTemperature(bool refresh = true) final;

    /**
     * \brief Whether the no-motion calibration feature is enabled.
     *
     * - Default Value: 0
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns NoMotionEnabled Status Signal Object
     */
    StatusSignal<bool> &GetNoMotionEnabled(bool refresh = true) final;

    /**
     * \brief The number of times a no-motion event occurred, wraps at 15.
     *
     * - Minimum Value: 0
     * - Maximum Value: 15
     * - Default Value: 0
     * - Units:
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns NoMotionCount Status Signal Object
     */
    StatusSignal<wpi::units::scalar_t> &GetNoMotionCount(bool refresh = true) final;

    /**
     * \brief Whether the temperature-compensation feature is disabled.
     *
     * - Default Value: 0
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns TemperatureCompensationDisabled Status Signal Object
     */
    StatusSignal<bool> &GetTemperatureCompensationDisabled(bool refresh = true) final;

    /**
     * \brief How long the Pigeon® has been up in seconds, caps at 255
     * seconds.
     *
     * - Minimum Value: 0
     * - Maximum Value: 255
     * - Default Value: 0
     * - Units: s
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns UpTime Status Signal Object
     */
    StatusSignal<wpi::units::second_t> &GetUpTime(bool refresh = true) final;

    /**
     * \brief The accumulated gyro about the X axis without any sensor
     * fusing.
     *
     * - Minimum Value: -23040.0
     * - Maximum Value: 23039.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccumGyroX Status Signal Object
     */
    StatusSignal<wpi::units::degree_t> &GetAccumGyroX(bool refresh = true) final;

    /**
     * \brief The accumulated gyro about the Y axis without any sensor
     * fusing.
     *
     * - Minimum Value: -23040.0
     * - Maximum Value: 23039.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccumGyroY Status Signal Object
     */
    StatusSignal<wpi::units::degree_t> &GetAccumGyroY(bool refresh = true) final;

    /**
     * \brief The accumulated gyro about the Z axis without any sensor
     * fusing.
     *
     * - Minimum Value: -23040.0
     * - Maximum Value: 23039.9560546875
     * - Default Value: 0
     * - Units: deg
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccumGyroZ Status Signal Object
     */
    StatusSignal<wpi::units::degree_t> &GetAccumGyroZ(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityXProj Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityXProj(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityYProj Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityYProj(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityZProj Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityZProj(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccelerationX Status Signal Object
     */
    StatusSignal<wpi::units::standard_gravity_t> &GetAccelerationX(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccelerationY Status Signal Object
     */
    StatusSignal<wpi::units::standard_gravity_t> &GetAccelerationY(bool refresh = true) final;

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
     * Default Rates:
     * - CAN 2.0: 10.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AccelerationZ Status Signal Object
     */
    StatusSignal<wpi::units::standard_gravity_t> &GetAccelerationZ(bool refresh = true) final;

    /**
     * \brief Measured supply voltage to the Pigeon®.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 31.99951171875
     * - Default Value: 0
     * - Units: V
     *
     * Default Rates:
     * - CAN 2.0: 4.0 Hz
     * - CAN FD: 100.0 Hz (Timesync® with Pro)
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns SupplyVoltage Status Signal Object
     */
    StatusSignal<wpi::units::volt_t> &GetSupplyVoltage(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityXDevice Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityXDevice(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityYDevice Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityYDevice(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityZDevice Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityZDevice(bool refresh = true) final;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the X axis
     * with respect to the world frame. This value is mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityXWorld Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityXWorld(bool refresh = true) final;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the Y axis
     * with respect to the world frame. This value is mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityYWorld Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityYWorld(bool refresh = true) final;

    /**
     * \brief The angular velocity (ω) of the Pigeon® about the Z axis
     * with respect to the world frame. This value is mount-calibrated.
     *
     * - Minimum Value: -2048.0
     * - Maximum Value: 2047.99609375
     * - Default Value: 0
     * - Units: dps
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns AngularVelocityZWorld Status Signal Object
     */
    StatusSignal<wpi::units::degrees_per_second_t> &GetAngularVelocityZWorld(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns MagneticFieldX Status Signal Object
     */
    StatusSignal<wpi::units::microtesla_t> &GetMagneticFieldX(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns MagneticFieldY Status Signal Object
     */
    StatusSignal<wpi::units::microtesla_t> &GetMagneticFieldY(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns MagneticFieldZ Status Signal Object
     */
    StatusSignal<wpi::units::microtesla_t> &GetMagneticFieldZ(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns RawMagneticFieldX Status Signal Object
     */
    StatusSignal<wpi::units::microtesla_t> &GetRawMagneticFieldX(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns RawMagneticFieldY Status Signal Object
     */
    StatusSignal<wpi::units::microtesla_t> &GetRawMagneticFieldY(bool refresh = true) final;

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
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns RawMagneticFieldZ Status Signal Object
     */
    StatusSignal<wpi::units::microtesla_t> &GetRawMagneticFieldZ(bool refresh = true) final;

    /**
     * \brief Hardware fault occurred
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_Hardware Status Signal Object
     */
    StatusSignal<bool> &GetFault_Hardware(bool refresh = true) final;

    /**
     * \brief Hardware fault occurred
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_Hardware Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_Hardware(bool refresh = true) final;

    /**
     * \brief Device supply voltage dropped to near brownout levels
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_Undervoltage Status Signal Object
     */
    StatusSignal<bool> &GetFault_Undervoltage(bool refresh = true) final;

    /**
     * \brief Device supply voltage dropped to near brownout levels
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_Undervoltage Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_Undervoltage(bool refresh = true) final;

    /**
     * \brief Device boot while detecting the enable signal
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootDuringEnable Status Signal Object
     */
    StatusSignal<bool> &GetFault_BootDuringEnable(bool refresh = true) final;

    /**
     * \brief Device boot while detecting the enable signal
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootDuringEnable Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_BootDuringEnable(bool refresh = true) final;

    /**
     * \brief An unlicensed feature is in use, device may not behave as
     * expected.
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_UnlicensedFeatureInUse Status Signal Object
     */
    StatusSignal<bool> &GetFault_UnlicensedFeatureInUse(bool refresh = true) final;

    /**
     * \brief An unlicensed feature is in use, device may not behave as
     * expected.
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_UnlicensedFeatureInUse Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_UnlicensedFeatureInUse(bool refresh = true) final;

    /**
     * \brief Bootup checks failed: Accelerometer
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootupAccelerometer Status Signal Object
     */
    StatusSignal<bool> &GetFault_BootupAccelerometer(bool refresh = true) final;

    /**
     * \brief Bootup checks failed: Accelerometer
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootupAccelerometer Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_BootupAccelerometer(bool refresh = true) final;

    /**
     * \brief Bootup checks failed: Gyroscope
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootupGyroscope Status Signal Object
     */
    StatusSignal<bool> &GetFault_BootupGyroscope(bool refresh = true) final;

    /**
     * \brief Bootup checks failed: Gyroscope
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootupGyroscope Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_BootupGyroscope(bool refresh = true) final;

    /**
     * \brief Bootup checks failed: Magnetometer
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootupMagnetometer Status Signal Object
     */
    StatusSignal<bool> &GetFault_BootupMagnetometer(bool refresh = true) final;

    /**
     * \brief Bootup checks failed: Magnetometer
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootupMagnetometer Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_BootupMagnetometer(bool refresh = true) final;

    /**
     * \brief Motion Detected during bootup.
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_BootIntoMotion Status Signal Object
     */
    StatusSignal<bool> &GetFault_BootIntoMotion(bool refresh = true) final;

    /**
     * \brief Motion Detected during bootup.
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_BootIntoMotion Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_BootIntoMotion(bool refresh = true) final;

    /**
     * \brief Motion stack data acquisition was slower than expected
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_DataAcquiredLate Status Signal Object
     */
    StatusSignal<bool> &GetFault_DataAcquiredLate(bool refresh = true) final;

    /**
     * \brief Motion stack data acquisition was slower than expected
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_DataAcquiredLate Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_DataAcquiredLate(bool refresh = true) final;

    /**
     * \brief Motion stack loop time was slower than expected.
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_LoopTimeSlow Status Signal Object
     */
    StatusSignal<bool> &GetFault_LoopTimeSlow(bool refresh = true) final;

    /**
     * \brief Motion stack loop time was slower than expected.
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_LoopTimeSlow Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_LoopTimeSlow(bool refresh = true) final;

    /**
     * \brief Magnetometer values are saturated
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_SaturatedMagnetometer Status Signal Object
     */
    StatusSignal<bool> &GetFault_SaturatedMagnetometer(bool refresh = true) final;

    /**
     * \brief Magnetometer values are saturated
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_SaturatedMagnetometer Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_SaturatedMagnetometer(bool refresh = true) final;

    /**
     * \brief Accelerometer values are saturated
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_SaturatedAccelerometer Status Signal Object
     */
    StatusSignal<bool> &GetFault_SaturatedAccelerometer(bool refresh = true) final;

    /**
     * \brief Accelerometer values are saturated
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_SaturatedAccelerometer Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_SaturatedAccelerometer(bool refresh = true) final;

    /**
     * \brief Gyroscope values are saturated
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns Fault_SaturatedGyroscope Status Signal Object
     */
    StatusSignal<bool> &GetFault_SaturatedGyroscope(bool refresh = true) final;

    /**
     * \brief Gyroscope values are saturated
     *
     * - Default Value: False
     *
     * Default Rates:
     * - CAN: 4.0 Hz
     *
     * This refreshes and returns a cached StatusSignal object.
     *
     * \param refresh Whether to refresh the StatusSignal before returning it;
     *                defaults to true
     * \returns StickyFault_SaturatedGyroscope Status Signal Object
     */
    StatusSignal<bool> &GetStickyFault_SaturatedGyroscope(bool refresh = true) final;




    /**
     * \brief The yaw to set the Pigeon® to right now.
     *
     * \param newValue Value to set to. Units are in deg.
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode SetYaw(wpi::units::degree_t newValue, wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().SetYaw(newValue, timeoutSeconds);
    }
    /**
     * \brief The yaw to set the Pigeon® to right now.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \param newValue Value to set to. Units are in deg.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode SetYaw(wpi::units::degree_t newValue) final
    {
        return SetYaw(newValue, 0.100_s);
    }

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
    ctre::phoenix::StatusCode ClearStickyFaults(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFaults(timeoutSeconds);
    }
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
    ctre::phoenix::StatusCode ClearStickyFaults() final
    {
        return ClearStickyFaults(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Hardware fault occurred
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_Hardware(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_Hardware(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Hardware fault occurred
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_Hardware() final
    {
        return ClearStickyFault_Hardware(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Device supply voltage dropped to near
     * brownout levels
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_Undervoltage(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_Undervoltage(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Device supply voltage dropped to near
     * brownout levels
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_Undervoltage() final
    {
        return ClearStickyFault_Undervoltage(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Device boot while detecting the enable
     * signal
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootDuringEnable(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_BootDuringEnable(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Device boot while detecting the enable
     * signal
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootDuringEnable() final
    {
        return ClearStickyFault_BootDuringEnable(0.100_s);
    }

    /**
     * \brief Clear sticky fault: An unlicensed feature is in use, device
     * may not behave as expected.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_UnlicensedFeatureInUse(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_UnlicensedFeatureInUse(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: An unlicensed feature is in use, device
     * may not behave as expected.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_UnlicensedFeatureInUse() final
    {
        return ClearStickyFault_UnlicensedFeatureInUse(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Bootup checks failed: Accelerometer
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupAccelerometer(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_BootupAccelerometer(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Bootup checks failed: Accelerometer
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupAccelerometer() final
    {
        return ClearStickyFault_BootupAccelerometer(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Bootup checks failed: Gyroscope
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupGyroscope(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_BootupGyroscope(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Bootup checks failed: Gyroscope
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupGyroscope() final
    {
        return ClearStickyFault_BootupGyroscope(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Bootup checks failed: Magnetometer
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupMagnetometer(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_BootupMagnetometer(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Bootup checks failed: Magnetometer
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootupMagnetometer() final
    {
        return ClearStickyFault_BootupMagnetometer(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Motion Detected during bootup.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootIntoMotion(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_BootIntoMotion(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Motion Detected during bootup.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_BootIntoMotion() final
    {
        return ClearStickyFault_BootIntoMotion(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Motion stack data acquisition was slower
     * than expected
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_DataAcquiredLate(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_DataAcquiredLate(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Motion stack data acquisition was slower
     * than expected
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_DataAcquiredLate() final
    {
        return ClearStickyFault_DataAcquiredLate(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Motion stack loop time was slower than
     * expected.
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_LoopTimeSlow(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_LoopTimeSlow(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Motion stack loop time was slower than
     * expected.
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_LoopTimeSlow() final
    {
        return ClearStickyFault_LoopTimeSlow(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Magnetometer values are saturated
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedMagnetometer(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_SaturatedMagnetometer(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Magnetometer values are saturated
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedMagnetometer() final
    {
        return ClearStickyFault_SaturatedMagnetometer(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Accelerometer values are saturated
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedAccelerometer(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_SaturatedAccelerometer(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Accelerometer values are saturated
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedAccelerometer() final
    {
        return ClearStickyFault_SaturatedAccelerometer(0.100_s);
    }

    /**
     * \brief Clear sticky fault: Gyroscope values are saturated
     *
     * \param timeoutSeconds Maximum time to wait up to in seconds.
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedGyroscope(wpi::units::second_t timeoutSeconds) final
    {
        return GetConfigurator().ClearStickyFault_SaturatedGyroscope(timeoutSeconds);
    }
    /**
     * \brief Clear sticky fault: Gyroscope values are saturated
     *
     * This will wait up to 0.100 seconds (100ms) by default.
     *
     * \returns StatusCode of the set command
     */
    ctre::phoenix::StatusCode ClearStickyFault_SaturatedGyroscope() final
    {
        return ClearStickyFault_SaturatedGyroscope(0.100_s);
    }

    void RegisterAlerts(AlertableCollection &collection) override;
};

#if defined(_WIN32) || defined(_WIN64)
#pragma warning(pop)
#endif

}
}

}
}

