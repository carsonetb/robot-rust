use robot_rust::{hid::GamepadAxis, prelude::*};

struct Robot {
    motor: TalonFX,
    controller: Gamepad,
}

impl Robot {
    fn new() -> Self {
        Self {
            motor: TalonFX::new(1, "*"),
            controller: Gamepad::new(0),
        }
    }
}

fn spin(mut robot: ResourceMut<Robot>) {
    let voltage = (robot.controller.axis(GamepadAxis::LeftTrigger) * 5.0).volts();
    robot.motor.set_voltage(voltage);
}

fn main() {
    let mut state: State = State::new().unwrap();

    state.insert_resource(Robot::new());

    state.add_systems(TeleopPeriodic, spin);

    state.run();
}
