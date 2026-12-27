/*
 * Copyright (C) Cross The Road Electronics.  All rights reserved.
 * License information can be found in CTRE_LICENSE.txt
 * For support and suggestions contact support@ctr-electronics.com or file
 * an issue tracker at https://github.com/CrossTheRoadElec/Phoenix-Releases
 */
#pragma once

#include "ctre/phoenix/StatusCodes.h"
#include "ctre/phoenix6/sim/ChassisReference.hpp"
#include <string>
#include <wpi/units/angle.hpp>
#include <wpi/units/angular_velocity.hpp>
#include <wpi/units/voltage.hpp>

namespace ctre {
namespace phoenix6 {

namespace hardware {
namespace core {
    /* forward proto */
    class CorePigeon2;
}
}

namespace sim {

    /**
     * \brief Class to control the state of a simulated hardware#Pigeon2.
     */
    class Pigeon2SimState {
    private:
        int _id;
        std::string _canbus;

    public:
        /**
         * \brief Creates an object to control the state of the given hardware#Pigeon2.
         *
         * \details Note the recommended method of accessing simulation features is to
         *          use hardware#Pigeon2#GetSimState.
         *
         * \param device Device to which this simulation state is attached
         */
        Pigeon2SimState(hardware::core::CorePigeon2 const &device);
        /* disallow copy, allow move */
        Pigeon2SimState(Pigeon2SimState const &) = delete;
        Pigeon2SimState(Pigeon2SimState &&) = default;
        Pigeon2SimState &operator=(Pigeon2SimState const &) = delete;
        Pigeon2SimState &operator=(Pigeon2SimState &&) = default;

        /**
         * \brief Sets the simulated supply voltage of the Pigeon® 2.0.
         *
         * \details The minimum allowed supply voltage is 4 V - values below this
         * will be promoted to 4 V.
         *
         * \param volts The supply voltage in Volts
         * \returns Status code
         */
        ctre::phoenix::StatusCode SetSupplyVoltage(wpi::units::volt_t volts);

        /**
         * \brief Sets the simulated raw yaw of the Pigeon® 2.0.
         *
         * Inputs to this function over time should be continuous, as user calls of hardware#Pigeon2#SetYaw will be accounted for in the callee.
         *
         * \details The hardware#Pigeon2 integrates this to calculate the true reported yaw.
         *
         * When using the WPI Sim GUI, you will notice a readonly `yaw` and settable `rawYawInput`.
         * The readonly signal is the emulated yaw which will match self-test in Tuner and the hardware API.
         * Changes to `rawYawInput` will be integrated into the emulated yaw.
         * This way a simulator can modify the yaw without overriding hardware API calls for home-ing the sensor.
         *
         * \param deg The yaw in degrees
         * \returns Status code
         */
        ctre::phoenix::StatusCode SetRawYaw(wpi::units::degree_t deg);
        /**
         * \brief Adds to the simulated yaw of the Pigeon® 2.0.
         *
         * \param dDeg
         *        The change in yaw in degrees
         * \returns Status code
         */
        ctre::phoenix::StatusCode AddYaw(wpi::units::degree_t dDeg);
        /**
         * \brief Sets the simulated pitch of the Pigeon® 2.0. The pitch will
         * be capped to [-90, 90] degrees.
         *
         * \param deg The pitch in degrees
         * \returns Status code
         */
        ctre::phoenix::StatusCode SetPitch(wpi::units::degree_t deg);
        /**
         * \brief Sets the simulated roll of the Pigeon® 2.0.
         *
         * \param deg
         *        The roll in degrees
         * \returns Status code
         */
        ctre::phoenix::StatusCode SetRoll(wpi::units::degree_t deg);

        /**
         * \brief Sets the simulated angular velocity X component of the Pigeon® 2.0
         * with respect to the projected frame.
         *
         * The projected frame is the perspective of the device projected into
         * the coordinate system where the XY plane is perpendicular to
         * gravity (and Z is aligned with gravity). This projected frame
         * allows the X component to approximate the Roll angular velocity.
         *
         * \param dps The X component of the angular velocity in degrees per second
         * \returns Status code
         */
        ctre::phoenix::StatusCode SetAngularVelocityXProj(wpi::units::degrees_per_second_t dps);
        /**
         * \brief Sets the simulated angular velocity Y component of the Pigeon® 2.0
         * with respect to the projected frame.
         *
         * The projected frame is the perspective of the device projected into
         * the coordinate system where the XY plane is perpendicular to
         * gravity (and Z is aligned with gravity). This projected frame
         * allows the Y component to approximate the Pitch angular velocity.
         *
         * \param dps The Y component of the angular velocity in degrees per second
         * \returns Status code
         */
        ctre::phoenix::StatusCode SetAngularVelocityYProj(wpi::units::degrees_per_second_t dps);
        /**
         * \brief Sets the simulated angular velocity Z component of the Pigeon® 2.0
         * with respect to the projected frame.
         *
         * The projected frame is the perspective of the device projected into
         * the coordinate system where the XY plane is perpendicular to
         * gravity (and Z is aligned with gravity). This projected frame
         * allows the Z component to always report the Yaw angular velocity.
         *
         * \param dps The Z component of the angular velocity in degrees per second
         * \returns Status code
         */
        ctre::phoenix::StatusCode SetAngularVelocityZProj(wpi::units::degrees_per_second_t dps);
    };

}

}
}
