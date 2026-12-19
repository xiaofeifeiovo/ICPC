#!/usr/bin/env python3
"""Analyze local bench/cases, samples, and rgen instances + existing online protocols."""
import json
import math
import sys
from pathlib import Path
import functools
import numpy as np

ROOT = Path("/Users/feifeixiao/Desktop/ICPC")

def load_instance(path):
    tok = path.read_text().split()
    p = 0
    def nx():
        nonlocal p
        v = tok[p]; p += 1
        return v
    N = int(nx()); L0 = int(nx()); B = int(nx())
    Q = np.zeros(N); O = np.zeros(N, dtype=np.int64)
    Pin = np.zeros(N, dtype=np.int64); Pout = np.zeros(N, dtype=np.int64)
    for i in range(N):
        Q[i] = float(nx()); O[i] = int(nx()); Pin[i] = int(nx()); Pout[i] = int(nx())
    S = np.array(tok[p:p + N * N], dtype=float).reshape(N, N); p += N * N
    R = np.array(tok[p:p + N * N], dtype=float).reshape(N, N); p += N * N
    M = int(nx())
    edges = []
    for _ in range(M):
        edges.append((int(nx()) - 1, int(nx()) - 1))
    lr = np.array(tok[p:p + 2 * N], dtype=int).reshape(N, 2)
    return N, L0, B, Q, O, Pin, Pout, S, R, M, edges, lr

def compute_features(path):
    N, L0, B, Q, O, Pin, Pout, S, R, M, edges, lr = load_instance(path)
    def cost(ordr):
        ctx = L0; c = 0
        for a in ordr:
            c += int(Pin[a]) * ctx + int(Pout[a]) * int(O[a])
            ctx += int(O[a])
        return c
    ordr = sorted(range(N), key=functools.cmp_to_key(
        lambda a, b: -1 if O[a] * Pin[b] < O[b] * Pin[a] else (1 if O[a] * Pin[b] > O[b] * Pin[a] else 0)
    ))
    cs = cost(ordr)
    cr = cost(ordr[::-1])
    t = (B - cs) / (cr - cs) if cr > cs else 1e9
    fixed = int((Pout * O).sum() + L0 * Pin.sum())
    order_span_b = (cr - cs) / B if B > 0 else 0.0

    # DAG longest path (number of nodes in longest chain)
    adj = [[] for _ in range(N)]
    indeg = [0] * N
    for u, v in edges:
        adj[u].append(v)
        indeg[v] += 1
    depth = [1] * N
    stack = [i for i in range(N) if indeg[i] == 0]
    while stack:
        u = stack.pop()
        for v in adj[u]:
            if depth[u] + 1 > depth[v]:
                depth[v] = depth[u] + 1
            indeg[v] -= 1
            if indeg[v] == 0:
                stack.append(v)
    max_depth = max(depth) if N > 0 else 0
    depth_frac = max_depth / N if N > 0 else 0.0

    # Windows
    w = lr[:, 1] - lr[:, 0] + 1
    pinned = int((w == 1).sum())
    nowin = bool(np.all(lr[:, 0] == 1) and np.all(lr[:, 1] == N))
    wmean = float(w.mean()) / N if N > 0 else 0.0
    max_active = 0
    for k in range(1, N + 1):
        max_active = max(max_active, int(((lr[:, 0] <= k) & (lr[:, 1] >= k)).sum()))

    # S and R stats
    if N > 1:
        off = ~np.eye(N, dtype=bool)
        s_off = S[off]
        r_off = R[off]
        smean = float(s_off.mean())
        sdens = float((s_off > 0).mean())
        sstd = float(s_off.std())
        sq95 = float(np.percentile(s_off, 95))
        smax = float(s_off.max())
        # row-max mean
        S_nd = S.copy()
        np.fill_diagonal(S_nd, -1e9)
        s_rowmax_mean = float(S_nd.max(axis=1).mean())
        # symmetry
        vs = float(np.var(s_off))
        sym_corr = float(np.corrcoef(S[off], S.T[off])[0, 1]) if vs > 1e-12 else 1.0
        # R
        rmean = float(r_off.mean())
        rdens = float((r_off > 0).mean())
        R_nd = R.copy()
        np.fill_diagonal(R_nd, 1e9)
        r_rowmin_mean = float(R_nd.min(axis=1).mean())
        vr = float(np.var(r_off))
        corr_sr = float(np.corrcoef(s_off, r_off)[0, 1]) if (vs > 1e-12 and vr > 1e-12) else 0.0
        # Q/U
        U = float(Q.sum()) + 100.0 * (N - 1)
        qu = float(Q.sum()) / U if U > 0 else 1.0
    else:
        smean = sdens = sstd = sq95 = smax = s_rowmax_mean = sym_corr = 0.0
        rmean = rdens = r_rowmin_mean = corr_sr = 0.0
        qu = 1.0

    # Rough S vs U ratio using manifest if available, otherwise rowmax
    g_rowmax_norm = s_rowmax_mean / 100.0
    return dict(
        name=path.stem, N=N, M=M, MN=M/max(1, N), depth=max_depth, df=depth_frac,
        nowin=nowin, pinned=pinned, pf=pinned/max(1, N), wmean=wmean, max_act=max_active,
        cs_b=cs/B if B else 1.0, cr_b=cr/B if B else 1.0, t=t,
        fixed_b=fixed/B if B else 0.0, span_b=order_span_b,
        qu=qu, smean=smean, sdens=sdens, sstd=sstd, sq95=sq95, smax=smax,
        srm=s_rowmax_mean, srm_gap=s_rowmax_mean - smean, sym=sym_corr,
        rmean=rmean, rdens=rdens, rrm=r_rowmin_mean, corr_sr=corr_sr,
    )

def main():
    cases = sorted((ROOT / "bench" / "cases").glob("*.in"))
    rows = [compute_features(p) for p in cases]
    # Also load manifest g_ub and e_lb
    man = json.loads((ROOT / "bench" / "manifest.json").read_text())
    mmap = {c["name"]: c for c in man["cases"]}

    print(f"{'case':30s} {'N':>3s} {'M/N':>5s} {'dp':>3s} {'pin':>3s} {'wm':>5s} {'ma':>3s} {'Cs/B':>5s} {'span':>5s} {'t':>7s} {'Q/U':>4s} {'Sm':>4s} {'Sd':>4s} {'Srm':>4s} {'sym':>4s} {'Rm':>4s} {'Rrm':>4s} {'cSR':>5s} {'Gub':>4s}")
    for r in rows:
        mc = mmap.get(r["name"], {})
        n1 = max(1, r["N"] - 1)
        gub = (mc.get("g_ub", 0) / (100.0 * n1)) if mc else 0.0
        ts = f"{r['t']:.2g}" if r["t"] < 1e6 else "inf"
        print(f"{r['name']:30s} {r['N']:3d} {r['MN']:5.2f} {r['depth']:3d} {r['pinned']:3d} {r['wmean']:5.2f} {r['max_act']:3d} {r['cs_b']:5.2f} {r['span_b']:5.2f} {ts:>7s} {r['qu']:4.2f} {r['smean']:4.1f} {r['sdens']:4.2f} {r['srm']:4.1f} {r['sym']:4.2f} {r['rmean']:4.2f} {r['rrm']:4.2f} {r['corr_sr']:5.2f} {gub:4.2f}")

    # Analyze protocols.json
    print("\n=== Online protocols summary (v10..v14) ===")
    prot = json.loads((ROOT / "tmp" / "v13" / "protocols.json").read_text())
    sids = ["402685303", "402687822", "402707027", "402731767", "402770776"]
    labels = ["v10", "v11", "v12", "v13", "v14"]
    print(f"{'t':>2s} {'pts_v14':>8s} {'v10-v14_mems':>20s} {'v14_ms':>6s} {'mem_min..max':>12s} {'pts_rng':>7s} {'cpu_min..max':>12s}")
    for ti in range(25):
        mems = [prot[s]["tests"][ti][3] for s in sids]
        ptss = [prot[s]["tests"][ti][4] for s in sids]
        cpus = [prot[s]["tests"][ti][2] for s in sids]
        print(f"{ti+1:2d} {ptss[-1]:8.3f} {str(mems):>20s} {cpus[-1]:6d} {min(mems):3d}..{max(mems):<3d}     {max(ptss)-min(ptss):7.3f} {min(cpus):4d}..{max(cpus):<4d}")

    # Check bin collision for Mode 1-7 style encodings on bench/cases
    out_json = ROOT / "tmp" / "v14" / "sprobe" / "helium" / "bench_features.json"
    out_json.write_text(json.dumps(rows, indent=2))

    # Also test a quick rgen seed=909 set of 30 in memory? Wait: better run rgen into helium/scratch if needed, or import.
    print("\n=== Feature distribution checks on 32 bench cases ===")
    # Check Q/U, Smean, Srm, Rmean, corr_sr, depth, cs_b, t
    for key in ["qu", "smean", "srm", "srm_gap", "sdens", "sym", "rmean", "rdens", "rrm", "corr_sr", "cs_b", "span_b", "df"]:
        vals = sorted(r[key] for r in rows)
        print(f"{key:8s}: min={vals[0]:7.3f} p25={vals[len(vals)//4]:7.3f} med={vals[len(vals)//2]:7.3f} p75={vals[3*len(vals)//4]:7.3f} max={vals[-1]:7.3f}")

if __name__ == "__main__":
    main()
