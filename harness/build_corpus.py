"""Build the parity-test corpus under corpus/ (git-ignored; derived from a local music library).

Usage: python3 -I harness/build_corpus.py <music_root> [--albums N] [--clip SECONDS]

- Picks one 44.1 kHz/16-bit stereo FLAC per album (deterministic: middle track of sorted list).
- Writes corpus/cdda/<id>.wav (decoded original, clipped) and lossy round-trips in corpus/lossy/.
- The first FULL_LENGTH picks are kept unclipped to cover long-track behaviour.
- Writes synthetic edge cases to corpus/synth/.
- Writes corpus/manifest.tsv: id, kind, source, variant, sha256.
"""
import argparse, hashlib, math, os, random, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FFMPEG = os.path.join(ROOT, "tools", "ffmpeg", "bin", "ffmpeg")
OUT = os.path.join(ROOT, "corpus")
FULL_LENGTH = 3

# (name, ffmpeg encoder args, container extension)
LOSSY = [
    ("mp3_cbr128", ["-c:a", "libmp3lame", "-b:a", "128k"], "mp3"),
    ("mp3_cbr320", ["-c:a", "libmp3lame", "-b:a", "320k"], "mp3"),
    ("mp3_v0", ["-c:a", "libmp3lame", "-q:a", "0"], "mp3"),
    ("mp3_v5", ["-c:a", "libmp3lame", "-q:a", "5"], "mp3"),
    ("aac_192", ["-c:a", "aac", "-b:a", "192k"], "m4a"),
    ("opus_128", ["-c:a", "libopus", "-b:a", "128k"], "opus"),
    ("vorbis_q5", ["-c:a", "libvorbis", "-q:a", "5"], "ogg"),
]


def flac_info(path):
    with open(path, "rb") as f:
        h = f.read(42)
    if h[:4] != b"fLaC":
        return None
    si = int.from_bytes(h[18:26], "big")
    return si >> 44, ((si >> 36) & 31) + 1, ((si >> 41) & 7) + 1


def ff(*args):
    subprocess.run([FFMPEG, "-hide_banner", "-loglevel", "error", "-y", *args], check=True)


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def pick_tracks(music_root, n_albums):
    albums = {}
    for dirpath, _, files in os.walk(music_root):
        flacs = sorted(f for f in files if f.lower().endswith(".flac"))
        good = []
        for f in flacs:
            p = os.path.join(dirpath, f)
            try:
                if flac_info(p) == (44100, 16, 2):
                    good.append(p)
            except OSError:
                pass
        if good:
            albums[dirpath] = good
    picks = [albums[a][len(albums[a]) // 2] for a in sorted(albums)]
    # Spread selection across the alphabet rather than taking the first N albums.
    if len(picks) > n_albums:
        step = len(picks) / n_albums
        picks = [picks[int(i * step)] for i in range(n_albums)]
    return picks


def write_wav(path, samples, rate=44100, channels=2, bits=16, fmt_extra=b"", pre_data_chunks=b"",
              truncate_to=None):
    """samples: interleaved ints already in range for `bits`."""
    width = bits // 8
    if bits == 8:
        data = bytes((s + 128) & 0xFF for s in samples)
    else:
        data = b"".join(int(s).to_bytes(width, "little", signed=True) for s in samples)
    fmt_body = struct.pack("<HHIIHH", 1, channels, rate, rate * channels * width, channels * width, bits) + fmt_extra
    body = b"WAVE" + b"fmt " + struct.pack("<I", len(fmt_body)) + fmt_body + pre_data_chunks
    body += b"data" + struct.pack("<I", len(data)) + data
    blob = b"RIFF" + struct.pack("<I", len(body)) + body
    if truncate_to is not None:
        blob = blob[:truncate_to]
    with open(path, "wb") as f:
        f.write(blob)


def synth(rows):
    d = os.path.join(OUT, "synth")
    os.makedirs(d, exist_ok=True)
    rng = random.Random(1234)
    n = 44100 * 10
    stereo = lambda f: [v for i in range(n) for v in (f(i), f(i))]
    cases = {
        "silence": dict(samples=[0] * (2 * n)),
        "sine1k": dict(samples=stereo(lambda i: int(16000 * math.sin(2 * math.pi * 1000 * i / 44100)))),
        "sine_sweep": dict(samples=stereo(lambda i: int(12000 * math.sin(2 * math.pi * (20 + 1000 * i / 44100) * i / 44100)))),
        "white_noise": dict(samples=[rng.randint(-20000, 20000) for _ in range(2 * n)]),
        "square_clipped": dict(samples=stereo(lambda i: 32767 if (i // 50) % 2 else -32768)),
        "lowpassed_noise_16k": None,  # filled by ffmpeg below
        "mono16": dict(samples=[int(16000 * math.sin(2 * math.pi * 440 * i / 44100)) for i in range(n)], channels=1),
        "rate48k": dict(samples=[rng.randint(-20000, 20000) for _ in range(2 * 48000 * 5)], rate=48000),
        "bits24": dict(samples=[rng.randint(-2**22, 2**22) for _ in range(2 * 44100 * 2)], bits=24),
        "bits8": dict(samples=[rng.randint(-100, 100) for _ in range(2 * 44100 * 2)], bits=8),
        "tiny_4000": dict(samples=[rng.randint(-20000, 20000) for _ in range(4000)]),
        "exact_8192x2": dict(samples=[rng.randint(-20000, 20000) for _ in range(8192 * 2)]),
        "fmt18": dict(samples=[rng.randint(-20000, 20000) for _ in range(2 * 44100 * 3)], fmt_extra=b"\x00\x00"),
        "list_chunk": dict(samples=[rng.randint(-20000, 20000) for _ in range(2 * 44100 * 3)],
                           pre_data_chunks=b"LIST" + struct.pack("<I", 12) + b"INFOISFT\x00\x00\x00\x00"),
        "odd_chunk": dict(samples=[rng.randint(-20000, 20000) for _ in range(2 * 44100 * 3)],
                          pre_data_chunks=b"junk" + struct.pack("<I", 3) + b"abc"),
        "truncated": dict(samples=[rng.randint(-20000, 20000) for _ in range(2 * 44100 * 3)], truncate_to=200001),
    }
    for name, kw in cases.items():
        p = os.path.join(d, name + ".wav")
        if kw is None:
            ff("-f", "lavfi", "-i", "anoisesrc=d=10:c=white:a=0.5:r=44100", "-af", "lowpass=f=16000:p=2,lowpass=f=16000:p=2",
               "-ac", "2", "-c:a", "pcm_s16le", p)
        else:
            write_wav(p, **kw)
        rows.append((name, "synth", "-", "-", sha256(p)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("music_root")
    ap.add_argument("--albums", type=int, default=16)
    ap.add_argument("--clip", type=int, default=90)
    a = ap.parse_args()

    rows = []
    for sub in ("cdda", "lossy"):
        os.makedirs(os.path.join(OUT, sub), exist_ok=True)
    tmp = os.path.join(OUT, "tmp")
    os.makedirs(tmp, exist_ok=True)

    for i, src in enumerate(pick_tracks(a.music_root, a.albums)):
        tid = f"t{i:02d}"
        clip = [] if i < FULL_LENGTH else ["-t", str(a.clip)]
        cd = os.path.join(OUT, "cdda", tid + ".wav")
        ff("-i", src, *clip, "-map", "0:a:0", "-c:a", "pcm_s16le", cd)
        rows.append((tid, "cdda", src, "-", sha256(cd)))
        for name, enc, ext in LOSSY:
            enc_path = os.path.join(tmp, f"{tid}.{ext}")
            out = os.path.join(OUT, "lossy", f"{tid}_{name}.wav")
            ff("-i", cd, *enc, enc_path)
            # Decode back to CD format (resample opus' 48k output back to 44.1k).
            ff("-i", enc_path, "-ar", "44100", "-ac", "2", "-c:a", "pcm_s16le", out)
            os.remove(enc_path)
            rows.append((f"{tid}_{name}", "lossy", src, name, sha256(out)))
        print(f"{tid}: {src}", file=sys.stderr)
    os.rmdir(tmp)

    synth(rows)
    with open(os.path.join(OUT, "manifest.tsv"), "w") as f:
        f.write("id\tkind\tsource\tvariant\tsha256\n")
        for r in rows:
            f.write("\t".join(r) + "\n")


if __name__ == "__main__":
    main()
