"""Check how FLAC files as found in libraries are read (rust/src/wav.rs): copies of testdata/bright.flac
are made with an ID3v2 tag in front, with an ID3v1 tag and junk after the last frame, cut short in
the middle of a frame, and with a flipped bit in a frame.

The first two must give exactly the output recorded from the original for bright.flac; the cut
copy must be analysed and carry the "cut short" note; the damaged copy must fail with the damage
named. Standard library only. Usage: python3 harness/flac_tolerance_check.py <aucdtect binary>
"""
import json, os, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def id3v2(payload):
    size = len(payload)
    syncsafe = bytes((size >> s) & 0x7f for s in (21, 14, 7, 0))
    return b"ID3\x04\x00\x00" + syncsafe + payload


def main():
    binary = os.path.abspath(sys.argv[1])
    src = open(os.path.join(ROOT, "testdata", "bright.flac"), "rb").read()
    golden = next(c for c in json.load(open(os.path.join(ROOT, "testdata", "expected.json")))
                  if c["case"] == "bright__-v-m0")
    frame = src.index(b"\xff\xf8", len(src) // 2)  # a frame sync code past the middle
    copies = {
        "id3_front": id3v2(b"TIT2\x00\x00\x00\x06\x00\x00\x03title" + b"\x00" * 300) + src,
        "junk_after": src + b"\xff\xf8junk" * 40 + b"TAG" + b"\x00" * 125,
        "cut_short": src[: frame + 300],
        "damaged": src[:frame + 200] + bytes([src[frame + 200] ^ 0x10]) + src[frame + 201:],
    }
    fails = []
    with tempfile.TemporaryDirectory() as d:
        for name, data in copies.items():
            path = os.path.join(d, name + ".flac")
            open(path, "wb").write(data)
            p = subprocess.run([binary, "-v", "-m0", name + ".flac"], capture_output=True, text=True, cwd=d)
            out = p.stdout.replace(f"[{name}.flac]", "[bright.flac]")
            if name in ("id3_front", "junk_after"):
                ok = p.returncode == golden["rc"] and out == golden["stdout"]
            elif name == "cut_short":
                ok = (p.returncode == 0 and "This track looks like" in out
                      and "Note: the FLAC file is cut short; analysed the " in out)
            else:
                ok = p.returncode == 1 and "error: damaged FLAC stream (frame CRC mismatch, " in out
            print(("ok  " if ok else "FAIL"), name)
            if not ok:
                fails.append(name)
                print(out)
    print(f"{len(copies) - len(fails)}/{len(copies)} FLAC tolerance cases pass")
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
