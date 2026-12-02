//! aucdtect-scan: run the auCDtect analysis over a music library in parallel and write one line per
//! track (CSV or JSON lines).
//!
//! Each file is analysed from a fresh state, i.e. exactly as `aucdtect <file>` (and the original
//! run on that file alone) would analyse it. (The original carries some state from one file to the
//! next in multi-file runs; see re/NOTES.md.)

use std::io::{self, Write};
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::mpsc;

use aucdtect::analysis::{Analyzer, Track, Verdict};
use aucdtect::wav::{self, Input, Reader};
use aucdtect::x87;

const USAGE: &str = "\
Usage: aucdtect-scan [options] PATH...
Analyse every .wav and .flac under each PATH (recursively) and print one line per track.

Options:
  -mS          detect mode S=[0..40], default 8 (0 slowest and most accurate)
  -jN          worker threads, default: number of CPUs
  --format F   csv (default) or jsonl
  --ext LIST   comma-separated extensions to scan, default wav,flac
  -q           no progress on stderr
  -h           this help

Columns: path, status (ok or an error), verdict (CDDA, MPEG, unknown), percent (as auCDtect prints
it), then the verbose-mode measurements: hi_boundary_hz, lo_boundary_hz, hi_cut_hz, lo_cut_hz,
peak_boundary_hz, phase_nonlinearity, smoothness1, smoothness2, and source_bits: the input's bit
depth. Anything but 16 was converted to 16-bit first (the original reads 16-bit only). Last, note:
empty, or 'cut short: A of B s' for a FLAC file that ends early (the part that decodes was analysed).
";

struct Opts {
    mode: i32,
    jobs: usize,
    jsonl: bool,
    exts: Vec<String>,
    quiet: bool,
    paths: Vec<PathBuf>,
}

fn parse_args() -> Result<Opts, String> {
    let mut o = Opts {
        mode: 8,
        jobs: std::thread::available_parallelism().map_or(4, |n| n.get()),
        jsonl: false,
        exts: vec!["wav".into(), "flac".into()],
        quiet: false,
        paths: Vec::new(),
    };
    let mut args = std::env::args_os().skip(1);
    while let Some(a) = args.next() {
        let s = a.to_string_lossy().into_owned();
        if let Some(v) = s.strip_prefix("-m").filter(|_| !s.starts_with("--")) {
            o.mode = v.parse().map_err(|_| format!("bad mode: {s}"))?;
            if !(0..=40).contains(&o.mode) {
                return Err(format!("mode must be 0..40: {s}"));
            }
        } else if let Some(v) = s.strip_prefix("-j") {
            o.jobs = v.parse().ok().filter(|&n| n > 0).ok_or(format!("bad job count: {s}"))?;
        } else if s == "--format" {
            match args.next().map(|v| v.to_string_lossy().into_owned()).as_deref() {
                Some("csv") => o.jsonl = false,
                Some("jsonl") => o.jsonl = true,
                f => return Err(format!("unknown format: {}", f.unwrap_or(""))),
            }
        } else if s == "--ext" {
            let v = args.next().ok_or("--ext needs a value")?;
            o.exts = v.to_string_lossy().split(',').map(|e| e.trim().to_ascii_lowercase()).collect();
        } else if s == "-q" {
            o.quiet = true;
        } else if s == "-h" || s == "--help" {
            print!("{USAGE}");
            std::process::exit(0);
        } else if s.starts_with('-') && s.len() > 1 {
            return Err(format!("unknown option: {s}"));
        } else {
            o.paths.push(PathBuf::from(a));
        }
    }
    if o.paths.is_empty() {
        return Err("no paths given".into());
    }
    Ok(o)
}

/// Recursively collect matching files. Directory symlinks are not followed (no loops).
fn collect(p: &Path, exts: &[String], out: &mut Vec<PathBuf>, errs: &mut Vec<(PathBuf, String)>) {
    let meta = match std::fs::symlink_metadata(p) {
        Ok(m) => m,
        Err(e) => return errs.push((p.to_path_buf(), e.to_string())),
    };
    if meta.is_dir() {
        let rd = match std::fs::read_dir(p) {
            Ok(r) => r,
            Err(e) => return errs.push((p.to_path_buf(), e.to_string())),
        };
        for e in rd.flatten() {
            let path = e.path();
            let is_dir = e.file_type().map(|t| t.is_dir()).unwrap_or(false);
            if is_dir || matches_ext(&path, exts) {
                collect(&path, exts, out, errs);
            }
        }
    } else {
        out.push(p.to_path_buf());
    }
}

fn matches_ext(p: &Path, exts: &[String]) -> bool {
    p.extension().map_or(false, |e| exts.iter().any(|x| e.to_string_lossy().eq_ignore_ascii_case(x)))
}

struct Row {
    path: PathBuf,
    result: Result<(Track, u32, String), String>,
}

fn analyse(path: &Path, mode: i32) -> Result<(Track, u32, String), String> {
    let mut an = Analyzer::new();
    let mut reader = Reader::new();
    reader.progress = false;
    let mut bits = 16;
    let mut announce = |converted: Option<u32>| bits = converted.unwrap_or(16);
    match reader.process(Input::Path(path), mode, &mut an, &mut announce) {
        Ok(short) => {
            let note = short.map_or(String::new(), |s| match s.expected {
                Some(e) => format!("cut short: {:.1} of {:.1} s", s.decoded as f64 / s.rate as f64, e as f64 / s.rate as f64),
                None => format!("cut short: {:.1} s", s.decoded as f64 / s.rate as f64),
            });
            Ok((an.summarize(), bits, note))
        }
        Err(wav::Error::Open) => Err("can't open file".into()),
        Err(wav::Error::Fatal(m)) => Err(m.trim().trim_start_matches("error: ").into()),
        Err(wav::Error::Damaged(what, at)) => Err(format!("damaged FLAC stream ({what}, {at:.1} s into the audio)")),
    }
}

/// Shortest round-trip form; NaN and infinities spelled out.
fn num(v: f64) -> String {
    if v.is_nan() { "nan".into() } else if v.is_infinite() { if v < 0.0 { "-inf".into() } else { "inf".into() } } else { format!("{v}") }
}

fn fields(t: &Track) -> (&'static str, String, [f64; 8]) {
    let verdict = match t.verdict {
        Verdict::Cdda => "CDDA",
        Verdict::Mpeg => "MPEG",
        Verdict::Unknown => "unknown",
    };
    let pct = if t.verdict == Verdict::Unknown { String::new() } else { x87::trunc_mul(100.0, t.prob).to_string() };
    let c = t.counts;
    (verdict, pct, [t.hi_b, t.lo_b, t.hi_c, t.lo_c, t.peak_hz, t.dev_min, c[1] / c[0], c[3] / c[2]])
}

const COLS: [&str; 14] = ["path", "status", "verdict", "percent", "hi_boundary_hz", "lo_boundary_hz",
    "hi_cut_hz", "lo_cut_hz", "peak_boundary_hz", "phase_nonlinearity", "smoothness1", "smoothness2",
    "source_bits", "note"];

fn csv_field(s: &str) -> String {
    if s.contains([',', '"', '\n', '\r']) { format!("\"{}\"", s.replace('"', "\"\"")) } else { s.to_string() }
}

fn json_str(s: &str) -> String {
    let mut o = String::from("\"");
    for ch in s.chars() {
        match ch {
            '"' => o += "\\\"",
            '\\' => o += "\\\\",
            '\n' => o += "\\n",
            '\r' => o += "\\r",
            '\t' => o += "\\t",
            c if (c as u32) < 0x20 => o += &format!("\\u{:04x}", c as u32),
            c => o.push(c),
        }
    }
    o + "\""
}

fn write_row(out: &mut impl Write, r: &Row, jsonl: bool) -> io::Result<()> {
    let path = r.path.to_string_lossy();
    let (status, verdict, pct, vals, bits, note): (String, &str, String, Option<[f64; 8]>, Option<u32>, &str) = match &r.result {
        Ok((t, bits, note)) => {
            let (v, p, vals) = fields(t);
            ("ok".into(), v, p, Some(vals), Some(*bits), note)
        }
        Err(e) => (e.clone(), "", String::new(), None, None, ""),
    };
    if jsonl {
        let mut s = format!("{{\"path\":{},\"status\":{}", json_str(&path), json_str(&status));
        if let Some(vals) = vals {
            s += &format!(",\"verdict\":{},\"percent\":{}", json_str(verdict), if pct.is_empty() { "null".into() } else { pct });
            for (k, v) in COLS[4..12].iter().zip(vals) {
                // JSON has no NaN: null.
                s += &format!(",\"{k}\":{}", if v.is_finite() { num(v) } else { "null".into() });
            }
            s += &format!(",\"source_bits\":{}", bits.unwrap_or(16));
            if !note.is_empty() {
                s += &format!(",\"note\":{}", json_str(note));
            }
        }
        writeln!(out, "{s}}}")
    } else {
        let mut cols = vec![csv_field(&path), csv_field(&status), verdict.to_string(), pct];
        match vals {
            Some(vals) => cols.extend(vals.iter().map(|&v| num(v))),
            None => cols.extend(std::iter::repeat(String::new()).take(8)),
        }
        cols.push(bits.map_or(String::new(), |b| b.to_string()));
        cols.push(csv_field(note));
        writeln!(out, "{}", cols.join(","))
    }
}

fn main() {
    let o = match parse_args() {
        Ok(o) => o,
        Err(e) => {
            eprint!("aucdtect-scan: {e}\n\n{USAGE}");
            std::process::exit(2);
        }
    };
    let mut files = Vec::new();
    let mut walk_errs = Vec::new();
    for p in &o.paths {
        collect(p, &o.exts, &mut files, &mut walk_errs);
    }
    files.sort();
    files.dedup();

    let next = AtomicUsize::new(0);
    let done = AtomicUsize::new(0);
    let total = files.len();
    let (tx, rx) = mpsc::channel::<(usize, Row)>();
    let mut rows: Vec<Option<Row>> = (0..total).map(|_| None).collect();
    std::thread::scope(|sc| {
        for _ in 0..o.jobs.min(total.max(1)) {
            let tx = tx.clone();
            let (files, next) = (&files, &next);
            sc.spawn(move || loop {
                let i = next.fetch_add(1, Ordering::Relaxed);
                if i >= files.len() {
                    break;
                }
                let result = analyse(&files[i], o.mode);
                if tx.send((i, Row { path: files[i].clone(), result })).is_err() {
                    break;
                }
            });
        }
        drop(tx);
        for (i, row) in rx {
            rows[i] = Some(row);
            let n = done.fetch_add(1, Ordering::Relaxed) + 1;
            if !o.quiet && (n % 10 == 0 || n == total) {
                eprint!("\r{n}/{total} tracks");
            }
        }
    });
    if !o.quiet && total > 0 {
        eprintln!();
    }

    let stdout = io::stdout();
    let mut out = io::BufWriter::new(stdout.lock());
    let res = (|| -> io::Result<()> {
        if !o.jsonl {
            writeln!(out, "{}", COLS.join(","))?;
        }
        for (p, e) in &walk_errs {
            write_row(&mut out, &Row { path: p.clone(), result: Err(e.clone()) }, o.jsonl)?;
        }
        for r in rows.iter().flatten() {
            write_row(&mut out, r, o.jsonl)?;
        }
        out.flush()
    })();
    if res.is_err() {
        std::process::exit(1);
    }
}
