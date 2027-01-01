//! Functions for the DARE solver.

use std::fmt;

use nalgebra::{Cholesky, Complex, DMatrix, Dyn, SMatrix};

/// Errors the DARE solver can encounter.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum DAREError {
    /// Q was not symmetric.
    QNotSymmetric,
    /// Q was not positive semidefinite.
    QNotPositiveSemidefinite,
    /// R was not symmetric.
    RNotSymmetric,
    /// R was not positive definite.
    RNotPositiveDefinite,
    /// (A, B) pair was not stabilizable.
    ABNotStabilizable,
    /// (A, C) pair where Q = CᵀC was not detectable.
    ACNotDetectable,
}

impl DAREError {
    /// Converts the error to a string.
    pub const fn as_str(&self) -> &'static str {
        match self {
            Self::QNotSymmetric => "Q was not symmetric.",
            Self::QNotPositiveSemidefinite => "Q was not positive semidefinite.",
            Self::RNotSymmetric => "R was not symmetric.",
            Self::RNotPositiveDefinite => "R was not positive definite.",
            Self::ABNotStabilizable => "(A, B) pair was not stabilizable.",
            Self::ACNotDetectable => "(A, C) pair where Q = CᵀC was not detectable.",
        }
    }
}

impl fmt::Display for DAREError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(self.as_str())
    }
}

impl std::error::Error for DAREError {}

/// Returns true if (A, B) is a stabilizable pair.
pub fn is_stabilizable<const STATES: usize, const INPUTS: usize>(
    a: &SMatrix<f64, STATES, STATES>,
    b: &SMatrix<f64, STATES, INPUTS>,
) -> bool {
    let a_dyn = DMatrix::from_column_slice(STATES, STATES, a.as_slice());
    let b_dyn = DMatrix::from_column_slice(STATES, INPUTS, b.as_slice());
    is_stabilizable_dyn(&a_dyn, &b_dyn)
}

/// Returns true if (A, C) is a detectable pair.
pub fn is_detectable<const STATES: usize, const OUTPUTS: usize>(
    a: &SMatrix<f64, STATES, STATES>,
    c: &SMatrix<f64, OUTPUTS, STATES>,
) -> bool {
    let a_dyn = DMatrix::from_column_slice(STATES, STATES, a.as_slice());
    let c_dyn = DMatrix::from_column_slice(OUTPUTS, STATES, c.as_slice());
    is_detectable_dyn(&a_dyn, &c_dyn)
}

fn is_stabilizable_dyn(a: &DMatrix<f64>, b: &DMatrix<f64>) -> bool {
    let states = a.nrows();
    let inputs = b.ncols();

    let eigenvalues = a.complex_eigenvalues();
    for lambda in eigenvalues.iter() {
        if lambda.norm_sqr() < 1.0 - 1e-9 {
            continue;
        }

        let mut e = DMatrix::<Complex<f64>>::zeros(states, states + inputs);
        for row in 0..states {
            for col in 0..states {
                let mut val = Complex::new(a[(row, col)], 0.0);
                if row == col {
                    val -= *lambda;
                }
                e[(row, col)] = val;
            }
            for col in 0..inputs {
                e[(row, states + col)] = Complex::new(b[(row, col)], 0.0);
            }
        }

        let svd = e.svd(false, false);
        let max_sv = svd.singular_values.iter().copied().fold(0.0_f64, f64::max);
        let tol = 1e-10 * max_sv.max(1.0);
        if svd.rank(tol) < states {
            return false;
        }
    }

    true
}

fn is_detectable_dyn(a: &DMatrix<f64>, c: &DMatrix<f64>) -> bool {
    is_stabilizable_dyn(&a.transpose(), &c.transpose())
}

/// Computes the unique stabilizing solution X to the discrete-time algebraic
/// Riccati equation.
fn dare_detail(
    a: &DMatrix<f64>,
    b: &DMatrix<f64>,
    q: &DMatrix<f64>,
    r_llt: &Cholesky<f64, Dyn>,
) -> DMatrix<f64> {
    let states = a.nrows();

    let mut a_k = a.clone();
    let mut g_k = b * r_llt.solve(&b.transpose());
    let mut h_k;
    let mut h_k1 = q.clone();

    let identity = DMatrix::<f64>::identity(states, states);

    loop {
        h_k = h_k1;

        let w_solver = (&identity + &g_k * &h_k).lu();

        let v_1 = w_solver
            .solve(&a_k)
            .expect("W matrix in DARE solver was singular");

        let v_2 = w_solver
            .solve(&g_k)
            .expect("W matrix in DARE solver was singular");

        g_k += &a_k * &v_2 * a_k.transpose();
        h_k1 = &h_k + v_1.transpose() * &h_k * &a_k;
        a_k = &a_k * &v_1;

        if (&h_k1 - &h_k).norm() <= 1e-10 * h_k1.norm() {
            break;
        }
    }

    h_k1
}

/// Computes the unique stabilizing solution X to the discrete-time algebraic
/// Riccati equation:
///
///   AᵀXA − X − AᵀXB(BᵀXB + R)⁻¹BᵀXA + Q = 0
pub fn dare<const STATES: usize, const INPUTS: usize>(
    a: &SMatrix<f64, STATES, STATES>,
    b: &SMatrix<f64, STATES, INPUTS>,
    q: &SMatrix<f64, STATES, STATES>,
    r: &SMatrix<f64, INPUTS, INPUTS>,
    check_preconditions: bool,
) -> Result<SMatrix<f64, STATES, STATES>, DAREError> {
    let a_dyn = DMatrix::from_column_slice(STATES, STATES, a.as_slice());
    let b_dyn = DMatrix::from_column_slice(STATES, INPUTS, b.as_slice());
    let q_dyn = DMatrix::from_column_slice(STATES, STATES, q.as_slice());
    let r_dyn = DMatrix::from_column_slice(INPUTS, INPUTS, r.as_slice());

    if check_preconditions && (&r_dyn - r_dyn.transpose()).norm() > 1e-10 {
        return Err(DAREError::RNotSymmetric);
    }

    let r_llt = r_dyn.cholesky().ok_or(DAREError::RNotPositiveDefinite)?;

    if check_preconditions {
        if (&q_dyn - (&q_dyn).transpose()).norm() > 1e-10 {
            return Err(DAREError::QNotSymmetric);
        }

        let q_eigen = q_dyn.clone().symmetric_eigen();
        if q_eigen.eigenvalues.iter().any(|&val| val < -1e-10) {
            return Err(DAREError::QNotPositiveSemidefinite);
        }

        if !is_stabilizable_dyn(&a_dyn, &b_dyn) {
            return Err(DAREError::ABNotStabilizable);
        }

        let sqrt_lambda = q_eigen.eigenvalues.map(|v| v.max(0.0).sqrt());
        let c = DMatrix::from_diagonal(&sqrt_lambda) * q_eigen.eigenvectors.transpose();

        if !is_detectable_dyn(&a_dyn, &c) {
            return Err(DAREError::ACNotDetectable);
        }
    }

    let sol = dare_detail(&a_dyn, &b_dyn, &q_dyn, &r_llt);
    Ok(SMatrix::from_column_slice(sol.as_slice()))
}
