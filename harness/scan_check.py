"""Check aucdtect-scan output against the original's goldens: for every scanned corpus file, verdict,
percent and the eight measurements (formatted as the original's %e) must equal the original's
single-file `-v -m8` run; files the original rejects must be errors.
Usage: aucdtect-scan -q corpus > scan.csv; python3 -I harness/scan_check.py scan.csv
"""
import csv, json, math, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
F = ["hi_boundary_hz", "lo_boundary_hz", "hi_cut_hz", "lo_cut_hz", "peak_boundary_hz",
     "phase_nonlinearity", "smoothness1", "smoothness2"]


def e(v):
    return "nan" if math.isnan(v) else "%e" % v


ok = bad = 0
for r in csv.DictReader(open(sys.argv[1])):
    case = "file__" + os.path.basename(r["path"])[:-4] + "__v-m8"
    g = json.load(open(os.path.join(ROOT, "golden/sarge", case + ".json")))
    out = g["stdout"]
    if "Processing file" not in out or "probability" not in out and "Could not qualify" not in out:
        same = r["status"] != "ok"
    else:
        body = out.split("Processing file")[1]
        vals = [float(v) for v in re.findall(r": (\S+?)(?: Hz)?\n", body)[:8]]
        m = re.search(r"(MPEG|CDDA) with probability (\d+)%|Could not qualify", out)
        gv = m.group(1) or "unknown"
        mine = [e(float(r[k])) for k in F]
        same = (r["status"] == "ok" and gv == r["verdict"] and (m.group(2) or "") == r["percent"]
                and mine == [e(v) for v in vals])
    ok += same
    bad += not same
    if not same:
        print("DIFF", r["path"], r["status"], r["verdict"], r["percent"])
print(f"{ok}/{ok + bad} scan rows match the original's single-file -v -m8 output")
