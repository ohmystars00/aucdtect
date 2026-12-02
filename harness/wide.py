"""Wide differential test: original vs candidate on real library tracks outside the corpus.

Each track is decoded to a temporary 16-bit WAV (native rate/channels), both programs are run with
the same args, stdout is compared byte-for-byte, and the WAV is deleted. The library is only read.
Must run outside the Claude Code sandbox (the original is a 32-bit binary).

Usage: python3 -I harness/wide.py <candidate> <library> [--flac N] [--lossy N] [--args "-v -m8"]
                                  [--jobs N] [--seed S] [--out results.jsonl] [--list FILE] [--direct]
--list: test exactly the paths in FILE (one per line) instead of sampling the library.
--direct: give the candidate the source file itself (it decodes FLAC natively), not the WAV; the
file name and the candidate's "Note:" line (conversion notice) are ignored in the comparison.
"""
import argparse, json, os, random, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FFMPEG = os.path.join(ROOT, "tools/ffmpeg/bin/ffmpeg")
VERD = re.compile(r"(MPEG|CDDA) with probability (\d+)%|Could not qualify")


def find(lib, exts):
    out = []
    for d, _, fs in os.walk(lib):
        out += [os.path.join(d, f) for f in fs if f.lower().rsplit(".", 1)[-1] in exts]
    return sorted(out)


def run_one(i, src, cand, args, tmp, direct=False):
    wav = os.path.join(tmp, f"w{i}.wav")
    try:
        d = subprocess.run([FFMPEG, "-v", "error", "-nostdin", "-y", "-i", src, "-map", "0:a:0",
                            "-c:a", "pcm_s16le", wav], capture_output=True)
        if d.returncode != 0:
            return {"src": src, "skip": d.stderr.decode(errors="replace")[-200:]}
        o = subprocess.run([os.path.join(ROOT, "harness/orig.sh"), *args, wav], capture_output=True,
                           env=dict(os.environ, AUCD_RT="sarge"), timeout=3600)
        c = subprocess.run([cand, *args, src if direct else wav], capture_output=True, timeout=3600)
        go, co = o.stdout.decode("latin-1"), c.stdout.decode("latin-1")
        if direct:
            go = go.replace(f"[{os.path.basename(wav)}]", "[]")
            co = co.replace(f"[{os.path.basename(src)}]", "[]")
            co = "".join(l for l in co.splitlines(True) if not l.startswith("Note: "))
        vo, vc = VERD.search(go), VERD.search(co)
        return {"src": src, "same": go == co and o.returncode == c.returncode,
                "orig": vo.group(0) if vo else None, "cand": vc.group(0) if vc else None,
                "orig_out": None if go == co else go, "cand_out": None if go == co else co}
    finally:
        if os.path.exists(wav):
            os.unlink(wav)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("library")
    ap.add_argument("--flac", type=int, default=10**9)
    ap.add_argument("--lossy", type=int, default=300)
    ap.add_argument("--args", default="-v -m8")
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--out")
    ap.add_argument("--list")
    ap.add_argument("--direct", action="store_true")
    a = ap.parse_args()
    rng = random.Random(a.seed)
    flac = find(a.library, {"flac"})
    lossy = find(a.library, {"mp3", "opus", "m4a", "ogg"})
    srcs = rng.sample(flac, min(a.flac, len(flac))) + rng.sample(lossy, min(a.lossy, len(lossy)))
    if a.list:
        srcs = [l.rstrip("\n") for l in open(a.list) if l.strip()]
    cand = os.path.abspath(a.candidate)
    args = a.args.split()
    tmp = tempfile.mkdtemp(prefix="wide-", dir=os.environ.get("TMPDIR"))
    res = []
    with ThreadPoolExecutor(a.jobs) as ex:
        futs = [ex.submit(run_one, i, s, cand, args, tmp, a.direct) for i, s in enumerate(srcs)]
        for n, f in enumerate(futs, 1):
            res.append(f.result())
            if n % 25 == 0:
                print(f"  {n}/{len(srcs)}", file=sys.stderr, flush=True)
    os.rmdir(tmp)
    if a.out:
        with open(a.out, "w") as fh:
            for r in res:
                fh.write(json.dumps(r) + "\n")
    done = [r for r in res if "skip" not in r]
    same = sum(r["same"] for r in done)
    vdiff = [r for r in done if r["orig"] != r["cand"]]
    print(f"{len(srcs)} tracks ({len(res) - len(done)} undecodable): {same}/{len(done)} identical stdout, "
          f"{len(vdiff)} verdict/percent differences")
    tally = {}
    for r in done:
        k = (r["orig"] or "none").split(" with")[0]
        tally[k] = tally.get(k, 0) + 1
    print("  original verdicts:", tally)
    for r in [r for r in done if not r["same"]][:10]:
        print("  DIFF", r["src"], "|", r["orig"], "->", r["cand"])


if __name__ == "__main__":
    main()
