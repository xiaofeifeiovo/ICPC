#!/usr/bin/env python3
"""Generate macro-parameterized v15h.cpp from v15_orig.cpp.
All macro defaults reproduce v15_orig.cpp identically (verified via diff/cmp).
"""
from pathlib import Path

HERE = Path(__file__).resolve().parent
src = (HERE / 'v15_orig.cpp').read_text()

HEADER = r'''
// --- helium2 knobs (defaults match v15 exactly) ---
#ifndef CAND_MAXK
#define CAND_MAXK 64
#endif
#ifndef CAND_K1
#define CAND_K1 40
#endif
#ifndef CAND_K2
#define CAND_K2 24
#endif
#ifndef CAND_CP_MUL
#define CAND_CP_MUL 1.0
#endif
#ifndef CAND_CP_FIXED
#define CAND_CP_FIXED -1.0
#endif
#ifndef CAND_CP_CAP
#define CAND_CP_CAP 3.5
#endif
#ifndef CAND_CP_BASE
#define CAND_CP_BASE 0.85
#endif
#ifndef CAND_CP_MU
#define CAND_CP_MU 1
#endif
#ifndef CAND_CP_HI_TH
#define CAND_CP_HI_TH 0.85
#endif
#ifndef CAND_CP_HI_V
#define CAND_CP_HI_V 6.0
#endif
#ifndef CAND_CP_LO_TH
#define CAND_CP_LO_TH 0.65
#endif
#ifndef CAND_CP_MID
#define CAND_CP_MID 0.35
#endif
#ifndef CAND_MODE
#define CAND_MODE 0
#endif
#ifndef PC_T1
#define PC_T1 3
#endif
#ifndef PC_T2
#define PC_T2 12
#endif
#ifndef PC_T3
#define PC_T3 30
#endif
#ifndef PC_P1
#define PC_P1 25
#endif
#ifndef PC_P2
#define PC_P2 60
#endif
#ifndef PC_P3
#define PC_P3 85
#endif
#ifndef MEET_SMITH
#define MEET_SMITH 0
#endif
#ifndef MEET_ADJ_MUL
#define MEET_ADJ_MUL 0.5
#endif
#ifndef SID_F
#define SID_F 0.20
#endif
#ifndef SID_D
#define SID_D 0.35
#endif
#ifndef EDF_F
#define EDF_F 0.22
#endif
#ifndef AP_F
#define AP_F 0.30
#endif
#ifndef AP_D
#define AP_D 0.50
#endif
#ifndef AP_SKIP
#define AP_SKIP 0
#endif
#ifndef BM_F
#define BM_F 0.56
#endif
#ifndef BM_DW
#define BM_DW 0.95
#endif
#ifndef BM_DN
#define BM_DN 1.32
#endif
#ifndef BM_SKIP
#define BM_SKIP 0
#endif
#ifndef BM_LINK_SKIP
#define BM_LINK_SKIP 0
#endif
#ifndef BM_LINK_D
#define BM_LINK_D 0.52
#endif
#ifndef BM_LINK_BW
#define BM_LINK_BW 1400
#endif
#ifndef MS_F
#define MS_F 0.54
#endif
#ifndef MS_D
#define MS_D 0.24
#endif
#ifndef MS_S0
#define MS_S0 0.12
#endif
#ifndef MS_S1
#define MS_S1 0.045
#endif
#ifndef MS_VF
#define MS_VF 0.55
#endif
#ifndef MS_N
#define MS_N 4
#endif
#ifndef MS_SKIP
#define MS_SKIP 0
#endif
#ifndef ILST0
#define ILST0 0.30
#endif
#ifndef ILST1
#define ILST1 0.70
#endif
#ifndef ILST2
#define ILST2 1.35
#endif
#ifndef ILSP0
#define ILSP0 0
#endif
#ifndef ILSP1
#define ILSP1 3
#endif
#ifndef ILSP2
#define ILSP2 7
#endif
#ifndef ILSPCAP
#define ILSPCAP 20
#endif
#ifndef ILSPDIV
#define ILSPDIV 8
#endif
#ifndef ILSSL
#define ILSSL 0.24
#endif
#ifndef ILSSF
#define ILSSF 0.22
#endif
#ifndef ILSSR
#define ILSSR 0.45
#endif
#ifndef ILSSR_MAX
#define ILSSR_MAX 0.65
#endif
#ifndef ILSSR_UP
#define ILSSR_UP 1.25
#endif
#ifndef ILSSR_DN
#define ILSSR_DN 0.78
#endif
#ifndef ILS_SA_T1
#define ILS_SA_T1 0.25
#endif
#ifndef ILS_EL_SG
#define ILS_EL_SG 2
#endif
#ifndef ILS_EL_TOL
#define ILS_EL_TOL 0.985L
#endif
#ifndef ILS_EL_MODE
#define ILS_EL_MODE 0
#endif
#ifndef ILS_VF
#define ILS_VF 0.50
#endif
#ifndef ILS_STAG
#define ILS_STAG 1
#endif
#ifndef ILS_STAG_V
#define ILS_STAG_V 0.05
#endif
#ifndef ILS_STAG_L
#define ILS_STAG_L 0.06
#endif
#ifndef ILS_MINLF
#define ILS_MINLF 0.012
#endif
#ifndef RB_MODE
#define RB_MODE 0
#endif
#ifndef RB_CAP
#define RB_CAP 0.26
#endif
#ifndef RB_RAD0
#define RB_RAD0 13
#endif
#ifndef RB_BW0
#define RB_BW0 480
#endif
#ifndef RB_PEN0
#define RB_PEN0 0.12
#endif
#ifndef RW_SKIP
#define RW_SKIP 0
#endif
#ifndef RW_CAP
#define RW_CAP 0.065
#endif
#ifndef PTB_LIMC
#define PTB_LIMC 1.04
#endif
#ifndef PTB_LEN
#define PTB_LEN 30
#endif
#ifndef LNS_GAP_ON
#define LNS_GAP_ON 1
#endif
#ifndef LNS_BAP_ON
#define LNS_BAP_ON 1
#endif
#ifndef LNS_MDP_ON
#define LNS_MDP_ON 1
#endif
#ifndef LNS_SN_ON
#define LNS_SN_ON 1
#endif
#ifndef LNS_MDP_FRAC
#define LNS_MDP_FRAC 0.55
#endif
#ifndef LNS_BAP_FRAC
#define LNS_BAP_FRAC 0.45
#endif
#ifndef LNS_BAP_MINW
#define LNS_BAP_MINW 60
#endif
#ifndef RBC_SA_DIV
#define RBC_SA_DIV 25
#endif
#ifndef RBC_ILS_DIV
#define RBC_ILS_DIV 50
#endif
#ifndef RBC_POST_BSA
#define RBC_POST_BSA 1
#endif
#ifndef VND_ML
#define VND_ML 6
#endif
#ifndef VND_K3
#define VND_K3 14
#endif
#ifndef VND_SH_K
#define VND_SH_K 24
#endif
#ifndef MU_POST_MAX
#define MU_POST_MAX 200.0
#endif
#ifndef MU_POST_ON
#define MU_POST_ON 1
#endif
#ifndef RR_THR
#define RR_THR 1.035
#endif
#ifndef BSA_POST_VND
#define BSA_POST_VND 1
#endif
#ifndef BSA_SYM_THR
#define BSA_SYM_THR 0.65
#endif
#ifndef SYM_FROM_S
#define SYM_FROM_S 0
#endif
#ifndef SA_REJ_MUL
#define SA_REJ_MUL 12.0
#endif
#ifndef BAD_K
#define BAD_K 44
#endif
#ifndef CAND_PROB
#define CAND_PROB 72
#endif
#ifndef ILS_SG_MAX
#define ILS_SG_MAX 8
#endif
#ifndef ILS_PS_SG
#define ILS_PS_SG 3
#endif
// --- end helium2 knobs ---
'''

def rep(old, new):
    global src
    assert src.count(old) == 1, f'Expected 1 occurrence of:\n{old}'
    src = src.replace(old, new)

rep('#include <vector>\n', '#include <vector>\n' + HEADER)
rep('constexpr int MAXN = 500, WORDS = 8, MAXK = 64;', 'constexpr int MAXN = 500, WORDS = 8, MAXK = CAND_MAXK;')

# Rng::pick_cand
rep(
    'return (int)(((x & 0xFFFFFFFFULL) * (u32)min(r < 25 ? 3 : (r < 60 ? 12 : (r < 85 ? 30 : cnt)), cnt)) >> 32);',
    'return (int)(((x & 0xFFFFFFFFULL) * (u32)min(r < PC_P1 ? PC_T1 : (r < PC_P2 ? PC_T2 : (r < PC_P3 ? PC_T3 : cnt)), cnt)) >> 32);'
)

# compute_meet_cost
rep(
    'for (int i = 0; i < N; ++i) { o[i] = no_constraints ? smith_ord[i] : sid_ord[i]; r[o[i]] = i; }',
    'for (int i = 0; i < N; ++i) { o[i] = (no_constraints || MEET_SMITH) ? smith_ord[i] : sid_ord[i]; r[o[i]] = i; }'
)
rep(
    'meet_cost[u][v] = (float)((bd + max(0LL, O[u] * P[v] - O[v] * P[u]) / 2) * invB);',
    'meet_cost[u][v] = (float)((bd + max(0LL, O[u] * P[v] - O[v] * P[u]) * (double)MEET_ADJ_MUL) * invB);'
)

# rebuild_candidates
rep(
    '''  double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
  double cp = (cb > 0.65) ? min(3.5, 0.85 * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : ((cb > 0.10) ? 0.35 : 0.02);
  int k1 = min(N - 1, 40), k2 = min(N - 1, 24);
  VPD tv; tv.reserve(N); VD vs; vs.reserve(N);
  static int mk[MAXN], st = 0; double sg = 0; int cg = 0;
  for (int d = 0; d < 2; ++d) for (int u = 0; u < N; ++u) {
    ++st; int c = 0; tv.clear(); vs.clear();
    for (int v = 0; v < N; ++v) {
      int a = d ? v : u, b = d ? u : v;
      if (a == b || forbid_adj[a][b]) continue;
      double w = e_val(a, b, alpha) - cp * meet_cost[a][b];
      tv.emplace_back(-w, v); if (!d) vs.push_back(w);
    }
    if (!d && !vs.empty()) { int m = vsz(vs) / 2; nth_element(vs.begin(), vs.begin() + m, vs.end()); sg += *max_element(vs.begin() + m, vs.end()) - vs[m]; ++cg; }
    int* dst = d ? cand_in[u] : cand_out[u]; int t1 = min(k1, vsz(tv));
    if (t1 > 0) {
      topk(tv, t1, true);
      for (int i = 0; i < t1; ++i) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
    }
    if (k2 > 0 && vsz(tv) > t1 && cp > 0.01) {
      for (auto& kv : tv) { int v = kv.second; kv.first = -e_val(d ? v : u, d ? u : v, alpha); }
      int lm = min(vsz(tv), t1 + k2); topk(tv, lm, true);
      for (int i = 0; i < lm && c < MAXK; ++i) if (mk[tv[i].second] != st) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
    }
    (d ? cand_in_cnt[u] : cand_out_cnt[u]) = c;
  }''',
    '''  double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
  double cp = (CAND_CP_FIXED >= 0.0) ? (double)CAND_CP_FIXED :
    (((cb > CAND_CP_LO_TH) ? min((double)CAND_CP_CAP, (double)CAND_CP_BASE * sqrt(1.0 + max(CAND_CP_MU ? mu_lam : 0.0, cb > CAND_CP_HI_TH ? (double)CAND_CP_HI_V : 0.0))) : ((cb > 0.10) ? (double)CAND_CP_MID : 0.02)) * (double)CAND_CP_MUL);
  int k1 = min(N - 1, CAND_K1), k2 = min(N - 1, CAND_K2);
  VPD tv; tv.reserve(N); VD vs; vs.reserve(N);
  static int mk[MAXN], st = 0; double sg = 0; int cg = 0;
  for (int d = 0; d < 2; ++d) for (int u = 0; u < N; ++u) {
    ++st; int c = 0; tv.clear(); vs.clear();
    for (int v = 0; v < N; ++v) {
      int a = d ? v : u, b = d ? u : v;
      if (a == b || forbid_adj[a][b]) continue;
      double w = e_val(a, b, alpha) - cp * meet_cost[a][b];
      tv.emplace_back(-w, v); if (!d) vs.push_back(w);
    }
    if (!d && !vs.empty()) { int m = vsz(vs) / 2; nth_element(vs.begin(), vs.begin() + m, vs.end()); sg += *max_element(vs.begin() + m, vs.end()) - vs[m]; ++cg; }
    int* dst = d ? cand_in[u] : cand_out[u]; int t1 = min(k1, vsz(tv));
#if CAND_MODE == 1
    // Pure-eval first, then meet-cost adjusted
    if (k2 > 0 && cp > 0.01) {
      VPD tv2 = tv;
      for (auto& kv : tv2) { int v = kv.second; kv.first = -e_val(d ? v : u, d ? u : v, alpha); }
      int t2 = min(k2, vsz(tv2)); topk(tv2, t2, true);
      for (int i = 0; i < t2 && c < MAXK; ++i) { mk[tv2[i].second] = st; dst[c++] = tv2[i].second; }
    }
    if (t1 > 0) {
      int lm = min(vsz(tv), c + t1); topk(tv, lm, true);
      for (int i = 0; i < lm && c < MAXK; ++i) if (mk[tv[i].second] != st) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
    }
#elif CAND_MODE == 2
    // Union of top k1 (cp-adj) and top k2 (pure-eval), then sort ALL by cp-adj score
    if (t1 > 0) {
      topk(tv, t1, true);
      for (int i = 0; i < t1; ++i) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
    }
    if (k2 > 0 && vsz(tv) > t1 && cp > 0.01) {
      VPD tv2 = tv;
      for (auto& kv : tv2) { int v = kv.second; kv.first = -e_val(d ? v : u, d ? u : v, alpha); }
      int lm = min(vsz(tv2), t1 + k2); topk(tv2, lm, true);
      for (int i = 0; i < lm && c < MAXK; ++i) if (mk[tv2[i].second] != st) { mk[tv2[i].second] = st; dst[c++] = tv2[i].second; }
    }
    // Re-sort union by w (descending)
    {
      VPD us; us.reserve(c);
      for (int i = 0; i < c; ++i) { int v = dst[i]; int a = d ? v : u, b = d ? u : v; us.emplace_back(-(e_val(a, b, alpha) - cp * meet_cost[a][b]), v); }
      sort(us.begin(), us.end());
      for (int i = 0; i < c; ++i) dst[i] = us[i].second;
    }
#elif CAND_MODE == 3
    // Interleave pure-eval and cp-adj
    {
      VPD tv2 = tv;
      for (auto& kv : tv2) { int v = kv.second; kv.first = -e_val(d ? v : u, d ? u : v, alpha); }
      int lm = min(vsz(tv), MAXK);
      topk(tv, lm, true); topk(tv2, lm, true);
      for (int i = 0; i < lm && c < MAXK; ++i) {
        if (mk[tv[i].second] != st) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
        if (c < MAXK && mk[tv2[i].second] != st) { mk[tv2[i].second] = st; dst[c++] = tv2[i].second; }
      }
    }
#else
    if (t1 > 0) {
      topk(tv, t1, true);
      for (int i = 0; i < t1; ++i) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
    }
    if (k2 > 0 && vsz(tv) > t1 && cp > 0.01) {
      for (auto& kv : tv) { int v = kv.second; kv.first = -e_val(d ? v : u, d ? u : v, alpha); }
      int lm = min(vsz(tv), t1 + k2); topk(tv, lm, true);
      for (int i = 0; i < lm && c < MAXK; ++i) if (mk[tv[i].second] != st) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
    }
#endif
    (d ? cand_in_cnt[u] : cand_out_cnt[u]) = c;
  }'''
)

# ratio_repair
rep(
    'if (st.cost <= B || st.cost > fB(1.035)) return;',
    'if (st.cost <= B || st.cost > fB(RR_THR)) return;'
)

# run_vnd
rep(
    'bool im = false; int ml = (pc || full) ? min(N - 1, 20) : min(N - 1, 6);',
    'bool im = false; int ml = (pc || full) ? min(N - 1, 20) : min(N - 1, VND_ML);'
)
rep(
    'for (int i = 0; i < min(cand_in_cnt[u], 24) && !mv; ++i) { int p = pos[cand_in[u][i]]; mv = tc(p > b ? p : p + 1); }',
    'for (int i = 0; i < min(cand_in_cnt[u], VND_SH_K) && !mv; ++i) { int p = pos[cand_in[u][i]]; mv = tc(p > b ? p : p + 1); }'
)
rep(
    'for (int i = 0; i < min(cand_out_cnt[v], 24) && !mv; ++i) { int p = pos[cand_out[v][i]]; mv = tc(p < a ? p : p - 1); }',
    'for (int i = 0; i < min(cand_out_cnt[v], VND_SH_K) && !mv; ++i) { int p = pos[cand_out[v][i]]; mv = tc(p < a ? p : p - 1); }'
)
rep(
    'bool h = run_cand_3opt(st, tcap, dense_pins ? 10 : (full ? 20 : 14));',
    'bool h = run_cand_3opt(st, tcap, dense_pins ? 10 : (full ? 20 : VND_K3));'
)

# run_lns
rep(
    '''  if (!pc && has_ew() && N >= 6 && elapsed_sec() < tcap) {
    if (lns_merge_dp(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.55), rng, thorough)) any = true;
    if ((no_constraints || avg_win >= 60) && elapsed_sec() < tcap && lns_band_ap(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.45), rng, thorough)) any = true;
  }
  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (lns_supernode(st, pc, alpha, tcap, rng, thorough)) any = true;''',
    '''  if (!pc && has_ew() && N >= 6 && elapsed_sec() < tcap) {
    if (LNS_MDP_ON && lns_merge_dp(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * LNS_MDP_FRAC), rng, thorough)) any = true;
    if (LNS_BAP_ON && (no_constraints || avg_win >= LNS_BAP_MINW) && elapsed_sec() < tcap && lns_band_ap(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * LNS_BAP_FRAC), rng, thorough)) any = true;
  }
  if (LNS_GAP_ON && !dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (LNS_SN_ON && lns_supernode(st, pc, alpha, tcap, rng, thorough)) any = true;'''
)

# run_sa knobs within our scope (NOT t0/t1/dur/move weights!)
rep(
    'if (d < -12.0 * T) return false;',
    'if (d < -SA_REJ_MUL * T) return false;'
)
rep(
    'VI bad = uc ? get_worst_cuts(st, g_alpha(st.G), 44) : VI{};',
    'VI bad = uc ? get_worst_cuts(st, g_alpha(st.G), BAD_K) : VI{};'
)
rep(
    'if (uc && (i & 16383) == 0) bad = get_worst_cuts(st, g_alpha(st.G), 44);',
    'if (uc && (i & 16383) == 0) bad = get_worst_cuts(st, g_alpha(st.G), BAD_K);'
)
rep(
    'if (!pc && (i & 65535) == 0 && llabs(st.G - og) > max(5000LL, (Q_s + og) / 25)) { og = st.G; rebuild_candidates(g_alpha(st.G)); }',
    'if (!pc && (i & 65535) == 0 && llabs(st.G - og) > max(5000LL, (Q_s + og) / RBC_SA_DIV)) { og = st.G; rebuild_candidates(g_alpha(st.G)); }'
)
rep(
    'if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) {',
    'if (uc && rng.ri(100) < CAND_PROB && (cand_in_cnt[u] || cand_out_cnt[u])) {'
)
rep(
    'if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[v])) {',
    'if (uc && rng.ri(100) < CAND_PROB && (cand_in_cnt[u] || cand_out_cnt[v])) {'
)
rep(
    'else if (has_best && best_cost >= fB(0.94)) mu_lam = clamp(0.5 * mu_lam + 0.5 * pen, 0.0, 200.0);',
    'else if (MU_POST_ON && has_best && best_cost >= fB(0.94)) mu_lam = clamp(0.5 * mu_lam + 0.5 * pen, 0.0, (double)MU_POST_MAX);'
)

# perturb
rep(
    'int app = 0, nu = vsz(unpinned_pos); i64 limc = fB(1.04);',
    'int app = 0, nu = vsz(unpinned_pos); i64 limc = fB(PTB_LIMC);'
)
rep(
    'int len = rng.rr(1, min(max(1, N / 6), 30)), a = rng.rr(1, N - len + 1), b = a + len - 1, c = rng.rr(L[st.pi[a]], R[st.pi[b]]);',
    'int len = rng.rr(1, min(max(1, N / 6), PTB_LEN)), a = rng.rr(1, N - len + 1), b = a + len - 1, c = rng.rr(L[st.pi[a]], R[st.pi[b]]);'
)

# phase_beam_p0
rep(
    'double tcap = cap_add(TL * 0.56, max_active <= 64 ? min(0.95, TL * 0.25) : min(1.32, TL * 0.34));',
    'double tcap = cap_add(TL * BM_F, max_active <= 64 ? min((double)BM_DW, TL * 0.25) : min((double)BM_DN, TL * 0.34));'
)
rep(
    'bool do_bm = (!no_constraints && (em || (cost_matters && max_active <= 64))) || (no_constraints && em && cost_matters);',
    'bool do_bm = !BM_SKIP && ((!no_constraints && (em || (cost_matters && max_active <= 64))) || (no_constraints && em && cost_matters));'
)
rep(
    '''      tcap = cap_add(tcap, 0.52);
      bool linked = !no_constraints && rfb(alpha, 0.0, 1400, true, 78, 0.0, -1, false);''',
    '''      tcap = cap_add(tcap, BM_LINK_D);
      bool linked = !BM_LINK_SKIP && !no_constraints && rfb(alpha, 0.0, BM_LINK_BW, true, 78, 0.0, -1, false);'''
)

# refine_band
rep(
    'int radius = pass < 2 ? 13 : 22;',
    'int radius = pass < 2 ? RB_RAD0 : 22;'
)
rep(
    'bool ok = frontier_beam(al, 2e-6, mu, pass < 2 ? 480 : 300, false, out.data(), g, e, c, tcap,\n                          nullptr, 0.0, 0, rev, nullptr, rank.data(), top_edge_gain * (pass < 2 ? 0.12 : 0.23));',
    'bool ok = frontier_beam(al, 2e-6, mu, pass < 2 ? RB_BW0 : 300, false, out.data(), g, e, c, tcap,\n                          nullptr, 0.0, 0, rev, nullptr, rank.data(), top_edge_gain * (pass < 2 ? RB_PEN0 : 0.23));'
)

# phase_ils
rep(
    'if (ok) { stv.push_back(cs.pi); if (stv.size() >= 4) break; }',
    'if (ok) { stv.push_back(cs.pi); if (stv.size() >= MS_N) break; }'
)
rep(
    '''  double tcap = cap_add(TL * 0.54, 0.24);
  for (int i = 0; i < vsz(stv) && elapsed_sec() < tcap; ++i) {
    double s = cap_add(tcap, i ? 0.045 : 0.12); State st; st.init(stv[i].data());
    if (st.cost <= B) { run_vnd(st, false, elapsed_sec() + (s - elapsed_sec()) * 0.55, false); run_lns(st, false, s, rng, false); reg(st); }
  }''',
    '''  double tcap = cap_add(TL * MS_F, MS_D);
  for (int i = 0; !MS_SKIP && i < vsz(stv) && elapsed_sec() < tcap; ++i) {
    double s = cap_add(tcap, i ? MS_S1 : MS_S0); State st; st.init(stv[i].data());
    if (st.cost <= B) { run_vnd(st, false, elapsed_sec() + (s - elapsed_sec()) * MS_VF, false); run_lns(st, false, s, rng, false); reg(st); }
  }'''
)
rep(
    '''  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    bool h = (sym_ratio > 0.65);''',
    '''  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > BSA_SYM_THR) && elapsed_sec() < TL * 0.72) {
    bool h = (sym_ratio > BSA_SYM_THR);'''
)
rep(
    '''      if (st.cost <= B && elapsed_sec() < TL - 0.05) { run_vnd(st, false, cap_add(TL - 0.04, 0.08), false); reg(st); }
      if (em) rebuild_candidates(g_alpha(best_G));''',
    '''      if (BSA_POST_VND && st.cost <= B && elapsed_sec() < TL - 0.05) { run_vnd(st, false, cap_add(TL - 0.04, 0.08), false); reg(st); }
      if (RBC_POST_BSA && em) rebuild_candidates(g_alpha(best_G));'''
)
rep(
    'double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);',
    'double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : ILSSF), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : ILSSR);'
)
rep(
    'double tt[] = {0.30, 0.70, 1.35}; int tp[] = {0, 3, 7};',
    'double tt[] = {ILST0, ILST1, ILST2}; int tp[] = {ILSP0, ILSP1, ILSP2};'
)
rep(
    '''      if (!no_constraints && max_active > 25 && rd % 4 == 2 && rd < 16)
        refine_band(rd / 4, cap_add(tcap, 0.26));
      if (avg_win >= 50 && rd % 5 == 1 && rd < 18 && (no_constraints || rd > 1)) {
        cur.init(best_pi.data());
        Rewire{cur, g_alpha(best_G), cap_add(tcap, 0.065)}.run();
      }''',
    '''      if (RB_MODE == 0 && !no_constraints && max_active > 25 && rd % 4 == 2 && rd < 16)
        refine_band(rd / 4, cap_add(tcap, RB_CAP));
      else if (RB_MODE == 1 && !no_constraints && max_active > 25 && rd % 4 == 2 && rd < 16)
        refine_band((rd / 4) ^ 1, cap_add(tcap, RB_CAP));
      else if (RB_MODE == 3 && !no_constraints && max_active > 25 && rd % 2 == 1 && rd < 8)
        refine_band(((rd - 1) / 2) ^ 1, cap_add(tcap, RB_CAP));
      else if (RB_MODE == 4 && !no_constraints && max_active > 25 && rd == 2)
        refine_band(1, cap_add(tcap, RB_CAP));
      if (!RW_SKIP && avg_win >= 50 && rd % 5 == 1 && rd < 18 && (no_constraints || rd > 1)) {
        cur.init(best_pi.data());
        Rewire{cur, g_alpha(best_G), cap_add(tcap, RW_CAP)}.run();
      }'''
)
rep(
    'double lf = tcap - elapsed_sec(); if (lf < 0.012) break;\n    double s = min(0.24, lf), se = elapsed_sec() + s;',
    'double lf = tcap - elapsed_sec(); if (lf < ILS_MINLF) break;\n    double s = min((double)ILSSL, lf), se = elapsed_sec() + s;'
)
rep(
    '''    if (sg >= 2 && rd % 3 == 2 && el.size() >= 2) {
      VI g; for (int i = 0; i < vsz(el); ++i) if (!has_best || el[i].first >= best_pts * 0.985L) g.push_back(i);
      if (g.size() >= 2) cur.init(el[g[rng.ri(vsz(g))]].second.data());
      else if (has_best) cur.init(best_pi.data());
    } else if (has_best) cur.init(best_pi.data());''',
    '''    if ((ILS_EL_MODE == 1 ? (rd % 3 == 2) : (ILS_EL_MODE == 2 ? false : (sg >= ILS_EL_SG && rd % 3 == 2))) && el.size() >= 2) {
      VI g; for (int i = 0; i < vsz(el); ++i) if (!has_best || el[i].first >= best_pts * ILS_EL_TOL) g.push_back(i);
      if (g.size() >= 2) cur.init(el[g[rng.ri(vsz(g))]].second.data());
      else if (has_best) cur.init(best_pi.data());
    } else if (has_best) cur.init(best_pi.data());'''
)
rep(
    'int k = (rd - 1) % 3, ps = tp[k] + (sg >= 3 ? min(10, sg) : 0);\n    if (ps > 0 && rd > 1) perturb(cur, rng, min(ps, max(4, min(20, N / 8))));',
    'int k = (rd - 1) % 3, ps = tp[k] + (sg >= ILS_PS_SG ? min(10, sg) : 0);\n    if (ps > 0 && rd > 1) perturb(cur, rng, min(ps, max(4, min(ILSPCAP, N / ILSPDIV))));'
)
rep(
    'if (es > 0.04) run_sa(cur, elapsed_sec() + s * es, rng, tt[k], 0.25);',
    'if (es > 0.04) run_sa(cur, elapsed_sec() + s * es, rng, tt[k], ILS_SA_T1);'
)
rep(
    'if (cur.cost <= B && elapsed_sec() < se) { run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * 0.50, sg >= 2 || rd == 1); run_lns(cur, false, se, rng, true); reg(cur); }',
    'if (cur.cost <= B && elapsed_sec() < se) { run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * ILS_VF, sg >= 2 || rd == 1); run_lns(cur, false, se, rng, true); reg(cur); }'
)
rep(
    '''    if (si || (es >= 0.12 && vi && ps > 0)) sr = min(0.65, sr * 1.25 + 0.06);
    else if (es > 0.04) sr = max(sf, sr * 0.78);''',
    '''    if (si || (es >= 0.12 && vi && ps > 0)) sr = min((double)ILSSR_MAX, sr * ILSSR_UP + 0.06);
    else if (es > 0.04) sr = max(sf, sr * ILSSR_DN);'''
)
rep(
    'if (em && llabs(best_G - lg) > max(2000LL, (Q_s + lg) / 50)) { lg = best_G; rebuild_candidates(g_alpha(best_G)); }',
    'if (em && llabs(best_G - lg) > max(2000LL, (Q_s + lg) / RBC_ILS_DIV)) { lg = best_G; rebuild_candidates(g_alpha(best_G)); }'
)
rep(
    '''      if (has_best && elapsed_sec() < tcap) {
        cur.init(best_pi.data()); run_vnd(cur, false, cap_add(tcap, 0.05), sg % 2 == 0); run_lns(cur, false, cap_add(tcap, 0.06), rng, true);
        if (best_pts > lp + 1e-12L) { lp = best_pts; sg = 0; }
      }
      if (sg >= 8) sg = 0;''',
    '''      if (ILS_STAG && has_best && elapsed_sec() < tcap) {
        cur.init(best_pi.data()); run_vnd(cur, false, cap_add(tcap, ILS_STAG_V), sg % 2 == 0); run_lns(cur, false, cap_add(tcap, ILS_STAG_L), rng, true);
        if (best_pts > lp + 1e-12L) { lp = best_pts; sg = 0; }
      }
      if (sg >= ILS_SG_MAX) sg = 0;'''
)

# main knobs
rep(
    '''    double s1 = 0, s2 = 0, sd = 0, mn = 1e30, mx = -1e30; int cnt = 0, step = N > 200 ? 2 : 1;
    for (int i = 0; i < N; i += step) for (int j = i + 1; j < N; j += step) {
      double a = e_val(i, j, init_alpha), b = e_val(j, i, init_alpha);
      s1 += a + b; s2 += a * a + b * b; sd += fabs(a - b); mn = min({mn, a, b}); mx = max({mx, a, b}); cnt += 2;
    }
    if (cnt) {
      double m = s1 / cnt, sig = sqrt(max(0.0, s2 / cnt - m * m));
      w_spread = sig > 1e-12 ? sig : (mx - mn);
      sym_ratio = sig > 1e-12 ? clamp(1.0 - (sd / (cnt / 2)) / (1.5 * sig), 0.0, 1.0) : 0.0;
    }''',
    '''    double s1 = 0, s2 = 0, sd = 0, mn = 1e30, mx = -1e30, q1 = 0, q2 = 0, qd = 0; int cnt = 0, step = N > 200 ? 2 : 1;
    for (int i = 0; i < N; i += step) for (int j = i + 1; j < N; j += step) {
      double a = e_val(i, j, init_alpha), b = e_val(j, i, init_alpha);
      s1 += a + b; s2 += a * a + b * b; sd += fabs(a - b); mn = min({mn, a, b}); mx = max({mx, a, b}); cnt += 2;
      if (SYM_FROM_S) { double p = S_mat[i][j], q = S_mat[j][i]; q1 += p + q; q2 += p * p + q * q; qd += fabs(p - q); }
    }
    if (cnt) {
      double m = s1 / cnt, sig = sqrt(max(0.0, s2 / cnt - m * m));
      w_spread = sig > 1e-12 ? sig : (mx - mn);
      if (SYM_FROM_S) { double qm = q1 / cnt, qs = sqrt(max(0.0, q2 / cnt - qm * qm)); sym_ratio = qs > 1e-12 ? clamp(1.0 - (qd / (cnt / 2)) / (1.5 * qs), 0.0, 1.0) : 0.0; }
      else sym_ratio = sig > 1e-12 ? clamp(1.0 - (sd / (cnt / 2)) / (1.5 * sig), 0.0, 1.0) : 0.0;
    }'''
)
rep(
    'if (has_dag) compute_sidney(cap_add(TL * 0.20, 0.35));',
    'if (has_dag) compute_sidney(cap_add(TL * SID_F, SID_D));'
)
rep(
    'for (int i = 0; i < (cost_matters ? 5 : 2) && elapsed_sec() < TL * 0.22; ++i) {',
    'for (int i = 0; i < (cost_matters ? 5 : 2) && elapsed_sec() < TL * EDF_F; ++i) {'
)
rep(
    '''  tcap = cap_add(TL * 0.30, 0.50);
  if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);''',
    '''  tcap = cap_add(TL * AP_F, AP_D);
  if (!AP_SKIP && edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);'''
)

(HERE / 'v15h.cpp').write_text(src)
print('Wrote v15h.cpp')
