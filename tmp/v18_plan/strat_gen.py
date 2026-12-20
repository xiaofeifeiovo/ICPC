#!/usr/bin/env python3
"""Stratified 25-position online-matched generator for CF 2291A (v17 improvement plan).

Generates multiples of 25 instances (1 copy = 25 online positions across 6 strata:
  F1 (6), sp10 (2), ssq (2), corr (1), F2 (10), F3 (4))
and records a complete manifest.json with hashes, seeds, and verified features.
"""
import argparse
import hashlib
import json
import math
import sys
from pathlib import Path
import numpy as np

# Stratum weights matching online preliminary distribution (sum = 25)
STRATUM_WEIGHTS = {
    "F1": 6,
    "sp10": 2,
    "ssq": 2,
    "corr": 1,
    "F2": 10,
    "F3": 4,
}

# Exact 25-position specifications from decoded gen-4 probes (s1-s8)
POS_SPECS = [
    # F1 (6): positions 1, 2, 11, 14, 15, 24
    dict(pos=1,  stratum="F1",   sub="F1",       n_rng=(320, 330), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=2,  stratum="F1",   sub="F1",       n_rng=(394, 404), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=11, stratum="F1",   sub="F1",       n_rng=(256, 266), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=14, stratum="F1",   sub="F1",       n_rng=(384, 393), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=15, stratum="F1",   sub="F1",       n_rng=(479, 489), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=24, stratum="F1",   sub="F1",       n_rng=(118, 128), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),

    # sp10 (2): positions 10, 23 (Q ~ 0, directed sparse high gain, ~500, two chain lengths)
    dict(pos=10, stratum="sp10", sub="sp10_c1",  n_rng=(500, 500), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="sp10",  rk="unif", qk="zero"),
    dict(pos=23, stratum="sp10", sub="sp10_c2",  n_rng=(500, 500), m_rng=(0.8, 1.48), win="wide",   t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(16, 36),  sk="sp10",  rk="unif", qk="zero"),

    # ssq (2): positions 6, 19 (symmetric sparse S, asymmetric R, Q ~ U(5,100))
    dict(pos=6,  stratum="ssq",  sub="ssq_500",  n_rng=(500, 500), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="ssq",   rk="unif", qk="unif"),
    dict(pos=19, stratum="ssq",  sub="ssq_325",  n_rng=(320, 330), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="ssq",   rk="unif", qk="unif"),

    # corr (1): position 13 (cn10q center, varying noise)
    dict(pos=13, stratum="corr", sub="cn10q",    n_rng=(500, 500), m_rng=(0.6, 1.4), win="wide",    t_rng=(-0.7, 0.0),  cs_rng=(0.50, 0.75), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="cn",   qk="unif"),

    # F2 (10): 4 normal (3, 4, 16, 17), 2 anchors (7, 20), 2 low-risk (8, 21), 2 narrow-S (9, 22)
    dict(pos=3,  stratum="F2",   sub="F2_norm",  n_rng=(500, 500), m_rng=(0.6, 1.4), win="med",     t_rng=(-1.3, -0.7), cs_rng=(0.75, 0.88), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=4,  stratum="F2",   sub="F2_norm",  n_rng=(352, 361), m_rng=(0.6, 1.4), win="med",     t_rng=(-1.3, -0.7), cs_rng=(0.88, 0.96), sp_rng=(0.3, 1.0), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=16, stratum="F2",   sub="F2_norm",  n_rng=(193, 202), m_rng=(0.6, 1.4), win="med",     t_rng=(-1.3, -0.7), cs_rng=(0.75, 0.88), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=17, stratum="F2",   sub="F2_norm",  n_rng=(416, 425), m_rng=(0.8, 1.48), win="med",    t_rng=(-1.3, -0.7), cs_rng=(0.88, 0.96), sp_rng=(0.3, 1.0), ch_rng=(16, 36),  sk="unif",  rk="unif", qk="unif"),
    dict(pos=7,  stratum="F2",   sub="F2_anch",  n_rng=(118, 128), m_rng=(0.6, 1.4), win="anchors", t_rng=(-1.3, -0.7), cs_rng=(0.88, 0.96), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=20, stratum="F2",   sub="F2_anch",  n_rng=(55, 64),   m_rng=(0.6, 1.4), win="anchors", t_rng=(-1.3, -0.7), cs_rng=(0.88, 0.96), sp_rng=(1.0, 2.5), ch_rng=(6, 16),   sk="unif",  rk="unif", qk="unif"),
    dict(pos=8,  stratum="F2",   sub="F2_lowr",  n_rng=(320, 330), m_rng=(1.6, 3.8), win="med",     t_rng=(-1.3, -0.7), cs_rng=(0.75, 0.88), sp_rng=(1.0, 2.5), ch_rng=(16, 36),  sk="unif",  rk="low",  qk="unif"),
    dict(pos=21, stratum="F2",   sub="F2_lowr",  n_rng=(352, 361), m_rng=(1.6, 3.8), win="med",     t_rng=(-1.3, -0.7), cs_rng=(0.75, 0.88), sp_rng=(1.0, 2.5), ch_rng=(16, 36),  sk="unif",  rk="low",  qk="unif"),
    dict(pos=9,  stratum="F2",   sub="F2_mid",   n_rng=(394, 404), m_rng=(0.9, 1.48), win="med",    t_rng=(-1.3, -0.7), cs_rng=(0.88, 0.96), sp_rng=(1.0, 2.5), ch_rng=(36, 81),  sk="mid",   rk="unif", qk="unif"),
    dict(pos=22, stratum="F2",   sub="F2_mid",   n_rng=(437, 446), m_rng=(0.9, 1.48), win="med",    t_rng=(-1.3, -0.7), cs_rng=(0.88, 0.96), sp_rng=(1.0, 2.5), ch_rng=(36, 81),  sk="mid",   rk="unif", qk="unif"),

    # F3 (4): 2 with small margin (5, 18), 2 razor-tight (12, 25)
    dict(pos=5,  stratum="F3",   sub="F3_mgn",   n_rng=(447, 457), m_rng=(4.5, 7.8),  win="med",    t_rng=(-2.0, -1.3), cs_rng=(0.88, 0.96), sp_rng=(1.0, 2.5), ch_rng=(36, 81),  sk="unif",  rk="unif", qk="unif"),
    dict(pos=18, stratum="F3",   sub="F3_mgn",   n_rng=(500, 500), m_rng=(4.5, 7.8),  win="med",    t_rng=(-2.0, -1.3), cs_rng=(0.88, 0.96), sp_rng=(1.0, 2.5), ch_rng=(36, 81),  sk="unif",  rk="unif", qk="unif"),
    dict(pos=12, stratum="F3",   sub="F3_tight", n_rng=(447, 457), m_rng=(8.5, 11.0), win="med",    t_rng=(-2.0, -1.3), cs_rng=(0.96, 0.999), sp_rng=(0.3, 1.0), ch_rng=(81, 181), sk="unif", rk="unif", qk="unif"),
    dict(pos=25, stratum="F3",   sub="F3_tight", n_rng=(479, 489), m_rng=(8.5, 10.3), win="med",    t_rng=(-2.0, -1.3), cs_rng=(0.96, 0.999), sp_rng=(0.3, 1.0), ch_rng=(81, 181), sk="unif", rk="unif", qk="unif"),
]

# Generator profiles:
#   "raw": close to original ogen/sgen behavior (control baseline)
#   "cal": calibrated center distribution (adjusted only on calibration set)
#   "shiftB": shifted distribution for Sealed B (varies sparsity, corr noise, edge span, budget tightness)
PROFILES = {
    "raw": dict(
        f1_cs_hi=0.75,
        f1_cs_lo=0.50,
        f1_t_lo=-0.70,
        f1_t_hi=0.0,
        perm_swaps=(0.02, 0.10, 0.30),
        win_asym=0.0,
        sp10_d=0.10,
        ssq_d=0.10,
        corr_sigmas=(0.10,),
        loc_prob=0.50,
        loc_span_frac=0.20,
        f2_t_shift=0.0,
    ),
    "cal": dict(
        # Calibrated to match online Cost/B, quality, risk/edge, and 2.0s->4.35s response
        # strictly within the decoded s1-s8 probe bins.
        f1_cs_hi=0.61,
        f1_cs_lo=0.50,
        f1_t_lo=-0.42,
        f1_t_hi=-0.02,
        f2_cs_lo_cap=0.83,   # within [0.75, 0.88)
        f2_cs_hi_cap=0.925,  # within [0.88, 0.96)
        f3_mgn_cs_cap=0.925, # within [0.88, 0.96)
        perm_swaps=(0.02, 0.07, 0.16),
        win_asym=0.22,
        sp10_d=0.09,
        ssq_d=0.06,          # 1-(1-0.06)^2 = 11.6% undirected high-gain rate
        corr_sigmas=(0.06, 0.09, 0.12),
        loc_prob=0.50,
        loc_span_frac=0.22,
        f2_t_shift=0.0,
    ),
    "shiftB": dict(
        # Shifted distribution for Sealed B: changes sparsity, corr noise, DAG span, budget tightness,
        # and planted-order Smith deviation while preserving stratum weights & valid constraints.
        f1_cs_hi=0.72,
        f1_cs_lo=0.52,
        f1_t_lo=-0.68,
        f1_t_hi=-0.10,
        f2_cs_lo_cap=0.88,
        f2_cs_hi_cap=0.96,
        f3_mgn_cs_cap=0.96,
        perm_swaps=(0.08, 0.25, 0.50),
        win_asym=0.45,
        sp10_d_choices=(0.06, 0.14),
        ssq_d_choices=(0.04, 0.11),
        corr_sigmas=(0.05, 0.18, 0.28),
        loc_prob=0.75,
        loc_span_frac=0.14,
        f2_t_shift=-0.12,
    ),
}


def compute_cost(order, L0, O, P, Po):
    T = L0 + np.concatenate([[0], np.cumsum(O[order])[:-1]])
    return int((P[order] * T).sum() + (Po * O).sum())


def longest_chain(N, edges):
    adj = [[] for _ in range(N)]
    ind = [0] * N
    for u, v in edges:
        adj[u].append(v)
        ind[v] += 1
    q = [i for i in range(N) if ind[i] == 0]
    dp = [1] * N
    head = 0
    while head < len(q):
        u = q[head]
        head += 1
        du = dp[u] + 1
        for v in adj[u]:
            if du > dp[v]:
                dp[v] = du
            ind[v] -= 1
            if ind[v] == 0:
                q.append(v)
    return max(dp) if N > 0 else 0


def sample_costs_and_budget(rng, N, tlo, thi, clo, chi, slo, shi):
    for _ in range(2500):
        L0 = int(rng.integers(1, 200001))
        O = rng.integers(0, int(rng.choice([100, 2000, 50000])) + 1, N)
        P = rng.integers(1, int(rng.choice([10, 1000, 10000])) + 1, N)
        Po = rng.integers(1, int(rng.choice([10, 1000, 10000])) + 1, N)
        smith = np.array(sorted(range(N), key=lambda a: (O[a] / P[a], -P[a], a)))
        cs = compute_cost(smith, L0, O, P, Po)
        cr = compute_cost(smith[::-1], L0, O, P, Po)
        if cr <= cs:
            continue
        # Sample target Cs/B and t jointly or check ratio constraints
        t = 10.0 ** rng.uniform(tlo, thi)
        B = int(cs + t * (cr - cs))
        if B < 1:
            continue
        csb = cs / B
        sp = (cr - cs) / B
        if clo <= csb < chi and slo <= sp < shi:
            return L0, O, P, Po, smith, B, cs, cr
    return None


def sample_dag(rng, N, pos, m_rng, ch_rng, loc_prob, loc_span_frac):
    ch_lo, ch_hi = ch_rng
    # Try multiple DAG constructions to hit exact chain-length bin [ch_lo, ch_hi)
    for attempt in range(40):
        md = float(rng.uniform(*m_rng))
        m = int(min(5000, round(md * N), N * (N - 1) // 2))
        E = []
        seen = set()
        # Determine strategy depending on target chain length relative to M/N
        need_chain = ch_lo >= 16 and md < 2.0
        if need_chain:
            # Plant a backbone chain near target length + random DAG edges respecting span
            target_c = int(rng.integers(ch_lo, min(ch_hi, N) + 1))
            # Pick target_c sorted positions along perm
            chosen_pos = np.sort(rng.choice(N, min(N, target_c), replace=False))
            inv_pos = np.empty(N, int)
            inv_pos[pos] = np.arange(N)
            for k in range(len(chosen_pos) - 1):
                a, b = int(inv_pos[chosen_pos[k]]), int(inv_pos[chosen_pos[k + 1]])
                if (a, b) not in seen:
                    seen.add((a, b))
                    E.append((a, b))
            span = max(30, int(N * rng.uniform(0.18, 0.50)))
            use_loc = bool(rng.random() < loc_prob)
        elif ch_lo >= 36:
            # Dense DAG: tune span so chain length lands in [ch_lo, ch_hi)
            use_loc = bool(rng.random() < 0.35)
            span = max(40, int(N * rng.uniform(0.15, 0.45))) if use_loc else N
        else:
            use_loc = bool(rng.random() < loc_prob)
            span = max(40, int(N * loc_span_frac)) if use_loc else N

        tries = 0
        max_tries = max(20000, m * 25)
        while len(E) < m and tries < max_tries:
            tries += 1
            a = int(rng.integers(0, N))
            b = int(rng.integers(0, N))
            if a == b:
                continue
            if pos[a] > pos[b]:
                a, b = b, a
            if use_loc and (pos[b] - pos[a] > span):
                continue
            if (a, b) in seen:
                continue
            seen.add((a, b))
            E.append((a, b))
        if len(E) < int(0.9 * m):
            continue
        lc = longest_chain(N, E)
        if ch_lo <= lc < ch_hi:
            return E, lc, md, use_loc
        # Adjust span heuristically if too long/short
        if attempt >= 10:
            # Fine control: if lc >= ch_hi, make edges globally spread; if lc < ch_lo, add a short backbone
            E2 = []
            seen2 = set()
            inv_pos = np.empty(N, int)
            inv_pos[pos] = np.arange(N)
            if lc < ch_lo:
                target_c = int(rng.integers(ch_lo, min(ch_hi, N) + 1))
                chosen_pos = np.sort(rng.choice(N, min(N, target_c), replace=False))
                for k in range(len(chosen_pos) - 1):
                    a, b = int(inv_pos[chosen_pos[k]]), int(inv_pos[chosen_pos[k + 1]])
                    seen2.add((a, b))
                    E2.append((a, b))
            # Fill rest with random global edges (with min jump if avoiding long chains)
            min_jump = max(1, N // (ch_hi - 1)) if lc >= ch_hi else 1
            t2 = 0
            while len(E2) < m and t2 < m * 40:
                t2 += 1
                a = int(rng.integers(0, N))
                b = int(rng.integers(0, N))
                if a == b:
                    continue
                if pos[a] > pos[b]:
                    a, b = b, a
                if pos[b] - pos[a] < min_jump:
                    continue
                if (a, b) in seen2:
                    continue
                seen2.add((a, b))
                E2.append((a, b))
            lc2 = longest_chain(N, E2)
            if ch_lo <= lc2 < ch_hi and len(E2) >= int(0.9 * m):
                return E2, lc2, len(E2) / N, False
    return None


def sample_windows(rng, N, pos, win_kind, win_asym):
    for _ in range(50):
        if win_kind == "wide":
            h = float(rng.uniform(0.92, 1.0))
        elif win_kind == "med":
            h = float(rng.uniform(0.42, 0.65))
        else:  # anchors
            h = float(rng.uniform(0.40, 0.65))

        win = []
        # Asymmetric window shift parameter
        asym_bias = float(rng.uniform(-win_asym, win_asym)) if win_asym > 0 else 0.0
        hl = max(0.05, min(1.0, h * (1.0 + asym_bias)))
        hr = max(0.05, min(1.0, h * (1.0 - asym_bias)))
        for i in range(N):
            p = int(pos[i]) + 1
            dl = int(rng.integers(0, int(hl * N) + 1))
            dr = int(rng.integers(0, int(hr * N) + 1))
            win.append((max(1, p - dl), min(N, p + dr)))
        anch_cnt = 0
        if win_kind == "anchors":
            k = max(3, int(round(N * rng.uniform(0.09, 0.16))))
            for i in rng.choice(N, k, replace=False):
                p = int(pos[int(i)]) + 1
                win[int(i)] = (p, p)
            anch_cnt = sum(l == r for l, r in win)
        avg_w = sum(r - l + 1 for l, r in win) / (N * N)
        pc = sum(l == r for l, r in win)
        full = all(l == 1 and r == N for l, r in win)
        if full:
            continue
        if win_kind == "anchors":
            if pc >= max(3, N // 25):
                return win, avg_w, pc
        elif win_kind == "wide":
            if avg_w > 0.60 and pc < max(3, N // 25):
                return win, avg_w, pc
        elif win_kind == "med":
            if 0.30 < avg_w <= 0.60 and pc < max(3, N // 25):
                return win, avg_w, pc
    return None


def build_instance(rng, spec, prof):
    N = int(rng.integers(spec["n_rng"][0], spec["n_rng"][1] + 1))
    tlo, thi = spec["t_rng"]
    clo, chi = spec["cs_rng"]
    slo, shi = spec["sp_rng"]
    if spec["stratum"] in ("F1", "sp10", "ssq", "corr"):
        clo = max(clo, prof["f1_cs_lo"])
        chi = min(chi, prof["f1_cs_hi"])
        tlo = max(tlo, prof["f1_t_lo"])
        thi = min(thi, prof["f1_t_hi"])
    elif spec["stratum"] == "F2":
        if prof["f2_t_shift"] != 0.0:
            tlo = max(-1.3, tlo + prof["f2_t_shift"])
            thi = min(-0.7, thi + prof["f2_t_shift"])
        if clo < 0.80 and "f2_cs_lo_cap" in prof:
            chi = min(chi, prof["f2_cs_lo_cap"])
        elif clo >= 0.85 and "f2_cs_hi_cap" in prof:
            chi = min(chi, prof["f2_cs_hi_cap"])
    elif spec["stratum"] == "F3" and clo < 0.95 and "f3_mgn_cs_cap" in prof:
        chi = min(chi, prof["f3_mgn_cs_cap"])

    res = sample_costs_and_budget(rng, N, tlo, thi, clo, chi, slo, shi)
    if res is None:
        # Fallback to spec bounds if narrowed profile bounds failed
        res = sample_costs_and_budget(rng, N, *spec["t_rng"], *spec["cs_rng"], *spec["sp_rng"])
    if res is None:
        return None
    L0, O, P, Po, smith, B, cs, cr = res

    # Hidden feasible permutation: Smith with random transpositions kept if cost <= B
    perm = smith.copy()
    swap_mult = float(rng.choice(prof["perm_swaps"]))
    n_swaps = int(swap_mult * N)
    accepted_swaps = 0
    for _ in range(n_swaps):
        i, j = rng.integers(0, N, 2)
        if i == j:
            continue
        q = perm.copy()
        q[i], q[j] = q[j], q[i]
        if compute_cost(q, L0, O, P, Po) <= B:
            perm = q
            accepted_swaps += 1
    pos = np.empty(N, int)
    pos[perm] = np.arange(N)

    dag_res = sample_dag(rng, N, pos, spec["m_rng"], spec["ch_rng"], prof["loc_prob"], prof["loc_span_frac"])
    if dag_res is None:
        return None
    E, lc, md, use_loc = dag_res

    win_res = sample_windows(rng, N, pos, spec["win"], prof["win_asym"])
    if win_res is None:
        return None
    win, avg_w, pc = win_res

    # S matrix
    sk = spec["sk"]
    if sk == "unif":
        S = rng.uniform(0, 100, (N, N))
        sp_rate = 1.0
    elif sk == "mid":
        S = rng.uniform(25, 75, (N, N))
        sp_rate = 1.0
    elif sk == "sp10":
        d = float(rng.choice(prof["sp10_d_choices"])) if "sp10_d_choices" in prof else prof["sp10_d"]
        S = rng.uniform(0, 10, (N, N))
        m = rng.random((N, N)) < d
        S[m] = rng.uniform(50, 100, m.sum())
        sp_rate = d
    elif sk == "ssq":
        d = float(rng.choice(prof["ssq_d_choices"])) if "ssq_d_choices" in prof else prof["ssq_d"]
        S = rng.uniform(0, 10, (N, N))
        m = rng.random((N, N)) < d
        S[m] = rng.uniform(50, 100, m.sum())
        S = np.maximum(S, S.T)
        sp_rate = float(1.0 - (1.0 - d) ** 2)
    else:
        raise ValueError(sk)
    np.fill_diagonal(S, 0)
    S = np.round(S, 3)

    # R matrix
    rk = spec["rk"]
    sigma_used = None
    if rk == "unif":
        R = rng.uniform(0, 1, (N, N))
    elif rk == "low":
        R = rng.uniform(0, 0.5, (N, N))
    elif rk == "cn":
        sigma_used = float(rng.choice(prof["corr_sigmas"]))
        R = np.clip(S / 100.0 + rng.normal(0, sigma_used, (N, N)), 0, 1)
    else:
        raise ValueError(rk)
    np.fill_diagonal(R, 0)
    R = np.round(R, 3)

    # Q vector
    if spec["qk"] == "zero":
        Q = np.zeros(N)
    else:
        Q = np.round(rng.uniform(5, 100, N), 3)

    # Verify planted permutation strictly satisfies ALL constraints
    planted_cost = compute_cost(perm, L0, O, P, Po)
    assert planted_cost <= B, f"planted cost {planted_cost} > B {B}"
    for u, v in E:
        assert pos[u] < pos[v], "DAG violated by planted perm"
    for i in range(N):
        l, r = win[i]
        assert l <= pos[i] + 1 <= r, "Window violated by planted perm"

    # Compute exact features for manifest verification
    mask_off = ~np.eye(N, dtype=bool)
    S_off = S[mask_off]
    R_off = R[mask_off]
    corr_sr = float(np.corrcoef(S_off, R_off)[0, 1]) if S_off.std() > 1e-9 and R_off.std() > 1e-9 else 0.0
    S_sym = float(np.corrcoef(S_off, S.T[mask_off])[0, 1]) if S_off.std() > 1e-9 else 1.0
    mean_disp = float(np.mean(np.abs(pos - np.argsort(smith))))
    # Wait: smith_rk[u] is position of u in smith
    smith_rk = np.empty(N, int)
    smith_rk[smith] = np.arange(N)
    mean_disp = float(np.mean(np.abs(pos - smith_rk)))

    feat = dict(
        N=N,
        M=len(E),
        M_over_N=round(len(E) / N, 3),
        chain=int(lc),
        avg_win_frac=round(avg_w, 4),
        pinned_cnt=int(pc),
        cs_over_B=round(cs / B, 4),
        log10_t=round(math.log10((B - cs) / (cr - cs)), 4),
        spread_over_B=round((cr - cs) / B, 4),
        planted_cb=round(planted_cost / B, 4),
        planted_smith_disp=round(mean_disp, 2),
        S_mean=round(float(S_off.mean()), 2),
        S_high_frac=round(float((S_off >= 50).mean()), 4),
        S_sym=round(S_sym, 4),
        R_mean=round(float(R_off.mean()), 4),
        corr_SR=round(corr_sr, 4),
        Q_over_U=round(float(Q.sum() / (Q.sum() + 100 * (N - 1))), 4),
        sigma=sigma_used,
        sp_rate=sp_rate,
        dag_local=use_loc,
    )
    return (N, L0, B, Q, O, P, Po, S, R, E, win), feat


def write_instance(path, inst):
    N, L0, B, Q, O, P, Po, S, R, E, win = inst
    lines = [f"{N} {L0} {B}\n"]
    lines.extend(f"{Q[i]:.3f} {O[i]} {P[i]} {Po[i]}\n" for i in range(N))
    for row in S:
        lines.append(" ".join(f"{x:.3f}".rstrip("0").rstrip(".") for x in row) + "\n")
    for row in R:
        lines.append(" ".join(f"{x:.3f}".rstrip("0").rstrip(".") for x in row) + "\n")
    lines.append(f"{len(E)}\n")
    lines.extend(f"{a + 1} {b + 1}\n" for a, b in E)
    lines.extend(f"{l} {r}\n" for l, r in win)
    content = "".join(lines)
    path.write_text(content)
    return hashlib.sha256(content.encode()).hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("outdir")
    ap.add_argument("--copies", type=int, default=2, help="Number of 25-case sets (2=50, 4=100)")
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--profile", choices=list(PROFILES.keys()), default="cal")
    ap.add_argument("--prefix", default="p")
    # Optional calibration overrides
    ap.add_argument("--f1-cs-hi", type=float, default=None)
    ap.add_argument("--f1-t-lo", type=float, default=None)
    args = ap.parse_args()

    out = Path(args.outdir)
    out.mkdir(parents=True, exist_ok=True)
    prof = dict(PROFILES[args.profile])
    if args.f1_cs_hi is not None:
        prof["f1_cs_hi"] = args.f1_cs_hi
    if args.f1_t_lo is not None:
        prof["f1_t_lo"] = args.f1_t_lo

    cases = []
    # Each (copy, pos) gets a deterministic independent sub-seed so copies are clean & reproducible
    for cp in range(args.copies):
        for spec in POS_SPECS:
            pos_id = spec["pos"]
            case_seed = args.seed * 10000 + cp * 100 + pos_id
            rng = np.random.default_rng(case_seed)
            built = None
            for _ in range(10):
                built = build_instance(rng, spec, prof)
                if built is not None:
                    break
            if built is None:
                raise RuntimeError(f"Failed to generate copy={cp} pos={pos_id} profile={args.profile}")
            inst, feat = built
            cname = f"{args.prefix}{args.seed}_c{cp}_p{pos_id:02d}_{spec['stratum']}_{spec['sub']}_n{feat['N']}"
            fpath = out / f"{cname}.in"
            sha = write_instance(fpath, inst)
            cases.append(dict(
                case=cname,
                path=str(fpath.resolve()),
                copy=cp,
                pos=pos_id,
                stratum=spec["stratum"],
                sub=spec["sub"],
                gen_seed=case_seed,
                sha256=sha,
                features=feat,
            ))

    manifest = dict(
        profile=args.profile,
        profile_params=prof,
        master_seed=args.seed,
        copies=args.copies,
        weights=STRATUM_WEIGHTS,
        cases=cases,
    )
    mpath = out / "manifest.json"
    mpath.write_text(json.dumps(manifest, indent=2))
    print(f"Generated {len(cases)} cases ({args.copies} x 25) into {out} [profile={args.profile}, seed={args.seed}]")
    # Print quick stratum summary
    for st in STRATUM_WEIGHTS:
        cs_list = [c["features"] for c in cases if c["stratum"] == st]
        print(f"  {st:<5s} n={len(cs_list):2d}  N={np.mean([x['N'] for x in cs_list]):5.1f}  "
              f"Cs/B={np.mean([x['cs_over_B'] for x in cs_list]):.3f}  "
              f"ch=[{min(x['chain'] for x in cs_list)},{max(x['chain'] for x in cs_list)}]  "
              f"win={np.mean([x['avg_win_frac'] for x in cs_list]):.3f}  "
              f"M/N={np.mean([x['M_over_N'] for x in cs_list]):.2f}  "
              f"corrSR={np.mean([x['corr_SR'] for x in cs_list]):+.3f}")


if __name__ == "__main__":
    main()
