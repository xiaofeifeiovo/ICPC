#!/usr/bin/env python3
"""Analyze Round 1 H0/H1/H2/H3 results and H3 edge-set overlap."""
import argparse
import collections
import json
import math
from pathlib import Path
import numpy as np


def read_edges(path):
    xs = [int(t) for t in Path(path).read_text().split()]
    return set(zip(xs[:-1], xs[1:]))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--h012", required=True, help="JSON from H0/H1/H2 run (2 seeds)")
    ap.add_argument("--h3", required=True, help="JSON from H3 6-seed run")
    ap.add_argument("--h3-keep", required=True, help="Directory of H3 saved .out files")
    ap.add_argument("--diag-summary", default=None)
    args = ap.parse_args()

    d012 = json.loads(Path(args.h012).read_text())
    d3 = json.loads(Path(args.h3).read_text())
    weights = d012["weights"]
    meta = {c["case"]: c for c in d012["cases"]}
    skipped = set()
    if args.diag_summary and Path(args.diag_summary).exists():
        skipped = set(json.loads(Path(args.diag_summary).read_text()).get("skipped", []))

    # Index H0, H1, H2
    by = collections.defaultdict(lambda: collections.defaultdict(dict))
    for r in d012["res"]:
        by[r["case"]][r["cfg"]][r["seed"]] = r
    h3_by = collections.defaultdict(dict)
    for r in d3["res"]:
        h3_by[r["case"]][r["seed"]] = r

    strata = ["F1", "sp10", "ssq", "corr", "F2", "F3"]
    print("\n=== Round 1 Headroom Summary (dev25, 25 cases) ===")
    print(f"{'Stratum':<7s} {'w':>2s} {'n':>2s} | {'H0(4.35s)':>9s} | {'H1-H0':>8s} {'H2-H0':>8s} {'H3avg-H0':>9s} {'H3max-H0':>9s} | {'H3_ovlp':>7s} {'H1_bsa%':>7s}")
    tot_h0 = tot_h1 = tot_h2 = tot_h3m = tot_h3x = 0.0
    for st in strata:
        cs = [c for c in sorted(by) if meta[c]["stratum"] == st]
        h0s, dh1s, dh2s, dh3ms, dh3xs, ovs = [], [], [], [], [], []
        for c in cs:
            s0 = by[c]["H0"]
            s1 = by[c]["H1"]
            s2 = by[c]["H2"]
            seeds012 = sorted(s0.keys())
            m0 = float(np.mean([s0[sd]["pts"] for sd in seeds012]))
            # For bsa_skip cases, H1 inherits H0 as specified in Section 3
            if c in skipped:
                m1 = m0
            else:
                m1 = float(np.mean([s1[sd]["pts"] for sd in seeds012]))
            m2 = float(np.mean([s2[sd]["pts"] for sd in seeds012]))
            h3_vals = [h3_by[c][sd]["pts"] for sd in sorted(h3_by[c])]
            m3_avg = float(np.mean(h3_vals))
            m3_max = float(np.max(h3_vals))
            h0s.append(m0)
            dh1s.append(m1 - m0)
            dh2s.append(m2 - m0)
            dh3ms.append(m3_avg - m0)
            dh3xs.append(m3_max - m0)

            # Edge overlap among H3 tours (all pairs, and top-2 distinct seeds)
            sd_sorted = sorted(h3_by[c].keys(), key=lambda sd: -h3_by[c][sd]["pts"])
            es = []
            for sd in sd_sorted:
                p = Path(args.h3_keep) / f"{c}.H3.s{sd}.out"
                if p.exists():
                    es.append(read_edges(p))
            if len(es) >= 2:
                # Average shared-edge fraction |E_i & E_j| / |E_i| across top 3 pairs
                pairs = []
                for i in range(min(3, len(es))):
                    for j in range(i + 1, min(3, len(es))):
                        if es[i]:
                            pairs.append(len(es[i] & es[j]) / len(es[i]))
                if pairs:
                    ovs.append(float(np.mean(pairs)))

        w = weights[st]
        tot_h0 += w * float(np.mean(h0s))
        tot_h1 += w * float(np.mean(dh1s))
        tot_h2 += w * float(np.mean(dh2s))
        tot_h3m += w * float(np.mean(dh3ms))
        tot_h3x += w * float(np.mean(dh3xs))
        bsa_pct = 100.0 * sum(c not in skipped for c in cs) / max(1, len(cs))
        print(f"{st:<7s} {w:2d} {len(cs):2d} | {np.mean(h0s):9.3f} | {np.mean(dh1s):+8.4f} {np.mean(dh2s):+8.4f} "
              f"{np.mean(dh3ms):+9.4f} {np.mean(dh3xs):+9.4f} | {np.mean(ovs) if ovs else 0.0:7.3f} {bsa_pct:6.0f}%")

    print("-" * 92)
    print(f"{'TOT_25':<7s} 25 25 | {tot_h0:9.3f} | {tot_h1:+8.4f} {tot_h2:+8.4f} {tot_h3m:+9.4f} {tot_h3x:+9.4f} |")

    print("\n=== Per-Case Top Gains (H1, H2, H3max vs H0) ===")
    print(f"{'case':<36s} {'st':<5s} {'H0':>7s} {'H1-H0':>7s} {'H2-H0':>7s} {'H3x-H0':>7s} {'skip':>4s}")
    for c in sorted(by, key=lambda x: meta[x]["pos"]):
        s0, s1, s2 = by[c]["H0"], by[c]["H1"], by[c]["H2"]
        sds = sorted(s0.keys())
        m0 = np.mean([s0[sd]["pts"] for sd in sds])
        m1 = m0 if c in skipped else np.mean([s1[sd]["pts"] for sd in sds])
        m2 = np.mean([s2[sd]["pts"] for sd in sds])
        m3x = max(h3_by[c][sd]["pts"] for sd in h3_by[c])
        print(f"{c:<36s} {meta[c]['stratum']:<5s} {m0:7.3f} {m1-m0:+7.3f} {m2-m0:+7.3f} {m3x-m0:+7.3f} {'Y' if c in skipped else '':>4s}")


if __name__ == "__main__":
    main()
