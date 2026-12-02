"""Record golden outputs of the original auCDtect over the corpus.

Usage: python3 -I harness/run_golden.py [--rt sarge|modern] [--jobs N]
Writes golden/<rt>/<case>.json: {"case", "args", "stdin", "rc", "stdout", "stderr"} (stdout/stderr raw, latin-1).
Must run outside the Claude Code sandbox (32-bit syscalls are blocked there).
"""
import argparse, glob, json, os, subprocess
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORIG = os.path.join(ROOT, "harness", "orig.sh")
CORPUS = os.path.join(ROOT, "corpus")
MODES = ["-m0", "-m8", "-m40"]


def cases():
    files = sorted(glob.glob(os.path.join(CORPUS, "*", "*.wav")))
    rel = lambda p: os.path.relpath(p, ROOT)
    for p in files:
        name = os.path.splitext(os.path.basename(p))[0]
        for m in MODES:
            yield f"file__{name}__v{m}", ["-v", m, rel(p)], None
        yield f"file__{name}__plain", [rel(p)], None
    cdda = [rel(p) for p in files if "/cdda/" in p]
    lossy = lambda v: [rel(p) for p in files if p.endswith(f"_{v}.wav")]
    sets = {
        "cdda": cdda,
        "mp3_cbr128": lossy("mp3_cbr128"),
        "mp3_cbr320": lossy("mp3_cbr320"),
        "mixed": [x for pair in zip(cdda[:4], lossy("mp3_v0")[4:8]) for x in pair],
        "with_synth": cdda[:3] + [rel(p) for p in files if "/synth/" in p],
    }
    for sname, fs in sets.items():
        for m in ("-m8", "-m40"):
            yield f"set__{sname}__d{m}", ["-d", m, *fs], None
            yield f"set__{sname}__dv{m}", ["-d", "-v", m, *fs], None
    for p in [x for x in files if os.path.basename(x) in ("t05.wav", "t05_mp3_cbr128.wav", "mono16.wav", "truncated.wav")]:
        name = os.path.splitext(os.path.basename(p))[0]
        yield f"stdin__{name}__v-m8", ["-v", "-m8", "--"], p  # original hangs: skip loop spins at EOF
        yield f"stdin__{name}__v-m0", ["-v", "-m0", "--"], p
    yield "cli__noargs", [], None
    yield "cli__help", ["-h"], None
    yield "cli__missing", ["-v", "corpus/does_not_exist.wav"], None
    yield "cli__badmode", ["-m99", "-v", "corpus/cdda/t05.wav"], None
    yield "cli__negmode", ["-m-3", "-v", "corpus/synth/sine1k.wav"], None
    yield "cli__unknownflag", ["-x", "corpus/synth/sine1k.wav"], None
    yield "cli__notwav", ["-v", "harness/orig.sh"], None


def run(rt, case):
    name, args, stdin_path = case
    out = os.path.join(ROOT, "golden", rt, name + ".json")
    if os.path.exists(out):
        return
    stdin = open(stdin_path, "rb") if stdin_path else subprocess.DEVNULL
    # Known hangs in the original (stdin skip loop at EOF, negative -m seeking backwards) get a short
    # timeout and are recorded as {"timeout": true}; their buffered stdout is lost when killed.
    limit = 60 if name.startswith(("stdin__", "cli__")) else 1800
    try:
        p = subprocess.run([ORIG, *args], cwd=ROOT, stdin=stdin, capture_output=True,
                           env={**os.environ, "AUCD_RT": rt}, timeout=limit)
        rc, so, se, to = p.returncode, p.stdout, p.stderr, False
    except subprocess.TimeoutExpired as e:
        rc, so, se, to = None, e.stdout or b"", e.stderr or b"", True
    finally:
        if stdin_path:
            stdin.close()
    rec = {"case": name, "args": args, "stdin": stdin_path and os.path.relpath(stdin_path, ROOT),
           "rc": rc, "timeout": to, "stdout": so.decode("latin-1"), "stderr": se.decode("latin-1")}
    with open(out + ".tmp", "w") as f:
        json.dump(rec, f, indent=1)
    os.replace(out + ".tmp", out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rt", default="sarge")
    ap.add_argument("--jobs", type=int, default=12)
    a = ap.parse_args()
    os.makedirs(os.path.join(ROOT, "golden", a.rt), exist_ok=True)
    cs = list(cases())
    with ThreadPoolExecutor(a.jobs) as ex:
        list(ex.map(lambda c: run(a.rt, c), cs))
    print(f"{a.rt}: {len(cs)} cases")


if __name__ == "__main__":
    main()
