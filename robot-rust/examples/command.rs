use robot_rust::{hid::GamepadButton, prelude::*};

#[derive(Deref, DerefMut)]
struct Spinner(TalonFX);

struct SpinMotorCommand;

fn periodic(mut controller: ResourceMut<Gamepad>) {
    controller.simulate();
}

fn spin(spin: Command<SpinMotorCommand>, mut spinner: ResourceMut<Spinner>) {
    if spin.enabled() {
        spinner.set_voltage(5.0.volts());
    }

    if spin.just_ended() {
        spinner.set_voltage(0.0.volts());
    }

    spinner.simulate();
}

fn main() {
    let mut state: State = State::new().unwrap();
    state.set_runtime(BasicRuntime);

    state.insert_resource(Spinner(TalonFX::new(1, "*")));
    state.insert_resource(Gamepad::new(0));

    state.add_systems(Periodic, periodic);

    state
        .register_command(SpinMotorCommand)
        .with_handler(TeleopPeriodic, spin)
        .while_trigger(Gamepad::button_trigger(GamepadButton::FaceDown));

    state.run();
}
