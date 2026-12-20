#!/usr/bin/env python3
"""Benchmark Section 4C DP vs existing LNS on 24 dev snapshots (mid-late bsa65 and final), 1.0s each."""
import argparse
import collections
import concurrent.futures as cf
import json
import subprocess
from pathlib import Path
import numpy as np


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--snap-dir", required=True)
    ap.add_argument("--bin", required=True)
    ap.add_argument("--seed", type=int, default=41)
    ap.add_argument("--budget", type=float, default=1.0)
    ap.add_argument("--workers", type=int, default=2)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()

    mf = json.loads(Path(args.manifest).read_text())
    cases = [c for c in mf["cases"] if c["copy"] == 0]
    snap_dir = Path(args.snap_dir)

    jobs = []
    for tag in ("bsa65", "final"):
        for c in cases:
            sp = snap_dir / f"{c['case']}.s{args.seed}.{tag}.out"
            if sp.exists():
                jobs.append((tag, c, sp))
    print(f"Running 4C snapshot benchmark on {len(jobs)} snapshots (budget={args.budget}s per method)...", flush=True)

    def one(j):
        tag, c, sp = j
        r = subprocess.run([args.bin, c["path"], str(sp), str(args.budget), str(args.seed)],
                           capture_output=True, text=True, timeout=60)
        rows = []
        for line in r.stdout.splitlines():
            line = line.strip()
            if line.startswith("{"):
                d = json.loads(line)
                d["case"] = c["case"]
                d["stratum"] = c["stratum"]
                d["pos"] = c["pos"]
                d["tag"] = tag
                rows.append(d)
        return rows

    all_rows = []
    with cf.ThreadPoolExecutor(max_workers=args.workers) as ex:
        for rows in ex.map(one, jobs):
            all_rows.extend(rows)

    Path(args.out).write_text(json.dumps(all_rows, indent=2))

    for tag in ("bsa65", "final"):
        sub = [r for r in all_rows if r["tag"] == tag]
        by_m = collections.defaultdict(list)
        by_c = collections.defaultdict(dict)
        for r in sub:
            by_m[r["method"]].append(r)
            by_c[r["case"]][r["method"]] = r
        print(f"\n=== 4C Snapshot Benchmark [{tag}] (n={len(by_c)} cases, {args.budget}s each) ===")
        print(f"{'method':<12s} | {'cases>0':>7s} {'tot_imps':>8s} {'sum_gain':>10s} {'mean_gain':>10s} {'max_gain':>9s} {'avg_calls':>10s} | {'beat_old':>8s}")
        for m in ("old_lns", "dp4c_rand6", "dp4c_guid6", "dp4c_guid8"):
            rs = by_m[m]
            if not rs: continue
            c_pos = sum(r["gain"] > 1e-6 for r in rs)
            t_imp = sum(r["imps"] for r in rs)
            s_g = sum(r["gain"] for r in rs)
            m_g = np.mean([r["gain"] for r in rs])
            mx_g = max(r["gain"] for r in rs)
            a_c = np.mean([r["calls"] for r in rs])
            beat = sum(1 for c in by_c if m in by_c[c] and "old_lns" in by_c[c] and by_c[c][m]["gain"] > by_c[c]["old_lns"]["gain"] + 1e-6)
            print(f"{m:<12s} | {c_pos:7d} {t_imp:8d} {s_g:+10.4f} {m_g:+10.5f} {mx_g:+9.4f} {a_c:10.1f} | {beat:8d}")


if __name__ == "__main__":
    main()
