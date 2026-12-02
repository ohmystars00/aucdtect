# aucdtect (Rust)

A rewrite of auCDtect 0.8.2, the "is this CD rip really from a CD, or from an MP3?" detector by Oleg
Berngardt and Alexander Djourik. It gives the same answers as the original: its output is
byte-for-byte identical to the original Linux build on every case of the test corpus (see below).
Builds on Linux, macOS and Windows. On Linux (glibc) it uses the system maths library, which
reproduces the original bit for bit; elsewhere (and in the static Linux build) it uses a pure-Rust
one so results are deterministic. Both give identical output on every test case; the only
measurable difference is in an internal value the original never uses.

## Download

Ready-made binaries are on the repository's Releases page: unpack and run `aucdtect` (or
`aucdtect.exe`). `linux-x86_64` needs glibc 2.35 or newer; `linux-x86_64-static` runs on any
x86_64 Linux. All builds pass the same comparison against the original's recorded outputs before
they are published.

## Build

```sh
cargo build --release        # → target/release/aucdtect, target/release/aucdtect-scan
```

## Use

Input is 16-bit PCM, as a WAV or FLAC file (any sample rate/channel count):

```sh
aucdtect -v track.flac                # verbose, default mode 8
aucdtect -m0 -d *.wav                 # slowest/most accurate, plus a verdict for the whole set
some-decoder | aucdtect --            # stdin (WAV or FLAC)
```

A 16-bit FLAC file gives exactly the result the original gives for the same file decoded with
`flac -d`. FLAC at other bit depths (typically 24-bit) is converted to 16-bit first, the way ffmpeg
converts it by default (the low bits are dropped), and the report says so with a `Note:` line;
the result equals the original run on `ffmpeg -i x.flac -c:a pcm_s16le x.wav`. Bear in mind the
original was built for CD audio: treat verdicts on hi-res material with extra caution.

FLAC files are read the way ffmpeg and the reference decoder read them: an ID3v2 tag in front of
the stream is skipped, and anything after the last sample (an ID3v1 tag, padding, junk) is ignored.
A file that is cut short is analysed as far as it decodes, and a `Note:` line under the verdict says
how much was there. A stream damaged partway through (a frame that fails its checksum or does not
parse) is an error that names the damage and where it is: `error: damaged FLAC stream (frame CRC
mismatch, 65.3 s into the audio)`. ffmpeg, which does not check frame checksums by default, plays
such files with a glitch.

### Scanning a library

```sh
aucdtect-scan /music > report.csv               # every .wav/.flac below /music, all CPU cores
aucdtect-scan -m0 --format jsonl /music/Album   # slow mode, JSON lines
```

One line per track: path, status (`ok` or the error), verdict (`CDDA`, `MPEG`, `unknown`),
percent, the eight measurements verbose mode prints at full precision, `source_bits` (anything
other than 16 was converted) and `note` (empty, or `cut short: A of B s`). Each file is analysed
on its own, exactly as `aucdtect <file>` would. `aucdtect-scan -h` lists the options.

Options are the original's: `--` stdin, `-d` summary conclusion for the set, `-v` verbose,
`-h` help, `-mS` detect mode S = 0 (slow, most accurate) … 40 (fast), default 8.

## Differences from the original

Output is identical except where the original hangs, crashes, or prints nothing useful:

- **stdin** (`--`): the original analyses the input but never prints a verdict, and with `-m` > 0
  it hangs at end of input. Here stdin is reported exactly like a file named `stdin`.
- **negative `-m`**: the original hangs; here it prints the usage text, like `-m41`.
- **single file on a modern Linux**: the original frees the same block twice at exit, so current
  glibc aborts it and its buffered output is lost. Not applicable here.
- NaN prints as `nan` (the original's glibc printed `nan`; a modern glibc would print `-nan`).
- Additions the original does not have: FLAC input (a file starting with `fLaC`, which the original
  rejects), including conversion of non-16-bit FLAC and the handling of tagged, cut-short and
  damaged files above, and `aucdtect-scan`.

Everything else is deliberately kept, including the original's bugs, because they affect verdicts:
see `../re/NOTES.md` ("Original bugs/quirks"). The port also computes everything the original
computes but never prints (an unused curve fit, unreachable weight sets, ...); `AUCD_DUMP=1` prints
those values to stderr.

## How it is checked

`../harness/compare.py target/release/aucdtect --port` replays 611 recorded runs of the original
(16 CD tracks, their 112 lossy round-trips, 16 synthetic edge cases; single files, `-d` sets, stdin
and CLI errors) and diffs stdout, stderr and exit status. `../harness/wide.py` runs the original and
this port side by side over a music library. `flac_check.py` checks FLAC input against the same
recordings, `flac_tolerance_check.py` tagged, cut-short and damaged FLAC files, `scan_check.py` the scanner, and `dump_compare.py` / `trace_orig` the unprinted
internals (against the C reference and against the original binary itself).

The original computes in x87 80-bit precision. Plain f64 reproduces it everywhere except
float-to-int conversions, where an extended-precision product can sit just below an integer
(`(int)(100.0 * 0.95)` is 94 on the x87, 95 in f64). Those go through a small software 80-bit type
(`src/x87.rs`).
