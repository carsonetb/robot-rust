#pragma once

#include "wpi/driverstation/DSGamepadChooser.hpp"
#include "wpi/driverstation/Joystick.hpp"
#include "wpi/driverstation/MatchState.hpp"
#include "wpi/sysid/SysIdRoutineLog.hpp"
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace helpers {

    inline double joystick_get_direction_radians(const wpi::Joystick& joystick) {
        return joystick.GetDirection().value();
    }

    inline std::string gamepad_selectable_get_name(const wpi::DSGamepadChooser::GamepadSelectable& selectable) {
        return std::string(selectable.GetName());
    }

    inline std::string gamepad_selectable_get_selected(const wpi::DSGamepadChooser::GamepadSelectable& selectable) {
        return std::string(selectable.GetSelected());
    }

    inline wpi::DSGamepadChooser::GamepadSelectable* gamepad_chooser_add_options(wpi::DSGamepadChooser& chooser, const std::string& name, std::vector<std::string> options) {
        return &chooser.AddOptions(name, options);
    }

    inline wpi::DSGamepadChooser::GamepadSelectable* gamepad_chooser_add_integer_options(wpi::DSGamepadChooser& chooser, const std::string& name, int min, int max, int delta) {
        return &chooser.AddIntegerOptions(name, min, max, delta);
    }

    inline wpi::DSGamepadChooser::GamepadSelectable* gamepad_chooser_add_double_options(wpi::DSGamepadChooser& chooser, const std::string& name, double min, double max, double delta) {
        return &chooser.AddDoubleOptions(name, min, max, delta);
    }

    inline std::string gamepad_chooser_get_selected(const wpi::DSGamepadChooser& chooser, std::string_view name) {
        return std::string(chooser.GetSelected(name));
    }

    inline double match_state_get_match_time() {
        return wpi::MatchState::GetMatchTime().value();
    }

    inline std::unique_ptr<std::string> match_state_get_game_data() {
        auto res = wpi::MatchState::GetGameData();
        if (res.has_value()) {
            return std::make_unique<std::string>(std::move(*res));
        }
        return nullptr;
    }

    inline void motorlog_value(wpi::sysid::SysIdRoutineLog::MotorLog& log, std::string_view name, double value, std::string_view unit) {
        log.value(name, value, unit);
    }

    inline void push_string(std::vector<std::string>& vec, const std::string& string) {
        vec.push_back(string);
    }

}