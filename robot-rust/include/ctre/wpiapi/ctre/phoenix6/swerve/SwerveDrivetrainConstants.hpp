/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/configs/Configuration.hpp"
#include <optional>

namespace ctre {
namespace phoenix6 {
namespace swerve {

/**
 * \brief Supported types for the drivetrain Pigeon®.
 */
enum class PigeonArrangement {
    /**
     * \brief Pigeon® 3.0.
     */
    Pigeon3 = 0,
    /**
     * \brief Pigeon® 2.0.
     */
    Pigeon2 = 1,
};

/**
 * \brief Common constants for a swerve drivetrain.
 *
 * \tparam PigeonConfigsT Type of the Pigeon® configs
 */
template <
    std::derived_from<configs::ParentConfiguration> PigeonConfigsT
>
struct SwerveDrivetrainConstants {
    constexpr SwerveDrivetrainConstants() = default;

    /**
     * \brief The network the swerve drive is on. Note that all devices must be on
     * the same CAN bus.
     */
    CANBus Network = CANBus{};
    /**
     * \brief The type of Pigeon® used by the drivetrain.
     */
    PigeonArrangement PigeonType = PigeonArrangement::Pigeon3;
    /**
     * \brief CAN ID of the Pigeon® on the drivetrain.
     */
    int PigeonId = 0;
    /**
     * \brief The configuration object to apply to the Pigeon®. This defaults to
     * null. If this remains null, then the Pigeon® will not be configured (and
     * whatever configs are on it remain on it). If this is not null, the Pigeon®
     * will be overwritten with these configs.
     */
    std::optional<PigeonConfigsT> PigeonConfigs = std::nullopt;

    /**
     * \brief Modifies the Network parameter and returns itself.
     *
     * The network the swerve drive is on. Note that all devices must be on the same
     * CAN bus.
     *
     * \param newNetwork Parameter to modify
     * \returns this object
     */
    constexpr SwerveDrivetrainConstants<PigeonConfigsT> &WithNetwork(CANBus newNetwork)
    {
        this->Network = newNetwork;
        return *this;
    }

    /**
     * \brief Modifies the PigeonType parameter and returns itself.
     *
     * The type of Pigeon® used by the drivetrain.
     *
     * \param newPigeonType Parameter to modify
     * \returns this object
     */
    constexpr SwerveDrivetrainConstants<PigeonConfigsT> &WithPigeonType(PigeonArrangement newPigeonType)
    {
        this->PigeonType = newPigeonType;
        return *this;
    }

    /**
     * \brief Modifies the PigeonId parameter and returns itself.
     *
     * CAN ID of the Pigeon® on the drivetrain.
     *
     * \param newPigeonId Parameter to modify
     * \returns this object
     */
    constexpr SwerveDrivetrainConstants<PigeonConfigsT> &WithPigeonId(int newPigeonId)
    {
        this->PigeonId = newPigeonId;
        return *this;
    }

    /**
     * \brief Modifies the PigeonConfigs parameter and returns itself.
     *
     * The configuration object to apply to the Pigeon®. This defaults to null. If
     * this remains null, then the Pigeon® will not be configured (and whatever
     * configs are on it remain on it). If this is not null, the Pigeon® will be
     * overwritten with these configs.
     *
     * \param newPigeonConfigs Parameter to modify
     * \returns this object
     */
    constexpr SwerveDrivetrainConstants<PigeonConfigsT> &WithPigeonConfigs(const std::optional<PigeonConfigsT>& newPigeonConfigs)
    {
        this->PigeonConfigs = newPigeonConfigs;
        return *this;
    }

};

}
}
}
