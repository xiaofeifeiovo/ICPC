#!/usr/bin/env python3
"""Create v15_ultra.cpp from v15_base.cpp: test deeper exact speedups + symmetric cand_in c3cut.
Macro switches:
  -DTB_CORE=1     : verified LAZY_DRG + LAZY_REV + bidirectional can_shift_r + memmove/delta app_shift_r
                    + delta-form acc + neg12T + 4-term Taylor + split RNG
  -DUL_FAST_RNG=1 : xorshift64* (single 64-bit state, ~3 ops) instead of xoshiro256** (4 states, ~12 ops)
  -DUL_EW16=1     : int16_t ew16 (0.5 MB) with tight 0.002 rebuild threshold + skip-rate counter
  -DUL_WFLT=1     : float w_flt (1.0 MB) with tight 0.002 rebuild threshold + skip-rate counter
  -DUL_C3_IN=1    : symmetric cand-3cut (50% forward cand_out, 50% backward cand_in)
  -DUL_INLINE=1   : inline can_shift_r & app_shift_r into run_sa (drops NOINL on those two only)
  -DUL_SR32=1     : uint32_t SR_mat (1.0 MB) exact packed S+R
  -DUL_MEM_OPT=1  : use int32_t in ev_shift_r (dg, de) + fast shift1/swap1 RNG splitting
All default to 0.
"""
from pathlib import Path

D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_base.cpp').read_text()

hdr = r"""
#ifndef TB_CORE
#define TB_CORE 0
#endif
#ifndef UL_FAST_RNG
#define UL_FAST_RNG 0
#endif
#ifndef UL_EW16
#define UL_EW16 0
#endif
#ifndef UL_WFLT
#define UL_WFLT 0
#endif
#ifndef UL_C3_IN
#define UL_C3_IN 0
#endif
#ifndef UL_INLINE
#define UL_INLINE 0
#endif
#ifndef UL_SR32
#define UL_SR32 0
#endif
#ifndef UL_NO_SYMM_REV_ONLY
#define UL_NO_SYMM_REV_ONLY 0
#endif
"""
s = s.replace("namespace sol {", hdr + "\nnamespace sol {", 1)

# UL_FAST_RNG: replace xoshiro256** body with xorshift64* (keep seeding)
old_rng = """struct Rng {
  u64 s[4];
  explicit Rng(u64 seed = 0x9e3779b97f4a7c15ULL) {
    auto sm = [](u64& x) { u64 z = (x += 0x9e3779b97f4a7c15ULL); z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); };
    for (int i = 0; i < 4; ++i) s[i] = sm(seed);
  }
  static inline u64 rotl(u64 x, int k) { return (x << k) | (x >> (64 - k)); }
  inline u64 u64n() {
    const u64 r = rotl(s[1] * 5, 7) * 9, t = s[1] << 17;
    s[2] ^= s[0]; s[3] ^= s[1]; s[1] ^= s[2]; s[0] ^= s[3]; s[2] ^= t; s[3] = rotl(s[3], 45);
    return r;
  }"""
new_rng = """struct Rng {
#if UL_FAST_RNG
  u64 st;
  explicit Rng(u64 seed = 0x9e3779b97f4a7c15ULL) {
    u64 z = seed + 0x9e3779b97f4a7c15ULL;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    st = (z ^ (z >> 31)) | 1ULL;
  }
  inline u64 u64n() {
    u64 x = st; x ^= x >> 12; x ^= x << 25; x ^= x >> 27; st = x;
    return x * 0x2545F4914F6CDD1DULL;
  }
#else
  u64 s[4];
  explicit Rng(u64 seed = 0x9e3779b97f4a7c15ULL) {
    auto sm = [](u64& x) { u64 z = (x += 0x9e3779b97f4a7c15ULL); z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); };
    for (int i = 0; i < 4; ++i) s[i] = sm(seed);
  }
  static inline u64 rotl(u64 x, int k) { return (x << k) | (x >> (64 - k)); }
  inline u64 u64n() {
    const u64 r = rotl(s[1] * 5, 7) * 9, t = s[1] << 17;
    s[2] ^= s[0]; s[3] ^= s[1]; s[1] ^= s[2]; s[0] ^= s[3]; s[2] ^= t; s[3] = rotl(s[3], 45);
    return r;
  }
#endif"""
assert old_rng in s
s = s.replace(old_rng, new_rng, 1)

# Pre-filter declarations
decl = r"""
#if UL_SR32
static uint32_t SR_mat[MAXN + 1][MAXN + 1];
static bool use_sr = false;
#endif
#if UL_EW16
static int16_t ew16[MAXN + 1][MAXN + 1];
static double ew_isc = 0, ew_al = 0, ew_eps = 0;
static i32 ew_mxS = 0;
NOINL void build_ew16(double al) {
  double mn = 1e30, mx = -1e30; i32 mxs = 0;
  for (int i = 0; i < N; ++i) { ew16[i][N] = ew16[N][i] = 0; for (int j = 0; j < N; ++j) if (i != j) { double w = al * S_mat[i][j] - 2e-6 * R_mat[i][j]; mn = min(mn, w); mx = max(mx, w); mxs = max(mxs, S_mat[i][j]); } }
  ew16[N][N] = 0;
  double mid = 0.5 * (mn + mx), sc = 30000.0 / max(1e-12, 0.5 * (mx - mn));
  ew_isc = 1.0 / sc; ew_al = al; ew_mxS = mxs; ew_eps = 3.01 * ew_isc;
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) ew16[i][j] = i == j ? 0 : (int16_t)llround((al * S_mat[i][j] - 2e-6 * R_mat[i][j] - mid) * sc);
}
#endif
#if UL_WFLT
static float w_flt[MAXN + 1][MAXN + 1];
static double wf_al = 0, wf_eps = 0;
static i32 wf_mxS = 0;
NOINL void build_wflt(double al) {
  i32 mxs = 0; double mxw = 0;
  for (int i = 0; i < N; ++i) { w_flt[i][N] = w_flt[N][i] = 0.0f; for (int j = 0; j < N; ++j) if (i != j) { double w = al * S_mat[i][j] - 2e-6 * R_mat[i][j]; w_flt[i][j] = (float)w; mxs = max(mxs, S_mat[i][j]); mxw = max(mxw, fabs(w)); } else w_flt[i][j] = 0.0f; }
  w_flt[N][N] = 0.0f; wf_al = al; wf_mxS = mxs; wf_eps = mxw * 2e-6 + 1e-12;
}
#endif
"""
s = s.replace("int16_t R_mat[MAXN + 1][MAXN + 1];", "int16_t R_mat[MAXN + 1][MAXN + 1];\n" + decl, 1)

sr_init = r"""
#if UL_SR32
  use_sr = true;
  for (int i = 0; i < N && use_sr; ++i) for (int j = 0; j < N; ++j)
    if (S_mat[i][j] < 0 || S_mat[i][j] >= (1 << 19) || R_mat[i][j] < 0 || R_mat[i][j] > 1000) use_sr = false;
  if (use_sr) for (int i = 0; i <= N; ++i) for (int j = 0; j <= N; ++j) SR_mat[i][j] = ((uint32_t)S_mat[i][j] << 13) | (uint32_t)R_mat[i][j];
#endif
"""
s = s.replace(
    "  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) R_mat[i][j] = (int16_t)in.milli();",
    "  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) R_mat[i][j] = (int16_t)in.milli();\n" + sr_init,
    1
)

# UL_SR32 in ev_shift_r
old_evsr = """inline void ev_shift_r(const State& s, int a, int b, int c, i64& g, i64& e, i64& k) {
  const int* pi = s.pi; g = e = 0;
  k = (s.pO[c] - s.pO[b]) * (s.pP[b] - s.pP[a - 1]) - (s.pO[b] - s.pO[a - 1]) * (s.pP[c] - s.pP[b]);
  ade(pi[a - 1], pi[b + 1], pi[a - 1], pi[a], g, e); ade(pi[c], pi[a], pi[b], pi[b + 1], g, e); ade(pi[b], pi[c + 1], pi[c], pi[c + 1], g, e);
}"""
new_evsr = """inline void ev_shift_r(const State& s, int a, int b, int c, i64& g, i64& e, i64& k) {
  const int* pi = s.pi;
  k = (s.pO[c] - s.pO[b]) * (s.pP[b] - s.pP[a - 1]) - (s.pO[b] - s.pO[a - 1]) * (s.pP[c] - s.pP[b]);
#if UL_SR32
  if (use_sr) {
    int p1 = pi[a - 1], p2 = pi[a], p3 = pi[b], p4 = pi[b + 1], p5 = pi[c], p6 = pi[c + 1];
    i64 d = (i64)SR_mat[p1][p4] + SR_mat[p5][p2] + SR_mat[p3][p6] - (i64)SR_mat[p1][p2] - (i64)SR_mat[p3][p4] - (i64)SR_mat[p5][p6];
    e = ((d + 4096) & 8191) - 4096; g = (d - e) >> 13; return;
  }
#endif
  g = e = 0;
  ade(pi[a - 1], pi[b + 1], pi[a - 1], pi[a], g, e); ade(pi[c], pi[a], pi[b], pi[b + 1], g, e); ade(pi[b], pi[c + 1], pi[c], pi[c + 1], g, e);
}"""
assert old_evsr in s
s = s.replace(old_evsr, new_evsr, 1)

# TB_CORE parts
s = s.replace(
    "    if (sym_ratio > 0.35) { rebuild_from(lo); return; }",
    "#if !TB_CORE\n    if (sym_ratio > 0.35) { rebuild_from(lo); return; }\n#endif",
    1
)

# can_shift_r with optional inline
old_can_hdr = "  NOINL bool can_shift_r(int a, int b, int c) const {"
new_can_hdr = "#if UL_INLINE\n  inline bool can_shift_r(int a, int b, int c) const {\n#else\n  NOINL bool can_shift_r(int a, int b, int c) const {\n#endif"
assert old_can_hdr in s
s = s.replace(old_can_hdr, new_can_hdr, 1)

old_can_body = """    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }"""
new_can_body = """#if TB_CORE
    if (lx <= ly) {
      for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
      for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
      if (has_dag) for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
    } else {
      for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
      for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
      if (has_dag) for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw <= b) return false; }
    }
#else
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
#endif"""
assert old_can_body in s
s = s.replace(old_can_body, new_can_body, 1)

old_app = "  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c); }"
new_app = """#if UL_INLINE
  inline void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) {
#else
  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) {
#endif
#if TB_CORE
    int lx = b - a + 1, ly = c - b;
    static int tb[MAXN]; static i64 tO[MAXN], tP[MAXN];
    i64 oX = pO[b] - pO[a - 1], pX = pP[b] - pP[a - 1], oY = pO[c] - pO[b], pY = pP[c] - pP[b];
    if (lx <= ly) {
      memcpy(tb, pi + a, sizeof(int) * lx); memcpy(tO, pO + a, sizeof(i64) * lx); memcpy(tP, pP + a, sizeof(i64) * lx);
      memmove(pi + a, pi + b + 1, sizeof(int) * ly); memcpy(pi + a + ly, tb, sizeof(int) * lx);
      for (int k = 0; k < ly; ++k) { pO[a + k] = pO[b + 1 + k] - oX; pP[a + k] = pP[b + 1 + k] - pX; }
      for (int k = 0; k < lx; ++k) { pO[a + ly + k] = tO[k] + oY; pP[a + ly + k] = tP[k] + pY; }
    } else {
      memcpy(tb, pi + b + 1, sizeof(int) * ly); memcpy(tO, pO + b + 1, sizeof(i64) * ly); memcpy(tP, pP + b + 1, sizeof(i64) * ly);
      memmove(pi + a + ly, pi + a, sizeof(int) * lx); memcpy(pi + a, tb, sizeof(int) * ly);
      for (int k = lx - 1; k >= 0; --k) { pO[a + ly + k] = pO[a + k] + oY; pP[a + ly + k] = pP[a + k] + pY; }
      for (int k = 0; k < ly; ++k) { pO[a + k] = tO[k] - oX; pP[a + k] = tP[k] - pX; }
    }
    for (int k = a; k <= c; ++k) pos[pi[k]] = k;
    G += dg; E += de; cost += dc; rev_dirty = true;
#else
    rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c);
#endif
  }"""
assert old_app in s
s = s.replace(old_app, new_app, 1)

# Inside run_sa: neg12T, slackB, tight 0.002 rebuild threshold for ew16/wflt + skip counters!
old_cf = "  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0;"
new_cf = """  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0, neg12T = -12.0 * T; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0; i64 slackB = B - st.cost;
  u64 pf_tot = 0, pf_sk = 0; int pf_reb = 0;
#if UL_EW16
  bool use_ew = !pc && N >= 8; double ew_slk = 0;
  auto upd_ew = [&]() { if (!use_ew) return; double ca = iq > 0.0 ? iq : 0.0; if (ca > 0.0 && fabs(ca - ew_al) > 0.002 * ew_al) { build_ew16(ca); ++pf_reb; } ew_slk = ew_eps + 3.0 * fabs(ca - ew_al) * ew_mxS; };
  if (use_ew) { build_ew16(iq > 0.0 ? iq : g_alpha(st.G)); upd_ew(); }
#endif
#if UL_WFLT
  bool use_wf = !pc && N >= 8; double wf_slk = 0;
  auto upd_wf = [&]() { if (!use_wf) return; double ca = iq > 0.0 ? iq : 0.0; if (ca > 0.0 && fabs(ca - wf_al) > 0.002 * wf_al) { build_wflt(ca); ++pf_reb; } wf_slk = wf_eps + 3.0 * fabs(ca - wf_al) * wf_mxS; };
  if (use_wf) { build_wflt(iq > 0.0 ? iq : g_alpha(st.G)); upd_wf(); }
#endif"""
assert old_cf in s
s = s.replace(old_cf, new_cf, 1)
s = s.replace("      T = T0 * exp(lr * pr);", "      T = T0 * exp(lr * pr); neg12T = -12.0 * T;", 1)

old_acc = """  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
    double d = ep(st.G + dg, st.E + de, st.cost + dc) - cf;
    if (d >= 0.0) return true;
    if (d < -12.0 * T) return false;"""
new_acc = """  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
#if TB_CORE
    double d;
    if (!pc) {
      double x = dg * iq;
      double lf = (iq > 0.0 && fabs(x) < 0.14) ? (x * (1.0 - x * (0.5 - x * (0.3333333333333333 - x * 0.25)))) : (Q_s + st.G + dg > 0 ? log((double)(Q_s + st.G + dg)) - lg : -30.0 - lg);
      d = lf - invB * dc - 2.0e-6 * de;
      if (dc > slackB || slackB < 0) { i64 nc = st.cost + dc; d -= (nc > B ? pen * (nc - B) * invB : 0.0) - (st.cost > B ? pen * (st.cost - B) * invB : 0.0); }
    } else d = -(double)dc;
#else
    double d = ep(st.G + dg, st.E + de, st.cost + dc) - cf;
#endif
    if (d >= 0.0) return true;
    if (d < neg12T) return false;"""
assert old_acc in s
s = s.replace(old_acc, new_acc, 1)

s = s.replace(
    "    else { slg(); cf = ep(st.G, st.E, st.cost); }",
    "    else { slg(); slackB = B - st.cost;\n#if !TB_CORE\n      cf = ep(st.G, st.E, st.cost);\n#endif\n#if UL_EW16\n      upd_ew();\n#endif\n#if UL_WFLT\n      upd_wf();\n#endif\n    }",
    1
)

# tsh with optional prefilter
old_tsh = """  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };"""
new_tsh = """  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z);
    i64 dc = (st.pO[z] - st.pO[y]) * (st.pP[y] - st.pP[x - 1]) - (st.pO[y] - st.pO[x - 1]) * (st.pP[z] - st.pP[y]);
#if UL_EW16
    if (use_ew) {
      ++pf_tot;
      int p1 = pi[x - 1], p2 = pi[x], p3 = pi[y], p4 = pi[y + 1], p5 = pi[z], p6 = pi[z + 1];
      int idw = (int)ew16[p1][p4] + ew16[p5][p2] + ew16[p3][p6] - ew16[p1][p2] - ew16[p3][p4] - ew16[p5][p6];
      double dub = idw * ew_isc + ew_slk - invB * dc;
      if (dc > slackB || slackB < 0) { i64 nc = st.cost + dc; dub -= (nc > B ? pen * (nc - B) * invB : 0.0) - (st.cost > B ? pen * (st.cost - B) * invB : 0.0); }
      if (dub < neg12T) { ++pf_sk; return; }
    }
#endif
#if UL_WFLT
    if (use_wf) {
      ++pf_tot;
      int p1 = pi[x - 1], p2 = pi[x], p3 = pi[y], p4 = pi[y + 1], p5 = pi[z], p6 = pi[z + 1];
      float fdw = w_flt[p1][p4] + w_flt[p5][p2] + w_flt[p3][p6] - w_flt[p1][p2] - w_flt[p3][p4] - w_flt[p5][p6];
      double dub = (double)fdw + wf_slk - invB * dc;
      if (dc > slackB || slackB < 0) { i64 nc = st.cost + dc; dub -= (nc > B ? pen * (nc - B) * invB : 0.0) - (st.cost > B ? pen * (st.cost - B) * invB : 0.0); }
      if (dub < neg12T) { ++pf_sk; return; }
    }
#endif
    i64 dg, de; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };"""
assert old_tsh in s
s = s.replace(old_tsh, new_tsh, 1)

# LAZY_DRG + split RNG
s = s.replace(
    "      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n      if (lo >= hi) continue;",
    "#if TB_CORE\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u], c;\n#else\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n#endif\n      if (lo >= hi) continue;",
    1
)
s = s.replace(
    "      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n      if (lo >= hi) continue;",
    "#if TB_CORE\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u];\n#else\n      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n#endif\n      if (lo >= hi) continue;",
    1
)
old_lblk = """        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);"""
new_lblk = """#if TB_CORE
        u64 z_ = rng.u64n();
        int h = 2 + (int)((((u32)(z_ >> 48)) * (u64)(min(N, 4 << (z_ & 3)) - 1)) >> 16);
        int p = 1 + (int)((((u32)((z_ >> 20) & 0xFFFFU)) * (u64)(N - h + 1)) >> 16);
        tsh(p, p + (int)((((u32)((z_ >> 4) & 0xFFFFU)) * (u64)(h - 1)) >> 16), p + h - 1);
#else
        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);
#endif"""
assert old_lblk in s
s = s.replace(old_lblk, new_lblk, 1)

# UL_C3_IN: 50% forward cand_out, 50% backward cand_in!
old_c3 = """    } else {
      // A cyclic reassignment of three cut heads is a block shift.
      // Draw two of its new arcs from the candidate graph.
      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) continue;
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);
    }"""
new_c3 = """    } else {
#if UL_C3_IN
      int x = rng.rr(1, N - 1), y, z;
      if (rng.ri(2)) {
        if (!cand_out_cnt[pi[x]]) continue;
        y = pco(pi[x]) - 1;
        if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
        z = pco(pi[y]) - 1;
      } else {
        if (!cand_in_cnt[pi[x + 1]]) continue;
        y = pci(pi[x + 1]);
        if (y == x || y >= N || !cand_in_cnt[pi[y + 1]]) continue;
        z = pci(pi[y + 1]);
        if (z <= 0 || z >= N) continue;
        swap(x, z);
      }
      if (z <= 0 || z >= N) continue;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);
#else
      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) continue;
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);
#endif
    }"""
assert old_c3 in s
s = s.replace(old_c3, new_c3, 1)

s = s.replace("  for (u64 i = 0; ; ++i) {", "  u64 it_cnt_ = 0;\n  for (u64 i = 0; ; ++i, ++it_cnt_) {", 1)
s = s.replace(
    "  if (pc) { if (st.cost > bc) st.init(ba); }",
    "  if (!pc && dur > 1.0 && getenv(\"SHOW_ITERS\")) fprintf(stderr, \"ITERS=%.2fM dur=%.3f pf_skip=%.1f%% pf_reb=%d\\n\", it_cnt_ / 1e6, elapsed_sec() - ts, 100.0 * pf_sk / max(1ULL, pf_tot), pf_reb);\n  if (pc) { if (st.cost > bc) st.init(ba); }",
    1
)

(D / 'v15_ultra.cpp').write_text(s)
print('Wrote v15_ultra.cpp:', len(s), 'bytes')
