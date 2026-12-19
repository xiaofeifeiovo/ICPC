#!/usr/bin/env python3
"""Ceiling test for Idea 3: AB-cycle decomposition / EAX and Edge-Union AP between two solutions."""
import math, numpy as np
from pathlib import Path
from scipy.optimize import linear_sum_assignment
from diag_struct import load, cost

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')


def eval_sol(I, p):
    N = I['N']; c = cost(I, p)
    G = float(I['S'][p[:-1], p[1:]].sum())
    E = float(I['R'][p[:-1], p[1:]].sum())
    U = float(I['Q'].sum()) + 100 * (N - 1)
    pts = 100 * (I['Q'].sum() + G) / U * math.exp(-c / I['B']) * math.exp(-0.002 * E)
    return pts, c, G, E


def check_feas(I, p):
    N = I['N']
    pos = np.empty(N, int); pos[p] = np.arange(N)
    if (pos + 1 < I['W'][:, 0]).any() or (pos + 1 > I['W'][:, 1]).any():
        return False
    if len(I['E']) and (pos[I['E'][:, 0]] >= pos[I['E'][:, 1]]).any():
        return False
    return True


def ab_cycles(pA, pB):
    """Decompose symmetric difference of directed Hamiltonian paths (closed via dummy N) into AB-cycles."""
    N = len(pA)
    outA = np.empty(N + 1, int); outB = np.empty(N + 1, int)
    inB = np.empty(N + 1, int); inA = np.empty(N + 1, int)
    outA[pA[:-1]] = pA[1:]; outA[pA[-1]] = N; outA[N] = pA[0]
    outB[pB[:-1]] = pB[1:]; outB[pB[-1]] = N; outB[N] = pB[0]
    for u in range(N + 1):
        inA[outA[u]] = u; inB[outB[u]] = u
    # Build alternating edges: forward along A-edge u -> outA[u], backward along B-edge v -> inB[v]!
    # Every vertex where outA[u] != outB[u] has one unused A-out and one unused B-in (Wait: B-in of outA[u]!)
    # Standard directed EAX (Nagata 2006): forward along B-edge, backward along A-edge!
    # Wait: at any vertex v, if we follow A-out u->v then B-in v->w (where u=inA[v], w=inB[v]):
    # Each diff A-edge u->v must pair with diff B-edge w->v (same head!), and each diff B-edge w->v pairs with diff A-edge w->x (same tail!).
    # Wait: an AB-cycle alternates +B-edge (tail->head) and -A-edge (head->tail), so applying it swaps B-edges IN and A-edges OUT, preserving indeg=outdeg=1!
    usedA = [outA[u] == outB[u] for u in range(N + 1)]
    usedB = [outB[u] == outA[u] for u in range(N + 1)]
    # map head -> list of unused edges? Here indeg=1 so unique!
    cycles = []
    for start in range(N + 1):
        if usedB[start]: continue
        cyc = []  # list of (kind, u, v): kind='B' (add) or 'A' (del)
        cur = start
        while True:
            if usedB[cur]: break
            v = int(outB[cur])
            usedB[cur] = True
            cyc.append(('B', cur, v))
            # now follow reverse A-edge ending at v: inA[v] -> v
            w = int(inA[v])
            if usedA[w]:
                # wait: if A-edge w->v was already same as B, skip? Shouldn't happen since indeg=1 and outB[cur]=v!=outA[cur]
                break
            usedA[w] = True
            cyc.append(('A', w, v))
            cur = w
            if cur == start: break
        if cyc:
            cycles.append(cyc)
    return cycles


def apply_cyc_check(I, pA, cyc, al):
    """Apply one AB-cycle to pA. Return (is_single_tour, feas, delta_obj, q, pts, c)."""
    N = I['N']
    out = np.empty(N + 1, int)
    out[pA[:-1]] = pA[1:]; out[pA[-1]] = N; out[N] = pA[0]
    dg = 0.0; de = 0.0
    for k, u, v in cyc:
        if k == 'A':
            if u < N and v < N: dg -= I['S'][u, v]; de -= I['R'][u, v]
        else:
            out[u] = v
            if u < N and v < N: dg += I['S'][u, v]; de += I['R'][u, v]
    # Trace from dummy N
    q = []
    x = int(out[N])
    seen = 0
    while x != N and seen <= N:
        q.append(x); x = int(out[x]); seen += 1
    if x != N or len(q) != N:
        return False, False, al * dg - 0.002 * de, None, 0.0, 0.0
    q = np.array(q, int)
    feas = check_feas(I, q)
    pts, c, G, E = eval_sol(I, q)
    return True, feas, al * dg - 0.002 * de, q, pts, c


def analyze_pair(pool, outd, cA, cB, fname):
    I = load(ROOT / 'tmp/v15' / pool / f'{fname}.in'); N = I['N']
    pA = np.array((ROOT / 'tmp/v15' / outd / f'{fname}.{cA}.1.out').read_text().split(), int) - 1
    pB = np.array((ROOT / 'tmp/v15' / outd / f'{fname}.{cB}.1.out').read_text().split(), int) - 1
    ptsA, cA_, GA, EA = eval_sol(I, pA); ptsB, cB_, GB, EB = eval_sol(I, pB)
    al = 1.0 / (I['Q'].sum() + max(GA, GB))
    cycs = ab_cycles(pA, pB)
    lens = sorted([len(c) // 2 for c in cycs])
    single = 0; feas = 0; pos_single = 0; best_child = max(ptsA, ptsB); best_dc = 0.0; best_tag = ''
    for c in cycs:
        st, fe, dw, q, pt, cc = apply_cyc_check(I, pA, c, al)
        if st:
            single += 1
            if dw > 0: pos_single += 1
            if fe and cc <= I['B'] and pt > best_child:
                best_child = pt; best_dc = pt - max(ptsA, ptsB); best_tag = f'cyc{len(c)//2}'
    # Also check ALL pairs of positive-delta short AB-cycles (Wait: check top 20 by dw)
    small = [c for c in cycs if len(c) // 2 <= 40]
    # Also check pure edge-union AP bound: restricting AP ONLY to edges in E_A U E_B!
    w = np.full((N + 1, N + 1), -1e9)
    for p in (pA, pB):
        for k in range(N - 1):
            u, v = int(p[k]), int(p[k + 1])
            w[u, v] = al * I['S'][u, v] - 0.002 * I['R'][u, v]
        w[N, int(p[0])] = 0.0; w[int(p[-1]), N] = 0.0
    w[N, N] = -1e9
    rr, cc = linear_sum_assignment(w, maximize=True)
    # check if AP beats A and B in edge term
    ap_val = w[rr, cc].sum()
    valA = al * GA - 0.002 * EA; valB = al * GB - 0.002 * EB
    # how many subtours in edge-union AP?
    nx = {int(r): int(c) for r, c in zip(rr, cc)}
    vis = set(); nc = 0
    for i in range(N + 1):
        if i in vis: continue
        nc += 1; x = i
        while x not in vis: vis.add(x); x = nx[x]
    print(f'{fname:28s} A={ptsA:6.2f} B={ptsB:6.2f} ncyc={len(cycs):2d} single={single:2d}(+{pos_single}) feas_imp={best_dc:+.3f}({best_tag}) | '
          f'unionAP_edge_gain={ap_val-max(valA,valB):+.4f} sub={nc:2d} lens={lens[:10]}{"..." if len(lens)>10 else ""}')


if __name__ == '__main__':
    for fname, pool, outd, c1, c2 in [
        ('s1601_0_sp10_n500', 'spool', 'out_spool', 'v14', 'v14_30'),
        ('s1601_0_sp10_n500', 'spool', 'out_spool', 'v14', 'v14_120'),
        ('s1601_0_ssq_n500', 'spool', 'out_spool', 'v14', 'v14_30'),
        ('s1601_0_ssq_n500', 'spool', 'out_spool', 'v14', 'v14_120'),
        ('s1601_1_sp10_n325', 'spool', 'out_spool', 'v14', 'v14_120'),
        ('s1601_2_sp10_n325', 'spool', 'out_spool', 'v14', 'v14_120'),
        ('s1601_1_ssq_n500', 'spool', 'out_spool', 'v14', 'v14_120'),
        ('s1601_2_ssq_n500', 'spool', 'out_spool', 'v14', 'v14_120'),
        ('s1602_0_cn10q_n500', 'cpool', 'out_cpool', 'v14', 'v14_120'),
        ('s1602_1_cn10q_n500', 'cpool', 'out_cpool', 'v14', 'v14_120'),
        ('o1501_01_F1_n500_unif_unif_m0.94G', 'pool', 'out_headroom', 'v14', 'v14_30'),
        ('o1501_09_F1s_n400_symsparse_unif_m0.73G', 'pool', 'out_headroom', 'v14', 'v14_30'),
        ('o1501_36_F1_n484_unif_unif_m0.89L', 'pool', 'out_headroom', 'v14', 'v14_30'),
        ('o1501_43_F3_n500_unif_unif_m6G', 'pool', 'out_headroom', 'v14', 'v14_30'),
    ]:
        analyze_pair(pool, outd, c1, c2, fname)
