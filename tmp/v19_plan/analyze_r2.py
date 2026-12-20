#!/usr/bin/env python3
"""Round 2 analysis & gate evaluation scripts for v18 -> v19 (Tracks E, F, G, Selection, Seal)."""
import argparse
import collections
import itertools
import json
import math
import sys
from pathlib import Path
import numpy as np


def log_mean_decomp(r0, r1, N):
    p0 = r0["pts"] if r0["valid"] else 0.0
    p1 = r1["pts"] if r1["valid"] else 0.0
    dp = p1 - p0
    if p0 <= 0.0 or p1 <= 0.0 or not r0["valid"] or not r1["valid"]:
        return dict(dq=0.0, dr=0.0, dc=0.0, dz=dp, dp=dp)
    L = p0 if abs(p1 - p0) < 1e-12 else (p1 - p0) / math.log(p1 / p0)
    q0, q1 = r0["q"], r1["q"]
    E0, E1 = (N - 1) * r0["r"], (N - 1) * r1["r"]
    c0, c1 = r0["cb"], r1["cb"]
    dq = L * math.log(q1 / q0) if (q0 > 0 and q1 > 0) else 0.0
    dr = L * (-0.002 * (E1 - E0))
    dc = L * (-(c1 - c0))
    return dict(dq=dq, dr=dr, dc=dc, dz=0.0, dp=dp)


def audit_health(d, expected_cfgs=None):
    C, S = d["cases"], d["seeds"]
    cfgs = expected_cfgs or [c[0] for c in d["cfgs"]]
    r = {(x["case"], x["seed"], x["cfg"]): x for x in d["res"]}
    exp_keys = set(itertools.product([c["case"] for c in C], S, cfgs))
    assert set(r) == exp_keys, f"Key mismatch: got {len(r)}, expected {len(exp_keys)}"
    assert len(r) == len(d["res"]), f"Duplicate records: {len(d['res'])} vs {len(r)}"
    bad = [x for x in r.values() if not (x["valid"] and x["scorer_valid"] and x["rc"] == 0 and not x["timed_out"] and not x["stderr_len"])]
    print(f"Audit: {len(r)}/{len(exp_keys)} complete, bad={len(bad)}")
    if bad:
        for b in bad[:5]:
            print("  BAD:", b)
    over5 = [x for x in r.values() if x["wall"] > 5.0]
    print(f"  wall > 5.0s: {len(over5)} runs")
    for x in over5[:10]:
        print(f"    {x['case']} s={x['seed']} cfg={x['cfg']} wall={x['wall']:.3f} cpu={x['cpu']:.3f} rss={x.get('maxrss_mb',0):.1f}MB")
    for cn in cfgs:
        rs = [x for x in d["res"] if x["cfg"] == cn]
        ws = sorted(x["wall"] for x in rs)
        cs = sorted(x["cpu"] for x in rs)
        rss = max(x.get("maxrss_mb", 0.0) for x in rs)
        print(f"  [{cn:<10s}] n={len(rs):3d} wallMax={ws[-1]:.3f} (p95={ws[int(0.95*(len(ws)-1))]:.3f}) cpuMax={cs[-1]:.3f} rssMax={rss:.1f}MB")
    return r


def eval_pair_stats(C, S, W, r, base_names, cand_name, boot_seed=19210, tie_eps=0.005):
    """Compare cand_name against mean of base_names (1 or 2 bases) within each (case, seed)."""
    I = {f: np.flatnonzero([c["stratum"] == f for c in C]) for f in W if any(c["stratum"] == f for c in C)}
    z = np.zeros((len(C), len(S)), dtype=np.float64)
    decs = np.zeros((len(C), 3), dtype=np.float64)  # dq, dr, dc
    for ci, c in enumerate(C):
        cn = c["case"]
        N = c["features"]["N"]
        d_q = d_r = d_c = 0.0
        for si, s in enumerate(S):
            rc = r[cn, s, cand_name]
            b_pts = np.mean([r[cn, s, bn]["pts"] for bn in base_names])
            z[ci, si] = rc["pts"] - b_pts
            for bn in base_names:
                dec = log_mean_decomp(r[cn, s, bn], rc, N)
                d_q += dec["dq"] / (len(S) * len(base_names))
                d_r += dec["dr"] / (len(S) * len(base_names))
                d_c += dec["dc"] / (len(S) * len(base_names))
        decs[ci] = [d_q, d_r, d_c]

    y = z.mean(axis=1)
    def total(v):
        return sum(W[f] * v[idx].mean(axis=0) for f, idx in I.items())

    delta = float(total(y))
    per_seed = [float(x) for x in total(z)]
    rng = np.random.default_rng(boot_seed)
    boot = sum(W[f] * rng.choice(y[idx], (10000, len(idx))).mean(1) for f, idx in I.items())
    se = float(boot.std(ddof=1))
    ci = [float(x) for x in np.quantile(boot, [0.025, 0.975])]

    # Leave-one-out removing max weighted contributor
    j = max(range(len(C)), key=lambda k: y[k] * W[C[k]["stratum"]] / len(I[C[k]["stratum"]]))
    loo = float(sum(W[f] * y[idx[idx != j]].mean() for f, idx in I.items()))

    w_dec = [float(sum(W[f] * decs[idx, k].mean() for f, idx in I.items())) for k in range(3)]
    strata_contrib = {f: float(W[f] * y[idx].mean()) for f, idx in I.items()}
    strata_mean = {f: float(y[idx].mean()) for f, idx in I.items()}
    wins = int(np.sum(y > tie_eps))
    ties = int(np.sum(np.abs(y) <= tie_eps))
    losses = int(np.sum(y < -tie_eps))
    worst_i = int(np.argmin(y))
    reg20 = [(C[i]["case"], float(y[i])) for i in range(len(C)) if y[i] < -0.20]

    # Position-level bootstrap if 25 positions x 4 copies
    pos_groups = collections.defaultdict(list)
    for idx_c, c in enumerate(C):
        pos_groups[c["pos"]].append(idx_c)
    pos_ci = None
    if len(pos_groups) == 25 and all(len(v) == 4 for v in pos_groups.values()):
        prng = np.random.default_rng(boot_seed + 1)
        pboot = np.zeros(10000, dtype=np.float64)
        for p, idxs in pos_groups.items():
            vals = y[idxs]
            pboot += prng.choice(vals, (10000, len(vals))).mean(1)
        pos_ci = [float(x) for x in np.quantile(pboot, [0.025, 0.975])]

    return dict(
        delta=delta, se=se, ci=ci, pos_ci=pos_ci, per_seed=per_seed,
        loo=loo, max_case=C[j]["case"], max_contrib=float(y[j] * W[C[j]["stratum"]] / len(I[C[j]["stratum"]])),
        decomp=dict(dq=w_dec[0], dr=w_dec[1], dc=w_dec[2]),
        strata_contrib=strata_contrib, strata_mean=strata_mean,
        wtl=(wins, ties, losses),
        worst=(C[worst_i]["case"], float(y[worst_i])),
        reg20=reg20,
    )


def analyze_e(path):
    d = json.loads(Path(path).read_text())
    C, S, W = d["cases"], d["seeds"], d["weights"]
    names = ["V", "VA", "E0", "E1", "E2"]
    print(f"\n================ TRACK E DUAL-BASELINE ANALYSIS ({path}) ================")
    r = audit_health(d, names)

    # Exact Section 3.3 script verification
    vv = eval_pair_stats(C, S, W, r, ["VA"], "V", boot_seed=19210)
    print(f"\n[V - VA]  delta={vv['delta']:+.4f}  SE={vv['se']:.4f}  95%CI=[{vv['ci'][0]:+.4f}, {vv['ci'][1]:+.4f}]  "
          f"per_seed={[round(x,4) for x in vv['per_seed']]}  W/T/L={vv['wtl']}")
    if abs(vv["delta"]) > 0.35:
        print("  *** WARNING: |V - VA| > 0.35! Mandatory recheck required per Section 3.3! ***")

    print("\n--- Primary Dual-Baseline Comparisons: X vs (V + VA) / 2 ---")
    dual = {}
    for x in ("E0", "E1", "E2"):
        st = eval_pair_stats(C, S, W, r, ["V", "VA"], x, boot_seed=19210)
        dual[x] = st
        sv = eval_pair_stats(C, S, W, r, ["V"], x, boot_seed=19210)["delta"]
        sva = eval_pair_stats(C, S, W, r, ["VA"], x, boot_seed=19210)["delta"]
        sc_str = ", ".join(f"{k}:{v:+.3f}" for k, v in st["strata_contrib"].items())
        print(f"  [{x}] delta={st['delta']:+.4f}  SE={st['se']:.4f}  z={st['delta']/st['se']:+.2f}  "
              f"CI=[{st['ci'][0]:+.4f}, {st['ci'][1]:+.4f}]  LOO(-{st['max_case']}): {st['loo']:+.4f}")
        print(f"       vs V={sv:+.4f}, vs VA={sva:+.4f}, per_seed={[round(v,4) for v in st['per_seed']]}, W/T/L={st['wtl']}, worst={st['worst'][0]}({st['worst'][1]:+.4f})")
        print(f"       decomp(q/r/c): {st['decomp']['dq']:+.3f} / {st['decomp']['dr']:+.3f} / {st['decomp']['dc']:+.3f} | strata: {sc_str}")
        if st["reg20"]:
            print(f"       reg < -0.20: {st['reg20']}")

    print("\n--- Internal Contrasts ---")
    for a, b in [("E2", "E0"), ("E1", "E0"), ("E2", "E1")]:
        st = eval_pair_stats(C, S, W, r, [b], a, boot_seed=19210)
        print(f"  [{a} - {b}] delta={st['delta']:+.4f}  SE={st['se']:.4f}  CI=[{st['ci'][0]:+.4f}, {st['ci'][1]:+.4f}]  "
              f"per_seed={[round(v,4) for v in st['per_seed']]}  LOO={st['loo']:+.4f}  W/T/L={st['wtl']}")

    # Gate decision per Section 3.3
    print("\n--- Section 3.3 Gate Check ---")
    direct = []
    recheck_cands = []
    for x in ("E1", "E2"):
        st = dual[x]
        sv = eval_pair_stats(C, S, W, r, ["V"], x, boot_seed=19210)["delta"]
        sva = eval_pair_stats(C, S, W, r, ["VA"], x, boot_seed=19210)["delta"]
        vs_e0 = eval_pair_stats(C, S, W, r, ["E0"], x, boot_seed=19210)["delta"]
        ok_direct = (
            st["delta"] >= 0.35
            and st["delta"] > st["se"]
            and sv > 0 and sva > 0
            and st["loo"] > 0
            and vs_e0 > 0
        )
        ok_recheck = (
            st["delta"] >= 0.15
            and st["loo"] > 0
            and all(v > 0 for v in st["per_seed"])
        )
        print(f"  {x}: direct={ok_direct} (delta={st['delta']:+.4f}, SE={st['se']:.4f}, vsV={sv:+.4f}, vsVA={sva:+.4f}, LOO={st['loo']:+.4f}, vsE0={vs_e0:+.4f}) | recheck={ok_recheck}")
        if ok_direct:
            direct.append(x)
        if ok_recheck:
            recheck_cands.append(x)
    if abs(vv["delta"]) > 0.35:
        print("  DECISION: |V - VA| > 0.35 -> investigate load/anomalies; any candidate must pass recheck.")
    elif direct:
        if len(direct) == 2 and (dual["E2"]["delta"] - dual["E1"]["delta"]) < 0.10:
            print("  DECISION: DIRECT ADVANCE -> E1 (both passed, E2 - E1 < 0.10)")
        else:
            best = max(direct, key=lambda k: dual[k]["delta"])
            print(f"  DECISION: DIRECT ADVANCE -> {best}")
    elif recheck_cands:
        best = max(recheck_cands, key=lambda k: dual[k]["delta"])
        print(f"  DECISION: SINGLE RECHECK -> {best} on cal 1923 (seeds 123, 124)")
    else:
        print("  DECISION: STOP TRACK E")


def analyze_f_sparse(path):
    d = json.loads(Path(path).read_text())
    C, S = d["cases"], d["seeds"]
    names = [c[0] for c in d["cfgs"]]
    print(f"\n================ TRACK F SPARSE SUBSET ANALYSIS ({path}) ================")
    r = audit_health(d, names)
    W_sp = {"sp10": 2, "ssq": 2}
    for cand, base in [("F_long", "V"), ("F_cut", "V"), ("F_long", "F_cut")]:
        if cand not in names or base not in names:
            continue
        st = eval_pair_stats(C, S, W_sp, r, [base], cand, boot_seed=19210)
        # Position-removal check: keep remaining positions' own averages without reweighting
        pos_means = collections.defaultdict(list)
        for c in C:
            vals = [r[c["case"], s, cand]["pts"] - r[c["case"], s, base]["pts"] for s in S]
            pos_means[c["pos"]].append(float(np.mean(vals)))
        pos_avg = {p: float(np.mean(vs)) for p, vs in sorted(pos_means.items())}
        tot_pos = sum(pos_avg.values())
        lpo = {p: tot_pos - v for p, v in pos_avg.items()}
        print(f"  [{cand} - {base}] 2*sp10+2*ssq = {st['delta']:+.4f} (SE={st['se']:.4f}, CI=[{st['ci'][0]:+.4f}, {st['ci'][1]:+.4f}])")
        print(f"       per_seed={[round(x,4) for x in st['per_seed']]}  W/T/L={st['wtl']}  worst={st['worst'][0]}({st['worst'][1]:+.4f})")
        print(f"       decomp(q/r/c): {st['decomp']['dq']:+.3f} / {st['decomp']['dr']:+.3f} / {st['decomp']['dc']:+.3f}")
        print(f"       per-pos mean: { {p: round(v,4) for p,v in pos_avg.items()} }")
        print(f"       drop-1-pos sum (no reweight): { {p: round(v,4) for p,v in lpo.items()} }  all_pos={all(v > 0 for v in lpo.values())}")


def analyze_generic(path, base="V"):
    d = json.loads(Path(path).read_text())
    C, S, W = d["cases"], d["seeds"], d["weights"]
    names = [c[0] for c in d["cfgs"]]
    print(f"\n================ PAIRED ANALYSIS ({path}, base={base}) ================")
    r = audit_health(d, names)
    for x in names:
        if x == base:
            continue
        st = eval_pair_stats(C, S, W, r, [base], x, boot_seed=19210)
        sc_str = ", ".join(f"{k}:{v:+.3f}" for k, v in st["strata_contrib"].items())
        pos_str = f" posCI=[{st['pos_ci'][0]:+.4f}, {st['pos_ci'][1]:+.4f}]" if st["pos_ci"] else ""
        print(f"  [{x} - {base}] delta={st['delta']:+.4f}  SE={st['se']:.4f}  z={st['delta']/st['se']:+.2f}  "
              f"CI=[{st['ci'][0]:+.4f}, {st['ci'][1]:+.4f}]{pos_str}  LOO(-{st['max_case']}): {st['loo']:+.4f}")
        print(f"       per_seed={[round(v,4) for v in st['per_seed']]}  W/T/L={st['wtl']}  worst={st['worst'][0]}({st['worst'][1]:+.4f})")
        print(f"       decomp(q/r/c): {st['decomp']['dq']:+.3f} / {st['decomp']['dr']:+.3f} / {st['decomp']['dc']:+.3f} | strata: {sc_str}")
        if st["reg20"]:
            print(f"       reg < -0.20: {st['reg20']}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["e", "f_sparse", "pair"])
    ap.add_argument("json_path")
    ap.add_argument("--base", default="V")
    args = ap.parse_args()
    if args.mode == "e":
        analyze_e(args.json_path)
    elif args.mode == "f_sparse":
        analyze_f_sparse(args.json_path)
    else:
        analyze_generic(args.json_path, base=args.base)


if __name__ == "__main__":
    main()
