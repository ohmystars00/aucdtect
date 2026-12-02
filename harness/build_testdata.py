"""Build testdata/: a small, synthetic (copyright-free) test set for CI, with expected outputs recorded
from the ORIGINAL binary.

Music-like signals (chords with harmonics and vibrato, a pink-ish noise floor, percussive transients,
full bandwidth) are generated, then round-tripped through lossy codecs with the bundled ffmpeg. Audio
is committed as FLAC (CI feeds the FLAC straight to the port, which is proven equivalent to the .wav;
see harness/flac_check.py). A few tiny WAV edge cases from the corpus are committed as-is, for the
WAV container code. The goldens come from running the original (sarge runtime) on the WAV forms.

Must run outside the Claude Code sandbox (the original is 32-bit). Writes testdata/ and
testdata/expected.json. Usage: python3 -I harness/build_testdata.py
"""
import json, math, os, random, shutil, struct, subprocess, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FFMPEG = os.path.join(ROOT, "tools/ffmpeg/bin/ffmpeg")
OUT = os.path.join(ROOT, "testdata")
RATE, SECS = 44100, 6
LOSSY = {"mp3_64": ["-c:a", "libmp3lame", "-b:a", "64k"], "mp3_128": ["-c:a", "libmp3lame", "-b:a", "128k"],
         "aac_96": ["-c:a", "aac", "-b:a", "96k"], "opus_64": ["-c:a", "libopus", "-b:a", "64k"]}
# Synthetic corpus signals that reach decision paths the music pieces do not (hard rule, NaN
# smoothness, clipping, mono, 48 kHz); committed as FLAC.
SYNTH_FLAC = ["sine_sweep", "silence", "sine1k", "square_clipped", "mono16", "rate48k"]
WAV_EDGES = ["exact_8192x2", "tiny_4000", "truncated", "fmt18", "odd_chunk", "list_chunk", "bits8", "bits24"]


def ff(*a):
    subprocess.run([FFMPEG, "-v", "error", "-nostdin", "-y", *a], check=True)


def write_wav(path, left, right):
    data = b"".join(struct.pack("<hh", l, r) for l, r in zip(left, right))
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVEfmt " +
                struct.pack("<IHHIIHH", 16, 1, 2, RATE, RATE * 4, 4, 16) + b"data" + struct.pack("<I", len(data)) + data)


def music(seed, root_hz, tempo, bright):
    """A few bars of a chord progression with harmonics, noise floor and drum-like transients."""
    rng = random.Random(seed)
    n = RATE * SECS
    beat = int(RATE * 60 / tempo)
    prog = [[0, 4, 7], [5, 9, 12], [7, 11, 14], [3, 7, 10]]
    noise_l = noise_r = 0.0
    out_l, out_r = [], []
    for i in range(n):
        t = i / RATE
        chord = prog[(i // (beat * 4)) % len(prog)]
        v = 0.0
        for k, semi in enumerate(chord):
            f = root_hz * 2 ** (semi / 12) * (1 + 0.003 * math.sin(2 * math.pi * 5 * t + k))
            for h in range(1, 12):
                if f * h < 21000:
                    v += math.sin(2 * math.pi * f * h * t + k * h) / h ** (1.6 - bright)
        # Pink-ish noise floor (one-pole filtered white) and a hi-hat-like burst on each off-beat.
        noise_l = 0.97 * noise_l + rng.gauss(0, 1)
        noise_r = 0.97 * noise_r + rng.gauss(0, 1)
        ph = (i % beat) / beat
        hat = rng.gauss(0, 1) * math.exp(-40 * abs(ph - 0.5)) * bright
        kick = math.sin(2 * math.pi * 55 * t) * math.exp(-12 * ph)
        l = 2200 * v + 300 * noise_l + 5000 * hat + 9000 * kick
        r = 2200 * v + 300 * noise_r + 5000 * hat * 0.8 + 9000 * kick
        out_l.append(max(-32768, min(32767, int(l))))
        out_r.append(max(-32768, min(32767, int(r))))
    return out_l, out_r


def run_orig(args):
    p = subprocess.run([os.path.join(ROOT, "harness/orig.sh"), *args], cwd=ROOT, capture_output=True,
                       env=dict(os.environ, AUCD_RT="sarge"), timeout=600)
    return {"args": args, "rc": p.returncode, "stdout": p.stdout.decode("latin-1"), "stderr": p.stderr.decode("latin-1")}


def main():
    if os.path.isdir(OUT):
        shutil.rmtree(OUT)
    os.makedirs(OUT)
    tmp = tempfile.mkdtemp(prefix="testdata-", dir=os.environ.get("TMPDIR"))
    pieces = {"bright": music(1, 110.0, 100, 0.6), "warm": music(2, 87.3, 84, 0.2), "busy": music(3, 146.8, 132, 0.9)}
    wavs = {}  # name -> (wav used for the golden, committed file)
    for name, (l, r) in pieces.items():
        src = os.path.join(tmp, name + ".wav")
        write_wav(src, l, r)
        wavs[name] = src
        for tag, codec in LOSSY.items():
            enc = os.path.join(tmp, f"{name}_{tag}.mka")
            dec = os.path.join(tmp, f"{name}_{tag}.wav")
            ff("-i", src, *codec, enc)
            ff("-i", enc, "-ar", str(RATE), "-c:a", "pcm_s16le", "-map_metadata", "-1", "-fflags", "+bitexact", dec)
            wavs[f"{name}_{tag}"] = dec
    for name in SYNTH_FLAC:
        wavs[name] = os.path.join(ROOT, "corpus/synth", name + ".wav")
    cases = []
    for name, wav in sorted(wavs.items()):
        flac = os.path.join(OUT, name + ".flac")
        ff("-i", wav, "-c:a", "flac", flac)
        for args in (["-v", "-m8"], ["-v", "-m0"], ["-m40"]):
            g = run_orig([*args, os.path.relpath(wav, ROOT)])
            g["stdout"] = g["stdout"].replace(f"[{os.path.basename(wav)}]", f"[{name}.flac]")
            g["args"] = [*args, f"testdata/{name}.flac"]
            cases.append(dict(g, case=f"{name}__{''.join(args)}"))
    # A -d set over everything.
    order = sorted(wavs)
    g = run_orig(["-d", "-m8", *[os.path.relpath(wavs[n], ROOT) for n in order]])
    for n in order:
        g["stdout"] = g["stdout"].replace(f"[{os.path.basename(wavs[n])}]", f"[{n}.flac]")
    g["args"] = ["-d", "-m8", *[f"testdata/{n}.flac" for n in order]]
    cases.append(dict(g, case="set__all__-d-m8"))
    # WAV container edge cases: committed as-is, goldens recorded directly.
    for name in WAV_EDGES:
        shutil.copy(os.path.join(ROOT, "corpus/synth", name + ".wav"), os.path.join(OUT, name + ".wav"))
        for args in (["-v", "-m8"], ["-v", "-m0"]):
            g = run_orig([*args, f"testdata/{name}.wav"])
            cases.append(dict(g, case=f"{name}__{''.join(args)}"))
    for args, name in ((["-h"], "help"), ([], "noargs"), (["-m41", "x.wav"], "badmode"),
                       (["testdata/missing.wav"], "missing"), (["-x"], "unknownflag")):
        cases.append(dict(run_orig(args), case=f"cli__{name}"))
    shutil.rmtree(tmp)
    with open(os.path.join(OUT, "expected.json"), "w") as f:
        json.dump(cases, f, indent=0)
    total = sum(os.path.getsize(os.path.join(OUT, x)) for x in os.listdir(OUT))
    verdicts = {}
    for c in cases:
        for v in ("MPEG with", "CDDA with", "Could not qualify"):
            if v in c["stdout"]:
                verdicts[v] = verdicts.get(v, 0) + 1
    print(f"{len(cases)} cases, {len(os.listdir(OUT))} files, {total / 1e6:.1f} MB; verdicts {verdicts}")


if __name__ == "__main__":
    main()
