#!/usr/bin/env python3
"""Create v15_diag.cpp from v15_orig.cpp to log phase timings, ILS stats, LNS stats, and candidate ranks."""
from pathlib import Path

HERE = Path(__file__).resolve().parent
src = (HERE / 'v15_orig.cpp').read_text()

def rep(old, new):
    global src
    assert src.count(old) == 1, f'Expected 1 occurrence of:\n{old}'
    src = src.replace(old, new)

# Add diagnostic globals right after cd_two, cd_cyc3, cd_3opt
rep(
    'int cd_two = 0, cd_cyc3 = 0, cd_3opt = 0;',
    '''int cd_two = 0, cd_cyc3 = 0, cd_3opt = 0;
struct Diag {
  double t_prop=0, t_sid=0, t_edf=0, t_ap=0, t_bm_link=0, t_bm=0, t_ms=0, t_bsa=0, t_ils=0;
  double p_edf=0, p_ap=0, p_bm_link=0, p_bm=0, p_ms=0, p_bsa=0, p_end=0;
  int bm_link_ok=0, bm_link_run=0, bm_ok_cnt=0, ap_win=0, bm_win=0;
  double bsa_t_start=0, bsa_u=0, bsa_mu_after=0, bsa_cp_pre=0, bsa_cb_pre=0, bsa_cp_post=0;
  double bsa_bt=0, bsa_T0=0, bsa_T1=0; int bsa_skip=0, bsa_h=0;
  double t_lns_mdp=0, t_lns_bap=0, t_lns_gap=0, t_lns_sn=0;
  int i_lns_mdp=0, i_lns_bap=0, i_lns_gap=0, i_lns_sn=0;
  int c_lns_mdp=0, c_lns_bap=0, c_lns_gap=0, c_lns_sn=0;
  int ils_rds=0, ils_si=0, ils_vi=0, ils_rb=0, ils_rb_imp=0, ils_rw=0, ils_rw_imp=0, ils_stag_imp=0;
  double t_ils_rb=0, t_ils_rw=0, t_ils_sa=0, t_ils_vnd=0, t_ils_lns=0, t_ils_stag=0;
  int ils_si_k[3]={}, ils_vi_k[3]={}, ils_rd_k[3]={}, ils_el_use=0;
  int ils_sr_end_x100=0, ms_runs=0, ms_imp=0;
  double bsa_start_pts=0, bsa_end_pts=0;
  double t_bsa_first_imp=0, t_bsa_last_imp=0;
  int rbc_n=0; double cp_last=0, cb_last=0;
  int bsa_rbc=0;
} dg_s;
int dg_phase = 0; // 0=other, 1=ms, 2=bsa, 3=ils
double dg_bsa_t0 = 0;
'''
)

# Log rebuild_candidates
rep(
    '  if (cg > 0) top_edge_gain = sg / cg;\n}',
    '''  if (cg > 0) top_edge_gain = sg / cg;
  ++dg_s.rbc_n; dg_s.cp_last = cp; dg_s.cb_last = cb;
  if (dg_phase == 2) ++dg_s.bsa_rbc;
}'''
)

# Log run_lns sub-phases (only count outside big_sa, which doesn't call run_lns anyway)
rep(
    '''  if (!pc && has_ew() && N >= 6 && elapsed_sec() < tcap) {
    if (lns_merge_dp(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.55), rng, thorough)) any = true;
    if ((no_constraints || avg_win >= 60) && elapsed_sec() < tcap && lns_band_ap(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.45), rng, thorough)) any = true;
  }
  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (lns_supernode(st, pc, alpha, tcap, rng, thorough)) any = true;''',
    '''  if (!pc && has_ew() && N >= 6 && elapsed_sec() < tcap) {
    { double _t = elapsed_sec(); ++dg_s.c_lns_mdp; if (lns_merge_dp(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.55), rng, thorough)) { any = true; ++dg_s.i_lns_mdp; } dg_s.t_lns_mdp += elapsed_sec() - _t; }
    if ((no_constraints || avg_win >= 60) && elapsed_sec() < tcap) { double _t = elapsed_sec(); ++dg_s.c_lns_bap; if (lns_band_ap(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.45), rng, thorough)) { any = true; ++dg_s.i_lns_bap; } dg_s.t_lns_bap += elapsed_sec() - _t; }
  }
  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20)) { double _t = elapsed_sec(); ++dg_s.c_lns_gap; if (lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) { any = true; ++dg_s.i_lns_gap; } dg_s.t_lns_gap += elapsed_sec() - _t; }
  { double _t = elapsed_sec(); ++dg_s.c_lns_sn; if (lns_supernode(st, pc, alpha, tcap, rng, thorough)) { any = true; ++dg_s.i_lns_sn; } dg_s.t_lns_sn += elapsed_sec() - _t; }'''
)

# Log T0/T1/bt in run_sa when dg_phase == 2
rep(
    '    bt = clamp(bt, 8e-5, 0.04); T0 = bt * t0 * 0.68; T1 = min(T0 * 0.4, max(1.5e-7, bt * 0.035 * t1));\n  }',
    '''    bt = clamp(bt, 8e-5, 0.04); T0 = bt * t0 * 0.68; T1 = min(T0 * 0.4, max(1.5e-7, bt * 0.035 * t1));
    if (dg_phase == 2) { dg_s.bsa_bt = bt; dg_s.bsa_T0 = T0; dg_s.bsa_T1 = T1; }
  }'''
)

# Log linked beam in phase_beam_p0
rep(
    '      bool linked = !no_constraints && rfb(alpha, 0.0, 1400, true, 78, 0.0, -1, false);',
    '''      double _tl0 = elapsed_sec(); long double _pl0 = best_pts;
      bool linked = !no_constraints && rfb(alpha, 0.0, 1400, true, 78, 0.0, -1, false);
      dg_s.bm_link_run = !no_constraints ? 1 : 0; dg_s.bm_link_ok = linked ? 1 : 0;
      dg_s.t_bm_link = elapsed_sec() - _tl0; dg_s.p_bm_link = (double)best_pts; (void)_pl0;'''
)

# Log phase_ils details
rep(
    '''  double tcap = cap_add(TL * 0.54, 0.24);
  for (int i = 0; i < vsz(stv) && elapsed_sec() < tcap; ++i) {
    double s = cap_add(tcap, i ? 0.045 : 0.12); State st; st.init(stv[i].data());
    if (st.cost <= B) { run_vnd(st, false, elapsed_sec() + (s - elapsed_sec()) * 0.55, false); run_lns(st, false, s, rng, false); reg(st); }
  }
  if (has_best && em) rebuild_candidates(g_alpha(best_G));
  bool apw = ((bt >= 20 && bt < 60) || (bt >= 120 && bt < 180)) && no_constraints && !cost_matters && sym_ratio <= 0.70;
  bool rzb = (dag_pair_lb >= fB(0.997)) || (pinned_cnt > N / 2);
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    bool h = (sym_ratio > 0.65);
    // One slow anneal beats restarts and the ILS loop on structured gains.
    // It ends warm: a colder finish only freezes it, and VND polishes after.
    double u = h ? min(1.57, (TL - elapsed_sec()) * 0.75) : min(2.38, (TL - elapsed_sec()) * 0.81);
    if (u > 0.04) {
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);
      if (st.cost > B && st.cost <= fB(1.04)) { ratio_repair(st.pi); st.rebuild_all(); }
      if (st.cost <= B && elapsed_sec() < TL - 0.05) { run_vnd(st, false, cap_add(TL - 0.04, 0.08), false); reg(st); }
      if (em) rebuild_candidates(g_alpha(best_G));
    }
  }''',
    '''  double tcap = cap_add(TL * 0.54, 0.24), _tms0 = elapsed_sec(); long double _pms0 = best_pts; dg_phase = 1;
  for (int i = 0; i < vsz(stv) && elapsed_sec() < tcap; ++i) {
    double s = cap_add(tcap, i ? 0.045 : 0.12); State st; st.init(stv[i].data());
    long double _pb = best_pts; ++dg_s.ms_runs;
    if (st.cost <= B) { run_vnd(st, false, elapsed_sec() + (s - elapsed_sec()) * 0.55, false); run_lns(st, false, s, rng, false); reg(st); }
    if (best_pts > _pb + 1e-12L) ++dg_s.ms_imp;
  }
  dg_s.t_ms = elapsed_sec() - _tms0; dg_s.p_ms = (double)best_pts; (void)_pms0;
  if (has_best && em) rebuild_candidates(g_alpha(best_G));
  dg_s.bsa_cp_pre = dg_s.cp_last; dg_s.bsa_cb_pre = dg_s.cb_last;
  bool apw = ((bt >= 20 && bt < 60) || (bt >= 120 && bt < 180)) && no_constraints && !cost_matters && sym_ratio <= 0.70;
  bool rzb = (dag_pair_lb >= fB(0.997)) || (pinned_cnt > N / 2);
  dg_s.bsa_skip = 1;
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    bool h = (sym_ratio > 0.65); dg_s.bsa_h = h ? 1 : 0;
    double u = h ? min(1.57, (TL - elapsed_sec()) * 0.75) : min(2.38, (TL - elapsed_sec()) * 0.81);
    if (u > 0.04) {
      dg_s.bsa_skip = 0; dg_s.bsa_t_start = elapsed_sec(); dg_s.bsa_u = u; dg_s.bsa_start_pts = (double)best_pts; dg_phase = 2;
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);
      if (st.cost > B && st.cost <= fB(1.04)) { ratio_repair(st.pi); st.rebuild_all(); }
      if (st.cost <= B && elapsed_sec() < TL - 0.05) { run_vnd(st, false, cap_add(TL - 0.04, 0.08), false); reg(st); }
      dg_s.bsa_mu_after = mu_lam;
      if (em) rebuild_candidates(g_alpha(best_G));
      dg_s.bsa_cp_post = dg_s.cp_last; dg_s.bsa_end_pts = (double)best_pts; dg_s.t_bsa = elapsed_sec() - dg_s.bsa_t_start;
    }
  }
  dg_s.p_bsa = (double)best_pts; dg_phase = 3; double _tils0 = elapsed_sec();'''
)

rep(
    '''  while (elapsed_sec() < tcap) {
    ++rd;
    if (em && has_best && N >= 40 && elapsed_sec() + 0.14 < tcap) {
      if (!no_constraints && max_active > 25 && rd % 4 == 2 && rd < 16)
        refine_band(rd / 4, cap_add(tcap, 0.26));
      if (avg_win >= 50 && rd % 5 == 1 && rd < 18 && (no_constraints || rd > 1)) {
        cur.init(best_pi.data());
        Rewire{cur, g_alpha(best_G), cap_add(tcap, 0.065)}.run();
      }
    }
    double lf = tcap - elapsed_sec(); if (lf < 0.012) break;
    double s = min(0.24, lf), se = elapsed_sec() + s;
    if (sg >= 2 && rd % 3 == 2 && el.size() >= 2) {
      VI g; for (int i = 0; i < vsz(el); ++i) if (!has_best || el[i].first >= best_pts * 0.985L) g.push_back(i);
      if (g.size() >= 2) cur.init(el[g[rng.ri(vsz(g))]].second.data());
      else if (has_best) cur.init(best_pi.data());
    } else if (has_best) cur.init(best_pi.data());
    int k = (rd - 1) % 3, ps = tp[k] + (sg >= 3 ? min(10, sg) : 0);
    if (ps > 0 && rd > 1) perturb(cur, rng, min(ps, max(4, min(20, N / 8))));
    double es = (sg >= 3 && rd % 3 == 0) ? max(sr, 0.42) : sr; long double p0 = best_pts;
    if (es > 0.04) run_sa(cur, elapsed_sec() + s * es, rng, tt[k], 0.25);
    bool si = has_best && best_pts > p0 + 1e-12L; p0 = best_pts;
    if (cur.cost > B && cur.cost <= fB(1.04)) { ratio_repair(cur.pi); cur.rebuild_all(); }
    if (cur.cost <= B && elapsed_sec() < se) { run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * 0.50, sg >= 2 || rd == 1); run_lns(cur, false, se, rng, true); reg(cur); }
    else if (has_best && elapsed_sec() < se) { cur.init(best_pi.data()); run_lns(cur, false, se, rng, true); reg(cur); }
    bool vi = has_best && best_pts > p0 + 1e-12L;
    if (si || (es >= 0.12 && vi && ps > 0)) sr = min(0.65, sr * 1.25 + 0.06);
    else if (es > 0.04) sr = max(sf, sr * 0.78);
    if (vi && !si && !ps) sr = max(sf, sr * 0.88);
    if (has_best && best_pts > lp + 1e-12L) {
      lp = best_pts; sg = 0;
      if (em && llabs(best_G - lg) > max(2000LL, (Q_s + lg) / 50)) { lg = best_G; rebuild_candidates(g_alpha(best_G)); }
    } else {
      ++sg;
      if (has_best && elapsed_sec() < tcap) {
        cur.init(best_pi.data()); run_vnd(cur, false, cap_add(tcap, 0.05), sg % 2 == 0); run_lns(cur, false, cap_add(tcap, 0.06), rng, true);
        if (best_pts > lp + 1e-12L) { lp = best_pts; sg = 0; }
      }
      if (sg >= 8) sg = 0;
    }
  }''',
    '''  while (elapsed_sec() < tcap) {
    ++rd; ++dg_s.ils_rds;
    if (em && has_best && N >= 40 && elapsed_sec() + 0.14 < tcap) {
      if (!no_constraints && max_active > 25 && rd % 4 == 2 && rd < 16) {
        double _t = elapsed_sec(); long double _p = best_pts; ++dg_s.ils_rb;
        refine_band(rd / 4, cap_add(tcap, 0.26));
        dg_s.t_ils_rb += elapsed_sec() - _t; if (best_pts > _p + 1e-12L) ++dg_s.ils_rb_imp;
      }
      if (avg_win >= 50 && rd % 5 == 1 && rd < 18 && (no_constraints || rd > 1)) {
        double _t = elapsed_sec(); long double _p = best_pts; ++dg_s.ils_rw;
        cur.init(best_pi.data());
        Rewire{cur, g_alpha(best_G), cap_add(tcap, 0.065)}.run();
        dg_s.t_ils_rw += elapsed_sec() - _t; if (best_pts > _p + 1e-12L) ++dg_s.ils_rw_imp;
      }
    }
    double lf = tcap - elapsed_sec(); if (lf < 0.012) break;
    double s = min(0.24, lf), se = elapsed_sec() + s;
    if (sg >= 2 && rd % 3 == 2 && el.size() >= 2) {
      VI g; for (int i = 0; i < vsz(el); ++i) if (!has_best || el[i].first >= best_pts * 0.985L) g.push_back(i);
      if (g.size() >= 2) { cur.init(el[g[rng.ri(vsz(g))]].second.data()); ++dg_s.ils_el_use; }
      else if (has_best) cur.init(best_pi.data());
    } else if (has_best) cur.init(best_pi.data());
    int k = (rd - 1) % 3, ps = tp[k] + (sg >= 3 ? min(10, sg) : 0);
    ++dg_s.ils_rd_k[k];
    if (ps > 0 && rd > 1) perturb(cur, rng, min(ps, max(4, min(20, N / 8))));
    double es = (sg >= 3 && rd % 3 == 0) ? max(sr, 0.42) : sr; long double p0 = best_pts;
    { double _t = elapsed_sec(); if (es > 0.04) run_sa(cur, elapsed_sec() + s * es, rng, tt[k], 0.25); dg_s.t_ils_sa += elapsed_sec() - _t; }
    bool si = has_best && best_pts > p0 + 1e-12L; p0 = best_pts;
    if (si) { ++dg_s.ils_si; ++dg_s.ils_si_k[k]; }
    if (cur.cost > B && cur.cost <= fB(1.04)) { ratio_repair(cur.pi); cur.rebuild_all(); }
    if (cur.cost <= B && elapsed_sec() < se) {
      double _t = elapsed_sec(); run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * 0.50, sg >= 2 || rd == 1); dg_s.t_ils_vnd += elapsed_sec() - _t;
      _t = elapsed_sec(); run_lns(cur, false, se, rng, true); dg_s.t_ils_lns += elapsed_sec() - _t; reg(cur);
    } else if (has_best && elapsed_sec() < se) {
      double _t = elapsed_sec(); cur.init(best_pi.data()); run_lns(cur, false, se, rng, true); dg_s.t_ils_lns += elapsed_sec() - _t; reg(cur);
    }
    bool vi = has_best && best_pts > p0 + 1e-12L;
    if (vi) { ++dg_s.ils_vi; ++dg_s.ils_vi_k[k]; }
    if (si || (es >= 0.12 && vi && ps > 0)) sr = min(0.65, sr * 1.25 + 0.06);
    else if (es > 0.04) sr = max(sf, sr * 0.78);
    if (vi && !si && !ps) sr = max(sf, sr * 0.88);
    if (has_best && best_pts > lp + 1e-12L) {
      lp = best_pts; sg = 0;
      if (em && llabs(best_G - lg) > max(2000LL, (Q_s + lg) / 50)) { lg = best_G; rebuild_candidates(g_alpha(best_G)); }
    } else {
      ++sg;
      if (has_best && elapsed_sec() < tcap) {
        double _t = elapsed_sec();
        cur.init(best_pi.data()); run_vnd(cur, false, cap_add(tcap, 0.05), sg % 2 == 0); run_lns(cur, false, cap_add(tcap, 0.06), rng, true);
        dg_s.t_ils_stag += elapsed_sec() - _t;
        if (best_pts > lp + 1e-12L) { lp = best_pts; sg = 0; ++dg_s.ils_stag_imp; }
      }
      if (sg >= 8) sg = 0;
    }
  }
  dg_s.t_ils = elapsed_sec() - _tils0; dg_s.ils_sr_end_x100 = (int)(sr * 100); dg_s.p_end = (double)best_pts;'''
)

# Log main timings and candidate rank distribution at the end
rep(
    '''  propagate(false, min(TL * 0.08, 0.25));
  compute_cost_lb();''',
    '''  { double _t = elapsed_sec(); propagate(false, min(TL * 0.08, 0.25)); dg_s.t_prop = elapsed_sec() - _t; }
  compute_cost_lb();'''
)
rep(
    '''  if (has_dag) compute_sidney(cap_add(TL * 0.20, 0.35));''',
    '''  if (has_dag) { double _t = elapsed_sec(); compute_sidney(cap_add(TL * 0.20, 0.35)); dg_s.t_sid = elapsed_sec() - _t; }'''
)
rep(
    '''  if (!edge_matters && has_best && best_cost <= dag_pair_lb) { print_sol(best_pi.data()); return 0; }
  tcap = cap_add(TL * 0.30, 0.50);
  if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);
  phase_beam_p0(inits, alpha, edge_matters, rng);
  if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }
  phase_ils(inits, alpha, edge_matters, rng);
  print_sol(has_best ? best_pi.data() : inits[0].pi.data());''',
    '''  dg_s.t_edf = elapsed_sec() - dg_s.t_prop - dg_s.t_sid; dg_s.p_edf = (double)best_pts;
  if (!edge_matters && has_best && best_cost <= dag_pair_lb) { print_sol(best_pi.data()); return 0; }
  tcap = cap_add(TL * 0.30, 0.50);
  { double _t = elapsed_sec(); if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap); dg_s.t_ap = elapsed_sec() - _t; dg_s.p_ap = (double)best_pts; }
  { double _t = elapsed_sec(); phase_beam_p0(inits, alpha, edge_matters, rng); dg_s.t_bm = elapsed_sec() - _t - dg_s.t_bm_link; dg_s.p_bm = (double)best_pts; }
  if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }
  phase_ils(inits, alpha, edge_matters, rng);
  // Measure rank of final best_pi edges in cand_out (and pure e_val rank)
  int rk_b[6] = {}, erk_b[6] = {};
  if (has_best && edge_matters) {
    double al = g_alpha(best_G);
    rebuild_candidates(al);
    for (int k = 1; k < N; ++k) {
      int u = best_pi[k], v = best_pi[k + 1], r = -1;
      for (int i = 0; i < cand_out_cnt[u]; ++i) if (cand_out[u][i] == v) { r = i; break; }
      int b = r < 0 ? 5 : (r < 3 ? 0 : (r < 12 ? 1 : (r < 30 ? 2 : (r < 40 ? 3 : 4))));
      ++rk_b[b];
      double ev = e_val(u, v, al); int gt = 0;
      for (int w = 0; w < N; ++w) if (w != u && !forbid_adj[u][w] && e_val(u, w, al) > ev) ++gt;
      int eb = gt < 3 ? 0 : (gt < 12 ? 1 : (gt < 30 ? 2 : (gt < 40 ? 3 : (gt < 64 ? 4 : 5))));
      ++erk_b[eb];
    }
  }
  fprintf(stderr, "DIAG {\\"N\\":%d,\\"M\\":%d,\\"aw\\":%d,\\"ma\\":%d,\\"pin\\":%d,\\"dp\\":%d,\\"nc\\":%d,\\"nw\\":%d,\\"pav\\":%d,\\"cm\\":%d,\\"sym\\":%.3f,\\"lbB\\":%.3f,\\"sidB\\":%.3f,\\"cB\\":%.3f,\\"t_prop\\":%.3f,\\"t_sid\\":%.3f,\\"t_edf\\":%.3f,\\"t_ap\\":%.3f,\\"t_bl\\":%.3f,\\"t_bm\\":%.3f,\\"t_ms\\":%.3f,\\"bsa_t0\\":%.3f,\\"bsa_u\\":%.3f,\\"t_bsa\\":%.3f,\\"t_ils\\":%.3f,\\"bsa_skip\\":%d,\\"bsa_h\\":%d,\\"bl_run\\":%d,\\"bl_ok\\":%d,\\"cp_pre\\":%.3f,\\"cb_pre\\":%.3f,\\"cp_post\\":%.3f,\\"mu_post\\":%.2f,\\"bt\\":%.5f,\\"T0\\":%.5f,\\"T1\\":%.6f,\\"p_edf\\":%.3f,\\"p_ap\\":%.3f,\\"p_bl\\":%.3f,\\"p_bm\\":%.3f,\\"p_ms\\":%.3f,\\"p_bsa\\":%.3f,\\"p_end\\":%.3f,\\"ms_r\\":%d,\\"ms_i\\":%d,\\"rds\\":%d,\\"si\\":%d,\\"vi\\":%d,\\"rb\\":%d,\\"rbi\\":%d,\\"rw\\":%d,\\"rwi\\":%d,\\"sti\\":%d,\\"elu\\":%d,\\"t_rb\\":%.3f,\\"t_rw\\":%.3f,\\"t_isa\\":%.3f,\\"t_ivnd\\":%.3f,\\"t_ilns\\":%.3f,\\"t_istg\\":%.3f,\\"t_mdp\\":%.3f,\\"t_bap\\":%.3f,\\"t_gap\\":%.3f,\\"t_sn\\":%.3f,\\"i_mdp\\":%d,\\"i_bap\\":%d,\\"i_gap\\":%d,\\"i_sn\\":%d,\\"rk\\":[%d,%d,%d,%d,%d,%d],\\"erk\\":[%d,%d,%d,%d,%d,%d],\\"sik\\":[%d,%d,%d],\\"vik\\":[%d,%d,%d],\\"rdk\\":[%d,%d,%d]}\\n",
    N,M,avg_win,max_active,pinned_cnt,(int)dense_pins,(int)no_constraints,(int)no_win,(int)has_pav_diff,(int)cost_matters,sym_ratio,
    dag_pair_lb*invB,sid_cost*invB,best_cost*invB,
    dg_s.t_prop,dg_s.t_sid,dg_s.t_edf,dg_s.t_ap,dg_s.t_bm_link,dg_s.t_bm,dg_s.t_ms,
    dg_s.bsa_t_start,dg_s.bsa_u,dg_s.t_bsa,dg_s.t_ils,dg_s.bsa_skip,dg_s.bsa_h,dg_s.bm_link_run,dg_s.bm_link_ok,
    dg_s.bsa_cp_pre,dg_s.bsa_cb_pre,dg_s.bsa_cp_post,dg_s.bsa_mu_after,dg_s.bsa_bt,dg_s.bsa_T0,dg_s.bsa_T1,
    dg_s.p_edf,dg_s.p_ap,dg_s.p_bm_link,dg_s.p_bm,dg_s.p_ms,dg_s.p_bsa,dg_s.p_end,
    dg_s.ms_runs,dg_s.ms_imp,dg_s.ils_rds,dg_s.ils_si,dg_s.ils_vi,dg_s.ils_rb,dg_s.ils_rb_imp,dg_s.ils_rw,dg_s.ils_rw_imp,dg_s.ils_stag_imp,dg_s.ils_el_use,
    dg_s.t_ils_rb,dg_s.t_ils_rw,dg_s.t_ils_sa,dg_s.t_ils_vnd,dg_s.t_ils_lns,dg_s.t_ils_stag,
    dg_s.t_lns_mdp,dg_s.t_lns_bap,dg_s.t_lns_gap,dg_s.t_lns_sn,
    dg_s.i_lns_mdp,dg_s.i_lns_bap,dg_s.i_lns_gap,dg_s.i_lns_sn,
    rk_b[0],rk_b[1],rk_b[2],rk_b[3],rk_b[4],rk_b[5],
    erk_b[0],erk_b[1],erk_b[2],erk_b[3],erk_b[4],erk_b[5],
    dg_s.ils_si_k[0],dg_s.ils_si_k[1],dg_s.ils_si_k[2],
    dg_s.ils_vi_k[0],dg_s.ils_vi_k[1],dg_s.ils_vi_k[2],
    dg_s.ils_rd_k[0],dg_s.ils_rd_k[1],dg_s.ils_rd_k[2]);
  print_sol(has_best ? best_pi.data() : inits[0].pi.data());'''
)

(HERE / 'v15_diag.cpp').write_text(src)
print('Wrote v15_diag.cpp')
