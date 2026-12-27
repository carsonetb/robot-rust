/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/StatusCodes.h"
#include "ctre/phoenix/threading/pi_mutex.hpp"
#include "ctre/phoenix6/Alerts.hpp"
#include "ctre/phoenix6/hardware/DeviceIdentifier.hpp"
#include "ctre/phoenix6/Utils.hpp"

namespace ctre {
namespace phoenix6 {
namespace configs {

    /**
     * \brief The base class for all device configurators.
     */
    class ParentConfigurator {
    public:
        /**
         * \brief The default maximum amount of time to wait for a config.
         */
        wpi::units::second_t DefaultTimeoutSeconds{0.100_s};

    private:
        hardware::DeviceIdentifier deviceIdentifier;
        mutable ctre::pi_mutex _m;

        mutable wpi::units::second_t _creationTime = utils::GetCurrentTime();
        mutable wpi::units::second_t _lastConfigTime = _creationTime;
        mutable wpi::units::second_t _freqConfigStart = 0_s;

        mutable PhoenixMultiAlert _applyAlert;
        mutable PhoenixMultiAlert _refreshAlert;
        mutable PhoenixAlert _freqConfigAlert;

    protected:
        ParentConfigurator(hardware::DeviceIdentifier deviceIdentifier);

        ParentConfigurator(ParentConfigurator const &) = delete;
        ParentConfigurator &operator=(ParentConfigurator const &) = delete;

        void ReportIfFrequent() const;

        ctre::phoenix::StatusCode SetConfigsPrivate(std::string_view serializedString, wpi::units::second_t timeoutSeconds, bool futureProofConfigs, bool overrideIfDuplicate);
        ctre::phoenix::StatusCode GetConfigsPrivate(std::string &serializedString, wpi::units::second_t timeoutSeconds) const;
    };

}
}
}
