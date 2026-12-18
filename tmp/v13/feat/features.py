# Instance features matching the probe encodings (and a few extra) for local cases.
# Usage: python3 features.py OUT.json FILE.in ...
import sys, json
import numpy as np
from scipy.optimize import linear_sum_assignment

def feats(path):
    tok = open(path).read().split(); p = 0
    def nx():
        nonlocal p; p += 1; return tok[p - 1]
    N = int(nx()); L0 = int(nx()); B = int(nx())
    Q = np.zeros(N); O = np.zeros(N, dtype=np.int64); Pin = np.zeros(N, dtype=np.int64); Pout = np.zeros(N, dtype=np.int64)
    for i in range(N):
        Q[i] = float(nx()); O[i] = int(nx()); Pin[i] = int(nx()); Pout[i] = int(nx())
    S = np.array(tok[p:p + N * N], dtype=float).reshape(N, N); p += N * N
    R = np.array(tok[p:p + N * N], dtype=float).reshape(N, N); p += N * N
    M = int(nx()); p += 2 * M
    lr = np.array(tok[p:p + 2 * N], dtype=int).reshape(N, 2)
    def cost(ordr):
        ctx = L0; c = 0
        for a in ordr: c += int(Pin[a]) * ctx + int(Pout[a]) * int(O[a]); ctx += int(O[a])
        return c
    import functools
    ordr = sorted(range(N), key=functools.cmp_to_key(lambda a, b: -1 if O[a] * Pin[b] < O[b] * Pin[a] else (1 if O[a] * Pin[b] > O[b] * Pin[a] else 0)))
    cs = cost(ordr); cr = cost(ordr[::-1])
    t = (B - cs) / (cr - cs) if cr > cs else 1e9
    g = 0.0
    if N > 1:
        W = np.zeros((N + 1, N + 1)); W[:N, :N] = S; np.fill_diagonal(W, -1e9)
        r, c = linear_sum_assignment(W, maximize=True); g = W[r, c].sum()
    U = Q.sum() + 100 * (N - 1)
    qub = (Q.sum() + g) / U if U > 0 else 1.0
    off = ~np.eye(N, dtype=bool)
    width = (lr[:, 1] - lr[:, 0] + 1)
    return dict(N=N, M=M, t=t, qub=qub, cs_b=cs / B if B else 1.0, q0=Q.sum() / U if U else 1.0,
                pinned=int((width == 1).sum()), wmean=float(width.mean()) / N,
                sdens=float((S[off] > 0).mean()) if N > 1 else 0, rdens=float((R[off] > 0).mean()) if N > 1 else 0,
                smean=float(S[off].mean()) if N > 1 else 0, rmean=float(R[off].mean()) if N > 1 else 0,
                fixed_cost=float((Pout * O).sum()) / B if B else 0, l0frac=float(L0 * Pin.sum()) / B if B else 0)

out = {}
for f in sys.argv[2:]:
    import os
    out[os.path.basename(f)[:-3]] = feats(f)
json.dump(out, open(sys.argv[1], 'w'), indent=0)
print(len(out))
