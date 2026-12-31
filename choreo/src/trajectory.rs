use interpolation::lerp;
use robot_rust::{
    fields::FieldDimensions,
    math::{
        kinematics::{ChassisAccelerations, ChassisVelocities},
        rkdp,
    },
    prelude::*,
};
use serde::{Deserialize, Serialize};

use crate::{
    factory::Trajectory,
    util::{self, FlipperType},
};

/// A marker for an event in a trajectory.
#[derive(Serialize, Deserialize, Debug, Clone)]
pub struct EventMarker {
    pub timestamp: Time,
    pub event: String,
}

impl EventMarker {
    pub fn new(timestamp: Time, event: String) -> Self {
        Self { timestamp, event }
    }

    pub fn offset_by(&self, timestamp_offset: Time) -> Self {
        Self::new(self.timestamp + timestamp_offset, self.event.clone())
    }
}

pub trait Sample: Sized {
    /// Returns the pose at this state.
    fn pose(&self) -> Pose2D;
    /// Returns the field-relative chassis velocites of this state.
    fn chassis_velocities(&self) -> ChassisVelocities;
    /// Returns the field-relative chassis velocites of this state.
    fn chassis_accelerations(&self) -> ChassisAccelerations;
    /// Interpolate between this state and the provided state.
    fn interpolate(&self, end: Self, t: Time) -> Self;
    /// Returns the current sample flipped based on the field year.
    fn flipped(&self, flipper: FlipperType, dimensions: FieldDimensions) -> Self;
    /// Returns the current sample, mirrored to the other alliance.
    fn mirror_x(&self, dimensions: FieldDimensions) -> Self;
    /// Returns the current sample, mirrored left-to-right from the driver's
    /// perspective.
    fn mirror_y(&self, dimensions: FieldDimensions) -> Self;
    /// Returns the current sample, rotated 180 degrees around the field center.
    fn rotate_around(&self, dimensions: FieldDimensions) -> Self;
}

#[derive(Serialize, Deserialize, Debug, Clone, Copy, Default)]
pub struct DifferentialSample {
    /// The timestamp of this state, relative to the beginning of the
    /// trajectory.
    pub timestamp: Time,
    /// The X position of the state.
    pub x: Length,
    /// The Y position of the state.
    pub y: Length,
    /// The heading of the state, with 0 being the +X direction.
    pub heading: Angle,
    /// The left linear velocity of the state.
    pub vl: Velocity,
    /// The right linear velocity of the state.
    pub vr: Velocity,
    /// The chassis angular velocity of the state.
    pub omega: AngularVelocity,
    /// The left linear acceleration of the state.
    pub al: Acceleration,
    /// The right linear acceleration of the state.
    pub ar: Acceleration,
    /// The chassis angular acceleration of the state.
    pub alpha: AngularAcceleration,
    /// The left force on the swerve modules.
    pub fl: Force,
    /// The right force on the swerve modules.
    pub fr: Force,
}

impl Sample for DifferentialSample {
    fn pose(&self) -> Pose2D {
        Pose2D::new(Vec2::new(self.x, self.y), Rotation2D::new(self.heading))
    }

    fn chassis_velocities(&self) -> ChassisVelocities {
        ChassisVelocities::new(
            (self.vl + self.vr) / 2.0,
            0.0.meters_per_second(),
            self.omega,
        )
    }

    fn chassis_accelerations(&self) -> ChassisAccelerations {
        ChassisAccelerations::new(
            (self.al + self.ar) / 2.0,
            0.0.meters_per_second_squared(),
            self.alpha,
        )
    }

    fn interpolate(&self, end: DifferentialSample, t: Time) -> Self {
        let scale = (t - self.timestamp) / (end.timestamp - self.timestamp);
        let initial_state = nalgebra::vector![
            self.x.value,
            self.y.value,
            self.heading.value,
            self.vl.value,
            self.vr.value,
            self.omega.value
        ];

        fn f(
            state: &nalgebra::SVector<f64, 6>,
            input: &nalgebra::SVector<f64, 3>,
        ) -> nalgebra::SVector<f64, 6> {
            let theta = state[2];
            let vl = state[3];
            let vr = state[4];
            let omega = state[5];
            let al = input[0];
            let ar = input[1];
            let alpha = input[2];
            let v = (vl + vr) / 2.0;
            nalgebra::vector![v * theta.cos(), v * theta.sin(), omega, al, ar, alpha]
        }

        let tau = t - self.timestamp;
        let sample = rkdp(
            f,
            initial_state,
            nalgebra::vector![self.al.value, self.ar.value, self.alpha.value],
            tau,
            1e-6,
        );

        DifferentialSample {
            timestamp: t,
            x: sample[0].meters(),
            y: sample[1].meters(),
            heading: sample[2].radians(),
            vl: sample[3].meters_per_second(),
            vr: sample[4].meters_per_second(),
            omega: sample[5].radians_per_second(),
            al: self.al,
            ar: self.ar,
            alpha: self.alpha,
            fl: lerp(&self.fl.value, &end.fl.value, &scale.value).newtons(),
            fr: lerp(&self.fr.value, &end.fr.value, &scale.value).newtons(),
        }
    }

    fn flipped(&self, flipper: FlipperType, dimensions: FieldDimensions) -> Self {
        match flipper {
            util::FlipperType::MirroredX => self.mirror_x(dimensions),
            util::FlipperType::MirroredY => self.mirror_y(dimensions),
            util::FlipperType::RotateAround => self.rotate_around(dimensions),
        }
    }

    fn mirror_x(&self, dimensions: FieldDimensions) -> Self {
        DifferentialSample {
            timestamp: self.timestamp,
            x: FlipperType::MirroredX.flip_x(dimensions, self.x),
            y: FlipperType::MirroredX.flip_y(dimensions, self.y),
            heading: FlipperType::MirroredX.flip_heading(self.heading),
            vl: self.vr,
            vr: self.vl,
            omega: -self.omega,
            al: self.ar,
            ar: self.al,
            alpha: -self.alpha,
            fl: self.fr,
            fr: self.fl,
        }
    }

    fn mirror_y(&self, dimensions: FieldDimensions) -> Self {
        DifferentialSample {
            timestamp: self.timestamp,
            x: FlipperType::MirroredY.flip_x(dimensions, self.x),
            y: FlipperType::MirroredY.flip_y(dimensions, self.y),
            heading: FlipperType::MirroredY.flip_heading(self.heading),
            vl: self.vr,
            vr: self.vl,
            omega: -self.omega,
            al: self.ar,
            ar: self.al,
            alpha: -self.alpha,
            fl: self.fr,
            fr: self.fl,
        }
    }

    fn rotate_around(&self, dimensions: FieldDimensions) -> Self {
        DifferentialSample {
            timestamp: self.timestamp,
            x: FlipperType::RotateAround.flip_x(dimensions, self.x),
            y: FlipperType::RotateAround.flip_y(dimensions, self.y),
            heading: FlipperType::RotateAround.flip_heading(self.heading),
            vl: self.vl,
            vr: self.vr,
            omega: self.omega,
            al: self.al,
            ar: self.ar,
            alpha: self.alpha,
            fl: self.fl,
            fr: self.fr,
        }
    }
}

#[derive(Serialize, Deserialize, Debug, Clone)]
pub struct DifferentialTrajecotry {
    pub name: String,
    pub samples: Vec<DifferentialSample>,
    pub splits: Vec<i32>,
    pub events: Vec<EventMarker>,
}

impl DifferentialTrajecotry {
    fn sample(&self, timestamp: Time) -> Option<DifferentialSample> {
        if self.samples.len() == 0 {
            return None;
        }

        if self.samples.len() == 1 {
            return Some(self.samples[0]);
        }

        let mut low = 0;
        let mut high = self.samples.len() - 1;

        while low != high {
            let mid = ((low + high) as f64 / 2.0).floor() as usize;
            if self.samples[mid].timestamp < timestamp {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        if low == 0 {
            return Some(self.samples[0]);
        }

        let behind_state = self.samples[low - 1];
        let ahead_state = self.samples[low];

        if ahead_state.timestamp - behind_state.timestamp < 1e-6.seconds() {
            Some(ahead_state)
        } else {
            Some(behind_state.interpolate(ahead_state, timestamp))
        }
    }

    /// Return an interpolated sample of the trajectory at the given timestamp.
    /// The year and field dimensions are used for flipping.
    pub fn sample_at(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        timestamp: Time,
        flip_for_red_alliance: bool,
    ) -> Option<DifferentialSample> {
        self.sample(timestamp).map(|sample| {
            if flip_for_red_alliance {
                sample.flipped(flipper, dimensions)
            } else {
                sample
            }
        })
    }

    /// Returns the initial pose of the trajectory, if the trajectory is not
    /// empty.
    pub fn initial_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D> {
        if self.samples.is_empty() {
            None
        } else {
            if flip_for_red_alliance {
                Some(self.samples[0].flipped(flipper, dimensions).pose())
            } else {
                Some(self.samples[0].pose())
            }
        }
    }

    /// Returns the final pose of the trajectory, if the trajectory is not
    /// empty.
    pub fn final_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D> {
        if self.samples.is_empty() {
            None
        } else {
            if flip_for_red_alliance {
                Some(
                    self.samples
                        .last()
                        .unwrap()
                        .flipped(flipper, dimensions)
                        .pose(),
                )
            } else {
                Some(self.samples.last().unwrap().pose())
            }
        }
    }

    /// Returns the total time of the trajectory (the timestamp of the last
    /// sample).
    pub fn total_time(&self) -> Time {
        if self.samples.is_empty() {
            0.0.seconds()
        } else {
            self.samples.last().unwrap().timestamp
        }
    }

    /// Returns the array of poses corresponding to the trajectory.
    pub fn get_poses(&self) -> Vec<Pose2D> {
        self.samples.iter().map(|x| x.pose()).collect()
    }

    /// Returns this trajectory flipped based on the field year and field
    /// dimensions.
    pub fn flipped(&self, flipper: FlipperType, dimensions: FieldDimensions) -> Self {
        let mut out = self.clone();
        out.samples = self
            .samples
            .iter()
            .map(|x| x.flipped(flipper, dimensions))
            .collect();
        out
    }

    /// Returns this trajectory mirrored to the other alliance.
    pub fn mirror_x(&self, dimensions: FieldDimensions) -> Self {
        let mut out = self.clone();
        out.samples = self
            .samples
            .iter()
            .map(|x| x.mirror_x(dimensions))
            .collect();
        out
    }

    /// Returns this trajectory mirrored left-to-right across the field from the
    /// driver's perspective.
    pub fn mirror_y(&self, dimensions: FieldDimensions) -> Self {
        let mut out = self.clone();
        out.samples = self
            .samples
            .iter()
            .map(|x| x.mirror_y(dimensions))
            .collect();
        out
    }

    /// Returns this trajectory rotated 180 degrees around the field center.
    pub fn rotate_around(&self, dimensions: FieldDimensions) -> Self {
        let mut out = self.clone();
        out.samples = self
            .samples
            .iter()
            .map(|x| x.rotate_around(dimensions))
            .collect();
        out
    }
}

impl Trajectory<DifferentialSample> for DifferentialTrajecotry {
    fn sample_at(
        &self,
        timestamp: Time,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<DifferentialSample> {
        self.sample_at(flipper, dimensions, timestamp, flip_for_red_alliance)
    }

    fn initial_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D> {
        self.initial_pose(flipper, dimensions, flip_for_red_alliance)
    }

    fn final_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D> {
        self.final_pose(flipper, dimensions, flip_for_red_alliance)
    }

    fn total_time(&self) -> Time {
        self.total_time()
    }
}

#[derive(Serialize, Deserialize, Debug, Clone, Copy)]
pub struct SwerveSample {
    /// The timestamp of this state, relative to the beginning of the
    /// trajectory.
    pub timestamp: Time,
    /// The X position of the state.
    pub x: Length,
    /// The Y position of the state.
    pub y: Length,
    /// The heading of the state, with 0 being the +X direction.
    pub heading: Angle,
    /// The X linear velocity of the state.
    pub vx: Velocity,
    /// The Y linear velocity of the state.
    pub vy: Velocity,
    /// The chassis angular velocity of the state.
    pub omega: AngularVelocity,
    /// The X linear acceleration of the state.
    pub ax: Acceleration,
    /// The Y linear acceleration of the state.
    pub ay: Acceleration,
    /// The chassis angular acceleration of the state.
    pub alpha: AngularAcceleration,
    /// The force on the swerve modules in the X direction. This is
    /// traditionally going to be 4 modules, in which case the order is FL,
    /// FR, BL, BR.
    pub fx: [Force; 4],
    /// The force on the swerve modules in the Y direction. This is
    /// traditionally going to be 4 modules, in which case the order is FL,
    /// FR, BL, BR.
    pub fy: [Force; 4],
}

impl Sample for SwerveSample {
    fn pose(&self) -> Pose2D {
        Pose2D::new(Vec2::new(self.x, self.y), Rotation2D::new(self.heading))
    }

    fn chassis_velocities(&self) -> ChassisVelocities {
        ChassisVelocities::new(self.vx, self.vy, self.omega)
    }

    fn chassis_accelerations(&self) -> ChassisAccelerations {
        ChassisAccelerations::new(self.ax, self.ay, self.alpha)
    }

    fn interpolate(&self, end: Self, t: Time) -> Self {
        let scale = (t - self.timestamp) / (end.timestamp - self.timestamp);

        let tau = t - self.timestamp;
        let tau2 = tau * tau;

        Self {
            timestamp: t,
            x: self.x + self.vx * tau + 0.5 * self.ax * tau2,
            y: self.y + self.vy * tau + 0.5 * self.ay * tau2,
            heading: self.heading
                + (self.omega * tau).value.radians()
                + (0.5 * self.alpha * tau2).value.radians(),
            vx: self.vx + self.ax * tau,
            vy: self.vy + self.ay * tau,
            omega: self.omega + (self.alpha * tau).value.radians_per_second(),
            ax: self.ax,
            ay: self.ay,
            alpha: self.alpha,
            fx: std::array::from_fn(|i| {
                lerp(&self.fx[i].value, &end.fx[i].value, &scale.value).newtons()
            }),
            fy: std::array::from_fn(|i| {
                lerp(&self.fy[i].value, &end.fy[i].value, &scale.value).newtons()
            }),
        }
    }

    fn flipped(&self, flipper: FlipperType, dimensions: FieldDimensions) -> Self {
        match flipper {
            util::FlipperType::MirroredX => self.mirror_x(dimensions),
            util::FlipperType::MirroredY => self.mirror_x(dimensions),
            util::FlipperType::RotateAround => self.rotate_around(dimensions),
        }
    }

    fn mirror_x(&self, dimensions: FieldDimensions) -> Self {
        Self {
            timestamp: self.timestamp,
            x: FlipperType::MirroredX.flip_x(dimensions, self.x),
            y: FlipperType::MirroredX.flip_y(dimensions, self.y),
            heading: FlipperType::MirroredX.flip_heading(self.heading),
            vx: -self.vx,
            vy: self.vy,
            omega: -self.omega,
            ax: -self.ax,
            ay: self.ay,
            alpha: -self.alpha,
            fx: self.fx,
            fy: self.fy.map(|y| -y),
        }
    }

    fn mirror_y(&self, dimensions: FieldDimensions) -> Self {
        Self {
            timestamp: self.timestamp,
            x: FlipperType::MirroredX.flip_x(dimensions, self.x),
            y: FlipperType::MirroredX.flip_y(dimensions, self.y),
            heading: FlipperType::MirroredX.flip_heading(self.heading),
            vx: -self.vx,
            vy: self.vy,
            omega: -self.omega,
            ax: -self.ax,
            ay: self.ay,
            alpha: -self.alpha,
            fx: self.fx,
            fy: self.fy.map(|y| -y),
        }
    }

    fn rotate_around(&self, dimensions: FieldDimensions) -> Self {
        Self {
            timestamp: self.timestamp,
            x: FlipperType::RotateAround.flip_x(dimensions, self.x),
            y: FlipperType::RotateAround.flip_y(dimensions, self.y),
            heading: FlipperType::RotateAround.flip_heading(self.heading),
            vx: -self.vx,
            vy: -self.vy,
            omega: self.omega,
            ax: -self.ax,
            ay: -self.ay,
            alpha: self.alpha,
            fx: self.fx.map(|x| -x),
            fy: self.fy.map(|y| -y),
        }
    }
}

#[derive(Serialize, Deserialize, Debug, Clone)]
pub struct SwerveTrajectory {
    pub name: String,
    pub samples: Vec<SwerveSample>,
    pub splits: Vec<i32>,
    pub events: Vec<EventMarker>,
}

impl SwerveTrajectory {
    fn sample(&self, timestamp: Time) -> Option<SwerveSample> {
        if self.samples.len() == 0 {
            return None;
        }

        if self.samples.len() == 1 {
            return Some(self.samples[0]);
        }

        let mut low = 0;
        let mut high = self.samples.len() - 1;

        while low != high {
            let mid = ((low + high) as f64 / 2.0).floor() as usize;
            if self.samples[mid].timestamp < timestamp {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        if low == 0 {
            return Some(self.samples[0]);
        }

        let behind_state = self.samples[low - 1];
        let ahead_state = self.samples[low];

        if ahead_state.timestamp - behind_state.timestamp < 1e-6.seconds() {
            Some(ahead_state)
        } else {
            Some(behind_state.interpolate(ahead_state, timestamp))
        }
    }

    /// Return an interpolated sample of the trajectory at the given timestamp.
    /// The year and field dimensions are used for flipping.
    pub fn sample_at(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        timestamp: Time,
        flip_for_red_alliance: bool,
    ) -> Option<SwerveSample> {
        self.sample(timestamp).map(|sample| {
            if flip_for_red_alliance {
                sample.flipped(flipper, dimensions)
            } else {
                sample
            }
        })
    }

    /// Returns the initial pose of the trajectory, if the trajectory is not
    /// empty.
    pub fn initial_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D> {
        if self.samples.is_empty() {
            None
        } else {
            if flip_for_red_alliance {
                Some(self.samples[0].flipped(flipper, dimensions).pose())
            } else {
                Some(self.samples[0].pose())
            }
        }
    }

    /// Returns the final pose of the trajectory, if the trajectory is not
    /// empty.
    pub fn final_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D> {
        if self.samples.is_empty() {
            None
        } else {
            if flip_for_red_alliance {
                Some(
                    self.samples
                        .last()
                        .unwrap()
                        .flipped(flipper, dimensions)
                        .pose(),
                )
            } else {
                Some(self.samples.last().unwrap().pose())
            }
        }
    }

    /// Returns the total time of the trajectory (the timestamp of the last
    /// sample).
    pub fn total_time(&self) -> Time {
        if self.samples.is_empty() {
            0.0.seconds()
        } else {
            self.samples.last().unwrap().timestamp
        }
    }

    /// Returns the array of poses corresponding to the trajectory.
    pub fn get_poses(&self) -> Vec<Pose2D> {
        self.samples.iter().map(|x| x.pose()).collect()
    }

    /// Returns this trajectory flipped based on the field year and field
    /// dimensions.
    pub fn flipped(&self, flipper: FlipperType, dimensions: FieldDimensions) -> Self {
        let mut out = self.clone();
        out.samples = self
            .samples
            .iter()
            .map(|x| x.flipped(flipper, dimensions))
            .collect();
        out
    }

    /// Returns this trajectory mirrored to the other alliance.
    pub fn mirror_x(&self, dimensions: FieldDimensions) -> Self {
        let mut out = self.clone();
        out.samples = self
            .samples
            .iter()
            .map(|x| x.mirror_x(dimensions))
            .collect();
        out
    }

    /// Returns this trajectory mirrored left-to-right across the field from the
    /// driver's perspective.
    pub fn mirror_y(&self, dimensions: FieldDimensions) -> Self {
        let mut out = self.clone();
        out.samples = self
            .samples
            .iter()
            .map(|x| x.mirror_y(dimensions))
            .collect();
        out
    }

    /// Returns this trajectory rotated 180 degrees around the field center.
    pub fn rotate_around(&self, dimensions: FieldDimensions) -> Self {
        let mut out = self.clone();
        out.samples = self
            .samples
            .iter()
            .map(|x| x.rotate_around(dimensions))
            .collect();
        out
    }
}

impl Trajectory<SwerveSample> for SwerveTrajectory {
    fn sample_at(
        &self,
        timestamp: Time,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<SwerveSample> {
        self.sample_at(flipper, dimensions, timestamp, flip_for_red_alliance)
    }

    fn initial_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D> {
        self.initial_pose(flipper, dimensions, flip_for_red_alliance)
    }

    fn final_pose(
        &self,
        flipper: FlipperType,
        dimensions: FieldDimensions,
        flip_for_red_alliance: bool,
    ) -> Option<Pose2D> {
        self.final_pose(flipper, dimensions, flip_for_red_alliance)
    }

    fn total_time(&self) -> Time {
        self.total_time()
    }
}
