# auCDtect 0.8.2 — RE notes

Target: `original/auCDtect` (Linux ELF i386, GCC 2.95-era, stripped, sha256 55ff1463…990c),
from the Slackware 13.0 package (true-audio.com is now a squatted domain).

## Status
- `cref/aucd.c` is a C reimplementation that matches the original **byte-for-byte on all 611
  golden cases** (stdout, stderr progress, exit code) when built against sarge glibc 2.3.2.
- Ghidra pipeline: `re/run_ghidra.sh` → `re/out/decomp.c`, `re/out/functions.tsv`.
- Weights: `re/scripts/extract_weights.py` (symbolic replay of the machine code) → `re/out/weights.json`
  → `re/scripts/gen_weights_h.py` → `cref/weights.h` (raw stores) and `re/scripts/gen_weights_rs.py` →
  `rust/src/weights.rs` (decoded parameters, exact bit patterns; asserts the 8→20→1 shape).
- `rust/` is the Rust port: native f64, **611/611** golden cases with `harness/compare.py --port`
  (deviations: stdin prints a verdict and does not hang, negative `-m` prints usage; see rust/README.md).

## Running things (all 32-bit; must run outside the Claude Code sandbox — seccomp kills i386 syscalls)
- Original: `AUCD_RT=sarge|modern harness/orig.sh [args]` (extracted i386 runtimes in `tools/`).
- C reference: `make -C cref` → `cref/aucd-sarge`, `cref/aucd-modern`.
- Corpus: `python3 -I harness/build_corpus.py <your_music_folder>` → `corpus/` (git-ignored).
- Goldens: `python3 -I harness/run_golden.py --rt sarge|modern` → `golden/<rt>/*.json`.
- Diff a candidate: `python3 -I harness/compare.py <binary> --rt sarge` (`--port` for the Rust port).
- Rust: `harness/cargo.sh build --release` in `rust/` (toolchain in `tools/rust`, project-local).
- Read the original's internal state: `harness/trace_orig ADDR:eax ADDR:ebp-OFF:dN -- args` (ptrace
  breakpoints, no gdb; build with `gcc -O2 -o harness/trace_orig harness/trace_orig.c`). E.g. the QR fit:
  `harness/trace_orig 804af60:eax 804af89:ebp-4f538:d5 -- -m8 file.wav` (singular flag, coefficients).
- Wide differential test vs the original on library tracks: `python3 -I harness/wide.py <binary> <library>`.

## Algorithm
1. WAV reader (08048ba8): PCM 16-bit only; blocks of 8192 interleaved samples; `-mS` skips
   `S*channels*8192` bytes after each block.
2. Per block, per channel (0804a044): first difference, RMS-normalise to 10000 (080499f0); Mayer FHT
   (0805d3e4) → complex spectrum → magnitudes (08049c60); accumulate log10 spectrum mean/sq.
   Using the last channel: phase-difference deviation over bins 0x1e70..0x1ffe → histogram + min;
   scan down from the top for four "boundary" bins (range jump of log/linear magnitude over 100-bin
   windows 25 bins apart, thresholds 1.3/1.9/1.2/2.4) → Hz histograms.
3. Per track (0804aac0): mean boundary frequencies; 200-bin running max of the hi-boundary histogram;
   weighted quartic QR fit of the phase histogram (result unused); spectral-peak metric over the
   averaged log spectrum.
4. Decision: hard rule (min phase deviation < 0.05 and boundary gap < 4500 Hz → MPEG 95%), else MLP
   8→20→1 (weight set 0; if it says CDDA, set 1) → two 200-entry likelihood tables → verdict.
   `-d` multiplies per-track likelihoods.

## Original bugs/quirks that are reproduced (and must be in the Rust port)
- Likelihood tables have 200 entries but index is clamped to 200: entry 200 reads a stale stack slot
  = classifier's last normalised hidden unit 14 (frame offset -0x98). Hit whenever net output ≳ 0.99.
- Upper half of the magnitude array mirrors entries not yet written this block (stale from the
  previous block); the boundary scan reads it.
- Data chunk length ignored (reads to EOF incl. trailing chunks); chunk sizes not padded to even;
  a short final read re-analyses the previous block's tail (static buffer, persists across files).
- Peak-metric loop reads one past the written range of a stack array (always 0.0).
- `state[0]` never written (zero) ⇒ weight set 2 and "default" set are dead code.
- stdin (`--`) mode never prints a verdict, and hangs at EOF with `-m` > 0 (skip loop subtracts
  fread's 0). Negative `-m` also hangs (seeks backwards).
- Clip handling compares samples for equality with 32768.0 / -32767.0.
- Frees only list head and tail (double free when one file).
- All `(int)` conversions truncate.

## Precision
- Original: x87 80-bit intermediates, every named variable spilled to a double (-O0 style). FHT is
  compiled the same way (fldl/fstpl dominated).
- sarge libm returns unrounded 80-bit results; modern glibc rounds to double. libm results are stored
  to doubles immediately at every call site in the hot paths, except `pow` in the fit (exact ints).
- Association order matters in the QR fit accumulation: `(pow_i*w)*pow_j` and `pow_i*(w*w)`.
- Measured libm sensitivity (`harness/drift.py cref/aucd-modern-nodf`): with modern glibc's
  double-rounded libm, 426/432 verbose single-file cases are byte-identical and **no verdict or
  percentage changes**; the other 6 differ only in NaN formatting (below). An f64 port is viable.
- NaN printing: x87 0/0 gives a negative NaN; glibc 2.3 printf prints it as `nan`, modern glibc as
  `-nan`. The port must print `nan` (silence → smoothness ratios are 0/0).
- **Pure f64 is enough except for float→int conversions.** A native SSE build of the C reference
  (`-mfpmath=sse -mlong-double-64`) changed 142 verdicts, all from `(int)(100.0 * p)`: x87 keeps the
  exact product (0.95 → 94.99999999999999556 → 94%), f64 rounds it to 95. With those conversions
  done exactly, 604/611 matched (the rest: `-nan` and the 32-bit-only negative `-m` hang). The Rust
  port routes every `(int)` conversion (percentages, progress, table index) and the verdict ratios
  through a software 80-bit type (`rust/src/x87.rs`).
- Unused computations are ported too (phase-deviation histogram and its weighted quartic QR fit,
  deviation running sums, clip/zero-crossing totals, classifier lo/hi range and confidence, weight
  sets 2/default and the unreachable third pass behind `THIRD_PASS`). `AUCD_DUMP=1` prints them to
  stderr from both `cref/aucd-sarge` and the Rust port; `harness/dump_compare.py` diffs the two over
  the corpus: all integer/flag fields identical, floats within 3e-13 relative.
- The QR fit is often rank-deficient (fewer than 5 occupied histogram bins), so its coefficients are
  rounding noise. The port evaluates it statement by statement in emulated x87 arithmetic, as the
  machine code does, and matches the **original binary** bit for bit on all 144 corpus files (read
  with `harness/trace_orig`).
- On modern glibc the original binary aborts (SIGABRT) at exit on single-file runs (double free),
  losing its buffered stdout — the original is effectively unusable on current distros.
