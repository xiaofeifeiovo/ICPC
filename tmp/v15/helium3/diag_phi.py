#!/usr/bin/env python3
"""Check linear-ordering cost linearization phi(u,k) accuracy and meet_cost vs actual cost."""
import math, numpy as np
from pathlib import Path
from diag_struct import load, cost

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')

def check_phi(pool, outd, cfg, filt):
    print(f'\n=== {pool.name} ({cfg}) ===')
    for f in sorted(pool.glob('*.in')):
        if filt and not any(x in f.name for x in filt): continue
        o = outd / f'{f.stem}.{cfg}.1.out'
        if not o.exists(): continue
        I = load(f); N = I['N']; O, P, B = I['O'], I['P'], I['B']
        p = np.array(o.read_text().split(), int) - 1
        smith = np.array(sorted(range(N), key=lambda a: (O[a] / P[a], -P[a], a)))
        srk = np.empty(N, int); srk[smith] = np.arange(N)
        Cs = cost(I, smith); C = cost(I, p)
        prefO = np.concatenate([[0], np.cumsum(O[smith])])
        prefP = np.concatenate([[0], np.cumsum(P[smith])])
        totP = prefP[-1]
        # phi(u, k) = f(u, k) - f(u, srk[u])
        def fval(u, k): return P[u] * prefO[k] + O[u] * (totP - prefP[k])
        phi_sum = sum(fval(p[k], k) - fval(p[k], srk[p[k]]) for k in range(N))
        # Also test exact factor: notice summing f(p[k], k) counts each inverted pair roughly TWICE!
        # Verify on 2-node swap: swapping (u,v) increases f(u)+f(v) by 2*(O_u P_v - O_v P_u)!
        ex = C - Cs
        # Also test weighted cost of moving u from pos[u] to k around p
        ppO = np.concatenate([[0], np.cumsum(O[p])])
        ppP = np.concatenate([[0], np.cumsum(P[p])])
        # For each actual edge (u,v) in p, compare meet_cost(u,v) under smith vs direct pairwise
        pair_inv = np.maximum(0, O[p[:-1]] * P[p[1:]] - O[p[1:]] * P[p[:-1]]).sum()
        # Check correlation of node-level excess vs phi(u, k)/2
        print(f'{f.stem:30s} (C-Cs)/B={ex/B:.4f}  0.5*phi/B={0.5*phi_sum/B:.4f}  ratio={(0.5*phi_sum)/max(1,ex):.3f}  adj_inv/B={pair_inv/B:.5f}')
        # Check how tight the correlation is for random perturbations of p (100 random swaps)
        rng = np.random.default_rng(1)
        exact_dc, approx_dc = [], []
        for _ in range(200):
            a, b = sorted(rng.integers(0, N, 2))
            if a == b: continue
            q = p.copy(); q[a], q[b] = q[b], q[a]
            u, v = p[a], p[b]
            dc_ex = cost(I, q) - C
            # approx using phi_p (around p): f_p(v, a) - f_p(v, b) + f_p(u, b) - f_p(u, a)
            def fp(x, k): return P[x] * ppO[k] + O[x] * (totP - ppP[k])
            dc_smith = 0.5 * (fval(v, a) - fval(v, b) + fval(u, b) - fval(u, a))
            dc_phi = 0.5 * (fp(v, a) - fp(v, b) + fp(u, b) - fp(u, a))
            exact_dc.append(dc_ex / B); approx_dc.append(dc_smith / B)
        corr_s = np.corrcoef(exact_dc, approx_dc)[0, 1]
        print(f'   swap corr(exact_dc, 0.5*delta_phi_smith) = {corr_s:.4f}')
        # Also check meet_cost around smith vs around sid_ord for candidate recall of p edges
        al = 1.0 / (I['Q'].sum() + I['S'][p[:-1], p[1:]].sum())
        w = al * I['S'] - 0.002 * I['R']
        # compute meet_cost_smith using exact binary search
        bs = np.array([fval(u, srk[u]) for u in range(N)])
        # sample 200 nodes to check recall of actual successor in top-40 of w - cp*mc_smith
        rec_raw = rec_mc = 0; ntot = 0
        for k in range(N - 1):
            u, v = int(p[k]), int(p[k + 1])
            # raw rank
            if (w[u] > w[u, v]).sum() < 40: rec_raw += 1
            # smith meet cost for row u
            # approximate mc(u, j) at midpoint (srk[u]+srk[j])//2
            mids = (srk[u] + srk) // 2
            mc_row = (np.maximum(0, P[u] * prefO[mids] + O[u] * (totP - prefP[mids]) - bs[u]) +
                      np.maximum(0, P * prefO[mids] + O * (totP - prefP[mids]) - bs)) / B
            ws = w[u] - 0.85 * mc_row
            ws[u] = -1e9
            if (ws > ws[v]).sum() < 40: rec_mc += 1
            ntot += 1
        print(f'   top40 recall of p edges: pure_e_val={rec_raw/ntot:.3f}  e_val-0.85*mc_smith={rec_mc/ntot:.3f}')

if __name__ == '__main__':
    check_phi(ROOT / 'tmp/v15/spool', ROOT / 'tmp/v15/out_spool', 'v14_120', ['sp10', 'ssq'])
    check_phi(ROOT / 'tmp/v15/cpool', ROOT / 'tmp/v15/out_cpool', 'v14_120', ['cn10q'])
    check_phi(ROOT / 'tmp/v15/pool', ROOT / 'tmp/v15/out_headroom', 'v14_30', ['o1501_01', 'o1501_09', 'o1501_36', 'o1501_43'])
