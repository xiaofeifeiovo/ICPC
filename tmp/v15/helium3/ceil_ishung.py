#!/usr/bin/env python3
"""Ceiling test for Idea 4: Independent-Slot (Checkerboard / Random-IS) Exact Hungarian LNS
using the separable linear-ordering cost potential phi_pi(u, k)."""
import math, time, numpy as np
from pathlib import Path
from scipy.optimize import linear_sum_assignment
from diag_struct import load, cost

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')


def build_tc(N, E):
    adj = [[] for _ in range(N)]
    ind = [0] * N
    for u, v in E:
        adj[int(u)].append(int(v)); ind[int(v)] += 1
    q = [i for i in range(N) if ind[i] == 0]
    topo = []
    for u in q:
        topo.append(u)
        for v in adj[u]:
            ind[v] -= 1
            if ind[v] == 0: q.append(v)
    anc = [0] * N; desc = [0] * N
    for u in topo:
        for v in adj[u]:
            anc[v] |= anc[u] | (1 << u)
    for u in reversed(topo):
        for v in adj[u]:
            desc[u] |= desc[v] | (1 << v)
    return anc, desc


def eval_sol(I, p):
    N = I['N']; c = cost(I, p)
    G = float(I['S'][p[:-1], p[1:]].sum())
    E = float(I['R'][p[:-1], p[1:]].sum())
    U = float(I['Q'].sum()) + 100 * (N - 1)
    pts = 100 * (I['Q'].sum() + G) / U * math.exp(-c / I['B']) * math.exp(-0.002 * E)
    return pts, c, G, E


def is_hungarian_step(I, p, anc, desc, slots, mu, rng=None, forbid_exact=True):
    """Reassign vertices currently at `slots` (all pairwise non-adjacent, no internal DAG edges)
    to `slots` via Hungarian algorithm using exact incident edges + phi_pi(u, k)."""
    N = I['N']; O, P, B, S, R, W = I['O'], I['P'], I['B'], I['S'], I['R'], I['W']
    # Filter slots to be pairwise non-adjacent and an antichain in DAG
    slots = sorted(slots)
    chosen = []
    chosen_mask = 0
    chosen_adj = 0
    for k in slots:
        if chosen and k == chosen[-1] + 1:
            continue
        u = int(p[k])
        if ((anc[u] | desc[u]) & chosen_mask):
            continue
        chosen.append(k)
        chosen_mask |= (1 << u)
    K = len(chosen)
    if K < 2:
        return None, 0, False
    pos = np.empty(N, int); pos[p] = np.arange(N)
    # prefix sums of O and P on p (excluding chosen? Using full p is fine for phi_p!)
    pO = np.concatenate([[0], np.cumsum(O[p])])
    pP = np.concatenate([[0], np.cumsum(P[p])])
    totP = pP[-1]
    # Exact O/P sums of FIXED nodes strictly before each slot k!
    is_slot = np.zeros(N, bool); is_slot[chosen] = True
    fO = np.zeros(N + 1, dtype=np.int64); fP = np.zeros(N + 1, dtype=np.int64)
    for idx in range(N):
        fO[idx + 1] = fO[idx] + (0 if is_slot[idx] else O[p[idx]])
        fP[idx + 1] = fP[idx] + (0 if is_slot[idx] else P[p[idx]])
    ftotP = fP[N]
    # Wait: expected cost contribution of slot-node u at slot k is:
    # P[u] * fO[k] + O[u] * (ftotP - fP[k]) + mean contribution from other slot nodes (approximated by slot-prefix!)
    # Even better: use phi_p(u, k) = P[u] * pO[k] + O[u] * (totP - pP[k]) - (if k > pos[u] subtract u's own O/P)
    G = float(S[p[:-1], p[1:]].sum())
    al = 1.0 / (I['Q'].sum() + G)
    wmat = al * S - 0.002 * R
    # Build K x K profit matrix
    prof = np.full((K, K), -1e15)
    verts = [int(p[k]) for k in chosen]
    # Precompute fixed DAG bounds [lo_u, hi_u] for each vertex u w.r.t. fixed vertices
    for i, u in enumerate(verts):
        lo = int(W[u, 0]) - 1; hi = int(W[u, 1]) - 1
        am = anc[u] & ~chosen_mask
        while am:
            lb = am & -am; w_idx = lb.bit_length() - 1; am ^= lb
            if pos[w_idx] + 1 > lo: lo = int(pos[w_idx]) + 1
        dm = desc[u] & ~chosen_mask
        while dm:
            lb = dm & -dm; w_idx = lb.bit_length() - 1; dm ^= lb
            if pos[w_idx] - 1 < hi: hi = int(pos[w_idx]) - 1
        # also average O/P of other K-1 slot nodes
        for j, k in enumerate(chosen):
            if k < lo or k > hi:
                continue
            val = 0.0
            if k > 0: val += wmat[p[k - 1], u]
            if k < N - 1: val += wmat[u, p[k + 1]]
            # Exact-to-1% linear-ordering term: fixed nodes + p-approx for other slot nodes
            # Using (pO[k] - (O[u] if pos[u] < k else 0)) gives exact delta when only u moves!
            ekO = pO[k] - (O[u] if pos[u] < k else 0)
            ekP = pP[k] - (P[u] if pos[u] < k else 0)
            # wait: note f_p(u, k) counts interaction with other nodes once
            cost_uk = float(P[u] * ekO + O[u] * (totP - P[u] - ekP))
            prof[i, j] = val - mu * cost_uk
    ri, ci = linear_sum_assignment(prof, maximize=True)
    if np.array_equal(ri, ci):
        return None, K, False
    q = p.copy()
    for i, j in zip(ri, ci):
        q[chosen[j]] = verts[i]
    # Check feasibility
    posq = np.empty(N, int); posq[q] = np.arange(N)
    for u in range(N):
        if posq[u] + 1 < W[u, 0] or posq[u] + 1 > W[u, 1]:
            return None, K, False
    for u, v in I['E']:
        if posq[u] >= posq[v]:
            return None, K, False
    return q, K, True


def run_test(pool, outd, cfg, fname, rounds=20):
    I = load(ROOT / 'tmp/v15' / pool / f'{fname}.in')
    N = I['N']; anc, desc = build_tc(N, I['E'])
    p0 = np.array((ROOT / 'tmp/v15' / outd / f'{fname}.{cfg}.1.out').read_text().split(), int) - 1
    pts0, c0, G0, E0 = eval_sol(I, p0)
    p = p0.copy(); bpts = pts0; bc = c0; bG = G0; bE = E0
    rng = np.random.default_rng(42)
    imps = 0; t0 = time.perf_counter()
    for r in range(rounds):
        # Mix checkerboard (even/odd) and random subsets
        if r % 4 == 0:
            slots = list(range(0, N, 2))
        elif r % 4 == 1:
            slots = list(range(1, N, 2))
        elif r % 4 == 2:
            # random maximal-ish subset of size up to 80
            slots = rng.permutation(N)[:min(N, 120)].tolist()
        else:
            # pick worst-edge vertices + random
            G = float(I['S'][p[:-1], p[1:]].sum())
            al = 1.0 / (I['Q'].sum() + G)
            we = al * I['S'][p[:-1], p[1:]] - 0.002 * I['R'][p[:-1], p[1:]]
            # score each vertex by sum of incident edges
            vn = np.zeros(N)
            vn[:-1] += we; vn[1:] += we
            order = np.argsort(vn)
            slots = order[:min(N, 120)].tolist()
        # Try mu = 1/B (and if over budget, 2/B, 4/B, ...)
        improved_r = False
        for mult in [1.0, 0.5, 1.5, 2.5, 5.0, 12.0]:
            q, K, ok = is_hungarian_step(I, p, anc, desc, slots, mult / I['B'])
            if not ok: continue
            pt, c, G, E = eval_sol(I, q)
            if c <= I['B'] and pt > bpts + 1e-9:
                p, bpts, bc, bG, bE = q, pt, c, G, E
                imps += 1; improved_r = True
                break
        if improved_r:
            pass
    dt = time.perf_counter() - t0
    print(f'{fname:32s} {cfg:7s} {pts0:7.3f} -> {bpts:7.3f} ({bpts-pts0:+.4f}) imps={imps:2d} K~{K:3d} cb:{c0/I["B"]:.3f}->{bc/I["B"]:.3f} G/e:{G0/(N-1):.2f}->{bG/(N-1):.2f} R/e:{E0/(N-1):.3f}->{bE/(N-1):.3f} t={dt:.2f}s')


if __name__ == '__main__':
    cases = [
        ('spool', 'out_spool', 'v14', 's1601_0_sp10_n500'),
        ('spool', 'out_spool', 'v14_120', 's1601_0_sp10_n500'),
        ('spool', 'out_spool', 'v14', 's1601_0_ssq_n500'),
        ('spool', 'out_spool', 'v14_120', 's1601_0_ssq_n500'),
        ('spool', 'out_spool', 'v14', 's1601_1_sp10_n325'),
        ('spool', 'out_spool', 'v14', 's1601_2_sp10_n325'),
        ('spool', 'out_spool', 'v14', 's1601_2_ssq_n500'),
        ('cpool', 'out_cpool', 'v14', 's1602_0_cn10q_n500'),
        ('cpool', 'out_cpool', 'v14', 's1602_1_cn10q_n500'),
        ('pool', 'out_headroom', 'v14_30', 'o1501_01_F1_n500_unif_unif_m0.94G'),
        ('pool', 'out_headroom', 'v14_30', 'o1501_09_F1s_n400_symsparse_unif_m0.73G'),
        ('pool', 'out_headroom', 'v14_30', 'o1501_36_F1_n484_unif_unif_m0.89L'),
        ('pool', 'out_headroom', 'v14_30', 'o1501_43_F3_n500_unif_unif_m6G'),
    ]
    for pool, outd, cfg, fname in cases:
        run_test(pool, outd, cfg, fname, rounds=24)
