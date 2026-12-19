#!/usr/bin/env python3
"""Create v15_ideas2.cpp from v15_ideas.cpp adding:
  -DID5_LAM=1       : Modified-Lam adaptive feasible-acceptance-rate thermostat for big SA
                      (steers T continuously so accepted/iter tracks a smooth target curve)
  -DID5_TSALLIS=1   : Heavy-tailed Tsallis q-exponential acceptance in run_sa (q = ID5_TQ / 100.0)
  -DID5_RTR=1       : Periodic Record-to-Record / Demon threshold floor in late SA
  -DID2_C3_VALID=1  : Closed 3-cut that only accepts valid cyclic orders (no 58% wasted skips!)
  -DID5_REBUILD_BAD=1 : Refresh worst cuts using actual e_val - invB*pos_cost? (optional)
  -DID5_LAM_TGT_HI / LO : target feasible acceptance rate (in 1e-4 units)
  -DID1_SPD=1       : Enable verified spd_fast speedups (LAZY_DRG + FAST_CAN + FAST_REBUILD + LAZY_REV)
All default to 0 (identical behavior to v15_base.cpp).
"""
from pathlib import Path

D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_ideas.cpp').read_text()

hdr2 = r"""
#ifndef ID5_LAM
#define ID5_LAM 0
#endif
#ifndef ID5_LAM_HI
#define ID5_LAM_HI 800
#endif
#ifndef ID5_LAM_LO
#define ID5_LAM_LO 15
#endif
#ifndef ID5_LAM_MODE
#define ID5_LAM_MODE 0
#endif
#ifndef ID5_TSALLIS
#define ID5_TSALLIS 0
#endif
#ifndef ID5_TQ
#define ID5_TQ 130
#endif
#ifndef ID5_RTR
#define ID5_RTR 0
#endif
#ifndef ID2_C3_VALID
#define ID2_C3_VALID 0
#endif
#ifndef ID1_SPD
#define ID1_SPD 0
#endif
#ifndef ID1_FASTLOG
#define ID1_FASTLOG 0
#endif
#ifndef ID5_LAM_TMIN
#define ID5_LAM_TMIN 1
#endif
"""

s = s.replace("namespace sol {", hdr2 + "\nnamespace sol {", 1)

# ID1_SPD speedups (same verified ones from v15_speed.cpp!)
s = s.replace(
    "    if (sym_ratio > 0.35) { rebuild_from(lo); return; }",
    "#if !ID1_SPD\n    if (sym_ratio > 0.35) { rebuild_from(lo); return; }\n#endif",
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
#if ID1_SPD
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

# ID1_SPD lazy drg in shift1 and swap1
s = s.replace(
    "      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n      if (lo >= hi) continue;",
    "#if ID1_SPD\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u], c;\n#else\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n#endif\n      if (lo >= hi) continue;",
    1
)
s = s.replace(
    "      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n      if (lo >= hi) continue;",
    "#if ID1_SPD\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u];\n#else\n      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n#endif\n      if (lo >= hi) continue;",
    1
)

# ID1_FASTLOG: wider Taylor range for log(1+x)
if True:
    s = s.replace(
        "    double x = (g - st.G) * iq, lf = (iq > 0.0 && fabs(x) < 0.04) ? (lg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);",
        "#if ID1_FASTLOG\n    double x = (g - st.G) * iq, lf = (iq > 0.0 && fabs(x) < 0.14) ? (lg + x * (1.0 - x * (0.5 - x * (0.3333333333333333 - x * 0.25)))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);\n#else\n    double x = (g - st.G) * iq, lf = (iq > 0.0 && fabs(x) < 0.04) ? (lg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);\n#endif",
        1
    )

# ID5_TSALLIS / ID5_RTR in acc()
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
#if ID5_TSALLIS
    if (!pc && dur > 1.0) {
      constexpr double QM1 = (ID5_TQ - 100) / 100.0;
      double z = 1.0 + QM1 * d / max(1e-12, T); // note d < 0 -> z < 1; for QM1 > 0, prob = z^(1/QM1) wait Tsallis uses q<1 or (1 - (1-q)d/T)^(-1/(q-1))!
      // Standard Tsallis GSA for q > 1: p = (1 + (q-1)*(-d)/T)^(-1/(q-1))!
      double arg = 1.0 + QM1 * (-d) / max(1e-12, T);
      double prb = pow(arg, -1.0 / QM1);
      if (prb < 1e-5) return false;
      return rng.r01() < prb;
    }
#endif
#if ID5_RTR
    if (!pc && dur > 1.0 && nf >= rtr_best - 2.2 * T) return true;
#endif
    if (d < -12.0 * T) return false;
    u64 x = rng.u64n(); int q = (int)(x >> 54); double f = (x & 0xFFFFFFFFULL) * 2.3283064365386963e-10;
    return (q ? lgt[q] + f * (lgt[q + 1] - lgt[q]) : log((f + 1e-12) / 1024.0)) * T < d;
  };"""
assert old_acc in s
s = s.replace(old_acc, new_acc, 1)

# Update rtr_best in done()
s = s.replace(
    "    else { slg(); cf = ep(st.G, st.E, st.cost); }",
    "    else { slg(); cf = ep(st.G, st.E, st.cost);\n#if ID5_RTR\n      if (st.cost <= B && cf > rtr_best) rtr_best = cf;\n#endif\n    }",
    1
)

# ID5_LAM adaptive acceptance-rate controller in big run_sa!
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
          double tgt;
          if (ID5_LAM_MODE == 0) {
            // Geometric decay of target feasible acceptance rate from hi_t -> lo_t
            tgt = hi_t * pow(lo_t / hi_t, min(1.0, pr));
          } else {
            // Modified-Lam style: 0.44->0.015->lo_t (adapted to sparse feasible rate: high early, plateau mid, cool end)
            if (pr < 0.12) tgt = hi_t * (1.0 - 0.5 * (pr / 0.12));
            else if (pr < 0.78) tgt = hi_t * 0.5 * pow(lo_t * 3.0 / (hi_t * 0.5), (pr - 0.12) / 0.66);
            else tgt = lo_t * 3.0 * pow(1.0 / 3.0, (pr - 0.78) / 0.22);
          }
          // Smooth multiplicative update toward target acceptance rate
          if (acc_r < tgt * 0.85) T = min(0.04, T * (acc_r < tgt * 0.4 ? 1.25 : 1.08));
          else if (acc_r > tgt * 1.15) T = max(1.5e-7 * ID5_LAM_TMIN, T * (acc_r > tgt * 2.0 ? 0.80 : 0.93));
          tn = ta = 0;
          if (getenv("DBG_LAM")) fprintf(stderr, "pr=%.2f acc=%.4f tgt=%.4f T=%.6f\\n", pr, acc_r, tgt, T);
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

# Make sure td=false during ALL of big SA when ID5_LAM=1 so tn and ta keep counting!
s = s.replace(
    "    if (!td) ++ta;",
    "#if ID5_LAM\n    if (!pc && dur > 1.0) ++ta; else if (!td) ++ta;\n#else\n    if (!td) ++ta;\n#endif",
    1
)
s = s.replace(
    "    if (!td) ++tn;",
    "#if ID5_LAM\n    if (!pc && dur > 1.0) ++tn; else if (!td) ++tn;\n#else\n    if (!td) ++tn;\n#endif",
    1
)

# ID2_C3_VALID: scan cand_out[u_y] for valid cyclic z (preferring cand_in_m[pi[x+1]] hit!)
old_c3_fb = """      if (nh > 0) z = hits[rng.ri(nh)];
      else z = pco(u_y) - 1;
      if (z <= 0) continue;"""
new_c3_fb = """      if (nh > 0) z = hits[rng.ri(nh)];
#if ID2_C3_VALID
      else {
        int lim2 = min(cand_out_cnt[u_y], 12);
        for (int t = 0; t < 4; ++t) {
          int cz = pos[cand_out[u_y][rng.ri(lim2)]] - 1;
          if (cz > 0 && cz != x && cz != y && ((x < y && (cz > y || cz < x)) || (y < cz && cz < x))) { z = cz; break; }
        }
        if (z <= 0) {
          for (int ii = 0; ii < lim; ++ii) {
            int cz = pos[cand_out[u_y][ii]] - 1;
            if (cz > 0 && cz != x && cz != y && ((x < y && (cz > y || cz < x)) || (y < cz && cz < x))) { z = cz; break; }
          }
        }
      }
#else
      else z = pco(u_y) - 1;
#endif
      if (z <= 0) continue;"""
assert old_c3_fb in s
s = s.replace(old_c3_fb, new_c3_fb, 1)

(D / 'v15_ideas2.cpp').write_text(s)
print('Wrote v15_ideas2.cpp:', len(s), 'bytes')
