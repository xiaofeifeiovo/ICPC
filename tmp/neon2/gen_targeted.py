#!/usr/bin/env python3
"""
Targeted stress-test generator for CF 2291A (written inside tmp/neon2/).
Generates 28 instances across 5 families:
  A: Tight budget (delta in {0.001, 0.01, 0.05, 0.2}) with S conflicting with Smith order
  B: Heavy risk + Cost + Gain 3-way tradeoff
  C: Many windows / anchors + tight budget
  D: Structured DAGs (chains/Sidney clumps, layered, dense+windows) + tight budget
  E: Low-Q sparse-S nonlinear log(Q+G) vs tight budget
"""
import numpy as np
from pathlib import Path

OUT = Path("/Users/feifeixiao/Desktop/ICPC/tmp/neon2/targeted")


def cost_of(p, L0, O, pin, pout):
    T = L0 + np.concatenate([[0], np.cumsum(O[p])[:-1]])
    return int((pin[p] * T).sum() + (pout * O).sum())


def write_inst(name, N, L0, B, Q, O, pin, pout, S, R, edges, win):
    OUT.mkdir(parents=True, exist_ok=True)
    S = np.clip(np.round(S, 3), 0, 100)
    np.fill_diagonal(S, 0)
    R = np.clip(np.round(R, 3), 0, 1)
    np.fill_diagonal(R, 0)
    Q = np.clip(np.round(Q, 3), 0, 100)
    B = min(10**15, max(1, int(B)))
    path = OUT / f"{name}.in"
    with open(path, "w") as f:
        f.write(f"{N} {L0} {B}\n")
        for i in range(N):
            f.write(f"{Q[i]:.3f} {int(O[i])} {int(pin[i])} {int(pout[i])}\n")
        for i in range(N):
            f.write(" ".join(f"{x:.3f}".rstrip("0").rstrip(".") for x in S[i]) + "\n")
        for i in range(N):
            f.write(" ".join(f"{x:.3f}".rstrip("0").rstrip(".") for x in R[i]) + "\n")
        f.write(f"{len(edges)}\n")
        for a, b in edges:
            f.write(f"{a+1} {b+1}\n")
        for l, r in win:
            f.write(f"{l} {r}\n")


def main():
    rng = np.random.default_rng(20261218)

    # --- Family A: Tight budget with S conflicting with Smith order ---
    for idx, delta in enumerate([0.001, 0.01, 0.05, 0.2]):
        # A1: Roles/tiers conflicting with Smith order (N=400)
        N = 400
        L0 = 1000
        # Wide dynamic range in O and pin -> strong Smith gradient
        O = rng.integers(100, 40000, N)
        pin = rng.integers(10, 5000, N)
        pout = rng.integers(1, 500, N)
        Q = rng.uniform(0, 20, N)
        smith = np.argsort(O / pin, kind="stable")
        c_min = cost_of(smith, L0, O, pin, pout)
        B = int(c_min * (1.0 + delta)) + 1

        # S rewards jumping across Smith ranks (anti-Smith roles)
        srank = np.empty(N, int)
        srank[smith] = np.arange(N)
        tier = srank // (N // 8)  # 8 Smith tiers
        # Reward going from tier t to tier (t + 3) % 8, or reversing locally
        S = rng.uniform(0, 20, (N, N))
        for i in range(N):
            target_t = (tier[i] + 3) % 8
            m = (tier == target_t)
            S[i, m] = rng.uniform(75, 100, m.sum())
        # Also add a moderate local random structure
        R = rng.uniform(0, 0.2, (N, N))
        write_inst(f"tA1_roles_d{delta:g}", N, L0, B, Q, O, pin, pout, S, R, [], [(1, N)] * N)

        # A2: Bimodal O/pin + planted alternating high-gain path (N=500)
        N = 500
        L0 = 500
        half = N // 2
        O = np.concatenate([rng.integers(50, 500, half), rng.integers(10000, 45000, N - half)])
        pin = np.concatenate([rng.integers(2000, 8000, half), rng.integers(50, 500, N - half)])
        pout = rng.integers(1, 500, N)
        Q = rng.uniform(0, 10, N)
        smith = np.argsort(O / pin, kind="stable")
        c_min = cost_of(smith, L0, O, pin, pout)
        B = int(c_min * (1.0 + delta)) + 1

        # Planted path alternates low-Smith and high-Smith nodes
        alt = np.empty(N, int)
        alt[0::2] = smith[:half]
        alt[1::2] = smith[half:]
        S = rng.uniform(0, 25, (N, N))
        S[alt[:-1], alt[1:]] = rng.uniform(85, 100, N - 1)
        # Also give moderate gain for pairs separated by ~50 in Smith order
        R = rng.uniform(0, 0.3, (N, N))
        write_inst(f"tA2_bimodal_d{delta:g}", N, L0, B, Q, O, pin, pout, S, R, [], [(1, N)] * N)

    # --- Family B: Heavy risk + Cost + Gain 3-way tradeoff ---
    for delta, rkind in [(0.01, "smith_risk"), (0.05, "smith_risk"), (0.2, "smith_risk"),
                         (0.02, "sparse_safe"), (0.1, "sparse_safe"), (0.05, "corr_heavy")]:
        N = 400
        L0 = 2000
        O = rng.integers(200, 30000, N)
        pin = rng.integers(20, 4000, N)
        pout = rng.integers(1, 500, N)
        Q = rng.uniform(0, 15, N)
        smith = np.argsort(O / pin, kind="stable")
        srank = np.empty(N, int)
        srank[smith] = np.arange(N)
        c_min = cost_of(smith, L0, O, pin, pout)
        B = int(c_min * (1.0 + delta)) + 1

        if rkind == "smith_risk":
            # Moving along Smith order has high risk; jumping slightly has low risk
            diff = np.abs(srank[:, None] - srank[None, :])
            R = np.where(diff <= 15, rng.uniform(0.75, 1.0, (N, N)), rng.uniform(0.0, 0.15, (N, N)))
            S = rng.uniform(0, 100, (N, N))
        elif rkind == "sparse_safe":
            # Only 6% of edges are safe (R~0), rest have R~0.85..1.0
            R = rng.uniform(0.8, 1.0, (N, N))
            safe = rng.random((N, N)) < 0.06
            R[safe] = rng.uniform(0.0, 0.03, safe.sum())
            S = rng.uniform(0, 100, (N, N))
        else:
            # High S => High R (strong conflict), plus cost
            S = rng.uniform(0, 100, (N, N))
            R = np.clip((S / 100.0) ** 1.2 + rng.normal(0, 0.05, (N, N)), 0, 1)
        write_inst(f"tB_{rkind}_d{delta:g}", N, L0, B, Q, O, pin, pout, S, R, [], [(1, N)] * N)

    # --- Family C: Many windows / anchors + tight budget ---
    for wtype, delta in [("narrow", 0.005), ("narrow", 0.02), ("narrow", 0.1),
                         ("anchors", 0.005), ("anchors", 0.02), ("anchors", 0.1)]:
        N = 350
        L0 = 1000
        O = rng.integers(100, 25000, N)
        pin = rng.integers(10, 3000, N)
        pout = rng.integers(1, 500, N)
        Q = rng.uniform(0, 20, N)
        smith = np.argsort(O / pin, kind="stable")
        # Perturb Smith slightly to create feasible reference perm
        perm = smith.copy()
        for _ in range(N // 10):
            i = int(rng.integers(0, N - 10))
            j = i + int(rng.integers(1, 10))
            perm[i], perm[j] = perm[j], perm[i]
        pos = np.empty(N, int)
        pos[perm] = np.arange(N)
        c0 = cost_of(perm, L0, O, pin, pout)
        B = int(c0 * (1.0 + delta)) + 1

        win = [(1, N)] * N
        if wtype == "narrow":
            w = 18
            win = [(max(1, pos[i] + 1 - int(rng.integers(2, w))),
                    min(N, pos[i] + 1 + int(rng.integers(2, w)))) for i in range(N)]
        else:
            for i in rng.choice(N, N // 7, replace=False):
                win[i] = (pos[i] + 1, pos[i] + 1)

        # Roles S + moderate R
        K = 6
        g = rng.integers(0, K, N)
        Mmat = rng.uniform(0, 100, (K, K))
        S = np.clip(Mmat[g][:, g] + rng.normal(0, 10, (N, N)), 0, 100)
        R = rng.uniform(0, 0.5, (N, N))
        write_inst(f"tC_{wtype}_d{delta:g}", N, L0, B, Q, O, pin, pout, S, R, [], win)

    # --- Family D: Structured DAGs + tight budget ---
    for dtype, delta in [("chains", 0.005), ("chains", 0.02), ("chains", 0.1),
                         ("layered", 0.01), ("layered", 0.05), ("dense_win", 0.02)]:
        N = 400
        L0 = 1000
        O = rng.integers(100, 30000, N)
        pin = rng.integers(10, 4000, N)
        pout = rng.integers(1, 500, N)
        Q = rng.uniform(0, 15, N)
        smith = np.argsort(O / pin, kind="stable")
        edges = []
        win = [(1, N)] * N

        if dtype == "chains":
            # 16 chains of length 25; within each chain, reverse some pairs to create Sidney clumps
            perm = smith.copy()
            for s in range(0, N, 25):
                seg = perm[s:s + 25].copy()
                # reverse a few sub-blocks inside the chain
                for k in range(0, 20, 5):
                    seg[k:k + 4] = seg[k:k + 4][::-1]
                perm[s:s + 25] = seg
            # Now interleave chains in perm? No, keep chains as disjoint sets of 25 nodes
            # Actually, assign each node to chain c = rank % 16 so chains span the whole Smith range!
            chains = [[] for _ in range(16)]
            for r, u in enumerate(smith):
                chains[r % 16].append(u)
            # Scramble adjacent pairs inside each chain to make Sidney clumps
            for ch in chains:
                for k in range(0, len(ch) - 3, 4):
                    ch[k], ch[k + 2] = ch[k + 2], ch[k]
                for a, b in zip(ch[:-1], ch[1:]):
                    edges.append((a, b))
            # Build a feasible reference perm by interleaving chains
            perm = np.array([chains[c][k] for k in range(25) for c in range(16)])
        elif dtype == "layered":
            # 10 layers of 40 nodes
            perm = smith.copy()
            for l in range(9):
                src = perm[l * 40:(l + 1) * 40]
                dst = perm[(l + 1) * 40:(l + 2) * 40]
                for _ in range(350):
                    a = int(rng.choice(src))
                    b = int(rng.choice(dst))
                    edges.append((a, b))
            edges = list(set(edges))
        else:
            # Dense DAG + narrow windows
            perm = smith.copy()
            for _ in range(N // 8):
                i = int(rng.integers(0, N - 15))
                j = i + int(rng.integers(1, 15))
                perm[i], perm[j] = perm[j], perm[i]
            pos = np.empty(N, int)
            pos[perm] = np.arange(N)
            seen = set()
            while len(edges) < 3000:
                a, b = int(rng.integers(0, N)), int(rng.integers(0, N))
                if a == b:
                    continue
                if pos[a] > pos[b]:
                    a, b = b, a
                if (a, b) not in seen and pos[b] - pos[a] < 45:
                    seen.add((a, b))
                    edges.append((a, b))
            win = [(max(1, pos[i] + 1 - int(rng.integers(3, 25))),
                    min(N, pos[i] + 1 + int(rng.integers(3, 25)))) for i in range(N)]

        c0 = cost_of(perm, L0, O, pin, pout)
        B = int(c0 * (1.0 + delta)) + 1
        S = rng.uniform(0, 100, (N, N))
        R = rng.uniform(0, 0.4, (N, N))
        write_inst(f"tD_{dtype}_d{delta:g}", N, L0, B, Q, O, pin, pout, S, R, edges, win)

    # --- Family E: Low-Q sparse-S nonlinear log(Q+G) vs tight budget ---
    for delta in [0.005, 0.02, 0.1, 0.3]:
        N = 400
        L0 = 1000
        O = rng.integers(100, 35000, N)
        pin = rng.integers(10, 4000, N)
        pout = rng.integers(1, 500, N)
        Q = rng.uniform(0, 0.5, N)  # very small Q!
        smith = np.argsort(O / pin, kind="stable")
        c_min = cost_of(smith, L0, O, pin, pout)
        B = int(c_min * (1.0 + delta)) + 1
        S = rng.uniform(0, 3, (N, N))
        m = rng.random((N, N)) < 0.03
        S[m] = rng.uniform(70, 100, m.sum())
        R = rng.uniform(0, 0.6, (N, N))
        write_inst(f"tE_lowq_sparse_d{delta:g}", N, L0, B, Q, O, pin, pout, S, R, [], [(1, N)] * N)

    print(f"Generated {len(list(OUT.glob('*.in')))} targeted instances in {OUT}")


if __name__ == "__main__":
    main()
