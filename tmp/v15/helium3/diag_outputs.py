#!/usr/bin/env python3
"""Deep structural comparison of existing v14 4.35s vs 30s/120s outputs on spool, cpool, and pool."""
import math, sys, numpy as np
from pathlib import Path
from scipy.optimize import linear_sum_assignment

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')


def load(path):
    tok = Path(path).read_text().split()
    N, L0, B = int(tok[0]), int(tok[1]), int(tok[2]); p = 3
    a = np.array(tok[p:p + 4 * N], dtype=float).reshape(N, 4); p += 4 * N
    Q, O, P, Po = a[:, 0], a[:, 1].astype(np.int64), a[:, 2].astype(np.int64), a[:, 3].astype(np.int64)
    S = np.array(tok[p:p + N * N], dtype=float).reshape(N, N); p += N * N
    R = np.array(tok[p:p + N * N], dtype=float).reshape(N, N); p += N * N
    M = int(tok[p]); p += 1
    E = np.array(tok[p:p + 2 * M], dtype=int).reshape(M, 2) - 1 if M else np.zeros((0, 2), int); p += 2 * M
    W = np.array(tok[p:p + 2 * N], dtype=int).reshape(N, 2)
    return dict(N=N, L0=L0, B=B, Q=Q, O=O, P=P, Po=Po, S=S, R=R, E=E, W=W)


def cost(I, p):
    O, P = I['O'], I['P']
    T = I['L0'] + np.concatenate([[0], np.cumsum(O[p])[:-1]])
    return float((P[p] * T).sum() + (I['Po'] * O).sum())


def eval_sol(I, p):
    c = cost(I, p); N = I['N']
    s_edges = I['S'][p[:-1], p[1:]]
    r_edges = I['R'][p[:-1], p[1:]]
    G = float(s_edges.sum()); E = float(r_edges.sum())
    Qsum = float(I['Q'].sum()); U = Qsum + 100 * (N - 1)
    q = (Qsum + G) / U
    pts = 100 * q * math.exp(-c / I['B']) * math.exp(-0.002 * E)
    return pts, c / I['B'], q, G, E, s_edges, r_edges


def ap_bound_raw(I, al):
    N = I['N']
    w = al * I['S'] - 0.002 * I['R']
    big = np.zeros((N + 1, N + 1)); big[:N, :N] = w
    np.fill_diagonal(big, -1e9)
    r, c = linear_sum_assignment(big, maximize=True)
    return float(big[r, c].sum()), float(I['S'][r[r < N][c[r < N] < N], c[r < N][c[r < N] < N]].sum()), float(I['R'][r[r < N][c[r < N] < N], c[r < N][c[r < N] < N]].sum())


def inv_rate(p, srank):
    N = len(p)
    rk = srank[p]
    # O(N^2) fine for N<=500
    inv = int((rk[:, None] > rk[None, :]).sum() - 0)
    # actually upper triangle only
    cnt = 0
    for i in range(N):
        cnt += int((rk[i + 1:] < rk[i]).sum())
    return cnt / (N * (N - 1) / 2)


def crossover_cuts(pA, pB):
    """Count common prefix-set cuts and common interval cuts (a,b) with pA[a..b] != pB[a..b]."""
    N = len(pA)
    rng = np.random.default_rng(12345)
    z = rng.integers(1, 1 << 62, N, dtype=np.uint64)
    pref = 0
    seen = {0: [0]}
    pref_cuts = 0
    for k in range(N):
        pref ^= int(z[pA[k]]) ^ int(z[pB[k]])
        if pref == 0:
            pref_cuts += 1
        seen.setdefault(pref, []).append(k + 1)
    # non-trivial intervals where pA[a..b] != pB[a..b]
    nontriv_int = 0
    max_int = 0
    for ks in seen.values():
        if len(ks) >= 2:
            for i in range(len(ks) - 1):
                a, b = ks[i], ks[i + 1]
                if b - a >= 2 and not np.array_equal(pA[a:b], pB[a:b]):
                    nontriv_int += 1
                    max_int = max(max_int, b - a)
    # shared directed edges
    eA = set(zip(pA[:-1].tolist(), pA[1:].tolist()))
    eB = set(zip(pB[:-1].tolist(), pB[1:].tolist()))
    shared = len(eA & eB) / max(1, N - 1)
    # AB-cycle lengths (treat N-1 edges + dummy)
    nxA = {u: v for u, v in eA}; nxA[int(pA[-1])] = N; nxA[N] = int(pA[0])
    nxB = {u: v for u, v in eB}; nxB[int(pB[-1])] = N; nxB[N] = int(pB[0])
    # difference edges
    diffA = {u: v for u, v in nxA.items() if nxB[u] != v}
    return pref_cuts, nontriv_int, max_int, shared, len(diffA)


def analyze_dir(pool, outd, c1, c2, names=None):
    print(f'\n=== {pool.name}: {c1} vs {c2} ===')
    print(f'{"case":30s} {"p1":6s} {"p2":6s} {"dp":6s} {"dQ":7s} {"dC":7s} {"dR":7s} {"cb1":5s} {"cb2":5s} {"lowS":9s} {"S>50R":11s} {"inv%":9s} {"pcut":4s} {"icut":4s} {"sh%":4s} {"apG":6s}')
    for f in sorted(pool.glob('*.in')):
        if names and not any(x in f.name for x in names):
            continue
        o1 = outd / f'{f.stem}.{c1}.1.out'
        o2 = outd / f'{f.stem}.{c2}.1.out'
        if not o1.exists() or not o2.exists():
            continue
        I = load(f); N = I['N']
        smith = np.array(sorted(range(N), key=lambda a: (I['O'][a] / I['P'][a], -I['P'][a], a)))
        srank = np.empty(N, int); srank[smith] = np.arange(N)
        p1 = np.array(o1.read_text().split(), dtype=int) - 1
        p2 = np.array(o2.read_text().split(), dtype=int) - 1
        pts1, cb1, q1, G1, E1, s1, r1 = eval_sol(I, p1)
        pts2, cb2, q2, G2, E2, s2, r2 = eval_sol(I, p2)
        dQ = math.log((I['Q'].sum() + G2) / (I['Q'].sum() + G1))
        dC = -(cb2 - cb1)
        dR = -0.002 * (E2 - E1)
        low1 = int((s1 < 50).sum()); low2 = int((s2 < 50).sum())
        rhi1 = float(r1[s1 >= 50].mean()) if (s1 >= 50).any() else 0.0
        rhi2 = float(r2[s2 >= 50].mean()) if (s2 >= 50).any() else 0.0
        i1 = inv_rate(p1, srank) * 100; i2 = inv_rate(p2, srank) * 100
        pc, ic, mi, sh, da = crossover_cuts(p1, p2)
        al = 1.0 / (I['Q'].sum() + G2)
        ap_ub, apS, apR = ap_bound_raw(I, al)
        cur = al * G2 - 0.002 * E2
        print(f'{f.stem:30s} {pts1:6.2f} {pts2:6.2f} {pts2-pts1:+6.3f} {dQ:+7.4f} {dC:+7.4f} {dR:+7.4f} {cb1:5.3f} {cb2:5.3f} {low1:4d}->{low2:<4d} {rhi1:.3f}->{rhi2:.3f} {i1:4.1f}->{i2:<4.1f} {pc:4d} {ic:4d} {sh*100:4.0f} {ap_ub-cur:6.3f}')


if __name__ == '__main__':
    analyze_dir(ROOT / 'tmp/v15/spool', ROOT / 'tmp/v15/out_spool', 'v14', 'v14_120', ['sp10', 'ssq', 'loc0'])
    analyze_dir(ROOT / 'tmp/v15/spool', ROOT / 'tmp/v15/out_spool', 'v14', 'v14_30', ['sp10', 'sp20', 'ssq', 'geoq', 'geo0'])
    analyze_dir(ROOT / 'tmp/v15/cpool', ROOT / 'tmp/v15/out_cpool', 'v14', 'v14_120', ['cn10q'])
    analyze_dir(ROOT / 'tmp/v15/pool', ROOT / 'tmp/v15/out_headroom', 'v14', 'v14_30', ['F1_', 'F1s_', 'F1q_'])
