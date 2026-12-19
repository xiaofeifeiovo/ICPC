#!/usr/bin/env python3
"""Structural comparison between two feasible solutions on an instance.

Usage:
  python3 tmp/v15/helium/decomp.py INSTANCE.in SOL_A.out SOL_B.out
"""
import math, sys
from pathlib import Path
import numpy as np


def load_inst(path):
    toks = Path(path).read_text().split()
    it = iter(toks)
    N = int(next(it)); L0 = int(next(it)); B = int(next(it))
    Q = np.zeros(N); O = np.zeros(N, dtype=np.int64); P = np.zeros(N, dtype=np.int64); Po = np.zeros(N, dtype=np.int64)
    for i in range(N):
        Q[i] = float(next(it)); O[i] = int(next(it)); P[i] = int(next(it)); Po[i] = int(next(it))
    S = np.fromiter((float(next(it)) for _ in range(N * N)), float, N * N).reshape(N, N)
    R = np.fromiter((float(next(it)) for _ in range(N * N)), float, N * N).reshape(N, N)
    M = int(next(it))
    E = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(M)]
    L = np.zeros(N, dtype=int); Rg = np.zeros(N, dtype=int)
    for i in range(N): L[i] = int(next(it)); Rg[i] = int(next(it))
    return N, L0, B, Q, O, P, Po, S, R, E, L, Rg


def load_sol(path):
    return [int(x) - 1 for x in Path(path).read_text().split()]


def stats(inst, pi):
    N, L0, B, Q, O, P, Po, S, R, E, L, Rg = inst
    pos = np.empty(N, dtype=int)
    for k, a in enumerate(pi): pos[a] = k
    smith = sorted(range(N), key=lambda a: (O[a] / P[a], -P[a], a))
    srk = np.empty(N, dtype=int)
    for k, a in enumerate(smith): srk[a] = k
    ctx = int(L0); cost = 0
    for a in pi:
        cost += int(P[a]) * ctx + int(Po[a]) * int(O[a])
        ctx += int(O[a])
    # Smith order cost
    ctx = int(L0); cs = 0
    for a in smith:
        cs += int(P[a]) * ctx + int(Po[a]) * int(O[a])
        ctx += int(O[a])
    edges = [(pi[k], pi[k + 1]) for k in range(N - 1)]
    gs = np.array([S[u, v] for u, v in edges])
    rs = np.array([R[u, v] for u, v in edges])
    G = float(gs.sum()); Rsum = float(rs.sum())
    Qsum = float(Q.sum()); U = Qsum + 100.0 * (N - 1)
    qual = (Qsum + G) / U if U > 0 else 1.0
    pts = 100.0 * qual * math.exp(-cost / B) * math.exp(-0.002 * Rsum)
    # Count inversions relative to Smith
    invs = 0
    for i in range(N):
        si = srk[pi[i]]
        for j in range(i + 1, N):
            if si > srk[pi[j]]: invs += 1
    inv_frac = invs / max(1, N * (N - 1) // 2)
    disp = float(np.abs(pos - srk).mean() / N)
    # Adjacent edge inversions and cost impact
    adj_inv_cost = sum(max(0, int(O[u] * P[v] - O[v] * P[u])) for u, v in edges)
    return dict(
        pts=pts, qual=qual, cb=cost / B, cs_b=cs / B, risk_e=Rsum / max(1, N - 1),
        G=G, Rsum=Rsum, s_min=float(gs.min()), s_med=float(np.median(gs)), s_max=float(gs.max()),
        r_min=float(rs.min()), r_med=float(np.median(rs)), r_max=float(rs.max()),
        inv_frac=inv_frac, disp=disp, adj_inv_cb=adj_inv_cost / B,
        high_s_edges=int((gs >= 80).sum()), low_s_edges=int((gs < 20).sum()),
        edges=set(edges), edge_list=edges, pos=pos, srk=srk,
        s_vals=gs, r_vals=rs,
    )


def compare(inst_p, sol_a, sol_b, name_a='A', name_b='B'):
    inst = load_inst(inst_p)
    N = inst[0]
    a = stats(inst, load_sol(sol_a))
    b = stats(inst, load_sol(sol_b))
    shared = len(a['edges'] & b['edges']) / max(1, N - 1)
    dlog_q = math.log(max(1e-12, b['qual'])) - math.log(max(1e-12, a['qual']))
    dlog_c = -(b['cb'] - a['cb'])
    dlog_r = -0.002 * (b['Rsum'] - a['Rsum'])
    dpts = b['pts'] - a['pts']
    return dict(
        dpts=dpts, shared=shared,
        dlog_q=dlog_q, dlog_c=dlog_c, dlog_r=dlog_r,
        A={k: v for k, v in a.items() if k not in ('edges', 'edge_list', 'pos', 'srk', 's_vals', 'r_vals')},
        B={k: v for k, v in b.items() if k not in ('edges', 'edge_list', 'pos', 'srk', 's_vals', 'r_vals')},
        name_a=name_a, name_b=name_b,
    )


if __name__ == '__main__':
    res = compare(sys.argv[1], sys.argv[2], sys.argv[3])
    print(f"Delta pts (B - A): {res['dpts']:+.6f}   Shared adj edges: {100*res['shared']:.1f}%")
    print(f"  Δlog(qual)  = {res['dlog_q']:+.5f}  ({res['A']['qual']:.5f} -> {res['B']['qual']:.5f})")
    print(f"  Δ(-Cost/B)  = {res['dlog_c']:+.5f}  ({res['A']['cb']:.5f} -> {res['B']['cb']:.5f})")
    print(f"  Δ(-0.002E)  = {res['dlog_r']:+.5f}  (R/e {res['A']['risk_e']:.4f} -> {res['B']['risk_e']:.4f})")
    print(f"  Smith inv%  : {100*res['A']['inv_frac']:.2f}% -> {100*res['B']['inv_frac']:.2f}%  (disp {res['A']['disp']:.3f} -> {res['B']['disp']:.3f})")
    print(f"  S>=80 edges : {res['A']['high_s_edges']} -> {res['B']['high_s_edges']}   S<20: {res['A']['low_s_edges']} -> {res['B']['low_s_edges']}")
    print(f"  G           : {res['A']['G']:.1f} -> {res['B']['G']:.1f}   Rsum: {res['A']['Rsum']:.2f} -> {res['B']['Rsum']:.2f}")
