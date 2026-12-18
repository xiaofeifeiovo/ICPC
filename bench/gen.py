#!/usr/bin/env python3
"""Deterministic benchmark generator and validator for Codeforces 2291A
(ICPC 2026 Online Challenge 2 - Multi-Agent Collaboration Routing).
"""

from __future__ import annotations

import functools
import heapq
import json
import math
import os
import re
import subprocess
import sys
import tempfile
import time
from collections import deque
from dataclasses import dataclass
from pathlib import Path
from typing import Any

import numpy as np

ROOT_DIR = Path(__file__).resolve().parent.parent
BENCH_DIR = Path(__file__).resolve().parent
CASES_DIR = BENCH_DIR / "cases"
MANIFEST_PATH = BENCH_DIR / "manifest.json"
SCORER_PATH = ROOT_DIR / "local_scorer"
SAMPLES_DIR = ROOT_DIR / "samples"

MAX_N = 500
MAX_L0 = 200_000
MAX_B = 10**15
MAX_O = 50_000
MAX_PIN = 10_000
MAX_POUT = 10_000
MAX_M = 5_000

REAL_RE = re.compile(r"^\d{1,3}(\.\d{1,3})?$")


def _build_fmt_table() -> tuple[list[str], frozenset[str], frozenset[str]]:
    table = [""] * 100_001
    for v in range(100_001):
        whole, frac = divmod(v, 1000)
        if frac == 0:
            s = str(whole)
        elif frac % 100 == 0:
            s = f"{whole}.{frac // 100}"
        elif frac % 10 == 0:
            s = f"{whole}.{frac // 10:02d}"
        else:
            s = f"{whole}.{frac:03d}"
        if not REAL_RE.fullmatch(s):
            raise AssertionError(f"Invalid formatted token: {s!r}")
        table[v] = s
    valid_q_s = frozenset(table)
    valid_r = frozenset(table[:1001])
    return table, valid_q_s, valid_r


FMT_TABLE, VALID_QS_TOKENS, VALID_R_TOKENS = _build_fmt_table()
FMT_GET = FMT_TABLE.__getitem__


def to_milli(arr: np.ndarray | list[float] | float, hi: float) -> np.ndarray:
    a = np.asarray(arr, dtype=np.float64)
    return np.rint(np.clip(a, 0.0, hi) * 1000.0).astype(np.int32)


def ceil_mul(val: int, num: int, den: int) -> int:
    return (val * num + den - 1) // den


def compute_cost(
    order_0: list[int] | np.ndarray,
    L0: int,
    O: np.ndarray,
    pin: np.ndarray,
    pout: np.ndarray,
) -> int:
    ctx = int(L0)
    cost = 0
    O_list = O.tolist()
    pin_list = pin.tolist()
    pout_list = pout.tolist()
    for a in order_0:
        ai = int(a)
        cost += pin_list[ai] * ctx + pout_list[ai] * O_list[ai]
        ctx += O_list[ai]
    return cost


def smith_order_indices(O: np.ndarray, pin: np.ndarray) -> np.ndarray:
    n = len(O)
    O_l = [int(x) for x in O]
    p_l = [int(x) for x in pin]

    def cmp(i: int, j: int) -> int:
        lhs = O_l[i] * p_l[j]
        rhs = O_l[j] * p_l[i]
        if lhs != rhs:
            return -1 if lhs < rhs else 1
        return -1 if i < j else (1 if i > j else 0)

    idx = list(range(n))
    idx.sort(key=functools.cmp_to_key(cmp))
    return np.array(idx, dtype=np.int32)


class _RatioNode:
    __slots__ = ("num", "den", "node", "ver")

    def __init__(self, num: int, den: int, node: int, ver: int) -> None:
        self.num = num
        self.den = den
        self.node = node
        self.ver = ver

    def __lt__(self, other: "_RatioNode") -> bool:
        lhs = self.num * other.den
        rhs = other.num * self.den
        if lhs != rhs:
            return lhs < rhs
        return (self.node, self.ver) < (other.node, other.ver)


def horn_opt(parent: list[int], O: np.ndarray, pin: np.ndarray) -> list[int]:
    """Exact Horn (1972) algorithm minimizing sum_{k} pin[pi_k] * (L0 + sum_{h<k} O[pi_h])
    subject to an out-forest precedence graph (`parent[i] == -1` for roots).
    """
    n = len(parent)
    sum_O = [int(x) for x in O]
    sum_pin = [int(x) for x in pin]
    seq = [[i] for i in range(n)]
    active = [True] * n
    done = [False] * n
    ver = [0] * n
    dsu = list(range(n))

    def find(x: int) -> int:
        while dsu[x] != x:
            dsu[x] = dsu[dsu[x]]
            x = dsu[x]
        return x

    heap: list[_RatioNode] = [
        _RatioNode(sum_O[i], sum_pin[i], i, 0) for i in range(n)
    ]
    heapq.heapify(heap)
    result: list[int] = []

    while heap:
        item = heapq.heappop(heap)
        v = item.node
        if not active[v] or ver[v] != item.ver:
            continue
        pv = parent[v]
        if pv == -1:
            active[v] = False
            done[v] = True
            result.extend(seq[v])
            continue
        u = find(pv)
        if done[u]:
            active[v] = False
            done[v] = True
            result.extend(seq[v])
        else:
            if u == v:
                raise ValueError("Cycle detected in parent array passed to horn_opt")
            sum_O[u] += sum_O[v]
            sum_pin[u] += sum_pin[v]
            seq[u].extend(seq[v])
            seq[v] = []
            active[v] = False
            dsu[v] = u
            ver[u] += 1
            heapq.heappush(heap, _RatioNode(sum_O[u], sum_pin[u], u, ver[u]))

    if len(result) != n:
        raise AssertionError("horn_opt did not output all nodes")
    return result


def greedy_smith_dag(n: int, edges_0: list[tuple[int, int]], O: np.ndarray, pin: np.ndarray) -> list[int]:
    """Naive Kahn greedy picking available node with minimum O_i / pin_i."""
    adj: list[list[int]] = [[] for _ in range(n)]
    indeg = [0] * n
    for u, v in edges_0:
        adj[u].append(v)
        indeg[v] += 1
    O_l = [int(x) for x in O]
    p_l = [int(x) for x in pin]
    heap = [_RatioNode(O_l[i], p_l[i], i, 0) for i in range(n) if indeg[i] == 0]
    heapq.heapify(heap)
    out: list[int] = []
    while heap:
        u = heapq.heappop(heap).node
        out.append(u)
        for v in adj[u]:
            indeg[v] -= 1
            if indeg[v] == 0:
                heapq.heappush(heap, _RatioNode(O_l[v], p_l[v], v, 0))
    if len(out) != n:
        raise AssertionError("DAG has a cycle")
    return out


def _self_test_horn() -> None:
    import itertools

    rng = np.random.default_rng(12345)
    for _ in range(40):
        n = int(rng.integers(2, 8))
        parent = [-1] * n
        for i in range(1, n):
            if rng.random() < 0.7:
                parent[i] = int(rng.integers(0, i))
        O = rng.integers(0, 20, size=n)
        pin = rng.integers(1, 20, size=n)
        pout = rng.integers(1, 5, size=n)
        L0 = int(rng.integers(1, 15))
        got = horn_opt(parent, O, pin)
        pos = {v: k for k, v in enumerate(got)}
        for i in range(n):
            assert parent[i] == -1 or pos[parent[i]] < pos[i]
        got_cost = compute_cost(got, L0, O, pin, pout)
        best = math.inf
        for perm in itertools.permutations(range(n)):
            pp = [0] * n
            for k, v in enumerate(perm):
                pp[v] = k
            if all(parent[i] == -1 or pp[parent[i]] < pp[i] for i in range(n)):
                c = compute_cost(perm, L0, O, pin, pout)
                if c < best:
                    best = c
        assert got_cost == best, f"Horn mismatch: {got_cost} vs {best}"


def sample_forward_edges(
    n: int,
    m: int,
    rng: np.random.Generator,
    close_frac: float = 0.0,
    close_span: int = 30,
    existing: set[tuple[int, int]] | None = None,
) -> list[tuple[int, int]]:
    max_pairs = n * (n - 1) // 2
    if m > max_pairs or m > MAX_M:
        raise ValueError(f"Requested M={m} exceeds limit for N={n}")
    edges: set[tuple[int, int]] = set(existing) if existing else set()
    if len(edges) > m:
        raise ValueError("Existing edges exceed requested M")
    if m == 0:
        return []

    target_close = min(m, len(edges) + int(round((m - len(edges)) * close_frac)))
    if target_close > len(edges) and close_span >= 1:
        max_close = sum(min(close_span, n - 1 - u) for u in range(n - 1))
        if target_close >= int(0.45 * max_close):
            pool = [
                (u, v)
                for u in range(n - 1)
                for v in range(u + 1, min(n, u + close_span + 1))
                if (u, v) not in edges
            ]
            need = min(len(pool), target_close - len(edges))
            if need > 0:
                chosen = rng.choice(len(pool), size=need, replace=False)
                for idx in chosen:
                    edges.add(pool[int(idx)])
        else:
            tries = 0
            limit = max(2000, (target_close - len(edges)) * 20)
            while len(edges) < target_close and tries < limit:
                tries += 1
                u = int(rng.integers(0, n - 1))
                hi = min(n, u + close_span + 1)
                v = int(rng.integers(u + 1, hi))
                edges.add((u, v))

    if len(edges) < m:
        if m >= int(0.35 * max_pairs):
            pool = [
                (u, v)
                for u in range(n - 1)
                for v in range(u + 1, n)
                if (u, v) not in edges
            ]
            need = m - len(edges)
            chosen = rng.choice(len(pool), size=need, replace=False)
            for idx in chosen:
                edges.add(pool[int(idx)])
        else:
            while len(edges) < m:
                u = int(rng.integers(0, n))
                v = int(rng.integers(0, n))
                if u == v:
                    continue
                if u > v:
                    u, v = v, u
                edges.add((u, v))

    return sorted(edges)


def make_windows(
    n: int,
    rng: np.random.Generator,
    w_lo: int,
    w_hi: int,
) -> tuple[np.ndarray, np.ndarray]:
    """Windows in 1-indexed position order around k = 1..n with width r-l in [w_lo, w_hi]."""
    l = np.empty(n, dtype=np.int32)
    r = np.empty(n, dtype=np.int32)
    for k in range(1, n + 1):
        w = int(rng.integers(w_lo, w_hi + 1)) if w_hi > w_lo else w_lo
        offset = int(rng.integers(0, w + 1)) if w > 0 else 0
        lk = max(1, k - offset)
        rk = min(n, lk + w)
        if rk < k:
            rk = k
            lk = max(1, rk - w)
        l[k - 1] = lk
        r[k - 1] = rk
    return l, r


def log_uniform_int(rng: np.random.Generator, lo: int, hi: int, size: int) -> np.ndarray:
    vals = np.exp(rng.uniform(math.log(lo), math.log(hi), size=size))
    return np.clip(np.rint(vals).astype(np.int64), lo, hi)


def reorder_by_smith(
    O: np.ndarray, pin: np.ndarray, pout: np.ndarray, Q: np.ndarray
) -> tuple[np.ndarray, np.ndarray, np.ndarray, np.ndarray]:
    idx = smith_order_indices(O, pin)
    return O[idx], pin[idx], pout[idx], Q[idx]


@dataclass
class RawInstance:
    """Instance specified in position order 0..N-1, so planted order is 0, 1, ..., N-1."""

    name: str
    family: str
    n: int
    L0: int
    B: int
    Q_m: np.ndarray  # int32, milli-units [0, 100000]
    O: np.ndarray  # int64, [0, 50000]
    pin: np.ndarray  # int64, [1, 10000]
    pout: np.ndarray  # int64, [1, 10000]
    S_m: np.ndarray  # int32 (n, n), milli-units [0, 100000], diag 0
    R_m: np.ndarray  # int32 (n, n), milli-units [0, 1000], diag 0
    edges_pos: list[tuple[int, int]]  # 0-indexed (u_pos, v_pos) with u_pos < v_pos
    l_pos: np.ndarray  # int32, 1-indexed [1, n], l_pos[k] <= k+1 <= r_pos[k]
    r_pos: np.ndarray  # int32, 1-indexed [1, n]
    notes: str = ""
    extra: dict[str, Any] | None = None


def parse_scorer_output(stdout: str, returncode: int) -> dict[str, Any]:
    res: dict[str, Any] = {
        "valid": False,
        "points": 0.0,
        "cost": None,
        "budget": None,
        "gain": None,
        "risk": None,
        "reason": "",
    }
    for raw_line in stdout.splitlines():
        line = raw_line.strip()
        if not line or ":" not in line:
            continue
        key, val = line.split(":", 1)
        key = key.strip().lower()
        val = val.strip()
        if key == "valid":
            res["valid"] = val == "yes"
        elif key == "reason":
            res["reason"] = val
        elif key == "points":
            res["points"] = float(val)
        elif key == "gain":
            res["gain"] = float(val)
        elif key == "risk":
            res["risk"] = float(val)
        elif key == "cost" and "/" in val:
            c_s, b_s = val.split("/", 1)
            res["cost"] = int(c_s.strip())
            res["budget"] = int(b_s.strip())
    if returncode != 0 and res["valid"]:
        res["valid"] = False
        res["reason"] = f"scorer exit {returncode}"
    return res


def run_scorer(in_path: Path, out_path: Path) -> dict[str, Any]:
    proc = subprocess.run(
        [str(SCORER_PATH), str(in_path), str(out_path)],
        capture_output=True,
        text=True,
        check=False,
    )
    return parse_scorer_output(proc.stdout, proc.returncode)


def compute_analytic_ub(
    n: int,
    L0: int,
    B: int,
    Q_m: np.ndarray,
    O: np.ndarray,
    pin: np.ndarray,
    pout: np.ndarray,
    S_m: np.ndarray,
    R_m: np.ndarray,
    edges_0: list[tuple[int, int]],
    l: np.ndarray,
    r: np.ndarray,
) -> dict[str, Any]:
    """Provably sound upper bound on Points via row/col max gain, row/col min risk,
    and unconstrained Smith's rule minimum cost.
    """
    q_sum = int(Q_m.sum()) / 1000.0
    upper = q_sum + 100.0 * (n - 1)
    s_idx = smith_order_indices(O, pin)
    smith_cost = compute_cost(s_idx, L0, O, pin, pout)

    if n == 1:
        pts_ub = 100.0 * math.exp(-smith_cost / B)
        return {
            "q_sum": q_sum,
            "upper": upper,
            "smith_cost": smith_cost,
            "g_ub": 0.0,
            "e_lb": 0.0,
            "analytic_ub": pts_ub,
        }

    # Consecutive pair (i, j) is possible only if i != j, (j, i) not in edges,
    # and there exists k in [1, n-1] with l[i] <= k <= r[i] and l[j] <= k+1 <= r[j].
    lo_k = np.maximum(l[:, None], l[None, :] - 1)
    hi_k = np.minimum(r[:, None], r[None, :] - 1)
    allowed = lo_k <= hi_k
    np.fill_diagonal(allowed, False)
    if edges_0:
        for u, v in edges_0:
            allowed[v, u] = False

    can_out = l < n
    can_end = r == n
    can_in = r > 1
    can_start = l == 1

    S_masked_hi = np.where(allowed, S_m, -1)
    row_max = S_masked_hi.max(axis=1)
    col_max = S_masked_hi.max(axis=0)

    out_nodes = np.flatnonzero(can_out)
    g_row = int(row_max[out_nodes].sum())
    if len(out_nodes) == n:
        end_candidates = np.flatnonzero(can_out & can_end)
        g_row -= int(row_max[end_candidates].min())

    in_nodes = np.flatnonzero(can_in)
    g_col = int(col_max[in_nodes].sum())
    if len(in_nodes) == n:
        start_candidates = np.flatnonzero(can_in & can_start)
        g_col -= int(col_max[start_candidates].min())

    g_ub = min(g_row, g_col) / 1000.0

    R_masked_lo = np.where(allowed, R_m, 10**9)
    row_min = R_masked_lo.min(axis=1)
    col_min = R_masked_lo.min(axis=0)

    e_row = int(row_min[out_nodes].sum())
    if len(out_nodes) == n:
        end_candidates = np.flatnonzero(can_out & can_end)
        e_row -= int(row_min[end_candidates].max())

    e_col = int(col_min[in_nodes].sum())
    if len(in_nodes) == n:
        start_candidates = np.flatnonzero(can_in & can_start)
        e_col -= int(col_min[start_candidates].max())

    e_lb = max(0, e_row, e_col) / 1000.0
    quality_ub = 1.0 if upper == 0.0 else min(1.0, (q_sum + g_ub) / upper)
    pts_ub = 100.0 * quality_ub * math.exp(-smith_cost / B) * math.exp(-0.002 * e_lb)

    return {
        "q_sum": q_sum,
        "upper": upper,
        "smith_cost": smith_cost,
        "g_ub": g_ub,
        "e_lb": e_lb,
        "analytic_ub": pts_ub,
    }


def validate_written_file(path: Path) -> None:
    """Strictly verify the serialized instance against every problem constraint."""
    tokens = path.read_text(encoding="ascii").split()
    pos = 0
    ntok = len(tokens)
    if ntok < 3:
        raise AssertionError(f"{path.name}: too few tokens")
    n = int(tokens[0])
    L0 = int(tokens[1])
    B = int(tokens[2])
    pos = 3
    assert 1 <= n <= MAX_N, f"{path.name}: bad N={n}"
    assert 1 <= L0 <= MAX_L0, f"{path.name}: bad L0={L0}"
    assert 1 <= B <= MAX_B, f"{path.name}: bad B={B}"

    valid_qs = VALID_QS_TOKENS
    valid_r = VALID_R_TOKENS

    for i in range(n):
        qt = tokens[pos]
        assert qt in valid_qs, f"{path.name}: bad Q[{i+1}]={qt!r}"
        oi = int(tokens[pos + 1])
        pi = int(tokens[pos + 2])
        po = int(tokens[pos + 3])
        assert 0 <= oi <= MAX_O, f"{path.name}: bad O[{i+1}]={oi}"
        assert 1 <= pi <= MAX_PIN, f"{path.name}: bad pin[{i+1}]={pi}"
        assert 1 <= po <= MAX_POUT, f"{path.name}: bad pout[{i+1}]={po}"
        pos += 4

    s_tokens = tokens[pos : pos + n * n]
    assert len(s_tokens) == n * n, f"{path.name}: truncated S"
    for t in s_tokens:
        if t not in valid_qs:
            raise AssertionError(f"{path.name}: bad S token {t!r}")
    for i in range(n):
        assert s_tokens[i * n + i] == "0", f"{path.name}: S[{i+1},{i+1}] != 0"
    pos += n * n

    r_tokens = tokens[pos : pos + n * n]
    assert len(r_tokens) == n * n, f"{path.name}: truncated R"
    for t in r_tokens:
        if t not in valid_r:
            raise AssertionError(f"{path.name}: bad R token {t!r}")
    for i in range(n):
        assert r_tokens[i * n + i] == "0", f"{path.name}: R[{i+1},{i+1}] != 0"
    pos += n * n

    m = int(tokens[pos])
    pos += 1
    assert 0 <= m <= MAX_M, f"{path.name}: bad M={m}"
    seen: set[tuple[int, int]] = set()
    adj: list[list[int]] = [[] for _ in range(n + 1)]
    indeg = [0] * (n + 1)
    for _ in range(m):
        u = int(tokens[pos])
        v = int(tokens[pos + 1])
        pos += 2
        assert 1 <= u <= n and 1 <= v <= n and u != v, f"{path.name}: bad edge {(u, v)}"
        assert (u, v) not in seen, f"{path.name}: duplicate edge {(u, v)}"
        seen.add((u, v))
        adj[u].append(v)
        indeg[v] += 1

    # Acyclicity check (Kahn)
    dq = deque(i for i in range(1, n + 1) if indeg[i] == 0)
    visited = 0
    while dq:
        u = dq.popleft()
        visited += 1
        for v in adj[u]:
            indeg[v] -= 1
            if indeg[v] == 0:
                dq.append(v)
    assert visited == n, f"{path.name}: precedence graph has a cycle"

    for i in range(n):
        li = int(tokens[pos])
        ri = int(tokens[pos + 1])
        pos += 2
        assert 1 <= li <= ri <= n, f"{path.name}: bad interval [{li}, {ri}]"

    assert pos == ntok, f"{path.name}: trailing tokens ({ntok - pos})"


def emit_and_verify(
    raw: RawInstance, relabel_rng: np.random.Generator, tmp_dir: Path, cases_dir: Path = CASES_DIR
) -> dict[str, Any]:
    n = raw.n
    assert raw.Q_m.shape == (n,)
    assert raw.O.shape == (n,) and raw.pin.shape == (n,) and raw.pout.shape == (n,)
    assert raw.S_m.shape == (n, n) and raw.R_m.shape == (n, n)
    np.fill_diagonal(raw.S_m, 0)
    np.fill_diagonal(raw.R_m, 0)

    # Random agent ID relabeling: pi_0[k] is the 0-indexed agent placed at position k.
    pi_0 = relabel_rng.permutation(n).astype(np.int32)
    inv = np.empty(n, dtype=np.int32)
    inv[pi_0] = np.arange(n, dtype=np.int32)

    Q_m = raw.Q_m[inv]
    O = raw.O[inv]
    pin = raw.pin[inv]
    pout = raw.pout[inv]
    S_m = raw.S_m[np.ix_(inv, inv)]
    R_m = raw.R_m[np.ix_(inv, inv)]
    l = raw.l_pos[inv]
    r = raw.r_pos[inv]
    edges_0 = [(int(pi_0[u]), int(pi_0[v])) for u, v in raw.edges_pos]
    relabel_rng.shuffle(edges_0)

    out_in = cases_dir / f"{raw.name}.in"
    lines: list[str] = [f"{n} {int(raw.L0)} {int(raw.B)}"]
    q_list = Q_m.tolist()
    o_list = O.tolist()
    pin_list = pin.tolist()
    pout_list = pout.tolist()
    for i in range(n):
        lines.append(f"{FMT_GET(q_list[i])} {o_list[i]} {pin_list[i]} {pout_list[i]}")
    for row in S_m.tolist():
        lines.append(" ".join(map(FMT_GET, row)))
    for row in R_m.tolist():
        lines.append(" ".join(map(FMT_GET, row)))
    lines.append(str(len(edges_0)))
    for u, v in edges_0:
        lines.append(f"{u + 1} {v + 1}")
    l_list = l.tolist()
    r_list = r.tolist()
    for i in range(n):
        lines.append(f"{l_list[i]} {r_list[i]}")
    lines.append("")
    out_in.write_text("\n".join(lines), encoding="ascii")

    validate_written_file(out_in)

    tmp_out = tmp_dir / f"{raw.name}.out"
    tmp_out.write_text(" ".join(str(int(x) + 1) for x in pi_0) + "\n", encoding="ascii")
    scored = run_scorer(out_in, tmp_out)
    if not scored["valid"]:
        raise AssertionError(
            f"{raw.name}: planted order failed local_scorer: {scored['reason']}"
        )

    ub = compute_analytic_ub(n, int(raw.L0), int(raw.B), Q_m, O, pin, pout, S_m, R_m, edges_0, l, r)
    cost_lb = ub["smith_cost"]
    if raw.extra and "exact_horn_cost" in raw.extra:
        cost_lb = max(cost_lb, int(raw.extra["exact_horn_cost"]))
        if n == 1:
            ub["analytic_ub"] = 100.0 * math.exp(-cost_lb / int(raw.B))
        else:
            q_ub = 1.0 if ub["upper"] == 0.0 else min(1.0, (ub["q_sum"] + ub["g_ub"]) / ub["upper"])
            ub["analytic_ub"] = 100.0 * q_ub * math.exp(-cost_lb / int(raw.B)) * math.exp(-0.002 * ub["e_lb"])
    if raw.extra and "exact_opt" in raw.extra:
        ub["analytic_ub"] = min(ub["analytic_ub"], float(raw.extra["exact_opt"]))
    assert scored["cost"] >= cost_lb, f"{raw.name}: cost < cost_lb"
    assert scored["gain"] <= ub["g_ub"] + 1e-4, f"{raw.name}: gain > g_ub"
    assert scored["risk"] >= ub["e_lb"] - 1e-4, f"{raw.name}: risk < e_lb"
    assert scored["points"] <= ub["analytic_ub"] + 1e-5, f"{raw.name}: points > analytic_ub"

    widths = (r - l).astype(np.int32)
    meta: dict[str, Any] = {
        "name": raw.name,
        "family": raw.family,
        "file": f"cases/{raw.name}.in",
        "N": n,
        "M": len(edges_0),
        "L0": int(raw.L0),
        "B": int(raw.B),
        "win_min": int(widths.min()),
        "win_mean": round(float(widths.mean()), 2),
        "win_max": int(widths.max()),
        "planted_points": scored["points"],
        "planted_cost": scored["cost"],
        "planted_gain": scored["gain"],
        "planted_risk": scored["risk"],
        "smith_cost": ub["smith_cost"],
        "cost_lb": cost_lb,
        "g_ub": ub["g_ub"],
        "e_lb": ub["e_lb"],
        "q_sum": ub["q_sum"],
        "upper": ub["upper"],
        "analytic_ub": ub["analytic_ub"],
        "notes": raw.notes,
    }
    if raw.extra:
        meta["extra"] = raw.extra
    return meta


def full_windows(n: int) -> tuple[np.ndarray, np.ndarray]:
    return np.ones(n, dtype=np.int32), np.full(n, n, dtype=np.int32)


def build_all_cases(seed_offset: int = 0) -> list[tuple[int, RawInstance]]:
    specs: list[tuple[int, RawInstance]] = []

    def rng_for(cid: int) -> np.random.Generator:
        return np.random.default_rng(20262291 + cid * 1009 + seed_offset)

    def unif_cost_agents(rng: np.random.Generator, n: int) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
        O = rng.integers(0, MAX_O + 1, size=n, dtype=np.int64)
        pin = rng.integers(1, MAX_PIN + 1, size=n, dtype=np.int64)
        pout = rng.integers(1, MAX_POUT + 1, size=n, dtype=np.int64)
        return O, pin, pout

    def tiny_cost_agents(rng: np.random.Generator, n: int) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
        # Keeps Cost/1e15 < 1e-5 so cost term is negligible on "pure gain/risk" cases.
        O = rng.integers(0, 1001, size=n, dtype=np.int64)
        pin = rng.integers(1, 101, size=n, dtype=np.int64)
        pout = rng.integers(1, 101, size=n, dtype=np.int64)
        return O, pin, pout

    # 01_edge_n1_q0
    cid = 1
    O = np.array([1234], dtype=np.int64)
    pin = np.array([10], dtype=np.int64)
    pout = np.array([5], dtype=np.int64)
    L0 = 1000
    c01 = compute_cost([0], L0, O, pin, pout)
    specs.append((cid, RawInstance(
        name="01_edge_n1_q0", family="edge", n=1, L0=L0, B=c01,
        Q_m=np.array([0], dtype=np.int32), O=O, pin=pin, pout=pout,
        S_m=np.zeros((1, 1), dtype=np.int32), R_m=np.zeros((1, 1), dtype=np.int32),
        edges_pos=[], l_pos=np.array([1], dtype=np.int32), r_pos=np.array([1], dtype=np.int32),
        notes="N=1, Q=0 (U=0 edge case) and Cost=B",
    )))

    # 02_edge_n2
    cid = 2
    O = np.array([100, 10], dtype=np.int64)
    pin = np.array([5, 20], dtype=np.int64)
    pout = np.array([1, 2], dtype=np.int64)
    Q_m = to_milli([10.5, 25.25], 100.0)
    S_m = to_milli([[0.0, 90.0], [10.0, 0.0]], 100.0)
    R_m = to_milli([[0.0, 0.2], [0.8, 0.0]], 1.0)
    L0 = 100
    B = 10_000
    # Compute exact optimal over the 2 permutations.
    q_s = float(Q_m.sum()) / 1000.0
    up = q_s + 100.0
    best_p2 = 0.0
    for a, b in ((0, 1), (1, 0)):
        cc = compute_cost([a, b], L0, O, pin, pout)
        if cc <= B:
            pp = 100.0 * ((q_s + S_m[a, b] / 1000.0) / up) * math.exp(-cc / B) * math.exp(-0.002 * R_m[a, b] / 1000.0)
            best_p2 = max(best_p2, pp)
    specs.append((cid, RawInstance(
        name="02_edge_n2", family="edge", n=2, L0=L0, B=B,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=[], l_pos=np.array([1, 1], dtype=np.int32), r_pos=np.array([2, 2], dtype=np.int32),
        notes="N=2 exact check, both orders feasible",
        extra={"exact_opt": best_p2},
    )))

    # 03_small_n10_tight
    cid = 3
    rng = rng_for(cid)
    n = 10
    O = rng.integers(1000, 30_001, size=n, dtype=np.int64)
    pin = rng.integers(100, 5001, size=n, dtype=np.int64)
    pout = rng.integers(100, 5001, size=n, dtype=np.int64)
    Q_m = to_milli(rng.uniform(5.0, 40.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 5000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    edges = sample_forward_edges(n, 12, rng, close_frac=0.7, close_span=4)
    l, r = make_windows(n, rng, 1, 2)
    specs.append((cid, RawInstance(
        name="03_small_n10_tight", family="small", n=n, L0=L0, B=ceil_mul(c, 103, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="N=10 tight intervals (w<=2), DAG M=12, tight B=1.03*planted",
    )))

    # 04_small_n16_tradeoff
    cid = 4
    rng = rng_for(cid)
    n = 16
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(0.0, 20.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 10_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    edges = sample_forward_edges(n, 8, rng)
    l, r = make_windows(n, rng, 8, 12)
    specs.append((cid, RawInstance(
        name="04_small_n16_tradeoff", family="small", n=n, L0=L0, B=ceil_mul(c, 125, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="N=16 balanced tradeoff, exact DP/B&B size",
    )))

    # 05_small_n30_hard
    cid = 5
    rng = rng_for(cid)
    n = 30
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(0.0, 25.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 15_000
    c = compute_cost(range(n), L0, O, pin, pout)
    # 5 layers of 6; 40 forward edges strictly across layers.
    layer_pool = [
        (u, v) for u in range(n) for v in range(n) if (v // 6) > (u // 6)
    ]
    ch = rng.choice(len(layer_pool), size=40, replace=False)
    edges = sorted(layer_pool[int(i)] for i in ch)
    l, r = make_windows(n, rng, 8, 16)
    for anchor in (5, 12, 20, 27):
        l[anchor - 1] = anchor
        r[anchor - 1] = anchor
    # Conflicting gain/risk/cost: higher S on backwards-Smith edges and paired with higher R.
    S = rng.uniform(0.0, 60.0, size=(n, n))
    ii, jj = np.indices((n, n))
    back = ii > jj
    S[back] = rng.uniform(50.0, 100.0, size=int(back.sum()))
    R = np.clip(S / 100.0 + rng.normal(0.0, 0.12, size=(n, n)), 0.0, 1.0)
    specs.append((cid, RawInstance(
        name="05_small_n30_hard", family="small", n=n, L0=L0, B=ceil_mul(c, 108, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=to_milli(S, 100.0), R_m=to_milli(R, 1.0),
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="N=30 5-layer DAG, 4 anchors, conflicting gain/risk/cost",
    )))

    # 06_med_n100_balanced
    cid = 6
    rng = rng_for(cid)
    n = 100
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(0.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    edges = sample_forward_edges(n, 200, rng, close_frac=0.6, close_span=30)
    l, r = make_windows(n, rng, 18, 32)
    specs.append((cid, RawInstance(
        name="06_med_n100_balanced", family="medium", n=n, L0=L0, B=ceil_mul(c, 115, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="N=100 uniform, moderate DAG/windows, B=1.15*smith",
    )))

    # 07_med_n200_balanced
    cid = 7
    rng = rng_for(cid)
    n = 200
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(0.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 30_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    edges = sample_forward_edges(n, 600, rng, close_frac=0.6, close_span=45)
    l, r = make_windows(n, rng, 30, 50)
    specs.append((cid, RawInstance(
        name="07_med_n200_balanced", family="medium", n=n, L0=L0, B=ceil_mul(c, 115, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="N=200 uniform, moderate DAG/windows, B=1.15*smith",
    )))

    # 08_gain_dense_unif
    cid = 8
    rng = rng_for(cid)
    n = 500
    O, pin, pout = tiny_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(0.0, 5.0, size=n), 100.0)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = np.zeros((n, n), dtype=np.int32)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="08_gain_dense_unif", family="gain", n=n, L0=100, B=MAX_B,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Pure dense random ATSP, R=0, small Q, huge B=1e15",
    )))

    # 09_gain_sparse_planted
    cid = 9
    rng = rng_for(cid)
    n = 500
    O, pin, pout = tiny_cost_agents(rng, n)
    Q_m = np.zeros(n, dtype=np.int32)
    S = np.zeros((n, n), dtype=np.float64)
    mask = rng.random((n, n)) < 0.25
    S[mask] = rng.uniform(0.0, 2.0, size=int(mask.sum()))
    for k in range(n - 1):
        S[k, k + 1] = rng.uniform(95.0, 100.0)
    R_m = to_milli(rng.uniform(0.05, 0.15, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="09_gain_sparse_planted", family="gain", n=n, L0=100, B=MAX_B,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=to_milli(S, 100.0), R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Q=0, planted Hamiltonian path S~95-100 in sparse U(0,2) noise",
    )))

    # 10_gain_clustered_roles
    cid = 10
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(5.0, 25.0, size=n), 100.0)
    # 5 roles of 100 each: planner, retriever, coder, reviewer, judge
    role = np.arange(n) // 100
    ra = role[:, None]
    rb = role[None, :]
    S = rng.uniform(0.0, 15.0, size=(n, n))
    same = ra == rb
    nxt = (rb - ra) == 1
    skip = (rb - ra) == 2
    wrap = (ra == 4) & (rb == 0)
    S[same] = rng.uniform(65.0, 95.0, size=int(same.sum()))
    S[nxt] = rng.uniform(85.0, 100.0, size=int(nxt.sum()))
    S[skip] = rng.uniform(25.0, 45.0, size=int(skip.sum()))
    S[wrap] = rng.uniform(5.0, 20.0, size=int(wrap.sum()))
    R_m = to_milli(rng.uniform(0.0, 0.5, size=(n, n)), 1.0)
    L0 = 10_000
    c = compute_cost(range(n), L0, O, pin, pout)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="10_gain_clustered_roles", family="gain", n=n, L0=L0, B=min(MAX_B, ceil_mul(c, 5, 1)),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=to_milli(S, 100.0), R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="5 agent roles x 100, block S, moderate R, loose B=5*planted",
    )))

    # 11_gain_sym_metric
    cid = 11
    rng = rng_for(cid)
    n = 500
    O, pin, pout = tiny_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(0.0, 10.0, size=n), 100.0)
    pts = rng.uniform(0.0, 1.0, size=(n, 2))
    dist = np.hypot(pts[:, 0:1] - pts[None, :, 0], pts[:, 1:2] - pts[None, :, 1])
    max_d = float(dist.max())
    S_m = to_milli(100.0 * (1.0 - dist / max_d), 100.0)
    R_m = to_milli(0.05 * dist, 1.0)
    S_m = np.maximum(S_m, S_m.T)
    R_m = np.maximum(R_m, R_m.T)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="11_gain_sym_metric", family="gain", n=n, L0=100, B=MAX_B,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Symmetric 2D Euclidean metric S, R=0.05*dist, huge B",
    )))

    # 12_gain_q0_tiny_s
    cid = 12
    rng = rng_for(cid)
    n = 500
    O, pin, pout = tiny_cost_agents(rng, n)
    Q_m = np.zeros(n, dtype=np.int32)
    S = np.zeros((n, n), dtype=np.float64)
    mask = rng.random((n, n)) < 0.05
    np.fill_diagonal(mask, False)
    S[mask] = rng.uniform(0.001, 5.0, size=int(mask.sum()))
    S_m = to_milli(S, 100.0)
    R_m = to_milli(rng.uniform(0.0, 0.2, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="12_gain_q0_tiny_s", family="gain", n=n, L0=100, B=MAX_B,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Q=0, S 5% nonzero in [0.001, 5.0], precision & G>0 test",
    )))

    # 13_risk_pure_unif
    cid = 13
    rng = rng_for(cid)
    n = 500
    O, pin, pout = tiny_cost_agents(rng, n)
    Q_m = np.full(n, 100_000, dtype=np.int32)
    S_m = np.zeros((n, n), dtype=np.int32)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="13_risk_pure_unif", family="risk", n=n, L0=100, B=MAX_B,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Pure risk ATSP: Q=100, S=0, R~U(0,1), huge B",
    )))

    # 14_risk_planted_safe
    cid = 14
    rng = rng_for(cid)
    n = 500
    O, pin, pout = tiny_cost_agents(rng, n)
    Q_m = np.full(n, 50_000, dtype=np.int32)
    S_m = to_milli(rng.uniform(40.0, 60.0, size=(n, n)), 100.0)
    R = rng.uniform(0.90, 1.0, size=(n, n))
    # Planted safe corridor + a few local competing safe edges + sparse decoys
    for k in range(n - 1):
        R[k, k + 1] = rng.uniform(0.0, 0.02)
        for _ in range(2):
            step = int(rng.integers(2, min(16, n - k))) if n - k > 2 else 0
            if step > 0:
                R[k, k + step] = rng.uniform(0.0, 0.03)
    for _ in range(150):
        u = int(rng.integers(0, n))
        v = int(rng.integers(0, n))
        if u != v:
            R[u, v] = rng.uniform(0.0, 0.02)
    edges = sample_forward_edges(n, 500, rng, close_frac=0.5, close_span=60)
    l, r = make_windows(n, rng, 100, 140)
    specs.append((cid, RawInstance(
        name="14_risk_planted_safe", family="risk", n=n, L0=100, B=MAX_B,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=to_milli(R, 1.0),
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="R~0.95 except safe corridors R~0.01, M=500, loose windows, huge B",
    )))

    # 15_gain_vs_risk_anti
    cid = 15
    rng = rng_for(cid)
    n = 500
    O, pin, pout = tiny_cost_agents(rng, n)
    Q_m = np.full(n, 20_000, dtype=np.int32)
    S = rng.uniform(0.0, 100.0, size=(n, n))
    R = np.clip(S / 100.0 + rng.normal(0.0, 0.02, size=(n, n)), 0.0, 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="15_gain_vs_risk_anti", family="gain_risk", n=n, L0=100, B=MAX_B,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=to_milli(S, 100.0), R_m=to_milli(R, 1.0),
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Q=20, R=S/100+noise(0,0.02); interior Pareto optimum near S~80",
    )))

    # 16_cost_pure_unif
    cid = 16
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = np.full(n, 100_000, dtype=np.int32)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 10_000
    c = compute_cost(range(n), L0, O, pin, pout)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="16_cost_pure_unif", family="cost", n=n, L0=L0, B=ceil_mul(c, 105, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout,
        S_m=np.zeros((n, n), dtype=np.int32), R_m=np.zeros((n, n), dtype=np.int32),
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Pure cost: Q=100, S=0, R=0, B=1.05*smith",
    )))

    # 17_cost_bimodal_extreme
    cid = 17
    rng = rng_for(cid)
    n = 500
    O = np.array([0] * 125 + [0] * 125 + [50_000] * 125 + [50_000] * 125, dtype=np.int64)
    pin = np.array([10_000] * 125 + [1] * 125 + [10_000] * 125 + [1] * 125, dtype=np.int64)
    pout = rng.integers(1, MAX_POUT + 1, size=n, dtype=np.int64)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 10_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="17_cost_bimodal_extreme", family="cost", n=n, L0=L0, B=ceil_mul(c, 102, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="4 extreme (O,pin) clusters x 125, B=1.02*smith",
    )))

    # 18_cost_sidney_trap_dag
    cid = 18
    rng = rng_for(cid)
    n = 500
    parent_t = [-1] * n
    O_t = np.zeros(n, dtype=np.int64)
    pin_t = np.ones(n, dtype=np.int64)
    pout_t = rng.integers(1, 101, size=n, dtype=np.int64)
    cur = 0
    # 6 trap burst trees (total 340 nodes): gate roots (50000, 1) unlocking (0, 10000) bursts,
    # with multi-level sub-chains and small decoy sub-branches.
    trap_sizes = [70, 65, 60, 55, 50, 40]
    for tsz in trap_sizes:
        root = cur
        O_t[root] = 50_000
        pin_t[root] = 1
        cur += 1
        rem = tsz - 1
        # Add 1-2 chained gates or sub-bursts
        gates = [root]
        n_subgates = int(rng.integers(2, 5))
        for g in range(n_subgates):
            if rem <= 1:
                break
            node = cur
            parent_t[node] = gates[g % len(gates)]
            O_t[node] = 50_000
            pin_t[node] = 1
            gates.append(node)
            cur += 1
            rem -= 1
        # Attach bursts of (0, 10000) leaves across the gates
        n_leaves = max(1, int(rem * 0.8))
        for _ in range(n_leaves):
            node = cur
            parent_t[node] = int(gates[int(rng.integers(0, len(gates)))])
            O_t[node] = 0
            pin_t[node] = 10_000
            cur += 1
            rem -= 1
        # Remaining nodes form a small decoy branch under root with intermediate rho
        prev = root
        while rem > 0:
            node = cur
            parent_t[node] = prev
            O_t[node] = int(rng.integers(30_000, 50_001))
            pin_t[node] = int(rng.integers(40, 250))
            prev = node
            cur += 1
            rem -= 1

    # 4 decoy chain/tree components (total 160 nodes, M = 490 overall)
    decoy_sizes = [45, 45, 40, 30]
    for dsz in decoy_sizes:
        root = cur
        O_t[root] = int(rng.integers(25_000, 45_001))
        pin_t[root] = int(rng.integers(80, 400))
        cur += 1
        prev = root
        for _ in range(dsz - 1):
            node = cur
            parent_t[node] = prev if rng.random() < 0.7 else root
            O_t[node] = int(rng.integers(30_000, 50_001))
            pin_t[node] = int(rng.integers(50, 350))
            prev = node
            cur += 1
    assert cur == n

    L0 = 1000
    opt_ord = horn_opt(parent_t, O_t, pin_t)
    opt_cost = compute_cost(opt_ord, L0, O_t, pin_t, pout_t)
    raw_edges_t = [(parent_t[i], i) for i in range(n) if parent_t[i] != -1]
    greedy_ord = greedy_smith_dag(n, raw_edges_t, O_t, pin_t)
    greedy_cost = compute_cost(greedy_ord, L0, O_t, pin_t, pout_t)
    # Remap to position order of opt_ord
    pos_of = [0] * n
    for k, v in enumerate(opt_ord):
        pos_of[v] = k
    O = O_t[opt_ord]
    pin = pin_t[opt_ord]
    pout = pout_t[opt_ord]
    edges = sorted((pos_of[u], pos_of[v]) for u, v in raw_edges_t)
    assert all(u < v for u, v in edges)
    B18 = ceil_mul(opt_cost, 1005, 1000)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="18_cost_sidney_trap_dag", family="cost_dag", n=n, L0=L0, B=B18,
        Q_m=np.full(n, 100_000, dtype=np.int32), O=O, pin=pin, pout=pout,
        S_m=np.zeros((n, n), dtype=np.int32), R_m=np.zeros((n, n), dtype=np.int32),
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="Horn/Sidney out-forest trap (10 trees, M=490), B=1.005*exact_horn_opt, S=R=0",
        extra={
            "exact_horn_cost": opt_cost,
            "naive_greedy_cost": greedy_cost,
            "greedy_ratio": round(greedy_cost / opt_cost, 3),
        },
    )))

    # 19_cost_dense_dag_tight
    cid = 19
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    # Small random local perturbations so planted is Smith-like yet not trivially identical.
    for _ in range(40):
        i = int(rng.integers(0, n - 5))
        j = i + int(rng.integers(1, 6))
        O[i], O[j] = O[j], O[i]
        pin[i], pin[j] = pin[j], pin[i]
        pout[i], pout[j] = pout[j], pout[i]
        Q_m[i], Q_m[j] = Q_m[j], Q_m[i]
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    edges = sample_forward_edges(n, MAX_M, rng, close_frac=0.75, close_span=40)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="19_cost_dense_dag_tight", family="cost_dag", n=n, L0=L0, B=ceil_mul(c, 101, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="M=5000 dense DAG on Smith-like planted order, B=1.01*planted",
    )))

    # 20_cost_vs_gain_conflict
    cid = 20
    rng = rng_for(cid)
    n = 500
    O = log_uniform_int(rng, 1, MAX_O, n)
    pin = log_uniform_int(rng, 1, MAX_PIN, n)
    pout = rng.integers(1, 5001, size=n, dtype=np.int64)
    Q_m = to_milli(rng.uniform(0.0, 20.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 10_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S = rng.uniform(0.0, 10.0, size=(n, n))
    # High S=90-100 ONLY on edges where Smith ratio strictly goes backwards.
    back = (O[:, None] * pin[None, :]) > (O[None, :] * pin[:, None])
    S[back] = rng.uniform(90.0, 100.0, size=int(back.sum()))
    R_m = to_milli(rng.uniform(0.0, 0.2, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="20_cost_vs_gain_conflict", family="cost_gain", n=n, L0=L0, B=ceil_mul(c, 115, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=to_milli(S, 100.0), R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Log-uniform O/pin; S~90-100 only when Smith ratio goes backwards, B=1.15*smith",
    )))

    # 21_cost_vs_all_unif
    cid = 21
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(0.0, 100.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="21_cost_vs_all_unif", family="cost_gain", n=n, L0=L0, B=ceil_mul(c, 108, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="All-uniform joint ATSP + linear ordering, M=0, B=1.08*smith",
    )))

    # 22_win_tight_w6
    cid = 22
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = make_windows(n, rng, 2, 6)
    specs.append((cid, RawInstance(
        name="22_win_tight_w6", family="window", n=n, L0=L0, B=ceil_mul(c, 105, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=[], l_pos=l, r_pos=r,
        notes="Tight windows r-l<=6 around Smith order, M=0, B=1.05*planted",
    )))

    # 23_win_tight_w20_dag
    cid = 23
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = make_windows(n, rng, 15, 25)
    edges = sample_forward_edges(n, 2000, rng, close_frac=0.85, close_span=35)
    specs.append((cid, RawInstance(
        name="23_win_tight_w20_dag", family="window", n=n, L0=L0, B=ceil_mul(c, 105, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="Windows width ~20, M=2000 tight DAG, B=1.05*planted",
    )))

    # 24_win_fixed_anchors
    cid = 24
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = make_windows(n, rng, 30, 50)
    for k in range(1, n + 1):
        if k % 10 == 0:
            l[k - 1] = k
            r[k - 1] = k
        elif rng.random() < 0.5:
            l[k - 1] = 1
            r[k - 1] = n
    edges = sample_forward_edges(n, 500, rng, close_frac=0.6, close_span=50)
    specs.append((cid, RawInstance(
        name="24_win_fixed_anchors", family="window", n=n, L0=L0, B=ceil_mul(c, 110, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="Every 10th agent pinned, others w~40 or [1,N], M=500, B=1.10*planted",
    )))

    # 25_win_hall_partition
    cid = 25
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l = np.empty(n, dtype=np.int32)
    r = np.empty(n, dtype=np.int32)
    open_blocks = set(int(x) for x in rng.choice(25, size=10, replace=False))
    for b in range(25):
        blo = b * 20 + 1
        bhi = blo + 19
        l[blo - 1 : bhi] = blo
        r[blo - 1 : bhi] = bhi
        if b in open_blocks:
            for offset in rng.choice(20, size=3, replace=False):
                idx = blo - 1 + int(offset)
                l[idx] = max(1, blo - 40)
                r[idx] = min(n, bhi + 40)
    edges = sample_forward_edges(n, 1000, rng, close_frac=0.75, close_span=25)
    specs.append((cid, RawInstance(
        name="25_win_hall_partition", family="window", n=n, L0=L0, B=ceil_mul(c, 105, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="25 blocks of 20 (15 saturated Hall blocks, 10 with 3 spanning agents), M=1000",
    )))

    # 26_dag_layered_pipeline
    cid = 26
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(10.0, 40.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 30_000
    c = compute_cost(range(n), L0, O, pin, pout)
    adj_pool = [
        (u, v) for u in range(n) for v in range(n) if (v // 50) == (u // 50) + 1
    ]
    skip_pool = [
        (u, v) for u in range(n) for v in range(n) if (v // 50) in ((u // 50) + 2, (u // 50) + 3)
    ]
    c_adj = rng.choice(len(adj_pool), size=4000, replace=False)
    c_skip = rng.choice(len(skip_pool), size=1000, replace=False)
    edges = sorted([adj_pool[int(i)] for i in c_adj] + [skip_pool[int(i)] for i in c_skip])
    layer = np.arange(n) // 50
    la, lb = layer[:, None], layer[None, :]
    S = rng.uniform(0.0, 25.0, size=(n, n))
    S[la == lb] = rng.uniform(65.0, 98.0, size=int((la == lb).sum()))
    S[lb - la == 1] = rng.uniform(75.0, 100.0, size=int((lb - la == 1).sum()))
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="26_dag_layered_pipeline", family="dag", n=n, L0=L0, B=ceil_mul(c, 108, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=to_milli(S, 100.0), R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="10 layers x 50, M=5000 inter-layer edges, high within/next-layer S",
    )))

    # 27_dag_long_chains
    cid = 27
    rng = rng_for(cid)
    n = 500
    O_t, pin_t, pout_t = unif_cost_agents(rng, n)
    Q_t = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    parent_c = [-1] * n
    for ch_id in range(25):
        base = ch_id * 20
        for step in range(1, 20):
            parent_c[base + step] = base + step - 1
    L0 = 20_000
    opt_ord = horn_opt(parent_c, O_t, pin_t)
    opt_cost = compute_cost(opt_ord, L0, O_t, pin_t, pout_t)
    pos_of = [0] * n
    for k, v in enumerate(opt_ord):
        pos_of[v] = k
    O = O_t[opt_ord]
    pin = pin_t[opt_ord]
    pout = pout_t[opt_ord]
    Q_m = Q_t[opt_ord]
    edges = sorted((pos_of[parent_c[i]], pos_of[i]) for i in range(n) if parent_c[i] != -1)
    assert len(edges) == 475
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = full_windows(n)
    specs.append((cid, RawInstance(
        name="27_dag_long_chains", family="dag", n=n, L0=L0, B=ceil_mul(opt_cost, 103, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="25 disjoint chains x 20 (M=475), exact Horn planted, B=1.03*opt",
        extra={"exact_horn_cost": opt_cost},
    )))

    # 28_dag_max_m5000_sparse_s
    cid = 28
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(5.0, 30.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    edges = sample_forward_edges(n, MAX_M, rng, close_frac=0.5, close_span=60)
    S = np.zeros((n, n), dtype=np.float64)
    mask = rng.random((n, n)) < 0.05
    np.fill_diagonal(mask, False)
    S[mask] = rng.uniform(0.0, 100.0, size=int(mask.sum()))
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    l, r = make_windows(n, rng, 80, 120)
    specs.append((cid, RawInstance(
        name="28_dag_max_m5000_sparse_s", family="dag", n=n, L0=L0, B=ceil_mul(c, 103, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=to_milli(S, 100.0), R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="M=5000, S 5% nonzero, windows w~100, B=1.03*planted",
    )))

    # 29_feasible_razor_b
    cid = 29
    rng = rng_for(cid)
    n = 500
    O = log_uniform_int(rng, 1, MAX_O, n)
    zero_mask = rng.random(n) < 0.15
    O[zero_mask] = 0
    pin = log_uniform_int(rng, 1, MAX_PIN, n)
    pout = rng.integers(1, MAX_POUT + 1, size=n, dtype=np.int64)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    edges = sample_forward_edges(n, 1500, rng, close_frac=0.8, close_span=35)
    l, r = make_windows(n, rng, 20, 40)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    specs.append((cid, RawInstance(
        name="29_feasible_razor_b", family="feasible", n=n, L0=L0, B=c,
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="Exact razor B=planted_cost (exact Smith opt), extreme O/pin, M=1500, w~30",
    )))

    # 30_feasible_exact_smith_chain
    cid = 30
    rng = rng_for(cid)
    n = 500
    O, pin, pout = unif_cost_agents(rng, n)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 20_000
    c = compute_cost(range(n), L0, O, pin, pout)
    chain_edges: set[tuple[int, int]] = set()
    for ch_id in range(10):
        base = ch_id * 50 + 5
        for step in range(29):
            chain_edges.add((base + step, base + step + 1))
    edges = sample_forward_edges(
        n, MAX_M, rng, close_frac=0.95, close_span=25, existing=chain_edges
    )
    l, r = make_windows(n, rng, 10, 20)
    S_m = to_milli(rng.uniform(0.0, 100.0, size=(n, n)), 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    specs.append((cid, RawInstance(
        name="30_feasible_exact_smith_chain", family="feasible", n=n, L0=L0,
        B=ceil_mul(c, 10_001, 10_000),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="M=5000 w/ 10 chains of 30, w~15, B=1.0001*planted (exact Smith)",
    )))

    # 31_all3_balanced_n500_a
    cid = 31
    rng = rng_for(cid)
    n = 500
    O = log_uniform_int(rng, 1, MAX_O, n)
    pin = log_uniform_int(rng, 1, MAX_PIN, n)
    pout = log_uniform_int(rng, 1, MAX_POUT, n)
    Q_m = to_milli(rng.uniform(10.0, 50.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = 25_000
    c = compute_cost(range(n), L0, O, pin, pout)
    S_m = to_milli(rng.beta(0.4, 0.4, size=(n, n)) * 100.0, 100.0)
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    edges = sample_forward_edges(n, 1000, rng, close_frac=0.6, close_span=60)
    l, r = make_windows(n, rng, 60, 100)
    specs.append((cid, RawInstance(
        name="31_all3_balanced_n500_a", family="balanced", n=n, L0=L0, B=ceil_mul(c, 108, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=S_m, R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="All-3 balanced: log-uniform O/pin/pout, Beta(0.4,0.4) bimodal S, M=1000, w~80",
    )))

    # 32_all3_balanced_n500_b
    cid = 32
    rng = rng_for(cid)
    n = 500
    # Max-scale L0=200000 with heavy exact-max O/pin/pout (60%) plus high values (40%)
    # to stress 64-bit cost arithmetic while keeping genuine cost sensitivity.
    O = rng.integers(10_000, MAX_O + 1, size=n, dtype=np.int64)
    O[rng.random(n) < 0.6] = MAX_O
    pin = rng.integers(2000, MAX_PIN + 1, size=n, dtype=np.int64)
    pin[rng.random(n) < 0.6] = MAX_PIN
    pout = rng.integers(2000, MAX_POUT + 1, size=n, dtype=np.int64)
    pout[rng.random(n) < 0.6] = MAX_POUT
    Q_m = to_milli(rng.uniform(20.0, 80.0, size=n), 100.0)
    O, pin, pout, Q_m = reorder_by_smith(O, pin, pout, Q_m)
    L0 = MAX_L0
    c = compute_cost(range(n), L0, O, pin, pout)
    edges = sample_forward_edges(n, MAX_M, rng, close_frac=0.65, close_span=50)
    l = np.empty(n, dtype=np.int32)
    r = np.empty(n, dtype=np.int32)
    for k in range(1, n + 1):
        u = rng.random()
        if u < 0.2:
            w = int(rng.integers(5, 16))
        elif u < 0.6:
            w = int(rng.integers(40, 101))
        else:
            l[k - 1] = 1
            r[k - 1] = n
            continue
        off = int(rng.integers(0, w + 1))
        lk = max(1, k - off)
        rk = min(n, lk + w)
        if rk < k:
            rk = k
            lk = max(1, rk - w)
        l[k - 1] = lk
        r[k - 1] = rk
    S = rng.uniform(0.0, 85.0, size=(n, n))
    # 10 clusters of 50 with hot edges (92..100)
    cl = np.arange(n) // 50
    ca, cb = cl[:, None], cl[None, :]
    hot = ((ca == cb) | (cb - ca == 1)) & (rng.random((n, n)) < 0.12)
    S[hot] = rng.uniform(92.0, 100.0, size=int(hot.sum()))
    R_m = to_milli(rng.uniform(0.0, 1.0, size=(n, n)), 1.0)
    specs.append((cid, RawInstance(
        name="32_all3_balanced_n500_b", family="balanced", n=n, L0=L0, B=ceil_mul(c, 105, 100),
        Q_m=Q_m, O=O, pin=pin, pout=pout, S_m=to_milli(S, 100.0), R_m=R_m,
        edges_pos=edges, l_pos=l, r_pos=r,
        notes="Max-scale L0=2e5, O/pin/pout hit maxes (60%), M=5000, mixed windows, hot-cluster S",
    )))

    assert len(specs) == 32
    return specs


def build_holdout(tmp_dir: Path) -> list[dict[str, Any]]:
    """Reproduce the 30 v10 validation cases without changing the main suite."""
    cases_dir = tmp_dir / "cases"
    cases_dir.mkdir()
    rows = []
    for seed in (2017, 4283):
        for cid, raw in build_all_cases(seed_offset=seed * 11737):
            if cid in (7, 10, 14, 20, 21, 24, 26, 27, 28, 31):
                raw.name = f"h{seed}c{cid}_alt"
                labels = np.random.default_rng(seed * 1000 + cid)
                rows.append(emit_and_verify(raw, labels, tmp_dir, cases_dir))

    # Vary size, edge density, budgets and the relation between gain and risk.
    edge_counts = (0, 750, 0, 1050, 430, 0, 700, 900, 200, 2200)
    budget_pct = (104, 101, 115, 105, 106, 110, 112, 108, 102, 102)
    for j, m in enumerate(edge_counts):
        n = 320 + (j % 4) * 60
        rng = np.random.default_rng(608502 + j)
        lengths = rng.integers(1, 49000, n, dtype=np.int64)
        pin = rng.integers(1, 9800, n, dtype=np.int64)
        pout = rng.integers(1, 10000, n, dtype=np.int64)
        q = to_milli(rng.uniform(5, 60, n), 100)
        if j in (2, 3, 6, 7):
            lengths, pin, pout, q = reorder_by_smith(lengths, pin, pout, q)
        edges = sample_forward_edges(n, m, rng, 0.55, 65) if m else []
        left, right = full_windows(n) if j in (0, 1, 2, 5, 8) else make_windows(n, rng, 35, 95)
        cost = compute_cost(range(n), 15000, lengths, pin, pout)
        budget = ceil_mul(cost, budget_pct[j], 100)
        gain = rng.uniform(5, 98, (n, n))
        risk = rng.uniform(0.01, 0.9, (n, n))
        family = "mixed"
        if j in (0, 1, 4, 5, 8):
            family = "sparse_shortcuts"
            gain[:] = rng.uniform(20, 55, (n, n))
            risk[:] = rng.uniform(0.60, 0.95, (n, n))
            for k in range(n - 1):
                for d in [1] + [int(rng.integers(2, 25)) for _ in range(4)]:
                    if k + d < n:
                        gain[k, k + d] = rng.uniform(78, 98)
                        risk[k, k + d] = rng.uniform(0, 0.12)
            for _ in range(n // 2):
                a, b = rng.integers(n, size=2)
                gain[a, b] = rng.uniform(82, 100)
                risk[a, b] = rng.uniform(0, 0.05)
            if j in (0, 1, 8):
                budget = MAX_B
        elif j in (6, 7, 9):
            family = "clustered"
            group = np.arange(n) // 35
            if j == 6:
                rng.shuffle(group)
            gain = np.where(group[:, None] == group[None, :], rng.uniform(78, 100, (n, n)), gain * 0.60)
        elif j == 2:
            risk = 1.0 - gain / 100
        raw = RawInstance(
            name=f"y{j}_holdout", family=family, n=n, L0=15000, B=budget,
            Q_m=q, O=lengths, pin=pin, pout=pout, S_m=to_milli(gain, 100), R_m=to_milli(risk, 1),
            edges_pos=edges, l_pos=left, r_pos=right, notes="v10 independent validation",
        )
        rows.append(emit_and_verify(raw, np.random.default_rng(77931 + j), tmp_dir, cases_dir))
    return rows


def build_mixed(tmp_dir: Path) -> list[dict[str, Any]]:
    """Additional v11 development cases, independent of the v10 holdout."""
    cases_dir = tmp_dir / "cases"
    cases_dir.mkdir()
    rows = []
    # Each pair controls the number of DAG edges per vertex and window radius.
    profiles = [
        (0, 500), (0, 180), (0.5, 500), (1, 140), (2, 80),
        (4, 500), (0, 55), (0, 500), (0.25, 500), (1, 500),
        (4, 130), (10, 45), (2, 500), (3, 500), (3, 140),
        (0, 500), (0, 100), (1/3, 500), (0, 500), (0.5, 100),
        (2, 500), (4, 120), (0.5, 500), (0, 500), (1, 100),
    ]
    for j, (density, width) in enumerate(profiles):
        rng = np.random.default_rng(546213 + j)
        n = (250, 350, 400, 450, 500)[j % 5]
        m = int(n * density)
        lengths, pin, pout = [rng.integers(1, bound, n, dtype=np.int64)
                              for bound in (49001, 9901, 9901)]
        q = to_milli(rng.uniform(10, 85, n), 100)
        if j % 4 == 1 or j in (0, 7, 17):
            lengths, pin, pout, q = reorder_by_smith(lengths, pin, pout, q)
        if j in (2, 3, 9, 21):
            lengths, pin = np.full(n, 2000), np.full(n, 3000)
        edges = sample_forward_edges(n, m, rng, 0.5, 70) if m else []
        left, right = full_windows(n) if width == 500 else make_windows(n, rng, width // 3, width)
        gain, risk = rng.uniform(0, 100, (n, n)), rng.uniform(0, 1, (n, n))
        if j in (6, 8, 11, 12, 13, 16, 18):
            group = rng.integers(0, 12, n) if j % 2 == 0 else np.arange(n) * 10 // n
            same = group[:, None] == group[None, :]
            gain = 0.53 * gain + same * 47
            risk = risk * 0.68 + 0.31 * (~same)
        if j in (5, 10, 14, 15, 17, 20, 22):
            gain *= 0.68
            risk = 0.45 + 0.55 * risk
            k = np.arange(n - 1)
            gain[k, k + 1] = rng.uniform(65, 100, n - 1)
            risk[k, k + 1] = rng.uniform(0, 0.45, n - 1)
            for _ in range(10):
                a, b = rng.integers(0, n, n), rng.integers(0, n, n)
                gain[a, b] = rng.uniform(65, 100, n)
                risk[a, b] = rng.uniform(0, 0.45, n)
        if j == 23:
            risk = 1 - gain / 100
        cost = compute_cost(range(n), 15000, lengths, pin, pout)
        budget = ceil_mul(cost, (101, 105, 110, 125, 102)[j % 5], 100)
        raw = RawInstance(
            name=f"m{j:02d}", family="mixed", n=n, L0=15000, B=budget,
            Q_m=q, O=lengths, pin=pin, pout=pout, S_m=to_milli(gain, 100), R_m=to_milli(risk, 1),
            edges_pos=edges, l_pos=left, r_pos=right, notes="v11 mixed constraints",
        )
        rows.append(emit_and_verify(raw, np.random.default_rng(2551 + j), tmp_dir, cases_dir))
    return rows


def inspect_samples() -> list[dict[str, Any]]:
    samples: list[dict[str, Any]] = []
    for idx in (1, 2):
        in_p = SAMPLES_DIR / f"sample{idx}.in"
        out_p = SAMPLES_DIR / f"sample{idx}.out"
        if not in_p.is_file():
            continue
        header = in_p.read_text(encoding="ascii").split()
        n, L0, B = int(header[0]), int(header[1]), int(header[2])
        m_pos = 3 + 4 * n + 2 * n * n
        m = int(header[m_pos])
        scored = run_scorer(in_p, out_p) if out_p.is_file() else {
            "valid": False, "points": 0.0, "cost": None, "gain": None, "risk": None
        }
        samples.append({
            "name": f"sample{idx}",
            "family": "sample",
            "file": os.path.relpath(in_p, BENCH_DIR),
            "N": n,
            "M": m,
            "L0": L0,
            "B": B,
            "planted_points": scored["points"] if scored["valid"] else None,
            "planted_cost": scored["cost"] if scored["valid"] else None,
            "planted_gain": scored["gain"] if scored["valid"] else None,
            "planted_risk": scored["risk"] if scored["valid"] else None,
            "analytic_ub": None,
            "notes": f"Official sample {idx}",
        })
    return samples


def main() -> int:
    t0 = time.perf_counter()
    if not SCORER_PATH.is_file():
        print(f"ERROR: local_scorer not found at {SCORER_PATH}", file=sys.stderr)
        return 1

    _self_test_horn()
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    # Remove any stale .in files in cases/
    for old in CASES_DIR.glob("*.in"):
        old.unlink()

    specs = build_all_cases()
    cases_meta: list[dict[str, Any]] = []

    with tempfile.TemporaryDirectory(prefix="icpc_gen_") as td:
        tmp_dir = Path(td)
        for cid, raw in specs:
            rel_rng = np.random.default_rng(9001007 + cid * 7919)
            meta = emit_and_verify(raw, rel_rng, tmp_dir)
            cases_meta.append(meta)

    samples_meta = inspect_samples()
    manifest = {
        "version": 1,
        "problem": "CF 2291A - Multi-Agent Collaboration Routing",
        "num_samples": len(samples_meta),
        "num_cases": len(cases_meta),
        "samples": samples_meta,
        "cases": cases_meta,
    }
    MANIFEST_PATH.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")

    elapsed = time.perf_counter() - t0
    print(f"Generated and verified {len(cases_meta)} cases + {len(samples_meta)} samples in {elapsed:.2f}s")
    print(f"{'Case':<30} {'N':>3} {'M':>4} {'Wmean':>5} {'B':>16} {'PlantedPts':>11} {'UB':>11} {'Cost/B':>7}")
    print("-" * 95)
    for m in samples_meta:
        cb = f"{m['planted_cost']/m['B']:.4f}" if m["planted_cost"] is not None else "-"
        pp = f"{m['planted_points']:.6f}" if m["planted_points"] is not None else "-"
        print(f"{m['name']:<30} {m['N']:>3} {m['M']:>4} {'-':>5} {m['B']:>16d} {pp:>11} {'-':>11} {cb:>7}")
    tot_p = 0.0
    tot_ub = 0.0
    for m in cases_meta:
        tot_p += m["planted_points"]
        tot_ub += m["analytic_ub"]
        cb = m["planted_cost"] / m["B"]
        extra_s = ""
        if "extra" in m and "greedy_ratio" in m["extra"]:
            extra_s = f"  [greedy={m['extra']['greedy_ratio']:.2f}x opt]"
        print(
            f"{m['name']:<30} {m['N']:>3} {m['M']:>4} {m['win_mean']:>5.1f} "
            f"{m['B']:>16d} {m['planted_points']:>11.6f} {m['analytic_ub']:>11.6f} {cb:>7.4f}{extra_s}"
        )
    print("-" * 95)
    print(f"{'BENCH-32 SUM':<30} {'':>3} {'':>4} {'':>5} {'':>16} {tot_p:>11.6f} {tot_ub:>11.6f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
