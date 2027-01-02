#pragma once

#include "wpi/driverstation/DSGamepadChooser.hpp"
#include "wpi/driverstation/Joystick.hpp"
#include "wpi/driverstation/MatchState.hpp"
#include "wpi/fields/Field.hpp"
#include "wpi/fields/FieldImage.hpp"
#include "wpi/fields/FieldTag.hpp"
#include "wpi/hardware/discrete/DutyCycle.hpp"
#include "wpi/hardware/discrete/PWM.hpp"
#include "wpi/hardware/expansionhub/ExpansionHubCRServo.hpp"
#include "wpi/hardware/expansionhub/ExpansionHubMotor.hpp"
#include "wpi/hardware/expansionhub/ExpansionHubServo.hpp"
#include "wpi/sysid/SysIdRoutineLog.hpp"
#include "wpi/units/angle.hpp"
#include "wpi/units/time.hpp"
#include "wpi/units/voltage.hpp"
#include <ctime>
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

    inline std::string field_get_name(const wpi::fields::Field& field) {
        return std::string(field.GetName());
    }

    inline std::string field_get_season(const wpi::fields::Field& field) {
        return std::string(field.GetSeason());
    }

    inline std::string field_get_get_program(const wpi::fields::Field& field) {
        return std::string(field.GetProgram());
    }

    inline std::string field_get_resource_file(const wpi::fields::Field& field) {
        return std::string(field.GetResourceFile());
    }

    inline std::string field_get_game(const wpi::fields::Field& field) {
        return std::string(field.GetGame());
    }

    inline wpi::fields::FieldImage field_get_image_unchecked(const wpi::fields::Field& field) {
        return field.GetImage().value();
    }

    inline std::string field_image_get_path(const wpi::fields::FieldImage& image) {
        return std::string(image.GetPath());
    }

    inline double field_get_length(const wpi::fields::Field& field) {
        return field.GetLength().value();
    }

    inline double field_get_width(const wpi::fields::Field& field) {
        return field.GetWidth().value();
    }

    inline double field_get_origin_x(const wpi::fields::Field& field) {
        return field.GetOrigin().X().value();
    }

    inline double field_get_origin_y(const wpi::fields::Field& field) {
        return field.GetOrigin().Y().value();
    }

    inline double field_get_origin_z(const wpi::fields::Field& field) {
        return field.GetOrigin().Z().value();
    }

    inline double field_get_origin_angle_x(const wpi::fields::Field& field) {
        return field.GetOrigin().Rotation().X().value();
    }

    inline double field_get_origin_angle_y(const wpi::fields::Field& field) {
        return field.GetOrigin().Rotation().Y().value();
    }

    inline double field_get_origin_angle_z(const wpi::fields::Field& field) {
        return field.GetOrigin().Rotation().Z().value();
    }

    inline double field_tag_get_origin_x(const wpi::fields::FieldTag& field) {
        return field.pose.X().value();
    }

    inline double field_tag_get_origin_y(const wpi::fields::FieldTag& field) {
        return field.pose.Y().value();
    }

    inline double field_tag_get_origin_z(const wpi::fields::FieldTag& field) {
        return field.pose.Z().value();
    }

    inline double field_tag_get_origin_angle_x(const wpi::fields::FieldTag& field) {
        return field.pose.Rotation().X().value();
    }

    inline double field_tag_get_origin_angle_y(const wpi::fields::FieldTag& field) {
        return field.pose.Rotation().Y().value();
    }

    inline double field_tag_get_origin_angle_z(const wpi::fields::FieldTag& field) {
        return field.pose.Rotation().Z().value();
    }

    inline double duty_cycle_get_frequency(const wpi::DutyCycle& duty) {
        return duty.GetFrequency().value();
    }

    inline double duty_cycle_get_high_time(const wpi::DutyCycle& duty) {
        return duty.GetHighTime().value();
    }

    inline void pwm_set_pulse_time(wpi::PWM& pwm, double time) {
        pwm.SetPulseTime(wpi::units::time::microsecond_t{time});
    }

    inline double pwm_get_pulse_time(const wpi::PWM& pwm) {
        return pwm.GetPulseTime().value();
    }

    inline void pwm_set_output_period(wpi::PWM& pwm, double period) {
        pwm.SetOutputPeriod(wpi::units::time::microsecond_t{period});
    }

    inline void expansionhub_servo_set_angle(wpi::ExpansionHubServo& servo, double angle) {
        servo.SetAngle(wpi::units::angle::degree_t{angle});
    }

    inline void expansionhub_servo_set_pulse_width(wpi::ExpansionHubServo& servo, double value) {
        servo.SetPulseWidth(wpi::units::time::second_t{value});
    }

    inline void expansionhub_servo_set_frame_period(wpi::ExpansionHubServo& servo, double angle) {
        servo.SetFramePeriod(wpi::units::time::second_t{angle});
    }

    inline void expansionhub_servo_set_angle_range(wpi::ExpansionHubServo& servo, double a, double b) {
        servo.SetAngleRange(wpi::units::angle::degree_t{a}, wpi::units::angle::degree_t{b});
    }

    inline void expansionhub_servo_set_pwm_range(wpi::ExpansionHubServo& servo, double a, double b) {
        servo.SetPWMRange(wpi::units::time::second_t{a}, wpi::units::time::second_t{b});
    }

    inline void expansionhub_cr_servo_set_pulse_width(wpi::ExpansionHubCRServo& servo, double value) {
        servo.SetPulseWidth(wpi::units::time::second_t{value});
    }

    inline void expansionhub_cr_servo_set_frame_period(wpi::ExpansionHubCRServo& servo, double angle) {
        servo.SetFramePeriod(wpi::units::time::second_t{angle});
    }


    inline void expansionhub_cr_servo_set_pwm_range(wpi::ExpansionHubCRServo& servo, double a, double b) {
        servo.SetPWMRange(wpi::units::time::second_t{a}, wpi::units::time::second_t{b});
    }

    inline void expansionhub_motor_set_voltage(wpi::ExpansionHubMotor& motor, double voltage) {
        motor.SetVoltage(wpi::units::voltage::volt_t{voltage});
    }

    inline double expansionhub_motor_get_current(const wpi::ExpansionHubMotor& motor) {
        return motor.GetCurrent().value();
    }
}