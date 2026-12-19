#!/usr/bin/env python3
"""Create v15_ideas.cpp from v15_base.cpp with macro-gated STRUCTURALLY NEW ideas:
  -DID2_C3_CLOSE=1   : Closed 3-good-arc 3-cut triangle in run_sa (using cand_in_m bitmask!)
                       + optional bad-cut seeding for x (50%)
  -DID2_DBL_GAP=1    : Doubly-good gap insertion (cand_in[u] AND cand_out[v] simultaneously!)
                       in single-node & block moves of run_sa
  -DID2_BLK4=1       : Orientation-preserving 4-cut block swap (0,A,M,C,D)->(0,C,M,A,D)
                       in run_sa (candidate-guided 2+ good arcs) + deterministic pass in run_vnd/ILS
  -DID2_REWIRE4=1    : Cost-aware expanded Rewire (adds 4-cut block swap + small neg slack + wider budget)
  -DID4_SMITH_MEET=1 : Recompute meet_cost around smith_ord (instead of static sid_ord) and update to best_pi
  -DID4_SMITH_PAIR=1 : Joint Smith-position pair relocation move in run_sa (moves u,v with high S_uv to joint Smith pos)
  -DID5_LNS_RR=1     : Ruin-and-Recreate LNS (remove k=10..32 worst/random nodes, reinsert greedily into best feasible gap)
  -DSPD_BASE=1       : Enable verified speedups (optional, kept separate from ideas first!)
All default to 0 (identical behavior to v15_base.cpp).
"""
from pathlib import Path

D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_base.cpp').read_text()

hdr = r"""
#ifndef ID2_C3_CLOSE
#define ID2_C3_CLOSE 0
#endif
#ifndef ID2_DBL_GAP
#define ID2_DBL_GAP 0
#endif
#ifndef ID2_BLK4
#define ID2_BLK4 0
#endif
#ifndef ID2_REWIRE4
#define ID2_REWIRE4 0
#endif
#ifndef ID4_SMITH_MEET
#define ID4_SMITH_MEET 0
#endif
#ifndef ID4_SMITH_PAIR
#define ID4_SMITH_PAIR 0
#endif
#ifndef ID5_LNS_RR
#define ID5_LNS_RR 0
#endif
#ifndef ID2_C3_WT
#define ID2_C3_WT 330
#endif
#ifndef ID2_BLK4_WT
#define ID2_BLK4_WT 120
#endif
#ifndef ID2_DBL_PROB
#define ID2_DBL_PROB 45
#endif
#ifndef ID2_C3_BADP
#define ID2_C3_BADP 40
#endif
#ifndef ID2_C3_SCAN
#define ID2_C3_SCAN 24
#endif
#ifndef ID2_DROP_GAP
#define ID2_DROP_GAP 0
#endif
"""

s = s.replace("namespace sol {", hdr + "\nnamespace sol {", 1)

# Add cand_in_m / cand_out_m bitmasks for O(1) doubly-good / closed-triangle checks
mask_decl = r"""
int cand_out[MAXN][MAXK], cand_in[MAXN][MAXK];
#if ID2_C3_CLOSE || ID2_DBL_GAP || ID2_BLK4
Bits cand_out_m[MAXN], cand_in_m[MAXN];
#endif
"""
s = s.replace("int cand_out[MAXN][MAXK], cand_in[MAXN][MAXK];", mask_decl, 1)

# Populate cand_in_m / cand_out_m in rebuild_candidates
old_rc_dst = """    (d ? cand_in_cnt[u] : cand_out_cnt[u]) = c;
  }"""
new_rc_dst = """    (d ? cand_in_cnt[u] : cand_out_cnt[u]) = c;
#if ID2_C3_CLOSE || ID2_DBL_GAP || ID2_BLK4
    Bits& bm = d ? cand_in_m[u] : cand_out_m[u]; bm.reset();
    for (int i = 0; i < c; ++i) bm.set(dst[i]);
#endif
  }"""
assert old_rc_dst in s
s = s.replace(old_rc_dst, new_rc_dst, 1)

# ID4_SMITH_MEET: use smith_ord in compute_meet_cost (instead of sid_ord) and add recompute helper from any ord
old_cmc = """NOINL void compute_meet_cost() {
  static int o[MAXN], r[MAXN];
  for (int i = 0; i < N; ++i) { o[i] = no_constraints ? smith_ord[i] : sid_ord[i]; r[o[i]] = i; }"""
new_cmc = """NOINL void compute_meet_cost(const int* ref_ord = nullptr) {
  static int o[MAXN], r[MAXN];
#if ID4_SMITH_MEET
  for (int i = 0; i < N; ++i) { o[i] = ref_ord ? ref_ord[i] : smith_ord[i]; r[o[i]] = i; }
#else
  (void)ref_ord;
  for (int i = 0; i < N; ++i) { o[i] = no_constraints ? smith_ord[i] : sid_ord[i]; r[o[i]] = i; }
#endif"""
assert old_cmc in s
s = s.replace(old_cmc, new_cmc, 1)

# Also recompute meet_cost from best_pi right after big_sa (when ID4_SMITH_MEET == 2)
s = s.replace(
    "      if (em) rebuild_candidates(g_alpha(best_G));\n    }",
    "#if ID4_SMITH_MEET >= 2\n      if (em && has_best) compute_meet_cost(best_pi.data() + 1);\n#endif\n      if (em) rebuild_candidates(g_alpha(best_G));\n    }",
    1
)

# Add State::can_swap_blk and State::app_swap_blk and ev_swap_blk for ID2_BLK4 / ID2_REWIRE4
blk4_methods = r"""
#if ID2_BLK4 || ID2_REWIRE4
  NOINL bool can_swap_blk(int a, int b, int c, int d) const {
    if (no_constraints) return true;
    int lA = b - a + 1, lC = d - c + 1, sh = lC - lA;
    for (int k = a; k <= b; ++k) { int np = d - (b - k); if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    for (int k = c; k <= d; ++k) { int np = a + (k - c); if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    if (sh != 0) for (int k = b + 1; k < c; ++k) { int np = k + sh; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    if (has_dag) {
      for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= d) return false; }
      for (int k = c; k <= d; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw > b && pw < c) return false; }
    }
    return true;
  }
  NOINL void app_swap_blk(int a, int b, int c, int d, i64 dg, i64 de, i64 dc) {
    static int buf[MAXN];
    int lA = b - a + 1, lM = c - b - 1, lC = d - c + 1;
    memcpy(buf, pi + c, sizeof(int) * lC);
    memcpy(buf + lC, pi + b + 1, sizeof(int) * lM);
    memcpy(buf + lC + lM, pi + a, sizeof(int) * lA);
    memcpy(pi + a, buf, sizeof(int) * (lA + lM + lC));
    commit(dg, de, dc, a, d);
  }
#endif
"""
s = s.replace("  NOINL void app_rev_shift(", blk4_methods + "\n  NOINL void app_rev_shift(", 1)

blk4_ev = r"""
#if ID2_BLK4 || ID2_REWIRE4
inline void ev_swap_blk(const State& s, int a, int b, int c, int d, i64& g, i64& e, i64& k) {
  const int* pi = s.pi; g = e = 0;
  i64 oA = s.pO[b] - s.pO[a - 1], pA = s.pP[b] - s.pP[a - 1];
  i64 oM = s.pO[c - 1] - s.pO[b], pM = s.pP[c - 1] - s.pP[b];
  i64 oC = s.pO[d] - s.pO[c - 1], pC = s.pP[d] - s.pP[c - 1];
  k = (oC * pM + oC * pA + oM * pA) - (oA * pM + oA * pC + oM * pC);
  ade(pi[a - 1], pi[c], pi[a - 1], pi[a], g, e);
  ade(pi[b], pi[d + 1], pi[d], pi[d + 1], g, e);
  if (c == b + 1) ade(pi[d], pi[a], pi[b], pi[c], g, e);
  else { ade(pi[d], pi[b + 1], pi[b], pi[b + 1], g, e); ade(pi[c - 1], pi[a], pi[c - 1], pi[c], g, e); }
}
#endif
"""
s = s.replace("inline void ev_rev_shift(", blk4_ev + "\ninline void ev_rev_shift(", 1)

# ID2_REWIRE4: enhance Rewire with 4-cut block-swaps and small negative tolerance
if True:
    old_rw_run = """  void run() {
    for (int k : get_worst_cuts(s, alpha, 160)) {
      if (elapsed_sec() >= limit) return;
      cut[0] = k; rec(1, 0.0);
    }
  }"""
    new_rw_run = """  void run() {
#if ID2_REWIRE4
    // First run candidate-guided 4-cut block swaps (double-bridge preserving block orientations)
    for (int x : get_worst_cuts(s, alpha, 160)) {
      if (elapsed_sec() >= limit) return;
      int ux = s.pi[x];
      for (int i = 0; i < min(18, cand_out_cnt[ux]); ++i) {
        int c = s.pos[cand_out[ux][i]];
        if (c <= x + 1) continue;
        int a = x + 1;
        for (int b = a; b < c && b < a + 10; ++b) {
          int bv1 = s.pi[b + 1];
          for (int j = 0; j < min(12, cand_in_cnt[bv1]); ++j) {
            int d = s.pos[cand_in[bv1][j]];
            if (d < c) continue;
            i64 dg, de, dc; ev_swap_blk(s, a, b, c, d, dg, de, dc);
            if (imp_d(s, dg, de, dc, alpha) && s.can_swap_blk(a, b, c, d)) {
              s.app_swap_blk(a, b, c, d, dg, de, dc); try_st(s); alpha = g_alpha(s.G); goto next_x;
            }
          }
          for (int d = c; d <= min(N, c + 6); ++d) {
            i64 dg, de, dc; ev_swap_blk(s, a, b, c, d, dg, de, dc);
            if (imp_d(s, dg, de, dc, alpha) && s.can_swap_blk(a, b, c, d)) {
              s.app_swap_blk(a, b, c, d, dg, de, dc); try_st(s); alpha = g_alpha(s.G); goto next_x;
            }
          }
        }
      }
      next_x:;
    }
#endif
    for (int k : get_worst_cuts(s, alpha, 160)) {
      if (elapsed_sec() >= limit) return;
      cut[0] = k; rec(1, 0.0);
    }
  }"""
    assert old_rw_run in s
    s = s.replace(old_rw_run, new_rw_run, 1)

# ID2_REWIRE4: allow small negative partial gain in rec()
s = s.replace(
    "      if (ng < 0) continue;",
    "#if ID2_REWIRE4\n      if (ng < -0.0004) continue;\n#else\n      if (ng < 0) continue;\n#endif",
    1
)

# ID5_LNS_RR: Ruin-and-Recreate LNS (remove k worst/random vertices, reinsert greedily into best feasible gap)
lns_rr_fn = r"""
#if ID5_LNS_RR
NOINL bool lns_ruin_recreate(State& st, double& alpha, double tcap, Rng& rng, bool thorough) {
  if (N < 12 || elapsed_sec() >= tcap) return false;
  bool any = false;
  int trials = thorough ? 8 : 4;
  static int seq[MAXN + 2], rem[MAXN], posq[MAXN], best_q[MAXN + 2];
  static bool is_rem[MAXN];
  for (int tr = 0; tr < trials && elapsed_sec() < tcap; ++tr) {
    int kmax = min(N / 3, thorough ? 36 : 22);
    int k = rng.rr(min(kmax, 8), kmax);
    memset(is_rem, 0, sizeof(bool) * N);
    int nr = 0;
    if (tr % 3 == 0) {
      // Remove nodes incident to worst edges
      VPD v; v.reserve(N);
      for (int p = 1; p <= N; ++p) {
        int u = st.pi[p]; if (is_pinned[u]) continue;
        double s = (p > 1 ? e_val(st.pi[p - 1], u, alpha) : 0.0) + (p < N ? e_val(u, st.pi[p + 1], alpha) : 0.0);
        v.emplace_back(s + rng.r01() * max(1e-4, top_edge_gain * 0.4), u);
      }
      int tk = min(k, vsz(v)); topk(v, tk);
      for (int i = 0; i < tk; ++i) { int u = v[i].second; is_rem[u] = true; rem[nr++] = u; }
    } else if (tr % 3 == 1) {
      // Remove contiguous-ish random cluster around a bad cut
      auto wc = get_worst_cuts(st, alpha, 24);
      int center = wc.empty() ? rng.rr(1, N) : wc[rng.ri(vsz(wc))];
      int lo = max(1, center - k / 2), hi = min(N, lo + k - 1);
      for (int p = lo; p <= hi; ++p) { int u = st.pi[p]; if (!is_pinned[u]) { is_rem[u] = true; rem[nr++] = u; } }
    } else {
      // Random unpinned vertices
      int tries = 0;
      while (nr < k && tries < k * 4) {
        ++tries; int u = st.pi[rng.rr(1, N)];
        if (!is_pinned[u] && !is_rem[u]) { is_rem[u] = true; rem[nr++] = u; }
      }
    }
    if (nr < 2) continue;
    // Build remaining sequence
    int m = 0; seq[0] = N;
    for (int p = 1; p <= N; ++p) { int u = st.pi[p]; if (!is_rem[u]) { posq[u] = ++m; seq[m] = u; } }
    seq[m + 1] = N;
    // Shuffle insertion order slightly or pick most constrained (tightest window) first
    sort(rem, rem + nr, [&](int a, int b) { return (R[a] - L[a]) < (R[b] - L[b]); });
    double mu = st.cost >= fB(0.97) ? cur_mu() : invB;
    // Maintain prefix O and P sums for exact linear-ordering insertion cost!
    static i64 rO[MAXN + 2], rP[MAXN + 2];
    bool ok_all = true;
    // Compute current cost of remaining sequence
    i64 rc = 0, rx = L0;
    for (int i = 1; i <= m; ++i) { int u = seq[i]; rc += P[u] * rx + Pout[u] * O[u]; rx += O[u]; }
    for (int ri = 0; ri < nr; ++ri) {
      int u = rem[ri];
      rO[0] = L0; rP[m + 1] = 0;
      for (int i = 1; i <= m; ++i) rO[i] = rO[i - 1] + O[seq[i]];
      for (int i = m; i >= 1; --i) rP[i] = rP[i + 1] + P[seq[i]];
      int lo = 1, hi = m + 1;
      for (int w : tin[u]) if (!is_rem[w]) lo = max(lo, posq[w] + 1);
      for (int w : tout[u]) if (!is_rem[w]) hi = min(hi, posq[w]);
      // Slack-safe window check: up to (nr - 1 - ri) remaining vertices may shift position
      int slk = nr - 1 - ri;
      lo = max(lo, L[u] - slk); hi = min(hi, R[u] + slk);
      if (lo > hi) { ok_all = false; break; }
      int bg = -1; double bs = -1e30; i64 bdc = 0;
      // Evaluate all feasible gaps (fast O(m) <= 500)
      for (int g = lo; g <= hi; ++g) {
        int pl = seq[g - 1], pr = seq[g];
        double ev = (g > 1 ? e_val(pl, u, alpha) : 0.0) + (g <= m ? e_val(u, pr, alpha) : 0.0)
                  - (g > 1 && g <= m ? e_val(pl, pr, alpha) : 0.0);
        i64 dc = P[u] * rO[g - 1] + Pout[u] * O[u] + O[u] * rP[g];
        double sc = ev - mu * (double)dc;
        if (sc > bs) { bs = sc; bg = g; bdc = dc; }
      }
      if (bg < 0) { ok_all = false; break; }
      // Insert u at position bg
      for (int i = m + 1; i > bg; --i) { seq[i] = seq[i - 1]; posq[seq[i]] = i; }
      seq[bg] = u; posq[u] = bg; is_rem[u] = false; ++m; seq[m + 1] = N; rc += bdc;
    }
    if (!ok_all || m != N) continue;
    i64 ng, ne, nc; bool ok; eval_orig(seq, ng, ne, nc, ok);
    if (!ok) continue;
    if (nc <= B && (st.cost > B || better_val(ng, ne, nc, st.G, st.E, st.cost))) {
      st.init(seq); try_st(st); alpha = g_alpha(st.G); any = true;
    } else if (nc > B && nc <= fB(1.03)) {
      memcpy(best_q, seq, sizeof(int) * (N + 2));
      ratio_repair(best_q);
      eval_orig(best_q, ng, ne, nc, ok);
      if (ok && nc <= B && (st.cost > B || better_val(ng, ne, nc, st.G, st.E, st.cost))) {
        st.init(best_q); try_st(st); alpha = g_alpha(st.G); any = true;
      }
    }
  }
  return any;
}
#endif
"""
s = s.replace("NOINL bool run_lns(", lns_rr_fn + "\nNOINL bool run_lns(", 1)

old_run_lns_tail = "  if (lns_supernode(st, pc, alpha, tcap, rng, thorough)) any = true;"
new_run_lns_tail = """#if ID5_LNS_RR
  if (!pc && N >= 12 && elapsed_sec() < tcap && lns_ruin_recreate(st, alpha, tcap, rng, thorough)) any = true;
#endif
  if (lns_supernode(st, pc, alpha, tcap, rng, thorough)) any = true;"""
assert old_run_lns_tail in s
s = s.replace(old_run_lns_tail, new_run_lns_tail, 1)

# Optionally drop lns_gap_insert when ID2_DROP_GAP=1 to verify size headroom
if True:
    s = s.replace(
        "  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;",
        "#if !ID2_DROP_GAP\n  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;\n#endif",
        1
    )

# Modify run_sa weights and moves
old_wt = "  int wt = c4 + (uc && !dense_pins ? 330 : 0);"
new_wt = """  int c5 = c4 + (uc && !dense_pins ? ID2_C3_WT : 0);
#if ID2_BLK4
  int c6 = c5 + (uc && !dense_pins ? ID2_BLK4_WT : 0);
#else
  int c6 = c5;
#endif
#if ID4_SMITH_PAIR
  int wt = c6 + (uc && cost_matters && !dense_pins ? 100 : 0);
#else
  int wt = c6;
#endif"""
assert old_wt in s
s = s.replace(old_wt, new_wt, 1)

# ID2_DBL_GAP inside single-node move
old_m1_cand = """      if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < lo || c > hi) c = rng.rr(lo, hi);
      } else { int d = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(lo, a - d), min(hi, a + d)); }"""
new_m1_cand = """#if ID2_DBL_GAP
      if (uc && rng.ri(100) < ID2_DBL_PROB && cand_in_cnt[u] && cand_out_cnt[u]) {
        // Find a gap (p, p+1) where BOTH pi[p] in cand_in[u] AND pi[p+1] in cand_out[u]!
        int hits[8], nh = 0; int lim = min(cand_in_cnt[u], 40);
        const Bits& om = cand_out_m[u];
        for (int ii = 0; ii < lim && nh < 8; ++ii) {
          int p = pos[cand_in[u][ii]];
          if (p == a || p + 1 == a) continue;
          int nc = p < a ? p + 1 : p;
          if (nc >= lo && nc <= hi && p < N && om.test(pi[p + 1])) hits[nh++] = nc;
        }
        if (nh > 0) c = hits[rng.ri(nh)];
        else if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < lo || c > hi) c = rng.rr(lo, hi);
      } else
#endif
      if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < lo || c > hi) c = rng.rr(lo, hi);
      } else { int d = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(lo, a - d), min(hi, a + d)); }"""
assert old_m1_cand in s
s = s.replace(old_m1_cand, new_m1_cand, 1)

# ID2_DBL_GAP also inside block move destination selection!
old_blk_c = """        if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[v])) {
          if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[v]) { int p = pci(u); c = p > b ? p : p + 1; }
          else { int p = pco(v); c = p < a ? p : p - 1; }
        } else c = (s && !rng.ri(2)) ? bad[rng.ri(s)] : rng.rr(L[u], R[v]);"""
new_blk_c = """#if ID2_DBL_GAP
        if (uc && rng.ri(100) < ID2_DBL_PROB && cand_in_cnt[u] && cand_out_cnt[v]) {
          int hits[8], nh = 0; int lim = min(cand_in_cnt[u], 40);
          const Bits& om = cand_out_m[v];
          for (int ii = 0; ii < lim && nh < 8; ++ii) {
            int p = pos[cand_in[u][ii]];
            if (p >= a - 1 && p <= b) continue;
            int nc = p > b ? p : p + 1;
            if (nc >= L[u] && nc <= R[v] && p < N && om.test(pi[p + 1])) hits[nh++] = nc;
          }
          if (nh > 0) c = hits[rng.ri(nh)];
          else if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[v]) { int p = pci(u); c = p > b ? p : p + 1; }
          else { int p = pco(v); c = p < a ? p : p - 1; }
        } else
#endif
        if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[v])) {
          if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[v]) { int p = pci(u); c = p > b ? p : p + 1; }
          else { int p = pco(v); c = p < a ? p : p - 1; }
        } else c = (s && !rng.ri(2)) ? bad[rng.ri(s)] : rng.rr(L[u], R[v]);"""
assert old_blk_c in s
s = s.replace(old_blk_c, new_blk_c, 1)

# ID2_C3_CLOSE + ID2_BLK4 + ID4_SMITH_PAIR in the `else` branch of run_sa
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
new_c3 = """    } else if (m < c5) {
      // A cyclic reassignment of three cut heads is a block shift.
#if ID2_C3_CLOSE
      int x = (!bad.empty() && rng.ri(100) < ID2_C3_BADP) ? bad[rng.ri(min(vsz(bad), 24))] : rng.rr(1, N - 1);
      if (x < 1 || x >= N || !cand_out_cnt[pi[x]]) continue;
      int y = pco(pi[x]) - 1;
      if (y == x || y <= 0 || !cand_out_cnt[pi[y]]) continue;
      int z = -1;
      const Bits& im = cand_in_m[pi[x + 1]];
      int u_y = pi[y], lim = min(cand_out_cnt[u_y], ID2_C3_SCAN);
      int hits[8], nh = 0;
      for (int ii = 0; ii < lim && nh < 8; ++ii) {
        int cand_z = pos[cand_out[u_y][ii]] - 1;
        if (cand_z <= 0 || cand_z == x || cand_z == y) continue;
        if ((x < y && (cand_z > y || cand_z < x)) || (y < cand_z && cand_z < x)) {
          if (im.test(pi[cand_z])) hits[nh++] = cand_z;
        }
      }
      if (nh > 0) z = hits[rng.ri(nh)];
      else z = pco(u_y) - 1;
      if (z <= 0) continue;
#else
      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) continue;
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
      int z = pco(pi[y]) - 1;
#endif
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);
#if ID2_BLK4
    } else if (m < c6) {
      // Orientation-preserving 4-cut block swap: (0,A,M,C,D)->(0,C,M,A,D)
      int x = (!bad.empty() && rng.ri(2)) ? bad[rng.ri(min(vsz(bad), 24))] : rng.rr(1, N - 2);
      if (x < 1 || x >= N - 1 || !cand_out_cnt[pi[x]]) continue;
      int c = pco(pi[x]);
      if (c <= x + 1) continue;
      int a = x + 1, ml = min(c - a, rng.ri(2) ? 6 : 18);
      int b = a + rng.ri(ml);
      if (b >= c) continue;
      int d;
      if (rng.ri(100) < 70 && cand_in_cnt[pi[b + 1]]) {
        d = pci(pi[b + 1]);
        if (d < c || d > N) d = rng.rr(c, min(N, c + 6));
      } else {
        d = rng.rr(c, min(N, c + (rng.ri(2) ? 6 : 18)));
      }
      if (d < c || d > N) continue;
      i64 dg, de, dc; ev_swap_blk(st, a, b, c, d, dg, de, dc);
      if (acc(dg, de, dc) && st.can_swap_blk(a, b, c, d)) { st.app_swap_blk(a, b, c, d, dg, de, dc); done(); }
#endif
#if ID4_SMITH_PAIR
    } else {
      // Pick high-value arc (u,v) currently separated, move u right before v OR both to joint Smith pos!
      int a = pu(), u = pi[a];
      if (!cand_out_cnt[u]) continue;
      int v = cand_out[u][rng.pick_cand(min(cand_out_cnt[u], 16))], b = pos[v];
      if (b == a + 1 || b == a) continue;
      // Target position k where O[pi[k]]/P[pi[k]] matches (O[u]+O[v])/(P[u]+P[v])
      i64 jo = O[u] + O[v], jp = P[u] + P[v];
      int target = (smith_rk[u] + smith_rk[v]) / 2 + 1;
      // Binary search around smith_ord is fast; clamp to [1,N]
      int l = 0, h = N - 1;
      while (l < h) { int md = (l + h) >> 1; if (jo * P[smith_ord[md]] <= jp * O[smith_ord[md]]) h = md; else l = md + 1; }
      target = clamp(l + 1 + rng.rr(-12, 12), 1, N);
      // Shift u next to v first, or if b == a + 1 wait already excluded; try putting u right before v and moving both?
      // Simpler atomic move: only when u is already adjacent to v (a, a+1) shift block (a, a+1) to target!
      // If not adjacent, pick a random adjacent pair with high e_val and shift it to joint Smith pos!
      if (a < N) {
        int u1 = pi[a], v1 = pi[a + 1];
        i64 j1o = O[u1] + O[v1], j1p = P[u1] + P[v1];
        int l2 = 0, h2 = N - 1;
        while (l2 < h2) { int md = (l2 + h2) >> 1; if (j1o * P[smith_ord[md]] <= j1p * O[smith_ord[md]]) h2 = md; else l2 = md + 1; }
        int t2 = clamp(l2 + 1 + rng.rr(-15, 15), 1, N);
        if (t2 != a && t2 != a + 1) tsh(a, a + 1, t2);
      }
    }
#else
    }
#endif"""
assert old_c3 in s
s = s.replace(old_c3, new_c3, 1)

(D / 'v15_ideas.cpp').write_text(s)
print('Wrote v15_ideas.cpp:', len(s), 'bytes')
