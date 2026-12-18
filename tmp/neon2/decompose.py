#!/usr/bin/env python3
"""Decompose v12 vs independent solver solutions on all big wins (> +0.1)."""
import json
import math
from pathlib import Path
import numpy as np

ROOT = Path("/Users/feifeixiao/Desktop/ICPC")
NEON = ROOT / "tmp/neon2"


def load_inst(path: Path):
    tokens = path.read_text().split()
    it = iter(tokens)
    N = int(next(it))
    L0 = int(next(it))
    B = int(next(it))
    Q = np.zeros(N)
    O = np.zeros(N, dtype=np.int64)
    pin = np.zeros(N, dtype=np.int64)
    pout = np.zeros(N, dtype=np.int64)
    for i in range(N):
        Q[i] = float(next(it))
        O[i] = int(next(it))
        pin[i] = int(next(it))
        pout[i] = int(next(it))
    S = np.zeros((N, N))
    for i in range(N):
        for j in range(N):
            S[i, j] = float(next(it))
    R = np.zeros((N, N))
    for i in range(N):
        for j in range(N):
            R[i, j] = float(next(it))
    M = int(next(it))
    edges = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(M)]
    win = [(int(next(it)), int(next(it))) for _ in range(N)]
    return dict(N=N, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=S, R=R, edges=edges, win=win)


def eval_sol(inst, out_path: Path):
    N = inst["N"]
    pi = [int(x) - 1 for x in out_path.read_text().split()]
    assert len(pi) == N
    ctx = inst["L0"]
    cost = 0
    G = 0.0
    E = 0.0
    edge_S = []
    edge_R = []
    for k in range(N):
        u = pi[k]
        cost += int(inst["pin"][u]) * ctx + int(inst["pout"][u]) * int(inst["O"][u])
        ctx += int(inst["O"][u])
        if k + 1 < N:
            v = pi[k + 1]
            s = inst["S"][u, v]
            r = inst["R"][u, v]
            G += s
            E += r
            edge_S.append(s)
            edge_R.append(r)
    qsum = float(inst["Q"].sum())
    U = qsum + 100.0 * (N - 1)
    qual = 1.0 if U == 0 else (qsum + G) / U
    cb = cost / inst["B"]
    pts = 100.0 * qual * math.exp(-cb) * math.exp(-0.002 * E)

    smith = np.argsort(inst["O"] / inst["pin"], kind="stable")
    srank = np.empty(N, int)
    srank[smith] = np.arange(N)
    pos = np.empty(N, int)
    for k, u in enumerate(pi):
        pos[u] = k
    mean_smith_dev = float(np.mean(np.abs(pos - srank)) / N)

    anchors = [i for i, (l, r) in enumerate(inst["win"]) if l == r]
    hi_edges = sum(1 for s in edge_S if s >= 70.0)
    lo_risk = sum(1 for r in edge_R if r <= 0.1)
    return dict(
        pi=pi,
        pts=pts,
        qual=qual,
        G=G,
        E=E,
        cost=cost,
        cb=cb,
        slack=(inst["B"] - cost) / inst["B"],
        exp_c=math.exp(-cb),
        exp_e=math.exp(-0.002 * E),
        log_q=math.log(max(1e-12, qual)),
        mean_smith_dev=mean_smith_dev,
        hi_edges=hi_edges,
        lo_risk=lo_risk,
        n_anchors=len(anchors),
    )


def main():
    cases = [
        # (name, inst_path, v12_out, ours_out)
        ("r101_37_n500_plant_anti_chains_anchors_s1_m0.05",
         ROOT / "tmp/v13/rand/r101_37_n500_plant_anti_chains_anchors_s1_m0.05.in",
         NEON / "outs_rand_v12/r101_37_n500_plant_anti_chains_anchors_s1_m0.05.out",
         NEON / "outs_rand/r101_37_n500_plant_anti_chains_anchors_s1_m0.05.out"),
        ("r101_10_n500_clust_zero_chains_anchors_s5_m0.05",
         ROOT / "tmp/v13/rand/r101_10_n500_clust_zero_chains_anchors_s5_m0.05.in",
         NEON / "outs_rand_v12/r101_10_n500_clust_zero_chains_anchors_s5_m0.05.out",
         NEON / "outs_rand/r101_10_n500_clust_zero_chains_anchors_s5_m0.05.out"),
        ("r101_26_n100_lowrank_unif_none_anchors_s0_m0.05",
         ROOT / "tmp/v13/rand/r101_26_n100_lowrank_unif_none_anchors_s0_m0.05.in",
         NEON / "outs_rand_v12/r101_26_n100_lowrank_unif_none_anchors_s0_m0.05.out",
         NEON / "outs_rand/r101_26_n100_lowrank_unif_none_anchors_s0_m0.05.out"),
        ("r101_16_n300_roles_anti_none_wide_s1_m0.05",
         ROOT / "tmp/v13/rand/r101_16_n300_roles_anti_none_wide_s1_m0.05.in",
         NEON / "outs_rand_v12/r101_16_n300_roles_anti_none_wide_s1_m0.05.out",
         NEON / "outs_rand/r101_16_n300_roles_anti_none_wide_s1_m0.05.out"),
        ("r101_21_n200_clust_corr_chains_none_s0.02_m0.05",
         ROOT / "tmp/v13/rand/r101_21_n200_clust_corr_chains_none_s0.02_m0.05.in",
         NEON / "outs_rand_v12/r101_21_n200_clust_corr_chains_none_s0.02_m0.05.out",
         NEON / "outs_rand/r101_21_n200_clust_corr_chains_none_s0.02_m0.05.out"),
        ("r101_25_n500_roles_zero_sparse_wide_s1_m0.3",
         ROOT / "tmp/v13/rand/r101_25_n500_roles_zero_sparse_wide_s1_m0.3.in",
         NEON / "outs_rand_v12/r101_25_n500_roles_zero_sparse_wide_s1_m0.3.out",
         NEON / "outs_rand/r101_25_n500_roles_zero_sparse_wide_s1_m0.3.out"),
        ("r101_03_n500_plantc_corr_sparse_anchors_s0.02_m1",
         ROOT / "tmp/v13/rand/r101_03_n500_plantc_corr_sparse_anchors_s0.02_m1.in",
         NEON / "outs_rand_v12/r101_03_n500_plantc_corr_sparse_anchors_s0.02_m1.out",
         NEON / "outs_rand/r101_03_n500_plantc_corr_sparse_anchors_s0.02_m1.out"),
        ("tC_anchors_d0.005",
         NEON / "targeted/tC_anchors_d0.005.in",
         NEON / "outs_targeted_v12/tC_anchors_d0.005.out",
         NEON / "outs_targeted/tC_anchors_d0.005.out"),
        ("tA1_roles_d0.01",
         NEON / "targeted/tA1_roles_d0.01.in",
         NEON / "outs_targeted_v12/tA1_roles_d0.01.out",
         NEON / "outs_targeted/tA1_roles_d0.01.out"),
        ("tA1_roles_d0.2",
         NEON / "targeted/tA1_roles_d0.2.in",
         NEON / "outs_targeted_v12/tA1_roles_d0.2.out",
         NEON / "outs_targeted/tA1_roles_d0.2.out"),
        ("tA1_roles_d0.05",
         NEON / "targeted/tA1_roles_d0.05.in",
         NEON / "outs_targeted_v12/tA1_roles_d0.05.out",
         NEON / "outs_targeted/tA1_roles_d0.05.out"),
        ("tE_lowq_sparse_d0.005",
         NEON / "targeted/tE_lowq_sparse_d0.005.in",
         NEON / "outs_targeted_v12/tE_lowq_sparse_d0.005.out",
         NEON / "outs_targeted/tE_lowq_sparse_d0.005.out"),
    ]

    summary = []
    for name, ip, vp, op in cases:
        inst = load_inst(ip)
        v = eval_sol(inst, vp)
        o = eval_sol(inst, op)
        ve = set(zip(v["pi"][:-1], v["pi"][1:]))
        oe = set(zip(o["pi"][:-1], o["pi"][1:]))
        shared = len(ve & oe) / max(1, len(ve))

        d_log_q = o["log_q"] - v["log_q"]
        d_neg_cb = -(o["cb"] - v["cb"])
        d_neg_e = -0.002 * (o["E"] - v["E"])
        d_log_tot = d_log_q + d_neg_cb + d_neg_e

        print(f"=== {name} (N={inst['N']}, M={len(inst['edges'])}, anchors={v['n_anchors']}) ===")
        print(f"  Points:  v12={v['pts']:8.4f}  ours={o['pts']:8.4f}  diff={o['pts']-v['pts']:+8.4f}")
        print(f"  Quality: v12={v['qual']:.5f} (G={v['G']:.1f})  ours={o['qual']:.5f} (G={o['G']:.1f})  d_logQ={d_log_q:+.5f}")
        print(f"  Cost/B:  v12={v['cb']:.5f} (slack={v['slack']*100:.3f}%)  ours={o['cb']:.5f} (slack={o['slack']*100:.3f}%)  d(-C/B)={d_neg_cb:+.5f}")
        print(f"  Risk E:  v12={v['E']:.2f}  ours={o['E']:.2f}  d(-0.002E)={d_neg_e:+.5f}")
        print(f"  Struct:  shared_edges={shared*100:.1f}%, smith_dev: v12={v['mean_smith_dev']:.4f} ours={o['mean_smith_dev']:.4f}, hi_S_edges: v12={v['hi_edges']} ours={o['hi_edges']}")
        summary.append(dict(
            name=name, N=inst["N"], M=len(inst["edges"]), anchors=v["n_anchors"],
            v12_pts=v["pts"], ours_pts=o["pts"], diff=o["pts"] - v["pts"],
            v12_qual=v["qual"], ours_qual=o["qual"], d_log_q=d_log_q,
            v12_cb=v["cb"], ours_cb=o["cb"], d_neg_cb=d_neg_cb,
            v12_E=v["E"], ours_E=o["E"], d_neg_e=d_neg_e,
            shared_edges=shared, v12_smith_dev=v["mean_smith_dev"], ours_smith_dev=o["mean_smith_dev"],
            v12_hi=v["hi_edges"], ours_hi=o["hi_edges"],
        ))
    (NEON / "decomposition.json").write_text(json.dumps(summary, indent=2))


if __name__ == "__main__":
    main()
