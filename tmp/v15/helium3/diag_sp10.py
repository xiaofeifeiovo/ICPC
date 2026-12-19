#!/usr/bin/env python3
"""Detailed edge/cost/temperature anatomy of sp10 and ssq."""
import math, numpy as np
from pathlib import Path
from diag_struct import load, cost

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')

for fname, pool, outd, c1, c2 in [
    ('s1601_0_sp10_n500', 'spool', 'out_spool', 'v14', 'v14_120'),
    ('s1601_0_ssq_n500', 'spool', 'out_spool', 'v14', 'v14_120'),
    ('s1601_2_sp10_n325', 'spool', 'out_spool', 'v14', 'v14_120'),
    ('s1602_1_cn10q_n500', 'cpool', 'out_cpool', 'v14', 'v14_120'),
    ('o1501_36_F1_n484_unif_unif_m0.89L', 'pool', 'out_headroom', 'v14', 'v14_30'),
]:
    I = load(ROOT / 'tmp/v15' / pool / f'{fname}.in')
    N = I['N']; O, P, B, Q, S, R = I['O'], I['P'], I['B'], I['Q'], I['S'], I['R']
    p1 = np.array((ROOT / 'tmp/v15' / outd / f'{fname}.{c1}.1.out').read_text().split(), int) - 1
    p2 = np.array((ROOT / 'tmp/v15' / outd / f'{fname}.{c2}.1.out').read_text().split(), int) - 1
    smith = np.array(sorted(range(N), key=lambda a: (O[a] / P[a], -P[a], a)))
    srk = np.empty(N, int); srk[smith] = np.arange(N)
    # Check O, P distribution and C_s, C_0
    C0 = float((P * I['L0'] + I['Po'] * O).sum())
    Cs = cost(I, smith)
    print(f'\n=== {fname} (N={N}, M={len(I["E"])}) ===')
    print(f'  L0={I["L0"]} C0/B={C0/B:.3f} Cs/B={Cs/B:.3f} (Cs-C0)/B={(Cs-C0)/B:.3f} maxO={O.max()} maxP={P.max()} Qsum={Q.sum():.1f}')
    # Compare marginal cost of moving a node u by +-10, +-50 positions around Smith order
    prefO = np.concatenate([[0], np.cumsum(O[smith])])
    prefP = np.concatenate([[0], np.cumsum(P[smith])])
    totP = prefP[-1]
    def fpos(u, k): return P[u] * prefO[k] + O[u] * (totP - prefP[k])
    base_f = np.array([fpos(smith[k], k) for k in range(N)])
    dc50 = np.array([min(fpos(smith[k], min(N-1, k+50)) - base_f[k] if k+50<N else 1e30,
                         fpos(smith[k], max(0, k-50)) - base_f[k] if k-50>=0 else 1e30) for k in range(N)]) / B
    print(f'  cost_to_move_50_pos/B: med={np.median(dc50):.5f} p25={np.percentile(dc50,25):.5f} p75={np.percentile(dc50,75):.5f} p95={np.percentile(dc50,95):.5f}')
    for label, p in [(c1, p1), (c2, p2)]:
        s_e = S[p[:-1], p[1:]]; r_e = R[p[:-1], p[1:]]; G = s_e.sum(); E = r_e.sum(); c = cost(I, p)
        al = 1.0 / (Q.sum() + G)
        w = al * S - 0.002 * R
        we = al * s_e - 0.002 * r_e
        # Check how many edges are "exact DAG edges"
        eset = set(map(tuple, I['E'].tolist()))
        dag_adj = sum((int(u), int(v)) in eset for u, v in zip(p[:-1], p[1:]))
        # Check node degree in O_u/P_u tail vs middle
        disp = np.abs(srk[p] - np.arange(N))
        # Also compute cost excess per node compared to its smith position
        pos_of_cost = np.array([P[p[k]] * (I['L0'] + np.sum(O[p[:k]])) for k in range(N)])
        # Top-k e_val stats for chosen edges
        print(f'  {label}: C/B={c/B:.4f} G/e={G/(N-1):.2f} R/e={E/(N-1):.3f} al*100={al*100:.5f} '
              f'we: mean={we.mean():.5f} p10={np.percentile(we,10):.5f} min={we.min():.5f} max={we.max():.5f} dag_adj={dag_adj}')
        print(f'    O/P ratio: disp(q0-25)={disp[:N//4].mean():.1f} disp(q25-75)={disp[N//4:3*N//4].mean():.1f} disp(q75-100)={disp[3*N//4:].mean():.1f}')
        # Check cost contribution of actual inverted pairs vs Cs
        # Compute how big each vertex's total contribution to (C - Cs) is:
        # approximate by single-vertex move cost if moved back to Smith position
        # Distribution of S<50, R>0.5
        print(f'    edges: S<50:{(s_e<50).sum()} S<20:{(s_e<20).sum()} R>0.5:{(r_e>0.5).sum()} R>0.7:{(r_e>0.7).sum()}')
        # Distribution of marginal w gap between chosen edge and best unused outgoing/incoming edge
        # Check how many vertices have an unused outgoing arc BETTER by > 0.0005 than current outgoing arc!
        np.fill_diagonal(w, -1e9)
        best_out = w.max(axis=1)
        regret_out = best_out[p[:-1]] - we
        print(f'    regret_out (best-chosen): mean={regret_out.mean():.5f} p50={np.median(regret_out):.5f} p90={np.percentile(regret_out,90):.5f} max={regret_out.max():.5f}')
        # Check weight of w for S>=50 vs S<50
        w_hi = w[S >= 50]
        w_lo = w[(S < 50) & (S >= 0)]
        # exclude diag
        mask_lo = (S < 50) & (~np.eye(N, dtype=bool))
        print(f'    e_val scale: S>=50 mean={w[S>=50].mean():.5f} max={w[S>=50].max():.5f} | S<50 mean={w[mask_lo].mean():.5f} | gap={w[S>=50].mean()-w[mask_lo].mean():.5f}')
        # Count fraction of p edges that are strictly local (<20) or inverted in Smith
        # Check cost of swapping each chosen adjacent pair
        dc_adj = (O[p[:-1]] * P[p[1:]] - O[p[1:]] * P[p[:-1]]) / B
        print(f'    adj pair inv_cost/B > 0: {(dc_adj>0).mean():.2f}, mean(pos)={dc_adj[dc_adj>0].mean() if (dc_adj>0).any() else 0:.6f}, sum_pos={dc_adj[dc_adj>0].sum():.4f}')
        print(f'    total (C-Cs)/B = {(c-Cs)/B:.4f} (adj_pos only accounts for {dc_adj[dc_adj>0].sum()/max(1e-9,(c-Cs)/B)*100:.1f}%)')
