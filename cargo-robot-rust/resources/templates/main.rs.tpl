use frc::prelude::*;

fn hello_world() {
    println!("Hello, World!");
}

fn main() {
    let mut state: State = State::new();

    state.add_systems(Init, hello_world);

    state.run();
}
