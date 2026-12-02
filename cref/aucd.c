/*
 * C reference reimplementation of auCDtect 0.8.2 (Linux i386 build, sha256 55ff1463...990c).
 *
 * Purpose: a readable, compilable oracle that matches the original's output, to diff the Rust port
 * against (and to dump intermediates). It is lifted from the Ghidra decompilation and checked
 * against the disassembly where the decompiler was unreliable.
 *
 * Fidelity rules:
 *  - Build 32-bit with x87 maths at -O0 (see cref/Makefile); expressions are written in the same
 *    shape as the original so 80-bit intermediates round at the same places.
 *  - The analysis state is the original's 0x1953c0-byte heap block, addressed by the same byte
 *    offsets (macros below), so any out-of-range indexing the original does lands in the same place.
 *  - The bss buffers (read buffer, spectrum store, FHT work area) are one flat block for the same reason.
 *  - Model weights are replayed from raw stores extracted from the machine code (weights.h).
 *  - Original bugs are reproduced on purpose and marked "ORIGINAL BUG".
 *
 * Function names carry the original address: f_<addr>.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "weights.h"

/* ---- Analysis state (heap block of 0x1953c0 bytes, allocated with operator new) ---- */
static unsigned char *S;
#define SD(off) (*(double *)(S + (off)))
#define SI(off) (*(int *)(S + (off)))

#define ST_FLAG0        0x0         /* int, never written: always 0 (fresh mmap'd allocation) */
#define ST_SAMPLES      0x4         /* double[0x2000]  one channel of the current block */
#define ST_CBUF         0x10004     /* {double re, im}[0x2000]  differenced samples / spectrum */
#define ST_LOGMAG       0x30004     /* double[0x2000]  log(mag + 1) */
#define ST_MAG          0x40004     /* double[0x2000]  |spectrum| */
#define ST_ONES         0x50004     /* double[0x2000]  set to 1.0 on reset, otherwise unused */
#define ST_HIST_HI_B    0x60004     /* double[30000]  histograms of detected boundaries, by Hz */
#define ST_HIST_LO_B    0x9a984
#define ST_HIST_HI_C    0xd5304
#define ST_HIST_LO_C    0x10fc84
#define ST_HIST_SMOOTH  0x14a604    /* double[30000]  running 200-bin window sum of ST_HIST_HI_B */
#define ST_LOGSUM       0x184f84    /* double[0x1000] sum over blocks of log10(eps + spec) */
#define ST_LOGSQ        0x18cf84    /* double[0x1000] sum of squares of the same */
#define ST_NBLOCKS      0x194f84    /* int  spectra accumulated */
#define ST_FLAG_ZC      0x194f88    /* int  count zero differences (always 1) */
#define ST_FLAG_NORM    0x194f8c    /* int  RMS-normalise blocks (always 1) */
#define ST_UNUSED_90    0x194f90
#define ST_CLIPS        0x194f98    /* int */
#define ST_ZC_BLOCK     0x194f9c    /* int  zero differences in the last channel processed */
#define ST_ZC_TOTAL     0x194fa0    /* int */
#define ST_CNT_HI_B     0x194fa8    /* double counts of blocks where each boundary was found */
#define ST_CNT_LO_B     0x194fb0
#define ST_CNT_HI_C     0x194fb8
#define ST_CNT_LO_C     0x194fc0
#define ST_PHASE_HIST   0x194fc8    /* double[60] (only [0,30) is ever incremented) */
#define ST_PHASE_FIT    0x1951a8    /* double[60] polynomial fit of the phase histogram */
#define ST_DEV_SUM      0x195388
#define ST_INV_DEV_SUM  0x195390
#define ST_DEV_CNT      0x195398
#define ST_INV_DEV_CNT  0x1953a0
#define ST_DEV_MIN      0x1953a8    /* "Coefficient of nonlinearity of a phase" */
#define ST_DISC_MPEG    0x1953b0    /* -d accumulators: product of per-track likelihoods */
#define ST_DISC_CDDA    0x1953b8
#define ST_SIZE         0x1953c0

/* ---- bss: 0x0805fe80 read buffer, 0x08063e80 spectrum store, 0x08083e80 FHT work area ---- */
static unsigned char BSS[0x08093e80 - 0x0805fe80];
#define READBUF ((short *)(BSS + (0x0805fe80 - 0x0805fe80)))
#define SPEC    ((double *)(BSS + (0x08063e80 - 0x0805fe80)))
#define FHTBUF  ((double *)(BSS + (0x08083e80 - 0x0805fe80)))

static int g_verbose; /* 0x0805f25c */
static int g_disc;    /* 0x0805f260 */
static char g_name[0x400]; /* 0x0805fa80 */

typedef struct fnode { char path[0x400]; struct fnode *next; } fnode; /* calloc(1, 0x404) */
static fnode *g_head, *g_tail; /* 0x0805f254, 0x0805f258 */

/* Per-track result block (0xc4 bytes on main's stack), indexed as doubles. */
enum { R_HI_B, R_LO_B, R_B_GAP, R_HI_C, R_LO_C, R_C_GAP, R_PEAK, R_DEV_MIN, R_CNT_HI_B, R_CNT_LO_B,
       R_CNT_HI_C, R_CNT_LO_C, R_RATIO_B, R_RATIO_C, R_NET = 14, R_PROB = 17, R_CONF = 20,
       R_VERDICT = 21, R_PHASE_PEAK = 22, R_PHASE_PEAK_HZ = 23, R_NPASS = 24 };
typedef union { double d[0xc4 / 8 + 1]; unsigned char b[0xc8]; } result_t;
#define R_NPASS_INT(r) (*(int *)&(r)->d[R_NPASS])

/* Value left on the stack by the last classifier call that the lookup tables read past their
 * end (see f_08054e44). */
static double g_stale_hidden14;

/* AUCD_DUMP=1: print values the original computes but never prints, to stderr (for checking the
 * Rust port's copies of them). Does not change any computation. */
static int g_dump = -1;
static int dumping(void)
{
    if (g_dump < 0)
        g_dump = getenv("AUCD_DUMP") != NULL;
    return g_dump;
}
#define DUMP(...) do { if (dumping()) fprintf(stderr, __VA_ARGS__); } while (0)

/* ======================================================================================== */
/* Ron Mayer's FHT (0805d3e4), trig tables copied from .data 0x0805f4c0/0x0805f580/0x0805f640 */

static const double HALSEC[20] = { 0, 0, .541196100146197, .5097955791041592, .5024192861881557,
  .5006029982351963, .500150636020651, .5000376519155477, .5000094125358877, .500002353106286,
  .5000005882748412, .5000001470686022, .5000000367671438, .5000000091917856, .5000000022979464,
  .5000000005744866, .5000000001436217, .5000000000359054, 0, 0 };
static const double COSTAB[20] = { 0, .7071067811865476, .9238795325112867, .9807852804032304,
  .9951847266721969, .9987954562051724, .9996988186962042, .9999247018391445, .9999811752826011,
  .9999952938095762, .9999988234517019, .9999997058628822, .9999999264657179, .9999999816164293,
  .9999999954041073, .9999999988510269, .9999999997127567, .9999999999281892, 0, 0 };
static const double SINTAB[20] = { 1, .7071067811865476, .3826834323650898, .19509032201612828,
  .0980171403295606, .049067674327418015, .024541228522912288, .012271538285719925,
  .006135884649154475, .003067956762965976, .0015339801862847657, .0007669903187427045,
  .00038349518757139556, .00019174759731070332, 9.587379909597734e-05, 4.793689960306688e-05,
  2.396844980841822e-05, 1.1984224905069707e-05, 0, 0 };
#define SQRT2 1.4142135623730951

static void f_0805d3e4(double *fz, int n, int stride)
{
    int i, k, k1, k2, k3, k4, kx, j, lim;
    double *fi, *fn, *gi, *f0, *f1, *f2, *f3;
    double t, a, b, c, d, e, f, g, h, s1, c1, s2, c2;
    double coswrk[20], sinwrk[20];
    int tot = n * stride;
    unsigned int m, kk;

    for (k = 0; (1 << k) < n; k++)
        ;
    k &= 1;
    /* bit reversal */
    kk = 0;
    for (i = stride; i < tot; i += stride) {
        m = tot;
        do {
            m = (int)m >> 1;
            kk ^= m;
        } while ((kk & m) == 0);
        if ((int)kk < i) {
            t = fz[i];
            fz[i] = fz[kk];
            fz[kk] = t;
        }
    }
    k1 = stride << k;
    k4 = k1 * 4;
    kx = k1 >> 1;
    f1 = fz + k1;
    f2 = f1 + k1;
    f3 = f2 + k1;
    if (k == 0) {
        for (i = 0; i < tot; i += k4) {
            a = fz[i] - f1[i];
            b = fz[i] + f1[i];
            c = f2[i] - f3[i];
            d = f2[i] + f3[i];
            f2[i] = b - d;
            fz[i] = b + d;
            f3[i] = a - c;
            f1[i] = a + c;
        }
    } else {
        for (i = 0; i < tot; i += k4) {
            a = fz[i] - fz[kx];
            b = fz[i] + fz[kx];
            c = f1[i] - f1[kx];
            d = f1[i] + f1[kx];
            e = b - d;
            b = b + d;
            g = a - c;
            a = a + c;
            d = f2[i] + f2[kx];
            c = SQRT2 * (f2[i] - f2[kx]);
            f2[kx] = a - c;
            fz[kx] = a + c;
            a = f3[i] + f3[kx];
            c = SQRT2 * (f3[i] - f3[kx]);
            f3[kx] = g - c;
            f1[kx] = g + c;
            c = d - a;
            d = d + a;
            f2[i] = b - d;
            fz[i] = b + d;
            f3[i] = e - c;
            f1[i] = e + c;
            kx += k4;
        }
    }
    while (k4 < tot) {
        k += 2;
        k1 = stride << k;
        k4 = k1 * 4;
        lim = k1 >> 1;
        f0 = fz;
        f1 = f0 + k1;
        f2 = f1 + k1;
        f3 = f2 + k1;
        kx = k1 >> 1;
        for (i = 0; i < tot; i += k4) {
            a = fz[i] - f1[i];
            b = fz[i] + f1[i];
            c = f2[i] - f3[i];
            d = f2[i] + f3[i];
            f2[i] = b - d;
            fz[i] = b + d;
            f3[i] = a - c;
            f1[i] = a + c;
            a = fz[kx] - f1[kx];
            b = fz[kx] + f1[kx];
            c = SQRT2 * f3[kx];
            d = SQRT2 * f2[kx];
            f2[kx] = b - d;
            fz[kx] = b + d;
            f3[kx] = a - c;
            f1[kx] = a + c;
            kx += k4;
        }
        for (j = 0; j <= k; j++) {
            coswrk[j] = COSTAB[j];
            sinwrk[j] = SINTAB[j];
        }
        kk = 0;
        for (i = stride; i < lim; i += stride) {
            int z;
            kk++;
            z = 0;
            while (((kk >> z) & 1) == 0)
                z++;
            z = k - z;
            s1 = sinwrk[z];
            c1 = coswrk[z];
            if (z > 1) {
                int y = (k - z) + 2;
                while ((kk >> y) & 1)
                    y++;
                sinwrk[z] = HALSEC[z] * (sinwrk[z - 1] + sinwrk[k - y]);
                coswrk[z] = HALSEC[z] * (coswrk[z - 1] + coswrk[k - y]);
            }
            c2 = c1 * c1 - s1 * s1;
            s2 = c1 * s1 + c1 * s1;
            h = c2 * c1 - s2 * s1;   /* c3 */
            g = s2 * c1 + c2 * s1;   /* s3 */
            kx = k1 - i;
            for (j = i; j < tot; j += k4) {
                double a1, b1, a2, b2, c3, d3;
                b = f1[kx] * s2 + f1[j] * c2;
                a = f1[j] * s2 - f1[kx] * c2;
                d = f2[kx] * s1 + f2[j] * c1;
                c = f2[j] * s1 - f2[kx] * c1;
                b2 = f3[kx] * g + f3[j] * h;
                a2 = f3[j] * g - f3[kx] * h;
                c3 = d - b2;
                b2 = b2 + d;
                d3 = c - a2;
                a2 = a2 + c;
                a1 = fz[j] - b;
                f3[j] = a1 + d3;
                f1[j] = a1 - d3;
                b1 = fz[j] + b;
                f2[j] = b1 - b2;
                fz[j] = b1 + b2;
                a1 = fz[kx] - a;
                f3[kx] = a1 - a2;
                f1[kx] = a1 + a2;
                b1 = fz[kx] + a;
                f2[kx] = b1 - c3;
                fz[kx] = b1 + c3;
                kx += k4;
            }
        }
    }
    (void)fi; (void)fn; (void)gi; (void)k2; (void)k3; (void)e; (void)f;
}

/* ======================================================================================== */
/* WAV input */

/* 08048b2c: basename into a static buffer ("stdin" for NULL). */
static char *f_08048b2c(const char *path, int keep_dir)
{
    const char *p;
    if (path == NULL) {
        strcpy(g_name, "stdin");
        return g_name;
    }
    if (keep_dir == 0 && (p = strrchr(path, '/')) != NULL)
        p = p + 1;
    else
        p = path;
    strncpy(g_name, p, 0x3ff);
    return g_name;
}

/* 08048a90: skip forward; on stdin by reading. ORIGINAL BUG: at EOF fread returns 0 and the
 * loop never terminates, so stdin input with -m > 0 hangs. Reproduced. */
static int f_08048a90(FILE *f, unsigned int n)
{
    size_t got;
    if (f == stdin) {
        while (n > 0x1fff && ferror(f) == 0) {
            got = fread(READBUF, 1, 0x2000, f);
            n = n - got;
        }
        if (n != 0)
            fread(READBUF, 1, n, f);
        return ferror(f);
    }
    return fseek(f, (long)n, SEEK_CUR);
}

static int f_0804a044(int nsamples, int rate, unsigned int channels, double *spec);

/* 08048ba8: open, parse header, feed 8192-sample blocks to the analyser. */
static void f_08048ba8(const char *path, int mode)
{
    FILE *f;
    struct { int riff; unsigned int riff_size; int wave; int fmt; unsigned int fmt_size;
             unsigned short tag; unsigned short channels; int rate; int byte_rate;
             unsigned short align; short bits; } __attribute__((packed)) h;
    struct { int id; unsigned int size; } ck;
    unsigned int skip, done = 0;
    size_t got;

    f = path ? fopen(path, "rb") : stdin;
    if (f == NULL) {
        fprintf(stdout, "error: can't open file '%s'\n", f_08048b2c(path, 0));
        exit(1);
    }
    fread(&h, 0x24, 1, f);
    if (ferror(f)) {
        fprintf(stdout, "error: can't read wave header\n");
        exit(1);
    }
    if (h.riff != 0x46464952 || h.wave != 0x45564157 || h.fmt != 0x20746d66 ||
        h.riff_size < h.fmt_size || h.channels == 0 || h.bits != 16) {
        fprintf(stdout, "error: file format is not supported\n");
        exit(1);
    }
    if (h.fmt_size > 0x10)
        f_08048a90(f, h.fmt_size - 0x10);
    /* ORIGINAL QUIRKS: chunk sizes are not padded to even, and the data chunk's size is only
     * used for the progress display: samples are read until EOF, trailing chunks included. */
    while (fread(&ck, 8, 1, f) != 0 && ck.id != 0x61746164) {
        if (ferror(f)) {
            fprintf(stdout, "error: can't read from file\n\n");
            exit(1);
        }
        f_08048a90(f, ck.size);
    }
    skip = mode * (unsigned int)h.channels * 0x2000;
    fprintf(stdout, "------------------------------------------------------------\nProcessing file:\t[%s]\n",
            f_08048b2c(path, 0));
    while (feof(f) == 0 && (got = fread(READBUF, 2, 0x2000, f)) != 0) {
        done = done + got * 2;
        /* ORIGINAL QUIRK: always analyses 0x2000 samples; a short final read leaves the tail of
         * the previous block (or previous file) in the buffer. */
        f_0804a044(0x2000, h.rate, h.channels, SPEC);
        if (mode != 0 && f_08048a90(f, skip) == 0) {
            if (skip < ck.size - done)
                done = done + skip;
            else
                done = ck.size;
        }
        fprintf(stderr, "Data analysis:\t\t[%d%%]\r", (int)(100.0 * ((double)done / (double)ck.size)));
    }
}

/* ======================================================================================== */
/* Per-block analysis */

/* 0804c668: deinterleave one channel to doubles. */
static int f_0804c668(const short *src, int count, int stride, double *dst, double *blocks)
{
    double *d = dst;
    const short *p;
    for (p = src; p < src + count; p += stride) {
        *d = (double)*p;
        d++;
    }
    *blocks = *blocks + 1.0;
    return (int)(d - dst);
}

/* 080499f0: first difference, clip handling, zero-difference count, RMS normalisation. */
static void f_080499f0(double *src, double *cbuf, int n)
{
    double energy = 0.0, prev = 0.0, scale;
    int i;
    memset(cbuf, 0, 0x20000);
    SI(ST_ZC_BLOCK) = 0;
    for (i = 0; i < n; i++) {
        if (src[i] == 32768.0 || src[i] == -32767.0) {
            src[i] = (i == 0) ? 0.0 : src[i] - 1.0;
            SI(ST_CLIPS) = SI(ST_CLIPS) + 1;
        }
        cbuf[i * 2] = src[i] - prev;
        if (cbuf[i * 2] == 0.0 && i > 0 && SI(ST_FLAG_ZC) != 0) {
            SI(ST_ZC_BLOCK) = SI(ST_ZC_BLOCK) + 1;
            SI(ST_ZC_TOTAL) = SI(ST_ZC_TOTAL) + 1;
        }
        cbuf[i * 2 + 1] = 0.0;
        prev = src[i];
        if (i > 0)
            energy = energy + cbuf[i * 2] * cbuf[i * 2];
    }
    if (SI(ST_FLAG_NORM) != 0 && energy > 0.0) {
        scale = sqrt(energy / (double)(n - 1));
        scale = 10000.0 / scale;
        for (i = 0; i < n; i++)
            cbuf[i * 2] = cbuf[i * 2] * scale;
    }
    cbuf[0] = 0.0;
}

/* 0804c5d8: complex modulus (complex passed by value). */
static double f_0804c5d8(double re, double im)
{
    return sqrt(im * im + re * re);
}

/* 08049c60: FHT of the real part, converted to a complex spectrum, then magnitudes. */
static void f_08049c60(double *cbuf, double *mag, int n)
{
    int i, half;
    for (i = 0; i < n; i++)
        FHTBUF[i] = cbuf[i * 2];
    f_0805d3e4(FHTBUF, n, 1);
    half = n >> 1;
    for (i = 0; i < half; i++) {
        cbuf[i * 2] = (FHTBUF[i + half] + FHTBUF[half - i]) / 2.0;
        cbuf[i * 2 + 1] = (FHTBUF[i + half] - FHTBUF[half - i]) / 2.0;
    }
    for (i = 1; i < n / 2; i++) {
        cbuf[(n - i) * 2] = cbuf[i * 2];
        cbuf[(n - i) * 2 + 1] = -cbuf[i * 2 + 1];
    }
    for (i = 0; i < n; i++) {
        if ((i & 1) == 0)
            cbuf[i * 2 + 1] = -cbuf[i * 2 + 1];
        else
            cbuf[i * 2] = -cbuf[i * 2];
    }
    mag[n / 2] = 0.0;
    /* ORIGINAL QUIRK: the mirror copies read mag[] entries this pass has not written yet, so the
     * upper half carries values from the previous block. */
    for (i = 0; i < n / 2; i++) {
        mag[i] = f_0804c5d8(cbuf[(n / 2 - i - 1) * 2], cbuf[(n / 2 - i - 1) * 2 + 1]);
        mag[n - i - 1] = mag[n / 2 - i - 1];
    }
    for (i = 1; i < n / 2; i++) {
        mag[i] = f_0804c5d8(cbuf[(n / 2 - i - 1) * 2], cbuf[(n / 2 - i - 1) * 2 + 1]);
        mag[n - i] = mag[n / 2 - i - 1];
    }
}

/* 0804a044: analyse one 8192-sample interleaved block. */
static int f_0804a044(int nsamples, int rate, unsigned int channels, double *spec)
{
    double blocks = 0.0, unused_acc = 0.0;
    unsigned int ch, k;
    int i, j, n;
    double ph, prev, d, sum, sumsq, dev, v;
    double max1, min1, max2, min2, max3, min3, max4, min4;
    int b_hi, b_lo, c_hi, c_lo, bin;

    if (nsamples != 0x2000)
        return 0;
    for (ch = 0; ch < channels; ch++) {
        n = f_0804c668(READBUF + ch, 0x2000 - ch, channels, &SD(ST_SAMPLES), &blocks);
        f_080499f0(&SD(ST_SAMPLES), &SD(ST_CBUF), n);
        f_08049c60(&SD(ST_CBUF), &SD(ST_MAG), 0x2000);
        if (spec != NULL) {
            for (k = 0; k < 0x1000; k++) {
                v = SD(ST_MAG + k * 8);
                if (k == 0)
                    v = v * 0.0;
                else
                    v = v * (1.0 / (double)k);
                spec[ch * 0x1000 + k] = v;
                d = log10(0.000244140625 + spec[ch * 0x1000 + k]);
                SD(ST_LOGSUM + k * 8) = SD(ST_LOGSUM + k * 8) + d;
                SD(ST_LOGSQ + k * 8) = SD(ST_LOGSQ + k * 8) + d * d;
                if (k == 0)
                    SI(ST_NBLOCKS) = SI(ST_NBLOCKS) + 1;
            }
        }
    }
    if (!(SI(ST_ZC_BLOCK) < 4001 || SI(ST_FLAG_ZC) == 0))
        return 0;
    unused_acc = unused_acc + blocks;

    /* Phase smoothness over the top of the spectrum (bins 0x1e70..0x1ffe). */
    prev = 0.0;
    sum = 0.0;
    sumsq = 0.0;
    for (i = 0x1e70; i < 0x1fff; i++) {
        ph = atan2(SD(ST_CBUF + i * 16), SD(ST_CBUF + i * 16 + 8));
        d = ph - prev;
        sumsq = sumsq + d * d;
        sum = sum + d;
        prev = ph;
    }
    dev = sqrt((sumsq - sum * sum) / 399.0);
    bin = (int)(30.0 * (dev / 4.0)) + 2;
    if (bin > -1 && bin < 30)
        SD(ST_PHASE_HIST + bin * 8) = SD(ST_PHASE_HIST + bin * 8) + 1.0;
    if (dev > 0.0) {
        SD(ST_INV_DEV_SUM) = SD(ST_INV_DEV_SUM) + 1.0 / dev;
        SD(ST_INV_DEV_CNT) = SD(ST_INV_DEV_CNT) + 1.0;
        SD(ST_DEV_SUM) = SD(ST_DEV_SUM) + dev;
        SD(ST_DEV_CNT) = SD(ST_DEV_CNT) + 1.0;
    }
    if (!(dev == 0.0) && dev < SD(ST_DEV_MIN))
        SD(ST_DEV_MIN) = dev;

    for (i = 0; i < 0x2000; i++)
        SD(ST_LOGMAG + i * 8) = log(SD(ST_MAG + i * 8) + 1.0);

    /* Scan down from the top for the first bin where the spectrum's range over a 100-bin window
     * jumps relative to the window 25 bins below. */
    b_hi = b_lo = c_hi = c_lo = 0;
    max1 = min1 = max2 = min2 = max3 = min3 = max4 = min4 = 0.0;
    for (i = 0x1fff; i > 0x10c8; i--) {
        max1 = min1 = max2 = min2 = max3 = min3 = max4 = min4 = 0.0;
        for (j = 0; j < 100; j++) {
            v = SD(ST_LOGMAG + (i - j) * 8);
            if (j == 0 || max1 < v) max1 = v;
            if (j == 0 || v < min1) min1 = v;
            v = SD(ST_LOGMAG - 0xc8 + (i - j) * 8);
            if (j == 0 || max2 < v) max2 = v;
            if (j == 0 || v < min2) min2 = v;
            v = SD(ST_MAG + (i - j) * 8);
            if (j == 0 || max3 < v) max3 = v;
            if (j == 0 || v < min3) min3 = v;
            v = SD(ST_MAG - 0xc8 + (i - j) * 8);
            if (j == 0 || max4 < v) max4 = v;
            if (j == 0 || v < min4) min4 = v;
        }
        if (1.3 * (max1 - min1) < fabs(max2 - min2) && b_hi == 0) b_hi = i;
        if (1.9 * (max1 - min1) < fabs(max2 - min2) && b_lo == 0) b_lo = i;
        if (1.2 * (max3 - min3) < fabs(max4 - min4) && c_hi == 0) c_hi = i;
        if (2.4 * (max3 - min3) < fabs(max4 - min4) && c_lo == 0) c_lo = i;
        if (b_hi != 0 && b_lo != 0 && c_hi != 0)
            break;
    }
#define BUMP(hist, cnt, b) do { unsigned int hz = (unsigned int)(((b) - 0x100a) * rate) >> 13; \
        SD((hist) + hz * 8) = SD((hist) + hz * 8) + 1.0; SD(cnt) = SD(cnt) + 1.0; } while (0)
    if (b_hi != 0) BUMP(ST_HIST_HI_B, ST_CNT_HI_B, b_hi);
    if (b_lo != 0) BUMP(ST_HIST_LO_B, ST_CNT_LO_B, b_lo);
    if (c_hi != 0) BUMP(ST_HIST_HI_C, ST_CNT_HI_C, c_hi);
    if (c_lo != 0) BUMP(ST_HIST_LO_C, ST_CNT_LO_C, c_lo);
#undef BUMP
    (void)unused_acc;
    return 1;
}

/* ======================================================================================== */
/* Least squares (Numerical Recipes style Householder QR on 200-stride matrices) */

#define M(a, i, j) ((a)[(i) * 200 + (j)])

static double f_0805cc70(double *a, int k, int n) /* max |a[i][k]|, i >= k */
{
    double m = 0.0, t;
    int i;
    for (i = k; i < n; i++) {
        if (m < fabs(M(a, i, k))) t = fabs(M(a, i, k)); else t = m;
        m = t;
    }
    return m;
}

static double f_0805cd10(double *a, int k, int n) /* column norm */
{
    double s = 0.0;
    int i;
    for (i = k; i < n; i++)
        s = s + M(a, i, k) * M(a, i, k);
    return sqrt(s);
}

static double f_0805cd9c(double *a, int k, int n, int j) /* column dot */
{
    double s = 0.0;
    int i;
    for (i = k; i < n; i++)
        s = s + M(a, i, k) * M(a, i, j);
    return s;
}

static int f_0805ce20(double *a, double *c, double *d, int n) /* qrdcmp */
{
    int i, j, k, sing = 0;
    double scale, sigma;
    for (k = 0; k < n - 1; k++) {
        scale = f_0805cc70(a, k, n);
        if (scale <= 0.0) {
            c[k] = 0.0;
            d[k] = 0.0;
            sing = -1;
        } else {
            for (i = k; i < n; i++)
                M(a, i, k) = M(a, i, k) / scale;
            sigma = f_0805cd10(a, k, n);
            if (M(a, k, k) <= 0.0)
                sigma = -sigma;
            M(a, k, k) = M(a, k, k) + sigma;
            c[k] = sigma * M(a, k, k);
            d[k] = -scale * sigma;
        }
        for (j = k + 1; j < n; j++) {
            long double dot = f_0805cd9c(a, k, n, j);
            double ck = c[k];
            for (i = k; i < n; i++)
                M(a, i, j) = M(a, i, j) - (double)(dot / (long double)ck) * M(a, i, k);
        }
    }
    if (M(a, n - 1, n - 1) <= 0.0)
        sing = -1;
    d[n - 1] = M(a, n - 1, n - 1);
    return sing;
}

static double f_0805d180(double *a, double *x, int n, int i) /* sum_{j>i} a[i][j] x[j] */
{
    double s = 0.0;
    int j = i;
    while (++j < n)
        s = s + M(a, i, j) * x[j];
    return s;
}

static void f_0805d200(double *a, double *d, double *b, int n) /* rsolv */
{
    int i;
    b[n - 1] = b[n - 1] / d[n - 1];
    for (i = n - 2; i > -1; i--) {
        long double s = f_0805d180(a, b, n, i);
        b[i] = (b[i] - (double)s) / d[i];
    }
}

static double f_0805d2a4(double *a, double *b, int n, int j) /* sum_{i>=j} a[i][j] b[i] */
{
    double s = 0.0;
    int i;
    for (i = j; i < n; i++)
        s = s + M(a, i, j) * b[i];
    return s;
}

static void f_0805d324(double *a, double *c, double *d, double *b, int n) /* qrsolv */
{
    int i, j;
    for (j = 0; j < n - 1; j++) {
        long double s = f_0805d2a4(a, b, n, j);
        double cj = c[j];
        for (i = j; i < n; i++)
            b[i] = b[i] - (double)(s / (long double)cj) * M(a, i, j);
    }
    f_0805d200(a, d, b, n);
}

/* ======================================================================================== */
/* Classifier (0804cb18): 8 inputs -> 20 hidden -> 1, all memory emulated at original layout */

typedef struct { double x[28]; int meta0, meta1; } rec_t; /* 0xe8 bytes */

/* 0804c6d0: normalise and clamp to [-1, 1]. */
static double f_0804c6d0(double x, const double *p)
{
    double r = (x - p[0]) * p[1] * p[2];
    if (r < -1.0) r = -1.0;
    if (1.0 < r) r = 1.0;
    return r;
}

/* 0804c74c: normalise, no clamp. */
static double f_0804c74c(double x, const double *p)
{
    return (x - p[0]) * p[1] * p[2];
}

/* 0804c780: neuron = sign * dot(inputs, weights). Neuron block: +0x10 int sign, +0x14 weights,
 * +0xf4 int count. */
static long double f_0804c780(const rec_t *in, const unsigned char *neuron)
{
    double s = 0.0;
    int i;
    for (i = 0; i < *(const int *)(neuron + 0xf4); i++)
        s = s + in->x[i] * *(const double *)(neuron + 0x14 + i * 8);
    return (long double)*(const int *)(neuron + 0x10) * (long double)s;
}

static void f_0804c7e8(const rec_t *in, int idx, int count, const double *p, rec_t *out)
{
    int r;
    for (r = 0; r < count; r++) {
        out[r].x[idx] = f_0804c6d0(in[r].x[idx], p);
        out[r].meta1 = in[r].meta1;
        out[r].meta0 = in[r].meta0;
    }
}

static void f_0804c900(const rec_t *in, int idx, int count, const double *p, rec_t *out)
{
    int r;
    for (r = 0; r < count; r++) {
        out[r].x[idx] = f_0804c74c(in[r].x[idx], p);
        out[r].meta1 = in[r].meta1;
        out[r].meta0 = in[r].meta0;
    }
}

static void f_0804ca18(const rec_t *in, const unsigned char *neuron, rec_t *out, int idx, int count)
{
    int r;
    for (r = 0; r < count; r++) {
        out[r].x[idx] = (double)f_0804c780(&in[r], neuron);
        out[r].meta0 = in[r].meta0;
        out[r].meta1 = in[r].meta1;
    }
}

/* The classifier's frame, addressed by %ebp offset (frame size 0x538). */
#define FRAME_SIZE 0x540
#define FR(off) (frame + FRAME_SIZE + (off))

static double f_0804cb18(const rec_t *input, double *out_lo, double *out_hi, int which)
{
    static unsigned char frame[FRAME_SIZE];
    unsigned char *buf[4];
    const wstore *w;
    int nw, i, nhidden;
    rec_t *r10c = (rec_t *)FR(-0x108), *r1fc = (rec_t *)FR(-0x1f8), *r2ec = (rec_t *)FR(-0x2e8);
    double result;
    void *records;

    *(int *)FR(-0x3dc) = 1;
    *(int *)FR(-0x520) = 0x14;
    records = calloc(5000, 0xe8);
    buf[1] = calloc(8, 0x18);
    buf[2] = calloc(0x1c, 0x18);
    buf[3] = calloc(*(int *)FR(-0x520), 0xf8);
    buf[0] = NULL;
    switch (which) {
    case 0: w = W_classifier_0; nw = sizeof W_classifier_0 / sizeof *w; break;
    case 1: w = W_classifier_1; nw = sizeof W_classifier_1 / sizeof *w; break;
    case 2: w = W_classifier_2; nw = sizeof W_classifier_2 / sizeof *w; break;
    default: w = W_classifier_default; nw = sizeof W_classifier_default / sizeof *w; break;
    }
    for (i = 0; i < nw; i++) {
        unsigned char *p = w[i].base == 0 ? FR(w[i].off) : buf[w[i].base] + w[i].off;
        *(unsigned int *)p = w[i].val;
    }
    nhidden = *(int *)FR(-0x520);
    for (i = 0; i < 8; i++)
        f_0804c7e8(input, i, *(int *)FR(-0x3dc), (double *)(buf[1] + i * 0x18), r10c);
    for (i = 0; i < nhidden; i++)
        f_0804ca18(r10c, buf[3] + i * 0xf8, r1fc, i, *(int *)FR(-0x3dc));
    for (i = 0; i < nhidden; i++)
        f_0804c7e8(r1fc, i, *(int *)FR(-0x3dc), (double *)(buf[2] + i * 0x18), r10c);
    f_0804ca18(r10c, FR(-0x518), r2ec, 0, *(int *)FR(-0x3dc));
    f_0804c900(r2ec, 0, *(int *)FR(-0x3dc), (double *)FR(-0x408), (rec_t *)FR(-0x3d8));
    free(records);
    free(buf[1]);
    free(buf[2]);
    free(buf[3]);
    *out_lo = -*(double *)FR(-0x510) * *(double *)FR(-0x400);
    *out_hi = *(double *)FR(-0x510) * *(double *)FR(-0x400);
    result = *(double *)FR(-0x3d8);
    /* What the lookup tables later read one past their end: frame offset -0x98 = r10c->x[14]. */
    g_stale_hidden14 = *(double *)FR(-0x98);
    return result;
}

/* 08054e44 / 08058cac: 201-bin likelihood lookups over the classifier output.
 * ORIGINAL BUG: the tables have 200 entries but the index is clamped to 200; entry 200 is a stale
 * stack slot holding the classifier's last normalised hidden unit 14. */
static double table_lookup(const wstore *w, int nw, double x)
{
    double tab[201];
    int i, idx;
    for (i = 0; i < nw; i++)
        ((unsigned int *)tab)[(w[i].off + 0x668) / 4] = w[i].val;
    tab[200] = g_stale_hidden14;
    idx = (int)(201.0 * (x + 1.0) / 2.0);
    if (idx < 0) idx = 0;
    if (idx > 200) idx = 200;
    return tab[idx];
}

#define TABLE(fn, which, x) ( \
    (which) == 0 ? table_lookup(W_table_##fn##_0, 400, x) : \
    (which) == 1 ? table_lookup(W_table_##fn##_1, 400, x) : \
    (which) == 2 ? table_lookup(W_table_##fn##_2, 400, x) : table_lookup(W_table_##fn##_default, 400, x))

/* 0805cb14: turn the network output into a verdict and per-class likelihoods. */
static int f_0805cb14(double x, int *verdict, double *prob, int which, double *lk_mpeg,
                      double *lk_cdda, double *conf)
{
    double p_cdda, p_mpeg, a, b, t;
    p_cdda = TABLE(08054e44, which, x);
    p_mpeg = TABLE(08058cac, which, x);
    *lk_cdda = p_cdda;
    *lk_mpeg = p_mpeg;
    a = p_cdda / (p_cdda + p_mpeg);
    b = p_mpeg / (p_cdda + p_mpeg);
    *conf = ((p_cdda + p_cdda) - p_mpeg) / (p_cdda + p_cdda + p_mpeg);
    if (1.0 < *conf) t = 1.0; else t = *conf;
    *conf = t;
    if (*conf < -1.0) t = -1.0; else t = *conf;
    *conf = t;
    if (b / 2.0 < a) {
        *verdict = 1;
        *prob = a;
    } else {
        *verdict = 0;
        *prob = b;
    }
    return *verdict;
}

/* ======================================================================================== */
/* Track summary (0804aac0) */

static double A1[4096], A2[4096], A3[4096], A4[4096]; /* stack arrays in the original */
static double QA[5 * 200 + 5], QC[200], QD[200], QB[200];

static void f_0804aac0(result_t *R)
{
    int first, last, i, j, n_out, n_in, peak_bin;
    double x, w, t, pr, pc;
    double hi_b, lo_b, hi_c, lo_c, s_hi_b, s_lo_b, s_hi_c, s_lo_c, gap_b, best, argmax_smooth;
    double r, r0 = 0.0, upper, lower, net;
    double lk_mpeg = 0.0, lk_cdda = 0.0, prob, conf, lo_out, hi_out;
    int verdict = 2;
    rec_t in;

    memset(R, 0, 0xc4);
    for (i = 0; i < 60; i++)
        SD(ST_PHASE_HIST + i * 8) = log(SD(ST_PHASE_HIST + i * 8) + 1.0);
    for (i = 59; i > 0; i--)
        SD(ST_PHASE_HIST + i * 8) = sqrt(SD(ST_PHASE_HIST + i * 8) * SD(ST_PHASE_HIST + (i - 1) * 8));
    for (i = 0; i < 60 && SD(ST_PHASE_HIST + i * 8) <= 0.0; i++)
        ;
    first = i;
    for (i = 59; i > -1 && SD(ST_PHASE_HIST + i * 8) <= 0.0; i--)
        ;
    last = i;
    DUMP("clips %d zc_total %d dev_sum %.17g dev_cnt %.17g inv_dev_sum %.17g inv_dev_cnt %.17g\n",
         SI(ST_CLIPS), SI(ST_ZC_TOTAL), SD(ST_DEV_SUM), SD(ST_DEV_CNT), SD(ST_INV_DEV_SUM), SD(ST_INV_DEV_CNT));
    DUMP("phase_first %d phase_last %d\n", first, last);
    for (i = 0; i < 60; i++)
        DUMP("phase_hist %d %.17g\n", i, SD(ST_PHASE_HIST + i * 8));

    /* Weighted quartic fit to the smoothed phase histogram. */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++)
            M(QA, i, j) = 0.0;
        QB[i] = 0.0;
    }
    for (n_in = first; n_in <= last; n_in++) {
        w = SD(ST_PHASE_HIST + n_in * 8);
        x = (double)(n_in - first);
        /* Association order matches the disassembly (0804ad9d..0804af32). */
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                pr = pow(x, (double)i);
                pc = pow(x, (double)(unsigned int)j);
                M(QA, i, j) = M(QA, i, j) + pr * w * pc;
            }
            pr = pow(x, (double)i);
            QB[i] = QB[i] + w * w * pr;
        }
    }
    i = f_0805ce20(QA, QC, QD, 5);
    DUMP("fit_singular %d\n", i != 0);
    f_0805d324(QA, QC, QD, QB, 5);
    for (i = 0; i < 5; i++)
        DUMP("fit_coef %d %.17g\n", i, QB[i]);
    for (i = 0; i < 60; i++)
        SD(ST_PHASE_FIT + i * 8) = 0.0;
    for (n_in = first; n_in <= last; n_in++) {
        x = (double)(n_in - first);
        t = 0.0;
        for (i = 0; i < 5; i++) {
            pr = pow(x, (double)i);
            t = t + pr * QB[i];
        }
        SD(ST_PHASE_FIT + n_in * 8) = t;
    }
    /* Advance `first` past the fit's leading slope to the first local maximum (unused result). */
    for (;;) {
        n_in = first + 1;
        if (last <= n_in)
            break;
        first = n_in;
        if (!(SD(ST_PHASE_FIT + n_in * 8) < SD(ST_PHASE_FIT + (n_in - 1) * 8) ||
              SD(ST_PHASE_FIT + n_in * 8) < SD(ST_PHASE_FIT + (n_in + 1) * 8)))
            break;
    }

    for (i = 0; i < 60; i++)
        DUMP("phase_fit %d %.17g\n", i, SD(ST_PHASE_FIT + i * 8));
    DUMP("fit_peak %d\n", first);
    /* Mean boundary frequencies. */
    s_lo_c = s_hi_c = s_lo_b = s_hi_b = 0.0;
    lo_c = hi_c = lo_b = hi_b = 0.0;
    for (i = 100; i < 30000; i++) {
        hi_b = hi_b + (double)i * SD(ST_HIST_HI_B + i * 8);
        s_hi_b = s_hi_b + SD(ST_HIST_HI_B + i * 8);
        lo_b = lo_b + (double)i * SD(ST_HIST_LO_B + i * 8);
        s_lo_b = s_lo_b + SD(ST_HIST_LO_B + i * 8);
        hi_c = hi_c + (double)i * SD(ST_HIST_HI_C + i * 8);
        s_hi_c = s_hi_c + SD(ST_HIST_HI_C + i * 8);
        lo_c = lo_c + (double)i * SD(ST_HIST_LO_C + i * 8);
        s_lo_c = s_lo_c + SD(ST_HIST_LO_C + i * 8);
    }
    if (0.0 < s_hi_b) hi_b = hi_b / s_hi_b;
    if (0.0 < s_lo_b) lo_b = lo_b / s_lo_b;
    if (0.0 < s_hi_c) hi_c = hi_c / s_hi_c;
    if (0.0 < s_lo_c) lo_c = lo_c / s_lo_c;

    /* 200-bin running sum of the hi-boundary histogram, and its argmax. */
    for (i = 0x65; i < 0x74cc; i++) {
        if (i == 0x65) {
            for (j = 0; j < 200; j++) {
                if (j == 0)
                    SD(ST_HIST_SMOOTH + 0x65 * 8) = SD(ST_HIST_HI_B + 1 * 8);
                else
                    SD(ST_HIST_SMOOTH + 0x65 * 8) = SD(ST_HIST_SMOOTH + 0x65 * 8) + SD(ST_HIST_HI_B + (j + 1) * 8);
            }
        } else {
            SD(ST_HIST_SMOOTH + i * 8) = (SD(ST_HIST_SMOOTH + (i - 1) * 8) - SD(ST_HIST_HI_B + (i - 101) * 8)) +
                                        SD(ST_HIST_HI_B + (i + 99) * 8);
        }
    }
    best = 0.0;
    argmax_smooth = 0.0;
    for (i = 0x65; i < 0x74cc; i++) {
        if (best <= SD(ST_HIST_SMOOTH + i * 8)) {
            argmax_smooth = (double)i;
            best = SD(ST_HIST_SMOOTH + i * 8);
        }
    }

    gap_b = fabs(lo_b - hi_b);
    for (i = 0; i < 0x1000; i++) {
        SD(ST_LOGSUM + i * 8) = SD(ST_LOGSUM + i * 8) / (double)SI(ST_NBLOCKS);
        SD(ST_LOGSQ + i * 8) = SD(ST_LOGSQ + i * 8) / (double)SI(ST_NBLOCKS);
    }
    /* Mean/second moment of the averaged log spectrum: outer ring (|d| >= 50) vs inner (|d| < 3). */
    for (i = 300; i < 0xed4; i++) {
        A1[i] = 0.0; A2[i] = 0.0; A3[i] = 0.0; A4[i] = 0.0;
        n_in = 0;
        n_out = 0;
        for (j = -250; j < 250; j++) {
            if (j < 50 && j > -51) {
                if (j < 3 && j > -3) {
                    A3[i] = A3[i] + SD(ST_LOGSUM + (j + i) * 8);
                    A4[i] = A4[i] + SD(ST_LOGSQ + (j + i) * 8);
                    n_in++;
                }
            } else {
                A1[i] = A1[i] + SD(ST_LOGSUM + (j + i) * 8);
                A2[i] = A2[i] + SD(ST_LOGSQ + (j + i) * 8);
                n_out++;
            }
        }
        A1[i] = A1[i] / (double)n_out;
        A2[i] = A2[i] / (double)n_out;
        A3[i] = A3[i] / (double)n_in;
        A4[i] = A4[i] / (double)n_in;
    }
    /* Strongest spectral peak relative to its surroundings. ORIGINAL QUIRK: at i = 0xed3 this
     * reads A3[0xed4], which is never written (0.0 in the original's untouched stack). */
    best = -10.0;
    peak_bin = -1;
    for (i = 2000; i < 0xed4; i++) {
        upper = sqrt(A2[i] - A1[i] * A1[i]);
        upper = A1[i] + upper * 0.4;
        t = sqrt(A4[i] - A3[i] * A3[i]);
        lower = A3[i] - t * 0.4;
        if (lower < 0.0)
            lower = 0.0;
        if (A3[i] <= A3[i - 1] || A3[i] <= A3[i + 1])
            r = -1.0;
        else
            r = (lower - upper) / (lower + upper);
        if (i == 2000)
            r0 = r;
        t = -r / r0;
        if (best < t) {
            peak_bin = i;
            best = t;
        }
    }

    R->d[R_PHASE_PEAK] = best;
    R->d[R_PHASE_PEAK_HZ] = 44100.0 * ((double)peak_bin / 8192.0);
    R->d[R_HI_B] = hi_b;
    R->d[R_LO_B] = lo_b;
    R->d[R_HI_C] = hi_c;
    R->d[R_LO_C] = lo_c;
    R->d[R_B_GAP] = gap_b;
    R->d[R_C_GAP] = fabs(hi_c - lo_c);
    R->d[R_PEAK] = argmax_smooth;
    R->d[R_DEV_MIN] = SD(ST_DEV_MIN);
    R->d[R_CNT_HI_B] = SD(ST_CNT_HI_B);
    R->d[R_CNT_LO_B] = SD(ST_CNT_LO_B);
    R->d[R_CNT_HI_C] = SD(ST_CNT_HI_C);
    R->d[R_CNT_LO_C] = SD(ST_CNT_LO_C);
    R->d[R_RATIO_B] = 0.0 < SD(ST_CNT_HI_B) ? SD(ST_CNT_LO_B) / SD(ST_CNT_HI_B) : 0.0;
    R->d[R_RATIO_C] = 0.0 < SD(ST_CNT_HI_C) ? SD(ST_CNT_LO_C) / SD(ST_CNT_HI_C) : 0.0;
    DUMP("gap_b %.17g gap_c %.17g ratio_b %.17g ratio_c %.17g peak_metric %.17g peak_metric_hz %.17g\n",
         R->d[R_B_GAP], R->d[R_C_GAP], R->d[R_RATIO_B], R->d[R_RATIO_C], R->d[R_PHASE_PEAK], R->d[R_PHASE_PEAK_HZ]);

    memset(&in, 0, sizeof in);
    in.x[0] = hi_b;
    in.x[1] = lo_b;
    in.x[2] = hi_c;
    in.x[3] = lo_c;
    in.x[4] = argmax_smooth;
    in.x[5] = SD(ST_DEV_MIN);
    in.x[6] = SD(ST_CNT_LO_B) / SD(ST_CNT_HI_B);
    in.x[7] = SD(ST_CNT_LO_C) / SD(ST_CNT_HI_C);

#define RECORD_PASS() do { \
        R->d[R_VERDICT] = (double)verdict; \
        R->d[R_PROB + R_NPASS_INT(R)] = prob; \
        R->d[R_CONF] = conf; \
        R->d[R_NET + R_NPASS_INT(R)] = net; \
        R_NPASS_INT(R) = R_NPASS_INT(R) + 1; } while (0)
#define ACCUMULATE() do { \
        SD(ST_DISC_MPEG) = SD(ST_DISC_MPEG) * lk_mpeg; \
        SD(ST_DISC_CDDA) = SD(ST_DISC_CDDA) * lk_cdda; } while (0)

    R_NPASS_INT(R) = 0;
    if (SD(ST_DEV_MIN) < 0.05 && gap_b < 4500.0) {
        /* Hard rule: smooth phase and narrow boundary spread => MPEG 95%. */
        R->d[R_VERDICT] = 0.0;
        R->d[R_PROB + R_NPASS_INT(R)] = 0.95;
        SD(ST_DISC_MPEG) = 0.95 * SD(ST_DISC_MPEG);
        SD(ST_DISC_CDDA) = 0.05 * SD(ST_DISC_CDDA);
        R->d[R_CONF] = -1.0;
        return;
    }
#define DUMP_PASS(set) DUMP("pass %d net %.17g lo %.17g hi %.17g cdda %d prob %.17g conf %.17g lk_mpeg %.17g lk_cdda %.17g\n", \
        set, net, lo_out, hi_out, verdict, prob, conf, lk_mpeg, lk_cdda)
    net = f_0804cb18(&in, &lo_out, &hi_out, 0);
    f_0805cb14(net, &verdict, &prob, 0, &lk_mpeg, &lk_cdda, &conf);
    DUMP_PASS(0);
    RECORD_PASS();
    if (verdict == 0) {
        if (0.0 < best) R->d[R_VERDICT] = 2.0;
        else ACCUMULATE();
        return;
    }
    net = f_0804cb18(&in, &lo_out, &hi_out, 1);
    f_0805cb14(net, &verdict, &prob, 1, &lk_mpeg, &lk_cdda, &conf);
    DUMP_PASS(1);
    RECORD_PASS();
    if (verdict == 0) {
        if (0.0 < best) R->d[R_VERDICT] = 2.0;
        else ACCUMULATE();
        return;
    }
    if (SI(ST_FLAG0) == 0) { /* always taken: see ST_FLAG0 */
        ACCUMULATE();
        return;
    }
    net = f_0804cb18(&in, &lo_out, &hi_out, 2);
    f_0805cb14(net, &verdict, &prob, 2, &lk_mpeg, &lk_cdda, &conf);
    RECORD_PASS();
    R->d[R_VERDICT] = net < -0.53 ? 1.0 : 2.0;
    ACCUMULATE();
}

/* ======================================================================================== */
/* Reporting and CLI */

static void f_08049064(result_t *R)
{
    if (g_verbose) {
        fprintf(stdout, "Detected average hi-boundary frequency: %e Hz\n", R->d[R_HI_B]);
        fprintf(stdout, "Detected average lo-boundary frequency: %e Hz\n", R->d[R_LO_B]);
        fprintf(stdout, "Detected average hi-cut frequency: %e Hz\n", R->d[R_HI_C]);
        fprintf(stdout, "Detected average lo-cut frequency: %e Hz\n", R->d[R_LO_C]);
        fprintf(stdout, "Maximum probablis boundary frequency: %e Hz\n", R->d[R_PEAK]);
        fprintf(stdout, "Coefficient of nonlinearity of a phase: %e\n", R->d[R_DEV_MIN]);
        fprintf(stdout, "First order smothness: %e\n", R->d[R_CNT_LO_B] / R->d[R_CNT_HI_B]);
        fprintf(stdout, "Second order smothness: %e\n", R->d[R_CNT_LO_C] / R->d[R_CNT_HI_C]);
    }
    fprintf(stdout, "\n------------------------------------------------------------\n");
    if (0 < R_NPASS_INT(R))
        R_NPASS_INT(R) = R_NPASS_INT(R) - 1;
    if (R->d[R_VERDICT] == 0.0)
        fprintf(stdout, "This track looks like MPEG with probability %d%%\n",
                (int)(100.0 * R->d[R_NPASS_INT(R) + R_PROB]));
    else if (R->d[R_VERDICT] == 1.0)
        fprintf(stdout, "This track looks like CDDA with probability %d%%\n",
                (int)(100.0 * R->d[R_NPASS_INT(R) + R_PROB]));
    else
        fprintf(stdout, "Could not qualify the source of this track.\n");
    fprintf(stdout, "\n");
}

static int f_0804c3c0(double *p)
{
    double m = SD(ST_DISC_MPEG), c = SD(ST_DISC_CDDA);
    *p = 0.0;
    if (SD(ST_DISC_CDDA) + SD(ST_DISC_CDDA) < SD(ST_DISC_MPEG)) {
        *p = SD(ST_DISC_MPEG) / (SD(ST_DISC_MPEG) + SD(ST_DISC_CDDA));
        return 0;
    }
    if (SD(ST_DISC_MPEG) + SD(ST_DISC_MPEG) < SD(ST_DISC_CDDA)) {
        *p = SD(ST_DISC_CDDA) / (SD(ST_DISC_MPEG) + SD(ST_DISC_CDDA));
        return 1;
    }
    if (m == 0.0 && c == 0.0) {
        *p = 0.0;
        return 2;
    }
    *p = SD(ST_DISC_CDDA) / (SD(ST_DISC_MPEG) + SD(ST_DISC_CDDA));
    return 2;
}

static void f_08048f60(void)
{
    fprintf(stdout, "------------------------------------------------------------\nUsage:\tauCDtect [commands/options] (track.wav|*.wav)\n");
    fprintf(stdout, "------------------------------------------------------------\ncommands:\n------------------------------------------------------------\n");
    fprintf(stdout, "\t--\tread data from stdin\n");
    fprintf(stdout, "\t-d\tsummary conclusion for set of tracks\n");
    fprintf(stdout, "\t-v\tverbose mode\n");
    fprintf(stdout, "\t-h\tthis help\n");
    fprintf(stdout, "------------------------------------------------------------\noptions:\n------------------------------------------------------------\n");
    fprintf(stdout, "\t-mS\tdetect mode S=[0..40], default 8\n");
    fprintf(stdout, "\t\t0 - slow and most accurate\n");
    fprintf(stdout, "\t\t40 - fast, but less accurate\n");
    fprintf(stdout, "------------------------------------------------------------\nFor more information please visit: http://www.true-audio.com\n\n");
    exit(0);
}

static void f_08048e8c(const char *path)
{
    fnode *n = calloc(1, 0x404);
    if (n == NULL) {
        fprintf(stdout, "error: insufficient memory available\n\n");
        exit(1);
    }
    strcpy(n->path, path); /* ORIGINAL: unbounded copy into 0x400 bytes */
    n->next = NULL;
    if (g_head == NULL) {
        g_tail = n;
        g_head = n;
    } else {
        g_tail->next = n;
        g_tail = n;
    }
}

/* 080497c4: per-track reset. */
static void f_080497c4(void)
{
    int i;
    SI(ST_FLAG_NORM) = 1;
    SI(ST_FLAG_ZC) = 1;
    SI(ST_UNUSED_90) = 0;
    SI(ST_NBLOCKS) = 0;
    SI(ST_ZC_TOTAL) = 0;
    SI(ST_ZC_BLOCK) = 0;
    SI(ST_CLIPS) = 0;
    for (i = 0; i < 0x2000; i++)
        SD(ST_ONES + i * 8) = 1.0;
    memset(S + ST_PHASE_HIST, 0, 0x1e0);
    memset(S + ST_LOGSUM, 0, 0x8000);
    memset(S + ST_LOGSQ, 0, 0x8000);
    memset(S + ST_HIST_HI_B, 0, 240000);
    memset(S + ST_HIST_LO_B, 0, 240000);
    memset(S + ST_HIST_HI_C, 0, 240000);
    memset(S + ST_HIST_LO_C, 0, 240000);
    memset(S + ST_HIST_SMOOTH, 0, 240000);
    SD(ST_CNT_LO_C) = 0.0;
    SD(ST_CNT_HI_C) = 0.0;
    SD(ST_CNT_LO_B) = 0.0;
    SD(ST_CNT_HI_B) = 0.0;
    SD(ST_INV_DEV_CNT) = 0.0;
    SD(ST_DEV_CNT) = 0.0;
    SD(ST_INV_DEV_SUM) = 0.0;
    SD(ST_DEV_SUM) = 0.0;
    SD(ST_DEV_MIN) = 10.0;
}

int main(int argc, char **argv)
{
    int mode = 8, use_stdin = 0, nfiles = 0, i, c;
    double p;
    fnode *n;
    result_t R;

    fprintf(stdout, "auCDtect: CD records authenticity detector, version 0.8.2\n");
    fprintf(stdout, "Copyright (c) 2004 Oleg Berngardt. All rights reserved.\nCopyright (c) 2004 Alexander Djourik. All rights reserved.\n");
    S = calloc(1, ST_SIZE);
    SD(ST_DISC_CDDA) = 1.0; /* 08049778 */
    SD(ST_DISC_MPEG) = 1.0;
    if (argc < 2)
        f_08048f60();
    for (i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            switch (argv[i][1]) {
            case '-': use_stdin = 1; break;
            case 'd': g_disc = 1; break;
            case 'v': g_verbose = 1; break;
            case 'm':
                if (argv[i][2] != '\0')
                    mode = atoi(argv[i] + 2);
                if (mode > 40)
                    f_08048f60();
                break;
            default: f_08048f60();
            }
        } else {
            f_08048e8c(argv[i]);
            nfiles++;
        }
    }
    if (nfiles != 0 && use_stdin != 0)
        f_08048f60();
    if (use_stdin) {
        /* ORIGINAL QUIRK: stdin mode analyses but never prints a verdict. */
        f_080497c4();
        f_08048ba8(NULL, mode);
        f_0804aac0(&R);
        return 0;
    }
    if (nfiles == 0)
        f_08048f60();
    for (n = g_head; n != NULL; n = n->next) {
        f_080497c4();
        f_08048ba8(n->path, mode);
        f_0804aac0(&R);
        f_08049064(&R);
    }
    if (g_disc) {
        fprintf(stdout, "------------------------------------------------------------\nFinal Conclusion:\n------------------------------------------------------------\n");
        c = f_0804c3c0(&p);
        if (c == 1)
            fprintf(stdout, "These tracks looks like CDDA with probability %3d%%\n", (int)(100.0 * p));
        else if (c == 0)
            fprintf(stdout, "These tracks looks like MPEGs with probability %3d%%\n", (int)(100.0 * p));
        else if (c == 2)
            fprintf(stdout, "Could not qualify the source of these tracks.\n");
        fprintf(stdout, "\n");
    }
    if (g_head) free(g_head); /* ORIGINAL: frees only the head and tail nodes */
#ifdef AUCD_NO_DOUBLE_FREE
    if (g_tail && g_tail != g_head) free(g_tail); /* avoids the abort on modern glibc */
#else
    if (g_tail) free(g_tail); /* ORIGINAL BUG: double free with one file; modern glibc aborts */
#endif
    return 0;
}
