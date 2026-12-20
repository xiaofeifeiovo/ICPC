#!/usr/bin/env python3
"""Build the frozen v18 candidate (sk_both100 = Sinkhorn duals in rebuild_candidates & build_reduced_w
+ cp=1.00 for cb>0.10 + nogap) into tmp/v18_plan/frozen/.

Produces:
  - v18_readable.cpp  (production readable source, NO SEED hook)
  - v18_sub.cpp       (compressed submission via bench/compress.py)
  - v18_seed.cpp      (identical + SEED env hook; SEED=0 == production init)
"""
import hashlib
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
FROZEN = ROOT / "tmp" / "v18_plan" / "frozen"
FROZEN.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(ROOT / "bench"))
import compress as C


def remove_func(src: str, sig: str) -> str:
    i = src.index(sig)
    i = src.rindex("\n", 0, i) + 1
    j = src.index("{", i)
    d = 0
    while True:
        if src[j] == "{":
            d += 1
        elif src[j] == "}":
            d -= 1
            if d == 0:
                break
        j += 1
    return src[:i] + src[j + 2:]


def build_v18_readable() -> str:
    code = (ROOT / "solution_readable.cpp").read_text()

    # 1. Remove neutral gap-insert LNS (frees ~2.8 KB compressed, verified 8/8 tight-budget 0.08s feasible)
    code = remove_func(code, "NOINL int select_indep_blks(")
    code = remove_func(code, "NOINL bool hungarian_gap_insert(State& st, const VP& rw")
    code = remove_func(code, "NOINL bool lns_gap_insert(")
    code = code.replace(
        "bool hungarian_gap_insert(State& st, const VP& blks, double alpha, double mu, bool pc, double mix, double tcap);\n",
        "", 1
    )
    old_gap_call = "  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;\n"
    assert old_gap_call in code
    code = code.replace(old_gap_call, "", 1)

    # 2. Shared KL-regularized Sinkhorn dual potential solver (matches exact sk_both100 arithmetic)
    sinkhorn_fn = """// KL-regularized Sinkhorn dual potentials for open-path / assignment reduced weights.
// Input: km[0..sz-1][0..sz-1] holds raw weights (-1e30 if forbidden); cn/s1/s2 are stats over valid interior arcs.
NOINL bool sinkhorn_duals(int sz, double km[MAXN + 1][MAXN + 1], const double* rmx,
                          double s1, double s2, int cn, double* out_u, double* out_v, bool overwrite_valid_only) {
  double var = cn > 1 ? max(0.0, s2 / cn - (s1 / cn) * (s1 / cn)) : 0.0;
  double tau = sqrt(var) * 0.10;
  if (tau <= 1e-12) return false;
  static double rs[MAXN + 1], cs[MAXN + 1];
  double it = 1.0 / tau;
  for (int u = 0; u < sz; ++u) {
    double mx = rmx[u];
    for (int v = 0; v < sz; ++v) {
      double w = km[u][v];
      km[u][v] = (w > -1e29 && (w - mx) * it > -650.0) ? exp((w - mx) * it) : 0.0;
    }
    rs[u] = cs[u] = 1.0;
  }
  for (int q = 0; q < 20; ++q) {
    for (int v = 0; v < sz; ++v) {
      double s = 0.0;
      for (int u = 0; u < sz; ++u) s += km[u][v] * rs[u];
      cs[v] = s > 1e-300 ? 1.0 / (s + 1e-15) : 0.0;
    }
    for (int u = 0; u < sz; ++u) {
      double s = 0.0;
      for (int v = 0; v < sz; ++v) s += km[u][v] * cs[v];
      rs[u] = s > 1e-300 ? 1.0 / (s + 1e-15) : 0.0;
    }
  }
  for (int i = 0; i < sz; ++i) {
    if (rs[i] > 1e-300) out_u[i] = rmx[i] - tau * log(rs[i]);
    else if (!overwrite_valid_only) out_u[i] = 0.0;
    if (cs[i] > 1e-300) out_v[i] = -tau * log(cs[i]);
    else if (!overwrite_valid_only) out_v[i] = 0.0;
  }
  return true;
}

"""
    reb_old = """NOINL void rebuild_candidates(double alpha) {
  double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
  double cp = (cb > 0.65) ? min(3.5, 0.85 * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : ((cb > 0.10) ? 0.35 : 0.02);"""
    reb_new = sinkhorn_fn + """NOINL void rebuild_candidates(double alpha) {
  double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
  double cp = (cb > 0.10) ? min(3.5, 1.00 * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : 0.02;
  static double km[MAXN + 1][MAXN + 1], rmx[MAXN + 1], sdu[MAXN + 1], sdv[MAXN + 1];
  bool usk = false;
  if (N >= 4) {
    double s1 = 0.0, s2 = 0.0; int cn = 0;
    for (int u = 0; u < N; ++u) {
      double mx = -1e30;
      for (int v = 0; v < N; ++v) if (u != v && !forbid_adj[u][v]) {
        double w = e_val(u, v, alpha) - cp * meet_cost[u][v];
        km[u][v] = w; if (w > mx) mx = w; s1 += w; s2 += w * w; ++cn;
      } else km[u][v] = -1e30;
      rmx[u] = mx;
    }
    usk = sinkhorn_duals(N, km, rmx, s1, s2, cn, sdu, sdv, false);
  }"""
    assert reb_old in code
    code = code.replace(reb_old, reb_new, 1)

    rk_old = "      double w = e_val(a, b, alpha) - cp * meet_cost[a][b];\n      tv.emplace_back(-w, v); if (!d) vs.push_back(w);"
    rk_new = "      double w = e_val(a, b, alpha) - cp * meet_cost[a][b];\n      tv.emplace_back(-(usk ? (w - (d ? sdu[a] : sdv[b])) : w), v); if (!d) vs.push_back(w);"
    assert rk_old in code
    code = code.replace(rk_old, rk_new, 1)

    # 3. Replace build_reduced_w Hungarian AP blend with Sinkhorn duals (exact sk_both100 behavior!)
    brw_old = """static double rw_gl[MAXN + 1][MAXN + 1], ap_ru[MAXN + 1], ap_cv[MAXN + 1];
static float drwT[MAXN + 1][MAXN + 1];
static bool ap_cached = false, ap_bwd_flag = false;
NOINL void build_reduced_w(double alpha, double beta, double mw = 0.0, int am = 0, double tcap = 1e9, bool bwd = false) {
  static double r1[MAXN + 1], c1[MAXN + 1], r2[MAXN + 1], c2[MAXN + 1], ru[MAXN + 1], cv[MAXN + 1];
  for (int i = 0; i <= N; ++i) r1[i] = c1[i] = r2[i] = c2[i] = -1e18;
  auto ew = [&](int u, int v, double m) { return (u == N || v == N) ? 0.0 : (alpha * S_mat[u][v] - beta * R_mat[u][v] - m * meet_cost[u][v]); };
  auto ok = [&](int u, int v) { return u == N ? (v < N && L[v] <= 1) : (v == N ? (u < N && R[u] >= N) : !forbid_adj[u][v]); };
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double w = ew(u, v, mw); r1[u] = max(r1[u], w); c2[v] = max(c2[v], w); }
  for (int i = 0; i <= N; ++i) { if (r1[i] < -1e17) r1[i] = 0.0; if (c2[i] < -1e17) c2[i] = 0.0; }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double w = ew(u, v, mw); c1[v] = max(c1[v], w - r1[u]); r2[u] = max(r2[u], w - c2[v]); }
  for (int i = 0; i <= N; ++i) { ru[i] = 0.5 * (r1[i] + (r2[i] < -1e17 ? 0.0 : r2[i])); cv[i] = 0.5 * ((c1[i] < -1e17 ? 0.0 : c1[i]) + c2[i]); }
  if (am == 1 && N >= 6 && elapsed_sec() < tcap) {
    ap_cached = false; int s = N + 1;
    VD m1(s * s, 1e18), m2(s * s, 1e18), d1, d2, d3, d4; VI r;
    for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) m1[u * s + v] = m2[v * s + u] = -ew(u, v, mw);
    if (hungarian_rect(s, s, m1, r, tcap, &d1, &d2) && hungarian_rect(s, s, m2, r, tcap, &d3, &d4)) {
      bool sn = true;
      for (int i = 0; i < s; ++i) if (max({fabs(d1[i]), fabs(d2[i]), fabs(d3[i]), fabs(d4[i])}) > 1e6) { sn = false; break; }
      if (sn) { ap_cached = true; ap_bwd_flag = bwd; for (int i = 0; i <= N; ++i) { ap_ru[i] = -0.5 * (d1[i] + d4[i]); ap_cv[i] = -0.5 * (d2[i] + d3[i]); } }
    }
  }
  if (am > 0 && ap_cached) {
    bool t = (bwd != ap_bwd_flag);
    for (int i = 0; i <= N; ++i) { ru[i] = 0.5 * (ru[i] + (t ? ap_cv[i] : ap_ru[i])); cv[i] = 0.5 * (cv[i] + (t ? ap_ru[i] : ap_cv[i])); }
  }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) { double w = ew(u, v, 0.0) - ru[u] - cv[v]; rw_gl[u][v] = w; drwT[v][u] = (float)w; }
}"""

    brw_new = """static double rw_gl[MAXN + 1][MAXN + 1];
static float drwT[MAXN + 1][MAXN + 1];
NOINL void build_reduced_w(double alpha, double beta, double mw = 0.0, int am = 0, double tcap = 1e9, bool bwd = false) {
  (void)tcap; (void)bwd;
  static double r1[MAXN + 1], c1[MAXN + 1], r2[MAXN + 1], c2[MAXN + 1], ru[MAXN + 1], cv[MAXN + 1], bkm[MAXN + 1][MAXN + 1], brmx[MAXN + 1];
  for (int i = 0; i <= N; ++i) r1[i] = c1[i] = r2[i] = c2[i] = -1e18;
  auto ew = [&](int u, int v, double m) { return (u == N || v == N) ? 0.0 : (alpha * S_mat[u][v] - beta * R_mat[u][v] - m * meet_cost[u][v]); };
  auto ok = [&](int u, int v) { return u == N ? (v < N && L[v] <= 1) : (v == N ? (u < N && R[u] >= N) : !forbid_adj[u][v]); };
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double w = ew(u, v, mw); r1[u] = max(r1[u], w); c2[v] = max(c2[v], w); }
  for (int i = 0; i <= N; ++i) { if (r1[i] < -1e17) r1[i] = 0.0; if (c2[i] < -1e17) c2[i] = 0.0; }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double w = ew(u, v, mw); c1[v] = max(c1[v], w - r1[u]); r2[u] = max(r2[u], w - c2[v]); }
  for (int i = 0; i <= N; ++i) { ru[i] = 0.5 * (r1[i] + (r2[i] < -1e17 ? 0.0 : r2[i])); cv[i] = 0.5 * ((c1[i] < -1e17 ? 0.0 : c1[i]) + c2[i]); }
  if (N >= 6 && am >= 0) {
    double s1 = 0.0, s2 = 0.0; int cn = 0;
    for (int u = 0; u <= N; ++u) {
      double mx = -1e30;
      for (int v = 0; v <= N; ++v) if (ok(u, v)) {
        double w = ew(u, v, mw); bkm[u][v] = w; if (w > mx) mx = w;
        if (u < N && v < N) { s1 += w; s2 += w * w; ++cn; }
      } else bkm[u][v] = -1e30;
      brmx[u] = mx;
    }
    sinkhorn_duals(N + 1, bkm, brmx, s1, s2, cn, ru, cv, true);
  }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) { double w = ew(u, v, 0.0) - ru[u] - cv[v]; rw_gl[u][v] = w; drwT[v][u] = (float)w; }
}"""
    assert brw_old in code
    code = code.replace(brw_old, brw_new, 1)
    return code


def main():
    prod = build_v18_readable()
    p_read = FROZEN / "v18_readable.cpp"
    p_sub = FROZEN / "v18_sub.cpp"
    p_seed = FROZEN / "v18_seed.cpp"
    p_read.write_text(prod)

    old_rng = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
    new_rng = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'
    assert old_rng in prod
    p_seed.write_text(prod.replace(old_rng, new_rng, 1))

    C.compress(p_read, p_sub)
    b = p_sub.read_bytes()
    nl = b.count(b"\n")
    sha = hashlib.sha256(b).hexdigest()
    print(f"Frozen v18_readable.cpp: {len(prod.encode())} B, {prod.count(chr(10))} lines")
    print(f"Frozen v18_sub.cpp:      LF={len(b)} B, lines={nl}, CRLF={len(b)+nl} B (headroom={65536-(len(b)+nl)} B)")
    print(f"Frozen v18_sub.cpp SHA-256: {sha}")


if __name__ == "__main__":
    main()
