//! The decision stage: an 8 -> 20 -> 1 perceptron (0804cb18) and the likelihood lookups (08054e44,
//! 08058cac) that turn its output into a verdict (0805cb14).

use crate::weights;
use crate::x87::{self, x};

/// One weight set. Normalisation parameters are (offset, scale, scale2): (v - p0) * p1 * p2.
/// Neurons compute sign * dot(inputs, weights), with no bias.
pub struct Net {
    pub in_norm: [[f64; 3]; 8],
    pub hidden_sign: [f64; 20],
    /// Two doubles at the start of each hidden neuron record; stored but never read.
    #[allow(dead_code)]
    pub hidden_aux: [[f64; 2]; 20],
    pub hidden: [[f64; 8]; 20],
    pub hidden_norm: [[f64; 3]; 20],
    pub out_w: [f64; 20],
    pub out_sign: f64,
    /// The same two fields of the output neuron; aux[1] feeds the (unused) output range.
    pub out_aux: [f64; 2],
    pub out_norm: [f64; 3],
}

fn norm(v: f64, p: &[f64; 3]) -> f64 {
    (v - p[0]) * p[1] * p[2]
}

fn clamp(mut r: f64) -> f64 {
    // Not f64::clamp: NaN must pass through.
    if r < -1.0 {
        r = -1.0;
    }
    if 1.0 < r {
        r = 1.0;
    }
    r
}

fn dot(v: &[f64], w: &[f64]) -> f64 {
    let mut s = 0.0;
    for (a, b) in v.iter().zip(w) {
        s = s + a * b;
    }
    s
}

pub struct NetOut {
    pub out: f64,
    /// Normalised hidden unit 14, which the likelihood tables read as their (non-existent) entry 200.
    pub stale: f64,
    /// The classifier's output range, -/+ out_aux[1] * out_norm[1]. Computed but never used.
    pub lo: f64,
    pub hi: f64,
}

impl Net {
    fn eval(&self, input: &[f64; 8]) -> NetOut {
        let mut xin = [0.0; 8];
        for i in 0..8 {
            xin[i] = clamp(norm(input[i], &self.in_norm[i]));
        }
        let mut hid = [0.0; 20];
        for k in 0..20 {
            let h = self.hidden_sign[k] * dot(&xin, &self.hidden[k]);
            hid[k] = clamp(norm(h, &self.hidden_norm[k]));
        }
        let o = self.out_sign * dot(&hid, &self.out_w);
        let range = self.out_aux[1] * self.out_norm[1];
        NetOut { out: norm(o, &self.out_norm), stale: hid[14], lo: -range, hi: range }
    }
}

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Source {
    Mpeg,
    Cdda,
}

pub struct Decision {
    pub net: NetOut,
    pub source: Source,
    pub prob: f64,
    pub lk_mpeg: f64,
    pub lk_cdda: f64,
    /// (2 p_cdda - p_mpeg) / (2 p_cdda + p_mpeg), clamped to [-1, 1]. Stored but never printed.
    pub conf: f64,
}

/// ORIGINAL BUG: the tables have 200 entries but the index is clamped to 200; entry 200 is a stale
/// stack slot holding the classifier's last normalised hidden unit 14.
fn lookup(tab: &[f64; 200], stale: f64, v: f64) -> f64 {
    let idx = x(201.0).mul(x(v).add(x(1.0))).div(x(2.0)).to_i32().clamp(0, 200);
    if idx == 200 { stale } else { tab[idx as usize] }
}

/// Weight set 0 is the first pass; set 1 re-checks tracks that set 0 calls CD-DA. Set 2 (and the
/// "default" set for any other index) is only reachable through a flag the original never sets.
pub fn classify(input: &[f64; 8], set: usize) -> Decision {
    let (net, cdda, mpeg) = match set {
        0 => (&weights::NET_0, &weights::LK_CDDA_0, &weights::LK_MPEG_0),
        1 => (&weights::NET_1, &weights::LK_CDDA_1, &weights::LK_MPEG_1),
        2 => (&weights::NET_2, &weights::LK_CDDA_2, &weights::LK_MPEG_2),
        _ => (&weights::NET_DEFAULT, &weights::LK_CDDA_DEFAULT, &weights::LK_MPEG_DEFAULT),
    };
    let n = net.eval(input);
    let p_cdda = lookup(cdda, n.stale, n.out);
    let p_mpeg = lookup(mpeg, n.stale, n.out);
    let a = x87::ratio(p_cdda, p_mpeg);
    let b = x87::ratio(p_mpeg, p_cdda);
    let mut conf = ((p_cdda + p_cdda) - p_mpeg) / (p_cdda + p_cdda + p_mpeg);
    conf = if 1.0 < conf { 1.0 } else { conf };
    conf = if conf < -1.0 { -1.0 } else { conf };
    let (source, prob) = if b / 2.0 < a { (Source::Cdda, a) } else { (Source::Mpeg, b) };
    Decision { net: n, source, prob, lk_mpeg: p_mpeg, lk_cdda: p_cdda, conf }
}
