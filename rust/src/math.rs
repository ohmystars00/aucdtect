//! The transcendental functions the analysis needs. On Linux/glibc they are the platform's (glibc's
//! log/log10/atan2 reproduce the original's results bit for bit, even the rounding noise of its
//! unused phase fit). Elsewhere they come from the pure-Rust `libm` crate (a port of musl's) rather
//! than each platform's own maths library, so those builds are deterministic; on the test corpus
//! and 632 library tracks it changes no printed output, only that unused fit (by ~1e-8 relative).
//! sqrt is exactly rounded everywhere and stays a hardware instruction.

#[cfg(all(target_os = "linux", target_env = "gnu"))]
mod imp {
    pub fn ln(x: f64) -> f64 { x.ln() }
    pub fn log10(x: f64) -> f64 { x.log10() }
    pub fn atan2(y: f64, x: f64) -> f64 { y.atan2(x) }
}

#[cfg(not(all(target_os = "linux", target_env = "gnu")))]
mod imp {
    pub fn ln(x: f64) -> f64 { libm::log(x) }
    pub fn log10(x: f64) -> f64 { libm::log10(x) }
    pub fn atan2(y: f64, x: f64) -> f64 { libm::atan2(y, x) }
}

pub use imp::{atan2, ln, log10};

/// x^n for the small non-negative integer powers of small integers used in the phase fit; exact,
/// as the original's pow() is for these arguments.
pub fn powi(x: f64, n: usize) -> f64 {
    let mut r = 1.0;
    for _ in 0..n {
        r *= x;
    }
    r
}
