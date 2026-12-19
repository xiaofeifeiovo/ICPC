#!/usr/bin/env python3
"""Candidate generators for the sparse high-gain F1 tests (online 6, 19: symmetric S, Q/U >= 0.32;
online 10, 23: asymmetric S, Q/U < 0.02). All share the F1 structure of ogen.py (wide windows,
M 0.5-1.5N, log10 t in [-0.7, 0), Cs/B in [0.5, 0.75), (Cr-Cs)/B in [1, 2.5)).

python3 tmp/v15/sgen.py OUTDIR PER_VARIANT SEED [VARIANTS]
Variants (S kind, Q kind):
  pc0   planted path along the hidden near-Smith order (background U(0,30), path U(80,100)), Q = 0
  sp10  sparse: background U(0,10), 10% of entries U(50,100), Q = 0
  sp20  same with 20%
  loc0  sparse but local: entries whose hidden-order distance is <= 20 are high with probability 0.3, Q = 0
  geo0  symmetric distance-decay (points in the unit square), Q = 0
  geoq  geo with Q ~ U(5,100)        (online 6, 19 candidate)
  ssq   symmetric sparse 10%, Q ~ U(5,100)
  cn10q, cn25q  R = clip(S/100 + N(0, sigma)), sigma 0.10 / 0.25, Q ~ U(5,100)   (online 13 candidates)
  mx50q, mx30q  R = a S/100 + (1-a) U(0,1), a 0.5 / 0.3
  cmq           R = S/100 * U(0.5,1) (ogen.py 'corr')
Online targets (from tmp/v14/sprobe/README.md): S mean <= 35 and row max - mean >= 65 on all four;
q 0.83-0.84 / R per edge 0.18-0.20 / Cost/B 0.66-0.70 on 10, 23; q 0.85-0.87 / R 0.10-0.15 / Cost/B
0.68-0.72 on 6, 19.
"""
import sys, numpy as np
from pathlib import Path

src = (Path(__file__).resolve().parents[1] / 'v14' / 'sprobe' / 'ogen.py').read_text()
src = src[:src.rindex('\nmain()')]
G = {}
exec(compile(src, 'ogen.py', 'exec'), G)
cost, costs_and_budget, write = G['cost'], G['costs_and_budget'], G['write']

VARS = ['pc0', 'sp10', 'sp20', 'loc0', 'geo0', 'geoq', 'ssq']
# test-13 candidates: S ~ U(0,100), Q ~ U(5,100), R coupled to S (online: corr > 0.15, R mean 0.35-0.7)
RVARS = {'cn10q': ('n', 0.10), 'cn25q': ('n', 0.25), 'mx50q': ('m', 0.5), 'mx30q': ('m', 0.3), 'cmq': ('c', 0)}


def mkS(v, N, rng, perm, pos):
    if v == 'pc0':
        S = rng.uniform(0, 30, (N, N)); S[perm[:-1], perm[1:]] = rng.uniform(80, 100, N - 1)
    elif v in ('sp10', 'sp20', 'ssq'):
        d = {'sp10': 0.1, 'sp20': 0.2, 'ssq': 0.1}[v]
        S = rng.uniform(0, 10, (N, N)); m = rng.random((N, N)) < d; S[m] = rng.uniform(50, 100, m.sum())
        if v == 'ssq': S = np.maximum(S, S.T)
    elif v == 'loc0':
        S = rng.uniform(0, 10, (N, N)); dd = np.abs(pos[:, None] - pos[None, :])
        m = (dd <= 20) & (rng.random((N, N)) < 0.3); S[m] = rng.uniform(50, 100, m.sum())
    else:
        x = rng.random((N, 2)); d = np.sqrt(((x[:, None, :] - x[None, :, :]) ** 2).sum(-1))
        S = 100 * np.exp(-d / rng.uniform(0.06, 0.15))
    np.fill_diagonal(S, 0); return np.round(S, 3)


def build(rng, v, N):
    r = costs_and_budget(rng, N, -0.7, 0, 0.5, 0.75, 1.0, 2.5)
    if r is None: return None
    L0, O, P, Po, smith, B = r
    perm = smith.copy()
    for _ in range(int(rng.choice([0.02, 0.1, 0.3]) * N)):
        i, j = rng.integers(0, N, 2); q = perm.copy(); q[i], q[j] = q[j], q[i]
        if cost(q, L0, O, P, Po) <= B: perm = q
    pos = np.empty(N, int); pos[perm] = np.arange(N)
    m = int(rng.uniform(0.6, 1.4) * N); loc = bool(rng.random() < 0.5); E, seen = [], set()
    while len(E) < m:
        a, b = (int(x) for x in rng.integers(0, N, 2))
        if a == b: continue
        if pos[a] > pos[b]: a, b = b, a
        if (a, b) in seen or (loc and pos[b] - pos[a] > max(40, N // 5)): continue
        seen.add((a, b)); E.append((a, b))
    h = float(rng.uniform(0.95, 1.0))
    win = [(max(1, pos[i] + 1 - int(rng.integers(0, int(h * N) + 1))),
            min(N, pos[i] + 1 + int(rng.integers(0, int(h * N) + 1)))) for i in range(N)]
    if v in RVARS:
        S = np.round(rng.uniform(0, 100, (N, N)), 3); np.fill_diagonal(S, 0)
        k, a = RVARS[v]; s01 = S / 100
        if k == 'n': R = s01 + rng.normal(0, a, (N, N))
        elif k == 'm': R = a * s01 + (1 - a) * rng.uniform(0, 1, (N, N))
        else: R = s01 * rng.uniform(0.5, 1, (N, N))
        R = np.round(np.clip(R, 0, 1), 3)
    else:
        S = mkS(v, N, rng, perm, pos)
        R = np.round(rng.uniform(0, 1, (N, N)), 3)
    Q = np.round(rng.uniform(5, 100, N), 3) if v.endswith('q') else np.zeros(N)
    np.fill_diagonal(R, 0)
    return (N, L0, B, Q, O, P, Po, S, R, E, win)


def main():
    out = Path(sys.argv[1]); cnt = int(sys.argv[2]); seed = int(sys.argv[3])
    vs = sys.argv[4].split(',') if len(sys.argv) > 4 else VARS
    out.mkdir(parents=True, exist_ok=True); rng = np.random.default_rng(seed)
    for v in vs:
        made = 0
        while made < cnt:
            N = 500 if v in RVARS else int(rng.choice([500, 500, 325]))
            r = build(rng, v, N)
            if r is None: continue
            write(out / f"s{seed}_{made}_{v}_n{N}.in", r); made += 1


main()
