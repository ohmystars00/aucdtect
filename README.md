# auCDtect, reverse engineered and rewritten

Is that FLAC really from a CD, or was it made from an MP3?

auCDtect 0.8.2 (2004, Oleg Berngardt and Alexander Djourik) answers that question by analysing the
audio itself. It was a standard tool for checking lossless rips, but it has been unmaintained for
years, it reads only WAV, and its Linux build now crashes on current distributions.

This repository reverse engineers it and rewrites it in Rust. The rewrite gives **the same output
as the original, byte for byte**, on every recorded test case, and adds FLAC input, a fast scanner
for whole libraries, and builds for Linux, macOS and Windows.

## Quick start

1. Download the build for your system from the [Releases](../../releases) page and unpack it.
2. Run it on a track:

```console
$ aucdtect track.flac
...
This track looks like CDDA with probability 100%

$ aucdtect suspicious.flac
...
This track looks like MPEG with probability 94%
```

To check a whole folder at once, use the scanner. It uses every CPU core and writes one line per
track:

```sh
aucdtect-scan /path/to/music > report.csv
```

**macOS:** the builds are not signed. If macOS refuses to open them, run
`xattr -d com.apple.quarantine aucdtect aucdtect-scan` once in the unpacked folder.
**Windows:** SmartScreen may warn about an unknown publisher; choose "More info", then "Run anyway".

Which Linux build: `linux-x86_64` needs glibc 2.35 or newer (most distributions from 2022 on);
`linux-x86_64-static` runs on any x86_64 Linux.

## Reading the verdict

- **CDDA**: the audio looks like it came straight from a CD.
- **MPEG**: the audio looks like it passed through a lossy encoder. Any lossy source is reported
  as "MPEG", not only MP3.
- **Could not qualify the source**: the detector could not decide.

Treat a verdict as strong evidence, not proof. The original detector makes mistakes, and this
rewrite reproduces its verdicts exactly, mistakes included. It dates from 2004 and knows MP3 best:
it catches some AAC, and it does not recognise Opus at all (in the test set, every Opus round trip
passes as CDDA). A suspicious result is worth a second
look with a spectrogram. The tool was built for CD audio (16-bit, 44.1 kHz); hi-res files are
converted to 16-bit first, and their verdicts deserve extra caution.

`-m0` is the slowest and most accurate mode, `-m40` the fastest; the default is `-m8`. `-v` prints
the measurements behind the verdict, and `-d` adds a verdict for a whole set of tracks (an album).

Full usage, the scanner's output columns, and the few deliberate differences from the original
are in [rust/README.md](rust/README.md).

## Building from source

With a Rust toolchain installed:

```sh
cd rust
cargo build --release      # → target/release/aucdtect and target/release/aucdtect-scan
```

## How it was done

The original is a stripped 32-bit Linux binary from 2004 with no source code. The rewrite was
made by:

- decompiling it with Ghidra and rebuilding its algorithm as C that matches the original byte for
  byte ([cref/](cref/));
- recovering the weights of its small neural network from the machine code;
- porting that to Rust, keeping the original's bugs where they change verdicts;
- reproducing the original's 80-bit floating-point arithmetic where it matters: ordinary 64-bit
  maths changed 142 verdicts;
- checking every result against recorded runs of the original binary: 611 cases, covering single
  files, whole albums, standard input and command-line errors. CI repeats the comparison on a
  synthetic test set (85 cases) on Linux, macOS and Windows before any release is built.

The details are in [re/NOTES.md](re/NOTES.md).

| Directory | Contents |
|---|---|
| `rust/` | The rewrite (`aucdtect`, `aucdtect-scan`) |
| `cref/` | C reconstruction from the decompiled binary, matching it byte for byte |
| `re/` | Ghidra pipeline, weight extraction, notes |
| `harness/` | Test tools: recorded runs of the original, comparisons, a ptrace probe of the original |
| `golden/` | Outputs recorded from the original binary |
| `testdata/` | Small synthetic test set with the original's outputs, used by CI |
| `original/` | The original Linux binary, as distributed |

## Credits and licence

auCDtect was written by Oleg Berngardt and Alexander Djourik, © 2004. The original was released as
freeware that may be redistributed free of charge. This rewrite is derived from it and is
distributed on the same terms; see [LICENSE](LICENSE). It is not affiliated with or endorsed by the
original authors.
