//! Tools for creating trajectories.

use crate::prelude::*;

/// Trait for samples used in a trajectory.
pub trait Sample {
    /// Time of this sample.
    fn time(&self) -> Time;
    /// Interpolates between two samples.
    fn interpolate(&self, end: &Self, t: f64) -> Self;
}

/// Represents a trajectory consisting of a list of samples, kinematically
/// interpolating between them.
#[derive(Debug, Clone)]
pub struct Trajectory<S: Sample + Clone> {
    samples: Vec<S>,
}

impl<S: Sample + Clone> Trajectory<S> {
    /// Constructs a Trajectory from a vector of samples. The samples will be
    /// sorted.
    ///
    /// ## Panics
    ///
    /// If the vector of samples is empty or if the earliest sample's time is
    /// not zero.
    pub fn new(mut samples: Vec<S>) -> Self {
        assert!(
            !samples.is_empty(),
            "Trajectory manually initialized with no samples."
        );

        samples.sort_by(|a, b| a.time().value.total_cmp(&b.time().value));

        assert!(
            samples[0].time() == 0.0.seconds(),
            "Trajectory sample times must be relative to the trajectory start."
        );

        Self { samples }
    }

    /// Returns the overall duration of the trajectory.
    pub fn duration(&self) -> Time {
        self.end().time()
    }

    /// Returns the samples of the trajectory.
    pub fn samples(&self) -> &[S] {
        &self.samples
    }

    /// Returns the first sample in the trajectory.
    pub fn start(&self) -> &S {
        &self.samples[0]
    }

    /// Returns the last sample in the trajectory.
    pub fn end(&self) -> &S {
        &self.samples.last().unwrap()
    }

    /// Sample the trajectory at a point in time.
    ///
    /// If several samples share a timestamp, such as at the join of a
    /// concatenated trajectory, the last one at that time is returned. Times at
    /// or before the start return the first sample, and times at or after
    /// the end return trhe last sample.
    pub fn sample_at(&self, t: Time) -> S {
        if t <= self.start().time() {
            return self.start().clone();
        }
        if t >= self.end().time() {
            return self.end().clone();
        }

        let upper = self.samples.partition_point(|x| x.time() <= t);
        if upper == self.samples.len() - 1 {
            return self.end().clone();
        }

        let lower = &self.samples[upper - 1];
        let upper = &self.samples[upper];
        if lower.time() == t {
            return lower.clone();
        }

        let t_param = ((t - lower.time()) / (upper.time() - lower.time())).value;
        lower.interpolate(upper, t_param)
    }
}

/// Represents a single sample in a trapezoid profile trajectory.
#[derive(Debug, Default, Clone, Copy, PartialEq)]
pub struct TrapezoidProfileSample {
    /// The time of the sample relative to the profile start.
    pub time: Time,
    /// The position at this sample.
    pub position: f64,
    /// The velocity at this sample.
    pub velocity: f64,
    /// The acceleration at this sample.
    pub acceleration: f64,
}

impl TrapezoidProfileSample {
    /// Constructs a TrapezoidProfileSample.
    pub fn new(time: Time, position: f64, velocity: f64, acceleration: f64) -> Self {
        Self {
            time,
            position,
            velocity,
            acceleration,
        }
    }
}

impl Sample for TrapezoidProfileSample {
    fn time(&self) -> Time {
        self.time
    }

    fn interpolate(&self, end: &Self, t: f64) -> Self {
        if t <= 0.0 {
            return *self;
        }
        if t >= 1.0 {
            return *end;
        }

        let dt = t * (end.time - self.time);
        let velocity = self.velocity + self.acceleration * dt.value;
        let position = self.position
            + self.velocity * dt.value
            + self.acceleration / 2.0 * dt.value * dt.value;

        Self {
            time: self.time + dt,
            position,
            velocity,
            acceleration: self.acceleration,
        }
    }
}

/// TrapezoidProfile constraints.
pub struct TrapezoidProfileConstraints {
    /// Maximum velocity.
    pub max_velocity: f64,
    /// Maximum acceleration.
    pub max_acceleration: f64,
}

impl TrapezoidProfileConstraints {
    /// Constructs constraints for a TrapezoidProfile. values must be positive.
    pub fn new(max_velocity: f64, max_acceleration: f64) -> Self {
        Self {
            max_velocity,
            max_acceleration,
        }
    }
}

/// Profile state.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct TrapezoidProfileState {
    /// Position at this state.
    pub position: f64,
    /// Velocity at this state.
    pub velocity: f64,
}

/// Functions for a trajectory that follows a trapezoid-shaped velocity profile.
pub mod trapezoid {
    use num_traits::Float;

    use super::*;

    /// Generates a profile from the current state to the goal state.
    ///
    /// The trajectory starts at the current state at t = 0 and ends at the goal
    /// state once the profile completes. Sampling past the end of the
    /// trajectory returns the goal state.
    pub fn generate(
        constraints: TrapezoidProfileConstraints,
        mut current: TrapezoidProfileState,
        mut goal: TrapezoidProfileState,
    ) -> Trajectory<TrapezoidProfileSample> {
        let state = current;

        let recovery_time = adjust_states(&constraints, &mut current, &mut goal);
        let sign = get_sign(&constraints, &current, &goal);
        let mut timing = Timing::new(sign, &constraints, &state, &goal);

        timing.t_1 += recovery_time;

        timing.t_1 = timing.t_1.max(0.0.seconds());
        timing.t_2 = timing.t_2.max(0.0.seconds());
        timing.t_3 = timing.t_3.max(0.0.seconds());

        let acceleration = sign * constraints.max_acceleration;
        let first_leg_acceleration =
            if recovery_time > 0.0.seconds() && current.velocity * sign > 0.0 {
                -acceleration
            } else {
                acceleration
            };
        let last_leg_acceleration = -acceleration;

        let segment_durations = [timing.t_1, timing.t_2, timing.t_3];
        let segment_accelerations = [first_leg_acceleration, 0.0, last_leg_acceleration];

        let mut samples = Vec::new();
        samples.reserve(4);

        let mut time = 0.0.seconds();
        let mut position = current.position;
        let mut velocity = current.velocity;

        for i in 0..segment_durations.len() {
            samples.push(TrapezoidProfileSample::new(
                time,
                position,
                velocity,
                acceleration_at(time, &timing, first_leg_acceleration, last_leg_acceleration),
            ));

            let dt = segment_durations[i];
            let acceleration = segment_accelerations[i];
            let v_i = velocity;
            velocity = v_i + acceleration * dt.value;
            position += v_i * dt.value + acceleration / 2.0 * dt.value * dt.value;
            time += dt;
        }

        samples.push(TrapezoidProfileSample::new(
            timing.duration(),
            goal.position,
            goal.velocity,
            0.0,
        ));

        Trajectory::new(samples)
    }

    fn acceleration_at(
        time: Time,
        timing: &Timing,
        first_leg_acceleration: f64,
        last_leg_acceleration: f64,
    ) -> f64 {
        if time < timing.t_1 {
            first_leg_acceleration
        } else if time < timing.t_1 + timing.t_2 {
            0.0
        } else if time < timing.t_1 + timing.t_2 + timing.t_3 {
            last_leg_acceleration
        } else {
            0.0
        }
    }

    fn adjust_states(
        constraints: &TrapezoidProfileConstraints,
        current: &mut TrapezoidProfileState,
        goal: &mut TrapezoidProfileState,
    ) -> Time {
        if goal.velocity.abs() > constraints.max_velocity {
            goal.velocity = constraints.max_velocity.copysign(goal.velocity);
        }

        let mut recovery_time = 0.0;
        let violation_amount = current.velocity.abs() - constraints.max_velocity;

        if violation_amount > 0.0 {
            recovery_time = violation_amount / constraints.max_acceleration;
            current.position += current.velocity * recovery_time
                + constraints.max_acceleration.copysign(-current.velocity)
                    * recovery_time
                    * recovery_time
                    / 2.0;
            current.velocity = constraints.max_velocity.copysign(current.velocity);
        }

        recovery_time.seconds()
    }

    fn get_sign(
        constraints: &TrapezoidProfileConstraints,
        current: &TrapezoidProfileState,
        goal: &TrapezoidProfileState,
    ) -> f64 {
        let dx = goal.position - current.position;
        let d = (goal.velocity - current.velocity).abs() * (goal.velocity + current.velocity)
            / (constraints.max_acceleration * 2.0);

        if (dx - d).abs() > 1e-12 {
            1.0.copysign(goal.velocity)
        } else {
            if dx > d { 1.0 } else { -1.0 }
        }
    }
}

#[derive(Debug, Clone, PartialEq)]
struct Timing {
    t_1: Time,
    t_2: Time,
    t_3: Time,
}

impl Timing {
    fn new(
        sign: f64,
        constraints: &TrapezoidProfileConstraints,
        current: &TrapezoidProfileState,
        goal: &TrapezoidProfileState,
    ) -> Self {
        let acceleration = sign * constraints.max_acceleration;
        let velocity_limit = sign * constraints.max_velocity;
        let dx = goal.position - current.position;

        let peak_velocity = sign
            * (f64::max(
                acceleration * dx
                    + (goal.velocity * goal.velocity + current.velocity * current.velocity) / 2.0,
                0.0,
            ))
            .sqrt();

        let (t_1, t_2, t_3);
        if sign * peak_velocity > constraints.max_velocity {
            t_1 = (velocity_limit - current.velocity) / acceleration;
            t_3 = (velocity_limit - goal.velocity) / acceleration;

            let x_1 = (velocity_limit * velocity_limit - current.velocity * current.velocity)
                / (2.0 * acceleration);
            let x_3 = (velocity_limit * velocity_limit - goal.velocity * goal.velocity)
                / (2.0 * acceleration);
            let x_2 = dx - x_1 - x_3;

            t_2 = x_2 / velocity_limit;
        } else {
            t_1 = (peak_velocity - current.velocity) / acceleration;
            t_3 = (peak_velocity - goal.velocity) / acceleration;
            t_2 = 0.0;
        }

        Self {
            t_1: t_1.seconds(),
            t_2: t_2.seconds(),
            t_3: t_3.seconds(),
        }
    }

    fn duration(&self) -> Time {
        self.t_1 + self.t_2 + self.t_3
    }
}
