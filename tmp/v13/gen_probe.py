import sys, numpy as np
from pathlib import Path
from scipy.optimize import linear_sum_assignment
def write(path, N, L0, B, Q, O, pin, pout, S, R, edges, win):
    with open(path, 'w') as f:
        f.write(f"{N} {L0} {B}\n")
        for i in range(N): f.write(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}\n")
        for i in range(N): f.write(' '.join(f"{x:.3f}" for x in S[i]) + '\n')
        for i in range(N): f.write(' '.join(f"{x:.3f}" for x in R[i]) + '\n')
        f.write(f"{len(edges)}\n")
        for u, v in edges: f.write(f"{u+1} {v+1}\n")
        for l, r in win: f.write(f"{l} {r}\n")
def apub(S):
    N = len(S); W = np.zeros((N+1, N+1)); W[:N, :N] = S; np.fill_diagonal(W, -1e9); W[N, N] = -1e9
    r, c = linear_sum_assignment(-W); return W[r, c].sum()
out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True)
rng = np.random.default_rng(7)
N = 500
for kind in ['rnd', 'plant', 'blocks']:
    if kind == 'rnd':
        S = np.round(rng.uniform(0, 100, (N, N)), 3)
    elif kind == 'plant':
        S = np.round(rng.uniform(0, 60, (N, N)), 3); p = rng.permutation(N)
        for a, b in zip(p[:-1], p[1:]): S[a, b] = round(rng.uniform(85, 100), 3)
    else:  # clustered: within-cluster gains high, across low
        K = 20; g = rng.integers(0, K, N)
        S = np.where(g[:, None] == g[None, :], rng.uniform(40, 100, (N, N)), rng.uniform(0, 50, (N, N))); S = np.round(S, 3)
    np.fill_diagonal(S, 0)
    R = np.zeros((N, N)); Q = np.zeros(N); O = np.zeros(N, int); pin = np.ones(N, int); pout = np.ones(N, int)
    write(out / f'p_{kind}.in', N, 1, 10**15, Q, O, pin, pout, S, R, [], [(1, N)] * N)
    U = 100 * (N - 1); ub = apub(S)
    print(kind, 'AP_UB_points', round(100 * ub / U, 4))
