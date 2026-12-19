#!/usr/bin/env python3
"""Create v15_turbo.cpp from v15_base.cpp: maximum exact hot-path speed for run_sa().
Macro switches:
  -DTB_CORE=1  : LAZY_DRG + LAZY_REV + bidirectional can_shift_r + memmove/delta app_shift_r
                 + delta-form acc (zero pc/cf/pen overhead when feasible) + neg12T + 4-term Taylor log
                 + int32 dg/de + split RNG draws
  -DTB_WFLT=1  : float w_ev[501][501] (1.0 MB) replacing 1.5 MB S_mat+R_mat loads on rejected moves
                 (mathematically sound upper bound via ln(1+x) <= x; exact re-check on ~2-5% passing moves!)
  -DTB_POP=1   : interleaved struct Pair { i64 o, p; } pOP2[502] (halves L1 cache line accesses in dc)
All default to 0 (identical to v15_base.cpp).
"""
from pathlib import Path

D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_base.cpp').read_text()

hdr = r"""
#ifndef TB_CORE
#define TB_CORE 0
#endif
#ifndef TB_WFLT
#define TB_WFLT 0
#endif
#ifndef TB_POP
#define TB_POP 0
#endif
"""
s = s.replace("namespace sol {", hdr + "\nnamespace sol {", 1)

# Float edge matrix for TB_WFLT
wflt_decl = r"""
#if TB_WFLT
static float w_flt[MAXN + 1][MAXN + 1];
static double wf_alpha = 0.0, wf_eps = 0.0;
static i32 wf_maxS = 0;
NOINL void build_wflt(double al) {
  i32 mxs = 0; double mxw = 0.0;
  for (int i = 0; i < N; ++i) {
    w_flt[i][N] = w_flt[N][i] = 0.0f;
    for (int j = 0; j < N; ++j) {
      if (i == j) { w_flt[i][j] = 0.0f; continue; }
      double w = al * S_mat[i][j] - 2.0e-6 * R_mat[i][j];
      w_flt[i][j] = (float)w;
      if (S_mat[i][j] > mxs) mxs = S_mat[i][j];
      double aw = fabs(w); if (aw > mxw) mxw = aw;
    }
  }
  w_flt[N][N] = 0.0f;
  wf_alpha = al; wf_maxS = mxs; wf_eps = mxw * 2e-6 + 1e-12;
}
#endif
"""
s = s.replace("int16_t R_mat[MAXN + 1][MAXN + 1];", "int16_t R_mat[MAXN + 1][MAXN + 1];\n" + wflt_decl, 1)

# TB_CORE: LAZY_REV + bidirectional can_shift_r + fast app_shift_r
if True:
    s = s.replace(
        "    if (sym_ratio > 0.35) { rebuild_from(lo); return; }",
        "#if !TB_CORE\n    if (sym_ratio > 0.35) { rebuild_from(lo); return; }\n#endif",
        1
    )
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
#if TB_CORE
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
  }"""
    assert old_can in s
    s = s.replace(old_can, new_can, 1)

    old_app = """  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c); }"""
    new_app = """  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) {
#if TB_CORE
    int lx = b - a + 1, ly = c - b;
    static int tb[MAXN]; static i64 tO[MAXN], tP[MAXN];
    i64 oX = pO[b] - pO[a - 1], pX = pP[b] - pP[a - 1];
    i64 oY = pO[c] - pO[b], pY = pP[c] - pP[b];
    if (lx <= ly) {
      memcpy(tb, pi + a, sizeof(int) * lx);
      memcpy(tO, pO + a, sizeof(i64) * lx); memcpy(tP, pP + a, sizeof(i64) * lx);
      memmove(pi + a, pi + b + 1, sizeof(int) * ly); memcpy(pi + a + ly, tb, sizeof(int) * lx);
      for (int k = 0; k < ly; ++k) { pO[a + k] = pO[b + 1 + k] - oX; pP[a + k] = pP[b + 1 + k] - pX; }
      for (int k = 0; k < lx; ++k) { pO[a + ly + k] = tO[k] + oY; pP[a + ly + k] = tP[k] + pY; }
    } else {
      memcpy(tb, pi + b + 1, sizeof(int) * ly);
      memcpy(tO, pO + b + 1, sizeof(i64) * ly); memcpy(tP, pP + b + 1, sizeof(i64) * ly);
      memmove(pi + a + ly, pi + a, sizeof(int) * lx); memcpy(pi + a, tb, sizeof(int) * ly);
      for (int k = lx - 1; k >= 0; --k) { pO[a + ly + k] = pO[a + k] + oY; pP[a + ly + k] = pP[a + k] + pY; }
      for (int k = 0; k < ly; ++k) { pO[a + k] = tO[k] - oX; pP[a + k] = tP[k] - pX; }
    }
    for (int k = a; k <= c; ++k) pos[pi[k]] = k;
    G += dg; E += de; cost += dc; rev_dirty = true; return;
#else
    rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c);
#endif
  }"""
    assert old_app in s
    s = s.replace(old_app, new_app, 1)

# TB_CORE + TB_WFLT inside run_sa
old_cf_line = "  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0;"
new_cf_line = """  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0;
  double neg12T = -12.0 * T; i64 slackB = B - st.cost;
#if TB_WFLT
  bool use_wf = !pc && N >= 8;
  double wf_slack = 0.0;
  auto upd_wf = [&]() {
    if (!use_wf) return;
    double ca = iq > 0.0 ? iq : 0.0;
    if (ca > 0.0 && fabs(ca - wf_alpha) > 0.02 * wf_alpha) build_wflt(ca);
    wf_slack = wf_eps + 3.0 * fabs(ca - wf_alpha) * wf_maxS;
  };
  if (use_wf) { build_wflt(iq > 0.0 ? iq : g_alpha(st.G)); upd_wf(); }
#endif"""
assert old_cf_line in s
s = s.replace(old_cf_line, new_cf_line, 1)

s = s.replace(
    "      T = T0 * exp(lr * pr);",
    "      T = T0 * exp(lr * pr); neg12T = -12.0 * T;",
    1
)

# Delta-form acc & done
old_acc = """  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
    double d = ep(st.G + dg, st.E + de, st.cost + dc) - cf;
    if (d >= 0.0) return true;
    if (d < -12.0 * T) return false;
    u64 x = rng.u64n(); int q = (int)(x >> 54); double f = (x & 0xFFFFFFFFULL) * 2.3283064365386963e-10;
    return (q ? lgt[q] + f * (lgt[q + 1] - lgt[q]) : log((f + 1e-12) / 1024.0)) * T < d;
  };"""
new_acc = """  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
#if TB_CORE
    double d;
    if (!pc) {
      double x = dg * iq;
      double lf = (iq > 0.0 && fabs(x) < 0.14)
        ? (x * (1.0 - x * (0.5 - x * (0.3333333333333333 - x * 0.25))))
        : (Q_s + st.G + dg > 0 ? log((double)(Q_s + st.G + dg)) - lg : -30.0 - lg);
      d = lf - invB * dc - 2.0e-6 * de;
      if (dc > slackB || slackB < 0) {
        i64 nc = st.cost + dc;
        d -= (nc > B ? pen * (nc - B) * invB : 0.0) - (st.cost > B ? pen * (st.cost - B) * invB : 0.0);
      }
    } else d = -(double)dc;
#else
    double d = ep(st.G + dg, st.E + de, st.cost + dc) - cf;
#endif
    if (d >= 0.0) return true;
    if (d < neg12T) return false;
    u64 x = rng.u64n(); int q = (int)(x >> 54); double f = (x & 0xFFFFFFFFULL) * 2.3283064365386963e-10;
    return (q ? lgt[q] + f * (lgt[q + 1] - lgt[q]) : log((f + 1e-12) / 1024.0)) * T < d;
  };"""
assert old_acc in s
s = s.replace(old_acc, new_acc, 1)

s = s.replace(
    "    else { slg(); cf = ep(st.G, st.E, st.cost); }",
    "    else { slg(); slackB = B - st.cost;\n#if !TB_CORE\n      cf = ep(st.G, st.E, st.cost);\n#endif\n#if TB_WFLT\n      upd_wf();\n#endif\n    }",
    1
)

# TB_WFLT prefilter in tsh (inline int32 ev_shift_r when exact!)
old_tsh = """  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };"""
new_tsh = """  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z);
    i64 dc = (st.pO[z] - st.pO[y]) * (st.pP[y] - st.pP[x - 1]) - (st.pO[y] - st.pO[x - 1]) * (st.pP[z] - st.pP[y]);
#if TB_WFLT
    if (use_wf) {
      int p1 = pi[x - 1], p2 = pi[x], p3 = pi[y], p4 = pi[y + 1], p5 = pi[z], p6 = pi[z + 1];
      float fdw = w_flt[p1][p4] + w_flt[p5][p2] + w_flt[p3][p6] - w_flt[p1][p2] - w_flt[p3][p4] - w_flt[p5][p6];
      double dub = (double)fdw + wf_slack - invB * dc;
      if (dc > slackB || slackB < 0) {
        i64 nc = st.cost + dc;
        dub -= (nc > B ? pen * (nc - B) * invB : 0.0) - (st.cost > B ? pen * (st.cost - B) * invB : 0.0);
      }
      if (dub < neg12T) return;
    }
#endif
    i64 dg, de; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };"""
assert old_tsh in s
s = s.replace(old_tsh, new_tsh, 1)

# Wait: make sure cf is still updated if !pc && TB_CORE && pen changes (it doesn't read cf when TB_CORE, slackB already accurate!)
# LAZY_DRG in shift1 & swap1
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

# TB_CORE: split RNG draws slightly for shift1/local-blk (save 1-2 u64n calls per iter!)
old_lblk = """        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);"""
new_lblk = """#if TB_CORE
        u64 z_ = rng.u64n();
        int h = 2 + (int)((((u32)(z_ >> 48)) * (u64)(min(N, 4 << (z_ & 3)) - 1)) >> 16);
        int p = 1 + (int)((((u32)((z_ >> 20) & 0xFFFFU)) * (u64)(N - h + 1)) >> 16);
        int q = p + (int)((((u32)((z_ >> 4) & 0xFFFFU)) * (u64)(h - 1)) >> 16);
        tsh(p, q, p + h - 1);
#else
        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);
#endif"""
assert old_lblk in s
s = s.replace(old_lblk, new_lblk, 1)

# Show iters env var
s = s.replace("  for (u64 i = 0; ; ++i) {", "  u64 it_cnt_ = 0;\n  for (u64 i = 0; ; ++i, ++it_cnt_) {", 1)
s = s.replace(
    "  if (pc) { if (st.cost > bc) st.init(ba); }",
    "  if (!pc && dur > 1.0 && getenv(\"SHOW_ITERS\")) fprintf(stderr, \"ITERS=%.2fM dur=%.3f\\n\", it_cnt_ / 1e6, elapsed_sec() - ts);\n  if (pc) { if (st.cost > bc) st.init(ba); }",
    1
)

(D / 'v15_turbo.cpp').write_text(s)
print('Wrote v15_turbo.cpp:', len(s), 'bytes')
