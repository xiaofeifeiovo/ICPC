#!/usr/bin/env python3
"""Analyze multi-seed paired evaluation results strictly per v19_improvement_plan.md Sec 5.1-5.2."""
import argparse
import collections
import itertools
import json
import math
from pathlib import Path
import numpy as np

STRATA = ["F1", "sp10", "ssq", "corr", "F2", "F3"]
WEIGHTS = {"F1": 6, "sp10": 2, "ssq": 2, "corr": 1, "F2": 10, "F3": 4}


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


def merge_jsons(paths):
    merged = None
    for p in paths:
        d = json.loads(Path(p).read_text())
        if merged is None:
            merged = dict(
                manifest=d["manifest"],
                weights=d["weights"],
                cases=d["cases"],
                cfgs=d["cfgs"],
                seeds=list(d["seeds"]),
                res=list(d["res"]),
            )
        else:
            assert [c["case"] for c in d["cases"]] == [c["case"] for c in merged["cases"]]
            assert [c[0] for c in d["cfgs"]] == [c[0] for c in merged["cfgs"]]
            merged["seeds"].extend(d["seeds"])
            merged["res"].extend(d["res"])
    return merged


def eval_pair(C, S, rec, base_names, cand_name, boot_seed=20110, tie_eps=0.005):
    by_pos = collections.defaultdict(list)
    by_st = collections.defaultdict(list)
    case_d = {}
    case_seed_d = {}
    case_dec = {}
    exact_ties = 0
    for c in C:
        cn = c["case"]
        N = c["features"]["N"]
        ds = []
        dq = dr = dc = 0.0
        all_et = True
        for s in S:
            rc = rec[cn, s, cand_name]
            b_pts = float(np.mean([rec[cn, s, bn]["pts"] for bn in base_names]))
            d = rc["pts"] - b_pts
            ds.append(d)
            if abs(d) > 1e-10:
                all_et = False
            for bn in base_names:
                dec = log_mean_decomp(rec[cn, s, bn], rc, N)
                dq += dec["dq"] / (len(S) * len(base_names))
                dr += dec["dr"] / (len(S) * len(base_names))
                dc += dec["dc"] / (len(S) * len(base_names))
        if all_et:
            exact_ties += 1
        case_d[cn] = float(np.mean(ds))
        case_seed_d[cn] = ds
        case_dec[cn] = (dq, dr, dc)
        by_pos[c["pos"]].append(cn)
        by_st[c["stratum"]].append(cn)

    positions = sorted(by_pos.keys())
    D = {p: float(np.mean([case_d[cn] for cn in by_pos[p]])) for p in positions}
    delta25 = sum(D.values())
    raw_sum = sum(case_d.values())
    per_seed = [
        sum(float(np.mean([case_seed_d[cn][si] for cn in by_pos[p]])) for p in positions)
        for si in range(len(S))
    ]

    max_p = max(positions, key=lambda p: D[p])
    loo_pos = delta25 - D[max_p]

    pos_ci = None
    pos_se = 0.0
    if len(positions) == 25 and all(len(by_pos[p]) == 4 for p in positions):
        rng = np.random.default_rng(boot_seed)
        pboot = np.zeros(10000, dtype=np.float64)
        for p in positions:
            vals = np.array([case_d[cn] for cn in by_pos[p]], dtype=np.float64)
            pboot += rng.choice(vals, (10000, 4)).mean(axis=1)
        pos_ci = [float(x) for x in np.quantile(pboot, [0.025, 0.975])]
        pos_se = float(pboot.std(ddof=1))

    srng = np.random.default_rng(boot_seed + 1)
    sboot = np.zeros(10000, dtype=np.float64)
    for st in STRATA:
        if st not in by_st: continue
        vals = np.array([case_d[cn] for cn in by_st[st]], dtype=np.float64)
        sboot += WEIGHTS[st] * srng.choice(vals, (10000, len(vals))).mean(axis=1)
    st_ci = [float(x) for x in np.quantile(sboot, [0.025, 0.975])]
    st_se = float(sboot.std(ddof=1))

    dq25 = sum(np.mean([case_dec[cn][0] for cn in by_pos[p]]) for p in positions)
    dr25 = sum(np.mean([case_dec[cn][1] for cn in by_pos[p]]) for p in positions)
    dc25 = sum(np.mean([case_dec[cn][2] for cn in by_pos[p]]) for p in positions)

    wins = sum(v > tie_eps for v in case_d.values())
    ties = sum(abs(v) <= tie_eps for v in case_d.values())
    losses = sum(v < -tie_eps for v in case_d.values())
    worst = min(case_d.items(), key=lambda kv: kv[1])
    best = max(case_d.items(), key=lambda kv: kv[1])
    reg20 = sorted([(k, v) for k, v in case_d.items() if v < -0.20], key=lambda x: x[1])
    st_contrib = {st: WEIGHTS[st] * float(np.mean([case_d[cn] for cn in by_st[st]])) for st in STRATA if st in by_st}
    return dict(
        delta25=delta25, raw_sum=raw_sum, per_seed=per_seed,
        pos_ci=pos_ci, pos_se=pos_se, st_ci=st_ci, st_se=st_se,
        loo_pos=loo_pos, max_p=max_p, max_p_val=D[max_p],
        decomp=(dq25, dr25, dc25), wtl=(wins, ties, losses), exact_ties=exact_ties,
        worst=worst, best=best, reg20=reg20, st_contrib=st_contrib, D=D,
    )


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("jsons", nargs="+")
    ap.add_argument("--dual", action="store_true", help="Compare against (V+VA)/2 as primary")
    ap.add_argument("--base", default="V")
    args = ap.parse_args()

    d = merge_jsons(args.jsons)
    C, S = d["cases"], d["seeds"]
    cfgs = [c[0] for c in d["cfgs"]]
    rec = {(x["case"], x["seed"], x["cfg"]): x for x in d["res"]}
    exp = set(itertools.product([c["case"] for c in C], S, cfgs))
    assert len(rec) == len(d["res"]) == len(exp), f"Incomplete: {len(rec)}/{len(exp)} (raw {len(d['res'])})"

    bad = [x for x in rec.values() if not (x["valid"] and x["scorer_valid"] and x["rc"] == 0 and not x["timed_out"] and x["stderr_len"] == 0)]
    over5 = [x for x in rec.values() if x["wall"] > 5.0]
    print(f"=== AUDIT: {len(rec)}/{len(exp)} runs, seeds={S}, cases={len(C)}, bad={len(bad)}, wall>5.0s={len(over5)} ===")
    for cn in cfgs:
        rs = [x for x in d["res"] if x["cfg"] == cn]
        ws = sorted(x["wall"] for x in rs)
        cs = sorted(x["cpu"] for x in rs)
        rss = max(x.get("maxrss_mb", 0.0) for x in rs)
        print(f"  [{cn:<8s}] n={len(rs):3d} wallMax={ws[-1]:.3f} (p95={ws[int(0.95*(len(ws)-1))]:.3f}) cpuMax={cs[-1]:.3f} rssMax={rss:.1f}MB")

    if args.dual and "V" in cfgs and "VA" in cfgs:
        vv = eval_pair(C, S, rec, ["VA"], "V")
        print(f"\n[V - VA] Delta_25={vv['delta25']:+.4f}  PosCI={vv['pos_ci']}  SE={vv['pos_se']:.4f}  per_seed={[round(x,4) for x in vv['per_seed']]}  W/T/L={vv['wtl']}")
        if abs(vv["delta25"]) > 0.35:
            print("  *** WARNING: |V - VA| > 0.35! ***")

    base_list = ["V", "VA"] if (args.dual and "V" in cfgs and "VA" in cfgs) else [args.base]
    for cn in cfgs:
        if cn in base_list: continue
        st = eval_pair(C, S, rec, base_list, cn)
        pos_str = f"[{st['pos_ci'][0]:+.4f}, {st['pos_ci'][1]:+.4f}] (SE={st['pos_se']:.4f}, z={st['delta25']/st['pos_se']:+.2f})" if st["pos_ci"] else "N/A"
        sc_str = " ".join(f"{k}:{v:+.3f}" for k, v in st["st_contrib"].items())
        print(f"\n>>> [{cn} vs {'+'.join(base_list)}]")
        print(f"    Delta_25 = {st['delta25']:+.4f} | RawSum = {st['raw_sum']:+.4f} | per_seed = {[round(x,4) for x in st['per_seed']]}")
        print(f"    Pos-CI95 = {pos_str} | 6St-CI95 = [{st['st_ci'][0]:+.4f}, {st['st_ci'][1]:+.4f}]")
        print(f"    LOO(-max p{st['max_p']:02d}={st['max_p_val']:+.4f}): {st['loo_pos']:+.4f}")
        print(f"    Decomp25 (q/r/c): {st['decomp'][0]:+.4f} / {st['decomp'][1]:+.4f} / {st['decomp'][2]:+.4f}")
        print(f"    W/T/L(+-0.005)={st['wtl']} exactTies={st['exact_ties']}/{len(C)} | Worst={st['worst'][0]}({st['worst'][1]:+.4f}) | Best={st['best'][0]}({st['best'][1]:+.4f})")
        print(f"    Strata25: {sc_str}")
        if st["reg20"]:
            print(f"    Reg < -0.20 ({len(st['reg20'])}): " + ", ".join(f"{k}({v:+.3f})" for k, v in st["reg20"]))
        if len(base_list) == 2:
            sv = eval_pair(C, S, rec, ["V"], cn)["delta25"]
            sva = eval_pair(C, S, rec, ["VA"], cn)["delta25"]
            print(f"    vs V = {sv:+.4f}, vs VA = {sva:+.4f}")


if __name__ == "__main__":
    main()
