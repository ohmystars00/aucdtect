//! Householder QR least squares (Numerical Recipes qrdcmp / qrsolv / rsolv: 0805ce20, 0805d324,
//! 0805d200 and helpers 0805cc70, 0805cd10, 0805cd9c, 0805d180, 0805d2a4). The original passes
//! 200-column matrices; only the leading n x n block is ever touched.
//!
//! The only caller fits a quartic to histograms that often have fewer than five occupied bins, so
//! the system is frequently rank-deficient and the result is pure rounding noise. To reproduce that
//! noise exactly, every statement is evaluated as the original's machine code does: x87 80-bit
//! arithmetic, rounded to double at each store (checked against the original with
//! harness/trace_orig).

use crate::x87::{x, X80};

pub const N: usize = 5;
pub type Mat = [[f64; N]; N];

fn st(v: X80) -> f64 {
    v.to_f64()
}

/// s + a * b with the product kept at 80 bits, stored to a double.
fn mac(s: f64, a: f64, b: f64) -> f64 {
    st(x(s).add(x(a).mul(x(b))))
}

/// max |a[i][k]| for i >= k (0805cc70)
fn col_max(a: &Mat, k: usize, n: usize) -> f64 {
    let mut m = 0.0f64;
    for i in k..n {
        m = if m < a[i][k].abs() { a[i][k].abs() } else { m };
    }
    m
}

/// column norm from row k (0805cd10). libm sqrt; its result is stored to a double by the caller.
fn col_norm(a: &Mat, k: usize, n: usize) -> f64 {
    let mut s = 0.0;
    for i in k..n {
        s = mac(s, a[i][k], a[i][k]);
    }
    s.sqrt()
}

/// dot of columns k and j from row k (0805cd9c)
fn col_dot(a: &Mat, k: usize, n: usize, j: usize) -> f64 {
    let mut s = 0.0;
    for i in k..n {
        s = mac(s, a[i][k], a[i][j]);
    }
    s
}

/// qrdcmp: returns true if singular.
pub fn decompose(a: &mut Mat, c: &mut [f64; N], d: &mut [f64; N], n: usize) -> bool {
    let mut sing = false;
    for k in 0..n - 1 {
        let scale = col_max(a, k, n);
        if scale <= 0.0 {
            c[k] = 0.0;
            d[k] = 0.0;
            sing = true;
        } else {
            for i in k..n {
                a[i][k] = st(x(a[i][k]).div(x(scale)));
            }
            let mut sigma = col_norm(a, k, n);
            if a[k][k] <= 0.0 {
                sigma = -sigma;
            }
            a[k][k] = st(x(a[k][k]).add(x(sigma)));
            c[k] = st(x(sigma).mul(x(a[k][k])));
            d[k] = st(x(-scale).mul(x(sigma)));
        }
        for j in k + 1..n {
            let tau = st(x(col_dot(a, k, n, j)).div(x(c[k])));
            for i in k..n {
                a[i][j] = st(x(a[i][j]).sub(x(tau).mul(x(a[i][k]))));
            }
        }
    }
    if a[n - 1][n - 1] <= 0.0 {
        sing = true;
    }
    d[n - 1] = a[n - 1][n - 1];
    sing
}

/// rsolv: back substitution with R (upper triangle of a, diagonal d).
fn rsolve(a: &Mat, d: &[f64; N], b: &mut [f64; N], n: usize) {
    b[n - 1] = st(x(b[n - 1]).div(x(d[n - 1])));
    for i in (0..n - 1).rev() {
        // 0805d180: sum_{j>i} a[i][j] b[j]
        let mut s = 0.0;
        for j in i + 1..n {
            s = mac(s, a[i][j], b[j]);
        }
        b[i] = st(x(b[i]).sub(x(s)).div(x(d[i])));
    }
}

/// qrsolv: solve A x = b in place given the decomposition.
pub fn solve(a: &Mat, c: &[f64; N], d: &[f64; N], b: &mut [f64; N], n: usize) {
    for j in 0..n - 1 {
        // 0805d2a4: sum_{i>=j} a[i][j] b[i]
        let mut s = 0.0;
        for i in j..n {
            s = mac(s, a[i][j], b[i]);
        }
        let tau = st(x(s).div(x(c[j])));
        for i in j..n {
            b[i] = st(x(b[i]).sub(x(tau).mul(x(a[i][j]))));
        }
    }
    rsolve(a, d, b, n);
}
