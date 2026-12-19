#!/usr/bin/env python3
"""Compute rigorous upper bounds and structural features for tmp/v15/pool/.

Outputs:
  tmp/v15/helium/bounds.json
"""
import json, math, time
from pathlib import Path
import numpy as np
from scipy.optimize import linear_sum_assignment

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')
POOL = ROOT / 'tmp' / 'v15' / 'pool'
OUT = ROOT / 'tmp' / 'v15' / 'helium' / 'bounds.json'


def parse_instance(path):
    toks = path.read_text().split()
    it = iter(toks)
    N = int(next(it))
    L0 = int(next(it))
    B = int(next(it))
    Q = np.zeros(N, dtype=np.float64)
    O = np.zeros(N, dtype=np.int64)
    P = np.zeros(N, dtype=np.int64)
    Po = np.zeros(N, dtype=np.int64)
    for i in range(N):
        Q[i] = float(next(it))
        O[i] = int(next(it))
        P[i] = int(next(it))
        Po[i] = int(next(it))
    S = np.fromiter((float(next(it)) for _ in range(N * N)), dtype=np.float64, count=N * N).reshape(N, N)
    R = np.fromiter((float(next(it)) for _ in range(N * N)), dtype=np.float64, count=N * N).reshape(N, N)
    M = int(next(it))
    edges = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(M)]
    L = np.zeros(N, dtype=np.int64)
    Rg = np.zeros(N, dtype=np.int64)
    for i in range(N):
        L[i] = int(next(it))
        Rg[i] = int(next(it))
    return N, L0, B, Q, O, P, Po, S, R, edges, L, Rg


def propagate_and_closure(N, edges, L, Rg):
    adj = np.zeros((N, N), dtype=bool)
    for u, v in edges:
        if u != v:
            adj[u, v] = True
    # Transitive closure (Floyd-Warshall bit-packed via numpy rows)
    tc = adj.copy()
    for k in range(N):
        col = tc[:, k]
        if col.any():
            tc[col] |= tc[k]
    # Window tightening along DAG
    L = L.copy()
    Rg = Rg.copy()
    # Topological order
    indeg = adj.sum(axis=0).astype(int)
    q = [i for i in range(N) if indeg[i] == 0]
    topo = []
    out_lst = [np.flatnonzero(adj[i]).tolist() for i in range(N)]
    in_lst = [np.flatnonzero(adj[:, i]).tolist() for i in range(N)]
    while q:
        u = q.pop()
        topo.append(u)
        for v in out_lst[u]:
            indeg[v] -= 1
            if indeg[v] == 0:
                q.append(v)
    # Longest path length (vertices)
    dp_len = np.ones(N, dtype=int)
    for u in topo:
        for v in out_lst[u]:
            if dp_len[u] + 1 > dp_len[v]:
                dp_len[v] = dp_len[u] + 1
    max_chain = int(dp_len.max())
    # Tight bounds from precedence counts
    for _ in range(5):
        changed = False
        for u in topo:
            nl = int(tc[:, u].sum()) + 1
            if nl > L[u]:
                L[u] = nl; changed = True
            for v in out_lst[u]:
                if L[u] + 1 > L[v]:
                    L[v] = L[u] + 1; changed = True
        for u in reversed(topo):
            nr = N - int(tc[u, :].sum())
            if nr < Rg[u]:
                Rg[u] = nr; changed = True
            for v in out_lst[u]:
                if Rg[v] - 1 < Rg[u]:
                    Rg[u] = Rg[v] - 1; changed = True
        if not changed:
            break
    # Transitive reduction: u ->* w ->* v forbids adjacent (u, v)
    has_mid = (tc.astype(np.int16) @ tc.astype(np.int16)) > 0
    return tc, has_mid, L, Rg, max_chain


def smith_cost_val(N, L0, O, P, Po):
    idx = sorted(range(N), key=lambda a: (O[a] / P[a], -P[a], a))
    def calc(order):
        ctx = int(L0); c = 0
        for a in order:
            c += int(P[a]) * ctx + int(Po[a]) * int(O[a])
            ctx += int(O[a])
        return c
    return calc(idx), calc(idx[::-1])


def solve_ap(W, allow):
    # W is (N, N) float64 to MAXIMIZE on legal edges (u, v), plus dummy node N.
    N = W.shape[0]
    INF = 1e12
    C = np.full((N + 1, N + 1), INF, dtype=np.float64)
    # Use shift so legal edges are strictly negative relative to INF
    C[:N, :N] = np.where(allow, -W, INF)
    # Dummy node row/col set by caller via allow_start/allow_end passed in W? Keep separate helper below.
    return C


def ap_path_max(W, allow, allow_start, allow_end):
    N = W.shape[0]
    BIG = 1e9
    C = np.full((N + 1, N + 1), BIG, dtype=np.float64)
    C[:N, :N] = np.where(allow, -W, BIG)
    C[N, :N] = np.where(allow_start, 0.0, BIG)
    C[:N, N] = np.where(allow_end, 0.0, BIG)
    C[N, N] = BIG
    r, c = linear_sum_assignment(C)
    vals = C[r, c]
    if (vals >= BIG * 0.5).any():
        return None
    return -float(vals.sum())


def analyze_case(path):
    N, L0, B, Q, O, P, Po, S, R, edges, L, Rg = parse_instance(path)
    tc, has_mid, Lp, Rp, max_chain = propagate_and_closure(N, edges, L, Rg)
    Cs, Cr = smith_cost_val(N, L0, O, P, Po)
    Qsum = float(Q.sum())
    U = Qsum + 100.0 * (N - 1)

    # Legal adjacent arcs (u, v)
    allow = ~np.eye(N, dtype=bool)
    allow &= ~tc.T          # cannot place u right before v if v ->* u
    allow &= ~has_mid       # cannot place u right before v if u ->* w ->* v
    # window check: exists k in [1, N-1] with k in [Lp[u], Rp[u]] and k+1 in [Lp[v], Rp[v]]
    # i.e. max(Lp[u], Lp[v]-1) <= min(Rp[u], Rp[v]-1) and both in [1, N-1]
    lo = np.maximum(Lp[:, None], Lp[None, :] - 1)
    hi = np.minimum(Rp[:, None], Rp[None, :] - 1)
    allow &= (lo <= hi) & (lo <= N - 1) & (hi >= 1)
    allow_start = (Lp == 1)
    allow_end = (Rp == N)

    # Forced pairwise order: u ->* v or Rp[u] < Lp[v]
    forced = tc | (Rp[:, None] < Lp[None, :])
    np.fill_diagonal(forced, False)
    # Pairwise Smith inversion penalty: O[u]*P[v] - O[v]*P[u] when u before v
    # Use float64 safely (check max <= 5e10? Wait O <= 5e4, P <= 1e4 -> O*P <= 5e8, exact in int64 and float64)
    inv_mat = np.maximum(0, O[:, None] * P[None, :] - O[None, :] * P[:, None]).astype(np.int64)
    dag_win_extra = int(inv_mat[forced].sum())
    C_lb = Cs + dag_win_extra
    adj_inv = np.where(forced, 0, inv_mat).astype(np.float64)

    # Separate bounds
    max_G = ap_path_max(S, allow, allow_start, allow_end)
    min_negR = ap_path_max(-R, allow, allow_start, allow_end)
    ub_qual = (Qsum + max_G) / U if U > 0 else 1.0
    ub_risk_fac = math.exp(-0.002 * (-min_negR))
    ub_cost_fac_smith = math.exp(-Cs / B)
    ub_cost_fac_dag = math.exp(-C_lb / B)

    # Tighter cost LB using assignment relaxation on adj_inv:
    # min sum adj_inv(u,v) over legal Hamiltonian paths -> add to C_lb
    min_adj_inv = -ap_path_max(-adj_inv, allow, allow_start, allow_end)
    C_lb_ap = C_lb + min_adj_inv

    # Joint upper bound via concave tangent: ln(q) <= ln(x0) - 1 + q / x0
    # 1) Smith-cost only (like gemini_headroom)
    # 2) DAG+win+adj_inv cost-aware (rigorous!)
    def opt_joint(use_cost_aware):
        base_c = C_lb if use_cost_aware else Cs
        inv_term = (adj_inv / B) if use_cost_aware else 0.0
        def eval_x0(x0):
            w = (S / (U * x0)) - 0.002 * R - inv_term
            ap = ap_path_max(w, allow, allow_start, allow_end)
            val = math.log(x0) - 1.0 + (Qsum / (U * x0)) + ap - (base_c / B)
            return 100.0 * math.exp(val)
        xs = np.linspace(max(0.05, Qsum / U + 0.01), min(1.0, ub_qual + 0.01), 15)
        best_x = min(xs, key=eval_x0)
        best_v = eval_x0(best_x)
        # Golden section refinement
        idx = int(np.argmin([eval_x0(x) for x in xs]))
        a = xs[max(0, idx - 1)]
        b = xs[min(len(xs) - 1, idx + 1)]
        phi = (math.sqrt(5) - 1) / 2
        c = b - phi * (b - a); d = a + phi * (b - a)
        fc = eval_x0(c); fd = eval_x0(d)
        for _ in range(10):
            if fc < fd:
                b, d, fd = d, c, fc
                c = b - phi * (b - a); fc = eval_x0(c)
            else:
                a, c, fc = c, d, fd
                d = a + phi * (b - a); fd = eval_x0(d)
        for x, v in [(c, fc), (d, fd)]:
            if v < best_v:
                best_v, best_x = v, x
        return best_v, best_x

    ub_joint_smith, _ = opt_joint(False)
    ub_joint_ca, best_x0 = opt_joint(True)

    # Also compute Smith-cost and DAG-cost-aware *with* pure cost-free S-R AP:
    # Feature stats
    mask = ~np.eye(N, dtype=bool)
    sf = S[mask]; rf = R[mask]
    corr_sr = float(np.corrcoef(sf, rf)[0, 1]) if sf.std() > 0 and rf.std() > 0 else 0.0
    sym_s = float(np.corrcoef(S[mask], S.T[mask])[0, 1]) if sf.std() > 0 else 0.0
    avg_win = float((Rg - L + 1).mean() / N)
    avg_win_p = float((Rp - Lp + 1).mean() / N)
    pins = int(((Rg - L + 1) == 1).sum())
    t_val = (B - Cs) / (Cr - Cs) if Cr > Cs else float('inf')

    return dict(
        case=path.stem,
        fam=path.stem.split('_')[2],
        N=N, M=len(edges), max_chain=max_chain,
        pins=pins, avg_win=round(avg_win, 3), avg_win_p=round(avg_win_p, 3),
        Q_frac=round(Qsum / U, 4), S_mean=round(float(sf.mean()), 2),
        R_mean=round(float(rf.mean()), 3),
        corr_sr=round(corr_sr, 3), sym_s=round(sym_s, 3),
        Cs=Cs, Cr=Cr, B=B, Cs_B=round(Cs / B, 4),
        C_lb=C_lb, C_lb_B=round(C_lb / B, 4),
        C_lb_ap=round(C_lb_ap, 1), C_lb_ap_B=round(C_lb_ap / B, 4),
        t=round(t_val, 5), spread_B=round((Cr - Cs) / B, 3),
        ub_qual=round(ub_qual, 5),
        ub_risk_fac=round(ub_risk_fac, 5),
        ub_cost_fac_smith=round(ub_cost_fac_smith, 5),
        ub_cost_fac_dag=round(ub_cost_fac_dag, 5),
        ub_joint_smith=round(ub_joint_smith, 4),
        ub_joint_ca=round(ub_joint_ca, 4),
        best_x0=round(float(best_x0), 4),
    )


def main():
    t0 = time.time()
    files = sorted(POOL.glob('*.in'))
    rows = []
    for i, f in enumerate(files):
        r = analyze_case(f)
        rows.append(r)
        print(f"[{i+1:2d}/{len(files)}] {r['case']:42s} N={r['N']:3d} M={r['M']:4d} ch={r['max_chain']:3d} "
              f"Cs/B={r['Cs_B']:.3f} Clb/B={r['C_lb_B']:.3f} corr={r['corr_sr']:+.2f} "
              f"UB_sm={r['ub_joint_smith']:6.2f} UB_ca={r['ub_joint_ca']:6.2f}")
    OUT.write_text(json.dumps(rows, indent=2))
    print(f"Done in {time.time() - t0:.1f}s -> {OUT}")


if __name__ == '__main__':
    main()
