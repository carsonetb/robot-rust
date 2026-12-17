use robot_rust::math::prelude::*;
use robot_rust::prelude::*;

type ThisDrivetrain =
    SwerveDrivetrain<4, KrakenX44, KrakenX60, CANCoder, CANCoder, Pigeon2, Limelight>;

fn drive(mut drivetrain: ResourceMut<ThisDrivetrain>, controller: Resource<XboxController>) {
    drivetrain.drive(
        controller.left_x().meters_per_second(),
        controller.left_y().meters_per_second(),
        controller.right_x().rotations_per_second(),
    );
}

fn main() {
    let mut state: State = State::new().unwrap();

    state.insert_resource(XboxController::new(0));

    let modules = [Vec2::new(0.0.meters(), 0.0.meters()); 4];
    state.insert_resource(ThisDrivetrain::new(
        SwerveDrivetrainController::new(
            Vec2::new(0.0.meters(), 0.0.meters()),
            10.0.inches(),
            modules,
            std::array::from_fn(|_| TalonFX::new(0, "*")),
            std::array::from_fn(|_| TalonFX::new(0, "*")),
            std::array::from_fn(|_| CANCoder::new(0, "*")),
            std::array::from_fn(|_| CANCoder::new(0, "*")),
        ),
        SwerveDrivePoseEstimator::new(
            SwerveDriveKinematics::new(modules),
            Rotation2D::new(0.0.radians()),
            [SwerveModulePosition::default(); 4],
            Pose2D::default(),
        ),
        Pigeon2::new("*", 0),
        Limelight::new("Limelight-Left"),
    ));

    state.add_systems(TeleopPeriodic, drive);

    state.run();
}
