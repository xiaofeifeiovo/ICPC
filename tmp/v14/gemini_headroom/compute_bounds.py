#!/usr/bin/env python3
"""Compute instance features and rigorous upper bounds for all instances in pool/."""
import functools
import json
import math
from pathlib import Path

import numpy as np
from scipy.optimize import linear_sum_assignment

ROOT = Path("/home/feifeishomeserver/ICPC")
WORK = ROOT / "tmp/v14/gemini_headroom"
POOL = WORK / "pool"


def load_inst(path: Path):
    tok = path.read_text().split()
    p = 0
    N = int(tok[p]); L0 = int(tok[p + 1]); B = int(tok[p + 2]); p += 3
    Q = np.zeros(N, dtype=np.float64)
    O = np.zeros(N, dtype=np.int64)
    Pin = np.zeros(N, dtype=np.int64)
    Pout = np.zeros(N, dtype=np.int64)
    for i in range(N):
        Q[i] = float(tok[p]); O[i] = int(tok[p + 1])
        Pin[i] = int(tok[p + 2]); Pout[i] = int(tok[p + 3])
        p += 4
    S = np.array(tok[p:p + N * N], dtype=np.float64).reshape(N, N); p += N * N
    R = np.array(tok[p:p + N * N], dtype=np.float64).reshape(N, N); p += N * N
    M = int(tok[p]); p += 1
    edges = []
    for _ in range(M):
        u = int(tok[p]) - 1; v = int(tok[p + 1]) - 1; p += 2
        edges.append((u, v))
    lr = np.array(tok[p:p + 2 * N], dtype=np.int64).reshape(N, 2)
    return N, L0, B, Q, O, Pin, Pout, S, R, M, edges, lr


def transitive_closure_mask(N, edges):
    """Return bool reach[u, v] = u can strictly reach v in the DAG."""
    adj = [[] for _ in range(N)]
    indeg = [0] * N
    for u, v in edges:
        adj[u].append(v)
        indeg[v] += 1
    # Topological order
    q = [i for i in range(N) if indeg[i] == 0]
    topo = []
    while q:
        u = q.pop()
        topo.append(u)
        for v in adj[u]:
            indeg[v] -= 1
            if indeg[v] == 0:
                q.append(v)
    assert len(topo) == N
    # Bitmask DP in reverse topo order using Python big ints
    desc = [0] * N
    for u in reversed(topo):
        m = 0
        for v in adj[u]:
            m |= (1 << v) | desc[v]
        desc[u] = m
    anc = [0] * N
    for u in topo:
        for v in adj[u]:
            anc[v] |= (1 << u) | anc[u]
    # Also compute transitive-reduction forbidden direct pairs:
    # (u, v) cannot be consecutive if there exists w with u->*w and w->*v
    # i.e. (desc[u] & anc[v]) != 0
    return desc, anc, adj


def compute_one(path: Path):
    N, L0, B, Q, O, Pin, Pout, S, R, M, edges, lr = load_inst(path)
    # 1. Exact Smith-rule cost lower bound (unconstrained)
    def cost_of(ordr):
        ctx = L0
        c = 0
        for a in ordr:
            c += int(Pin[a]) * ctx + int(Pout[a]) * int(O[a])
            ctx += int(O[a])
        return c

    ordr = sorted(
        range(N),
        key=functools.cmp_to_key(
            lambda a, b: -1 if int(O[a]) * int(Pin[b]) < int(O[b]) * int(Pin[a])
            else (1 if int(O[a]) * int(Pin[b]) > int(O[b]) * int(Pin[a]) else 0)
        ),
    )
    cs = cost_of(ordr)
    cr = cost_of(ordr[::-1])
    t = (B - cs) / (cr - cs) if cr > cs else 1e9
    fixed_cost = int((Pout * O).sum())

    # 2. Tighten windows lightly with DAG order? Keep original + DAG-tightened
    l_orig = lr[:, 0].copy()
    r_orig = lr[:, 1].copy()
    pinned_orig = int((l_orig == r_orig).sum())
    wmean = float((r_orig - l_orig + 1).mean()) / N

    desc, anc, adj = transitive_closure_mask(N, edges)
    indeg = [0] * N
    outdeg = [len(adj[u]) for u in range(N)]
    for u, v in edges:
        indeg[v] += 1

    # Valid consecutive edges mask (u, v) in (N+1)x(N+1), sentinel = N
    allow = np.zeros((N + 1, N + 1), dtype=bool)
    allow[N, N] = False
    for u in range(N):
        # u can be last iff outdeg[u]==0 and r_orig[u]==N
        if outdeg[u] == 0 and r_orig[u] == N:
            allow[u, N] = True
        # u can be first iff indeg[u]==0 and l_orig[u]==1
        if indeg[u] == 0 and l_orig[u] == 1:
            allow[N, u] = True
    # Vectorized window check first, then DAG check
    l_ok = np.maximum(l_orig[:, None], l_orig[None, :] - 1) <= np.minimum(r_orig[:, None], r_orig[None, :] - 1)
    np.fill_diagonal(l_ok, False)
    allow[:N, :N] = l_ok
    if M > 0:
        for u in range(N):
            du = desc[u]
            au = anc[u]
            # forbid u->v if v reaches u (au has bit v) or u reaches w reaches v ((du & anc[v]) != 0)
            # Only iterate allowed vs
            vs = np.flatnonzero(allow[u, :N])
            for v in vs:
                vb = 1 << int(v)
                if (au & vb) or (du & anc[int(v)]):
                    allow[u, v] = False

    # Count tc edges & symmetric ratio of S
    tc_edges = sum(bin(d).count("1") for d in desc)
    tc_dens = tc_edges / (N * (N - 1) / 2) if N > 1 else 0.0
    max_chain_check = int(sum(1 for u in range(N) if indeg[u] <= 1 and outdeg[u] <= 1))

    # Symmetry ratio of S (matches solver heuristic idea: |S-S^T| / (|S|+|S^T|))
    off = ~np.eye(N, dtype=bool)
    if N > 1:
        num = float(np.abs(S - S.T)[off].sum())
        den = float((np.abs(S) + np.abs(S.T))[off].sum())
        sym_ratio = 1.0 - num / den if den > 0 else 1.0
    else:
        sym_ratio = 1.0

    Qsum = float(Q.sum())
    U = Qsum + 100.0 * (N - 1)
    NEG = -1e12

    def solve_ap(mat):
        W = np.full((N + 1, N + 1), NEG, dtype=np.float64)
        W[allow] = mat[allow]
        ri, ci = linear_sum_assignment(W, maximize=True)
        val = float(W[ri, ci].sum())
        assert val > NEG / 2, f"infeasible AP on {path.name}"
        return val

    # Unconstrained pure S AP (matches v13 feat/features.py)
    W_un = np.zeros((N + 1, N + 1), dtype=np.float64)
    W_un[:N, :N] = S
    np.fill_diagonal(W_un, -1e9)
    ri, ci = linear_sum_assignment(W_un, maximize=True)
    ap_G_un = float(W_un[ri, ci].sum())
    qub_un = (Qsum + ap_G_un) / U if U > 0 else 1.0

    # Feasible-arc pure S AP
    S_pad = np.zeros((N + 1, N + 1), dtype=np.float64)
    S_pad[:N, :N] = S
    ap_G_feas = solve_ap(S_pad)
    qub_feas = (Qsum + ap_G_feas) / U if U > 0 else 1.0

    # Feasible-arc min Risk E AP
    R_pad = np.zeros((N + 1, N + 1), dtype=np.float64)
    R_pad[:N, :N] = R
    ap_E_min = -solve_ap(-R_pad)

    # Joint tangent upper bound on ln(q) - 0.002 * E via concave tangent ln(q) <= ln(x0) - 1 + q/x0
    # Valid upper bound: UB_joint = 100 * exp(min_{x0} [ln(x0)-1 + Q/(U*x0) + AP(S/(U*x0)-0.002*R)] - cs/B)
    best_log_qr = float("inf")
    best_x0 = qub_feas
    if U > 0:
        grid = sorted({
            max(1e-4, qub_feas * f) for f in (0.15, 0.3, 0.45, 0.6, 0.75, 0.9, 1.0)
        } | {max(1e-4, Qsum / U + 0.01)})
        for x0 in grid:
            mat = S_pad / (U * x0) - 0.002 * R_pad
            val = math.log(x0) - 1.0 + Qsum / (U * x0) + solve_ap(mat)
            if val < best_log_qr:
                best_log_qr = val
                best_x0 = x0
        # Golden-section refinement around best_x0
        lo = max(1e-4, best_x0 * 0.65)
        hi = min(1.0, best_x0 * 1.35)
        if lo < hi:
            gr = (math.sqrt(5) - 1) / 2
            c = hi - gr * (hi - lo)
            d = lo + gr * (hi - lo)
            fc = math.log(c) - 1.0 + Qsum / (U * c) + solve_ap(S_pad / (U * c) - 0.002 * R_pad)
            fd = math.log(d) - 1.0 + Qsum / (U * d) + solve_ap(S_pad / (U * d) - 0.002 * R_pad)
            for _ in range(6):
                if fc < fd:
                    hi, d, fd = d, c, fc
                    c = hi - gr * (hi - lo)
                    fc = math.log(c) - 1.0 + Qsum / (U * c) + solve_ap(S_pad / (U * c) - 0.002 * R_pad)
                else:
                    lo, c, fc = c, d, fd
                    d = lo + gr * (hi - lo)
                    fd = math.log(d) - 1.0 + Qsum / (U * d) + solve_ap(S_pad / (U * d) - 0.002 * R_pad)
            if min(fc, fd) < best_log_qr:
                best_log_qr = min(fc, fd)
                best_x0 = c if fc < fd else d
        ub_qr = 100.0 * math.exp(best_log_qr)
    else:
        ub_qr = 100.0
    ub_joint = ub_qr * math.exp(-cs / B)
    ub_sep = 100.0 * qub_feas * math.exp(-cs / B) * math.exp(-0.002 * ap_E_min)

    return dict(
        N=N, M=M, L0=L0, B=B,
        cs=cs, cr=cr, cs_b=cs / B, t=t,
        fixed_cost_b=fixed_cost / B,
        l0frac=float(L0 * Pin.sum()) / B,
        Qsum=Qsum, U=U, q0=Qsum / U if U > 0 else 1.0,
        pinned=pinned_orig,
        wmean=wmean,
        tc_dens=tc_dens,
        sym_ratio=sym_ratio,
        chain_like=(M > 0 and max_chain_check == N),
        sdens=float((S[off] > 0).mean()) if N > 1 else 0.0,
        rdens=float((R[off] > 0).mean()) if N > 1 else 0.0,
        smean=float(S[off].mean()) if N > 1 else 0.0,
        rmean=float(R[off].mean()) if N > 1 else 0.0,
        smax=float(S[off].max()) if N > 1 else 0.0,
        rmax=float(R[off].max()) if N > 1 else 0.0,
        allow_arc_frac=float(allow[:N, :N].sum()) / max(1, N * (N - 1)),
        qub_un=qub_un,
        qub_feas=qub_feas,
        ap_G_feas=ap_G_feas,
        ap_E_min=ap_E_min,
        ub_x0=best_x0,
        ub_qr=ub_qr,
        ub_sep=ub_sep,
        ub_joint=ub_joint,
        smith_exp_c=math.exp(-cs / B),
    )


def main():
    out = {}
    for p in sorted(POOL.glob("*.in")):
        info = compute_one(p)
        out[p.stem] = info
        print(
            f"{p.stem:48s} N={info['N']:3d} M={info['M']:4d} pin={info['pinned']:3d} "
            f"w={info['wmean']:.2f} cs/B={info['cs_b']:.3f} t={info['t']:.3f} "
            f"qub={info['qub_feas']:.3f} eMin={info['ap_E_min']:.1f} UB={info['ub_joint']:.2f}",
            flush=True,
        )
    (WORK / "bounds.json").write_text(json.dumps(out, indent=2, sort_keys=True))
    print(f"Saved bounds for {len(out)} instances.")


if __name__ == "__main__":
    main()
