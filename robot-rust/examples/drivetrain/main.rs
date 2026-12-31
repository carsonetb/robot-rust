use std::{cell::RefCell, rc::Rc};

use robot_rust::{
    ctre::CANBus,
    drivetrain::{
        Drivetrain, DrivetrainConfig, SwerveController, SwerveControllerConfig, SwerveDriveState,
    },
    prelude::*,
};

struct Mk5nControllerConfig;
impl SwerveControllerConfig for Mk5nControllerConfig {
    type TurningMotor = Rc<RefCell<KrakenX44>>;
    type TurningEncoder = Rc<RefCell<KrakenX44>>;
    type DrivingMotor = Rc<RefCell<KrakenX60>>;
    type DrivingEncoder = Rc<RefCell<KrakenX60>>;
}

struct MyDrivetrainConfig;
impl DrivetrainConfig for MyDrivetrainConfig {
    type Controller = SwerveController<4, Mk5nControllerConfig>;
    type Gyro = Pigeon2;
    type Vision = ();
}

fn main() {
    let mut state: State = State::new().unwrap();

    let mut gyro = Pigeon2::new(8, CANBus::new("*"));
    let turning_motors =
        [0, 1, 2, 3].map(|id| Rc::new(RefCell::new(KrakenX60::new(id, CANBus::new("*")))));
    let driving_motors =
        [4, 5, 6, 7].map(|id| Rc::new(RefCell::new(KrakenX44::new(id, CANBus::new("*")))));

    let initial_state = SwerveDriveState {
        gyro_angle: Rotation2D::new(gyro.get_yaw()),
        pose: Pose2D::default(),
    };
    state.insert_resource(Drivetrain::<MyDrivetrainConfig>::new(
        SwerveController::new(
            turning_motors.clone(),
            turning_motors,
            driving_motors.clone(),
            driving_motors,
            ron::from_str(include_str!("drivetrain.ron")).unwrap(),
            initial_state,
        ),
        gyro,
        (),
    ));
}
