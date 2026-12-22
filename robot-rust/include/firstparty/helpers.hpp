#pragma once

#include "wpi/driverstation/Joystick.hpp"

namespace helpers {

    inline double joystick_get_direction_radians(const wpi::Joystick& joystick) {
        return joystick.GetDirection().value();
    }

}