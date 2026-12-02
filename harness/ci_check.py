"""CI check: run a build of the port over testdata/ and compare stdout, stderr and exit status with
the original's recorded outputs (testdata/expected.json, made by harness/build_testdata.py).
Standard library only; works on Linux, macOS and Windows.
Usage: python3 harness/ci_check.py <aucdtect binary>
"""
import difflib, json, os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    binary = os.path.abspath(sys.argv[1])
    cases = json.load(open(os.path.join(ROOT, "testdata", "expected.json")))
    fails = []
    for c in cases:
        p = subprocess.run([binary, *c["args"]], cwd=ROOT, capture_output=True, stdin=subprocess.DEVNULL)
        got = {"rc": p.returncode, "stdout": p.stdout.decode("latin-1"), "stderr": p.stderr.decode("latin-1")}
        bad = [k for k in ("rc", "stdout", "stderr") if got[k] != c[k]]
        if bad:
            fails.append((c, got, bad))
    print(f"{len(cases) - len(fails)}/{len(cases)} cases match the original")
    for c, got, bad in fails[:5]:
        print(f"\n=== {c['case']} ({', '.join(bad)}) rc expected {c['rc']} got {got['rc']}")
        for k in ("stdout", "stderr"):
            if k in bad:
                for line in list(difflib.unified_diff(c[k].replace("\r", "\\r\n").splitlines(),
                                                      got[k].replace("\r", "\\r\n").splitlines(),
                                                      "expected", "got", lineterm="", n=1))[:20]:
                    print("   ", line)
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
