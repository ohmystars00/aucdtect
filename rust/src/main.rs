//! auCDtect 0.8.2 rewrite: command line, report, and -d summary (080492a4, 08049064, 0804c3c0).
//!
//! Output is byte-compatible with the original Linux build. Intentional deviations, all in cases
//! where the original hangs, crashes or prints nothing useful, are marked "DEVIATION".

use std::ffi::OsString;
use std::io::{self, Write};
use std::path::PathBuf;

use aucdtect::analysis::Analyzer;
use aucdtect::report::{conclusion, display_name, dump, report, RULE};
use aucdtect::wav;

/// glibc atoi on a 32-bit system: strtol with saturation.
fn atoi(s: &[u8]) -> i32 {
    let mut i = 0;
    while i < s.len() && matches!(s[i], b' ' | b'\t' | b'\n' | 0x0b | 0x0c | b'\r') {
        i += 1;
    }
    let neg = i < s.len() && s[i] == b'-';
    if i < s.len() && (s[i] == b'-' || s[i] == b'+') {
        i += 1;
    }
    let mut v: i64 = 0;
    while i < s.len() && s[i].is_ascii_digit() {
        v = (v * 10 + (s[i] - b'0') as i64).min(1 << 32);
        i += 1;
    }
    let v = if neg { -v } else { v };
    v.clamp(i32::MIN as i64, i32::MAX as i64) as i32
}

/// Arguments as bytes, as the original sees them. (Elsewhere than Unix, lossily via UTF-8.)
#[cfg(unix)]
fn arg_bytes(a: OsString) -> Vec<u8> {
    std::os::unix::ffi::OsStringExt::into_vec(a)
}

#[cfg(not(unix))]
fn arg_bytes(a: OsString) -> Vec<u8> {
    a.to_string_lossy().into_owned().into_bytes()
}

#[cfg(unix)]
fn bytes_path(b: &[u8]) -> PathBuf {
    PathBuf::from(<std::ffi::OsStr as std::os::unix::ffi::OsStrExt>::from_bytes(b))
}

#[cfg(not(unix))]
fn bytes_path(b: &[u8]) -> PathBuf {
    PathBuf::from(String::from_utf8_lossy(b).into_owned())
}

struct Exit(i32);

fn usage(out: &mut impl Write) -> io::Result<Exit> {
    out.write_all(format!("{RULE}Usage:\tauCDtect [commands/options] (track.wav|*.wav)\n").as_bytes())?;
    out.write_all(format!("{RULE}commands:\n{RULE}").as_bytes())?;
    out.write_all(b"\t--\tread data from stdin\n")?;
    out.write_all(b"\t-d\tsummary conclusion for set of tracks\n")?;
    out.write_all(b"\t-v\tverbose mode\n")?;
    out.write_all(b"\t-h\tthis help\n")?;
    out.write_all(format!("{RULE}options:\n{RULE}").as_bytes())?;
    out.write_all(b"\t-mS\tdetect mode S=[0..40], default 8\n")?;
    out.write_all(b"\t\t0 - slow and most accurate\n")?;
    out.write_all(b"\t\t40 - fast, but less accurate\n")?;
    out.write_all(format!("{RULE}For more information please visit: http://www.true-audio.com\n\n").as_bytes())?;
    Ok(Exit(0))
}

fn run(out: &mut impl Write) -> io::Result<Exit> {
    out.write_all(b"auCDtect: CD records authenticity detector, version 0.8.2\n")?;
    out.write_all(b"Copyright (c) 2004 Oleg Berngardt. All rights reserved.\nCopyright (c) 2004 Alexander Djourik. All rights reserved.\n")?;
    let args: Vec<Vec<u8>> = std::env::args_os().skip(1).map(arg_bytes).collect();
    if args.is_empty() {
        return usage(out);
    }
    let (mut mode, mut use_stdin, mut disc, mut verbose) = (8i32, false, false, false);
    let mut files: Vec<Vec<u8>> = Vec::new();
    for a in &args {
        if a.first() == Some(&b'-') {
            match a.get(1) {
                Some(b'-') => use_stdin = true,
                Some(b'd') => disc = true,
                Some(b'v') => verbose = true,
                Some(b'm') => {
                    if a.len() > 2 {
                        mode = atoi(&a[2..]);
                    }
                    // DEVIATION: the original accepts a negative mode and then hangs (it seeks
                    // backwards forever); it is rejected like an out-of-range one.
                    if mode > 40 || mode < 0 {
                        return usage(out);
                    }
                }
                _ => return usage(out),
            }
        } else {
            files.push(a.clone());
        }
    }
    if !files.is_empty() && use_stdin {
        return usage(out);
    }
    if !use_stdin && files.is_empty() {
        return usage(out);
    }

    let dump_on = std::env::var_os("AUCD_DUMP").is_some();
    let mut an = Analyzer::new();
    let mut reader = wav::Reader::new();
    // DEVIATION: the original analyses stdin but never prints a verdict; here stdin is reported
    // like a single file.
    let inputs: Vec<Option<&[u8]>> =
        if use_stdin { vec![None] } else { files.iter().map(|f| Some(f.as_slice())).collect() };
    for path in inputs {
        an.reset();
        let name = display_name(path);
        let mut announced: io::Result<()> = Ok(());
        let mut announce = |converted: Option<u32>| {
            announced = (|| {
                out.write_all(format!("{RULE}Processing file:\t[").as_bytes())?;
                out.write_all(&name)?;
                out.write_all(b"]\n")?;
                // EXTENSION: only for input the original cannot read at all.
                if let Some(bits) = converted {
                    writeln!(out, "Note: {bits}-bit audio, converted to 16-bit for analysis (the original reads 16-bit only)")?;
                }
                Ok(())
            })();
        };
        let input = match path {
            Some(p) => wav::Input::Path(&bytes_path(p)),
            None => wav::Input::Stdin,
        };
        let res = reader.process(input, mode, &mut an, &mut announce);
        announced?;
        let short = match res {
            Ok(short) => short,
            Err(wav::Error::Open) => {
                out.write_all(b"error: can't open file '")?;
                out.write_all(&name)?;
                out.write_all(b"'\n")?;
                return Ok(Exit(1));
            }
            Err(wav::Error::Fatal(msg)) => {
                out.write_all(msg.as_bytes())?;
                return Ok(Exit(1));
            }
            // EXTENSION (FLAC only, like the cases below).
            Err(wav::Error::Damaged(what, at)) => {
                writeln!(out, "error: damaged FLAC stream ({what}, {at:.1} s into the audio)\n")?;
                return Ok(Exit(1));
            }
        };
        let track = an.summarize();
        if dump_on {
            dump(&track);
        }
        report(out, &track, verbose)?;
        if let Some(s) = short {
            writeln!(out, "Note: the FLAC file is cut short; analysed the {} that decode{}", seconds(s.decoded, s.rate),
                     s.expected.map_or(String::new(), |e| format!(" (of {})", seconds(e, s.rate))))?;
        }
    }
    if disc {
        conclusion(out, &an)?;
    }
    Ok(Exit(0))
}

fn seconds(samples: u64, rate: u32) -> String {
    format!("{:.1} s", samples as f64 / rate as f64)
}

fn main() {
    let stdout = io::stdout();
    let mut out = io::BufWriter::with_capacity(1 << 16, stdout.lock());
    let code = match run(&mut out) {
        Ok(Exit(c)) => c,
        Err(_) => 1,
    };
    let _ = out.flush();
    std::process::exit(code);
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn atoi_like_glibc() {
        assert_eq!(atoi(b"8"), 8);
        assert_eq!(atoi(b"  -3x"), -3);
        assert_eq!(atoi(b"+40"), 40);
        assert_eq!(atoi(b"abc"), 0);
        assert_eq!(atoi(b"99999999999"), i32::MAX);
        assert_eq!(atoi(b"-99999999999"), i32::MIN);
    }
}
