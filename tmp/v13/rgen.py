# Domain-randomized instance generator: python3 rgen.py OUTDIR COUNT SEED
import sys, json, numpy as np
from pathlib import Path
def cost_of(p, L0, O, pin, pout):
    T = L0 + np.concatenate([[0], np.cumsum(O[p])[:-1]])
    return int((pin[p] * T).sum() + (pout * O).sum())
def mkS(kind, N, rng, perm):
    if kind == 'unif': S = rng.uniform(0, 100, (N, N))
    elif kind == 'low': S = rng.uniform(0, 30, (N, N))
    elif kind == 'sparse':
        S = rng.uniform(0, 10, (N, N)); m = rng.random((N, N)) < rng.choice([0.01, 0.03, 0.1]); S[m] = rng.uniform(50, 100, m.sum())
    elif kind == 'clust':
        K = int(rng.choice([4, 10, 25])); g = rng.integers(0, K, N)
        S = np.where(g[:, None] == g[None, :], rng.uniform(50, 100, (N, N)), rng.uniform(0, 40, (N, N)))
    elif kind == 'lowrank':
        a = rng.normal(0, 1, (N, 3)); b = rng.normal(0, 1, (N, 3)); S = 100 / (1 + np.exp(-(a @ b.T)))
    elif kind == 'roles':
        T = int(rng.choice([4, 6, 8])); t = rng.integers(0, T, N); M = rng.uniform(0, 100, (T, T))
        S = np.clip(M[t][:, t] + rng.normal(0, 8, (N, N)), 0, 100)
    elif kind in ('plant', 'plantc'):
        S = rng.uniform(0, 50, (N, N)); p = perm if kind == 'plantc' else rng.permutation(N)
        S[p[:-1], p[1:]] = rng.uniform(80, 100, N - 1)
    np.fill_diagonal(S, 0); return np.round(S, 3)
def mkR(kind, N, rng, S):
    if kind == 'zero': R = np.zeros((N, N))
    elif kind == 'unif': R = rng.uniform(0, 1, (N, N))
    elif kind == 'corr': R = np.clip(S / 100 * rng.uniform(0.5, 1, (N, N)), 0, 1)
    elif kind == 'anti': R = np.clip(1 - S / 100 + rng.normal(0, .1, (N, N)), 0, 1)
    elif kind == 'sparse':
        R = rng.uniform(0, .05, (N, N)); m = rng.random((N, N)) < .2; R[m] = rng.uniform(.5, 1, m.sum())
    np.fill_diagonal(R, 0); return np.round(R, 3)
def main():
    out = Path(sys.argv[1]); cnt = int(sys.argv[2]); seed = int(sys.argv[3])
    out.mkdir(parents=True, exist_ok=True); rng = np.random.default_rng(seed); meta = []
    for idx in range(cnt):
        N = int(rng.choice([100, 200, 300, 500, 500, 500]))
        sk = rng.choice(['unif', 'low', 'sparse', 'clust', 'lowrank', 'roles', 'plant', 'plantc'])
        rk = rng.choice(['zero', 'unif', 'corr', 'anti', 'sparse'])
        L0 = int(rng.integers(1, 200001)); oscale = int(rng.choice([100, 2000, 50000]))
        O = rng.integers(0, oscale + 1, N); pin = rng.integers(1, int(rng.choice([10, 1000, 10000])) + 1, N); pout = rng.integers(1, 10001, N)
        Q = np.round(rng.uniform(0, rng.choice([1, 20, 100]), N), 3)
        smith = np.argsort(O / pin, kind='stable')
        mix = rng.choice([0.0, 0.05, 0.3, 1.0])  # how far the hidden feasible order is from Smith
        perm = smith.copy(); k = int(mix * N)
        for _ in range(k):
            i, j = rng.integers(0, N, 2); perm[i], perm[j] = perm[j], perm[i]
        if mix == 1.0: perm = rng.permutation(N)
        pos = np.empty(N, int); pos[perm] = np.arange(N)
        dk = rng.choice(['none', 'none', 'sparse', 'dense', 'chains'])
        E = []
        if dk == 'sparse' or dk == 'dense':
            m = int(min(5000, (0.5 if dk == 'sparse' else 8) * N))
            seen = set()
            while len(E) < m:
                a, b = rng.integers(0, N, 2)
                if a == b: continue
                if pos[a] > pos[b]: a, b = b, a
                if (a, b) in seen: continue
                if dk == 'sparse' or abs(pos[a] - pos[b]) < 40: seen.add((a, b)); E.append((a, b))
        elif dk == 'chains':
            L = int(rng.choice([5, 20, 50]))
            for s in range(0, N, L):
                seg = perm[s:s + L]
                for a, b in zip(seg[:-1], seg[1:]): E.append((a, b))
        wk = rng.choice(['none', 'none', 'wide', 'narrow', 'anchors'])
        win = [(1, N)] * N
        if wk in ('wide', 'narrow'):
            w = int(N * (0.3 if wk == 'wide' else 0.05)) + 1
            win = [(max(1, pos[i] + 1 - int(rng.integers(0, w))), min(N, pos[i] + 1 + int(rng.integers(0, w)))) for i in range(N)]
        elif wk == 'anchors':
            for i in rng.choice(N, N // 10, replace=False): win[i] = (pos[i] + 1, pos[i] + 1)
        S = mkS(sk, N, rng, perm); R = mkR(rk, N, rng, S)
        c0 = cost_of(perm, L0, O, pin, pout); slack = float(rng.choice([0.0, 0.02, 0.2, 1.0, 5.0]))
        B = min(10**15, int(c0 * (1 + slack)) + 1)
        name = f"r{seed}_{idx:02d}_n{N}_{sk}_{rk}_{dk}_{wk}_s{slack:g}_m{mix:g}"
        with open(out / f"{name}.in", 'w') as f:
            f.write(f"{N} {L0} {B}\n")
            f.write(''.join(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}\n" for i in range(N)))
            f.write('\n'.join(' '.join(f"{x:.3f}".rstrip('0').rstrip('.') for x in row) for row in S) + '\n')
            f.write('\n'.join(' '.join(f"{x:.3f}".rstrip('0').rstrip('.') for x in row) for row in R) + '\n')
            f.write(f"{len(E)}\n" + ''.join(f"{a+1} {b+1}\n" for a, b in E))
            f.write(''.join(f"{l} {r}\n" for l, r in win))
        meta.append(name)
    print(len(meta))
main()
