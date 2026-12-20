#!/usr/bin/env python3
"""Build C0, C1, C2 sources (clean SEED-hooked + prod-compressed size check) for Stage 3.C."""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / "tmp" / "v19_work"
SRC_DIR = WORK / "src_c"
SRC_DIR.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(ROOT / "bench"))
import compress as C

BASE_SRC = (ROOT / "solution_readable.cpp").read_text()

OLD_RNG = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
NEW_RNG = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'


def add_seed_hook(code: str) -> str:
    assert OLD_RNG in code
    return code.replace(OLD_RNG, NEW_RNG, 1)


def make_c_variant(kind: str) -> str:
    """kind in ('C0', 'C1', 'C2'):
      C0: e_{uv} = csnap_alpha * S - 2e-6 * R (from latest rebuild_candidates)
      C1: w_{uv} = e_{uv} - csnap_cp * meet_cost[u][v]
      C2: d_{uv} = w_{uv} - csnap_u[u] - csnap_v[v]
    Only active in main SA (!pc && dur > 1.0); falls back to original get_worst_cuts on
    N<4, zero variance, empty row/col, forbid_adj, non-finite dual, or flipped matrix.
    """
    code = BASE_SRC
    mode_id = {"C0": 0, "C1": 1, "C2": 2}[kind]

    if mode_id == 2:
        sk_sig_old = """NOINL bool sinkhorn_duals(int sz, double km[MAXN + 1][MAXN + 1], const double* rmx,
                          double s1, double s2, int cn, double* out_u, double* out_v, bool overwrite_valid_only) {"""
        sk_sig_new = """NOINL bool sinkhorn_duals(int sz, double km[MAXN + 1][MAXN + 1], const double* rmx,
                          double s1, double s2, int cn, double* out_u, double* out_v, bool overwrite_valid_only,
                          bool* out_uok = nullptr, bool* out_vok = nullptr) {"""
        assert sk_sig_old in code
        code = code.replace(sk_sig_old, sk_sig_new, 1)

        sk_end_old = """  for (int i = 0; i < sz; ++i) {
    if (rs[i] > 1e-300) out_u[i] = rmx[i] - tau * log(rs[i]);
    else if (!overwrite_valid_only) out_u[i] = 0.0;
    if (cs[i] > 1e-300) out_v[i] = -tau * log(cs[i]);
    else if (!overwrite_valid_only) out_v[i] = 0.0;
  }
  return true;"""
        sk_end_new = """  for (int i = 0; i < sz; ++i) {
    bool uok = rs[i] > 1e-300, vok = cs[i] > 1e-300;
    if (uok) out_u[i] = rmx[i] - tau * log(rs[i]);
    else if (!overwrite_valid_only) out_u[i] = 0.0;
    if (vok) out_v[i] = -tau * log(cs[i]);
    else if (!overwrite_valid_only) out_v[i] = 0.0;
    if (out_uok) out_uok[i] = uok && isfinite(out_u[i]);
    if (out_vok) out_vok[i] = vok && isfinite(out_v[i]);
  }
  return true;"""
        assert sk_end_old in code
        code = code.replace(sk_end_old, sk_end_new, 1)

    # Cache declarations right before rebuild_candidates
    if mode_id == 0:
        cache_decl = "bool prob_flipped = false, csnap_ok = false;\nint csnap_n = 0;\ndouble csnap_alpha = 0.0;\n"
    elif mode_id == 1:
        cache_decl = "bool prob_flipped = false, csnap_ok = false;\nint csnap_n = 0;\ndouble csnap_alpha = 0.0, csnap_cp = 0.0;\n"
    else:
        cache_decl = ("bool prob_flipped = false, csnap_ok = false, csnap_sk = false;\n"
                      "int csnap_n = 0;\ndouble csnap_alpha = 0.0, csnap_cp = 0.0;\n"
                      "double csnap_u[MAXN], csnap_v[MAXN];\nbool csnap_uok[MAXN], csnap_vok[MAXN];\n")

    reb_sig = "NOINL void rebuild_candidates(double alpha) {"
    assert reb_sig in code
    code = code.replace(reb_sig, cache_decl + "\n" + reb_sig, 1)

    fp_sig = "NOINL void flip_problem() {"
    assert fp_sig in code
    code = code.replace(fp_sig, fp_sig + "\n  prob_flipped = !prob_flipped;", 1)

    reb_sk_old = "    usk = sinkhorn_duals(N, km, rmx, s1, s2, cn, sdu, sdv, false);\n  }"
    if mode_id == 0:
        reb_sk_new = """    usk = sinkhorn_duals(N, km, rmx, s1, s2, cn, sdu, sdv, false);
    if (!prob_flipped) { csnap_ok = true; csnap_n = N; csnap_alpha = alpha; }
  } else { csnap_ok = false; }"""
    elif mode_id == 1:
        reb_sk_new = """    usk = sinkhorn_duals(N, km, rmx, s1, s2, cn, sdu, sdv, false);
    if (!prob_flipped) { csnap_ok = true; csnap_n = N; csnap_alpha = alpha; csnap_cp = cp; }
  } else { csnap_ok = false; }"""
    else:
        reb_sk_new = """    usk = sinkhorn_duals(N, km, rmx, s1, s2, cn, sdu, sdv, false, csnap_uok, csnap_vok);
    if (!prob_flipped) {
      csnap_ok = true; csnap_n = N; csnap_alpha = alpha; csnap_cp = cp; csnap_sk = usk;
      for (int i = 0; i < N; ++i) { csnap_u[i] = sdu[i]; csnap_v[i] = sdv[i]; if (!usk) csnap_uok[i] = csnap_vok[i] = false; }
    }
  } else { csnap_ok = false; csnap_sk = false; }"""
    assert reb_sk_old in code
    code = code.replace(reb_sk_old, reb_sk_new, 1)

    # Add get_worst_cuts_sa right after get_worst_cuts
    gwc_old = """NOINL VI get_worst_cuts(const State& st, double alpha, int lim) {
  if (N < 2) return {};
  VPD v; v.reserve(N - 1);
  for (int k = 1; k < N; ++k) if (!(is_pinned[st.pi[k]] && is_pinned[st.pi[k + 1]])) v.emplace_back(e_val(st.pi[k], st.pi[k + 1], alpha), k);
  if (v.empty()) for (int k = 1; k < N; ++k) v.emplace_back(e_val(st.pi[k], st.pi[k + 1], alpha), k);
  int tk = min(lim, vsz(v)); topk(v, tk, true);
  VI r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
  return r;
}"""
    if mode_id == 0:
        gwc_sa = """
NOINL VI get_worst_cuts_sa(const State& st, double alpha, int lim) {
  if (N < 4 || !csnap_ok || prob_flipped || csnap_n != N) return get_worst_cuts(st, alpha, lim);
  VPD v; v.reserve(N - 1);
  auto add_edges = [&](bool skip_pp) -> bool {
    v.clear();
    for (int k = 1; k < N; ++k) {
      int a = st.pi[k], b = st.pi[k + 1];
      if (skip_pp && is_pinned[a] && is_pinned[b]) continue;
      if (forbid_adj[a][b]) return false;
      double val = e_val(a, b, csnap_alpha);
      if (!isfinite(val)) return false;
      v.emplace_back(val, k);
    }
    return true;
  };
  if (!add_edges(true)) return get_worst_cuts(st, alpha, lim);
  if (v.empty() && !add_edges(false)) return get_worst_cuts(st, alpha, lim);
  int tk = min(lim, vsz(v)); topk(v, tk, true);
  VI r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
  return r;
}"""
    elif mode_id == 1:
        gwc_sa = """
NOINL VI get_worst_cuts_sa(const State& st, double alpha, int lim) {
  if (N < 4 || !csnap_ok || prob_flipped || csnap_n != N) return get_worst_cuts(st, alpha, lim);
  VPD v; v.reserve(N - 1);
  auto add_edges = [&](bool skip_pp) -> bool {
    v.clear();
    for (int k = 1; k < N; ++k) {
      int a = st.pi[k], b = st.pi[k + 1];
      if (skip_pp && is_pinned[a] && is_pinned[b]) continue;
      if (forbid_adj[a][b]) return false;
      double val = e_val(a, b, csnap_alpha) - csnap_cp * meet_cost[a][b];
      if (!isfinite(val)) return false;
      v.emplace_back(val, k);
    }
    return true;
  };
  if (!add_edges(true)) return get_worst_cuts(st, alpha, lim);
  if (v.empty() && !add_edges(false)) return get_worst_cuts(st, alpha, lim);
  int tk = min(lim, vsz(v)); topk(v, tk, true);
  VI r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
  return r;
}"""
    else:
        gwc_sa = """
NOINL VI get_worst_cuts_sa(const State& st, double alpha, int lim) {
  if (N < 4 || !csnap_ok || !csnap_sk || prob_flipped || csnap_n != N) return get_worst_cuts(st, alpha, lim);
  VPD v; v.reserve(N - 1);
  auto add_edges = [&](bool skip_pp) -> bool {
    v.clear();
    for (int k = 1; k < N; ++k) {
      int a = st.pi[k], b = st.pi[k + 1];
      if (skip_pp && is_pinned[a] && is_pinned[b]) continue;
      if (forbid_adj[a][b] || !csnap_uok[a] || !csnap_vok[b]) return false;
      double val = e_val(a, b, csnap_alpha) - csnap_cp * meet_cost[a][b] - csnap_u[a] - csnap_v[b];
      if (!isfinite(val)) return false;
      v.emplace_back(val, k);
    }
    return true;
  };
  if (!add_edges(true)) return get_worst_cuts(st, alpha, lim);
  if (v.empty() && !add_edges(false)) return get_worst_cuts(st, alpha, lim);
  int tk = min(lim, vsz(v)); topk(v, tk, true);
  VI r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
  return r;
}"""
    assert gwc_old in code
    code = code.replace(gwc_old, gwc_old + gwc_sa, 1)

    # Wire into run_sa ONLY when main SA (!pc && dur > 1.0)
    b1_old = "  VI bad = uc ? get_worst_cuts(st, g_alpha(st.G), 44) : VI{};"
    b1_new = "  bool sa_cuts = !pc && dur > 1.0;\n  VI bad = uc ? (sa_cuts ? get_worst_cuts_sa(st, g_alpha(st.G), 44) : get_worst_cuts(st, g_alpha(st.G), 44)) : VI{};"
    assert b1_old in code
    code = code.replace(b1_old, b1_new, 1)

    b2_old = "      if (uc && (i & 16383) == 0) bad = get_worst_cuts(st, g_alpha(st.G), 44);"
    b2_new = "      if (uc && (i & 16383) == 0) bad = sa_cuts ? get_worst_cuts_sa(st, g_alpha(st.G), 44) : get_worst_cuts(st, g_alpha(st.G), 44);"
    assert b2_old in code
    code = code.replace(b2_old, b2_new, 1)

    return code


def main():
    v18_crlf = len((ROOT / "solution.cpp").read_bytes()) + (ROOT / "solution.cpp").read_bytes().count(b"\n")
    for kind in ("C0", "C1", "C2"):
        prod = make_c_variant(kind)
        seed_src = add_seed_hook(prod)
        (SRC_DIR / f"{kind}_prod.cpp").write_text(prod)
        (SRC_DIR / f"{kind}_seed.cpp").write_text(seed_src)
        sub_p = SRC_DIR / f"{kind}_sub.cpp"
        C.compress(SRC_DIR / f"{kind}_prod.cpp", sub_p)
        b = sub_p.read_bytes()
        nl = b.count(b"\n")
        crlf = len(b) + nl
        print(f"[{kind}] compressed: LF={len(b)} B, lines={nl}, CRLF={crlf} B (delta vs v18: {crlf - v18_crlf:+d} B, headroom={65536 - crlf} B)")
    print("Built all C sources successfully.")


if __name__ == "__main__":
    main()
