#!/usr/bin/env python3
"""Generate standalone Section 4C prototype + unit-test + 1s snapshot benchmark binary (dp_4c_bench.cpp)
based on solution_readable.cpp so State/eval_orig/run_lns are 100% authentic.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BIN = ROOT / "tmp" / "v18_plan" / "bin"
SRC = (ROOT / "solution_readable.cpp").read_text()

DP_4C_CODE = r'''
// ==================== Section 4C: Joint Movable + Ordered Remainder DP ====================
struct JSeg {
  int l, r, len, first, last, sl, sr;
  i64 sO, sP;
};

static double dp4c_val[25 * 256 * 9];
static uint8_t dp4c_pr[25 * 256 * 9];

NOINL bool joint_seg_dp(State& st, int a, int b, const VP& ord_raw, const VP& mov_raw,
                        double alpha, double mu, double tcap, bool& ob, bool& id,
                        double* out_lin_opt = nullptr, int* out_pi = nullptr) {
  ob = id = false;
  int m = vsz(ord_raw), k = vsz(mov_raw);
  if (k < 1 || k > 8 || m < 0 || m > 24 || a < 1 || b > N || a > b) return false;
  if (elapsed_sec() >= tcap) return false;

  JSeg Oseg[24], Mseg[8];
  static Bits o_nd[24], o_anc[24], m_nd[8], m_anc[8];
  int prefL[25]; i64 prefO[25];
  prefL[0] = 0; prefO[0] = 0;
  int tot_len = 0;
  for (int i = 0; i < m; ++i) {
    int x = ord_raw[i].first, y = ord_raw[i].second, ln = y - x + 1;
    tot_len += ln;
    Oseg[i] = {x, y, ln, st.pi[x], st.pi[y], a, b - ln + 1, st.pO[y] - st.pO[x - 1], st.pP[y] - st.pP[x - 1]};
    o_nd[i].reset(); o_anc[i].reset();
    for (int t = 0; t < ln; ++t) {
      int u = st.pi[x + t];
      Oseg[i].sl = max(Oseg[i].sl, L[u] - t);
      Oseg[i].sr = min(Oseg[i].sr, R[u] - t);
      o_nd[i].set(u); o_anc[i].orw(anc[u], NW);
    }
    if (Oseg[i].sl > Oseg[i].sr) return false;
    prefL[i + 1] = prefL[i] + ln;
    prefO[i + 1] = prefO[i] + Oseg[i].sO;
  }
  for (int r = 0; r < k; ++r) {
    int x = mov_raw[r].first, y = mov_raw[r].second, ln = y - x + 1;
    tot_len += ln;
    Mseg[r] = {x, y, ln, st.pi[x], st.pi[y], a, b - ln + 1, st.pO[y] - st.pO[x - 1], st.pP[y] - st.pP[x - 1]};
    m_nd[r].reset(); m_anc[r].reset();
    for (int t = 0; t < ln; ++t) {
      int u = st.pi[x + t];
      Mseg[r].sl = max(Mseg[r].sl, L[u] - t);
      Mseg[r].sr = min(Mseg[r].sr, R[u] - t);
      m_nd[r].set(u); m_anc[r].orw(anc[u], NW);
    }
    if (Mseg[r].sl > Mseg[r].sr) return false;
  }
  if (tot_len != b - a + 1) return false;

  // Predecessor constraints (exact via transitive closure anc[])
  int ord_need_mov[24] = {};
  int mov_need_mov[8] = {}, mov_need_ord[8] = {};
  for (int i = 0; i < m; ++i) {
    for (int r = 0; r < k; ++r) if (m_nd[r].hit(o_anc[i], NW)) ord_need_mov[i] |= (1 << r);
  }
  for (int r = 0; r < k; ++r) {
    for (int q = 0; q < k; ++q) if (q != r && m_nd[q].hit(m_anc[r], NW)) mov_need_mov[r] |= (1 << q);
    for (int i = 0; i < m; ++i) if (o_nd[i].hit(m_anc[r], NW)) mov_need_ord[r] = i + 1;
  }

  // Exact O(1) ordered-segment deadline slack: a + mL[mask] <= ord_slack[j]
  int ord_slack[25];
  ord_slack[m] = 1000000000;
  for (int i = m - 1; i >= 0; --i) ord_slack[i] = min(ord_slack[i + 1], Oseg[i].sr - prefL[i]);

  int S = 1 << k, K1 = k + 1;
  int mL[256]; i64 mO[256];
  mL[0] = 0; mO[0] = 0;
  for (int mask = 1; mask < S; ++mask) {
    int lb = mask & -mask, r = __builtin_ctz(lb);
    mL[mask] = mL[mask ^ lb] + Mseg[r].len;
    mO[mask] = mO[mask ^ lb] + Mseg[r].sO;
  }

  int la = st.pi[a - 1], ra = st.pi[b + 1];
  double e_oo[24], e_mo[8][24], e_om[25][8], e_mm[8][8], e_end_m[8];
  for (int j = 0; j < m; ++j) {
    int lv = j == 0 ? la : Oseg[j - 1].last;
    e_oo[j] = e_val(lv, Oseg[j].first, alpha);
    for (int r = 0; r < k; ++r) e_mo[r][j] = e_val(Mseg[r].last, Oseg[j].first, alpha);
  }
  for (int j = 0; j <= m; ++j) {
    int lv = j == 0 ? la : Oseg[j - 1].last;
    for (int r = 0; r < k; ++r) e_om[j][r] = e_val(lv, Mseg[r].first, alpha);
  }
  for (int r1 = 0; r1 < k; ++r1) {
    e_end_m[r1] = e_val(Mseg[r1].last, ra, alpha);
    for (int r2 = 0; r2 < k; ++r2) e_mm[r1][r2] = (r1 == r2) ? -1e18 : e_val(Mseg[r1].last, Mseg[r2].first, alpha);
  }
  double e_end_o = e_val(m == 0 ? la : Oseg[m - 1].last, ra, alpha);

  const double NF = -1e30;
  int total_states = (m + 1) * S * K1;
  fill(dp4c_val, dp4c_val + total_states, NF);
  dp4c_val[0] = 0.0;

  for (int j = 0; j <= m; ++j) {
    if ((j & 3) == 0 && elapsed_sec() >= tcap) return false;
    int jbase = j * S * K1;
    int jnext_base = (j + 1) * S * K1;
    int o_sl = j < m ? Oseg[j].sl : 0;
    int o_sr = j < m ? Oseg[j].sr : 0;
    int o_nm = j < m ? ord_need_mov[j] : 0;
    i64 o_sP = j < m ? Oseg[j].sP : 0;

    for (int mask = 0; mask < S; ++mask) {
      if (j == m && mask == S - 1) continue;
      if (a + mL[mask] > ord_slack[j]) continue;
      int p = a + prefL[j] + mL[mask];
      int rm = (S - 1) ^ mask;
      bool dead = false;
      for (int x = rm; x; x &= x - 1) {
        if (p > Mseg[__builtin_ctz(x)].sr) { dead = true; break; }
      }
      if (dead) continue;

      const double* row = &dp4c_val[jbase + mask * K1];
      int act[9], ac = 0;
      if (row[0] > NF * 0.5) act[ac++] = 0;
      for (int x = mask; x; x &= x - 1) {
        int t = __builtin_ctz(x) + 1;
        if (row[t] > NF * 0.5) act[ac++] = t;
      }
      if (!ac) continue;

      double H = (double)(prefO[j] + mO[mask]);

      // Transition 1: place next ordered segment O_j
      if (j < m && p >= o_sl && p <= o_sr && (mask & o_nm) == o_nm) {
        double bv = NF; int bt = -1;
        for (int idx = 0; idx < ac; ++idx) {
          int t = act[idx];
          double v = row[t] + (t == 0 ? e_oo[j] : e_mo[t - 1][j]);
          if (v > bv) { bv = v; bt = t; }
        }
        if (bt >= 0) {
          double nv = bv - mu * H * (double)o_sP;
          int ni = jnext_base + mask * K1;
          if (nv > dp4c_val[ni]) { dp4c_val[ni] = nv; dp4c_pr[ni] = (uint8_t)bt; }
        }
      }

      // Transition 2: place any unplaced movable segment V_r
      for (int x = rm; x; x &= x - 1) {
        int r = __builtin_ctz(x);
        if (p < Mseg[r].sl || p > Mseg[r].sr || j < mov_need_ord[r] || (mask & mov_need_mov[r]) != mov_need_mov[r]) continue;
        double bv = NF; int bt = -1;
        for (int idx = 0; idx < ac; ++idx) {
          int t = act[idx];
          double v = row[t] + (t == 0 ? e_om[j][r] : e_mm[t - 1][r]);
          if (v > bv) { bv = v; bt = t; }
        }
        if (bt >= 0) {
          double nv = bv - mu * H * (double)Mseg[r].sP;
          int ni = jbase + (mask | (1 << r)) * K1 + (r + 1);
          if (nv > dp4c_val[ni]) { dp4c_val[ni] = nv; dp4c_pr[ni] = (uint8_t)bt; }
        }
      }
    }
  }

  int fbase = (m * S + (S - 1)) * K1;
  double best_v = NF; int best_t = -1;
  for (int t = 0; t <= k; ++t) {
    if (dp4c_val[fbase + t] <= NF * 0.5) continue;
    if (t == 0 && m == 0) continue;
    double v = dp4c_val[fbase + t] + (t == 0 ? e_end_o : e_end_m[t - 1]);
    if (v > best_v) { best_v = v; best_t = t; }
  }
  if (best_t < 0) return false;
  if (out_lin_opt) *out_lin_opt = best_v;

  // Backtrack sequence of segments
  pair<int, int> seq[32]; // (is_mov, idx)
  int nseq = m + k, cj = m, cm = S - 1, ct = best_t;
  for (int s = nseq - 1; s >= 0; --s) {
    uint8_t pt = dp4c_pr[(cj * S + cm) * K1 + ct];
    if (ct == 0) {
      seq[s] = {0, cj - 1};
      --cj;
    } else {
      seq[s] = {1, ct - 1};
      cm ^= (1 << (ct - 1));
    }
    ct = (int)pt;
  }

  static int cpi[MAXN + 2];
  copy_pi(cpi, st.pi);
  int pos_out = a;
  for (int s = 0; s < nseq; ++s) {
    const JSeg& sg = seq[s].first ? Mseg[seq[s].second] : Oseg[seq[s].second];
    for (int q = sg.l; q <= sg.r; ++q) cpi[pos_out++] = st.pi[q];
  }
  if (out_pi) copy_pi(out_pi, cpi);

  bool same = true;
  for (int q = a; q <= b; ++q) if (cpi[q] != st.pi[q]) { same = false; break; }
  if (same) { id = true; return false; }

  i64 g, e, c; bool ok;
  eval_orig(cpi, g, e, c, ok);
  if (!ok) return false;
  if (c > B) { ob = true; return false; }
  if (st.cost <= B && !better_val(g, e, c, st.G, st.E, st.cost)) return false;
  memcpy(st.pi + a, cpi + a, sizeof(int) * (b - a + 1));
  st.commit(g - st.G, e - st.E, c - st.cost, a, b);
  try_st(st);
  return true;
}

NOINL bool joint_seg_dp_smart(State& st, int a, int b, const VP& ord_raw, const VP& mov_raw,
                              double alpha, double tcap) {
  bool ob = false, id = false;
  if (joint_seg_dp(st, a, b, ord_raw, mov_raw, alpha, invB, tcap, ob, id)) return true;
  if (ob && elapsed_sec() < tcap) {
    double mu2 = max(cur_mu() * 1.5, invB * 3.5);
    if (joint_seg_dp(st, a, b, ord_raw, mov_raw, alpha, mu2, tcap, ob, id)) return true;
  }
  return false;
}

// Build ordered segments (m <= max_m) and movable segments from chosen movable ranges + optional extra cuts
NOINL bool build_partition(int a, int b, VP mov, const VI& extra_cuts, int max_m, VP& ord_out, VP& mov_out) {
  sort(mov.begin(), mov.end());
  // Filter non-overlapping within [a, b]
  mov_out.clear();
  for (auto [x, y] : mov) {
    if (x < a || y > b || x > y) continue;
    if (!mov_out.empty() && x <= mov_out.back().second) continue;
    mov_out.emplace_back(x, y);
  }
  if (mov_out.empty()) return false;
  // Build raw gaps between movable segments
  VP gaps;
  int cur = a;
  for (auto [x, y] : mov_out) {
    if (cur < x) gaps.emplace_back(cur, x - 1);
    cur = y + 1;
  }
  if (cur <= b) gaps.emplace_back(cur, b);
  if (vsz(gaps) > max_m) return false;
  int room = max_m - vsz(gaps);

  // Valid extra cuts strictly inside gaps (cut at p splits [gl, gr] into [gl, p] and [p+1, gr])
  VI cuts;
  for (int p : extra_cuts) {
    if (p < a || p >= b) continue;
    bool in_gap = false;
    for (auto [gl, gr] : gaps) if (p >= gl && p < gr) { in_gap = true; break; }
    if (in_gap && find(cuts.begin(), cuts.end(), p) == cuts.end()) {
      cuts.push_back(p);
      if (vsz(cuts) >= room) break;
    }
  }
  sort(cuts.begin(), cuts.end());
  ord_out.clear();
  for (auto [gl, gr] : gaps) {
    int c = gl;
    for (int p : cuts) if (p >= c && p < gr) { ord_out.emplace_back(c, p); c = p + 1; }
    ord_out.emplace_back(c, gr);
  }
  return vsz(ord_out) <= max_m;
}

// Guided (candidate + risk) 4C proposal
NOINL bool try_4c_guided(State& st, int K, double alpha, double tcap, Rng& rng) {
  if (N < 12 || elapsed_sec() >= tcap) return false;
  // Rank edges by risk + poor e_val, preferring edges with alternative candidates
  VPD bad_e; bad_e.reserve(N - 1);
  for (int p = 1; p < N; ++p) {
    int u = st.pi[p], v = st.pi[p + 1];
    if (is_pinned[u] && is_pinned[v]) continue;
    double sc = e_val(u, v, alpha) - 1.5e-6 * R_mat[u][v];
    // Prefer edges where u has a better cand_out or v has a better cand_in
    double alt = 0.0;
    if (cand_out_cnt[u] > 0 && cand_out[u][0] != v) alt += max(0.0, e_val(u, cand_out[u][0], alpha) - e_val(u, v, alpha));
    if (cand_in_cnt[v] > 0 && cand_in[v][0] != u) alt += max(0.0, e_val(cand_in[v][0], v, alpha) - e_val(u, v, alpha));
    bad_e.emplace_back(sc - 0.8 * alt + rng.r01() * max(1e-4, top_edge_gain * 0.35), p);
  }
  if (bad_e.empty()) return false;
  int top_n = min(vsz(bad_e), 24);
  topk(bad_e, top_n, true);
  int seed_p = bad_e[rng.ri(min(top_n, 10))].second;

  int span = no_constraints ? min(N, 120) : min(N, max(28, min(140, avg_win)));
  int half = span / 2;
  int a = max(1, seed_p - half), b = min(N, a + span - 1);
  a = max(1, b - span + 1);

  VP mov;
  VI extra_cuts;
  static bool used[MAXN + 2];
  memset(used + a, 0, sizeof(bool) * (b - a + 1));

  auto add_mov = [&](int center) -> bool {
    if (vsz(mov) >= K) return false;
    int len = rng.rr(1, 4);
    int x = max(a, center - rng.ri(len));
    int y = min(b, x + len - 1);
    x = max(a, y - len + 1);
    for (int q = x; q <= y; ++q) if (used[q] || is_pinned[st.pi[q]]) return false;
    for (int q = x; q <= y; ++q) used[q] = true;
    mov.emplace_back(x, y);
    return true;
  };

  // Start by picking movable segment near seed_p, then chase candidate targets
  add_mov(rng.ri(2) ? seed_p : min(b, seed_p + 1));
  VI frontier = {seed_p, min(b, seed_p + 1)};
  for (int fi = 0; fi < vsz(frontier) && vsz(mov) < K; ++fi) {
    int p = frontier[fi];
    if (p < a || p > b) continue;
    int u = st.pi[p];
    // Explore top candidate out and in targets inside [a, b]
    for (int j = 0; j < min(6, cand_out_cnt[u]) && vsz(mov) < K; ++j) {
      int q = st.pos[cand_out[u][j]];
      if (q < a || q > b) continue;
      if (q > a) extra_cuts.push_back(q - 1);
      if (rng.ri(100) < 45 && add_mov(q)) frontier.push_back(q);
    }
    for (int j = 0; j < min(6, cand_in_cnt[u]) && vsz(mov) < K; ++j) {
      int q = st.pos[cand_in[u][j]];
      if (q < a || q > b) continue;
      if (q < b) extra_cuts.push_back(q);
      if (rng.ri(100) < 45 && add_mov(q)) frontier.push_back(q);
    }
  }
  // Fill remaining movable slots from other bad edges inside [a, b]
  for (int i = 0; i < top_n && vsz(mov) < K; ++i) {
    int p = bad_e[i].second;
    if (p >= a && p <= b) {
      if (add_mov(rng.ri(2) ? p : min(b, p + 1))) {
        int u = st.pi[p], v = st.pi[min(b, p + 1)];
        for (int j = 0; j < min(3, cand_out_cnt[u]); ++j) { int q = st.pos[cand_out[u][j]]; if (q > a && q <= b) extra_cuts.push_back(q - 1); }
        for (int j = 0; j < min(3, cand_in_cnt[v]); ++j) { int q = st.pos[cand_in[v][j]]; if (q >= a && q < b) extra_cuts.push_back(q); }
      }
    }
  }
  for (int tr = 0; tr < 24 && vsz(mov) < K; ++tr) add_mov(rng.rr(a, b));

  // Add candidate cuts for heads/tails of all movable segments
  for (auto [x, y] : mov) {
    int uh = st.pi[x], ut = st.pi[y];
    for (int j = 0; j < min(4, cand_in_cnt[uh]); ++j) { int q = st.pos[cand_in[uh][j]]; if (q >= a && q < b) extra_cuts.push_back(q); }
    for (int j = 0; j < min(4, cand_out_cnt[ut]); ++j) { int q = st.pos[cand_out[ut][j]]; if (q > a && q <= b) extra_cuts.push_back(q - 1); }
  }
  // Tighten [a, b] slightly if outermost boundaries are huge unused spans? Keep [a, b] as chosen.
  VP ord, mv;
  if (!build_partition(a, b, mov, extra_cuts, 24, ord, mv)) return false;
  return joint_seg_dp_smart(st, a, b, ord, mv, alpha, tcap);
}

// Random-cut 4C proposal (control)
NOINL bool try_4c_random(State& st, int K, double alpha, double tcap, Rng& rng) {
  if (N < 12 || elapsed_sec() >= tcap) return false;
  int span = rng.rr(min(N, 20), min(N, 120));
  int a = rng.rr(1, N - span + 1), b = a + span - 1;
  VP mov;
  static bool used[MAXN + 2];
  memset(used + a, 0, sizeof(bool) * (b - a + 1));
  for (int tr = 0; tr < 40 && vsz(mov) < K; ++tr) {
    int len = rng.rr(1, 4);
    int x = rng.rr(a, max(a, b - len + 1)), y = min(b, x + len - 1);
    bool ok = true;
    for (int q = x; q <= y; ++q) if (used[q] || is_pinned[st.pi[q]]) { ok = false; break; }
    if (!ok) continue;
    for (int q = x; q <= y; ++q) used[q] = true;
    mov.emplace_back(x, y);
  }
  VI extra_cuts;
  for (int t = 0; t < 24; ++t) extra_cuts.push_back(rng.rr(a, b - 1));
  VP ord, mv;
  if (!build_partition(a, b, mov, extra_cuts, 24, ord, mv)) return false;
  return joint_seg_dp_smart(st, a, b, ord, mv, alpha, tcap);
}

// Exhaustive brute-force verifier on small random instances with DAG + windows + outer prefix/suffix
NOINL int run_4c_unit_tests() {
  Rng rng(0x123456789ABCDEFULL);
  int passed = 0;
  for (int tc = 0; tc < 200; ++tc) {
    N = rng.rr(8, 12);
    NW = (N + 63) >> 6;
    L0 = rng.rr(10, 500);
    Q_s = 0; C0 = 0; totO = 0; totP = 0;
    for (int i = 0; i < N; ++i) {
      Q_i[i] = rng.rr(0, 100000);
      O[i] = rng.rr(1, 200);
      P[i] = rng.rr(1, 50);
      Pout[i] = rng.rr(1, 50);
      Q_s += Q_i[i]; C0 += P[i] * L0 + Pout[i] * O[i]; totO += O[i]; totP += P[i];
    }
    U_s = Q_s + 100000LL * (N - 1);
    for (int i = 0; i <= N; ++i) for (int j = 0; j <= N; ++j) {
      S_mat[i][j] = (i == j || i == N || j == N) ? 0 : rng.rr(0, 100000);
      R_mat[i][j] = (i == j || i == N || j == N) ? 0 : (int16_t)rng.rr(0, 1000);
    }
    // Base feasible permutation 0..N-1 (shuffled)
    int base_pi[MAXN + 2]; base_pi[0] = base_pi[N + 1] = N;
    for (int i = 1; i <= N; ++i) base_pi[i] = i - 1;
    for (int i = N; i >= 2; --i) swap(base_pi[i], base_pi[rng.rr(1, i)]);
    int pos0[MAXN]; for (int i = 1; i <= N; ++i) pos0[base_pi[i]] = i;

    orig_edges.clear();
    for (int u = 0; u < N; ++u) { tout[u].clear(); tin[u].clear(); }
    int m_e = rng.rr(0, N);
    for (int e = 0; e < m_e; ++e) {
      int u = rng.ri(N), v = rng.ri(N);
      if (u == v) continue;
      if (pos0[u] > pos0[v]) swap(u, v);
      orig_edges.emplace_back(u, v);
      tout[u].push_back(v); tin[v].push_back(u);
    }
    M = vsz(orig_edges);
    for (int i = 0; i < N; ++i) {
      int p = pos0[i];
      origL[i] = L[i] = max(1, p - rng.rr(0, N / 2));
      origR[i] = R[i] = min(N, p + rng.rr(0, N / 2));
    }
    i64 bg0, be0, bc0; eval_raw(base_pi, bg0, be0, bc0);
    B = bc0 + rng.rr(0, (int)max(100LL, bc0 / 4));
    invB = 1.0 / B;
    VVI adj(N); for (int u = 0; u < N; ++u) adj[u] = tout[u];
    bool ok_tc = true; build_tc(adj, ok_tc); rebuild_tred();

    State st; st.init(base_pi);
    has_best = false; best_pts = -1.0L; try_st(st);
    double alpha = g_alpha(st.G), mu = invB * (0.5 + rng.r01() * 3.0);

    // Choose non-trivial [a, b] and partition into m ordered + k movable segments
    int a = rng.rr(1, max(1, N / 3)), b = rng.rr(min(N, a + 3), N);
    // Split [a, b] into random segments of length 1..2
    VP all_segs;
    for (int p = a; p <= b; ) {
      int ln = (p < b && rng.ri(3) == 0) ? 2 : 1;
      all_segs.emplace_back(p, min(b, p + ln - 1));
      p += ln;
    }
    int ns = vsz(all_segs);
    if (ns < 2 || ns > 8) continue;
    VP ord, mov;
    for (int i = 0; i < ns; ++i) {
      if (rng.ri(2) && vsz(mov) < 5) mov.push_back(all_segs[i]);
      else ord.push_back(all_segs[i]);
    }
    if (mov.empty()) { mov.push_back(ord.back()); ord.pop_back(); }

    // Brute force all legal interleavings of ord (in order) and mov (any order)
    int mo = vsz(ord), mk = vsz(mov);
    // Compute baseline constant linear value on base_pi for comparison
    double bf_best = -1e30;
    int bf_pi[MAXN + 2];
    auto eval_full_lin = [&](const int* pi) -> double {
      i64 g, e, c; eval_raw(pi, g, e, c);
      return alpha * g - 2.0e-6 * e - mu * c;
    };
    double base_full_lin = eval_full_lin(base_pi);

    // Compute constant offset between full_lin and DP's variable objective
    // DP maximizes: sum of inter-segment edges (including la->first, last->ra) - mu * sum_{seg} H_rel * sP[seg]
    auto dp_obj_of = [&](const VP& seq_segs) -> double {
      double val = 0.0; i64 H = 0;
      int prev_v = base_pi[a - 1];
      for (auto [x, y] : seq_segs) {
        val += e_val(prev_v, base_pi[x], alpha) - mu * (double)H * (double)(st.pP[y] - st.pP[x - 1]);
        H += st.pO[y] - st.pO[x - 1];
        prev_v = base_pi[y];
      }
      val += e_val(prev_v, base_pi[b + 1], alpha);
      return val;
    };

    // Recursively enumerate all valid interleavings of ord[0..mo-1] and mov[0..mk-1]
    VP cur_seq;
    auto dfs = [&](auto& self, int oi, int used_mask) -> void {
      if (oi == mo && used_mask == (1 << mk) - 1) {
        int tpi[MAXN + 2]; copy_pi(tpi, base_pi);
        int pp = a;
        for (auto [x, y] : cur_seq) for (int q = x; q <= y; ++q) tpi[pp++] = base_pi[q];
        i64 g, e, c; bool ok_ip = false;
        eval_orig(tpi, g, e, c, ok_ip);
        if (!ok_ip) return;
        double lv = dp_obj_of(cur_seq);
        if (lv > bf_best) { bf_best = lv; copy_pi(bf_pi, tpi); }
        return;
      }
      if (oi < mo) {
        cur_seq.push_back(ord[oi]);
        self(self, oi + 1, used_mask);
        cur_seq.pop_back();
      }
      for (int r = 0; r < mk; ++r) if (!(used_mask & (1 << r))) {
        cur_seq.push_back(mov[r]);
        self(self, oi, used_mask | (1 << r));
        cur_seq.pop_back();
      }
    };
    dfs(dfs, 0, 0);

    // Run our DP on a fresh copy of State
    State st_dp; st_dp.init(base_pi);
    bool ob = false, id = false;
    double dp_opt = -1e30;
    int dp_pi[MAXN + 2];
    joint_seg_dp(st_dp, a, b, ord, mov, alpha, mu, 1e9, ob, id, &dp_opt, dp_pi);

    if (bf_best < -1e29) {
      fprintf(stderr, "FAIL tc=%d: brute force found no feasible solution!\n", tc);
      return 1;
    }
    if (fabs(dp_opt - bf_best) > 1e-7) {
      fprintf(stderr, "FAIL tc=%d (N=%d a=%d b=%d m=%d k=%d): dp_opt=%.10f != bf_best=%.10f (diff=%.3e)\n",
              tc, N, a, b, mo, mk, dp_opt, bf_best, dp_opt - bf_best);
      return 1;
    }
    // Also verify reconstructed dp_pi is legal (windows + DAG) and exact linear full value matches bf_pi!
    i64 g1, e1, c1, g2, e2, c2; bool ok1 = false, ok2 = false;
    eval_orig(dp_pi, g1, e1, c1, ok1);
    eval_orig(bf_pi, g2, e2, c2, ok2);
    if (!ok1) {
      fprintf(stderr, "FAIL tc=%d: dp_pi violates DAG or windows!\n", tc);
      return 1;
    }
    double fl1 = eval_full_lin(dp_pi), fl2 = eval_full_lin(bf_pi);
    if (fabs(fl1 - fl2) > 1e-6 * max(1.0, fabs(fl2))) {
      fprintf(stderr, "FAIL tc=%d: full linearized obj mismatch dp=%.10f bf=%.10f (base=%.10f)\n",
              tc, fl1, fl2, base_full_lin);
      return 1;
    }
    ++passed;
  }
  printf("UNIT TEST PASSED: %d/%d random small instances matched brute-force EXACTLY (windows, DAG, linearized opt, true cost)!\n", passed, passed);
  return 0;
}
'''

NEW_MAIN = r'''
int main(int argc, char** argv) {
  using namespace sol;
  G_START = Clock::now();
  if (argc >= 2 && strcmp(argv[1], "--unit-test") == 0) {
    return run_4c_unit_tests();
  }
  if (argc < 3) {
    fprintf(stderr, "Usage: %s --unit-test | %s <inst.in> <snap.out> [budget_sec=1.0] [seed=41]\n", argv[0], argv[0]);
    return 1;
  }
  const char* inst_path = argv[1];
  const char* snap_path = argv[2];
  double budget = argc >= 4 ? atof(argv[3]) : 1.0;
  u64 seed = argc >= 5 ? strtoull(argv[4], 0, 10) : 41ULL;

  if (!freopen(inst_path, "r", stdin)) { perror("freopen"); return 1; }
  static FastIn in;
  N = (int)in.i64n(); L0 = in.i64n(); B = in.i64n(); NW = (N + 63) >> 6; invB = 1.0 / B;
  for (int i = 0; i < N; ++i) {
    Q_i[i] = in.milli(); O[i] = in.i64n(); P[i] = in.i64n(); Pout[i] = in.i64n();
    Q_s += Q_i[i]; C0 += P[i] * L0 + Pout[i] * O[i]; totO += O[i]; totP += P[i];
  }
  U_s = Q_s + 100000LL * (N - 1);
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) S_mat[i][j] = in.milli();
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) R_mat[i][j] = (int16_t)in.milli();
  M = (int)in.i64n(); orig_edges.resize(M);
  for (int i = 0; i < M; ++i) { int u = (int)in.i64n() - 1, v = (int)in.i64n() - 1; orig_edges[i] = {u, v}; tout[u].push_back(v); tin[v].push_back(u); }
  for (int i = 0; i < N; ++i) { origL[i] = L[i] = (int)in.i64n(); origR[i] = R[i] = (int)in.i64n(); }

  Rng rng0(seed * 0x9E3779B97F4A7C15ULL ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);
  for (int i = 0; i < N; ++i) { zob[i] = rng0.u64n(); zob2[i] = rng0.u64n(); }
  iota(smith_ord, smith_ord + N, 0); sort(smith_ord, smith_ord + N, smith_less);
  i64 rev_smith_cost = 0;
  {
    i64 ctx = L0, rctx = L0; smith_cost = 0;
    for (int i = 0; i < N; ++i) {
      int u = smith_ord[i], v = smith_ord[N - 1 - i]; smith_rk[u] = i;
      smith_cost += P[u] * ctx + Pout[u] * O[u]; ctx += O[u];
      rev_smith_cost += P[v] * rctx + Pout[v] * O[v]; rctx += O[v];
    }
  }
  cost_matters = ((rev_smith_cost - smith_cost) * invB > 0.002) || (rev_smith_cost > B);
  propagate(false, 0.5);
  compute_cost_lb();
  i64 sw = 0; for (int i = 0; i < N; ++i) sw += R[i] - L[i] + 1;
  avg_win = (int)(sw / N); intervals_tight = (avg_win <= max(12, N / 5));
  no_win = true; for (int i = 0; i < N && no_win; ++i) if (origL[i] > 1 || origR[i] < N) no_win = false;
  no_constraints = !has_dag && no_win;
  if (has_dag) compute_sidney(elapsed_sec() + 0.5);
  else for (int i = 0; i < N; ++i) sidney_rk[i] = smith_rk[i];
  memcpy(sid_ord, has_dag ? topo.data() : smith_ord, sizeof(int) * N);
  compute_meet_cost();
  w_spread = 1.0;

  // Load snapshot permutation
  int snap_pi[MAXN + 2]; snap_pi[0] = snap_pi[N + 1] = N;
  FILE* sf = fopen(snap_path, "r");
  if (!sf) { perror("fopen snap"); return 1; }
  for (int k = 1; k <= N; ++k) { int v; if (fscanf(sf, "%d", &v) != 1) return 2; snap_pi[k] = v - 1; }
  fclose(sf);

  i64 g0, e0, c0; bool ok0 = false;
  if (!eval_orig(snap_pi, g0, e0, c0, ok0)) { fprintf(stderr, "Snapshot infeasible!\n"); return 3; }
  long double p0 = compute_pts(g0, e0, c0);
  has_best = true; copy_pi(best_pi.data(), snap_pi); best_G = g0; best_E = e0; best_cost = c0; best_pts = p0; best_fast = fast_obj(g0, e0, c0);
  rebuild_candidates(g_alpha(g0));

  auto run_method = [&](const char* name, int mode) {
    // Reset global best and state to exact snapshot
    has_best = true; copy_pi(best_pi.data(), snap_pi); best_G = g0; best_E = e0; best_cost = c0; best_pts = p0; best_fast = fast_obj(g0, e0, c0);
    State st; st.init(snap_pi);
    Rng r(seed ^ (u64)(mode * 0x9E3779B97F4A7C15ULL + 17));
    double t0 = elapsed_sec(), tcap = t0 + budget;
    int calls = 0, imps = 0;
    double alpha = g_alpha(st.G);
    while (elapsed_sec() < tcap) {
      ++calls;
      long double bp_before = best_pts;
      bool imp = false;
      if (mode == 0) imp = run_lns(st, false, tcap, r, true);
      else if (mode == 1) imp = try_4c_random(st, 6, alpha, tcap, r);
      else if (mode == 2) imp = try_4c_guided(st, 6, alpha, tcap, r);
      else if (mode == 3) imp = try_4c_guided(st, 8, alpha, tcap, r);
      if (imp && best_pts > bp_before + 1e-12L) { ++imps; alpha = g_alpha(st.G); }
    }
    double dt = elapsed_sec() - t0;
    printf("{\"method\":\"%s\",\"p0\":%.6Lf,\"p1\":%.6Lf,\"gain\":%.6Lf,\"imps\":%d,\"calls\":%d,\"dt\":%.3f}\n",
           name, p0, best_pts, best_pts - p0, imps, calls, dt);
  };

  run_method("old_lns", 0);
  run_method("dp4c_rand6", 1);
  run_method("dp4c_guid6", 2);
  run_method("dp4c_guid8", 3);
  return 0;
}
'''


def main():
    i_end = SRC.index("} // namespace sol")
    code = SRC[:i_end] + "\n" + DP_4C_CODE + "\n} // namespace sol\n" + NEW_MAIN
    (BIN / "dp_4c_bench.cpp").write_text(code)
    print("Generated tmp/v18_plan/bin/dp_4c_bench.cpp successfully.")


if __name__ == "__main__":
    main()
