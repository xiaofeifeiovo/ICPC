#!/usr/bin/env python3
"""Structure hypotheses for the online F2/F3 families. usage: hyp.py OUT SEED COPIES POSLIST HYP..."""
import sys, os
from pathlib import Path
sys.path.insert(0, str(Path("tmp/v18_plan").resolve()))
import numpy as np, strat_gen as g
out = Path(sys.argv[1]); seed = int(sys.argv[2]); copies = int(sys.argv[3]); poss = [int(x) for x in sys.argv[4].split(",")]
out.mkdir(parents=True, exist_ok=True)
W0, D0, C0 = g.sample_windows, g.sample_dag, g.sample_costs_and_budget
def win_h(lo, hi):
    def f(rng, N, pos, kind, asym):
        if kind != "med": return W0(rng, N, pos, kind, asym)
        for _ in range(50):
            h = rng.uniform(lo, hi); w = []
            for i in range(N):
                p = int(pos[i]) + 1; w.append((max(1, p - int(rng.integers(0, int(h * N) + 1))), min(N, p + int(rng.integers(0, int(h * N) + 1)))))
            a = sum(r - l + 1 for l, r in w) / N / N
            if a > 0.3: return w, a, sum(l == r for l, r in w)
        return None
    return f
def win_fix(rng, N, pos, kind, asym):
    if kind != "med": return W0(rng, N, pos, kind, asym)
    h = int(rng.uniform(0.17, 0.25) * N); w = [(max(1, int(p) + 1 - h), min(N, int(p) + 1 + h)) for p in pos]
    return w, sum(r - l + 1 for l, r in w) / N / N, 0
def dag_chains(rng, N, pos, m_rng, ch_rng, lp, ls):
    inv = np.argsort(pos); E = set(); cover = max(1, int(round(rng.uniform(*m_rng))))
    for _ in range(cover):
        ln = rng.integers(max(3, ch_rng[0] // (1 if cover == 1 else 3)), max(5, ch_rng[1] // (1 if cover == 1 else 3)))
        lab = rng.integers(0, max(1, N // ln), N); last = {}
        for k in range(N):
            u = int(inv[k]); c = int(lab[u])
            if c in last: E.add((last[c], u))
            last[c] = u
    E = list(E)[:5000]; return E, g.longest_chain(N, E), len(E) / N, False
def dag_chains2(rng, N, pos, m_rng, ch_rng, lp, ls):
    # disjoint chains, longest one inside ch_rng
    inv = np.argsort(pos); cover = max(1, int(round(rng.uniform(*m_rng))))
    for _ in range(400):
        E = set()
        for _ in range(cover):
            ln = rng.uniform(2.5, ch_rng[1] * 0.8) / cover ** 0.5; lab = rng.integers(0, max(1, int(N / ln)), N); last = {}
            for k in range(N):
                u = int(inv[k]); c = int(lab[u])
                if c in last: E.add((last[c], u))
                last[c] = u
        E = list(E)[:5000]; lc = g.longest_chain(N, E)
        if ch_rng[0] <= lc < ch_rng[1] and 0.5 <= len(E) / N / (1 if cover == 1 else 1.5): return E, lc, len(E) / N, False
    return None
def cost_wrap(kind):
    def f(rng, N, tlo, thi, clo, chi, slo, shi):
        if kind == "noise":
            r = C0(rng, N, tlo, thi, clo, chi, slo, shi)
            if r is None: return None
            L0, O, P, Po, sm, B, cs, cr = r; rk = np.empty(N); rk[sm] = np.arange(N); z = rng.normal(0, 1, N); best = sm
            for a in np.linspace(0.02, 1.5, 60):
                q = np.argsort(rk + a * N * z, kind="stable")
                if g.compute_cost(q, L0, O, P, Po) > B * rng.uniform(0.97, 1): break
                best = q
            return L0, O, P, Po, best, B, cs, cr
        for _ in range(4000):
            L0 = int(rng.integers(1, 200001)); O = np.minimum(50000, np.maximum(1, np.exp(rng.normal(np.log(rng.choice([50, 500, 3000])), 1.2, N)).astype(int)))
            tier = rng.integers(1, 10001, int(rng.integers(3, 8))); P = tier[rng.integers(0, len(tier), N)]; Po = np.minimum(10000, P * int(rng.integers(1, 6)))
            sm = np.array(sorted(range(N), key=lambda a: (O[a] / P[a], -P[a], a))); cs = g.compute_cost(sm, L0, O, P, Po); cr = g.compute_cost(sm[::-1], L0, O, P, Po)
            if cr <= cs: continue
            B = int(cs + 10.0 ** rng.uniform(tlo, thi) * (cr - cs))
            if clo <= cs / B < chi and slo <= (cr - cs) / B < shi: return L0, O, P, Po, sm, B, cs, cr
        return None
    return f
SW = g.PROFILES["cal"]["perm_swaps"]
H = {"A": {}, "B": dict(w=win_h(0.33, 0.38)), "C": dict(w=win_fix), "D": dict(c=cost_wrap("noise"), s=(0.0,)), "E": dict(d=dag_chains), "G": dict(c=cost_wrap("tier")),
     "J": dict(s=(2.0,)), "K": dict(s=(2.0,), w=win_h(0.33, 0.38)), "L": dict(s=(2.0,), d=dag_chains), "N": dict(s=(2.0,), d=dag_chains2, w=win_h(0.33, 0.45)), "M": dict(s=(2.0,), d=dag_chains, w=win_h(0.33, 0.38))}
for hi, h in enumerate(sys.argv[5:]):
    c = H[h]; g.sample_windows = c.get("w", W0); g.sample_dag = c.get("d", D0); g.sample_costs_and_budget = c.get("c", C0)
    prof = dict(g.PROFILES["cal"]); prof["perm_swaps"] = c.get("s", SW)
    for cp in range(copies):
        for sp in g.POS_SPECS:
            if sp["pos"] not in poss: continue
            rng = np.random.default_rng([seed, cp, sp["pos"]]); r = None
            for _ in range(10):
                r = g.build_instance(rng, sp, prof)
                if r: break
            if not r: print("skip", h, cp, sp["pos"]); continue
            f = r[1]; g.write_instance(out / f"{h}_c{cp}_p{sp['pos']:02d}_{sp['stratum']}_n{f['N']}.in", r[0])
            if cp == 0: print(h, sp["pos"], {k: f[k] for k in ("M_over_N", "chain", "avg_win_frac", "planted_cb", "planted_smith_disp")}, flush=True)
