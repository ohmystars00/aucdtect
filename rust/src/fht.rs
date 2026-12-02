//! Ron Mayer's fast Hartley transform (0805d3e4), stride 1. The trig tables are copied from the
//! original's .data (0x0805f4c0 halsec, 0x0805f580 cos, 0x0805f640 sin); the operation order follows
//! the original exactly, since the analysis is sensitive to the last bit of the spectrum.

const HALSEC: [f64; 20] = [0.0, 0.0, 0.541196100146197, 0.5097955791041592, 0.5024192861881557,
    0.5006029982351963, 0.500150636020651, 0.5000376519155477, 0.5000094125358877, 0.500002353106286,
    0.5000005882748412, 0.5000001470686022, 0.5000000367671438, 0.5000000091917856, 0.5000000022979464,
    0.5000000005744866, 0.5000000001436217, 0.5000000000359054, 0.0, 0.0];
const COSTAB: [f64; 20] = [0.0, 0.7071067811865476, 0.9238795325112867, 0.9807852804032304,
    0.9951847266721969, 0.9987954562051724, 0.9996988186962042, 0.9999247018391445, 0.9999811752826011,
    0.9999952938095762, 0.9999988234517019, 0.9999997058628822, 0.9999999264657179, 0.9999999816164293,
    0.9999999954041073, 0.9999999988510269, 0.9999999997127567, 0.9999999999281892, 0.0, 0.0];
const SINTAB: [f64; 20] = [1.0, 0.7071067811865476, 0.3826834323650898, 0.19509032201612828,
    0.0980171403295606, 0.049067674327418015, 0.024541228522912288, 0.012271538285719925,
    0.006135884649154475, 0.003067956762965976, 0.0015339801862847657, 0.0007669903187427045,
    0.00038349518757139556, 0.00019174759731070332, 9.587379909597734e-05, 4.793689960306688e-05,
    2.396844980841822e-05, 1.1984224905069707e-05, 0.0, 0.0];
const SQRT2: f64 = 1.4142135623730951;

/// In-place FHT of a power-of-two length buffer.
pub fn fht(fz: &mut [f64]) {
    let tot = fz.len();
    let mut k = 0usize;
    while (1usize << k) < tot {
        k += 1;
    }
    k &= 1;

    // Bit reversal.
    let mut kk = 0usize;
    for i in 1..tot {
        let mut m = tot;
        loop {
            m >>= 1;
            kk ^= m;
            if kk & m != 0 {
                break;
            }
        }
        if kk < i {
            fz.swap(i, kk);
        }
    }

    let mut k1 = 1usize << k;
    let mut k4 = k1 * 4;
    let mut kx = k1 >> 1;
    let (f1, f2, f3) = (k1, 2 * k1, 3 * k1);
    if k == 0 {
        let mut i = 0;
        while i < tot {
            let a = fz[i] - fz[f1 + i];
            let b = fz[i] + fz[f1 + i];
            let c = fz[f2 + i] - fz[f3 + i];
            let d = fz[f2 + i] + fz[f3 + i];
            fz[f2 + i] = b - d;
            fz[i] = b + d;
            fz[f3 + i] = a - c;
            fz[f1 + i] = a + c;
            i += k4;
        }
    } else {
        let mut i = 0;
        while i < tot {
            let mut a = fz[i] - fz[kx];
            let mut b = fz[i] + fz[kx];
            let mut c = fz[f1 + i] - fz[f1 + kx];
            let mut d = fz[f1 + i] + fz[f1 + kx];
            let e = b - d;
            b = b + d;
            let g = a - c;
            a = a + c;
            d = fz[f2 + i] + fz[f2 + kx];
            c = SQRT2 * (fz[f2 + i] - fz[f2 + kx]);
            fz[f2 + kx] = a - c;
            fz[kx] = a + c;
            a = fz[f3 + i] + fz[f3 + kx];
            c = SQRT2 * (fz[f3 + i] - fz[f3 + kx]);
            fz[f3 + kx] = g - c;
            fz[f1 + kx] = g + c;
            c = d - a;
            d = d + a;
            fz[f2 + i] = b - d;
            fz[i] = b + d;
            fz[f3 + i] = e - c;
            fz[f1 + i] = e + c;
            kx += k4;
            i += k4;
        }
    }

    let mut coswrk = [0.0f64; 20];
    let mut sinwrk = [0.0f64; 20];
    while k4 < tot {
        k += 2;
        k1 = 1 << k;
        k4 = k1 * 4;
        let lim = k1 >> 1;
        let (f1, f2, f3) = (k1, 2 * k1, 3 * k1);
        kx = k1 >> 1;
        let mut i = 0;
        while i < tot {
            let mut a = fz[i] - fz[f1 + i];
            let mut b = fz[i] + fz[f1 + i];
            let mut c = fz[f2 + i] - fz[f3 + i];
            let mut d = fz[f2 + i] + fz[f3 + i];
            fz[f2 + i] = b - d;
            fz[i] = b + d;
            fz[f3 + i] = a - c;
            fz[f1 + i] = a + c;
            a = fz[kx] - fz[f1 + kx];
            b = fz[kx] + fz[f1 + kx];
            c = SQRT2 * fz[f3 + kx];
            d = SQRT2 * fz[f2 + kx];
            fz[f2 + kx] = b - d;
            fz[kx] = b + d;
            fz[f3 + kx] = a - c;
            fz[f1 + kx] = a + c;
            kx += k4;
            i += k4;
        }
        coswrk[..=k].copy_from_slice(&COSTAB[..=k]);
        sinwrk[..=k].copy_from_slice(&SINTAB[..=k]);
        let mut kk = 0usize;
        for i in 1..lim {
            kk += 1;
            let mut z = 0;
            while (kk >> z) & 1 == 0 {
                z += 1;
            }
            let z = k - z;
            let s1 = sinwrk[z];
            let c1 = coswrk[z];
            if z > 1 {
                let mut y = (k - z) + 2;
                while (kk >> y) & 1 != 0 {
                    y += 1;
                }
                sinwrk[z] = HALSEC[z] * (sinwrk[z - 1] + sinwrk[k - y]);
                coswrk[z] = HALSEC[z] * (coswrk[z - 1] + coswrk[k - y]);
            }
            let c2 = c1 * c1 - s1 * s1;
            let s2 = c1 * s1 + c1 * s1;
            let c3 = c2 * c1 - s2 * s1;
            let s3 = s2 * c1 + c2 * s1;
            let mut kx = k1 - i;
            let mut j = i;
            while j < tot {
                let b = fz[f1 + kx] * s2 + fz[f1 + j] * c2;
                let a = fz[f1 + j] * s2 - fz[f1 + kx] * c2;
                let d = fz[f2 + kx] * s1 + fz[f2 + j] * c1;
                let c = fz[f2 + j] * s1 - fz[f2 + kx] * c1;
                let mut b2 = fz[f3 + kx] * s3 + fz[f3 + j] * c3;
                let mut a2 = fz[f3 + j] * s3 - fz[f3 + kx] * c3;
                let cc = d - b2;
                b2 = b2 + d;
                let dd = c - a2;
                a2 = a2 + c;
                let a1 = fz[j] - b;
                fz[f3 + j] = a1 + dd;
                fz[f1 + j] = a1 - dd;
                let b1 = fz[j] + b;
                fz[f2 + j] = b1 - b2;
                fz[j] = b1 + b2;
                let a1 = fz[kx] - a;
                fz[f3 + kx] = a1 - a2;
                fz[f1 + kx] = a1 + a2;
                let b1 = fz[kx] + a;
                fz[f2 + kx] = b1 - cc;
                fz[kx] = b1 + cc;
                kx += k4;
                j += k4;
            }
        }
    }
}
