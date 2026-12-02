"""Replay golden cases against a candidate implementation and diff stdout/stderr/rc exactly.

Usage: python3 -I harness/compare.py <candidate-binary> [--rt sarge|modern] [--jobs N] [--filter SUBSTR]
                                     [--show N] [--port]
--port: the candidate is the Rust port, whose intentional deviations (rust/src/main.rs, "DEVIATION")
replace the original's behaviour in those cases: stdin input is reported exactly like the same file
named "stdin", and a negative -m prints the usage text instead of hanging.
The candidate is run with the same args/stdin and cwd as the golden recording. Cases where the
original hung are expected to hang (short timeout). Must run outside the Claude Code sandbox when
the candidate is a 32-bit binary.
"""
import argparse, difflib, glob, json, os, subprocess
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def run_case(binary, g):
    stdin = open(os.path.join(ROOT, g["stdin"]), "rb") if g["stdin"] else subprocess.DEVNULL
    limit = 20 if g.get("timeout") else 1800
    try:
        p = subprocess.run([binary, *g["args"]], cwd=ROOT, stdin=stdin, capture_output=True, timeout=limit)
        return {"rc": p.returncode, "timeout": False, "stdout": p.stdout.decode("latin-1"),
                "stderr": p.stderr.decode("latin-1")}
    except subprocess.TimeoutExpired:
        return {"rc": None, "timeout": True, "stdout": "", "stderr": ""}
    finally:
        if g["stdin"]:
            stdin.close()


def port_expectation(g, by_case):
    """For --port: the golden the Rust port must match instead, for cases where it deviates."""
    case = g["case"]
    if case.startswith("stdin__"):
        f = by_case["file__" + case[len("stdin__"):]]
        name = os.path.basename(g["stdin"])
        return dict(g, rc=0, timeout=False, stderr=f["stderr"],
                    stdout=f["stdout"].replace(f"Processing file:\t[{name}]", "Processing file:\t[stdin]"))
    if case == "cli__negmode":
        return dict(g, rc=0, timeout=False, stdout=by_case["cli__help"]["stdout"], stderr="")
    return g


def verdict(g, c):
    if g.get("timeout") or c["timeout"]:
        return [] if g.get("timeout") == c["timeout"] else ["timeout mismatch"]
    bad = []
    for k in ("rc", "stdout", "stderr"):
        if g[k] != c[k]:
            bad.append(k)
    return bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("binary")
    ap.add_argument("--rt", default="sarge")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--filter", default="")
    ap.add_argument("--show", type=int, default=5)
    ap.add_argument("--port", action="store_true")
    a = ap.parse_args()
    binary = os.path.abspath(a.binary)
    goldens = [json.load(open(p)) for p in sorted(glob.glob(os.path.join(ROOT, "golden", a.rt, "*.json")))]
    if a.port:
        by_case = {g["case"]: g for g in goldens}
        goldens = [port_expectation(g, by_case) for g in goldens]
    goldens = [g for g in goldens if a.filter in g["case"]]

    with ThreadPoolExecutor(a.jobs) as ex:
        results = list(ex.map(lambda g: (g, run_case(binary, g)), goldens))
    fails = [(g, c, verdict(g, c)) for g, c in results]
    fails = [f for f in fails if f[2]]
    print(f"{len(results) - len(fails)}/{len(results)} cases match ({a.rt} goldens)")
    by_kind = {}
    for g, c, bad in fails:
        by_kind.setdefault(",".join(bad), []).append(g["case"])
    for k, v in sorted(by_kind.items()):
        print(f"  mismatch [{k}]: {len(v)}  e.g. {', '.join(v[:6])}")
    for g, c, bad in fails[:a.show]:
        print(f"\n=== {g['case']} ({','.join(bad)}) rc golden={g['rc']} cand={c['rc']}")
        for k in ("stdout", "stderr"):
            if k in bad:
                gl = g[k].replace("\r", "\\r\n").splitlines()
                cl = c[k].replace("\r", "\\r\n").splitlines()
                for line in list(difflib.unified_diff(gl, cl, "golden", "candidate", lineterm="", n=1))[:30]:
                    print("   ", line)


if __name__ == "__main__":
    main()
