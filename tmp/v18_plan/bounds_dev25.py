#!/usr/bin/env python3
"""Compute assignment-relaxation upper bounds on dev25 and compare against H0/H1/H2/H3."""
import argparse
import json
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "v15" / "helium"))
import compute_bounds as cb


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--copy", type=int, default=0)
    ap.add_argument("--h012", default=None)
    ap.add_argument("--h3", default=None)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()

    mf = json.loads(Path(args.manifest).read_text())
    cases = [c for c in mf["cases"] if c["copy"] == args.copy]

    h012_map = {}
    if args.h012 and Path(args.h012).exists():
        d = json.loads(Path(args.h012).read_text())
        for r in d["res"]:
            h012_map.setdefault(r["case"], {}).setdefault(r["cfg"], []).append(r["pts"])
    h3_map = {}
    if args.h3 and Path(args.h3).exists():
        d = json.loads(Path(args.h3).read_text())
        for r in d["res"]:
            h3_map.setdefault(r["case"], []).append(r["pts"])

    rows = []
    t0 = time.time()
    print(f"{'case':<34s} {'st':<5s} {'N':>3s} {'Cs/B':>5s} {'Clb/B':>5s} | {'H0':>6s} {'H1':>6s} {'H3x':>6s} | {'UB_sm':>6s} {'UB_ca':>6s} {'gap_ca':>6s}")
    for c in sorted(cases, key=lambda x: x["pos"]):
        r = cb.analyze_case(Path(c["path"]))
        r["stratum"] = c["stratum"]
        r["pos"] = c["pos"]
        h0 = sum(h012_map.get(c["case"], {}).get("H0", [0])) / max(1, len(h012_map.get(c["case"], {}).get("H0", [])))
        h1 = sum(h012_map.get(c["case"], {}).get("H1", [0])) / max(1, len(h012_map.get(c["case"], {}).get("H1", [])))
        h3x = max(h3_map.get(c["case"], [0]))
        r["H0"] = round(h0, 4)
        r["H1"] = round(h1, 4)
        r["H3max"] = round(h3x, 4)
        r["gap_ca_vs_H0"] = round(r["ub_joint_ca"] - h0, 4)
        rows.append(r)
        print(f"{c['case']:<34s} {c['stratum']:<5s} {r['N']:3d} {r['Cs_B']:5.3f} {r['C_lb_B']:5.3f} | "
              f"{h0:6.2f} {h1:6.2f} {h3x:6.2f} | {r['ub_joint_smith']:6.2f} {r['ub_joint_ca']:6.2f} {r['ub_joint_ca']-h0:+6.2f}")
    Path(args.out).write_text(json.dumps(rows, indent=2))
    print(f"Done {len(rows)} cases in {time.time()-t0:.1f}s -> {args.out}")


if __name__ == "__main__":
    main()
