#!/usr/bin/env python3
"""Create v15_speed.cpp from v15_base.cpp with macro-gated hot-path speedups:
  -DSPD_PACK_SR=1      : single uint32_t SR_mat[u][v] (1.0 MB vs 1.5 MB S_mat+R_mat) for exact dg,de
  -DSPD_EW16=1         : int16_t ew16[u][v] (0.5 MB) exact-upper-bound pre-filter inside run_sa
  -DSPD_FAST_CAN=1     : bidirectional can_shift_r (min(|X|,|Y|)) + zero-DAG single-node tsh1
  -DSPD_FAST_REBUILD=1 : memmove + constant-delta pO/pP update in app_shift_r (no serial prefix chain)
  -DSPD_FAST_SWAP=1    : apply ew16 prefilter to swap1 as well
  -DSPD_LAZY_REV=1     : do NOT rebuild pOP/pD/pRG/pRE on every accept when sym_ratio > 0.35 inside run_sa
                         (uses rev_int fallback on the ~5.8% rev proposals; run_vnd/3opt still call ensure_rev())
  -DSPD_LAZY_DRG=1     : skip tin/tout scan in drg() when drawing from cand_in/cand_out (only check on accept!)
  -DSPD_FAST_C3=1      : draw z without wasting iterations when c3 order fails? (kept simple: also check ew16!)
All default to 0 (identical behavior to v15_base.cpp).
"""
from pathlib import Path

D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_base.cpp').read_text()

macros = r"""
#ifndef SPD_PACK_SR
#define SPD_PACK_SR 0
#endif
#ifndef SPD_EW16
#define SPD_EW16 0
#endif
#ifndef SPD_FAST_CAN
#define SPD_FAST_CAN 0
#endif
#ifndef SPD_FAST_REBUILD
#define SPD_FAST_REBUILD 0
#endif
#ifndef SPD_FAST_SWAP
#define SPD_FAST_SWAP 0
#endif
#ifndef SPD_LAZY_REV
#define SPD_LAZY_REV 0
#endif
#ifndef SPD_LAZY_DRG
#define SPD_LAZY_DRG 0
#endif
"""

s = s.replace("namespace sol {", macros + "\nnamespace sol {", 1)

# 1. Packed SR matrix + ew16
sr_decl = r"""
#if SPD_PACK_SR
uint32_t SR_mat[MAXN + 1][MAXN + 1];
bool use_sr_pack = false;
#endif
#if SPD_EW16
int16_t ew16[MAXN + 1][MAXN + 1];
double ew_inv_sc = 0.0, ew_alpha = 0.0, ew_eps = 0.0;
i32 ew_maxS = 0;
void build_ew16(double al) {
  double mn = 1e30, mx = -1e30; i32 mxs = 0;
  for (int i = 0; i < N; ++i) {
    ew16[i][N] = ew16[N][i] = 0;
    for (int j = 0; j < N; ++j) if (i != j) {
      double w = al * S_mat[i][j] - 2.0e-6 * R_mat[i][j];
      if (w < mn) mn = w;
      if (w > mx) mx = w;
      if (S_mat[i][j] > mxs) mxs = S_mat[i][j];
    }
  }
  ew16[N][N] = 0;
  double mid = 0.5 * (mn + mx);
  double half = max(1e-12, 0.5 * (mx - mn));
  double sc = 30000.0 / half;
  ew_inv_sc = 1.0 / sc;
  ew_alpha = al;
  ew_maxS = mxs;
  ew_eps = 3.01 * ew_inv_sc;
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < N; ++j) {
      if (i == j) { ew16[i][j] = 0; continue; }
      double w = al * S_mat[i][j] - 2.0e-6 * R_mat[i][j];
      ew16[i][j] = (int16_t)llround((w - mid) * sc);
    }
  }
}
#endif
"""
s = s.replace("int16_t R_mat[MAXN + 1][MAXN + 1];", "int16_t R_mat[MAXN + 1][MAXN + 1];\n" + sr_decl, 1)

sr_init = r"""
#if SPD_PACK_SR
  {
    bool okp = true;
    for (int i = 0; i < N && okp; ++i) for (int j = 0; j < N; ++j) {
      if (S_mat[i][j] < 0 || S_mat[i][j] >= (1 << 19) || R_mat[i][j] < 0 || R_mat[i][j] > 1000) { okp = false; break; }
    }
    use_sr_pack = okp;
    if (okp) {
      for (int i = 0; i <= N; ++i) for (int j = 0; j <= N; ++j)
        SR_mat[i][j] = ((uint32_t)S_mat[i][j] << 13) | (uint32_t)R_mat[i][j];
    }
  }
#endif
"""
s = s.replace(
    "  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) R_mat[i][j] = (int16_t)in.milli();",
    "  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) R_mat[i][j] = (int16_t)in.milli();\n" + sr_init,
    1
)

# 2. Fast ev_shift_r with SPD_PACK_SR
old_evsr = """inline void ev_shift_r(const State& s, int a, int b, int c, i64& g, i64& e, i64& k) {
  const int* pi = s.pi; g = e = 0;
  k = (s.pO[c] - s.pO[b]) * (s.pP[b] - s.pP[a - 1]) - (s.pO[b] - s.pO[a - 1]) * (s.pP[c] - s.pP[b]);
  ade(pi[a - 1], pi[b + 1], pi[a - 1], pi[a], g, e); ade(pi[c], pi[a], pi[b], pi[b + 1], g, e); ade(pi[b], pi[c + 1], pi[c], pi[c + 1], g, e);
}"""
new_evsr = """inline void ev_shift_r(const State& s, int a, int b, int c, i64& g, i64& e, i64& k) {
  const int* pi = s.pi;
  k = (s.pO[c] - s.pO[b]) * (s.pP[b] - s.pP[a - 1]) - (s.pO[b] - s.pO[a - 1]) * (s.pP[c] - s.pP[b]);
#if SPD_PACK_SR
  if (use_sr_pack) {
    int p1 = pi[a - 1], p2 = pi[a], p3 = pi[b], p4 = pi[b + 1], p5 = pi[c], p6 = pi[c + 1];
    i64 d = (i64)SR_mat[p1][p4] + SR_mat[p5][p2] + SR_mat[p3][p6]
          - (i64)SR_mat[p1][p2] - (i64)SR_mat[p3][p4] - (i64)SR_mat[p5][p6];
    e = ((d + 4096) & 8191) - 4096;
    g = (d - e) >> 13;
    return;
  }
#endif
  g = e = 0;
  ade(pi[a - 1], pi[b + 1], pi[a - 1], pi[a], g, e); ade(pi[c], pi[a], pi[b], pi[b + 1], g, e); ade(pi[b], pi[c + 1], pi[c], pi[c + 1], g, e);
}"""
assert old_evsr in s
s = s.replace(old_evsr, new_evsr, 1)

# 3. SPD_LAZY_REV in State::rebuild_range
old_rr = """  NOINL void rebuild_range(int lo, int hi) {
    if (sym_ratio > 0.35) { rebuild_from(lo); return; }
    for (int k = max(1, lo), e = min(N, hi); k <= e; ++k) { int a = pi[k]; pos[a] = k; pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a]; }
    rev_dirty = true;
  }"""
new_rr = """  NOINL void rebuild_range(int lo, int hi) {
#if !SPD_LAZY_REV
    if (sym_ratio > 0.35) { rebuild_from(lo); return; }
#endif
    for (int k = max(1, lo), e = min(N, hi); k <= e; ++k) { int a = pi[k]; pos[a] = k; pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a]; }
    rev_dirty = true;
  }"""
assert old_rr in s
s = s.replace(old_rr, new_rr, 1)

# 4. SPD_FAST_CAN: bidirectional can_shift_r + can_shift_1_nodag
old_can = """  NOINL bool can_shift_r(int a, int b, int c) const {
    if (no_constraints) return true;
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
    return true;
  }"""
new_can = """  NOINL bool can_shift_r(int a, int b, int c) const {
    if (no_constraints) return true;
    int lx = b - a + 1, ly = c - b;
#if SPD_FAST_CAN
    if (lx <= ly) {
      for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
      for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
      if (has_dag) for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
    } else {
      for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
      for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
      if (has_dag) for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw <= b) return false; }
    }
    return true;
#else
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
    return true;
#endif
  }
#if SPD_FAST_CAN
  inline bool can_shift_1_nodag(int a, int c) const {
    if (no_constraints) return true;
    if (c > a) {
      for (int k = a + 1; k <= c; ++k) if (k - 1 < L[pi[k]]) return false;
    } else {
      for (int k = c; k < a; ++k) if (k + 1 > R[pi[k]]) return false;
    }
    return true;
  }
#endif"""
assert old_can in s
s = s.replace(old_can, new_can, 1)

# 5. SPD_FAST_REBUILD: fast app_shift_r with memmove + constant-delta pO/pP
old_app = """  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c); }"""
new_app = """  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) {
#if SPD_FAST_REBUILD
    if (sym_ratio <= 0.35 || SPD_LAZY_REV) {
      int lx = b - a + 1, ly = c - b;
      static int tb[MAXN]; static i64 tO[MAXN], tP[MAXN];
      i64 oX = pO[b] - pO[a - 1], pX = pP[b] - pP[a - 1];
      i64 oY = pO[c] - pO[b], pY = pP[c] - pP[b];
      if (lx <= ly) {
        memcpy(tb, pi + a, sizeof(int) * lx);
        memcpy(tO, pO + a, sizeof(i64) * lx);
        memcpy(tP, pP + a, sizeof(i64) * lx);
        memmove(pi + a, pi + b + 1, sizeof(int) * ly);
        memcpy(pi + a + ly, tb, sizeof(int) * lx);
        for (int k = 0; k < ly; ++k) { pO[a + k] = pO[b + 1 + k] - oX; pP[a + k] = pP[b + 1 + k] - pX; }
        for (int k = 0; k < lx; ++k) { pO[a + ly + k] = tO[k] + oY; pP[a + ly + k] = tP[k] + pY; }
      } else {
        memcpy(tb, pi + b + 1, sizeof(int) * ly);
        memcpy(tO, pO + b + 1, sizeof(i64) * ly);
        memcpy(tP, pP + b + 1, sizeof(i64) * ly);
        memmove(pi + a + ly, pi + a, sizeof(int) * lx);
        memcpy(pi + a, tb, sizeof(int) * ly);
        for (int k = lx - 1; k >= 0; --k) { pO[a + ly + k] = pO[a + k] + oY; pP[a + ly + k] = pP[a + k] + pY; }
        for (int k = 0; k < ly; ++k) { pO[a + k] = tO[k] - oX; pP[a + k] = tP[k] - pX; }
      }
      for (int k = a; k <= c; ++k) pos[pi[k]] = k;
      G += dg; E += de; cost += dc; rev_dirty = true;
      return;
    }
#endif
    rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c);
  }"""
assert old_app in s
s = s.replace(old_app, new_app, 1)

# 6. Wire SPD_EW16 into run_sa
ew_setup = r"""
#if SPD_EW16
  bool use_ew = !pc && N >= 8;
  if (use_ew) build_ew16(iq > 0.0 ? iq : g_alpha(st.G));
  double ew_slack = 0.0;
  auto upd_ew_slack = [&]() {
    if (!use_ew) return;
    double cur_a = iq > 0.0 ? iq : 0.0;
    if (cur_a > 0.0 && fabs(cur_a - ew_alpha) > 0.02 * ew_alpha) build_ew16(cur_a);
    ew_slack = ew_eps + 3.0 * fabs(cur_a - ew_alpha) * ew_maxS;
  };
  upd_ew_slack();
#endif
"""
s = s.replace("  slg();\n", "  slg();\n" + ew_setup, 1)

s = s.replace(
    "    else { slg(); cf = ep(st.G, st.E, st.cost); }",
    "    else { slg(); cf = ep(st.G, st.E, st.cost);\n#if SPD_EW16\n      upd_ew_slack();\n#endif\n    }",
    1
)

# Check note: ev_rev uses rev_int! When SPD_LAZY_REV=1, rev_dirty may be true, which rev_int already handles safely!
# Add ew16 prefilter to ev_rev as well when SPD_EW16=1 and only small check? No, rev checks all internal edges, skip ew16 for rev.

old_tsh = """  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };"""
new_tsh = """  auto tsh = [&](int a, int b, int c, bool nodag1 = false) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z);
    i64 dc = (st.pO[z] - st.pO[y]) * (st.pP[y] - st.pP[x - 1]) - (st.pO[y] - st.pO[x - 1]) * (st.pP[z] - st.pP[y]);
#if SPD_EW16
    if (use_ew) {
      int p1 = pi[x - 1], p2 = pi[x], p3 = pi[y], p4 = pi[y + 1], p5 = pi[z], p6 = pi[z + 1];
      int idw = (int)ew16[p1][p4] + ew16[p5][p2] + ew16[p3][p6] - ew16[p1][p2] - ew16[p3][p4] - ew16[p5][p6];
      i64 nc = st.cost + dc;
      double pd = (nc > B ? pen * (nc - B) * invB : 0.0) - (st.cost > B ? pen * (st.cost - B) * invB : 0.0);
      double dub = idw * ew_inv_sc + ew_slack - dc * invB - pd;
      if (dub < -12.0 * T) return;
    }
#endif
    i64 dg, de; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc)) {
#if SPD_FAST_CAN
      bool okc = nodag1 ? st.can_shift_1_nodag(a, c) : st.can_shift_r(x, y, z);
#else
      bool okc = st.can_shift_r(x, y, z);
#endif
      if (okc) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
    }
  };"""
assert old_tsh in s
s = s.replace(old_tsh, new_tsh, 1)

# SPD_LAZY_DRG: skip drg() in single-node move when picking from candidate list!
old_m1 = """    if (m < c1) {
      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);
      if (lo >= hi) continue;
      if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < lo || c > hi) c = rng.rr(lo, hi);
      } else { int d = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(lo, a - d), min(hi, a + d)); }
      tsh(a, a, c);"""
new_m1 = """    if (m < c1) {
#if SPD_LAZY_DRG
      int a = pu(), u = pi[a], c;
      if (L[u] >= R[u]) continue;
      if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < L[u] || c > R[u]) c = rng.rr(L[u], R[u]);
      } else { int d = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(L[u], a - d), min(R[u], a + d)); }
      tsh(a, a, c, false);
#else
      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);
      if (lo >= hi) continue;
      if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < lo || c > hi) c = rng.rr(lo, hi);
      } else { int d = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(lo, a - d), min(hi, a + d)); }
      tsh(a, a, c, true);
#endif"""
assert old_m1 in s
s = s.replace(old_m1, new_m1, 1)

# SPD_LAZY_DRG for swap1 too
old_sw1_head = """    } else if (m < c3) {
      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);
      if (lo >= hi) continue;
      int b = (!rng.ri(5) && a < hi) ? a + 1 : ((uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) ? (((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) ? pci(u) + 1 : pco(u) - 1) : rng.rr(lo, hi));
      if (b < lo || b > hi || b == a) continue;"""
new_sw1_head = """    } else if (m < c3) {
#if SPD_LAZY_DRG
      int a = pu(), u = pi[a], lo = L[u], hi = R[u];
#else
      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);
#endif
      if (lo >= hi) continue;
      int b = (!rng.ri(5) && a < hi) ? a + 1 : ((uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) ? (((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) ? pci(u) + 1 : pco(u) - 1) : rng.rr(lo, hi));
      if (b < lo || b > hi || b == a) continue;"""
assert old_sw1_head in s
s = s.replace(old_sw1_head, new_sw1_head, 1)

# Also ew16 prefilter in swap1
old_sw = """      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); }"""
new_sw = """      i64 dg, de, dc;
#if SPD_EW16 && SPD_FAST_SWAP
      if (use_ew) {
        int u_ = pi[a], v_ = pi[b];
        int idw = (int)ew16[pi[a - 1]][v_] - ew16[pi[a - 1]][u_] + ew16[u_][pi[b + 1]] - ew16[v_][pi[b + 1]];
        if (a + 1 == b) idw += (int)ew16[v_][u_] - ew16[u_][v_];
        else idw += (int)ew16[v_][pi[a + 1]] - ew16[u_][pi[a + 1]] + ew16[pi[b - 1]][u_] - ew16[pi[b - 1]][v_];
        dc = (O[v_] - O[u_]) * (st.pP[b - 1] - st.pP[a]) + (P[u_] - P[v_]) * (st.pO[b - 1] - st.pO[a]) + O[v_] * P[u_] - O[u_] * P[v_];
        i64 nc = st.cost + dc;
        double pd = (nc > B ? pen * (nc - B) * invB : 0.0) - (st.cost > B ? pen * (st.cost - B) * invB : 0.0);
        double dub = idw * ew_inv_sc + ew_slack * 1.35 - dc * invB - pd;
        if (dub < -12.0 * T) continue;
      }
#endif
      ev_swap1(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); }"""
assert old_sw in s
s = s.replace(old_sw, new_sw, 1)

# Show iteration count env var
s = s.replace(
    "  for (u64 i = 0; ; ++i) {",
    "  u64 it_cnt_ = 0;\n  for (u64 i = 0; ; ++i, ++it_cnt_) {",
    1
)
s = s.replace(
    "  if (pc) { if (st.cost > bc) st.init(ba); }",
    "  if (!pc && dur > 1.0 && getenv(\"SHOW_ITERS\")) fprintf(stderr, \"ITERS=%.2fM dur=%.3f\\n\", it_cnt_ / 1e6, elapsed_sec() - ts);\n  if (pc) { if (st.cost > bc) st.init(ba); }",
    1
)

(D / 'v15_speed.cpp').write_text(s)
print('Wrote v15_speed.cpp:', len(s), 'bytes')
