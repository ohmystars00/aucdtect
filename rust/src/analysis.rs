//! Per-block spectral analysis (0804a044 and helpers) and the per-track summary (0804aac0).
//!
//! State that the original keeps across blocks and tracks without resetting (the magnitude
//! spectrum, the sample and complex buffers) is kept here too, because later blocks read it.
//!
//! Everything the original computes is computed here, including results it never uses; those are
//! returned in `Internals` (printed by AUCD_DUMP=1) and marked "unused".

use crate::classify::{self, Source};
use crate::fht::fht;
use crate::math;
use crate::qr;
use crate::x87::x;

pub const BLOCK: usize = 0x2000;
const HALF: usize = BLOCK / 2;
const NHIST: usize = 30000;

// The original keeps the boundary histograms, the smoothing buffer and the log-spectrum sums
// contiguously, and out-of-range histogram bins (high sample rates) spill into the next array.
// They share one buffer here so that spill lands in the same place.
const HI_B: usize = 0;
const LO_B: usize = NHIST;
const HI_C: usize = 2 * NHIST;
const LO_C: usize = 3 * NHIST;
const SMOOTH: usize = 4 * NHIST;
const LOGSUM: usize = 5 * NHIST;
const LOGSQ: usize = LOGSUM + HALF;
const REGION: usize = LOGSQ + HALF;

/// The original takes a third classifier pass only if the first int of its state block is non-zero;
/// it is never written (always 0), so weight set 2 and the "default" set are unreachable. The code
/// path is kept, switched off by this constant.
const THIRD_PASS: bool = false;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Verdict {
    Mpeg,
    Cdda,
    Unknown,
}

/// One classifier pass: weight set, network output and range, verdict, likelihoods.
pub struct Pass {
    pub set: usize,
    pub net: f64,
    pub lo: f64,
    pub hi: f64,
    pub cdda: bool,
    pub prob: f64,
    pub conf: f64,
    pub lk_mpeg: f64,
    pub lk_cdda: f64,
}

/// Values the original computes per track and never prints (most are never read at all).
pub struct Internals {
    pub clips: i32,
    pub zc_total: i32,
    pub dev_sum: f64,
    pub dev_cnt: f64,
    pub inv_dev_sum: f64,
    pub inv_dev_cnt: f64,
    /// Log-smoothed phase-deviation histogram, its occupied range, the quartic fit's coefficients
    /// and values, and the first local maximum of the fit after `phase_first`.
    pub phase_hist: [f64; 60],
    pub phase_first: i32,
    pub phase_last: i32,
    pub fit_coef: [f64; 5],
    pub fit_singular: bool,
    pub phase_fit: [f64; 60],
    pub fit_peak: i32,
    pub gap_b: f64,
    pub gap_c: f64,
    pub ratio_b: f64,
    pub ratio_c: f64,
    /// Strongest spectral-peak metric (it vetoes MPEG verdicts when > 0) and its bin in Hz.
    pub peak_metric: f64,
    pub peak_metric_hz: f64,
    pub passes: Vec<Pass>,
}

/// What the report prints for one track.
pub struct Track {
    pub hi_b: f64,
    pub lo_b: f64,
    pub hi_c: f64,
    pub lo_c: f64,
    pub peak_hz: f64,
    pub dev_min: f64,
    /// Blocks in which each boundary was found: hi_b, lo_b, hi_c, lo_c.
    pub counts: [f64; 4],
    pub verdict: Verdict,
    pub prob: f64,
    pub internals: Internals,
}

pub struct Analyzer {
    samples: Vec<f64>,
    cbuf: Vec<f64>, // interleaved re, im
    fhtbuf: Vec<f64>,
    mag: Vec<f64>,
    logmag: Vec<f64>,
    region: Vec<f64>,
    nblocks: i32,
    zc_block: i32,
    counts: [f64; 4],
    dev_min: f64,
    // Unused by the original's decisions:
    clips: i32,
    zc_total: i32,
    phase_hist: [f64; 60],
    dev_sum: f64,
    dev_cnt: f64,
    inv_dev_sum: f64,
    inv_dev_cnt: f64,
    /// -d accumulators: products of the per-track likelihoods.
    pub disc_mpeg: f64,
    pub disc_cdda: f64,
}

impl Analyzer {
    pub fn new() -> Analyzer {
        Analyzer {
            samples: vec![0.0; BLOCK],
            cbuf: vec![0.0; 2 * BLOCK],
            fhtbuf: vec![0.0; BLOCK],
            mag: vec![0.0; BLOCK],
            logmag: vec![0.0; BLOCK],
            region: vec![0.0; REGION],
            nblocks: 0,
            zc_block: 0,
            counts: [0.0; 4],
            dev_min: 10.0,
            clips: 0,
            zc_total: 0,
            phase_hist: [0.0; 60],
            dev_sum: 0.0,
            dev_cnt: 0.0,
            inv_dev_sum: 0.0,
            inv_dev_cnt: 0.0,
            disc_mpeg: 1.0,
            disc_cdda: 1.0,
        }
    }

    /// Per-track reset (080497c4). The original also sets two option flags (RMS normalisation,
    /// zero-difference counting) that are always on, clears an unused int, and fills an unused
    /// 8192-entry array with 1.0; those are constant here.
    pub fn reset(&mut self) {
        self.nblocks = 0;
        self.zc_block = 0;
        self.zc_total = 0;
        self.clips = 0;
        self.phase_hist = [0.0; 60];
        self.region.fill(0.0);
        self.counts = [0.0; 4];
        self.dev_sum = 0.0;
        self.dev_cnt = 0.0;
        self.inv_dev_sum = 0.0;
        self.inv_dev_cnt = 0.0;
        self.dev_min = 10.0;
    }

    /// First difference, clip handling, zero-difference count, RMS normalisation to 10000
    /// (080499f0). Modifies the samples in place, as the original does.
    fn difference(&mut self, n: usize) {
        let src = &mut self.samples;
        let cbuf = &mut self.cbuf;
        cbuf.fill(0.0);
        self.zc_block = 0;
        let mut energy = 0.0;
        let mut prev = 0.0;
        for i in 0..n {
            // ORIGINAL QUIRK: compares for equality with 32768.0 and -32767.0.
            if src[i] == 32768.0 || src[i] == -32767.0 {
                src[i] = if i == 0 { 0.0 } else { src[i] - 1.0 };
                self.clips += 1;
            }
            cbuf[i * 2] = src[i] - prev;
            if cbuf[i * 2] == 0.0 && i > 0 {
                self.zc_block += 1;
                self.zc_total += 1;
            }
            cbuf[i * 2 + 1] = 0.0;
            prev = src[i];
            if i > 0 {
                energy = energy + cbuf[i * 2] * cbuf[i * 2];
            }
        }
        if energy > 0.0 {
            let mut scale = (energy / (n as i32 - 1) as f64).sqrt();
            scale = 10000.0 / scale;
            for i in 0..n {
                cbuf[i * 2] = cbuf[i * 2] * scale;
            }
        }
        cbuf[0] = 0.0;
    }

    /// FHT of the real part, converted to a complex spectrum, then magnitudes (08049c60).
    fn spectrum(&mut self) {
        let n = BLOCK;
        let cbuf = &mut self.cbuf;
        let mag = &mut self.mag;
        for i in 0..n {
            self.fhtbuf[i] = cbuf[i * 2];
        }
        fht(&mut self.fhtbuf);
        let f = &self.fhtbuf;
        let half = n / 2;
        for i in 0..half {
            cbuf[i * 2] = (f[i + half] + f[half - i]) / 2.0;
            cbuf[i * 2 + 1] = (f[i + half] - f[half - i]) / 2.0;
        }
        for i in 1..half {
            cbuf[(n - i) * 2] = cbuf[i * 2];
            cbuf[(n - i) * 2 + 1] = -cbuf[i * 2 + 1];
        }
        for i in 0..n {
            if i & 1 == 0 {
                cbuf[i * 2 + 1] = -cbuf[i * 2 + 1];
            } else {
                cbuf[i * 2] = -cbuf[i * 2];
            }
        }
        let modulus = |c: &[f64], k: usize| (c[k * 2 + 1] * c[k * 2 + 1] + c[k * 2] * c[k * 2]).sqrt();
        mag[half] = 0.0;
        // ORIGINAL QUIRK: the mirror copies read entries this pass has not written yet, so the upper
        // half carries values from the previous block (or track).
        for i in 0..half {
            mag[i] = modulus(cbuf, half - i - 1);
            mag[n - i - 1] = mag[half - i - 1];
        }
        for i in 1..half {
            mag[i] = modulus(cbuf, half - i - 1);
            mag[n - i] = mag[half - i - 1];
        }
    }

    /// Analyse one block of 8192 interleaved samples (0804a044).
    pub fn block(&mut self, pcm: &[i16; BLOCK], rate: i32, channels: u32) {
        for ch in 0..channels as usize {
            // Deinterleave (0804c668).
            let mut n = 0;
            let mut p = ch;
            while p < BLOCK {
                self.samples[n] = pcm[p] as f64;
                n += 1;
                p += channels as usize;
            }
            self.difference(n);
            self.spectrum();
            for k in 0..HALF {
                let mut v = self.mag[k];
                v = if k == 0 { v * 0.0 } else { v * (1.0 / k as f64) };
                let d = math::log10(0.000244140625 + v);
                self.region[LOGSUM + k] = self.region[LOGSUM + k] + d;
                self.region[LOGSQ + k] = self.region[LOGSQ + k] + d * d;
            }
            self.nblocks = self.nblocks.wrapping_add(1);
        }
        // Blocks with many repeated samples (in the last channel) are skipped from here on.
        if self.zc_block >= 4001 {
            return;
        }

        // Phase smoothness over the top of the spectrum.
        let mut prev = 0.0;
        let mut sum = 0.0;
        let mut sumsq = 0.0;
        for i in 0x1e70..0x1fff {
            let ph = math::atan2(self.cbuf[i * 2], self.cbuf[i * 2 + 1]);
            let d = ph - prev;
            sumsq = sumsq + d * d;
            sum = sum + d;
            prev = ph;
        }
        let dev = ((sumsq - sum * sum) / 399.0).sqrt();
        // Unused: histogram of dev (feeds only the phase fit) and running sums.
        let bin = crate::x87::trunc_mul(30.0, dev / 4.0).wrapping_add(2);
        if (0..30).contains(&bin) {
            self.phase_hist[bin as usize] = self.phase_hist[bin as usize] + 1.0;
        }
        if dev > 0.0 {
            self.inv_dev_sum = self.inv_dev_sum + 1.0 / dev;
            self.inv_dev_cnt = self.inv_dev_cnt + 1.0;
            self.dev_sum = self.dev_sum + dev;
            self.dev_cnt = self.dev_cnt + 1.0;
        }
        if dev != 0.0 && dev < self.dev_min {
            self.dev_min = dev;
        }

        for i in 0..BLOCK {
            self.logmag[i] = math::ln(self.mag[i] + 1.0);
        }

        // Scan down from the top for the first bin where the spectrum's range over a 100-bin window
        // jumps relative to the window 25 bins below.
        let (mut b_hi, mut b_lo, mut c_hi, mut c_lo) = (0usize, 0usize, 0usize, 0usize);
        let mut i = 0x1fff;
        while i > 0x10c8 {
            let (mut max1, mut min1, mut max2, mut min2) = (0.0f64, 0.0f64, 0.0f64, 0.0f64);
            let (mut max3, mut min3, mut max4, mut min4) = (0.0f64, 0.0f64, 0.0f64, 0.0f64);
            for j in 0..100 {
                let v = self.logmag[i - j];
                if j == 0 || max1 < v { max1 = v; }
                if j == 0 || v < min1 { min1 = v; }
                let v = self.logmag[i - j - 25];
                if j == 0 || max2 < v { max2 = v; }
                if j == 0 || v < min2 { min2 = v; }
                let v = self.mag[i - j];
                if j == 0 || max3 < v { max3 = v; }
                if j == 0 || v < min3 { min3 = v; }
                let v = self.mag[i - j - 25];
                if j == 0 || max4 < v { max4 = v; }
                if j == 0 || v < min4 { min4 = v; }
            }
            if 1.3 * (max1 - min1) < (max2 - min2).abs() && b_hi == 0 { b_hi = i; }
            if 1.9 * (max1 - min1) < (max2 - min2).abs() && b_lo == 0 { b_lo = i; }
            if 1.2 * (max3 - min3) < (max4 - min4).abs() && c_hi == 0 { c_hi = i; }
            if 2.4 * (max3 - min3) < (max4 - min4).abs() && c_lo == 0 { c_lo = i; }
            if b_hi != 0 && b_lo != 0 && c_hi != 0 {
                break;
            }
            i -= 1;
        }
        for (slot, (hist, bin)) in [(HI_B, b_hi), (LO_B, b_lo), (HI_C, c_hi), (LO_C, c_lo)].into_iter().enumerate() {
            if bin != 0 {
                // Bin to Hz in 32-bit arithmetic as in the original. Bins past the end of the
                // shared buffer would be out of the original's heap block; they are dropped.
                let hz = ((bin as i32 - 0x100a).wrapping_mul(rate) as u32 >> 13) as usize;
                if let Some(h) = self.region.get_mut(hist + hz) {
                    *h = *h + 1.0;
                }
                self.counts[slot] = self.counts[slot] + 1.0;
            }
        }
    }

    /// Unused by the original: log-smooth the phase-deviation histogram and fit a weighted quartic
    /// to it, then step to the fit's first local maximum.
    fn phase_fit(&mut self) -> ([f64; 60], i32, i32, [f64; 5], bool, [f64; 60], i32) {
        let h = &mut self.phase_hist;
        for v in h.iter_mut() {
            *v = math::ln(*v + 1.0);
        }
        for i in (1..60).rev() {
            h[i] = (h[i] * h[i - 1]).sqrt();
        }
        let mut first = 0i32;
        while first < 60 && h[first as usize] <= 0.0 {
            first += 1;
        }
        let mut last = 59i32;
        while last > -1 && h[last as usize] <= 0.0 {
            last -= 1;
        }
        let mut a: qr::Mat = [[0.0; qr::N]; qr::N];
        let mut b = [0.0; qr::N];
        for n in first..=last {
            let w = h[n as usize];
            let xv = (n - first) as f64;
            // As the machine code evaluates it (0804ad9d..0804af32): x87 products, stored to
            // doubles. The powers are small integers, exact either way.
            for i in 0..qr::N {
                for j in 0..qr::N {
                    let pr = math::powi(xv, i);
                    let pc = math::powi(xv, j);
                    a[i][j] = x(a[i][j]).add(x(pr).mul(x(w)).mul(x(pc))).to_f64();
                }
                let pr = math::powi(xv, i);
                b[i] = x(b[i]).add(x(w).mul(x(w)).mul(x(pr))).to_f64();
            }
        }
        let (mut c, mut d) = ([0.0; qr::N], [0.0; qr::N]);
        let singular = qr::decompose(&mut a, &mut c, &mut d, qr::N);
        qr::solve(&a, &c, &d, &mut b, qr::N);
        let mut fit = [0.0; 60];
        for n in first..=last {
            let xv = (n - first) as f64;
            let mut t = 0.0;
            for i in 0..qr::N {
                t = x(t).add(x(math::powi(xv, i)).mul(x(b[i]))).to_f64();
            }
            fit[n as usize] = t;
        }
        let mut peak = first;
        loop {
            let n = peak + 1;
            if last <= n {
                break;
            }
            peak = n;
            let (n, f) = (n as usize, &fit);
            if !(f[n] < f[n - 1] || f[n] < f[n + 1]) {
                break;
            }
        }
        (*h, first, last, b, singular, fit, peak)
    }

    /// Per-track summary and decision (0804aac0).
    pub fn summarize(&mut self) -> Track {
        let (phase_hist, phase_first, phase_last, fit_coef, fit_singular, phase_fit, fit_peak) =
            self.phase_fit();
        let r = &mut self.region;

        // Mean boundary frequencies.
        let (mut hi_b, mut lo_b, mut hi_c, mut lo_c) = (0.0, 0.0, 0.0, 0.0);
        let (mut s_hi_b, mut s_lo_b, mut s_hi_c, mut s_lo_c) = (0.0, 0.0, 0.0, 0.0);
        for i in 100..NHIST {
            let fi = i as f64;
            hi_b = hi_b + fi * r[HI_B + i];
            s_hi_b = s_hi_b + r[HI_B + i];
            lo_b = lo_b + fi * r[LO_B + i];
            s_lo_b = s_lo_b + r[LO_B + i];
            hi_c = hi_c + fi * r[HI_C + i];
            s_hi_c = s_hi_c + r[HI_C + i];
            lo_c = lo_c + fi * r[LO_C + i];
            s_lo_c = s_lo_c + r[LO_C + i];
        }
        if 0.0 < s_hi_b { hi_b = hi_b / s_hi_b; }
        if 0.0 < s_lo_b { lo_b = lo_b / s_lo_b; }
        if 0.0 < s_hi_c { hi_c = hi_c / s_hi_c; }
        if 0.0 < s_lo_c { lo_c = lo_c / s_lo_c; }

        // 200-bin running sum of the hi-boundary histogram, and its (last) argmax.
        const LO: usize = 0x65;
        const HI: usize = 0x74cc;
        let mut acc = 0.0;
        for j in 0..200 {
            acc = if j == 0 { r[HI_B + 1] } else { acc + r[HI_B + j + 1] };
        }
        r[SMOOTH + LO] = acc;
        for i in LO + 1..HI {
            r[SMOOTH + i] = (r[SMOOTH + i - 1] - r[HI_B + i - 101]) + r[HI_B + i + 99];
        }
        let mut best = 0.0;
        let mut peak_hz = 0.0;
        for i in LO..HI {
            if best <= r[SMOOTH + i] {
                peak_hz = i as f64;
                best = r[SMOOTH + i];
            }
        }

        let gap_b = (lo_b - hi_b).abs();
        let nb = self.nblocks as f64;
        for i in 0..HALF {
            r[LOGSUM + i] = r[LOGSUM + i] / nb;
            r[LOGSQ + i] = r[LOGSQ + i] / nb;
        }

        // Mean and second moment of the averaged log spectrum around each bin: outer ring
        // (|d| >= 50) and inner (|d| < 3).
        const END: usize = 0xed4;
        // One extra zero entry: the peak loop reads a3[END], which the original never writes.
        let mut a1 = vec![0.0f64; END + 1];
        let mut a2 = vec![0.0f64; END + 1];
        let mut a3 = vec![0.0f64; END + 1];
        let mut a4 = vec![0.0f64; END + 1];
        for i in 300..END {
            let (mut n_in, mut n_out) = (0, 0);
            for j in -250i32..250 {
                let k = (i as i32 + j) as usize;
                if j < 50 && j > -51 {
                    if j < 3 && j > -3 {
                        a3[i] = a3[i] + r[LOGSUM + k];
                        a4[i] = a4[i] + r[LOGSQ + k];
                        n_in += 1;
                    }
                } else {
                    a1[i] = a1[i] + r[LOGSUM + k];
                    a2[i] = a2[i] + r[LOGSQ + k];
                    n_out += 1;
                }
            }
            a1[i] = a1[i] / n_out as f64;
            a2[i] = a2[i] / n_out as f64;
            a3[i] = a3[i] / n_in as f64;
            a4[i] = a4[i] / n_in as f64;
        }
        // Strongest local peak of the averaged log spectrum relative to its surroundings, scaled by
        // the value at the first bin.
        let mut best = -10.0;
        let mut peak_bin = -1i32;
        let mut r0 = 0.0;
        for i in 2000..END {
            let upper = (a2[i] - a1[i] * a1[i]).sqrt();
            let upper = a1[i] + upper * 0.4;
            let t = (a4[i] - a3[i] * a3[i]).sqrt();
            let mut lower = a3[i] - t * 0.4;
            if lower < 0.0 {
                lower = 0.0;
            }
            let rr = if a3[i] <= a3[i - 1] || a3[i] <= a3[i + 1] {
                -1.0
            } else {
                (lower - upper) / (lower + upper)
            };
            if i == 2000 {
                r0 = rr;
            }
            let t = -rr / r0;
            if best < t {
                peak_bin = i as i32;
                best = t;
            }
        }

        let c = self.counts;
        let internals = Internals {
            clips: self.clips, zc_total: self.zc_total,
            dev_sum: self.dev_sum, dev_cnt: self.dev_cnt,
            inv_dev_sum: self.inv_dev_sum, inv_dev_cnt: self.inv_dev_cnt,
            phase_hist, phase_first, phase_last, fit_coef, fit_singular, phase_fit, fit_peak,
            gap_b, gap_c: (hi_c - lo_c).abs(),
            ratio_b: if 0.0 < c[0] { c[1] / c[0] } else { 0.0 },
            ratio_c: if 0.0 < c[2] { c[3] / c[2] } else { 0.0 },
            peak_metric: best,
            peak_metric_hz: 44100.0 * (peak_bin as f64 / 8192.0),
            passes: Vec::new(),
        };
        let mut track = Track {
            hi_b, lo_b, hi_c, lo_c, peak_hz, dev_min: self.dev_min, counts: c,
            verdict: Verdict::Unknown, prob: 0.0, internals,
        };

        // Hard rule: smooth phase and narrow boundary spread => MPEG 95%.
        if self.dev_min < 0.05 && gap_b < 4500.0 {
            track.verdict = Verdict::Mpeg;
            track.prob = 0.95;
            self.disc_mpeg = 0.95 * self.disc_mpeg;
            self.disc_cdda = 0.05 * self.disc_cdda;
            return track;
        }
        let input = [hi_b, lo_b, hi_c, lo_c, peak_hz, self.dev_min, c[1] / c[0], c[3] / c[2]];
        for set in 0..3 {
            if set == 2 && !THIRD_PASS {
                // Both passes said CD-DA.
                self.accumulate(&track);
                return track;
            }
            let d = classify::classify(&input, set);
            track.prob = d.prob;
            track.verdict = if d.source == Source::Mpeg { Verdict::Mpeg } else { Verdict::Cdda };
            track.internals.passes.push(Pass {
                set, net: d.net.out, lo: d.net.lo, hi: d.net.hi, cdda: d.source == Source::Cdda,
                prob: d.prob, conf: d.conf, lk_mpeg: d.lk_mpeg, lk_cdda: d.lk_cdda,
            });
            if set == 2 {
                // Unreachable in the original: the third pass decides on the raw network output.
                track.verdict = if d.net.out < -0.53 { Verdict::Cdda } else { Verdict::Unknown };
                self.accumulate(&track);
                return track;
            }
            if d.source == Source::Mpeg {
                if 0.0 < best {
                    // A strong spectral peak vetoes an MPEG verdict (and the -d accumulation).
                    track.verdict = Verdict::Unknown;
                } else {
                    self.accumulate(&track);
                }
                return track;
            }
        }
        unreachable!()
    }

    fn accumulate(&mut self, track: &Track) {
        let p = track.internals.passes.last().unwrap();
        self.disc_mpeg = self.disc_mpeg * p.lk_mpeg;
        self.disc_cdda = self.disc_cdda * p.lk_cdda;
    }
}
