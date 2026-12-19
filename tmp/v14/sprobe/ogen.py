# Online-like instance generator from the gen-4 probe readings:
#   python3 ogen.py OUTDIR COUNT SEED [FAMILIES]      FAMILIES: comma list of F1, F1s, F2, F3 (default: online weights)
# Decoded online features (s1-s4, see README.md): three families.
#   F1 (11/25: tests 1 2 6 10 11 13 14 15 19 23 24): mean window width > 0.6N, M in (0.5N, 1.5N],
#       log10 t in [-0.7, 0), Cs/B in [0.5, 0.75). S uniform-like on 7; sparse high-value S on 6, 19 (F1s);
#       Q ~ 0 plus sparse S on 10, 23.
#   F2 (10/25: tests 3 4 7 8 9 16 17 20 21 22): width in (0.3N, 0.6N] (anchors on 7, 20), M in (0.5N, 4N],
#       log10 t in [-1.3, -0.7), Cs/B in [0.75, 0.96). S uniform-like, narrower row range on 9, 22.
#   F3 (4/25: tests 5 12 18 25): width in (0.3N, 0.6N], M in (4N, 5000], log10 t in [-2, -1.3), Cs/B >= 0.88.
#   Q/U >= 0.32 except on 10, 23. t = (B - Cs) / (Cr - Cs), Cs and Cr the Smith and reverse-Smith costs.
#   R (probe s5): mean in (0.35, 0.7], row minimum < 0.02, uncorrelated with S on 21 tests (R ~ U(0,1));
#   mean <= 0.35 on 8, 21 (the two F2 tests with M in (1.5N, 4N]); corr(S, R) > 0.15 on 13 (F1);
#   S symmetric (corr(S_ij, S_ji) > 0.35) on 6, 19, the sparse high-gain F1 tests.
#   Longest chain (probe s7): 6-15 vertices on F1, 6-80 on F2, 36-180 on F3. (Cr - Cs)/B in [1, 2.5) except
#   [0.3, 1) on 4, 17, 12, 25.
import sys, numpy as np
from pathlib import Path

FAM = {  # N values of the online tests in each family (mode-1 bin centres)
    'F1': [325, 400, 500, 500, 261, 500, 389, 484, 325, 500, 123],
    'F2': [500, 356, 123, 325, 400, 198, 420, 60, 356, 441],
    'F3': [452, 452, 500, 484],
}
WEIGHTS = [('F1', 7), ('F1s', 2), ('F1q', 2), ('F2', 10), ('F3', 4)]


def mkS(kind, N, rng, perm):
    if kind == 'unif': S = rng.uniform(0, 100, (N, N))
    elif kind == 'mid': S = rng.uniform(25, 75, (N, N))          # row max - mean in [10, 45)
    elif kind == 'geo':  # symmetric: points in the unit square, gain decays with distance
        x = rng.random((N, 2)); d = np.sqrt(((x[:, None, :] - x[None, :, :]) ** 2).sum(-1))
        S = 100 * np.exp(-d / rng.uniform(0.06, 0.15))
    elif kind == 'symsparse':
        S = rng.uniform(0, 10, (N, N)); m = rng.random((N, N)) < rng.choice([0.01, 0.03, 0.1]); S[m] = rng.uniform(50, 100, m.sum())
        S = np.maximum(S, S.T)
    elif kind == 'sparse':
        S = rng.uniform(0, 10, (N, N)); m = rng.random((N, N)) < rng.choice([0.01, 0.03, 0.1]); S[m] = rng.uniform(50, 100, m.sum())
    else:  # plant / plantc: low background, one high-gain Hamiltonian path
        S = rng.uniform(0, 30, (N, N)); p = perm if kind == 'plantc' else rng.permutation(N)
        S[p[:-1], p[1:]] = rng.uniform(80, 100, N - 1)
    np.fill_diagonal(S, 0); return np.round(S, 3)


def mkR(kind, N, rng, S):
    if kind == 'zero': R = np.zeros((N, N))
    elif kind == 'unif': R = rng.uniform(0, 1, (N, N))
    elif kind == 'low': R = rng.uniform(0, 0.5, (N, N))
    elif kind == 'corr': R = np.clip(S / 100 * rng.uniform(0.5, 1, (N, N)), 0, 1)
    elif kind == 'anti': R = np.clip(1 - S / 100 + rng.normal(0, .1, (N, N)), 0, 1)
    else:
        R = rng.uniform(0, .05, (N, N)); m = rng.random((N, N)) < .2; R[m] = rng.uniform(.5, 1, m.sum())
    np.fill_diagonal(R, 0); return np.round(R, 3)


def cost(p, L0, O, P, Po):
    T = L0 + np.concatenate([[0], np.cumsum(O[p])[:-1]])
    return int((P[p] * T).sum() + (Po * O).sum())


def costs_and_budget(rng, N, tlo, thi, clo, chi, slo, shi):
    """Draw cost data and B so that log10 t in [tlo, thi), Cs/B in [clo, chi) and (Cr-Cs)/B in [slo, shi).
    Returns None on failure."""
    for _ in range(600):
        L0 = int(rng.integers(1, 200001)); O = rng.integers(0, int(rng.choice([100, 2000, 50000])) + 1, N)
        P = rng.integers(1, int(rng.choice([10, 1000, 10000])) + 1, N); Po = rng.integers(1, int(rng.choice([10, 1000, 10000])) + 1, N)
        smith = np.array(sorted(range(N), key=lambda a: (O[a] / P[a], -P[a], a)))  # O[a] P[c] < O[c] P[a]
        cs, cr = cost(smith, L0, O, P, Po), cost(smith[::-1], L0, O, P, Po)
        if cr <= cs: continue
        t = 10 ** rng.uniform(tlo, thi); B = int(cs + t * (cr - cs))
        if B >= 1 and clo <= cs / B < chi and slo <= (cr - cs) / B < shi: return L0, O, P, Po, smith, B
    return None


def build(rng, fam, N):
    unif = fam in ('F1', 'F2')
    tl, cl = {'F1': ((-0.7, 0), (0.5, 0.75)), 'F2': ((-1.3, -0.7), (0.75, 0.96)), 'F3': ((-2, -1.3), (0.88, 1.0))}[fam[:2]]
    # (Cr-Cs)/B from probe s7: [1, 2.5) on all F1 and most F2, [0.3, 1) on 4, 17 (F2) and 12, 25 (F3)
    sp = (0.3, 1.0) if rng.random() < {'F1': 0.0, 'F2': 0.2, 'F3': 0.5}[fam[:2]] else (1.0, 2.5)
    r = costs_and_budget(rng, N, *tl, *cl, *sp)
    if r is None: return None
    L0, O, P, Po, smith, B = r
    # hidden feasible order: Smith with random transpositions, kept only while its cost stays within B
    perm = smith.copy()
    for _ in range(int(rng.choice([0.02, 0.1, 0.3]) * N)):
        i, j = rng.integers(0, N, 2); q = perm.copy(); q[i], q[j] = q[j], q[i]
        if cost(q, L0, O, P, Po) <= B: perm = q
    pos = np.empty(N, int); pos[perm] = np.arange(N)
    if fam == 'F3': md = float(rng.choice([6.0, 12.0]))
    elif fam == 'F2': md = float(rng.choice([0.6, 0.8, 1.0, 1.2, 1.4, 1.0, 1.2, 1.4, 3.0, 3.0]))
    else: md = float(rng.uniform(0.6, 1.4))
    m = int(min(5000, md * N, N * (N - 1) // 2)); loc = bool(rng.random() < 0.5); E, seen = [], set()
    while len(E) < m:
        a, b = (int(x) for x in rng.integers(0, N, 2))
        if a == b: continue
        if pos[a] > pos[b]: a, b = b, a
        if (a, b) in seen or (loc and pos[b] - pos[a] > max(40, N // 5)): continue
        seen.add((a, b)); E.append((a, b))
    h = float(rng.uniform(0.95, 1.0)) if fam.startswith('F1') else float(rng.uniform(0.4, 0.65))
    win = [(max(1, pos[i] + 1 - int(rng.integers(0, int(h * N) + 1))),
            min(N, pos[i] + 1 + int(rng.integers(0, int(h * N) + 1)))) for i in range(N)]
    anch = fam == 'F2' and rng.random() < 0.2
    if anch:
        for i in rng.choice(N, max(3, N // 10), replace=False): win[i] = (pos[i] + 1, pos[i] + 1)
    if fam == 'F1s': sk = str(rng.choice(['geo', 'symsparse']))
    elif fam == 'F1q': sk = str(rng.choice(['sparse', 'plant']))
    elif fam == 'F2' and rng.random() < 0.2: sk = 'mid'
    else: sk = 'unif'
    Q = np.zeros(N) if fam == 'F1q' else np.round(rng.uniform(5, 100, N), 3)
    rk = 'low' if (fam == 'F2' and md > 1.5) else ('corr' if (fam == 'F1' and rng.random() < 1 / 7) else 'unif')
    S = mkS(sk, N, rng, perm); R = mkR(rk, N, rng, S)
    tag = f"{fam}_n{N}_{sk}_{rk}_m{md:.2g}{'L' if loc else 'G'}{'_anch' if anch else ''}"
    return tag, (N, L0, B, Q, O, P, Po, S, R, E, win)


def write(path, inst):
    N, L0, B, Q, O, P, Po, S, R, E, win = inst
    with open(path, 'w') as f:
        f.write(f"{N} {L0} {B}\n")
        f.write(''.join(f"{Q[i]:.3f} {O[i]} {P[i]} {Po[i]}\n" for i in range(N)))
        f.write('\n'.join(' '.join(f"{x:.3f}".rstrip('0').rstrip('.') for x in row) for row in S) + '\n')
        f.write('\n'.join(' '.join(f"{x:.3f}".rstrip('0').rstrip('.') for x in row) for row in R) + '\n')
        f.write(f"{len(E)}\n" + ''.join(f"{a+1} {b+1}\n" for a, b in E))
        f.write(''.join(f"{l} {r}\n" for l, r in win))


def main():
    out = Path(sys.argv[1]); cnt = int(sys.argv[2]); seed = int(sys.argv[3])
    fams = sys.argv[4].split(',') if len(sys.argv) > 4 else None
    out.mkdir(parents=True, exist_ok=True); rng = np.random.default_rng(seed); made = 0
    names, w = zip(*WEIGHTS)
    while made < cnt:
        fam = str(rng.choice(fams)) if fams else str(rng.choice(names, p=np.array(w) / sum(w)))
        N = int(rng.choice(FAM[fam[:2]]))
        r = build(rng, fam, N)
        if r is None: continue
        write(out / f"o{seed}_{made:02d}_{r[0]}.in", r[1]); made += 1
    print(made)


main()
