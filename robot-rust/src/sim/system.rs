//! A simulated linear system.

use crate::math::prelude::*;
use crate::prelude::*;

#[cfg(simulation)]
fn make_white_noise_vector<const N: usize>(std_devs: [f64; N]) -> nalgebra::SVector<f64, N> {
    use rand_distr::Distribution;

    let mut rng = rand::rng();

    nalgebra::SVector::from_fn(|i, _| {
        let std_dev = std_devs[i];
        if std_dev == 0.0 {
            0.0
        } else {
            let distr = rand_distr::Normal::new(0.0, std_dev)
                .expect("Std dev must be finite and non-negative");
            distr.sample(&mut rng)
        }
    })
}

fn desaturate_input_vector<const N: usize>(
    u: nalgebra::SVector<f64, N>,
    max_magnitude: f64,
) -> nalgebra::SVector<f64, N> {
    let max_value = u.amax();

    if max_value > max_magnitude {
        u * max_magnitude / max_value
    } else {
        u
    }
}

/// This type helps simulate linear systems. This type shouldn't be used in user
/// code to preserve simulation/periodic likeness in the code.
///
/// To use this class, do the following in the in the [`Periodic`] schedule when
/// simulating.
///
/// Call the [`LinearSystemSim::set_input`] method with the inputs to your
/// system (generally voltage). Call the [`LinearSystemSim::update`] method to
/// update the simulation. Set simulated sensor readings with the simulated
/// position in the [`LinearSystemSim::get_output`] method.
#[derive(Debug, Clone, Deref, DerefMut)]
pub struct LinearSystemSim<const STATES: usize, const INPUTS: usize, const OUTPUTS: usize> {
    /// State vector.
    pub x: nalgebra::SVector<f64, STATES>,
    /// Input vector.
    pub u: nalgebra::SVector<f64, INPUTS>,
    /// Output vector.
    pub y: nalgebra::SVector<f64, OUTPUTS>,
    /// The plant that represents the linear system.
    #[deref]
    #[deref_mut]
    pub plant: LinearSystem<STATES, INPUTS, OUTPUTS>,
    /// The standard deviations of the measurements, used for adding noise to
    /// the measurements.
    pub measurement_std_devs: [f64; OUTPUTS],
}

impl<const STATES: usize, const INPUTS: usize, const OUTPUTS: usize>
    LinearSystemSim<STATES, INPUTS, OUTPUTS>
{
    /// Creates a simulated generic linear system.
    pub fn new(system: LinearSystem<STATES, INPUTS, OUTPUTS>) -> Self {
        Self {
            x: nalgebra::SVector::zeros(),
            u: nalgebra::SVector::zeros(),
            y: nalgebra::SVector::zeros(),
            plant: system,
            measurement_std_devs: std::array::repeat(0.0),
        }
    }

    /// Set the standard deviations, which are used for adding noise to the
    /// measurements.
    pub fn with_std_devs(mut self, measurement_std_devs: [f64; OUTPUTS]) -> Self {
        self.measurement_std_devs = measurement_std_devs;
        self
    }

    /// Updates the simulation.
    pub fn update(&mut self, #[allow(unused)] dt: Time) {
        #[cfg(simulation)]
        {
            self.x = self.update_x(self.x, self.u, dt);
            self.y = self.plant.calculate_y(self.x, self.u)
                + make_white_noise_vector(self.measurement_std_devs);
        }
    }

    /// Sets the system state.
    pub fn set_state(&mut self, state: nalgebra::SVector<f64, STATES>) {
        self.x = state;
        self.y = self.plant.calculate_y(self.x, self.u);
    }

    /// Returns an element of the current output of the plant.
    pub fn get_output(&self, row: usize) -> f64 {
        self.y[row]
    }

    /// Sets a system input.
    pub fn set_input(&mut self, row: usize, value: f64) {
        self.u[(row, 0)] = value;
    }

    /// Gets a system input.
    pub fn get_input(&self, row: usize) -> f64 {
        self.u[row]
    }

    #[allow(unused)]
    fn update_x(
        &self,
        current_x_hat: nalgebra::SVector<f64, STATES>,
        u: nalgebra::SVector<f64, INPUTS>,
        dt: Time,
    ) -> nalgebra::SVector<f64, STATES> {
        self.plant.calculate_x(current_x_hat, u, dt)
    }

    pub(crate) fn clamp_input(&mut self, max_input: f64) {
        self.u = desaturate_input_vector(self.u, max_input)
    }
}
