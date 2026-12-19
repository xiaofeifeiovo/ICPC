#!/usr/bin/env python3
"""Structural diagnosis of v14 vs v14_30/v14_120: Smith displacement, DAG constraints, k-opt distance,
edge-union overlap, and meet_cost accuracy."""
import math, numpy as np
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


def analyze(pool, outd, c1, c2, c3=None, filt=None):
    print(f'\n=== {pool.name}: {c1} vs {c2}' + (f' (3rd={c3})' if c3 else '') + ' ===')
    for f in sorted(pool.glob('*.in')):
        if filt and not any(x in f.name for x in filt): continue
        o1 = outd / f'{f.stem}.{c1}.1.out'
        o2 = outd / f'{f.stem}.{c2}.1.out'
        if not o1.exists() or not o2.exists(): continue
        I = load(f); N = I['N']
        p1 = np.array(o1.read_text().split(), dtype=int) - 1
        p2 = np.array(o2.read_text().split(), dtype=int) - 1
        pos1 = np.empty(N, int); pos1[p1] = np.arange(N)
        pos2 = np.empty(N, int); pos2[p2] = np.arange(N)
        smith = np.array(sorted(range(N), key=lambda a: (I['O'][a] / I['P'][a], -I['P'][a], a)))
        srk = np.empty(N, int); srk[smith] = np.arange(N)
        cs = cost(I, smith)
        c_1 = cost(I, p1); c_2 = cost(I, p2)
        G1 = float(I['S'][p1[:-1], p1[1:]].sum()); G2 = float(I['S'][p2[:-1], p2[1:]].sum())
        E1 = float(I['R'][p1[:-1], p1[1:]].sum()); E2 = float(I['R'][p2[:-1], p2[1:]].sum())
        U = float(I['Q'].sum()) + 100 * (N - 1)
        pts1 = 100 * (I['Q'].sum() + G1) / U * math.exp(-c_1 / I['B']) * math.exp(-0.002 * E1)
        pts2 = 100 * (I['Q'].sum() + G2) / U * math.exp(-c_2 / I['B']) * math.exp(-0.002 * E2)
        # Edge diffs and jump lengths of p2 edges measured in p1
        e1 = set(zip(p1[:-1].tolist(), p1[1:].tolist()))
        e2 = set(zip(p2[:-1].tolist(), p2[1:].tolist()))
        new_e = list(e2 - e1)
        jumps = np.array([abs(pos1[v] - pos1[u]) for u, v in new_e]) if new_e else np.array([0])
        # Smith displacements
        disp2 = np.abs(srk[p2] - np.arange(N))
        # Adjacent pair inversion cost in p2
        Ou, Pv = I['O'][p2[:-1]], I['P'][p2[1:]]
        Ov, Pu = I['O'][p2[1:]], I['P'][p2[:-1]]
        adj_inv = (Ou * Pv - Ov * Pu)
        # Edge jump in Smith order
        sj2 = np.abs(srk[p2[1:]] - srk[p2[:-1]])
        # Overlap with c3 if exists
        ov_str = ''
        if c3:
            o3 = outd / f'{f.stem}.{c3}.1.out'
            if o3.exists():
                p3 = np.array(o3.read_text().split(), dtype=int) - 1
                e3 = set(zip(p3[:-1].tolist(), p3[1:].tolist()))
                # how many edges of p2 (v14_120) are in e1 U e3?
                u13 = e1 | e3
                in_u = len(e2 & u13) / (N - 1)
                in_1 = len(e2 & e1) / (N - 1)
                in_3 = len(e2 & e3) / (N - 1)
                ov_str = f' | p120_in(4s,30s,U)=({in_1:.2f},{in_3:.2f},{in_u:.2f})'
        # Check cost-aware AP vs p2 edge weights
        al = 1.0 / (I['Q'].sum() + G2)
        w = al * I['S'] - 0.002 * I['R']
        big = np.zeros((N + 1, N + 1)); big[:N, :N] = w; np.fill_diagonal(big, -1e9)
        rr, cc = linear_sum_assignment(big, maximize=True)
        ap_e = set((int(r), int(c)) for r, c in zip(rr, cc) if r < N and c < N)
        in_ap1 = len(e1 & ap_e) / (N - 1)
        in_ap2 = len(e2 & ap_e) / (N - 1)
        # Count fraction of p2 edges that are in top-40 / top-64 by pure e_val
        rk_out = []; rk_in = []
        for u, v in zip(p2[:-1], p2[1:]):
            wv = w[u, v]
            rk_out.append(int((w[u] > wv).sum()))
            rk_in.append(int((w[:, v] > wv).sum()))
        rk_out = np.array(rk_out); rk_in = np.array(rk_in)
        # Check Smith-ordered edge rank (excluding huge jumps > 150)
        print(f'{f.stem:28s} d={pts2-pts1:+.3f} (N={N},M={len(I["E"])}) Cs/B={cs/I["B"]:.3f} C2/B={c_2/I["B"]:.3f}')
        print(f'   disp_smith: mean={disp2.mean():.1f} p90={np.percentile(disp2,90):.0f} max={disp2.max()} | edge_srk_jump: med={np.median(sj2):.0f} p90={np.percentile(sj2,90):.0f}')
        print(f'   new_e={len(new_e)}/{N-1} jumps_in_p1: med={np.median(jumps):.0f} p90={np.percentile(jumps,90):.0f} | in_AP: {in_ap1:.2f}->{in_ap2:.2f}{ov_str}')
        print(f'   p2 e_val rk_out: <=40:{(rk_out<40).mean():.2f} <=64:{(rk_out<64).mean():.2f} max={rk_out.max()} | rk_in: <=40:{(rk_in<40).mean():.2f} <=64:{(rk_in<64).mean():.2f} max={rk_in.max()}')


if __name__ == '__main__':
    analyze(ROOT / 'tmp/v15/spool', ROOT / 'tmp/v15/out_spool', 'v14', 'v14_120', 'v14_30', ['sp10', 'ssq'])
    analyze(ROOT / 'tmp/v15/cpool', ROOT / 'tmp/v15/out_cpool', 'v14', 'v14_120', 'v14_30', ['cn10q'])
    analyze(ROOT / 'tmp/v15/pool', ROOT / 'tmp/v15/out_headroom', 'v14', 'v14_30', None, ['o1501_01', 'o1501_09', 'o1501_20', 'o1501_34', 'o1501_36', 'o1501_43', 'o1501_45'])
