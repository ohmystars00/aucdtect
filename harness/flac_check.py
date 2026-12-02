"""Check FLAC input: each clean corpus WAV (cdda, lossy) is encoded to FLAC, the candidate is run on the
.flac with the golden case's args, and stdout/stderr/rc must equal the original's golden for the .wav
(with the file name in "Processing file:" changed accordingly).

Synthetic edge cases are skipped: their quirks (trailing chunks, odd sizes, truncation) live in the
WAV container, which FLAC does not carry.
Usage: python3 -I harness/flac_check.py <candidate> [--rt sarge] [--jobs N]
"""
import argparse, glob, json, os, subprocess, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FFMPEG = os.path.join(ROOT, "tools/ffmpeg/bin/ffmpeg")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("candidate")
    ap.add_argument("--rt", default="sarge")
    ap.add_argument("--jobs", type=int, default=12)
    a = ap.parse_args()
    cand = os.path.abspath(a.candidate)
    tmp = tempfile.mkdtemp(prefix="flac-", dir=os.environ.get("TMPDIR"))
    wavs = sorted(glob.glob(os.path.join(ROOT, "corpus/cdda/*.wav")) + glob.glob(os.path.join(ROOT, "corpus/lossy/*.wav")))

    def enc(w):
        f = os.path.join(tmp, os.path.basename(w)[:-4] + ".flac")
        subprocess.run([FFMPEG, "-v", "error", "-nostdin", "-y", "-i", w, "-c:a", "flac", f], check=True)
        return os.path.relpath(w, ROOT), f

    with ThreadPoolExecutor(a.jobs) as ex:
        flac = dict(ex.map(enc, wavs))
    goldens = [json.load(open(p)) for p in sorted(glob.glob(os.path.join(ROOT, "golden", a.rt, "file__*.json")))]
    goldens = [g for g in goldens if g["args"][-1] in flac]

    def run(g):
        w = g["args"][-1]
        f = flac[w]
        p = subprocess.run([cand, *g["args"][:-1], f], cwd=ROOT, capture_output=True)
        want = g["stdout"].replace(f"[{os.path.basename(w)}]", f"[{os.path.basename(f)}]")
        ok = (p.returncode == g["rc"] and p.stdout.decode("latin-1") == want
              and p.stderr.decode("latin-1") == g["stderr"])
        return g["case"], ok

    with ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(run, goldens))
    for f in flac.values():
        os.unlink(f)
    os.rmdir(tmp)
    bad = [c for c, ok in res if not ok]
    print(f"{len(res) - len(bad)}/{len(res)} FLAC cases match the original's .wav goldens")
    for c in bad[:10]:
        print("  MISMATCH", c)


if __name__ == "__main__":
    main()
