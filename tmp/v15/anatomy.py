#!/usr/bin/env python3
"""Anatomy of solver outputs on a pool: where the score is lost.

python3 tmp/v15/anatomy.py POOL_DIR OUT_DIR CFG [CFG2 ...]
For each case and kept output OUT_DIR/<case>.<cfg>.1.out, prints:
  Cs/B (unconstrained Smith), Cost/B, quality, R/edge, the mean S of the chosen edges, the
  assignment bound of the edge term (max sum of alpha*S - 2e-3*R over a Hamiltonian-path
  relaxation, alpha = 1/(Q+G) at the solution), and the Kendall-type displacement from Smith order.
"""
import sys, math, numpy as np
from pathlib import Path
from scipy.optimize import linear_sum_assignment


def load(path):
    tok = Path(path).read_text().split(); p = 0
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


def ap_bound(w):
    """Upper bound on the max-weight Hamiltonian path with arc weights w: assignment on N+1 nodes
    (a dummy node closes the path into a cycle at zero weight)."""
    N = len(w); big = np.zeros((N + 1, N + 1)); big[:N, :N] = w
    np.fill_diagonal(big, -1e9)
    r, c = linear_sum_assignment(big, maximize=True)
    return big[r, c].sum()


def main():
    pool, outd, cfgs = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3:]
    print('%-40s %-8s %6s %6s %6s %6s %6s %6s %6s %6s' % ('case', 'cfg', 'pts', 'Cs/B', 'C/B', 'q', 'R/e', 'S/e', 'edgeAP', 'disp'))
    for f in sorted(pool.glob('*.in')):
        I = None
        for cfg in cfgs:
            o = outd / f'{f.stem}.{cfg}.1.out'
            if not o.exists(): continue
            if I is None:
                I = load(f); N = I['N']
                smith = np.array(sorted(range(N), key=lambda a: (I['O'][a] / I['P'][a], -I['P'][a], a)))
                cs = cost(I, smith); U = I['Q'].sum() + 100 * (N - 1)
                srank = np.empty(N, int); srank[smith] = np.arange(N)
            p = np.array(o.read_text().split(), dtype=int) - 1
            c = cost(I, p); G = I['S'][p[:-1], p[1:]].sum(); Er = I['R'][p[:-1], p[1:]].sum()
            qg = I['Q'].sum() + G; q = qg / U
            pts = 100 * q * math.exp(-c / I['B']) * math.exp(-0.002 * Er)
            al = 1.0 / qg
            w = al * I['S'] - 0.002 * I['R']
            ub = ap_bound(w); cur = al * G - 0.002 * Er
            disp = np.abs(srank[p] - np.arange(N)).mean()
            print('%-40s %-8s %6.2f %6.3f %6.3f %6.3f %6.3f %6.1f %6.3f %6.1f' % (
                f.stem[:40], cfg, pts, cs / I['B'], c / I['B'], q, Er / (N - 1), G / (N - 1),
                ub - cur, disp))


if __name__ == '__main__':
    main()
