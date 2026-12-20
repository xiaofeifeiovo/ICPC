#!/usr/bin/env python3
"""Generate v17_4c.cpp integrating Section 4C Joint Movable + Ordered Remainder DP into ILS LNS
(replacing gap-insert LNS, strictly within the same 4.35s budget and zero time taken from big SA).
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BIN = ROOT / "tmp" / "v18_plan" / "bin"
SRC = (ROOT / "solution_readable.cpp").read_text()

# Reuse DP core from mk_4c_proto.py logic, streamlined and fast for production evaluation
DP4C_INTEG = r'''
#ifndef DP4C_K
#define DP4C_K 6
#endif
#ifndef DP4C_GLOBAL
#define DP4C_GLOBAL 1
#endif
#ifndef DP4C_FRAC
#define DP4C_FRAC 0.45
#endif

struct JSeg {
  int l, r, len, first, last, sl, sr;
  i64 sO, sP;
};

static double dp4c_val[25 * 256 * 9];
static uint8_t dp4c_pr[25 * 256 * 9];

NOINL bool joint_seg_dp(State& st, int a, int b, const VP& ord_raw, const VP& mov_raw,
                        double alpha, double mu, double tcap, bool& ob, bool& id) {
  ob = id = false;
  int m = vsz(ord_raw), k = vsz(mov_raw);
  if (k < 1 || k > 8 || m < 0 || m > 24 || a < 1 || b > N || a > b || elapsed_sec() >= tcap) return false;
  JSeg Oseg[24], Mseg[8];
  static Bits o_nd[24], o_anc[24], m_nd[8], m_anc[8];
  int prefL[25]; i64 prefO[25];
  prefL[0] = 0; prefO[0] = 0; int tot_len = 0;
  for (int i = 0; i < m; ++i) {
    int x = ord_raw[i].first, y = ord_raw[i].second, ln = y - x + 1; tot_len += ln;
    Oseg[i] = {x, y, ln, st.pi[x], st.pi[y], a, b - ln + 1, st.pO[y] - st.pO[x - 1], st.pP[y] - st.pP[x - 1]};
    o_nd[i].reset(); o_anc[i].reset();
    for (int t = 0; t < ln; ++t) {
      int u = st.pi[x + t];
      Oseg[i].sl = max(Oseg[i].sl, L[u] - t); Oseg[i].sr = min(Oseg[i].sr, R[u] - t);
      o_nd[i].set(u); o_anc[i].orw(anc[u], NW);
    }
    if (Oseg[i].sl > Oseg[i].sr) return false;
    prefL[i + 1] = prefL[i] + ln; prefO[i + 1] = prefO[i] + Oseg[i].sO;
  }
  for (int r = 0; r < k; ++r) {
    int x = mov_raw[r].first, y = mov_raw[r].second, ln = y - x + 1; tot_len += ln;
    Mseg[r] = {x, y, ln, st.pi[x], st.pi[y], a, b - ln + 1, st.pO[y] - st.pO[x - 1], st.pP[y] - st.pP[x - 1]};
    m_nd[r].reset(); m_anc[r].reset();
    for (int t = 0; t < ln; ++t) {
      int u = st.pi[x + t];
      Mseg[r].sl = max(Mseg[r].sl, L[u] - t); Mseg[r].sr = min(Mseg[r].sr, R[u] - t);
      m_nd[r].set(u); m_anc[r].orw(anc[u], NW);
    }
    if (Mseg[r].sl > Mseg[r].sr) return false;
  }
  if (tot_len != b - a + 1) return false;

  int ord_need_mov[24] = {}, mov_need_mov[8] = {}, mov_need_ord[8] = {};
  if (has_dag) {
    for (int i = 0; i < m; ++i)
      for (int r = 0; r < k; ++r) if (m_nd[r].hit(o_anc[i], NW)) ord_need_mov[i] |= (1 << r);
    for (int r = 0; r < k; ++r) {
      for (int q = 0; q < k; ++q) if (q != r && m_nd[q].hit(m_anc[r], NW)) mov_need_mov[r] |= (1 << q);
      for (int i = 0; i < m; ++i) if (o_nd[i].hit(m_anc[r], NW)) mov_need_ord[r] = i + 1;
    }
  }
  int ord_slack[25]; ord_slack[m] = 1000000000;
  for (int i = m - 1; i >= 0; --i) ord_slack[i] = min(ord_slack[i + 1], Oseg[i].sr - prefL[i]);

  int S = 1 << k, K1 = k + 1;
  int mL[256]; i64 mO[256]; mL[0] = 0; mO[0] = 0;
  for (int mask = 1; mask < S; ++mask) {
    int lb = mask & -mask, r = __builtin_ctz(lb);
    mL[mask] = mL[mask ^ lb] + Mseg[r].len; mO[mask] = mO[mask ^ lb] + Mseg[r].sO;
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
  int tot = (m + 1) * S * K1;
  fill(dp4c_val, dp4c_val + tot, NF);
  dp4c_val[0] = 0.0;

  for (int j = 0; j <= m; ++j) {
    if ((j & 3) == 0 && elapsed_sec() >= tcap) return false;
    int jb = j * S * K1, jnb = (j + 1) * S * K1;
    int osl = j < m ? Oseg[j].sl : 0, osr = j < m ? Oseg[j].sr : 0, onm = j < m ? ord_need_mov[j] : 0;
    i64 osP = j < m ? Oseg[j].sP : 0;
    for (int mask = 0; mask < S; ++mask) {
      if (j == m && mask == S - 1) continue;
      if (a + mL[mask] > ord_slack[j]) continue;
      int p = a + prefL[j] + mL[mask], rm = (S - 1) ^ mask;
      bool dead = false;
      for (int x = rm; x; x &= x - 1) if (p > Mseg[__builtin_ctz(x)].sr) { dead = true; break; }
      if (dead) continue;
      const double* row = &dp4c_val[jb + mask * K1];
      int act[9], ac = 0;
      if (row[0] > NF * 0.5) act[ac++] = 0;
      for (int x = mask; x; x &= x - 1) { int t = __builtin_ctz(x) + 1; if (row[t] > NF * 0.5) act[ac++] = t; }
      if (!ac) continue;
      double H = (double)(prefO[j] + mO[mask]);
      if (j < m && p >= osl && p <= osr && (mask & onm) == onm) {
        double bv = NF; int bt = -1;
        for (int idx = 0; idx < ac; ++idx) { int t = act[idx]; double v = row[t] + (t == 0 ? e_oo[j] : e_mo[t - 1][j]); if (v > bv) { bv = v; bt = t; } }
        if (bt >= 0) { double nv = bv - mu * H * (double)osP; int ni = jnb + mask * K1; if (nv > dp4c_val[ni]) { dp4c_val[ni] = nv; dp4c_pr[ni] = (uint8_t)bt; } }
      }
      for (int x = rm; x; x &= x - 1) {
        int r = __builtin_ctz(x);
        if (p < Mseg[r].sl || p > Mseg[r].sr || j < mov_need_ord[r] || (mask & mov_need_mov[r]) != mov_need_mov[r]) continue;
        double bv = NF; int bt = -1;
        for (int idx = 0; idx < ac; ++idx) { int t = act[idx]; double v = row[t] + (t == 0 ? e_om[j][r] : e_mm[t - 1][r]); if (v > bv) { bv = v; bt = t; } }
        if (bt >= 0) { double nv = bv - mu * H * (double)Mseg[r].sP; int ni = jb + (mask | (1 << r)) * K1 + (r + 1); if (nv > dp4c_val[ni]) { dp4c_val[ni] = nv; dp4c_pr[ni] = (uint8_t)bt; } }
      }
    }
  }
  int fb = (m * S + (S - 1)) * K1;
  double bv = NF; int bt = -1;
  for (int t = 0; t <= k; ++t) {
    if (dp4c_val[fb + t] <= NF * 0.5 || (t == 0 && m == 0)) continue;
    double v = dp4c_val[fb + t] + (t == 0 ? e_end_o : e_end_m[t - 1]);
    if (v > bv) { bv = v; bt = t; }
  }
  if (bt < 0) return false;
  pair<int, int> seq[32]; int nseq = m + k, cj = m, cm = S - 1, ct = bt;
  for (int s = nseq - 1; s >= 0; --s) {
    uint8_t pt = dp4c_pr[(cj * S + cm) * K1 + ct];
    if (ct == 0) { seq[s] = {0, cj - 1}; --cj; }
    else { seq[s] = {1, ct - 1}; cm ^= (1 << (ct - 1)); }
    ct = (int)pt;
  }
  static int cpi[MAXN + 2]; copy_pi(cpi, st.pi); int po = a;
  for (int s = 0; s < nseq; ++s) {
    const JSeg& sg = seq[s].first ? Mseg[seq[s].second] : Oseg[seq[s].second];
    for (int q = sg.l; q <= sg.r; ++q) cpi[po++] = st.pi[q];
  }
  bool same = true; for (int q = a; q <= b; ++q) if (cpi[q] != st.pi[q]) { same = false; break; }
  if (same) { id = true; return false; }
  i64 g, e, c; bool ok; eval_orig(cpi, g, e, c, ok);
  if (!ok) return false;
  if (c > B) { ob = true; return false; }
  if (st.cost <= B && !better_val(g, e, c, st.G, st.E, st.cost)) return false;
  memcpy(st.pi + a, cpi + a, sizeof(int) * (b - a + 1));
  st.commit(g - st.G, e - st.E, c - st.cost, a, b);
  try_st(st);
  return true;
}

NOINL bool lns_joint_dp(State& st, double& alpha, double tcap, Rng& rng, bool thorough) {
  if (N < 12 || dense_pins || elapsed_sec() >= tcap) return false;
  bool any = false;
  int K = DP4C_K, max_trials = thorough ? 2500 : 150;
  VPD bad_e; bad_e.reserve(N - 1);
  auto rebuild_bad = [&]() {
    bad_e.clear();
    for (int p = 1; p < N; ++p) {
      int u = st.pi[p], v = st.pi[p + 1];
      if (is_pinned[u] && is_pinned[v]) continue;
      double sc = e_val(u, v, alpha) - 1.5e-6 * R_mat[u][v];
      double alt = 0.0;
      if (cand_out_cnt[u] > 0 && cand_out[u][0] != v) alt += max(0.0, e_val(u, cand_out[u][0], alpha) - e_val(u, v, alpha));
      if (cand_in_cnt[v] > 0 && cand_in[v][0] != u) alt += max(0.0, e_val(cand_in[v][0], v, alpha) - e_val(u, v, alpha));
      bad_e.emplace_back(sc - 0.8 * alt, p);
    }
    if (!bad_e.empty()) topk(bad_e, min(vsz(bad_e), 28), true);
  };
  rebuild_bad();
  if (bad_e.empty()) return false;
  static bool used[MAXN + 2];
  for (int tr = 0; tr < max_trials && elapsed_sec() < tcap; ++tr) {
    int top_n = min(vsz(bad_e), 24);
    int seed_p = bad_e[rng.ri(min(top_n, 12))].second;
    int a, b;
    if (DP4C_GLOBAL && (tr % 3 == 0)) {
      a = 1; b = N;
    } else {
      int span = no_constraints ? min(N, 120) : min(N, max(28, min(140, avg_win)));
      a = max(1, seed_p - span / 2); b = min(N, a + span - 1); a = max(1, b - span + 1);
    }
    VP mov; VI extra_cuts;
    memset(used + a, 0, sizeof(bool) * (b - a + 1));
    auto add_mov = [&](int center) -> bool {
      if (vsz(mov) >= K) return false;
      int len = rng.rr(1, 4), x = max(a, center - rng.ri(len)), y = min(b, x + len - 1);
      x = max(a, y - len + 1);
      for (int q = x; q <= y; ++q) if (used[q] || is_pinned[st.pi[q]]) return false;
      for (int q = x; q <= y; ++q) used[q] = true;
      mov.emplace_back(x, y); return true;
    };
    add_mov(rng.ri(2) ? seed_p : min(b, seed_p + 1));
    VI fr = {seed_p, min(b, seed_p + 1)};
    for (int fi = 0; fi < vsz(fr) && vsz(mov) < K; ++fi) {
      int p = fr[fi]; if (p < a || p > b) continue;
      int u = st.pi[p];
      for (int j = 0; j < min(6, cand_out_cnt[u]) && vsz(mov) < K; ++j) {
        int q = st.pos[cand_out[u][j]]; if (q < a || q > b) continue;
        if (q > a) extra_cuts.push_back(q - 1);
        if (rng.ri(100) < 45 && add_mov(q)) fr.push_back(q);
      }
      for (int j = 0; j < min(6, cand_in_cnt[u]) && vsz(mov) < K; ++j) {
        int q = st.pos[cand_in[u][j]]; if (q < a || q > b) continue;
        if (q < b) extra_cuts.push_back(q);
        if (rng.ri(100) < 45 && add_mov(q)) fr.push_back(q);
      }
    }
    for (int i = 0; i < top_n && vsz(mov) < K; ++i) {
      int p = bad_e[i].second;
      if (p >= a && p <= b && rng.ri(2)) add_mov(rng.ri(2) ? p : min(b, p + 1));
    }
    for (int z = 0; z < 20 && vsz(mov) < K; ++z) add_mov(rng.rr(a, b));
    for (auto [x, y] : mov) {
      int uh = st.pi[x], ut = st.pi[y];
      for (int j = 0; j < min(4, cand_in_cnt[uh]); ++j) { int q = st.pos[cand_in[uh][j]]; if (q >= a && q < b) extra_cuts.push_back(q); }
      for (int j = 0; j < min(4, cand_out_cnt[ut]); ++j) { int q = st.pos[cand_out[ut][j]]; if (q > a && q <= b) extra_cuts.push_back(q - 1); }
    }
    sort(mov.begin(), mov.end());
    VP mv, gaps, ord;
    for (auto [x, y] : mov) { if (mv.empty() || x > mv.back().second) mv.emplace_back(x, y); }
    if (mv.empty()) continue;
    int cur = a;
    for (auto [x, y] : mv) { if (cur < x) gaps.emplace_back(cur, x - 1); cur = y + 1; }
    if (cur <= b) gaps.emplace_back(cur, b);
    if (vsz(gaps) > 24) continue;
    int room = 24 - vsz(gaps);
    VI cuts;
    for (int p : extra_cuts) {
      if (p < a || p >= b) continue;
      bool ig = false; for (auto [gl, gr] : gaps) if (p >= gl && p < gr) { ig = true; break; }
      if (ig && find(cuts.begin(), cuts.end(), p) == cuts.end()) { cuts.push_back(p); if (vsz(cuts) >= room) break; }
    }
    sort(cuts.begin(), cuts.end());
    for (auto [gl, gr] : gaps) { int c = gl; for (int p : cuts) if (p >= c && p < gr) { ord.emplace_back(c, p); c = p + 1; } ord.emplace_back(c, gr); }
    bool ob = false, id = false;
    bool imp = joint_seg_dp(st, a, b, ord, mv, alpha, invB, tcap, ob, id);
    if (!imp && ob && elapsed_sec() < tcap)
      imp = joint_seg_dp(st, a, b, ord, mv, alpha, max(cur_mu() * 1.5, invB * 3.5), tcap, ob, id);
    if (imp) { any = true; alpha = g_alpha(st.G); rebuild_bad(); }
  }
  return any;
}
'''


def remove_func(src: str, sig: str) -> str:
    i = src.index(sig)
    i = src.rindex("\n", 0, i) + 1
    j = src.index("{", i)
    d = 0
    while True:
        if src[j] == "{": d += 1
        elif src[j] == "}":
            d -= 1
            if d == 0: break
        j += 1
    return src[:i] + src[j + 2:]


def main():
    code = SRC
    old_seed = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
    new_seed = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'
    assert old_seed in code
    code = code.replace(old_seed, new_seed, 1)

    # Remove gap-insert to reclaim byte budget (and cleanly swap in 4C DP)
    code = remove_func(code, "NOINL int select_indep_blks(")
    code = remove_func(code, "NOINL bool hungarian_gap_insert(State& st, const VP& rw")
    code = remove_func(code, "NOINL bool lns_gap_insert(")
    code = code.replace("bool hungarian_gap_insert(State& st, const VP& blks, double alpha, double mu, bool pc, double mix, double tcap);\n", "", 1)

    # Insert DP4C_INTEG right before run_lns
    rl_anchor = "NOINL bool run_lns(State& st, bool pc, double tcap, Rng& rng, bool thorough) {"
    assert rl_anchor in code
    code = code.replace(rl_anchor, DP4C_INTEG + "\n" + rl_anchor, 1)

    old_call = "  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;\n"
    new_call = "  if (!pc && has_ew() && elapsed_sec() < tcap && lns_joint_dp(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * (double)DP4C_FRAC), rng, thorough)) any = true;\n"
    assert old_call in code
    code = code.replace(old_call, new_call, 1)

    (BIN / "v17_4c.cpp").write_text(code)
    print("Generated tmp/v18_plan/bin/v17_4c.cpp successfully.")


if __name__ == "__main__":
    main()
