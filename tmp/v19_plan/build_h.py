#!/usr/bin/env python3
"""Build v18 H0, H1, H2 (with lightweight stage-boundary & ILS attribution logging)
and v18_snap (captures 1/3 and 2/3 main-SA state & Sinkhorn dual snapshots for Stage 3.C offline test).
All outputs live under tmp/v19_work/src_h/. Root solution_readable.cpp is never modified.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "tmp" / "v19_work" / "src_h"
OUT.mkdir(parents=True, exist_ok=True)
BASE = (ROOT / "solution_readable.cpp").read_text()

OLD_RNG = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
NEW_RNG = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'


def add_seed_hook(code: str) -> str:
    assert OLD_RNG in code
    return code.replace(OLD_RNG, NEW_RNG, 1)


def instrument_stage_log(code: str) -> str:
    """Add stage-boundary timing, best (pts, G, E, C), bsa_ran, and ILS sub-phase attribution.
    Zero work in inner SA/VND/beam loops; writes JSON to HLOG_FILE if set, and stage permutations if HPERM_PREFIX is set.
    """
    code = "#include <string>\n" + code
    hlog_struct = """
struct HLog {
  bool on = false;
  bool bsa_ran = false, bsa_h = false, apw = false, rzb = false;
  double t_prop = 0, t_sid = 0, t_edf = 0, t_ap = 0, t_beam = 0, t_ms = 0, t_bsa = 0, t_ils = 0;
  double t_rb = 0, t_rw = 0, t_isa = 0, t_ivnd = 0, t_ilns = 0, t_istag = 0;
  int ils_rds = 0, rb_calls = 0, rb_imps = 0, rw_calls = 0, rw_imps = 0;
  int isa_imps = 0, ivnd_imps = 0, ilns_imps = 0, istag_imps = 0;
  double rb_gain = 0, rw_gain = 0, isa_gain = 0, ivnd_gain = 0, ilns_gain = 0, istag_gain = 0;
  struct Stg { double t, pts; i64 G, E, C; bool ok; };
  Stg st_edf{}, st_ap{}, st_beam{}, st_ms{}, st_bsa{}, st_final{};
  Stg snap(const char* tag) {
    Stg s{elapsed_sec(), has_best ? (double)best_pts : 0.0, has_best ? best_G : 0, has_best ? best_E : 0, has_best ? best_cost : 0, has_best};
    const char* pfx = getenv("HPERM_PREFIX");
    if (pfx && *pfx && has_best) {
      string fn = string(pfx) + "." + tag + ".out";
      if (FILE* f = fopen(fn.c_str(), "w")) {
        for (int k = 1; k <= N; ++k) fprintf(f, "%s%d", k > 1 ? " " : "", best_pi[k] + 1);
        fprintf(f, "\\n"); fclose(f);
      }
    }
    return s;
  }
  void dump() {
    const char* fn = getenv("HLOG_FILE");
    if (!fn || !*fn) return;
    FILE* f = fopen(fn, "w");
    if (!f) return;
    auto ws = [&](const char* nm, const Stg& s, bool comma) {
      fprintf(f, "  \\"%s\\": {\\"t\\": %.4f, \\"pts\\": %.6f, \\"G\\": %lld, \\"E\\": %lld, \\"C\\": %lld, \\"ok\\": %d}%s\\n",
              nm, s.t, s.pts, (long long)s.G, (long long)s.E, (long long)s.C, (int)s.ok, comma ? "," : "");
    };
    fprintf(f, "{\\n");
    fprintf(f, "  \\"N\\": %d, \\"M\\": %d, \\"B\\": %lld, \\"Q_s\\": %lld, \\"bsa_ran\\": %d, \\"bsa_h\\": %d, \\"apw\\": %d, \\"rzb\\": %d, \\"dense_pins\\": %d,\\n",
            N, M, (long long)B, (long long)Q_s, (int)bsa_ran, (int)bsa_h, (int)apw, (int)rzb, (int)dense_pins);
    fprintf(f, "  \\"times\\": {\\"prop\\": %.4f, \\"sid\\": %.4f, \\"edf\\": %.4f, \\"ap\\": %.4f, \\"beam\\": %.4f, \\"ms\\": %.4f, \\"bsa\\": %.4f, \\"ils\\": %.4f, \\"rb\\": %.4f, \\"rw\\": %.4f, \\"isa\\": %.4f, \\"ivnd\\": %.4f, \\"ilns\\": %.4f, \\"istag\\": %.4f},\\n",
            t_prop, t_sid, t_edf, t_ap, t_beam, t_ms, t_bsa, t_ils, t_rb, t_rw, t_isa, t_ivnd, t_ilns, t_istag);
    fprintf(f, "  \\"ils\\": {\\"rds\\": %d, \\"rb_calls\\": %d, \\"rb_imps\\": %d, \\"rb_gain\\": %.6f, \\"rw_calls\\": %d, \\"rw_imps\\": %d, \\"rw_gain\\": %.6f, \\"sa_imps\\": %d, \\"sa_gain\\": %.6f, \\"vnd_imps\\": %d, \\"vnd_gain\\": %.6f, \\"lns_imps\\": %d, \\"lns_gain\\": %.6f, \\"stag_imps\\": %d, \\"stag_gain\\": %.6f},\\n",
            ils_rds, rb_calls, rb_imps, rb_gain, rw_calls, rw_imps, rw_gain, isa_imps, isa_gain, ivnd_imps, ivnd_gain, ilns_imps, ilns_gain, istag_imps, istag_gain);
    ws("st_edf", st_edf, true);
    ws("st_ap", st_ap, true);
    ws("st_beam", st_beam, true);
    ws("st_ms", st_ms, true);
    ws("st_bsa", st_bsa, true);
    ws("st_final", st_final, false);
    fprintf(f, "}\\n");
    fclose(f);
  }
} HL;
"""
    anchor1 = "double best_fast = -1e30;"
    assert anchor1 in code
    code = code.replace(anchor1, anchor1 + hlog_struct, 1)

    # Instrument main()
    m1 = "  propagate(false, min(TL * 0.08, 0.25));\n  compute_cost_lb();"
    m1_new = "  HL.on = (getenv(\"HLOG_FILE\") != nullptr || getenv(\"HPERM_PREFIX\") != nullptr);\n  double hl_t0 = elapsed_sec();\n  propagate(false, min(TL * 0.08, 0.25));\n  compute_cost_lb();\n  HL.t_prop = elapsed_sec() - hl_t0;"
    assert m1 in code
    code = code.replace(m1, m1_new, 1)

    m2 = "  if (has_dag) compute_sidney(cap_add(TL * 0.20, 0.35));\n  else for (int i = 0; i < N; ++i) sidney_rk[i] = smith_rk[i];"
    m2_new = "  double hl_ts = elapsed_sec();\n  if (has_dag) compute_sidney(cap_add(TL * 0.20, 0.35));\n  else for (int i = 0; i < N; ++i) sidney_rk[i] = smith_rk[i];\n  HL.t_sid = elapsed_sec() - hl_ts;\n  double hl_te = elapsed_sec();"
    assert m2 in code
    code = code.replace(m2, m2_new, 1)

    m3 = """  tcap = cap_add(TL * 0.30, 0.50);
  if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);
  phase_beam_p0(inits, alpha, edge_matters, rng);
  if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }
  phase_ils(inits, alpha, edge_matters, rng);
  print_sol(has_best ? best_pi.data() : inits[0].pi.data());"""
    m3_new = """  HL.t_edf = elapsed_sec() - hl_te; HL.st_edf = HL.snap("edf");
  double hl_ta = elapsed_sec();
  tcap = cap_add(TL * 0.30, 0.50);
  if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);
  HL.t_ap = elapsed_sec() - hl_ta; HL.st_ap = HL.snap("ap");
  double hl_tb = elapsed_sec();
  phase_beam_p0(inits, alpha, edge_matters, rng);
  HL.t_beam = elapsed_sec() - hl_tb; HL.st_beam = HL.snap("beam");
  if (has_best && proved_exact) { HL.st_final = HL.snap("final"); HL.dump(); print_sol(best_pi.data()); return 0; }
  phase_ils(inits, alpha, edge_matters, rng);
  HL.st_final = HL.snap("final"); HL.dump();
  print_sol(has_best ? best_pi.data() : inits[0].pi.data());"""
    assert m3 in code
    code = code.replace(m3, m3_new, 1)

    # Also catch early returns in main()
    code = code.replace(
        "if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }",
        "if (has_best && proved_exact) { HL.st_final = HL.snap(\"final\"); HL.dump(); print_sol(best_pi.data()); return 0; }",
        1,
    )
    code = code.replace(
        "if (!edge_matters && has_best && best_cost <= dag_pair_lb) { print_sol(best_pi.data()); return 0; }",
        "if (!edge_matters && has_best && best_cost <= dag_pair_lb) { HL.st_final = HL.snap(\"final\"); HL.dump(); print_sol(best_pi.data()); return 0; }",
        1,
    )
    return code


def make_h_variant(mode: str) -> str:
    """mode in ('H0', 'H1', 'H2')."""
    code = instrument_stage_log(add_seed_hook(BASE))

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
  }"""

    extra_bsa = "21.75" if mode == "H1" else "0.0"
    extra_ils = "21.75" if mode == "H2" else "0.0"

    pils_new = f"""  double hl_tms = elapsed_sec();
  double tcap = cap_add(TL * 0.54, 0.24);
  for (int i = 0; i < vsz(stv) && elapsed_sec() < tcap; ++i) {{
    double s = cap_add(tcap, i ? 0.045 : 0.12); State st; st.init(stv[i].data());
    if (st.cost <= B) {{ run_vnd(st, false, elapsed_sec() + (s - elapsed_sec()) * 0.55, false); run_lns(st, false, s, rng, false); reg(st); }}
  }}
  HL.t_ms = elapsed_sec() - hl_tms; HL.st_ms = HL.snap("ms");
  if (has_best && em) rebuild_candidates(g_alpha(best_G));
  bool apw = ((bt >= 20 && bt < 60) || (bt >= 120 && bt < 180)) && no_constraints && !cost_matters && sym_ratio <= 0.70;
  bool rzb = (dag_pair_lb >= fB(0.997)) || (pinned_cnt > N / 2);
  HL.apw = apw; HL.rzb = rzb;
  double hl_end = TL;
  double hl_tbsa = elapsed_sec();
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {{
    bool h = (sym_ratio > 0.65);
    double u = h ? min(1.57, (TL - elapsed_sec()) * 0.75) : min(2.38, (TL - elapsed_sec()) * 0.81);
    if (u > 0.04) {{
      HL.bsa_ran = true; HL.bsa_h = h;
      double extra_b = {extra_bsa};
      hl_end = TL + extra_b;
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u + extra_b, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);
      if (st.cost > B && st.cost <= fB(1.04)) {{ ratio_repair(st.pi); st.rebuild_all(); }}
      if (st.cost <= B && elapsed_sec() < hl_end - 0.05) {{ run_vnd(st, false, cap_add(hl_end - 0.04, 0.08), false); reg(st); }}
      if (em) rebuild_candidates(g_alpha(best_G));
    }}
  }}
  HL.t_bsa = elapsed_sec() - hl_tbsa; HL.st_bsa = HL.snap("bsa");
  double hl_tils = elapsed_sec();
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = hl_end + {extra_ils} - 0.01;
  State cur; cur.init(has_best ? best_pi.data() : inits[0].pi.data());
  i64 lg = best_G; long double lp = best_pts; int sg = 0, rd = 0;
  double tt[] = {{0.25, 0.25, 0.25}}; int tp[] = {{0, 0, 0}};
  while (elapsed_sec() < tcap) {{
    ++rd; HL.ils_rds = rd;
    if (em && has_best && N >= 40 && elapsed_sec() + 0.14 < tcap) {{
      if (!no_constraints && max_active > 25 && rd % 4 == 2 && rd < 16) {{
        double tr0 = elapsed_sec(); long double bp0 = best_pts;
        refine_band(rd / 4, cap_add(tcap, 0.26));
        HL.t_rb += elapsed_sec() - tr0; ++HL.rb_calls;
        if (best_pts > bp0 + 1e-12L) {{ ++HL.rb_imps; HL.rb_gain += (double)(best_pts - bp0); }}
      }}
      if (avg_win >= 50 && rd % 5 == 1 && rd < 18 && (no_constraints || rd > 1)) {{
        double tr0 = elapsed_sec(); long double bp0 = best_pts;
        cur.init(best_pi.data());
        Rewire{{cur, g_alpha(best_G), cap_add(tcap, 0.065)}}.run();
        HL.t_rw += elapsed_sec() - tr0; ++HL.rw_calls;
        if (best_pts > bp0 + 1e-12L) {{ ++HL.rw_imps; HL.rw_gain += (double)(best_pts - bp0); }}
      }}
    }}
    double lf = tcap - elapsed_sec(); if (lf < 0.012) break;
    double s = min(0.24, lf), se = elapsed_sec() + s;
    if (sg >= 2 && rd % 3 == 2 && el.size() >= 2) {{
      VI g; for (int i = 0; i < vsz(el); ++i) if (!has_best || el[i].first >= best_pts * 0.985L) g.push_back(i);
      if (g.size() >= 2) cur.init(el[g[rng.ri(vsz(g))]].second.data());
      else if (has_best) cur.init(best_pi.data());
    }} else if (has_best) cur.init(best_pi.data());
    int k = (rd - 1) % 3, ps = tp[k] + (sg >= 3 ? min(10, sg) : 0);
    if (ps > 0 && rd > 1) perturb(cur, rng, min(ps, max(4, min(20, N / 8))));
    double es = (sg >= 3 && rd % 3 == 0) ? max(sr, 0.42) : sr; long double p0 = best_pts;
    double tsa0 = elapsed_sec();
    if (es > 0.04) run_sa(cur, elapsed_sec() + s * es, rng, tt[k], 0.25);
    HL.t_isa += elapsed_sec() - tsa0;
    bool si = has_best && best_pts > p0 + 1e-12L;
    if (si) {{ ++HL.isa_imps; HL.isa_gain += (double)(best_pts - p0); }}
    p0 = best_pts;
    if (cur.cost > B && cur.cost <= fB(1.04)) {{ ratio_repair(cur.pi); cur.rebuild_all(); }}
    if (cur.cost <= B && elapsed_sec() < se) {{
      double tv0 = elapsed_sec(); long double pv0 = best_pts;
      run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * 0.50, sg >= 2 || rd == 1);
      HL.t_ivnd += elapsed_sec() - tv0;
      if (has_best && best_pts > pv0 + 1e-12L) {{ ++HL.ivnd_imps; HL.ivnd_gain += (double)(best_pts - pv0); pv0 = best_pts; }}
      double tl0 = elapsed_sec();
      run_lns(cur, false, se, rng, true); reg(cur);
      HL.t_ilns += elapsed_sec() - tl0;
      if (has_best && best_pts > pv0 + 1e-12L) {{ ++HL.ilns_imps; HL.ilns_gain += (double)(best_pts - pv0); }}
    }} else if (has_best && elapsed_sec() < se) {{
      double tl0 = elapsed_sec(); long double pv0 = best_pts;
      cur.init(best_pi.data()); run_lns(cur, false, se, rng, true); reg(cur);
      HL.t_ilns += elapsed_sec() - tl0;
      if (has_best && best_pts > pv0 + 1e-12L) {{ ++HL.ilns_imps; HL.ilns_gain += (double)(best_pts - pv0); }}
    }}
    bool vi = has_best && best_pts > p0 + 1e-12L;
    if (si || (es >= 0.12 && vi && ps > 0)) sr = min(0.65, sr * 1.25 + 0.06);
    else if (es > 0.04) sr = max(sf, sr * 0.78);
    if (vi && !si && !ps) sr = max(sf, sr * 0.88);
    if (has_best && best_pts > lp + 1e-12L) {{
      lp = best_pts; sg = 0;
      if (em && llabs(best_G - lg) > max(2000LL, (Q_s + lg) / 50)) {{ lg = best_G; rebuild_candidates(g_alpha(best_G)); }}
    }} else {{
      ++sg;
      if (has_best && elapsed_sec() < tcap) {{
        double ts0 = elapsed_sec(); long double pv0 = best_pts;
        cur.init(best_pi.data()); run_vnd(cur, false, cap_add(tcap, 0.05), sg % 2 == 0); run_lns(cur, false, cap_add(tcap, 0.06), rng, true);
        HL.t_istag += elapsed_sec() - ts0;
        if (best_pts > pv0 + 1e-12L) {{ ++HL.istag_imps; HL.istag_gain += (double)(best_pts - pv0); }}
        if (best_pts > lp + 1e-12L) {{ lp = best_pts; sg = 0; }}
      }}
      if (sg >= 8) sg = 0;
    }}
  }}
  HL.t_ils = elapsed_sec() - hl_tils;"""
    assert pils_old in code, f"pils_old not found for {mode}"
    return code.replace(pils_old, pils_new, 1)


def make_snap_c() -> str:
    """Build v18_snap_c: runs v18, dumps 1/3 and 2/3 main SA snapshots AND evaluates
    offline cut-point ranking keys (V=live e, C0=snap e, C1=snap w, C2=snap d) with equal candidate proposals!
    """
    code = add_seed_hook(BASE)
    code = "#include <string>\n" + code

    # Cache Sinkhorn duals & metadata from rebuild_candidates (with validity mask per row/col)
    sk_old = """NOINL bool sinkhorn_duals(int sz, double km[MAXN + 1][MAXN + 1], const double* rmx,
                          double s1, double s2, int cn, double* out_u, double* out_v, bool overwrite_valid_only) {"""
    sk_new = """NOINL bool sinkhorn_duals(int sz, double km[MAXN + 1][MAXN + 1], const double* rmx,
                          double s1, double s2, int cn, double* out_u, double* out_v, bool overwrite_valid_only,
                          bool* out_uok = nullptr, bool* out_vok = nullptr) {"""
    assert sk_old in code
    code = code.replace(sk_old, sk_new, 1)

    sk2_old = """  for (int i = 0; i < sz; ++i) {
    if (rs[i] > 1e-300) out_u[i] = rmx[i] - tau * log(rs[i]);
    else if (!overwrite_valid_only) out_u[i] = 0.0;
    if (cs[i] > 1e-300) out_v[i] = -tau * log(cs[i]);
    else if (!overwrite_valid_only) out_v[i] = 0.0;
  }
  return true;"""
    sk2_new = """  for (int i = 0; i < sz; ++i) {
    bool uok = rs[i] > 1e-300, vok = cs[i] > 1e-300;
    if (uok) out_u[i] = rmx[i] - tau * log(rs[i]);
    else if (!overwrite_valid_only) out_u[i] = 0.0;
    if (vok) out_v[i] = -tau * log(cs[i]);
    else if (!overwrite_valid_only) out_v[i] = 0.0;
    if (out_uok) out_uok[i] = uok && isfinite(out_u[i]);
    if (out_vok) out_vok[i] = vok && isfinite(out_v[i]);
  }
  return true;"""
    assert sk2_old in code
    code = code.replace(sk2_old, sk2_new, 1)

    # Add cache vars right before rebuild_candidates
    cache_vars = """
static bool csnap_ok = false, csnap_sk = false, csnap_prob_flip = false;
static double csnap_alpha = 0.0, csnap_cp = 0.0;
static double csnap_u[MAXN], csnap_v[MAXN];
static bool csnap_uok[MAXN], csnap_vok[MAXN];
"""
    reb_sig = "NOINL void rebuild_candidates(double alpha) {"
    assert reb_sig in code
    code = code.replace(reb_sig, cache_vars + "\n" + reb_sig, 1)

    # Track flip_problem
    fp_sig = "NOINL void flip_problem() {"
    assert fp_sig in code
    code = code.replace(fp_sig, fp_sig + "\n  csnap_prob_flip = !csnap_prob_flip;", 1)

    # Populate csnap inside rebuild_candidates
    reb_sk_call = "    usk = sinkhorn_duals(N, km, rmx, s1, s2, cn, sdu, sdv, false);\n  }"
    reb_sk_new = """    usk = sinkhorn_duals(N, km, rmx, s1, s2, cn, sdu, sdv, false, csnap_uok, csnap_vok);
    if (!csnap_prob_flip) {
      csnap_ok = true; csnap_alpha = alpha; csnap_cp = cp; csnap_sk = usk;
      for (int i = 0; i < N; ++i) {
        csnap_u[i] = sdu[i]; csnap_v[i] = sdv[i];
        if (!usk) csnap_uok[i] = csnap_vok[i] = false;
      }
    }
  } else if (!csnap_prob_flip) {
    csnap_ok = false; csnap_sk = false;
    for (int i = 0; i < N; ++i) csnap_uok[i] = csnap_vok[i] = false;
  }"""
    assert reb_sk_call in code
    code = code.replace(reb_sk_call, reb_sk_new, 1)

    # Add offline snapshot evaluator right before run_sa
    eval_fn = """
NOINL void eval_c_snapshot(const State& st, double pr, const char* tag) {
  const char* pfx = getenv("CSNAP_PREFIX");
  if (!pfx || !*pfx) return;
  // Compare 4 cut rankings on the exact same snapshot state `st`:
  // 0=V (live alpha e), 1=C0 (snap alpha e), 2=C1 (snap w = e - cp*m), 3=C2 (snap d = w - a_u - b_v)
  // For each ranking, take top-18 worst cuts (excluding pinned-pinned if possible),
  // and evaluate ALL candidate-out single-block moves from each cut k (top-12 cand_out[pi[k]]):
  //   - exact blk_cout / short-block / 1-node moves that create edge (pi[k] -> v)
  // Measure: (a) feasible improving moves (strictly better log-obj & cost<=B),
  //          (b) sum/mean/best actual log-score delta of feasible moves,
  //          (c) mean cost delta (dc * invB) of feasible improving moves,
  //          (d) Jaccard overlap with V's top-18 cuts.
  double live_a = g_alpha(st.G);
  double f0 = log((double)max(1LL, Q_s + st.G)) - invB * st.cost - 2.0e-6 * st.E;
  auto get_top18 = [&](int mode) {
    VPD v; v.reserve(N - 1);
    auto key_of = [&](int u, int w) -> double {
      double e_live = e_val(u, w, live_a);
      if (mode == 0 || !csnap_ok || csnap_prob_flip || forbid_adj[u][w]) return e_live;
      double e_s = e_val(u, w, csnap_alpha);
      if (mode == 1) return e_s;
      double ww = e_s - csnap_cp * meet_cost[u][w];
      if (mode == 2) return ww;
      if (csnap_sk && csnap_uok[u] && csnap_vok[w]) return ww - csnap_u[u] - csnap_v[w];
      return e_live;
    };
    for (int k = 1; k < N; ++k) if (!(is_pinned[st.pi[k]] && is_pinned[st.pi[k + 1]])) v.emplace_back(key_of(st.pi[k], st.pi[k + 1]), k);
    if (v.empty()) for (int k = 1; k < N; ++k) v.emplace_back(key_of(st.pi[k], st.pi[k + 1]), k);
    int tk = min(18, vsz(v)); topk(v, tk, true);
    VI r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
    return r;
  };
  VI top[4];
  for (int m = 0; m < 4; ++m) top[m] = get_top18(m);
  string fn = string(pfx) + "." + tag + ".json";
  FILE* f = fopen(fn.c_str(), "w");
  if (!f) return;
  fprintf(f, "{\\"tag\\":\\"%s\\",\\"pr\\":%.4f,\\"N\\":%d,\\"st_cb\\":%.5f,\\"st_feas\\":%d,\\"csnap_sk\\":%d,\\"modes\\":{",
          tag, pr, N, st.cost * invB, (int)(st.cost <= B), (int)csnap_sk);
  const char* mn[4] = {"V", "C0", "C1", "C2"};
  for (int m = 0; m < 4; ++m) {
    // Evaluate equal candidate set: for each k in top[m], for top-12 cand_out[pi[k]],
    // test (1) single-node shift of v=cand_out[u][j] to right after k,
    //      (2) short-block shift h=2..4 of [p..p+h-1] to right after k,
    //      (3) blk_cout-style segment shift (p>k+1: move [k+1..p-1] to candidate target or right after p).
    // Keep it 100% deterministic and equal-budget per mode!
    int tot_cand = 0, struct_ok = 0, feas_ok = 0, feas_imp = 0, log_imp_any = 0;
    double sum_df_imp = 0.0, max_df = -1e9, sum_dc_imp = 0.0, sum_df_feas = 0.0;
    for (int k : top[m]) {
      int u = st.pi[k];
      int lim = min(12, cand_out_cnt[u]);
      for (int j = 0; j < lim; ++j) {
        int v = cand_out[u][j], p = st.pos[v];
        if (p == k || p == k + 1) continue;
        // Test h = 1..min(4, cap) moving [p..p+h-1] to right after pi[k]
        int cap = min(4, p > k + 1 ? N - p + 1 : k - p);
        for (int h = 1; h <= cap; ++h) {
          ++tot_cand;
          int a = p > k + 1 ? k + 1 : p;
          int b = p > k + 1 ? p - 1 : p + h - 1;
          int c = p > k + 1 ? p + h - 1 : k;
          int x, y, z; sh_rng(a, b, c, x, y, z);
          if (!st.can_shift_r(x, y, z)) continue;
          ++struct_ok;
          i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
          double f1 = log((double)max(1LL, Q_s + st.G + dg)) - invB * (st.cost + dc) - 2.0e-6 * (st.E + de);
          double df = f1 - f0;
          if (df > 1e-12) ++log_imp_any;
          if (st.cost + dc <= B) {
            ++feas_ok;
            sum_df_feas += df;
            if (df > max_df) max_df = df;
            if (df > 1e-12) { ++feas_imp; sum_df_imp += df; sum_dc_imp += dc * invB; }
          }
        }
      }
    }
    int ov = 0;
    for (int x : top[m]) for (int y : top[0]) if (x == y) ++ov;
    fprintf(f, "%s\\"%s\\":{\\"tot\\":%d,\\"sok\\":%d,\\"fok\\":%d,\\"fimp\\":%d,\\"limp\\":%d,\\"sum_df_imp\\":%.7f,\\"max_df\\":%.7f,\\"sum_dc_imp\\":%.7f,\\"sum_df_feas\\":%.7f,\\"ov_V\\":%d}",
            m ? "," : "", mn[m], tot_cand, struct_ok, feas_ok, feas_imp, log_imp_any, sum_df_imp, max_df > -1e8 ? max_df : 0.0, sum_dc_imp, sum_df_feas, ov);
  }
  fprintf(f, "}}\\n");
  fclose(f);
}
"""
    sa_sig = "NOINL void run_sa(State& st, double tcap, Rng& rng, double t0 = 1.0, double t1 = 1.0, bool pc = false) {"
    assert sa_sig in code
    code = code.replace(sa_sig, eval_fn + "\n" + sa_sig, 1)

    sa_head = "  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0;"
    sa_head_new = sa_head + "\n  bool sn1 = false, sn2 = false, sn_on = (!pc && dur > 1.0 && getenv(\"CSNAP_PREFIX\") != nullptr);"
    assert sa_head in code
    code = code.replace(sa_head, sa_head_new, 1)

    t_upd = "      T = T0 * exp(lr * pr);"
    t_upd_new = """      T = T0 * exp(lr * pr);
      if (sn_on) {
        if (!sn1 && pr >= 0.333) { sn1 = true; eval_c_snapshot(st, pr, "p33"); }
        if (!sn2 && pr >= 0.667) { sn2 = true; eval_c_snapshot(st, pr, "p67"); }
      }"""
    assert t_upd in code
    code = code.replace(t_upd, t_upd_new, 1)
    return code


def main():
    for mode in ("H0", "H1", "H2"):
        (OUT / f"v18_{mode}.cpp").write_text(make_h_variant(mode))
    (OUT / "v18_snap_c.cpp").write_text(make_snap_c())
    print("Generated v18_H0.cpp, v18_H1.cpp, v18_H2.cpp, v18_snap_c.cpp successfully.")


if __name__ == "__main__":
    main()
