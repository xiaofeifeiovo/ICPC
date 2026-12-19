#!/usr/bin/env python3
"""Analyze headroom sweep results, verify upper bounds, and decompose top gaps."""
import json
import math
from pathlib import Path

import numpy as np

ROOT = Path("/home/feifeishomeserver/ICPC")
WORK = ROOT / "tmp/v14/gemini_headroom"
POOL = WORK / "pool"


def load_inst(path: Path):
    tok = path.read_text().split()
    p = 0
    N = int(tok[p]); L0 = int(tok[p + 1]); B = int(tok[p + 2]); p += 3
    Q = np.zeros(N, dtype=np.float64)
    O = np.zeros(N, dtype=np.int64)
    Pin = np.zeros(N, dtype=np.int64)
    Pout = np.zeros(N, dtype=np.int64)
    for i in range(N):
        Q[i] = float(tok[p]); O[i] = int(tok[p + 1])
        Pin[i] = int(tok[p + 2]); Pout[i] = int(tok[p + 3])
        p += 4
    S = np.array(tok[p:p + N * N], dtype=np.float64).reshape(N, N); p += N * N
    R = np.array(tok[p:p + N * N], dtype=np.float64).reshape(N, N); p += N * N
    M = int(tok[p]); p += 1
    edges = [(int(tok[p + 2 * i]) - 1, int(tok[p + 2 * i + 1]) - 1) for i in range(M)]
    p += 2 * M
    lr = [(int(tok[p + 2 * i]), int(tok[p + 2 * i + 1])) for i in range(N)]
    return dict(N=N, L0=L0, B=B, Q=Q, O=O, Pin=Pin, Pout=Pout, S=S, R=R, edges=edges, lr=lr)


def eval_sol(inst, out_path: Path):
    N = inst["N"]
    pi = [int(x) - 1 for x in out_path.read_text().split()]
    assert len(pi) == N
    ctx = inst["L0"]
    cost = 0
    G = 0.0
    E = 0.0
    eS, eR = [], []
    for k in range(N):
        u = pi[k]
        cost += int(inst["Pin"][u]) * ctx + int(inst["Pout"][u]) * int(inst["O"][u])
        ctx += int(inst["O"][u])
        if k + 1 < N:
            v = pi[k + 1]
            s = float(inst["S"][u, v])
            r = float(inst["R"][u, v])
            G += s
            E += r
            eS.append(s)
            eR.append(r)
    qsum = float(inst["Q"].sum())
    U = qsum + 100.0 * (N - 1)
    qual = 1.0 if U == 0 else (qsum + G) / U
    cb = cost / inst["B"]
    pts = 100.0 * qual * math.exp(-cb) * math.exp(-0.002 * E)

    # Smith rank deviation
    import functools
    ordr = sorted(
        range(N),
        key=functools.cmp_to_key(
            lambda a, b: -1 if int(inst["O"][a]) * int(inst["Pin"][b]) < int(inst["O"][b]) * int(inst["Pin"][a])
            else (1 if int(inst["O"][a]) * int(inst["Pin"][b]) > int(inst["O"][b]) * int(inst["Pin"][a]) else 0)
        ),
    )
    srank = np.empty(N, dtype=int)
    for idx, u in enumerate(ordr):
        srank[u] = idx
    pos = np.empty(N, dtype=int)
    for idx, u in enumerate(pi):
        pos[u] = idx
    smith_dev = float(np.mean(np.abs(pos - srank)) / N)

    # Count window-tight nodes (at boundary)
    at_bound = sum(1 for u in range(N) if (pos[u] + 1 == inst["lr"][u][0]) or (pos[u] + 1 == inst["lr"][u][1]))
    # Distribution of edge S and R
    arrS = np.array(eS) if eS else np.zeros(0)
    arrR = np.array(eR) if eR else np.zeros(0)
    return dict(
        pi=pi,
        pts=pts,
        qual=qual,
        G=G,
        E=E,
        cost=cost,
        cb=cb,
        slack_pct=100.0 * (inst["B"] - cost) / inst["B"],
        log_q=math.log(max(1e-15, qual)),
        neg_cb=-cb,
        neg_e=-0.002 * E,
        smith_dev=smith_dev,
        at_bound=at_bound,
        s_mean=float(arrS.mean()) if len(arrS) else 0.0,
        s_p10=float(np.percentile(arrS, 10)) if len(arrS) else 0.0,
        s_hi70=int((arrS >= 70.0).sum()),
        r_hi05=int((arrR >= 0.5).sum()),
    )


def main():
    manifest = json.loads((WORK / "pool_manifest.json").read_text())
    bounds = json.loads((WORK / "bounds.json").read_text())
    sweep = json.loads((WORK / "sweep_results.json").read_text())

    rows = []
    ub_violations = []
    for name in sorted(sweep):
        s = sweep[name]
        b = bounds[name]
        m = manifest[name]
        v30_valid = [x["points"] for x in s["v13_30s_runs"] if x["valid"]]
        n30_valid = [x["points"] for x in s["neon2_30s_runs"] if x["valid"]]
        v30_best = max(v30_valid) if v30_valid else 0.0
        n30_pts = n30_valid[0] if n30_valid else 0.0
        v4_runs = [x["points"] for x in s["v13_435_runs"] if x["valid"]]
        v4_spread = (max(v4_runs) - min(v4_runs)) if len(v4_runs) >= 2 else 0.0
        v30_spread = (max(v30_valid) - min(v30_valid)) if len(v30_valid) >= 2 else 0.0
        if s["ref_pts"] > b["ub_joint"] + 1e-4:
            ub_violations.append((name, s["ref_pts"], b["ub_joint"]))
        rows.append(dict(
            inst=name,
            source=m["source"],
            family=m["family"],
            N=b["N"], M=b["M"], pinned=b["pinned"], wmean=b["wmean"],
            cs_b=b["cs_b"], t=b["t"], sym_ratio=b["sym_ratio"],
            q0=b["q0"], qub_feas=b["qub_feas"], ap_E_min=b["ap_E_min"],
            ub_joint=b["ub_joint"], ub_sep=b["ub_sep"],
            v4_mean=s["v13_435_mean"], v4_max=s["v13_435_max"], v4_spread=v4_spread,
            v30_best=v30_best, v30_spread=v30_spread, n30_pts=n30_pts,
            ref_pts=s["ref_pts"], ref_src=s["ref_src"], ref_out=s["ref_out"],
            gap=s["gap_ref_minus_v4mean"],
            gap_v30_minus_v4=v30_best - s["v13_435_mean"],
            gap_n30_minus_v4=n30_pts - s["v13_435_mean"],
            gap_ub_minus_ref=b["ub_joint"] - s["ref_pts"],
            gap_ub_minus_v4=b["ub_joint"] - s["v13_435_mean"],
            v4_outs=[x["out_file"] for x in s["v13_435_runs"]],
            v30_outs=[x["out_file"] for x in s["v13_30s_runs"]],
            n30_outs=[x["out_file"] for x in s["neon2_30s_runs"]],
            v4_cb=np.mean([x["cost"] / x["budget"] for x in s["v13_435_runs"] if x["cost"] is not None]),
            ref_cb=None,
        ))

    rows.sort(key=lambda r: r["gap"], reverse=True)
    print(f"Total instances: {len(rows)}, UB violations: {len(ub_violations)}")
    for v in ub_violations:
        print("  UB VIOLATION:", v)

    print("\n=== RANKED BY GAP (ref - v13_435_mean) ===")
    print(f"{'Rank':>4} {'Instance':42} {'Src':7} {'N':>3} {'M':>4} {'Pin':>3} {'cs/B':>5} {'t':>6} {'v13_4':>8} {'v13_30':>8} {'neon30':>8} {'Ref':>8} {'RefSrc':12} {'Gap':>7} {'UB':>7}")
    for i, r in enumerate(rows, 1):
        t_str = f"{r['t']:.3f}" if r["t"] < 99 else "inf"
        print(
            f"{i:4d} {r['inst'][:42]:42} {r['source']:7} {r['N']:3d} {r['M']:4d} {r['pinned']:3d} "
            f"{r['cs_b']:5.3f} {t_str:>6} {r['v4_mean']:8.4f} {r['v30_best']:8.4f} {r['n30_pts']:8.4f} "
            f"{r['ref_pts']:8.4f} {r['ref_src']:12} {r['gap']:+7.4f} {r['ub_joint']:7.2f}"
        )

    # Source summary
    print("\n=== SUMMARY BY SOURCE ===")
    for src in ("bench", "rgen", "mkfresh", "ALL"):
        sub = rows if src == "ALL" else [r for r in rows if r["source"] == src]
        tot_v4 = sum(r["v4_mean"] for r in sub)
        tot_v30 = sum(r["v30_best"] for r in sub)
        tot_n30 = sum(r["n30_pts"] for r in sub)
        tot_ref = sum(r["ref_pts"] for r in sub)
        tot_gap = sum(r["gap"] for r in sub)
        n_n30_win = sum(1 for r in sub if r["ref_src"].startswith("neon2"))
        n_gap_01 = sum(1 for r in sub if r["gap"] >= 0.1)
        print(
            f"  {src:8s} n={len(sub):2d} v13_4={tot_v4:8.3f} v13_30={tot_v30:8.3f} "
            f"neon30={tot_n30:8.3f} ref={tot_ref:8.3f} sum_gap={tot_gap:+6.3f} "
            f"mean_gap={tot_gap/len(sub):+.4f} neon_wins={n_n30_win} gap>=0.1={n_gap_01}"
        )

    # Also rank by UB - ref to see where ALL solvers might be missing something!
    print("\n=== TOP 10 BY (UB_joint - ref_pts) ===")
    for r in sorted(rows, key=lambda x: x["gap_ub_minus_ref"], reverse=True)[:10]:
        print(
            f"  {r['inst'][:45]:45} N={r['N']:3d} cs/B={r['cs_b']:.3f} v4_C/B={r['v4_cb']:.3f} "
            f"ref={r['ref_pts']:.3f} UB={r['ub_joint']:.3f} UB-ref={r['gap_ub_minus_ref']:.3f} "
            f"q0={r['q0']:.3f} qub={r['qub_feas']:.3f} eMin={r['ap_E_min']:.1f}"
        )

    # Detailed decomposition of top 10 by gap + any neon wins
    decomps = []
    seen = set()
    target_rows = rows[:12] + [r for r in rows if r["ref_src"].startswith("neon2") and r["gap"] > 0.02]
    print("\n=== DECOMPOSITION OF TOP GAPS ===")
    for r in target_rows:
        if r["inst"] in seen:
            continue
        seen.add(r["inst"])
        inst = load_inst(POOL / f"{r['inst']}.in")
        ev_ref = eval_sol(inst, WORK / r["ref_out"])
        ev_v4s = [eval_sol(inst, WORK / o) for o in r["v4_outs"]]
        # Pick representative v4 (closest to mean, and also report both)
        ev_v4 = ev_v4s[0]
        if len(ev_v4s) > 1 and abs(ev_v4s[1]["pts"] - r["v4_mean"]) < abs(ev_v4s[0]["pts"] - r["v4_mean"]):
            ev_v4 = ev_v4s[1]
        ref_edges = set(zip(ev_ref["pi"][:-1], ev_ref["pi"][1:]))
        v4_edges = set(zip(ev_v4["pi"][:-1], ev_v4["pi"][1:]))
        shared = len(ref_edges & v4_edges) / max(1, len(ref_edges))
        # Also compare v4 seed 1 vs seed 2 self-similarity!
        self_shared = None
        if len(ev_v4s) >= 2:
            e0 = set(zip(ev_v4s[0]["pi"][:-1], ev_v4s[0]["pi"][1:]))
            e1 = set(zip(ev_v4s[1]["pi"][:-1], ev_v4s[1]["pi"][1:]))
            self_shared = len(e0 & e1) / max(1, len(e0))

        # Check anchor segment stats if pinned > 0
        v30_ev = None
        if r["v30_outs"]:
            cands = [eval_sol(inst, WORK / o) for o in r["v30_outs"]]
            v30_ev = max(cands, key=lambda x: x["pts"])
        n30_ev = eval_sol(inst, WORK / r["n30_outs"][0]) if r["n30_outs"] else None

        # Mean deltas vs v4 mean
        d_log_q = ev_ref["log_q"] - ev_v4["log_q"]
        d_neg_cb = ev_ref["neg_cb"] - ev_v4["neg_cb"]
        d_neg_e = ev_ref["neg_e"] - ev_v4["neg_e"]
        print(
            f"\n[{r['inst']}] N={r['N']} M={r['M']} pin={r['pinned']} wmean={r['wmean']:.3f} "
            f"cs/B={r['cs_b']:.3f} t={r['t']:.3f} sym={r['sym_ratio']:.3f} q0={r['q0']:.3f}"
        )
        print(
            f"  v4_s1={ev_v4s[0]['pts']:.4f} v4_s2={ev_v4s[1]['pts']:.4f} mean={r['v4_mean']:.4f} "
            f"| v30={r['v30_best']:.4f} neon={r['n30_pts']:.4f} | ref={r['ref_pts']:.4f} ({r['ref_src']}) gap={r['gap']:+.4f}"
        )
        print(
            f"  UB_joint={r['ub_joint']:.3f} (qub_feas={r['qub_feas']:.3f}, ap_E_min={r['ap_E_min']:.1f}, smith_expC={math.exp(-r['cs_b']):.4f})"
        )
        print(
            f"  qual: v4={ev_v4['qual']:.5f} (G={ev_v4['G']:.1f}) -> ref={ev_ref['qual']:.5f} (G={ev_ref['G']:.1f})  d_logQ={d_log_q:+.5f}"
        )
        print(
            f"  C/B : v4={ev_v4['cb']:.5f} (slack={ev_v4['slack_pct']:.3f}%) -> ref={ev_ref['cb']:.5f} (slack={ev_ref['slack_pct']:.3f}%)  d(-C/B)={d_neg_cb:+.5f}"
        )
        print(
            f"  Risk: v4={ev_v4['E']:.2f} -> ref={ev_ref['E']:.2f}  d(-0.002E)={d_neg_e:+.5f}"
        )
        ss_str = f"{self_shared*100:.1f}%" if self_shared is not None else "n/a"
        print(
            f"  Edges: shared(v4,ref)={shared*100:.1f}%  shared(v4_s1,v4_s2)={ss_str}  "
            f"smith_dev: v4={ev_v4['smith_dev']:.4f} ref={ev_ref['smith_dev']:.4f}  "
            f"at_win_bound: v4={ev_v4['at_bound']} ref={ev_ref['at_bound']}"
        )
        print(
            f"  EdgeQ: s_mean v4={ev_v4['s_mean']:.2f} ref={ev_ref['s_mean']:.2f}, "
            f"hi70 v4={ev_v4['s_hi70']} ref={ev_ref['s_hi70']}, "
            f"r>=0.5 v4={ev_v4['r_hi05']} ref={ev_ref['r_hi05']}"
        )

        # Strip pi arrays before saving JSON
        def slim(d):
            if d is None:
                return None
            return {k: v for k, v in d.items() if k != "pi"}

        decomps.append(dict(
            inst=r["inst"],
            gap=r["gap"],
            ref_src=r["ref_src"],
            shared_edges_v4_ref=shared,
            shared_edges_v4_s1_s2=self_shared,
            d_log_q=d_log_q,
            d_neg_cb=d_neg_cb,
            d_neg_e=d_neg_e,
            v4_rep=slim(ev_v4),
            v4_all=[slim(x) for x in ev_v4s],
            ref=slim(ev_ref),
            v30_best=slim(v30_ev),
            neon30=slim(n30_ev),
        ))

    # Strip file lists for clean summary JSON
    out_summary = dict(
        ub_violations=ub_violations,
        ranked=rows,
        decompositions=decomps,
    )
    (WORK / "headroom_analysis.json").write_text(json.dumps(out_summary, indent=2))
    print(f"\nSaved {WORK / 'headroom_analysis.json'}")


if __name__ == "__main__":
    main()
