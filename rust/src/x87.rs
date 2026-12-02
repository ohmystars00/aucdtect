//! Just enough of an x87 80-bit extended float to reproduce the original's integer conversions.
//!
//! The original evaluates expressions such as `(int)(100.0 * p)` in 80-bit registers and
//! truncates (fldcw + fistp). In plain f64, `100.0 * 0.95` rounds up to exactly 95.0, while the
//! x87 product is 94.99999999999999556 and truncates to 94; the original prints 94%. Every
//! float-to-int conversion in the original goes through this type so the boundaries match.
//!
//! Rounding is round-to-nearest-even at 64 mantissa bits (the Linux default control word).

#[derive(Clone, Copy, Debug, PartialEq)]
pub enum X80 {
    Nan,
    Inf(bool),
    Zero(bool),
    /// value = m * 2^(e - 63), with the top bit of m set.
    Fin { neg: bool, m: u64, e: i32 },
}

impl X80 {
    pub fn from_f64(x: f64) -> X80 {
        let bits = x.to_bits();
        let neg = bits >> 63 != 0;
        let exp = ((bits >> 52) & 0x7ff) as i32;
        let frac = bits & ((1 << 52) - 1);
        match (exp, frac) {
            (0x7ff, 0) => X80::Inf(neg),
            (0x7ff, _) => X80::Nan,
            (0, 0) => X80::Zero(neg),
            (0, f) => {
                let lz = f.leading_zeros() as i32;
                X80::Fin { neg, m: f << lz, e: -1074 + (63 - lz) }
            }
            (e, f) => X80::Fin { neg, m: (f | 1 << 52) << 11, e: e - 1023 },
        }
    }

    /// Round value = m * 2^s (m != 0) to 64 mantissa bits. Bit 0 of `m` may carry a sticky bit.
    fn round(neg: bool, m: u128, s: i32) -> X80 {
        let lz = m.leading_zeros() as i32;
        let m = m << lz;
        let mut e = s - lz + 127;
        let mut hi = (m >> 64) as u64;
        let lo = m as u64;
        const HALF: u64 = 1 << 63;
        if lo > HALF || (lo == HALF && hi & 1 == 1) {
            hi = hi.wrapping_add(1);
            if hi == 0 {
                hi = 1 << 63;
                e += 1;
            }
        }
        X80::Fin { neg, m: hi, e }
    }

    pub fn mul(self, o: X80) -> X80 {
        use X80::*;
        match (self, o) {
            (Nan, _) | (_, Nan) => Nan,
            (Inf(_), Zero(_)) | (Zero(_), Inf(_)) => Nan,
            (Inf(a), b) | (b, Inf(a)) => Inf(a ^ b.is_neg()),
            (Zero(a), b) | (b, Zero(a)) => Zero(a ^ b.is_neg()),
            (Fin { neg: na, m: ma, e: ea }, Fin { neg: nb, m: mb, e: eb }) => {
                X80::round(na ^ nb, ma as u128 * mb as u128, ea + eb - 126)
            }
        }
    }

    pub fn div(self, o: X80) -> X80 {
        use X80::*;
        match (self, o) {
            (Nan, _) | (_, Nan) | (Inf(_), Inf(_)) | (Zero(_), Zero(_)) => Nan,
            (Inf(a), b) => Inf(a ^ b.is_neg()),
            (a, Inf(b)) => Zero(a.is_neg() ^ b),
            (Zero(a), b) => Zero(a ^ b.is_neg()),
            (a, Zero(b)) => Inf(a.is_neg() ^ b),
            (Fin { neg: na, m: ma, e: ea }, Fin { neg: nb, m: mb, e: eb }) => {
                // floor(ma * 2^128 / mb) in two steps, keeping a sticky bit for the remainder.
                let d = mb as u128;
                let n1 = (ma as u128) << 64;
                let (q1, r1) = (n1 / d, n1 % d);
                let n2 = r1 << 64;
                let (q2, r2) = (n2 / d, n2 % d);
                let sticky = (q2 & 3 != 0) || r2 != 0;
                let q = (q1 << 62) | (q2 >> 2) | sticky as u128;
                X80::round(na ^ nb, q, ea - eb - 126)
            }
        }
    }

    pub fn add(self, o: X80) -> X80 {
        use X80::*;
        match (self, o) {
            (Nan, _) | (_, Nan) => Nan,
            (Inf(a), Inf(b)) => if a == b { Inf(a) } else { Nan },
            (Inf(a), _) | (_, Inf(a)) => Inf(a),
            (Zero(a), Zero(b)) => Zero(a && b),
            (Zero(_), b) => b,
            (a, Zero(_)) => a,
            (Fin { neg: na, m: ma, e: ea }, Fin { neg: nb, m: mb, e: eb }) => {
                // Order by magnitude so the subtraction cannot go negative.
                let ((na, ma, ea), (nb, mb, eb)) = if (ea, ma) >= (eb, mb) {
                    ((na, ma, ea), (nb, mb, eb))
                } else {
                    ((nb, mb, eb), (na, ma, ea))
                };
                let a = (ma as u128) << 62;
                let d = (ea - eb) as u32;
                let full = (mb as u128) << 62;
                let (b, sticky) = if d > 127 {
                    (0, true)
                } else {
                    (full >> d, full & ((1u128 << d) - 1) != 0)
                };
                let s = ea - 63 - 62;
                if na == nb {
                    X80::round(na, (a + b) | sticky as u128, s)
                } else {
                    // A truncated subtrahend makes the true difference slightly smaller.
                    let diff = if sticky { (a - b - 1) | 1 } else { a - b };
                    if diff == 0 { Zero(false) } else { X80::round(na, diff, s) }
                }
            }
        }
    }

    pub fn negate(self) -> X80 {
        match self {
            X80::Nan => X80::Nan,
            X80::Inf(n) => X80::Inf(!n),
            X80::Zero(n) => X80::Zero(!n),
            X80::Fin { neg, m, e } => X80::Fin { neg: !neg, m, e },
        }
    }

    pub fn sub(self, o: X80) -> X80 {
        self.add(o.negate())
    }

    fn is_neg(self) -> bool {
        match self {
            X80::Nan => false,
            X80::Inf(n) | X80::Zero(n) | X80::Fin { neg: n, .. } => n,
        }
    }

    /// fistp with truncation: out-of-range, infinite and NaN values give the "integer
    /// indefinite" 0x80000000.
    pub fn to_i32(self) -> i32 {
        match self {
            X80::Nan | X80::Inf(_) => i32::MIN,
            X80::Zero(_) => 0,
            X80::Fin { neg, m, e } => {
                if e >= 31 {
                    return i32::MIN;
                }
                let ip = if e < 0 { 0 } else { (m >> (63 - e)) as i32 };
                if neg { -ip } else { ip }
            }
        }
    }

    /// fstpl: round to double (nearest-even), including the subnormal range.
    pub fn to_f64(self) -> f64 {
        match self {
            X80::Nan => f64::NAN,
            X80::Inf(n) => if n { f64::NEG_INFINITY } else { f64::INFINITY },
            X80::Zero(n) => if n { -0.0 } else { 0.0 },
            X80::Fin { neg, m, e } => {
                let sign = if neg { -1.0 } else { 1.0 };
                if e > 1023 {
                    return sign * f64::INFINITY;
                }
                let keep = if e >= -1022 { 53 } else { 1075 + e };
                if keep <= 0 {
                    // Below half the smallest subnormal, or exactly half (ties to even: zero).
                    let up = keep == 0 && m != 1 << 63;
                    return sign * if up { f64::from_bits(1) } else { 0.0 };
                }
                let drop = (64 - keep) as u32;
                let mut q = m >> drop;
                let rem = m & ((1u64 << drop) - 1);
                let half = 1u64 << (drop - 1);
                if rem > half || (rem == half && q & 1 == 1) {
                    q += 1;
                }
                sign * (q as f64) * pow2(e + 1 - keep)
            }
        }
    }
}

fn pow2(k: i32) -> f64 {
    debug_assert!((-1074..=1023).contains(&k));
    if k >= -1022 {
        f64::from_bits(((k + 1023) as u64) << 52)
    } else {
        f64::from_bits(1u64 << (k + 1074))
    }
}

pub fn x(v: f64) -> X80 {
    X80::from_f64(v)
}

/// `(int)(a * b)` evaluated on the x87.
pub fn trunc_mul(a: f64, b: f64) -> i32 {
    x(a).mul(x(b)).to_i32()
}

/// `a / (a + b)` evaluated on the x87 and stored to a double.
pub fn ratio(a: f64, b: f64) -> f64 {
    x(a).div(x(a).add(x(b))).to_f64()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn percent_boundary() {
        assert_eq!(trunc_mul(100.0, 0.95), 94);
        assert_eq!(trunc_mul(100.0, 0.5), 50);
        assert_eq!(trunc_mul(100.0, f64::NAN), i32::MIN);
        assert_eq!(trunc_mul(100.0, -0.257), -25);
    }

    #[test]
    fn roundtrip_and_ops_match_f64_when_exact() {
        for &v in &[1.0, -3.5, 1e-300, 5e-324, 1.7976931348623157e308, 0.1, 123456.789] {
            assert_eq!(x(v).to_f64().to_bits(), (v as f64).to_bits());
        }
        // Exact in both formats.
        assert_eq!(x(3.0).add(x(0.25)).to_f64(), 3.25);
        assert_eq!(x(3.0).add(x(-5.0)).to_f64(), -2.0);
        assert_eq!(x(1.0).div(x(4.0)).to_f64(), 0.25);
        // Double rounding of a 64-bit result back to 53 bits still agrees for a simple quotient.
        assert_eq!(x(1.0).div(x(3.0)).to_f64(), 1.0 / 3.0);
        assert_eq!(x(2.0).mul(x(0.1)).to_f64(), 0.2);
    }

    #[test]
    fn extended_sum_differs_from_f64() {
        // 0.3 + 0.7 rounds to 1.0 in f64 but not at 64 bits.
        let s = x(0.3).add(x(0.7));
        assert!(s != x(1.0));
        assert_eq!(s.to_f64(), 1.0);
    }
}
