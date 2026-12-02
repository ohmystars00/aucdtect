"""Print sample rate / bits / channels / duration for FLAC files listed on stdin (reads STREAMINFO only)."""
import sys
for p in sys.stdin.read().split('\0'):
    if not p: continue
    try:
        with open(p, 'rb') as f:
            h = f.read(42)
        if h[:4] != b'fLaC': continue
        si = int.from_bytes(h[18:26], 'big')
        sr, ch, bps, n = si >> 44, ((si >> 41) & 7) + 1, ((si >> 36) & 31) + 1, si & ((1 << 36) - 1)
        print(f"{sr}\t{bps}\t{ch}\t{n/sr if sr else 0:.0f}\t{p}")
    except OSError:
        pass
