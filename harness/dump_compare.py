"""Compare the AUCD_DUMP=1 internals (values the original computes but never prints) between the C
reference and the Rust port, over every corpus file. Integers must match exactly; floats are reported
by worst relative difference (the C reference uses x87 80-bit intermediates, the port f64).

Usage: python3 -I harness/dump_compare.py <cref-binary> <rust-binary> [--args "-m8"] [--jobs N]
Must run outside the Claude Code sandbox (the C reference is 32-bit).
"""
import argparse, glob, math, os, re, subprocess
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INT_FIELDS = {"clips", "zc_total", "phase_first", "phase_last", "fit_singular", "fit_peak", "pass", "cdda"}


def dump(binary, args, f):
    p = subprocess.run([binary, *args, f], cwd=ROOT, capture_output=True, env=dict(os.environ, AUCD_DUMP="1"))
    lines = p.stderr.decode("latin-1").replace("\r", "\n").splitlines()
    return [l.split() for l in lines if l and not l.startswith("Data analysis")]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cref")
    ap.add_argument("rust")
    ap.add_argument("--args", default="-m8")
    ap.add_argument("--jobs", type=int, default=12)
    a = ap.parse_args()
    files = sorted(glob.glob(os.path.join(ROOT, "corpus/*/*.wav")))
    args = a.args.split()

    def one(f):
        return f, dump(os.path.abspath(a.cref), args, f), dump(os.path.abspath(a.rust), args, f)

    with ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(one, files))
    bad, worst, nvals = [], {}, 0
    for f, c, r in res:
        name = os.path.relpath(f, ROOT)
        if len(c) != len(r):
            bad.append(f"{name}: {len(c)} vs {len(r)} dump lines")
            continue
        for lc, lr in zip(c, r):
            if len(lc) != len(lr) or lc[0] != lr[0]:
                bad.append(f"{name}: {' '.join(lc)} | {' '.join(lr)}")
                continue
            # Lines are "name value name value ..." or "name index value".
            for k in range(1, len(lc)):
                tc, tr = lc[k], lr[k]
                try:
                    x, y = float(tc), float(tr)
                except ValueError:
                    if tc != tr:
                        bad.append(f"{name}: {lc[0]}: {tc} vs {tr}")
                    continue
                key = lc[0] if len(lc) == 3 else lc[k - 1]
                if (len(lc) == 3 and k == 1) or key in INT_FIELDS:
                    if x != y:
                        bad.append(f"{name}: {key} {' '.join(lc[1:2])}: {tc} vs {tr}")
                    continue
                nvals += 1
                if math.isnan(x) and math.isnan(y) or x == y:
                    continue
                rel = abs(x - y) / max(abs(x), abs(y))
                if rel > worst.get(key, (0,))[0]:
                    worst[key] = (rel, name, " ".join(lc[:2]), tc, tr)
    print(f"{len(res)} files, {nvals} float values compared, {len(bad)} exact-field mismatches")
    for b in bad[:15]:
        print("  MISMATCH", b)
    for k, (rel, name, where, tc, tr) in sorted(worst.items(), key=lambda kv: -kv[1][0]):
        print(f"  worst rel diff {rel:.3g}  {k}  ({name}: {where}: {tc} vs {tr})")


if __name__ == "__main__":
    main()
