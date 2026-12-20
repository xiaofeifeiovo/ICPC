#!/usr/bin/env python3
"""Generate parameterized v17 source (v17_param.cpp) and nogap ablation source (v17_nogap.cpp).

All knobs default to exact v17 behavior.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BIN = ROOT / "tmp" / "v18_plan" / "bin"
SRC = (ROOT / "solution_readable.cpp").read_text()


def add_seed_hook(code: str) -> str:
    old = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
    new = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'
    assert old in code
    return code.replace(old, new, 1)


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


def build_nogap():
    code = add_seed_hook(SRC)
    code = remove_func(code, "NOINL int select_indep_blks(")
    code = remove_func(code, "NOINL bool hungarian_gap_insert(State& st, const VP& rw")
    code = remove_func(code, "NOINL bool lns_gap_insert(")
    code = code.replace(
        "bool hungarian_gap_insert(State& st, const VP& blks, double alpha, double mu, bool pc, double mix, double tcap);\n",
        "", 1
    )
    old_call = "  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;\n"
    assert old_call in code
    code = code.replace(old_call, "", 1)
    (BIN / "v17_nogap.cpp").write_text(code)


def build_param():
    code = add_seed_hook(SRC)

    macros = """
#ifndef BSA_CP
#define BSA_CP 88
#endif
#ifndef SHORT_CP
#define SHORT_CP 88
#endif
#ifndef BSA_T0
#define BSA_T0 0.55
#endif
#ifndef BSA_T1
#define BSA_T1 1.5
#endif
#ifndef BSA_CAP
#define BSA_CAP 2.38
#endif
#ifndef BSA_RAT
#define BSA_RAT 0.81
#endif
#ifndef MV_C1
#define MV_C1 350
#endif
#ifndef MV_C2_NORM
#define MV_C2_NORM 900
#endif
#ifndef REGRET_ETA
#define REGRET_ETA 0.0
#endif
#ifndef FULL_REGRET_ETA
#define FULL_REGRET_ETA 0.0
#endif
#ifndef SINKHORN_TAU
#define SINKHORN_TAU 0.0
#endif
#ifndef SMOOTH_CP
#define SMOOTH_CP 0
#endif
#ifndef CP_FLOOR_VAL
#define CP_FLOOR_VAL 0.0
#endif
#ifndef NO_BAD2
#define NO_BAD2 0
#endif
#ifndef SK_BEAM
#define SK_BEAM 0
#endif
#ifndef DROP_GAP
#define DROP_GAP 0
#endif
#ifndef REV_BAND_FIRST
#define REV_BAND_FIRST 0
#endif
"""
    anchor = "#ifndef TIME_LIMIT_SEC"
    assert anchor in code
    code = code.replace(anchor, macros + anchor, 1)

    # 1. Section 4B2 smooth cp transition & helper compute_cp() + Section 4B1 regret top-12 helper
    reb_old = """NOINL void rebuild_candidates(double alpha) {
  double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
  double cp = (cb > 0.65) ? min(3.5, 0.85 * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : ((cb > 0.10) ? 0.35 : 0.02);"""
    reb_new = """inline double compute_cp() {
  double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
#if 1
  if (CP_FLOOR_VAL > 0.0) {
    return (cb > 0.10) ? min(3.5, (double)CP_FLOOR_VAL * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : 0.02;
  }
#endif
#if SMOOTH_CP
  double lo_cp = (cb > 0.10) ? 0.35 : 0.02;
  double mid_cp = min(3.5, 0.85 * sqrt(1.0 + mu_lam));
  double hi_cp = min(3.5, 0.85 * sqrt(1.0 + max(mu_lam, 6.0)));
  if (cb <= 0.63) return lo_cp;
  if (cb < 0.67) { double t = (cb - 0.63) / 0.04; return lo_cp + t * (mid_cp - lo_cp); }
  if (cb <= 0.83) return mid_cp;
  if (cb < 0.87) { double t = (cb - 0.83) / 0.04; return mid_cp + t * (hi_cp - mid_cp); }
  return hi_cp;
#else
  return (cb > 0.65) ? min(3.5, 0.85 * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : ((cb > 0.10) ? 0.35 : 0.02);
#endif
}

NOINL void reorder_top12_regret(double alpha, double eta) {
  if (eta <= 0.0 || N < 3) return;
  double cp = compute_cp();
  static double r1[MAXN], r2[MAXN], c1v[MAXN], c2v[MAXN];
  static int r1j[MAXN], c1i[MAXN];
  for (int i = 0; i < N; ++i) { r1[i] = r2[i] = c1v[i] = c2v[i] = -1e30; r1j[i] = c1i[i] = -1; }
  for (int u = 0; u < N; ++u) {
    for (int v = 0; v < N; ++v) {
      if (u == v || forbid_adj[u][v]) continue;
      double w = e_val(u, v, alpha) - cp * meet_cost[u][v];
      if (w > r1[u]) { r2[u] = r1[u]; r1[u] = w; r1j[u] = v; }
      else if (w > r2[u]) r2[u] = w;
      if (w > c1v[v]) { c2v[v] = c1v[v]; c1v[v] = w; c1i[v] = u; }
      else if (w > c2v[v]) c2v[v] = w;
    }
  }
  pair<double, int> tmp[12];
  for (int u = 0; u < N; ++u) {
    int k = min(12, cand_out_cnt[u]);
    if (k > 1) {
      for (int i = 0; i < k; ++i) {
        int v = cand_out[u][i];
        double w = e_val(u, v, alpha) - cp * meet_cost[u][v];
        double alt = (c1i[v] == u) ? c2v[v] : c1v[v];
        double sc = (alt > -1e29) ? (w - eta * alt) : w;
        tmp[i] = {-sc, v};
      }
      stable_sort(tmp, tmp + k, [](const pair<double, int>& a, const pair<double, int>& b) { return a.first < b.first; });
      for (int i = 0; i < k; ++i) cand_out[u][i] = tmp[i].second;
    }
    int ki = min(12, cand_in_cnt[u]);
    if (ki > 1) {
      for (int i = 0; i < ki; ++i) {
        int x = cand_in[u][i];
        double w = e_val(x, u, alpha) - cp * meet_cost[x][u];
        double alt = (r1j[x] == u) ? r2[x] : r1[x];
        double sc = (alt > -1e29) ? (w - eta * alt) : w;
        tmp[i] = {-sc, x};
      }
      stable_sort(tmp, tmp + ki, [](const pair<double, int>& a, const pair<double, int>& b) { return a.first < b.first; });
      for (int i = 0; i < ki; ++i) cand_in[u][i] = tmp[i].second;
    }
  }
}

NOINL void rebuild_candidates(double alpha) {
  double cp = compute_cp();
  static double sk_du[MAXN], sk_dv[MAXN], rg_r1[MAXN], rg_r2[MAXN], rg_c1[MAXN], rg_c2[MAXN];
  static int rg_r1j[MAXN], rg_c1i[MAXN];
  bool use_sk = (SINKHORN_TAU > 0.0 && N >= 4);
  bool use_frg = (!use_sk && FULL_REGRET_ETA > 0.0 && N >= 3);
  if (use_sk) {
    static double Kmat[MAXN][MAXN], rmx[MAXN], rs[MAXN], cs[MAXN];
    double s1 = 0.0, s2 = 0.0; int cnt = 0;
    for (int u = 0; u < N; ++u) {
      double mx = -1e30;
      for (int v = 0; v < N; ++v) if (u != v && !forbid_adj[u][v]) {
        double w = e_val(u, v, alpha) - cp * meet_cost[u][v];
        Kmat[u][v] = w; if (w > mx) mx = w; s1 += w; s2 += w * w; ++cnt;
      } else Kmat[u][v] = -1e30;
      rmx[u] = mx;
    }
    double var = cnt > 1 ? max(0.0, s2 / cnt - (s1 / cnt) * (s1 / cnt)) : 0.0;
    double tau = sqrt(var) * (double)SINKHORN_TAU;
    if (tau > 1e-12) {
      double itau = 1.0 / tau;
      for (int u = 0; u < N; ++u) {
        double mx = rmx[u];
        for (int v = 0; v < N; ++v) {
          double w = Kmat[u][v];
          if (w > -1e29) { double z = (w - mx) * itau; Kmat[u][v] = (z > -650.0) ? exp(z) : 0.0; }
          else Kmat[u][v] = 0.0;
        }
        rs[u] = 1.0; cs[u] = 1.0;
      }
      for (int it = 0; it < 20; ++it) {
        for (int v = 0; v < N; ++v) {
          double s = 0.0;
          for (int u = 0; u < N; ++u) s += Kmat[u][v] * rs[u];
          cs[v] = (s > 1e-300) ? (1.0 / (s + 1e-15)) : 0.0;
        }
        for (int u = 0; u < N; ++u) {
          double s = 0.0;
          for (int v = 0; v < N; ++v) s += Kmat[u][v] * cs[v];
          rs[u] = (s > 1e-300) ? (1.0 / (s + 1e-15)) : 0.0;
        }
      }
      for (int i = 0; i < N; ++i) {
        sk_du[i] = (rs[i] > 1e-300) ? (rmx[i] - tau * log(rs[i])) : 0.0;
        sk_dv[i] = (cs[i] > 1e-300) ? (-tau * log(cs[i])) : 0.0;
      }
    } else use_sk = false;
  } else if (use_frg) {
    for (int i = 0; i < N; ++i) { rg_r1[i] = rg_r2[i] = rg_c1[i] = rg_c2[i] = -1e30; rg_r1j[i] = rg_c1i[i] = -1; }
    for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v) if (u != v && !forbid_adj[u][v]) {
      double w = e_val(u, v, alpha) - cp * meet_cost[u][v];
      if (w > rg_r1[u]) { rg_r2[u] = rg_r1[u]; rg_r1[u] = w; rg_r1j[u] = v; } else if (w > rg_r2[u]) rg_r2[u] = w;
      if (w > rg_c1[v]) { rg_c2[v] = rg_c1[v]; rg_c1[v] = w; rg_c1i[v] = u; } else if (w > rg_c2[v]) rg_c2[v] = w;
    }
  }"""
    assert reb_old in code
    code = code.replace(reb_old, reb_new, 1)

    # Hook full-matrix regret / Sinkhorn score into candidate ranking (keep vs on raw w for top_edge_gain)
    rk_old = "      double w = e_val(a, b, alpha) - cp * meet_cost[a][b];\n      tv.emplace_back(-w, v); if (!d) vs.push_back(w);"
    rk_new = """      double w = e_val(a, b, alpha) - cp * meet_cost[a][b];
      double rw = w;
      if (use_sk) rw = w - (d ? sk_du[a] : sk_dv[b]);
      else if (use_frg) {
        double alt = d ? ((rg_r1j[a] == b) ? rg_r2[a] : rg_r1[a]) : ((rg_c1i[b] == a) ? rg_c2[b] : rg_c1[b]);
        if (alt > -1e29) rw = w - (double)FULL_REGRET_ETA * alt;
      }
      tv.emplace_back(-rw, v); if (!d) vs.push_back(w);"""
    assert rk_old in code
    code = code.replace(rk_old, rk_new, 1)

    # 2. In run_sa: save & apply top-12 regret AFTER T0 sampling, re-apply on mid-SA rebuild, restore on exit
    # Also parameterize BSA_CP / SHORT_CP and MV_C1 / MV_C2_NORM
    sa_after_t0_old = "  double pen = st.cost > B ? 8.0 + 2.0 * mu_lam : 1.0 + mu_lam, lg = 0.0, iq = 0.0;"
    sa_after_t0_new = """  bool is_bsa_mode = (!pc && dur > 1.0);
  int cp_prob = is_bsa_mode ? BSA_CP : SHORT_CP;
  static int sv_out[MAXN][12], sv_in[MAXN][12];
  bool did_regret = (is_bsa_mode && REGRET_ETA > 0.0);
  if (did_regret) {
    for (int u = 0; u < N; ++u) {
      memcpy(sv_out[u], cand_out[u], sizeof(int) * min(12, cand_out_cnt[u]));
      memcpy(sv_in[u], cand_in[u], sizeof(int) * min(12, cand_in_cnt[u]));
    }
    reorder_top12_regret(g_alpha(st.G), (double)REGRET_ETA);
  }
  double pen = st.cost > B ? 8.0 + 2.0 * mu_lam : 1.0 + mu_lam, lg = 0.0, iq = 0.0;"""
    assert sa_after_t0_old in code
    code = code.replace(sa_after_t0_old, sa_after_t0_new, 1)

    # Move weights
    mw_old = "  int c1 = 350, c2 = pinned_cnt >= max(3, N / 25) ? 600 : 900, c3 = 960, c4 = c3 + (sym_ratio > 0.65 ? 240 : (sym_ratio > 0.35 ? 80 : 0));"
    mw_new = "  int c1 = pinned_cnt >= max(3, N / 25) ? 350 : MV_C1, c2 = pinned_cnt >= max(3, N / 25) ? 600 : MV_C2_NORM, c3 = 960, c4 = c3 + (sym_ratio > 0.65 ? 240 : (sym_ratio > 0.35 ? 80 : 0));"
    assert mw_old in code
    code = code.replace(mw_old, mw_new, 1)

    # Mid-SA rebuild keeps regret rule and updates saved baseline top-12
    mid_reb_old = "      if (!pc && (i & 65535) == 0 && llabs(st.G - og) > max(5000LL, (Q_s + og) / 25)) { og = st.G; rebuild_candidates(g_alpha(st.G)); }"
    mid_reb_new = """      if (!pc && (i & 65535) == 0 && llabs(st.G - og) > max(5000LL, (Q_s + og) / 25)) {
        og = st.G; rebuild_candidates(g_alpha(st.G));
        if (did_regret) {
          for (int u = 0; u < N; ++u) {
            memcpy(sv_out[u], cand_out[u], sizeof(int) * min(12, cand_out_cnt[u]));
            memcpy(sv_in[u], cand_in[u], sizeof(int) * min(12, cand_in_cnt[u]));
          }
          reorder_top12_regret(g_alpha(st.G), (double)REGRET_ETA);
        }
      }"""
    assert mid_reb_old in code
    code = code.replace(mid_reb_old, mid_reb_new, 1)

    # Candidate selection probabilities (two places: single shift and block shift)
    cp1_old = "      if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[u])) {"
    cp1_new = "      if (uc && rng.ri(100) < cp_prob && (cand_in_cnt[u] || cand_out_cnt[u])) {"
    cp2_old = "        if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[v])) {"
    cp2_new = "        if (uc && rng.ri(100) < cp_prob && (cand_in_cnt[u] || cand_out_cnt[v])) {"
    assert cp1_old in code and cp2_old in code
    code = code.replace(cp1_old, cp1_new, 1).replace(cp2_old, cp2_new, 1)

    # Restore original top-12 on exit of run_sa
    sa_exit_old = "  if (pc) { if (st.cost > bc) st.init(ba); }"
    sa_exit_new = """  if (did_regret) {
    for (int u = 0; u < N; ++u) {
      memcpy(cand_out[u], sv_out[u], sizeof(int) * min(12, cand_out_cnt[u]));
      memcpy(cand_in[u], sv_in[u], sizeof(int) * min(12, cand_in_cnt[u]));
    }
  }
  if (pc) { if (st.cost > bc) st.init(ba); }"""
    assert sa_exit_old in code
    code = code.replace(sa_exit_old, sa_exit_new, 1)

    # 3. Big-SA u, t0, t1 in phase_ils
    bsa_old = """    double u = h ? min(1.57, (TL - elapsed_sec()) * 0.75) : min(2.38, (TL - elapsed_sec()) * 0.81);
    if (u > 0.04) {
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);"""
    bsa_new = """    double u = h ? min(1.57, (TL - elapsed_sec()) * 0.75) : min((double)BSA_CAP, (TL - elapsed_sec()) * (double)BSA_RAT);
    if (u > 0.04) {
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : (double)BSA_T0, h ? 0.15 : (double)BSA_T1);"""
    assert bsa_old in code
    code = code.replace(bsa_old, bsa_new, 1)

    # 4. Section 4D1 refine_band reverse-first
    rb_old = "  bool rev = pass & 1;"
    rb_new = "  bool rev = (REV_BAND_FIRST && pass < 2) ? !(pass & 1) : (bool)(pass & 1);"
    assert rb_old in code
    code = code.replace(rb_old, rb_new, 1)

    # 5. DROP_GAP toggle in run_lns
    dg_old = "  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;"
    dg_new = "  if (!DROP_GAP && !dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;"
    assert dg_old in code
    code = code.replace(dg_old, dg_new, 1)

    # 6. NO_BAD2: replace dead blk_bad2 (28 <= r < 48) with blk_cout (r < 48)
    nb_old = "      } else if (uc && s && r < 28) {"
    nb_new = "      } else if (uc && s && r < (NO_BAD2 ? 48 : 28)) {"
    assert nb_old in code
    code = code.replace(nb_old, nb_new, 1)

    # 7. SK_BEAM: use Sinkhorn duals in build_reduced_w for frontier_beam & refine_band
    code = code.replace("  if (am == 1 && N >= 6 && elapsed_sec() < tcap) {",
                        "  if (!SK_BEAM && am == 1 && N >= 6 && elapsed_sec() < tcap) {", 1)
    sb_old = "  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) { double w = ew(u, v, 0.0) - ru[u] - cv[v]; rw_gl[u][v] = w; drwT[v][u] = (float)w; }"
    sb_new = """  if (SK_BEAM && N >= 6 && am >= 0) {
    static double bkm[MAXN + 1][MAXN + 1], brmx[MAXN + 1], brs[MAXN + 1], bcs[MAXN + 1];
    double s1 = 0.0, s2 = 0.0; int cn = 0;
    for (int u = 0; u <= N; ++u) {
      double mx = -1e30;
      for (int v = 0; v <= N; ++v) if (ok(u, v)) {
        double w = ew(u, v, mw); bkm[u][v] = w; if (w > mx) mx = w;
        if (u < N && v < N) { s1 += w; s2 += w * w; ++cn; }
      } else bkm[u][v] = -1e30;
      brmx[u] = mx;
    }
    double tau = sqrt(cn > 1 ? max(0.0, s2 / cn - (s1 / cn) * (s1 / cn)) : 0.0) * 0.10;
    if (tau > 1e-12) {
      double it = 1.0 / tau;
      for (int u = 0; u <= N; ++u) {
        for (int v = 0; v <= N; ++v) { double w = bkm[u][v]; bkm[u][v] = (w > -1e29 && (w - brmx[u]) * it > -650.0) ? exp((w - brmx[u]) * it) : 0.0; }
        brs[u] = bcs[u] = 1.0;
      }
      for (int q = 0; q < 20; ++q) {
        for (int v = 0; v <= N; ++v) { double s = 0.0; for (int u = 0; u <= N; ++u) s += bkm[u][v] * brs[u]; bcs[v] = s > 1e-300 ? 1.0 / (s + 1e-15) : 0.0; }
        for (int u = 0; u <= N; ++u) { double s = 0.0; for (int v = 0; v <= N; ++v) s += bkm[u][v] * bcs[v]; brs[u] = s > 1e-300 ? 1.0 / (s + 1e-15) : 0.0; }
      }
      for (int i = 0; i <= N; ++i) {
        if (brs[i] > 1e-300) ru[i] = brmx[i] - tau * log(brs[i]);
        if (bcs[i] > 1e-300) cv[i] = -tau * log(bcs[i]);
      }
    }
  }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) { double w = ew(u, v, 0.0) - ru[u] - cv[v]; rw_gl[u][v] = w; drwT[v][u] = (float)w; }"""
    assert sb_old in code
    code = code.replace(sb_old, sb_new, 1)

    (BIN / "v17_param.cpp").write_text(code)


if __name__ == "__main__":
    build_nogap()
    build_param()
    print("Generated v17_nogap.cpp and v17_param.cpp successfully.")
