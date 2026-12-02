"""Classify how a candidate's output differs from the goldens: verdict/percent changes vs feature drift.

Usage: python3 -I harness/drift.py <candidate-binary> [--rt sarge] [--jobs N] [--filter SUBSTR]
Only single-file verbose cases (file__*__v-m*) are considered. Must run outside the Claude Code sandbox
for 32-bit candidates.
"""
import argparse, glob, json, os, re, subprocess
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FEAT = re.compile(r"^(.*?):\s+(-?[0-9.]+e[-+][0-9]+|-?nan|-?inf)", re.M)
VERD = re.compile(r"(MPEG|CDDA) with probability (\d+)%|Could not qualify")


def parse(text):
    feats = {k: float(v) for k, v in FEAT.findall(text)}
    m = VERD.search(text)
    return feats, (m.group(0) if m else None)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("binary")
    ap.add_argument("--rt", default="sarge")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--filter", default="")
    a = ap.parse_args()
    gs = [json.load(open(p)) for p in sorted(glob.glob(os.path.join(ROOT, "golden", a.rt, "file__*__v-m*.json")))]
    gs = [g for g in gs if a.filter in g["case"] and not g.get("timeout")]

    def run(g):
        p = subprocess.run([os.path.abspath(a.binary), *g["args"]], cwd=ROOT, capture_output=True)
        return g, p.stdout.decode("latin-1")

    with ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(run, gs))
    exact = verdict_changed = 0
    worst = {}
    changed = []
    for g, out in res:
        if out == g["stdout"]:
            exact += 1
            continue
        gf, gv = parse(g["stdout"])
        cf, cv = parse(out)
        if gv != cv:
            verdict_changed += 1
            changed.append((g["case"], gv, cv))
        for k in gf:
            if k in cf and gf[k] != cf[k]:
                rel = abs(gf[k] - cf[k]) / max(abs(gf[k]), 1e-300)
                worst[k] = max(worst.get(k, 0.0), rel)
    print(f"{len(res)} cases: {exact} identical, {len(res) - exact} differ, {verdict_changed} with a different verdict/percent")
    for k, v in sorted(worst.items(), key=lambda kv: -kv[1]):
        print(f"  worst relative drift {v:.3g}  {k}")
    for c in changed[:20]:
        print("  ", c)


if __name__ == "__main__":
    main()
