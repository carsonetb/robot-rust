use std::borrow::BorrowMut;
use std::time::Instant;
use std::{borrow::Borrow, collections::HashMap, marker::PhantomData};

use bevy_ecs::system::IntoSystem;
use bevy_ecs::system::System;
#[cfg(feature = "experimental")]
use robot_rust::drivetrain::{Drivetrain, DrivetrainConfig};
#[cfg(feature = "experimental")]
use robot_rust::interface::DrivetrainController;
use robot_rust::{
    fields::{Field, FieldDimensions},
    prelude::*,
};

#[cfg(feature = "experimental")]
use crate::trajectory::{Sample, SwerveSample};
use crate::util::FlipperType;

/// Trait for a drivetrain that can follow a trajectory made up of the sample
/// `S`. This is either [`DifferentialSample`] or [`SwerveSample`].
pub trait AutonomousDrivetrain<S> {
    fn pose(&mut self) -> Pose2D;
    fn reset_odometry(&mut self, pose: Pose2D);
    fn follow_trajectory(&mut self, sample: S);
}

#[cfg(feature = "experimental")]
impl<C: DrivetrainConfig> AutonomousDrivetrain<SwerveSample> for Drivetrain<C> {
    fn pose(&mut self) -> Pose2D {
        self.controller.get_pose()
    }

    fn reset_odometry(&mut self, pose: Pose2D) {
        self.controller.reset_pose(pose);
    }

    fn follow_trajectory(&mut self, sample: SwerveSample) {
        self.controller.follow(
            sample.pose(),
            sample.chassis_velocities(),
            sample.chassis_accelerations(),
        );
    }
}

/// Trait for trajectories that can be used in an [`AutoFactory`].
pub trait Trajectory<S>: Clone {
    /// Sample the state at a specific time.
    fn sample_at(
        &self,
        timestamp: Time,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<S>;

    /// The initial pose in the trajectory.
    fn initial_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D>;

    /// The final pose in the trajectory.
    fn final_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D>;
    fn total_time(&self) -> Time;
}

/// Resource for following a trajectory. Use the static methods to composte
/// commands.
pub struct AutoFactory<S, T: Trajectory<S>, D: AutonomousDrivetrain<S>> {
    flipping: bool,
    flipper: FlipperType,
    trajectories: HashMap<String, T>,
    trajectory: AutoTrajectory<S, T, D>,
}

impl<S, T: Trajectory<S>, D: AutonomousDrivetrain<S> + 'static> AutoFactory<S, T, D> {
    /// Create a new trajectory with flipping enabled, specifying which type of
    /// flipping. Use [`util::get_flipper_for_year`] to get the flipper for
    /// whichever year of FRC you are on.
    pub fn new(flipping: bool, flipper: FlipperType) -> Self {
        Self {
            flipping,
            flipper,
            trajectories: HashMap::new(),
            trajectory: AutoTrajectory::new(),
        }
    }

    /// Return this auto factory with a trajectory.
    pub fn with_trajectory(mut self, name: &str, trajectory: T) -> Self {
        self.trajectories.insert(name.into(), trajectory);
        self
    }

    /// Generates a command to reset the odometry of a drivetrain to the first
    /// pose of a trajectory. The trajectory argument must have been added using
    /// [`Self::with_trajectory`].
    pub fn reset_odometry_command<C: 'static, F: Borrow<Self> + 'static>(
        trajectory: String,
    ) -> impl System + Clone {
        IntoSystem::into_system(
            move |mut command: CommandMut<C>,
                  field: Resource<Field>,
                  this: Resource<F>,
                  mut drivetrain: ResourceMut<D>| {
                if command.just_started() {
                    let this = (*this).borrow();
                    drivetrain.reset_odometry(
                        this.trajectories[&trajectory]
                            .final_pose(this.flipper, field.dimensions, this.flipping)
                            .unwrap(),
                    );
                    command.disable();
                }
            },
        )
    }

    /// Generates a command to follow along a trajectory. The trajectory
    /// argument must have been added using [`Self::with_trajectory`].
    pub fn follow_trajectory_command<C: 'static, F: BorrowMut<Self> + 'static>(
        trajectory: String,
    ) -> impl System + Clone {
        IntoSystem::into_system(
            move |mut command: CommandMut<C>,
                  field: Resource<Field>,
                  mut this: ResourceMut<F>,
                  mut drivetrain: ResourceMut<D>| {
                let this = (*this).borrow_mut();
                if command.just_started() {
                    this.trajectory
                        .activate(this.trajectories[&trajectory].clone());
                }

                if command.enabled() {
                    this.trajectory.execute(
                        &mut drivetrain,
                        this.flipper,
                        field.dimensions,
                        this.flipping,
                    );

                    if this.trajectory.completed {
                        command.disable();
                    }
                }

                if !command.enabled() {
                    this.trajectory.deactivate();
                }
            },
        )
    }
}

/// Used by the [`AutoFactory`] type to follow trajectories.
pub struct AutoTrajectory<S, T: Trajectory<S>, D: AutonomousDrivetrain<S>> {
    pub active: bool,
    pub completed: bool,
    pub trajectory: Option<T>,
    start: Instant,
    _phantom: PhantomData<(S, D)>,
}

impl<S, T: Trajectory<S>, D: AutonomousDrivetrain<S>> AutoTrajectory<S, T, D> {
    /// Create a new trajectory follower.
    pub fn new() -> Self {
        Self {
            active: false,
            completed: false,
            trajectory: None,
            start: Instant::now(),
            _phantom: PhantomData,
        }
    }

    /// Time since [`Self::activate`] was called.
    pub fn elapsed(&self) -> Time {
        self.start.elapsed().as_secs_f64().seconds()
    }

    /// Start this trajectory. You should periodically call [`Self::execute`]
    /// after activating.
    pub fn activate(&mut self, trajectory: T) {
        self.trajectory = Some(trajectory);
        self.completed = false;
        self.active = true;
        self.start = Instant::now();
    }

    /// Deactivate this trajectory.
    pub fn deactivate(&mut self) {
        self.trajectory = None;
        self.completed = false;
        self.active = false;
    }

    /// Have the drivetrain follow this trajectory.
    ///
    /// When the trajectory is finished, [`Self::completed`] will be set to
    /// true.
    pub fn execute(
        &mut self,
        drivetrain: &mut D,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip: bool,
    ) {
        if !self.active {
            return;
        }

        let Some(trajectory) = &self.trajectory else {
            error!("Trajectory active but no trajectory was set.");
            return;
        };

        let Some(sample) = trajectory.sample_at(self.elapsed(), flipper, dimensions, flip) else {
            warn!("Current trajectory has no sample points.");
            return;
        };

        if self.elapsed() > trajectory.total_time() {
            self.active = false;
            self.completed = true;
            return;
        }

        drivetrain.follow_trajectory(sample);
    }
}
