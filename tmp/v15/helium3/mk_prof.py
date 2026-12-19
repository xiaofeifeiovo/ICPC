#!/usr/bin/env python3
"""Create v15_prof.cpp from v15_base.cpp to profile big run_sa() hot paths."""
from pathlib import Path

D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_base.cpp').read_text()

# Inject profiler globals right before run_sa
prof_hdr = r"""
struct SaProf {
  bool active = false;
  u64 iters = 0, acc_pass = 0, can_fail = 0, win_skip = 0, empty_skip = 0, accepted = 0;
  u64 m_prop[5] = {}, m_acc[5] = {}, m_win[5] = {}, m_canf[5] = {}, m_emp[5] = {};
  u64 rebuild_elems = 0, rebuild_calls = 0;
  u64 can_deg_checks = 0, can_win_checks = 0, drg_deg = 0;
  u64 log_calls = 0, rng_draws = 0, imp_best = 0;
  u64 c3_hit_order[4] = {}; // 0=skip, 1=x<y<z, 2=z<x<y, 3=y<z<x
  double t_dur = 0, t_acc = 0, t_can = 0, t_reb = 0, t_ev = 0;
  double t0_s = 0, t1_s = 0, bt_s = 0, pen_end = 0;
  double acc_early = 0, acc_late = 0;
  u64 n_early = 0, n_late = 0;
  u64 imp_hist[10] = {};
  void dump(const char* tag) {
    fprintf(stderr, "[PROF %s] dur=%.3f iters=%llu (%.2fM/s) acc_pass=%llu can_fail=%llu (%.1f%% of acc) accepted=%llu (%.2f%%) win_skip=%llu emp_skip=%llu imp_best=%llu\n",
            tag, t_dur, (unsigned long long)iters, iters / max(1e-6, t_dur) / 1e6,
            (unsigned long long)acc_pass, (unsigned long long)can_fail,
            100.0 * can_fail / max(1ULL, acc_pass),
            (unsigned long long)accepted, 100.0 * accepted / max(1ULL, iters),
            (unsigned long long)win_skip, (unsigned long long)empty_skip,
            (unsigned long long)imp_best);
    static const char* mn[5] = {"shift1", "blk", "swap1", "rev", "c3cut"};
    for (int k = 0; k < 5; ++k) {
      fprintf(stderr, "  %-6s prop=%8llu (%.1f%%) emp=%7llu win=%7llu canf=%6llu acc=%7llu (%.2f%%)\n",
              mn[k], (unsigned long long)m_prop[k], 100.0 * m_prop[k] / max(1ULL, iters),
              (unsigned long long)m_emp[k], (unsigned long long)m_win[k],
              (unsigned long long)m_canf[k], (unsigned long long)m_acc[k],
              100.0 * m_acc[k] / max(1ULL, m_prop[k]));
    }
    fprintf(stderr, "  reb_calls=%llu reb_elems=%llu (avg=%.1f) can_win=%llu can_deg=%llu drg_deg=%llu log_calls=%llu\n",
            (unsigned long long)rebuild_calls, (unsigned long long)rebuild_elems,
            (double)rebuild_elems / max(1ULL, rebuild_calls),
            (unsigned long long)can_win_checks, (unsigned long long)can_deg_checks,
            (unsigned long long)drg_deg, (unsigned long long)log_calls);
    fprintf(stderr, "  c3_order: skip=%llu xyz=%llu zxy=%llu yzx=%llu | T0=%.5f T1=%.6f bt=%.5f pen_end=%.2f\n",
            (unsigned long long)c3_hit_order[0], (unsigned long long)c3_hit_order[1],
            (unsigned long long)c3_hit_order[2], (unsigned long long)c3_hit_order[3],
            t0_s, t1_s, bt_s, pen_end);
    fprintf(stderr, "  imp_hist(10%%): ");
    for (int k = 0; k < 10; ++k) fprintf(stderr, "%llu ", (unsigned long long)imp_hist[k]);
    fprintf(stderr, "\n");
    fprintf(stderr, "  acc_rate early(0-20%%)=%.2f%% late(80-100%%)=%.2f%%\n",
            100.0 * acc_early / max(1ULL, n_early), 100.0 * acc_late / max(1ULL, n_late));
  }
} GPROF;
static int GCUR_M = 0;
static double GCUR_PR = 0;
"""

s = s.replace("NOINL void run_sa(", prof_hdr + "\nNOINL void run_sa(", 1)

# Instrument can_shift_r
old_csr = """  NOINL bool can_shift_r(int a, int b, int c) const {
    if (no_constraints) return true;
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
    return true;
  }"""
new_csr = """  NOINL bool can_shift_r(int a, int b, int c) const {
    if (no_constraints) return true;
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) { if (GPROF.active) ++GPROF.can_win_checks; if (k + ly > R[pi[k]]) return false; }
    for (int k = b + 1; k <= c; ++k) { if (GPROF.active) ++GPROF.can_win_checks; if (k - lx < L[pi[k]]) return false; }
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { if (GPROF.active) ++GPROF.can_deg_checks; int pw = pos[w]; if (pw > b && pw <= c) return false; }
    return true;
  }"""
assert old_csr in s, "csr missing"
s = s.replace(old_csr, new_csr, 1)

# Need forward decl of GPROF before State! Better put GPROF right after State? No, before State.
s = s.replace(prof_hdr, "", 1)
s = s.replace("struct State {", prof_hdr + "\nstruct State {", 1)

# Instrument rebuild_range
old_rr = """  NOINL void rebuild_range(int lo, int hi) {
    if (sym_ratio > 0.35) { rebuild_from(lo); return; }
    for (int k = max(1, lo), e = min(N, hi); k <= e; ++k) { int a = pi[k]; pos[a] = k; pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a]; }
    rev_dirty = true;
  }"""
new_rr = """  NOINL void rebuild_range(int lo, int hi) {
    if (GPROF.active) { ++GPROF.rebuild_calls; GPROF.rebuild_elems += (sym_ratio > 0.35 ? (N - max(1, lo) + 1) : (min(N, hi) - max(1, lo) + 1)); }
    if (sym_ratio > 0.35) { rebuild_from(lo); return; }
    for (int k = max(1, lo), e = min(N, hi); k <= e; ++k) { int a = pi[k]; pos[a] = k; pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a]; }
    rev_dirty = true;
  }"""
assert old_rr in s
s = s.replace(old_rr, new_rr, 1)

# Activate profiler only for big SA (dur > 1.0 && !pc)
s = s.replace(
    "  double ts = elapsed_sec(), dur = tcap - ts; if (dur <= 0.002 || N <= 2) return;",
    "  double ts = elapsed_sec(), dur = tcap - ts; if (dur <= 0.002 || N <= 2) return;\n  bool prof_this = (!pc && dur > 1.0); if (prof_this) { GPROF = SaProf{}; GPROF.active = true; }",
    1
)
s = s.replace(
    "  auto ep = [&](i64 g, i64 e, i64 c) -> double {\n    if (pc) return -(double)c;\n    double x = (g - st.G) * iq, lf = (iq > 0.0 && fabs(x) < 0.04) ? (lg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);",
    "  auto ep = [&](i64 g, i64 e, i64 c) -> double {\n    if (pc) return -(double)c;\n    double x = (g - st.G) * iq; bool tl_ok = (iq > 0.0 && fabs(x) < 0.04); if (prof_this && !tl_ok) ++GPROF.log_calls;\n    double lf = tl_ok ? (lg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);",
    1
)
s = s.replace(
    "    try_st(st);",
    "    long double pb_ = best_pts; try_st(st); if (prof_this) { ++GPROF.accepted; ++GPROF.m_acc[GCUR_M]; if (GCUR_PR < 0.2) ++GPROF.acc_early; else if (GCUR_PR > 0.8) ++GPROF.acc_late; if (best_pts > pb_ + 1e-12L) { ++GPROF.imp_best; int b = min(9, max(0, (int)(GCUR_PR * 10))); ++GPROF.imp_hist[b]; } }",
    1
)
s = s.replace(
    """  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };""",
    """  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) { if (prof_this) { ++GPROF.win_skip; ++GPROF.m_win[GCUR_M]; } return; }
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc)) { if (prof_this) ++GPROF.acc_pass; if (st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); } else if (prof_this) { ++GPROF.can_fail; ++GPROF.m_canf[GCUR_M]; } }
  };""",
    1
)
s = s.replace(
    """  auto drg = [&](int u, int& lo, int& hi) {
    lo = L[u]; hi = R[u];
    if (has_dag) { for (int w : tin[u]) lo = max(lo, pos[w] + 1); for (int w : tout[u]) hi = min(hi, pos[w] - 1); }
  };""",
    """  auto drg = [&](int u, int& lo, int& hi) {
    lo = L[u]; hi = R[u];
    if (has_dag) { if (prof_this) GPROF.drg_deg += tin[u].size() + tout[u].size(); for (int w : tin[u]) lo = max(lo, pos[w] + 1); for (int w : tout[u]) hi = min(hi, pos[w] - 1); }
  };""",
    1
)
s = s.replace(
    "    if (m < c1) {\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n      if (lo >= hi) continue;",
    "    if (prof_this) { ++GPROF.iters; if (GCUR_PR < 0.2) ++GPROF.n_early; else if (GCUR_PR > 0.8) ++GPROF.n_late; }\n    if (m < c1) {\n      GCUR_M = 0; if (prof_this) ++GPROF.m_prop[0];\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n      if (lo >= hi) { if (prof_this) { ++GPROF.empty_skip; ++GPROF.m_emp[0]; } continue; }",
    1
)
s = s.replace("      double pr = (nw - ts) / dur;", "      double pr = (nw - ts) / dur; GCUR_PR = pr;", 1)
s = s.replace(
    "    } else if (m < c2) {\n      int a, b, c = -1, r = rng.ri(100), s = vsz(bad);",
    "    } else if (m < c2) {\n      GCUR_M = 1; if (prof_this) ++GPROF.m_prop[1];\n      int a, b, c = -1, r = rng.ri(100), s = vsz(bad);",
    1
)
s = s.replace(
    "        if (p > k + 1) { a = k + 1; b = p - 1; }\n        else if (p < k) { int q = s >= 2 && !rng.ri(2) ? bad[rng.ri(s)] : rng.rr(p, k - 1); a = p; b = (q >= p && q < k) ? q : rng.rr(p, k - 1); c = k; }\n        else continue;",
    "        if (p > k + 1) { a = k + 1; b = p - 1; }\n        else if (p < k) { int q = s >= 2 && !rng.ri(2) ? bad[rng.ri(s)] : rng.rr(p, k - 1); a = p; b = (q >= p && q < k) ? q : rng.rr(p, k - 1); c = k; }\n        else { if (prof_this) { ++GPROF.empty_skip; ++GPROF.m_emp[1]; } continue; }",
    1
)
s = s.replace(
    "    } else if (m < c3) {\n      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n      if (lo >= hi) continue;",
    "    } else if (m < c3) {\n      GCUR_M = 2; if (prof_this) ++GPROF.m_prop[2];\n      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n      if (lo >= hi) { if (prof_this) { ++GPROF.empty_skip; ++GPROF.m_emp[2]; } continue; }",
    1
)
s = s.replace(
    "      if (acc(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); }",
    "      if (acc(dg, de, dc)) { if (prof_this) ++GPROF.acc_pass; if (st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); } else if (prof_this) { ++GPROF.can_fail; ++GPROF.m_canf[2]; } }",
    1
)
s = s.replace(
    "    } else if (m < c4) {\n      int a = pu(); if (a >= N) continue;",
    "    } else if (m < c4) {\n      GCUR_M = 3; if (prof_this) ++GPROF.m_prop[3];\n      int a = pu(); if (a >= N) { if (prof_this) { ++GPROF.empty_skip; ++GPROF.m_emp[3]; } continue; }",
    1
)
s = s.replace(
    "      if (acc(dg, de, dc) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); done(); }",
    "      if (acc(dg, de, dc)) { if (prof_this) ++GPROF.acc_pass; if (st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); done(); } else if (prof_this) { ++GPROF.can_fail; ++GPROF.m_canf[3]; } }",
    1
)
s = s.replace(
    """    } else {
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
    }""",
    """    } else {
      GCUR_M = 4; if (prof_this) ++GPROF.m_prop[4];
      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) { if (prof_this) { ++GPROF.empty_skip; ++GPROF.m_emp[4]; ++GPROF.c3_hit_order[0]; } continue; }
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) { if (prof_this) { ++GPROF.empty_skip; ++GPROF.m_emp[4]; ++GPROF.c3_hit_order[0]; } continue; }
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) { if (prof_this) ++GPROF.c3_hit_order[1]; tsh(x + 1, y, z); }
        else if (z < x) { if (prof_this) ++GPROF.c3_hit_order[2]; tsh(z + 1, x, y); }
        else if (prof_this) { ++GPROF.empty_skip; ++GPROF.m_emp[4]; ++GPROF.c3_hit_order[0]; }
      } else if (y < z && z < x) { if (prof_this) ++GPROF.c3_hit_order[3]; tsh(y + 1, z, x); }
      else if (prof_this) { ++GPROF.empty_skip; ++GPROF.m_emp[4]; ++GPROF.c3_hit_order[0]; }
    }""",
    1
)
s = s.replace(
    "  if (pc) { if (st.cost > bc) st.init(ba); }",
    "  if (prof_this) { GPROF.t_dur = elapsed_sec() - ts; GPROF.t0_s = T0; GPROF.t1_s = T1; GPROF.pen_end = pen; GPROF.dump(\"BIGSA\"); GPROF.active = false; }\n  if (pc) { if (st.cost > bc) st.init(ba); }",
    1
)

(D / 'v15_prof.cpp').write_text(s)
print('Wrote v15_prof.cpp:', len(s), 'bytes')
