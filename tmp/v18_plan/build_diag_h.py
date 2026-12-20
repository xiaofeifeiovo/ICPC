#!/usr/bin/env python3
"""Generate clean H1/H2 timing sources and an instrumented diagnostic source from solution_readable.cpp.

All generated files live under tmp/v18_plan/bin/. solution_readable.cpp is never modified.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BIN = ROOT / "tmp" / "v18_plan" / "bin"
SRC = (ROOT / "solution_readable.cpp").read_text()


def add_seed_hook(code: str) -> str:
    old = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
    new = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'
    assert old in code, "seed line not found"
    return code.replace(old, new, 1)


def make_h1():
    """H1: 26.10s total = 4.35s initial schedule + extra 21.75s ALL to big SA + original tail for ILS."""
    code = add_seed_hook(SRC)
    old = """  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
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
  }
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = TL - 0.01;"""
    new = """  double h1_end = TL;
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    bool h = (sym_ratio > 0.65);
    double u = h ? min(1.57, (TL - elapsed_sec()) * 0.75) : min(2.38, (TL - elapsed_sec()) * 0.81);
    if (u > 0.04) {
      double extra = 21.75;
      h1_end = TL + extra;
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u + extra, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);
      if (st.cost > B && st.cost <= fB(1.04)) { ratio_repair(st.pi); st.rebuild_all(); }
      if (st.cost <= B && elapsed_sec() < h1_end - 0.05) { run_vnd(st, false, cap_add(h1_end - 0.04, 0.08), false); reg(st); }
      if (em) rebuild_candidates(g_alpha(best_G));
    }
  }
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = h1_end - 0.01;"""
    assert old in code, "H1 anchor not found"
    code = code.replace(old, new, 1)
    (BIN / "v17_H1.cpp").write_text(code)


def make_h2():
    """H2: 26.10s total = 4.35s initial + big SA schedule, extra 21.75s ALL to ILS loop."""
    code = add_seed_hook(SRC)
    old = """  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = TL - 0.01;"""
    new = """  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = TL + 21.75 - 0.01;"""
    assert old in code, "H2 anchor not found"
    code = code.replace(old, new, 1)
    (BIN / "v17_H2.cpp").write_text(code)


def make_diag():
    """Instrumented v17 diagnostic binary: writes structured JSON to DIAG_FILE, snapshots to SNAP_PREFIX.
    Does NOT alter RNG sequence (uses independent counters for structural feasibility sampling).
    """
    code = add_seed_hook(SRC)

    # 1. Insert Diag struct right after best_fast declaration
    diag_struct = """
struct Diag {
  bool active = false;
  double t_prop = 0, t_sid = 0, t_edf = 0, t_ap = 0, t_beam = 0, t_ms = 0, t_bsa = 0, t_ils = 0;
  double pts_edf = 0, pts_ap = 0, pts_beam = 0, pts_ms = 0, pts_bsa = 0, pts_final = 0;
  bool bsa_ran = false, bsa_h = false, apw_flag = false, rzb_flag = false;
  double bsa_u = 0, bsa_T0_init = 0, bsa_T0_final = 0, bsa_T1 = 0;
  int thermo_bumps = 0;
  u64 bsa_iters = 0;
  // Move types: 0=shift1, 1=blk_rot, 2=blk_cout, 3=blk_bad2, 4=blk_rand, 5=swap1, 6=rev, 7=c3cut
  u64 mv_att[8] = {}, mv_noop[8] = {}, mv_wpre[8] = {}, mv_eval[8] = {}, mv_accp[8] = {}, mv_crej[8] = {}, mv_acc[8] = {}, mv_imp[8] = {};
  // Independent structural feasibility probe (every 2048th evaluated move)
  u64 probe_eval = 0, probe_tot[8] = {}, probe_win_ok[8] = {}, probe_dag_ok[8] = {}, probe_both_ok[8] = {};
  struct ProgPt { double pr, t, T, pen, best_pts, cur_pts, cur_cb; u64 iters, acc_tot; };
  vector<ProgPt> prog;
  struct RebPt { double t, cb, mu_lam, cp, alpha; int ctx; };
  vector<RebPt> rebs;
  int ils_rds = 0, rb_calls = 0, rb_imps = 0, rw_calls = 0, rw_imps = 0, ils_sa_imps = 0, ils_vnd_imps = 0, ils_lns_imps = 0;
  double t_rb = 0, t_rw = 0;
  bool mid_snap_saved = false;
  int cand_out_hist[6] = {}, cand_in_hist[6] = {};
  void save_snap(const char* tag, const int* pi) {
    const char* pfx = getenv("SNAP_PREFIX");
    if (!pfx || !*pfx || !has_best) return;
    string fn = string(pfx) + "." + tag + ".out";
    FILE* f = fopen(fn.c_str(), "w");
    if (!f) return;
    for (int k = 1; k <= N; ++k) fprintf(f, "%s%d", k > 1 ? " " : "", pi[k] + 1);
    fprintf(f, "\\n");
    fclose(f);
  }
  void compute_cand_hist(const int* pi) {
    memset(cand_out_hist, 0, sizeof(cand_out_hist));
    memset(cand_in_hist, 0, sizeof(cand_in_hist));
    auto bucket = [](int rk) { return rk < 0 ? 5 : rk == 0 ? 0 : rk <= 3 ? 1 : rk <= 11 ? 2 : rk <= 39 ? 3 : 4; };
    for (int k = 1; k < N; ++k) {
      int u = pi[k], v = pi[k + 1], ro = -1, ri = -1;
      for (int i = 0; i < cand_out_cnt[u]; ++i) if (cand_out[u][i] == v) { ro = i; break; }
      for (int i = 0; i < cand_in_cnt[v]; ++i) if (cand_in[v][i] == u) { ri = i; break; }
      ++cand_out_hist[bucket(ro)];
      ++cand_in_hist[bucket(ri)];
    }
  }
  void dump() {
    const char* fn = getenv("DIAG_FILE");
    if (!fn || !*fn) return;
    FILE* f = fopen(fn, "w");
    if (!f) return;
    if (has_best) compute_cand_hist(best_pi.data());
    fprintf(f, "{\\n");
    fprintf(f, "  \\"N\\": %d, \\"M\\": %d, \\"avg_win\\": %d, \\"max_active\\": %d, \\"pinned_cnt\\": %d, \\"dense_pins\\": %d, \\"sym_ratio\\": %.5f,\\n",
            N, M, avg_win, max_active, pinned_cnt, (int)dense_pins, sym_ratio);
    fprintf(f, "  \\"dag_pair_lb_B\\": %.5f, \\"smith_B\\": %.5f, \\"best_pts\\": %.6Lf, \\"best_G\\": %lld, \\"best_E\\": %lld, \\"best_cb\\": %.5f, \\"mu_lam\\": %.4f,\\n",
            dag_pair_lb * invB, smith_cost * invB, best_pts, best_G, best_E, best_cost * invB, mu_lam);
    fprintf(f, "  \\"times\\": {\\"prop\\": %.4f, \\"sid\\": %.4f, \\"edf\\": %.4f, \\"ap\\": %.4f, \\"beam\\": %.4f, \\"ms\\": %.4f, \\"bsa\\": %.4f, \\"ils\\": %.4f, \\"rb\\": %.4f, \\"rw\\": %.4f},\\n",
            t_prop, t_sid, t_edf, t_ap, t_beam, t_ms, t_bsa, t_ils, t_rb, t_rw);
    fprintf(f, "  \\"stage_pts\\": {\\"edf\\": %.5f, \\"ap\\": %.5f, \\"beam\\": %.5f, \\"ms\\": %.5f, \\"bsa\\": %.5f, \\"final\\": %.5f},\\n",
            pts_edf, pts_ap, pts_beam, pts_ms, pts_bsa, pts_final);
    fprintf(f, "  \\"bsa\\": {\\"ran\\": %d, \\"h\\": %d, \\"apw\\": %d, \\"rzb\\": %d, \\"u\\": %.4f, \\"T0_init\\": %.7g, \\"T0_final\\": %.7g, \\"T1\\": %.7g, \\"thermo_bumps\\": %d, \\"iters\\": %llu},\\n",
            (int)bsa_ran, (int)bsa_h, (int)apw_flag, (int)rzb_flag, bsa_u, bsa_T0_init, bsa_T0_final, bsa_T1, thermo_bumps, (unsigned long long)bsa_iters);
    const char* mn[8] = {"shift1", "blk_rot", "blk_cout", "blk_bad2", "blk_rand", "swap1", "rev", "c3cut"};
    fprintf(f, "  \\"moves\\": {");
    for (int i = 0; i < 8; ++i) {
      fprintf(f, "%s\\"%s\\": {\\"att\\": %llu, \\"noop\\": %llu, \\"wpre\\": %llu, \\"eval\\": %llu, \\"accp\\": %llu, \\"crej\\": %llu, \\"acc\\": %llu, \\"imp\\": %llu, \\"p_tot\\": %llu, \\"p_wok\\": %llu, \\"p_dok\\": %llu, \\"p_bok\\": %llu}",
              i ? ", " : "", mn[i],
              (unsigned long long)mv_att[i], (unsigned long long)mv_noop[i], (unsigned long long)mv_wpre[i],
              (unsigned long long)mv_eval[i], (unsigned long long)mv_accp[i], (unsigned long long)mv_crej[i],
              (unsigned long long)mv_acc[i], (unsigned long long)mv_imp[i],
              (unsigned long long)probe_tot[i], (unsigned long long)probe_win_ok[i],
              (unsigned long long)probe_dag_ok[i], (unsigned long long)probe_both_ok[i]);
    }
    fprintf(f, "},\\n");
    fprintf(f, "  \\"cand_out_hist\\": [%d,%d,%d,%d,%d,%d],\\n",
            cand_out_hist[0], cand_out_hist[1], cand_out_hist[2], cand_out_hist[3], cand_out_hist[4], cand_out_hist[5]);
    fprintf(f, "  \\"cand_in_hist\\": [%d,%d,%d,%d,%d,%d],\\n",
            cand_in_hist[0], cand_in_hist[1], cand_in_hist[2], cand_in_hist[3], cand_in_hist[4], cand_in_hist[5]);
    fprintf(f, "  \\"ils\\": {\\"rds\\": %d, \\"rb_calls\\": %d, \\"rb_imps\\": %d, \\"rw_calls\\": %d, \\"rw_imps\\": %d, \\"sa_imps\\": %d, \\"vnd_imps\\": %d, \\"lns_imps\\": %d},\\n",
            ils_rds, rb_calls, rb_imps, rw_calls, rw_imps, ils_sa_imps, ils_vnd_imps, ils_lns_imps);
    fprintf(f, "  \\"prog\\": [");
    for (size_t i = 0; i < prog.size(); ++i) {
      const auto& p = prog[i];
      fprintf(f, "%s{\\"pr\\": %.3f, \\"t\\": %.3f, \\"T\\": %.6g, \\"pen\\": %.3f, \\"bpts\\": %.5f, \\"cpts\\": %.5f, \\"cb\\": %.4f, \\"it\\": %llu, \\"acc\\": %llu}",
              i ? ", " : "", p.pr, p.t, p.T, p.pen, p.best_pts, p.cur_pts, p.cur_cb, (unsigned long long)p.iters, (unsigned long long)p.acc_tot);
    }
    fprintf(f, "],\\n");
    fprintf(f, "  \\"rebs\\": [");
    for (size_t i = 0; i < rebs.size(); ++i) {
      const auto& r = rebs[i];
      fprintf(f, "%s{\\"t\\": %.3f, \\"cb\\": %.5f, \\"mu_lam\\": %.4f, \\"cp\\": %.5f, \\"alpha\\": %.7g, \\"ctx\\": %d}",
              i ? ", " : "", r.t, r.cb, r.mu_lam, r.cp, r.alpha, r.ctx);
    }
    fprintf(f, "]\\n}\\n");
    fclose(f);
  }
} D;
"""
    anchor1 = "double best_fast = -1e30;"
    assert anchor1 in code
    code = code.replace(anchor1, anchor1 + "\n#include <string>\n" + diag_struct, 1)
    # Move #include <string> to top! Putting #include inside namespace sol would break std::string!
    code = code.replace("\n#include <string>\n", "\n", 1)
    code = "#include <string>\n" + code

    # 2. Record rebuild_candidates cb/mu_lam/cp
    reb_old = """  double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
  double cp = (cb > 0.65) ? min(3.5, 0.85 * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : ((cb > 0.10) ? 0.35 : 0.02);"""
    reb_new = reb_old + """
  if (D.active) D.rebs.push_back({elapsed_sec(), cb, mu_lam, cp, alpha, D.bsa_ran ? 2 : 1});"""
    assert reb_old in code
    code = code.replace(reb_old, reb_new, 1)

    # 3. Instrument run_sa (only records move stats when is_bsa = (!pc && dur > 1.0))
    sa_head_old = """  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0;"""
    sa_head_new = sa_head_old + """
  bool is_bsa = D.active && !pc && dur > 1.0;
  if (is_bsa) { D.bsa_T0_init = T0; D.bsa_T0_final = T0; D.bsa_T1 = T1; }
  int cur_mt = 0; u64 bsa_acc_tot = 0; int next_prog_k = 1;"""
    assert sa_head_old in code
    code = code.replace(sa_head_old, sa_head_new, 1)

    # Instrument done() and tsh()
    done_old = """  auto done = [&]() {
    if (!td) ++ta;
    if (pc) { cf = -(double)st.cost; if (st.cost < bc) { bc = st.cost; copy_pi(ba, pi); } }
    else { slg(); cf = ep(st.G, st.E, st.cost); }
    try_st(st);
  };
  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };"""
    done_new = """  auto done = [&]() {
    if (!td) ++ta;
    if (is_bsa) { ++D.mv_acc[cur_mt]; ++bsa_acc_tot; }
    long double bp0 = best_pts;
    if (pc) { cf = -(double)st.cost; if (st.cost < bc) { bc = st.cost; copy_pi(ba, pi); } }
    else { slg(); cf = ep(st.G, st.E, st.cost); }
    try_st(st);
    if (is_bsa && has_best && best_pts > bp0 + 1e-12L) ++D.mv_imp[cur_mt];
  };
  auto probe_shift = [&](int x, int y, int z) {
    if (!is_bsa || ((++D.probe_eval) & 2047) != 0) return;
    ++D.probe_tot[cur_mt];
    int lx = y - x + 1, ly = z - y;
    bool wok = true, dok = true;
    for (int k = x; k <= y && wok; ++k) if (k + ly > R[pi[k]]) wok = false;
    for (int k = y + 1; k <= z && wok; ++k) if (k - lx < L[pi[k]]) wok = false;
    if (lx <= ly) { for (int k = x; k <= y && dok; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > y && pw <= z) { dok = false; break; } } }
    else { for (int k = y + 1; k <= z && dok; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= x && pw <= y) { dok = false; break; } } }
    if (wok) ++D.probe_win_ok[cur_mt];
    if (dok) ++D.probe_dag_ok[cur_mt];
    if (wok && dok) ++D.probe_both_ok[cur_mt];
  };
  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b)) { if (is_bsa) ++D.mv_noop[cur_mt]; return; }
    if (c > b ? c > R[pi[b]] : c < L[pi[a]]) { if (is_bsa) ++D.mv_wpre[cur_mt]; return; }
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (is_bsa) { ++D.mv_eval[cur_mt]; probe_shift(x, y, z); }
    if (acc(dg, de, dc)) {
      if (is_bsa) ++D.mv_accp[cur_mt];
      if (st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
      else if (is_bsa) ++D.mv_crej[cur_mt];
    }
  };"""
    assert done_old in code
    code = code.replace(done_old, done_new, 1)

    # Instrument loop progress, thermostat, and move dispatch
    loop_old = """      if (!td && tn >= 16384) {
        if (pr < 0.08 && ta < tn * 0.06 && T0 < 0.04) { T0 = min(0.04, T0 * 1.65); lr = log(T1 / T0); }
        else td = true;
        tn = ta = 0;
      }
      T = T0 * exp(lr * pr);"""
    loop_new = """      if (!td && tn >= 16384) {
        if (pr < 0.08 && ta < tn * 0.06 && T0 < 0.04) { T0 = min(0.04, T0 * 1.65); lr = log(T1 / T0); if (is_bsa) { ++D.thermo_bumps; D.bsa_T0_final = T0; } }
        else td = true;
        tn = ta = 0;
      }
      T = T0 * exp(lr * pr);
      if (is_bsa) {
        D.bsa_iters = i;
        while (next_prog_k <= 10 && pr >= next_prog_k * 0.1 - 1e-9) {
          double cpts = st.cost <= B ? (double)compute_pts(st.G, st.E, st.cost) : 0.0;
          D.prog.push_back({pr, nw, T, pen, (double)best_pts, cpts, st.cost * invB, i, bsa_acc_tot});
          ++next_prog_k;
        }
        if (!D.mid_snap_saved && pr >= 0.65 && has_best) {
          D.mid_snap_saved = true;
          D.save_snap("bsa65", best_pi.data());
        }
      }"""
    assert loop_old in code
    code = code.replace(loop_old, loop_new, 1)

    # Move branches instrumentation
    mv_old = """    int m = rng.ri(wt);
    if (m < c1) {
      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);
      if (lo >= hi) continue;
      if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < lo || c > hi) c = rng.rr(lo, hi);
      } else { int d = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(lo, a - d), min(hi, a + d)); }
      tsh(a, a, c);
    } else if (m < c2) {
      int a, b, c = -1, r = rng.ri(100), s = vsz(bad);
      if (!no_constraints && !pc && r >= 48) {
        // Long shifts tend to hit a deadline or a precedence arc.
        // Rotate local blocks of varying scale, keeping both interiors.
        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);
        continue;
      } else if (uc && s && r < 28) {
        int k = bad[rng.ri(min(s, 18))], x = pi[k]; if (!cand_out_cnt[x]) continue;
        int p = pco(x);
        if (p > k + 1) { a = k + 1; b = p - 1; }
        else if (p < k) { int q = s >= 2 && !rng.ri(2) ? bad[rng.ri(s)] : rng.rr(p, k - 1); a = p; b = (q >= p && q < k) ? q : rng.rr(p, k - 1); c = k; }
        else continue;
      } else if (s >= 3 && r < 60) {
        int l = rng.ri(100) < 70 ? min(s, 18) : s, x = bad[rng.ri(l)], y = bad[rng.ri(l)];
        if (x == y) continue;
        if (x > y) swap(x, y);
        a = x + 1; b = y;
      } else {
        int x = rng.ri(100), l = rng.rr(2, max(2, min(N - 1, x < 45 ? 5 : (x < 78 ? 20 : max(2, N / 3)))));
        a = rng.rr(1, N - l + 1); b = a + l - 1;
      }
      int u = pi[a], v = pi[b];
      if (c < 1) {
        if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[v])) {
          if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[v]) { int p = pci(u); c = p > b ? p : p + 1; }
          else { int p = pco(v); c = p < a ? p : p - 1; }
        } else c = (s && !rng.ri(2)) ? bad[rng.ri(s)] : rng.rr(L[u], R[v]);
      }
      tsh(a, b, c);
    } else if (m < c3) {
      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);
      if (lo >= hi) continue;
      int b = (!rng.ri(5) && a < hi) ? a + 1 : ((uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) ? (((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) ? pci(u) + 1 : pco(u) - 1) : rng.rr(lo, hi));
      if (b < lo || b > hi || b == a) continue;
      if (a > b) swap(a, b);
      if (b > R[pi[a]] || a < L[pi[b]]) continue;
      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); }
    } else if (m < c4) {
      int a = pu(); if (a >= N) continue; int l = min(N, R[pi[a]]); if (l <= a) continue;
      int b = (uc && sym_ratio > 0.45 && rng.ri(100) < 70 && a > 1 && cand_out_cnt[pi[a - 1]]) ? pco(pi[a - 1]) : rng.rr(a + 1, rng.ri(2) ? min(l, a + max(4, min(60, avg_win))) : l);
      if (b <= a || b > l || a < L[pi[b]]) continue;
      i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); done(); }
    } else {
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

    mv_new = """    int m = rng.ri(wt);
    if (m < c1) {
      cur_mt = 0; if (is_bsa) ++D.mv_att[0];
      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);
      if (lo >= hi) { if (is_bsa) ++D.mv_noop[0]; continue; }
      if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < lo || c > hi) c = rng.rr(lo, hi);
      } else { int d = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(lo, a - d), min(hi, a + d)); }
      tsh(a, a, c);
    } else if (m < c2) {
      int a, b, c = -1, r = rng.ri(100), s = vsz(bad);
      if (!no_constraints && !pc && r >= 48) {
        cur_mt = 1; if (is_bsa) ++D.mv_att[1];
        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);
        continue;
      } else if (uc && s && r < 28) {
        cur_mt = 2; if (is_bsa) ++D.mv_att[2];
        int k = bad[rng.ri(min(s, 18))], x = pi[k]; if (!cand_out_cnt[x]) { if (is_bsa) ++D.mv_noop[2]; continue; }
        int p = pco(x);
        if (p > k + 1) { a = k + 1; b = p - 1; }
        else if (p < k) { int q = s >= 2 && !rng.ri(2) ? bad[rng.ri(s)] : rng.rr(p, k - 1); a = p; b = (q >= p && q < k) ? q : rng.rr(p, k - 1); c = k; }
        else { if (is_bsa) ++D.mv_noop[2]; continue; }
      } else if (s >= 3 && r < 60) {
        cur_mt = 3; if (is_bsa) ++D.mv_att[3];
        int l = rng.ri(100) < 70 ? min(s, 18) : s, x = bad[rng.ri(l)], y = bad[rng.ri(l)];
        if (x == y) { if (is_bsa) ++D.mv_noop[3]; continue; }
        if (x > y) swap(x, y);
        a = x + 1; b = y;
      } else {
        cur_mt = 4; if (is_bsa) ++D.mv_att[4];
        int x = rng.ri(100), l = rng.rr(2, max(2, min(N - 1, x < 45 ? 5 : (x < 78 ? 20 : max(2, N / 3)))));
        a = rng.rr(1, N - l + 1); b = a + l - 1;
      }
      int u = pi[a], v = pi[b];
      if (c < 1) {
        if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[v])) {
          if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[v]) { int p = pci(u); c = p > b ? p : p + 1; }
          else { int p = pco(v); c = p < a ? p : p - 1; }
        } else c = (s && !rng.ri(2)) ? bad[rng.ri(s)] : rng.rr(L[u], R[v]);
      }
      tsh(a, b, c);
    } else if (m < c3) {
      cur_mt = 5; if (is_bsa) ++D.mv_att[5];
      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);
      if (lo >= hi) { if (is_bsa) ++D.mv_noop[5]; continue; }
      int b = (!rng.ri(5) && a < hi) ? a + 1 : ((uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) ? (((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) ? pci(u) + 1 : pco(u) - 1) : rng.rr(lo, hi));
      if (b < lo || b > hi || b == a) { if (is_bsa) ++D.mv_noop[5]; continue; }
      if (a > b) swap(a, b);
      if (b > R[pi[a]] || a < L[pi[b]]) { if (is_bsa) ++D.mv_wpre[5]; continue; }
      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      if (is_bsa) {
        ++D.mv_eval[5];
        if (((++D.probe_eval) & 2047) == 0) {
          ++D.probe_tot[5];
          bool wok = (b >= L[pi[a]] && b <= R[pi[a]] && a >= L[pi[b]] && a <= R[pi[b]]);
          bool dok = true;
          for (int w : tout[pi[a]]) if (pos[w] <= b) { dok = false; break; }
          for (int w : tin[pi[b]]) if (pos[w] >= a) { dok = false; break; }
          if (wok) ++D.probe_win_ok[5];
          if (dok) ++D.probe_dag_ok[5];
          if (wok && dok) ++D.probe_both_ok[5];
        }
      }
      if (acc(dg, de, dc)) {
        if (is_bsa) ++D.mv_accp[5];
        if (st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); }
        else if (is_bsa) ++D.mv_crej[5];
      }
    } else if (m < c4) {
      cur_mt = 6; if (is_bsa) ++D.mv_att[6];
      int a = pu(); if (a >= N) { if (is_bsa) ++D.mv_noop[6]; continue; }
      int l = min(N, R[pi[a]]); if (l <= a) { if (is_bsa) ++D.mv_noop[6]; continue; }
      int b = (uc && sym_ratio > 0.45 && rng.ri(100) < 70 && a > 1 && cand_out_cnt[pi[a - 1]]) ? pco(pi[a - 1]) : rng.rr(a + 1, rng.ri(2) ? min(l, a + max(4, min(60, avg_win))) : l);
      if (b <= a || b > l || a < L[pi[b]]) { if (is_bsa) ++D.mv_wpre[6]; continue; }
      i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
      if (is_bsa) {
        ++D.mv_eval[6];
        if (((++D.probe_eval) & 2047) == 0) {
          ++D.probe_tot[6];
          bool wok = true, dok = true;
          for (int k = a; k <= b && wok; ++k) { int np = a + b - k; if (np < L[pi[k]] || np > R[pi[k]]) wok = false; }
          for (int k = a; k <= b && dok; ++k) for (int w : tout[pi[k]]) if (pos[w] <= b) { dok = false; break; }
          if (wok) ++D.probe_win_ok[6];
          if (dok) ++D.probe_dag_ok[6];
          if (wok && dok) ++D.probe_both_ok[6];
        }
      }
      if (acc(dg, de, dc)) {
        if (is_bsa) ++D.mv_accp[6];
        if (st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); done(); }
        else if (is_bsa) ++D.mv_crej[6];
      }
    } else {
      cur_mt = 7; if (is_bsa) ++D.mv_att[7];
      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) { if (is_bsa) ++D.mv_noop[7]; continue; }
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) { if (is_bsa) ++D.mv_noop[7]; continue; }
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
        else if (is_bsa) ++D.mv_noop[7];
      } else if (y < z && z < x) tsh(y + 1, z, x);
      else if (is_bsa) ++D.mv_noop[7];
    }"""
    assert mv_old in code
    code = code.replace(mv_old, mv_new, 1)

    # Instrument phase_ils
    pils_old = """  double tcap = cap_add(TL * 0.54, 0.24);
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
  }
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = TL - 0.01;
  State cur; cur.init(has_best ? best_pi.data() : inits[0].pi.data());
  i64 lg = best_G; long double lp = best_pts; int sg = 0, rd = 0;
  double tt[] = {0.25, 0.25, 0.25}; int tp[] = {0, 0, 0};
  while (elapsed_sec() < tcap) {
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
    else if (has_best && elapsed_sec() < se) { cur.init(best_pi.data()); run_lns(cur, false, se, rng, true); reg(cur); }"""

    pils_new = """  double t_ms0 = elapsed_sec();
  double tcap = cap_add(TL * 0.54, 0.24);
  for (int i = 0; i < vsz(stv) && elapsed_sec() < tcap; ++i) {
    double s = cap_add(tcap, i ? 0.045 : 0.12); State st; st.init(stv[i].data());
    if (st.cost <= B) { run_vnd(st, false, elapsed_sec() + (s - elapsed_sec()) * 0.55, false); run_lns(st, false, s, rng, false); reg(st); }
  }
  D.t_ms = elapsed_sec() - t_ms0; D.pts_ms = (double)best_pts;
  if (has_best && em) rebuild_candidates(g_alpha(best_G));
  bool apw = ((bt >= 20 && bt < 60) || (bt >= 120 && bt < 180)) && no_constraints && !cost_matters && sym_ratio <= 0.70;
  bool rzb = (dag_pair_lb >= fB(0.997)) || (pinned_cnt > N / 2);
  D.apw_flag = apw; D.rzb_flag = rzb;
  double t_bsa0 = elapsed_sec();
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    bool h = (sym_ratio > 0.65);
    double u = h ? min(1.57, (TL - elapsed_sec()) * 0.75) : min(2.38, (TL - elapsed_sec()) * 0.81);
    if (u > 0.04) {
      D.bsa_ran = true; D.bsa_h = h; D.bsa_u = u;
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);
      if (st.cost > B && st.cost <= fB(1.04)) { ratio_repair(st.pi); st.rebuild_all(); }
      if (st.cost <= B && elapsed_sec() < TL - 0.05) { run_vnd(st, false, cap_add(TL - 0.04, 0.08), false); reg(st); }
      if (em) rebuild_candidates(g_alpha(best_G));
    }
  }
  D.t_bsa = elapsed_sec() - t_bsa0; D.pts_bsa = (double)best_pts;
  D.save_snap("after_bsa", best_pi.data());
  double t_ils0 = elapsed_sec();
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = TL - 0.01;
  State cur; cur.init(has_best ? best_pi.data() : inits[0].pi.data());
  i64 lg = best_G; long double lp = best_pts; int sg = 0, rd = 0;
  double tt[] = {0.25, 0.25, 0.25}; int tp[] = {0, 0, 0};
  while (elapsed_sec() < tcap) {
    ++rd; D.ils_rds = rd;
    if (em && has_best && N >= 40 && elapsed_sec() + 0.14 < tcap) {
      if (!no_constraints && max_active > 25 && rd % 4 == 2 && rd < 16) {
        double tr0 = elapsed_sec(); long double bp0 = best_pts;
        refine_band(rd / 4, cap_add(tcap, 0.26));
        D.t_rb += elapsed_sec() - tr0; ++D.rb_calls; if (best_pts > bp0 + 1e-12L) ++D.rb_imps;
      }
      if (avg_win >= 50 && rd % 5 == 1 && rd < 18 && (no_constraints || rd > 1)) {
        double tr0 = elapsed_sec(); long double bp0 = best_pts;
        cur.init(best_pi.data());
        Rewire{cur, g_alpha(best_G), cap_add(tcap, 0.065)}.run();
        D.t_rw += elapsed_sec() - tr0; ++D.rw_calls; if (best_pts > bp0 + 1e-12L) ++D.rw_imps;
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
    bool si = has_best && best_pts > p0 + 1e-12L; if (si) ++D.ils_sa_imps; p0 = best_pts;
    if (cur.cost > B && cur.cost <= fB(1.04)) { ratio_repair(cur.pi); cur.rebuild_all(); }
    if (cur.cost <= B && elapsed_sec() < se) {
      run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * 0.50, sg >= 2 || rd == 1);
      if (has_best && best_pts > p0 + 1e-12L) { ++D.ils_vnd_imps; p0 = best_pts; }
      run_lns(cur, false, se, rng, true);
      if (has_best && best_pts > p0 + 1e-12L) ++D.ils_lns_imps;
      reg(cur);
    } else if (has_best && elapsed_sec() < se) {
      cur.init(best_pi.data()); run_lns(cur, false, se, rng, true);
      if (has_best && best_pts > p0 + 1e-12L) ++D.ils_lns_imps;
      reg(cur);
    }"""
    assert pils_old in code
    code = code.replace(pils_old, pils_new, 1)

    pils_end_old = """  if (has_best) { i64 g, e, c; bool ok; if (!eval_orig(best_pi.data(), g, e, c, ok)) { has_best = false; for (const auto& cs : inits) if (try_best_chk(cs.pi.data())) break; } }
}"""
    pils_end_new = """  D.t_ils = elapsed_sec() - t_ils0; D.pts_final = (double)best_pts;
  if (has_best) { i64 g, e, c; bool ok; if (!eval_orig(best_pi.data(), g, e, c, ok)) { has_best = false; for (const auto& cs : inits) if (try_best_chk(cs.pi.data())) break; } }
}"""
    assert pils_end_old in code
    code = code.replace(pils_end_old, pils_end_new, 1)

    # Instrument main()
    m_old = """  propagate(false, min(TL * 0.08, 0.25));
  compute_cost_lb();"""
    m_new = """  D.active = (getenv("DIAG_FILE") != nullptr || getenv("SNAP_PREFIX") != nullptr);
  double t0_p = elapsed_sec();
  propagate(false, min(TL * 0.08, 0.25));
  compute_cost_lb();
  D.t_prop = elapsed_sec() - t0_p;"""
    assert m_old in code
    code = code.replace(m_old, m_new, 1)

    m2_old = """  if (has_dag) compute_sidney(cap_add(TL * 0.20, 0.35));
  else for (int i = 0; i < N; ++i) sidney_rk[i] = smith_rk[i];

  vector<CS> inits; int tpi[MAXN + 2]; double tcap = cap_add(TL * 0.22, 0.30);"""
    m2_new = """  double t0_s = elapsed_sec();
  if (has_dag) compute_sidney(cap_add(TL * 0.20, 0.35));
  else for (int i = 0; i < N; ++i) sidney_rk[i] = smith_rk[i];
  D.t_sid = elapsed_sec() - t0_s;
  double t0_e = elapsed_sec();

  vector<CS> inits; int tpi[MAXN + 2]; double tcap = cap_add(TL * 0.22, 0.30);"""
    assert m2_old in code
    code = code.replace(m2_old, m2_new, 1)

    m3_old = """  tcap = cap_add(TL * 0.30, 0.50);
  if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);
  phase_beam_p0(inits, alpha, edge_matters, rng);
  if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }
  phase_ils(inits, alpha, edge_matters, rng);
  print_sol(has_best ? best_pi.data() : inits[0].pi.data());"""
    m3_new = """  D.t_edf = elapsed_sec() - t0_e; D.pts_edf = (double)best_pts;
  double t0_a = elapsed_sec();
  tcap = cap_add(TL * 0.30, 0.50);
  if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);
  D.t_ap = elapsed_sec() - t0_a; D.pts_ap = (double)best_pts;
  double t0_b = elapsed_sec();
  phase_beam_p0(inits, alpha, edge_matters, rng);
  D.t_beam = elapsed_sec() - t0_b; D.pts_beam = (double)best_pts;
  D.save_snap("after_beam", best_pi.data());
  if (has_best && proved_exact) { D.pts_final = (double)best_pts; D.dump(); print_sol(best_pi.data()); return 0; }
  phase_ils(inits, alpha, edge_matters, rng);
  D.save_snap("final", best_pi.data());
  D.dump();
  print_sol(has_best ? best_pi.data() : inits[0].pi.data());"""
    assert m3_old in code
    code = code.replace(m3_old, m3_new, 1)

    (BIN / "v17_diag.cpp").write_text(code)


if __name__ == "__main__":
    make_h1()
    make_h2()
    make_diag()
    print("Generated v17_H1.cpp, v17_H2.cpp, v17_diag.cpp successfully.")
