#!/usr/bin/env python3
"""Offline evaluation for Section 4B1 (regret candidate ordering):
Measures top-1, top-4, top-12 recall (out and in separately) on:
  (a) all edges of long-run best tours (H1/H2/H3)
  (b) NEW edges in long-run best tours not present in the H0 (4.35s) tour
comparing eta in {0.0, 0.25, 0.50} when reordering only the top-12 of cand_out / cand_in.
"""
import argparse
import collections
import json
import math
from pathlib import Path
import numpy as np


def load_instance_fast(path):
    toks = Path(path).read_text().split()
    it = iter(toks)
    N = int(next(it)); L0 = int(next(it)); B = int(next(it))
    Q = np.zeros(N, dtype=np.int64)
    O = np.zeros(N, dtype=np.int64)
    P = np.zeros(N, dtype=np.int64)
    Po = np.zeros(N, dtype=np.int64)
    milli = lambda s: int(round(float(s) * 1000.0))
    for i in range(N):
        Q[i] = milli(next(it)); O[i] = int(next(it)); P[i] = int(next(it)); Po[i] = int(next(it))
    S = np.array([milli(next(it)) for _ in range(N * N)], dtype=np.int64).reshape(N, N)
    R = np.array([milli(next(it)) for _ in range(N * N)], dtype=np.int64).reshape(N, N)
    M = int(next(it))
    edges = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(M)]
    L = np.zeros(N, dtype=np.int64)
    Rg = np.zeros(N, dtype=np.int64)
    for i in range(N):
        L[i] = int(next(it)); Rg[i] = int(next(it))
    return N, L0, B, Q, O, P, Po, S, R, edges, L, Rg


def compute_forbid_and_meet(N, L0, B, O, P, Po, edges, L, Rg, ref_pi):
    # Transitive closure + basic window propagation (approximating solver's forbid_adj & meet_cost)
    tc = np.zeros((N, N), dtype=bool)
    for u, v in edges:
        if u != v:
            tc[u, v] = True
    for k in range(N):
        col = tc[:, k]
        if col.any():
            tc[col] |= tc[k]
    has_mid = (tc.astype(np.int16) @ tc.astype(np.int16)) > 0
    forbid = np.eye(N, dtype=bool) | tc.T | has_mid
    forbid |= (L[:, None] + 1 > Rg[None, :]) | (Rg[:, None] + 1 < L[None, :])

    # Smith order for meet_cost (matches compute_meet_cost structure)
    o = np.array(sorted(range(N), key=lambda a: (O[a] / P[a], -P[a], a)), dtype=np.int64)
    r = np.empty(N, dtype=np.int64); r[o] = np.arange(N)
    sm_prefO = np.concatenate([[0], np.cumsum(O[o])])
    sm_prefP = np.concatenate([[0], np.cumsum(P[o])])
    totP = int(P.sum())
    invB = 1.0 / B

    def f_vec(u, ks):
        return P[u] * sm_prefO[ks] + O[u] * (totP - sm_prefP[ks])

    bs = np.array([f_vec(u, int(np.clip(r[u], L[u] - 1, Rg[u] - 1))) for u in range(N)], dtype=np.int64)
    meet = np.zeros((N, N), dtype=np.float64)
    inv_term = np.maximum(0, O[:, None] * P[None, :] - O[None, :] * P[:, None]) // 2
    for u in range(N):
        for v in range(N):
            if u == v or forbid[u, v]:
                continue
            a = max(int(L[u]), int(L[v]) - 1) - 1
            b = min(int(Rg[u]), int(Rg[v]) - 1) - 1
            cds = (int(r[u]), int(r[v]), (int(r[u]) + int(r[v])) // 2, a, b)
            bd = 1 << 62
            for l in cds:
                ll = max(0, min(N, max(a, min(b, l)))) if a <= b else max(0, min(N, l))
                val = max(0, int(P[u] * sm_prefO[ll] + O[u] * (totP - sm_prefP[ll]) - bs[u])) + \
                      max(0, int(P[v] * sm_prefO[ll] + O[v] * (totP - sm_prefP[ll]) - bs[v]))
                if val < bd:
                    bd = val
            meet[u, v] = (bd + int(inv_term[u, v])) * invB

    # Evaluate ref_pi cost & G
    G = sum(int(S[ref_pi[k], ref_pi[k + 1]]) for k in range(N - 1)) if False else 0
    return forbid, meet


def eval_tour_G_cost(N, L0, O, P, Po, S, pi):
    ctx = L0; c = 0; g = 0
    for k in range(N):
        u = pi[k]
        c += int(P[u]) * ctx + int(Po[u]) * int(O[u])
        ctx += int(O[u])
        if k + 1 < N:
            g += int(S[u, pi[k + 1]])
    return g, c


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--copy", type=int, default=0)
    ap.add_argument("--h012-dir", required=True)
    ap.add_argument("--seed", type=int, default=41)
    ap.add_argument("--etas", default="0.0,0.25,0.5")
    args = ap.parse_args()

    mf = json.loads(Path(args.manifest).read_text())
    cases = [c for c in mf["cases"] if c["copy"] == args.copy]
    etas = [float(x) for x in args.etas.split(",")]
    hdir = Path(args.h012_dir)

    stats = {eta: collections.defaultdict(lambda: np.zeros(8, dtype=np.int64)) for eta in etas}
    # 8 counters: [out_all_1, out_all_4, out_all_12, out_all_tot, out_new_1, out_new_4, out_new_12, out_new_tot]
    stats_in = {eta: collections.defaultdict(lambda: np.zeros(8, dtype=np.int64)) for eta in etas}

    for c in cases:
        cname = c["case"]
        p_h0 = hdir / f"{cname}.H0.s{args.seed}.out"
        p_h1 = hdir / f"{cname}.H1.s{args.seed}.out"
        if not p_h0.exists() or not p_h1.exists():
            continue
        pi0 = [int(x) - 1 for x in p_h0.read_text().split()]
        pi1 = [int(x) - 1 for x in p_h1.read_text().split()]
        e0 = set(zip(pi0[:-1], pi0[1:]))
        e1 = list(zip(pi1[:-1], pi1[1:]))
        new_edges = [(u, v) for (u, v) in e1 if (u, v) not in e0]

        N, L0, B, Q, O, P, Po, S, R, edges, L, Rg = load_instance_fast(c["path"])
        forbid, meet = compute_forbid_and_meet(N, L0, B, O, P, Po, edges, L, Rg, pi0)
        G0, C0 = eval_tour_G_cost(N, L0, O, P, Po, S, pi0)
        Q_s = int(Q.sum())
        alpha = 1.0 / max(1.0, float(Q_s + G0))
        cb = C0 / B
        cp = min(3.5, 0.85 * math.sqrt(1.0 + (6.0 if cb > 0.85 else 0.0))) if cb > 0.65 else (0.35 if cb > 0.10 else 0.02)

        W = alpha * S - 2e-6 * R - cp * meet
        W_masked = np.where(forbid, -1e18, W)

        # Row top-2 (for in-edge regret: max_{y != v} w_{u, y})
        # Col top-2 (for out-edge regret: max_{x != u} w_{x, v})
        # Precompute top-1 and top-2 per col and per row
        col_top1_idx = np.argmax(W_masked, axis=0)
        col_top1_val = W_masked[col_top1_idx, np.arange(N)]
        W_tmp = W_masked.copy()
        W_tmp[col_top1_idx, np.arange(N)] = -1e18
        col_top2_val = np.max(W_tmp, axis=0)

        row_top1_idx = np.argmax(W_masked, axis=1)
        row_top1_val = W_masked[np.arange(N), row_top1_idx]
        W_tmp2 = W_masked.copy()
        W_tmp2[np.arange(N), row_top1_idx] = -1e18
        row_top2_val = np.max(W_tmp2, axis=1)

        # Base top-12 lists for each node (cand_out and cand_in)
        base_out = []
        base_in = []
        for u in range(N):
            valid_v = np.flatnonzero(~forbid[u])
            order = valid_v[np.argsort(-W[u, valid_v], kind="stable")]
            base_out.append(order[:12].tolist())
            valid_x = np.flatnonzero(~forbid[:, u])
            order_in = valid_x[np.argsort(-W[valid_x, u], kind="stable")]
            base_in.append(order_in[:12].tolist())

        st = c["stratum"]
        for eta in etas:
            # Reorder ONLY the top-12 lists
            out_rk = {}
            in_rk = {}
            for u in range(N):
                cands = base_out[u]
                if eta > 0.0:
                    scored = []
                    for v in cands:
                        alt = col_top2_val[v] if col_top1_idx[v] == u else col_top1_val[v]
                        sc = W[u, v] - (eta * alt if alt > -1e17 else 0.0)
                        scored.append((-sc, v))
                    scored.sort(key=lambda x: x[0])
                    cands = [v for _, v in scored]
                for idx, v in enumerate(cands):
                    out_rk[(u, v)] = idx

                cands_i = base_in[u]
                if eta > 0.0:
                    scored_i = []
                    for x in cands_i:
                        alt = row_top2_val[x] if row_top1_idx[x] == u else row_top1_val[x]
                        sc = W[x, u] - (eta * alt if alt > -1e17 else 0.0)
                        scored_i.append((-sc, x))
                    scored_i.sort(key=lambda x: x[0])
                    cands_i = [x for _, x in scored_i]
                for idx, x in enumerate(cands_i):
                    in_rk[(x, u)] = idx

            for (u, v) in e1:
                ro = out_rk.get((u, v), 999)
                ri = in_rk.get((u, v), 999)
                is_new = (u, v) not in e0
                for key in (st, "ALL"):
                    arr = stats[eta][key]
                    arr[3] += 1
                    if ro < 1: arr[0] += 1
                    if ro < 4: arr[1] += 1
                    if ro < 12: arr[2] += 1
                    if is_new:
                        arr[7] += 1
                        if ro < 1: arr[4] += 1
                        if ro < 4: arr[5] += 1
                        if ro < 12: arr[6] += 1

                    arri = stats_in[eta][key]
                    arri[3] += 1
                    if ri < 1: arri[0] += 1
                    if ri < 4: arri[1] += 1
                    if ri < 12: arri[2] += 1
                    if is_new:
                        arri[7] += 1
                        if ri < 1: arri[4] += 1
                        if ri < 4: arri[5] += 1
                        if ri < 12: arri[6] += 1

    print(f"\n=== Section 4B1 Offline Recall on H1 Tours (seed={args.seed}, top-12 reorder only) ===")
    for label, st_dict in [("OUT", stats), ("IN", stats_in)]:
        print(f"\n--- {label} Candidate Recall (%) ---")
        print(f"{'Stratum':<7s} {'eta':>4s} | {'ALL: top1':>9s} {'top4':>6s} {'top12':>6s} {'(n)':>6s} | {'NEW(H1\\H0): top1':>16s} {'top4':>6s} {'top12':>6s} {'(n)':>6s}")
        for st in ["F1", "sp10", "ssq", "corr", "F2", "F3", "ALL"]:
            for eta in etas:
                a = st_dict[eta][st]
                if a[3] == 0: continue
                print(f"{st:<7s} {eta:4.2f} | {100*a[0]/a[3]:9.2f} {100*a[1]/a[3]:6.2f} {100*a[2]/a[3]:6.2f} {a[3]:6d} | "
                      f"{100*a[4]/max(1,a[7]):16.2f} {100*a[5]/max(1,a[7]):6.2f} {100*a[6]/max(1,a[7]):6.2f} {a[7]:6d}")


if __name__ == "__main__":
    main()
