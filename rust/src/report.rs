//! The original's report text (08049064, 0804c3c0), and the AUCD_DUMP internals dump.

use std::io::{self, Write};

use crate::analysis::{Analyzer, Track, Verdict};
use crate::x87;

pub const RULE: &str = "------------------------------------------------------------\n";


/// C's `%e`. NaN prints as `nan` whatever its sign, as the original's glibc 2.3 did.
pub fn fmt_e(v: f64) -> String {
    if v.is_nan() {
        return "nan".into();
    }
    if v.is_infinite() {
        return if v < 0.0 { "-inf".into() } else { "inf".into() };
    }
    let s = format!("{v:.6e}");
    let (mant, exp) = s.split_once('e').unwrap();
    let exp: i32 = exp.parse().unwrap();
    format!("{mant}e{}{:02}", if exp < 0 { '-' } else { '+' }, exp.abs())
}

/// The name the original prints: basename, truncated to 1023 bytes.
pub fn display_name(path: Option<&[u8]>) -> Vec<u8> {
    match path {
        None => b"stdin".to_vec(),
        Some(p) => {
            let base = match p.iter().rposition(|&c| c == b'/') {
                Some(i) => &p[i + 1..],
                None => p,
            };
            // strncpy into a 0x400 static buffer: stops at the first NUL (impossible here) or 0x3ff.
            base[..base.len().min(0x3ff)].to_vec()
        }
    }
}

pub fn report(out: &mut impl Write, t: &Track, verbose: bool) -> io::Result<()> {
    if verbose {
        writeln!(out, "Detected average hi-boundary frequency: {} Hz", fmt_e(t.hi_b))?;
        writeln!(out, "Detected average lo-boundary frequency: {} Hz", fmt_e(t.lo_b))?;
        writeln!(out, "Detected average hi-cut frequency: {} Hz", fmt_e(t.hi_c))?;
        writeln!(out, "Detected average lo-cut frequency: {} Hz", fmt_e(t.lo_c))?;
        writeln!(out, "Maximum probablis boundary frequency: {} Hz", fmt_e(t.peak_hz))?;
        writeln!(out, "Coefficient of nonlinearity of a phase: {}", fmt_e(t.dev_min))?;
        writeln!(out, "First order smothness: {}", fmt_e(t.counts[1] / t.counts[0]))?;
        writeln!(out, "Second order smothness: {}", fmt_e(t.counts[3] / t.counts[2]))?;
    }
    write!(out, "\n{RULE}")?;
    let pct = x87::trunc_mul(100.0, t.prob);
    match t.verdict {
        Verdict::Mpeg => writeln!(out, "This track looks like MPEG with probability {pct}%")?,
        Verdict::Cdda => writeln!(out, "This track looks like CDDA with probability {pct}%")?,
        Verdict::Unknown => writeln!(out, "Could not qualify the source of this track.")?,
    }
    writeln!(out)
}

/// AUCD_DUMP=1: values the original computes but never prints, in the C reference's format (stderr).
pub fn dump(t: &Track) {
    let i = &t.internals;
    let g = |v: f64| if v.is_nan() { "nan".to_string() } else { format!("{v:.16e}") };
    let mut s = String::new();
    s += &format!("clips {} zc_total {} dev_sum {} dev_cnt {} inv_dev_sum {} inv_dev_cnt {}\n",
                  i.clips, i.zc_total, g(i.dev_sum), g(i.dev_cnt), g(i.inv_dev_sum), g(i.inv_dev_cnt));
    s += &format!("phase_first {} phase_last {}\n", i.phase_first, i.phase_last);
    for (k, v) in i.phase_hist.iter().enumerate() {
        s += &format!("phase_hist {k} {}\n", g(*v));
    }
    s += &format!("fit_singular {}\n", i.fit_singular as i32);
    for (k, v) in i.fit_coef.iter().enumerate() {
        s += &format!("fit_coef {k} {}\n", g(*v));
    }
    for (k, v) in i.phase_fit.iter().enumerate() {
        s += &format!("phase_fit {k} {}\n", g(*v));
    }
    s += &format!("fit_peak {}\n", i.fit_peak);
    s += &format!("gap_b {} gap_c {} ratio_b {} ratio_c {} peak_metric {} peak_metric_hz {}\n",
                  g(i.gap_b), g(i.gap_c), g(i.ratio_b), g(i.ratio_c), g(i.peak_metric), g(i.peak_metric_hz));
    for p in &i.passes {
        s += &format!("pass {} net {} lo {} hi {} cdda {} prob {} conf {} lk_mpeg {} lk_cdda {}\n",
                      p.set, g(p.net), g(p.lo), g(p.hi), p.cdda as i32, g(p.prob), g(p.conf), g(p.lk_mpeg),
                      g(p.lk_cdda));
    }
    eprint!("{s}");
}

pub fn conclusion(out: &mut impl Write, an: &Analyzer) -> io::Result<()> {
    write!(out, "{RULE}Final Conclusion:\n{RULE}")?;
    let (m, c) = (an.disc_mpeg, an.disc_cdda);
    if c + c < m {
        writeln!(out, "These tracks looks like MPEGs with probability {:3}%", x87::trunc_mul(100.0, x87::ratio(m, c)))?;
    } else if m + m < c {
        writeln!(out, "These tracks looks like CDDA with probability {:3}%", x87::trunc_mul(100.0, x87::ratio(c, m)))?;
    } else {
        writeln!(out, "Could not qualify the source of these tracks.")?;
    }
    writeln!(out)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn c_style_e() {
        assert_eq!(fmt_e(16788.123456789), "1.678812e+04");
        assert_eq!(fmt_e(0.0), "0.000000e+00");
        assert_eq!(fmt_e(-0.0), "-0.000000e+00");
        assert_eq!(fmt_e(1.5e-7), "1.500000e-07");
        assert_eq!(fmt_e(1e100), "1.000000e+100");
        assert_eq!(fmt_e(-f64::NAN), "nan");
        assert_eq!(fmt_e(f64::INFINITY), "inf");
    }
}
