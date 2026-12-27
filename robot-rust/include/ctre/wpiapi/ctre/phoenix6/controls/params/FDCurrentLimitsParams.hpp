/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix6/controls/ControlRequest.hpp"
#include <wpi/units/frequency.hpp>
#include <wpi/units/time.hpp>
#include <wpi/units/current.hpp>

namespace ctre {
namespace phoenix6 {
namespace controls {
namespace params {

/**
 * CAN FD control request parameters to manage dynamic current limits. Dynamic
 * current limiting is only active while the device is running this control
 * request.
 *
 * These parameters are ignored on CAN 2.0B.
 */
struct FDCurrentLimitsParams final {
    /**
     * \brief Whether to enable dynamic stator current limiting, which allows for
     * the control request to temporarily override the stator current limit configs.
     *
     * - Default Value: false
     *
     */
    bool EnableDynamicStatorCurrentLimit = false;
    /**
     * \brief Whether to enable dynamic supply current limiting, which allows for
     * the control request to temporarily override the supply current limit configs.
     *
     * - Default Value: false
     *
     */
    bool EnableDynamicSupplyCurrentLimit = false;
    /**
     * \brief Enable motor stator current limiting. When dynamic stator current
     * limiting is enabled, this overrides the corresponding config.
     *
     * - Default Value: true
     *
     */
    bool StatorCurrentLimitEnable = true;
    /**
     * \brief Enable motor supply current limiting. When dynamic supply current
     * limiting is enabled, this overrides the corresponding config.
     *
     * - Default Value: true
     *
     */
    bool SupplyCurrentLimitEnable = true;
    /**
     * \brief The amount of current allowed in the motor (motoring and regen
     * current). When dynamic stator current limiting is enabled and this value is
     * non-zero, this overrides the corresponding config.
     *
     * See StatorCurrentLimit in CurrentLimitsConfigs for more information.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 800.0
     * - Default Value: 0.0
     * - Units: A
     *
     */
    wpi::units::ampere_t StatorCurrentLimit = 0.0_A;
    /**
     * \brief The absolute maximum amount of supply current allowed. When dynamic
     * supply current limiting is enabled and this value is non-zero, this overrides
     * the corresponding config.
     *
     * See SupplyCurrentLimit in CurrentLimitsConfigs for more information.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 800.0
     * - Default Value: 0.0
     * - Units: A
     *
     */
    wpi::units::ampere_t SupplyCurrentLimit = 0.0_A;
    /**
     * \brief The amount of supply current allowed after the regular
     * SupplyCurrentLimit is active for longer than SupplyCurrentLowerTime. When
     * dynamic supply current limiting is enabled and this value is non-zero, this
     * overrides the corresponding config.
     *
     * See SupplyCurrentLowerLimit in CurrentLimitsConfigs for more information.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 500.0
     * - Default Value: 0.0
     * - Units: A
     *
     */
    wpi::units::ampere_t SupplyCurrentLowerLimit = 0.0_A;
    /**
     * \brief Reduces supply current to the SupplyCurrentLowerLimit after limiting
     * to SupplyCurrentLimit for this period of time. When dynamic supply current
     * limiting is enabled and this value is non-zero, this overrides the
     * corresponding config.
     *
     * See SupplyCurrentLowerTime in CurrentLimitsConfigs for more information.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 5.0
     * - Default Value: 0.0
     * - Units: seconds
     *
     */
    wpi::units::second_t SupplyCurrentLowerTime = 0.0_s;

    /**
     * \brief Modifies this Control Request's EnableDynamicStatorCurrentLimit parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Whether to enable dynamic stator current limiting, which allows for the
     * control request to temporarily override the stator current limit configs.
     *
     * - Default Value: false
     *
     *
     * \param newEnableDynamicStatorCurrentLimit Parameter to modify
     * \returns Itself
     */
    constexpr FDCurrentLimitsParams &WithEnableDynamicStatorCurrentLimit(bool newEnableDynamicStatorCurrentLimit)
    {
        EnableDynamicStatorCurrentLimit = std::move(newEnableDynamicStatorCurrentLimit);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's EnableDynamicSupplyCurrentLimit parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Whether to enable dynamic supply current limiting, which allows for the
     * control request to temporarily override the supply current limit configs.
     *
     * - Default Value: false
     *
     *
     * \param newEnableDynamicSupplyCurrentLimit Parameter to modify
     * \returns Itself
     */
    constexpr FDCurrentLimitsParams &WithEnableDynamicSupplyCurrentLimit(bool newEnableDynamicSupplyCurrentLimit)
    {
        EnableDynamicSupplyCurrentLimit = std::move(newEnableDynamicSupplyCurrentLimit);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's StatorCurrentLimitEnable parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Enable motor stator current limiting. When dynamic stator current limiting is
     * enabled, this overrides the corresponding config.
     *
     * - Default Value: true
     *
     *
     * \param newStatorCurrentLimitEnable Parameter to modify
     * \returns Itself
     */
    constexpr FDCurrentLimitsParams &WithStatorCurrentLimitEnable(bool newStatorCurrentLimitEnable)
    {
        StatorCurrentLimitEnable = std::move(newStatorCurrentLimitEnable);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's SupplyCurrentLimitEnable parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Enable motor supply current limiting. When dynamic supply current limiting is
     * enabled, this overrides the corresponding config.
     *
     * - Default Value: true
     *
     *
     * \param newSupplyCurrentLimitEnable Parameter to modify
     * \returns Itself
     */
    constexpr FDCurrentLimitsParams &WithSupplyCurrentLimitEnable(bool newSupplyCurrentLimitEnable)
    {
        SupplyCurrentLimitEnable = std::move(newSupplyCurrentLimitEnable);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's StatorCurrentLimit parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The amount of current allowed in the motor (motoring and regen current). When
     * dynamic stator current limiting is enabled and this value is non-zero, this
     * overrides the corresponding config.
     *
     * See StatorCurrentLimit in CurrentLimitsConfigs for more information.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 800.0
     * - Default Value: 0.0
     * - Units: A
     *
     *
     * \param newStatorCurrentLimit Parameter to modify
     * \returns Itself
     */
    constexpr FDCurrentLimitsParams &WithStatorCurrentLimit(wpi::units::ampere_t newStatorCurrentLimit)
    {
        StatorCurrentLimit = std::move(newStatorCurrentLimit);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's SupplyCurrentLimit parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The absolute maximum amount of supply current allowed. When dynamic supply
     * current limiting is enabled and this value is non-zero, this overrides the
     * corresponding config.
     *
     * See SupplyCurrentLimit in CurrentLimitsConfigs for more information.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 800.0
     * - Default Value: 0.0
     * - Units: A
     *
     *
     * \param newSupplyCurrentLimit Parameter to modify
     * \returns Itself
     */
    constexpr FDCurrentLimitsParams &WithSupplyCurrentLimit(wpi::units::ampere_t newSupplyCurrentLimit)
    {
        SupplyCurrentLimit = std::move(newSupplyCurrentLimit);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's SupplyCurrentLowerLimit parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * The amount of supply current allowed after the regular SupplyCurrentLimit is
     * active for longer than SupplyCurrentLowerTime. When dynamic supply current
     * limiting is enabled and this value is non-zero, this overrides the
     * corresponding config.
     *
     * See SupplyCurrentLowerLimit in CurrentLimitsConfigs for more information.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 500.0
     * - Default Value: 0.0
     * - Units: A
     *
     *
     * \param newSupplyCurrentLowerLimit Parameter to modify
     * \returns Itself
     */
    constexpr FDCurrentLimitsParams &WithSupplyCurrentLowerLimit(wpi::units::ampere_t newSupplyCurrentLowerLimit)
    {
        SupplyCurrentLowerLimit = std::move(newSupplyCurrentLowerLimit);
        return *this;
    }

    /**
     * \brief Modifies this Control Request's SupplyCurrentLowerTime parameter and returns itself for
     *        method-chaining and easier to use request API.
     *
     * Reduces supply current to the SupplyCurrentLowerLimit after limiting to
     * SupplyCurrentLimit for this period of time. When dynamic supply current
     * limiting is enabled and this value is non-zero, this overrides the
     * corresponding config.
     *
     * See SupplyCurrentLowerTime in CurrentLimitsConfigs for more information.
     *
     * - Minimum Value: 0.0
     * - Maximum Value: 5.0
     * - Default Value: 0.0
     * - Units: seconds
     *
     *
     * \param newSupplyCurrentLowerTime Parameter to modify
     * \returns Itself
     */
    constexpr FDCurrentLimitsParams &WithSupplyCurrentLowerTime(wpi::units::second_t newSupplyCurrentLowerTime)
    {
        SupplyCurrentLowerTime = std::move(newSupplyCurrentLowerTime);
        return *this;
    }
};

}
}
}
}

