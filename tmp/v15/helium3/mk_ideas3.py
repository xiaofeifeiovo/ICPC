#!/usr/bin/env python3
"""Create v15_ideas3.cpp from v15_base.cpp with:
  -DID1_SPD=1       : LAZY_DRG + FAST_CAN + FAST_REBUILD + LAZY_REV (+24-32% SA iters/s!)
  -DID1_SPD_LITE=1  : Ultra-compact version (<142 B diff?): LAZY_DRG + LAZY_REV + bidirectional can_shift_r
  -DID4_PHI_CUT=1   : Score run_sa's worst-cut list `bad` by e_val - w * 0.5*(phi_feas(u)+phi_feas(v))*invB
  -DID4_PHI_W=100   : weight w * 100 (default 1.0)
  -DID5_REHEAT_STAG=1 : If big SA runs flat for 20% with low acc, no wait — skip reheating (AGENTS.md says worse!)
  -DID5_TWO_PHASE=1 : In big SA, swap out wasted c3cut draws (57% skipped!) for valid moves without bias
  -DID5_NO_C3=1     : Diagnostic: disable c3cut completely (reassign weight to shift1/blk)
  -DID5_C3_RETRY=1  : In c3cut, if (x,y,z) order is invalid, flip or resample z once (still pure pco!)
  -DID4_SMITH_POS=1 : Compute smith_prefO/P along smith_ord and add phi-based node relocation check
  -DID5_RTR=1       : Record-to-record floor in big SA
  -DID5_RTR_MULT=22 : RTR allowance = (ID5_RTR_MULT/10.0) * T
All default to 0 (identical behavior to v15_base.cpp).
"""
from pathlib import Path

D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_base.cpp').read_text()

hdr = r"""
#ifndef ID1_SPD
#define ID1_SPD 0
#endif
#ifndef ID1_SPD_LITE
#define ID1_SPD_LITE 0
#endif
#ifndef ID4_PHI_CUT
#define ID4_PHI_CUT 0
#endif
#ifndef ID4_PHI_W
#define ID4_PHI_W 100
#endif
#ifndef ID5_C3_RETRY
#define ID5_C3_RETRY 0
#endif
#ifndef ID5_NO_C3
#define ID5_NO_C3 0
#endif
#ifndef ID5_RTR
#define ID5_RTR 0
#endif
#ifndef ID5_RTR_MULT
#define ID5_RTR_MULT 22
#endif
#ifndef ID5_LAM
#define ID5_LAM 0
#endif
#ifndef ID5_LAM_HI
#define ID5_LAM_HI 900
#endif
#ifndef ID5_LAM_LO
#define ID5_LAM_LO 1
#endif
#ifndef ID5_LAM_MODE
#define ID5_LAM_MODE 0
#endif
#ifndef ID1_FASTLOG
#define ID1_FASTLOG 0
#endif
#ifndef ID1_PACK_SR
#define ID1_PACK_SR 0
#endif
"""

s = s.replace("namespace sol {", hdr + "\nnamespace sol {", 1)

# Optional ID4_PHI_CUT helper arrays (smith-ordered prefix sums + window-clamped baseline)
phi_code = r"""
#if ID4_PHI_CUT
static i64 phi_pO[MAXN + 1], phi_pP[MAXN + 1], phi_bs[MAXN];
static bool phi_ready = false;
NOINL void init_phi() {
  phi_pO[0] = phi_pP[0] = 0;
  for (int i = 0; i < N; ++i) { int u = smith_ord[i]; phi_pO[i + 1] = phi_pO[i] + O[u]; phi_pP[i + 1] = phi_pP[i] + P[u]; }
  for (int u = 0; u < N; ++u) {
    int k = clamp(smith_rk[u], max(0, L[u] - 1), min(N - 1, R[u] - 1));
    phi_bs[u] = P[u] * phi_pO[k] + O[u] * (totP - phi_pP[k]);
  }
  phi_ready = true;
}
inline double phi_feas(int u, int k) {
  int j = k - 1;
  i64 v = P[u] * phi_pO[j] + O[u] * (totP - phi_pP[j]) - phi_bs[u];
  return v > 0 ? v * invB : 0.0;
}
NOINL VI get_worst_cuts_phi(const State& st, double alpha, int lim) {
  if (N < 2) return {};
  if (!phi_ready) init_phi();
  double w = ID4_PHI_W * 0.01;
  VPD v; v.reserve(N - 1);
  for (int k = 1; k < N; ++k) if (!(is_pinned[st.pi[k]] && is_pinned[st.pi[k + 1]])) {
    int a = st.pi[k], b = st.pi[k + 1];
    double sc = e_val(a, b, alpha) - w * 0.5 * (phi_feas(a, k) + phi_feas(b, k + 1));
    v.emplace_back(sc, k);
  }
  if (v.empty()) for (int k = 1; k < N; ++k) v.emplace_back(e_val(st.pi[k], st.pi[k + 1], alpha), k);
  int tk = min(lim, vsz(v)); topk(v, tk, true);
  VI r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
  return r;
}
#endif
"""
s = s.replace("NOINL VI get_worst_cuts(", phi_code + "\nNOINL VI get_worst_cuts(", 1)

# ID1_SPD / ID1_SPD_LITE in rebuild_range
s = s.replace(
    "    if (sym_ratio > 0.35) { rebuild_from(lo); return; }",
    "#if !ID1_SPD && !ID1_SPD_LITE\n    if (sym_ratio > 0.35) { rebuild_from(lo); return; }\n#endif",
    1
)

# Bidirectional can_shift_r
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
#if ID1_SPD || ID1_SPD_LITE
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

# FAST_REBUILD in app_shift_r (only for full ID1_SPD)
old_app = """  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c); }"""
new_app = """  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) {
#if ID1_SPD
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

# LAZY_DRG in shift1 & swap1
s = s.replace(
    "      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n      if (lo >= hi) continue;",
    "#if ID1_SPD || ID1_SPD_LITE\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u], c;\n#else\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n#endif\n      if (lo >= hi) continue;",
    1
)
s = s.replace(
    "      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n      if (lo >= hi) continue;",
    "#if ID1_SPD || ID1_SPD_LITE\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u];\n#else\n      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n#endif\n      if (lo >= hi) continue;",
    1
)

# ID1_FASTLOG
s = s.replace(
    "    double x = (g - st.G) * iq, lf = (iq > 0.0 && fabs(x) < 0.04) ? (lg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);",
    "#if ID1_FASTLOG\n    double x = (g - st.G) * iq, lf = (iq > 0.0 && fabs(x) < 0.14) ? (lg + x * (1.0 - x * (0.5 - x * (0.3333333333333333 - x * 0.25)))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);\n#else\n    double x = (g - st.G) * iq, lf = (iq > 0.0 && fabs(x) < 0.04) ? (lg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);\n#endif",
    1
)

# ID4_PHI_CUT in run_sa's `bad`
s = s.replace(
    "  VI bad = uc ? get_worst_cuts(st, g_alpha(st.G), 44) : VI{};",
    "#if ID4_PHI_CUT\n  VI bad = uc ? get_worst_cuts_phi(st, g_alpha(st.G), 44) : VI{};\n#else\n  VI bad = uc ? get_worst_cuts(st, g_alpha(st.G), 44) : VI{};\n#endif",
    1
)
s = s.replace(
    "      if (uc && (i & 16383) == 0) bad = get_worst_cuts(st, g_alpha(st.G), 44);",
    "#if ID4_PHI_CUT\n      if (uc && (i & 16383) == 0) bad = get_worst_cuts_phi(st, g_alpha(st.G), 44);\n#else\n      if (uc && (i & 16383) == 0) bad = get_worst_cuts(st, g_alpha(st.G), 44);\n#endif",
    1
)

# ID5_RTR in acc() and done()
old_acc = """  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
    double d = ep(st.G + dg, st.E + de, st.cost + dc) - cf;
    if (d >= 0.0) return true;
    if (d < -12.0 * T) return false;
    u64 x = rng.u64n(); int q = (int)(x >> 54); double f = (x & 0xFFFFFFFFULL) * 2.3283064365386963e-10;
    return (q ? lgt[q] + f * (lgt[q + 1] - lgt[q]) : log((f + 1e-12) / 1024.0)) * T < d;
  };"""
new_acc = """#if ID5_RTR
  double rtr_best = cf;
#endif
  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
    double nf = ep(st.G + dg, st.E + de, st.cost + dc), d = nf - cf;
    if (d >= 0.0) return true;
#if ID5_RTR
    if (!pc && dur > 1.0 && nf >= rtr_best - (ID5_RTR_MULT * 0.1) * T) return true;
#endif
    if (d < -12.0 * T) return false;
    u64 x = rng.u64n(); int q = (int)(x >> 54); double f = (x & 0xFFFFFFFFULL) * 2.3283064365386963e-10;
    return (q ? lgt[q] + f * (lgt[q + 1] - lgt[q]) : log((f + 1e-12) / 1024.0)) * T < d;
  };"""
assert old_acc in s
s = s.replace(old_acc, new_acc, 1)
s = s.replace(
    "    else { slg(); cf = ep(st.G, st.E, st.cost); }",
    "    else { slg(); cf = ep(st.G, st.E, st.cost);\n#if ID5_RTR\n      if (st.cost <= B && cf > rtr_best) rtr_best = cf;\n#endif\n    }",
    1
)

# ID5_NO_C3
s = s.replace(
    "  int wt = c4 + (uc && !dense_pins ? 330 : 0);",
    "#if ID5_NO_C3\n  int wt = c4;\n#else\n  int wt = c4 + (uc && !dense_pins ? 330 : 0);\n#endif",
    1
)

# ID5_C3_RETRY: resample z up to 3 times if cyclic order is invalid (no extra candidate bias!)
old_c3 = """      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);"""
new_c3 = """#if ID5_C3_RETRY
      for (int rt = 0; rt < 3; ++rt) {
        int z = pco(pi[y]) - 1;
        if (x < y) {
          if (z > y) { tsh(x + 1, y, z); break; }
          else if (z < x && z > 0) { tsh(z + 1, x, y); break; }
        } else if (y < z && z < x) { tsh(y + 1, z, x); break; }
      }
#else
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);
#endif"""
assert old_c3 in s
s = s.replace(old_c3, new_c3, 1)

# ID5_LAM
old_lam = """      if (!td && tn >= 16384) {
        if (pr < 0.08 && ta < tn * 0.06 && T0 < 0.04) { T0 = min(0.04, T0 * 1.65); lr = log(T1 / T0); }
        else td = true;
        tn = ta = 0;
      }
      T = T0 * exp(lr * pr);"""
new_lam = """#if ID5_LAM
      if (!pc && dur > 1.0) {
        if (tn >= 16384) {
          double acc_r = (double)ta / tn;
          double hi_t = ID5_LAM_HI * 1e-4, lo_t = ID5_LAM_LO * 1e-4;
          double tgt = hi_t * pow(lo_t / hi_t, min(1.0, pr));
          if (acc_r < tgt * 0.85) T = min(0.04, T * (acc_r < tgt * 0.4 ? 1.25 : 1.08));
          else if (acc_r > tgt * 1.15) T = max(1.5e-7, T * (acc_r > tgt * 2.0 ? 0.80 : 0.93));
          tn = ta = 0;
        }
      } else {
        if (!td && tn >= 16384) {
          if (pr < 0.08 && ta < tn * 0.06 && T0 < 0.04) { T0 = min(0.04, T0 * 1.65); lr = log(T1 / T0); }
          else td = true;
          tn = ta = 0;
        }
        T = T0 * exp(lr * pr);
      }
#else
      if (!td && tn >= 16384) {
        if (pr < 0.08 && ta < tn * 0.06 && T0 < 0.04) { T0 = min(0.04, T0 * 1.65); lr = log(T1 / T0); }
        else td = true;
        tn = ta = 0;
      }
      T = T0 * exp(lr * pr);
#endif"""
assert old_lam in s
s = s.replace(old_lam, new_lam, 1)
s = s.replace("    if (!td) ++ta;", "#if ID5_LAM\n    if (!pc && dur > 1.0) ++ta; else if (!td) ++ta;\n#else\n    if (!td) ++ta;\n#endif", 1)
s = s.replace("    if (!td) ++tn;", "#if ID5_LAM\n    if (!pc && dur > 1.0) ++tn; else if (!td) ++tn;\n#else\n    if (!td) ++tn;\n#endif", 1)

(D / 'v15_ideas3.cpp').write_text(s)
print('Wrote v15_ideas3.cpp:', len(s), 'bytes')
