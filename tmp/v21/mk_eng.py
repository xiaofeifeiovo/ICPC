#!/usr/bin/env python3
"""base.cpp + eng.inc -> eng.cpp (env-driven prototype)."""
from pathlib import Path
R = Path(__file__).resolve().parents[2]
s = (R / "tmp/v21/src/base.cpp").read_text()
def rep(a, b, n=1):
    global s
    assert s.count(a) == n, (s.count(a), a)
    s = s.replace(a, b)
rep("NOINL void repair_budget(State& st, double tcap, Rng& rng) {", open(R / "tmp/v21/eng.inc").read() + "\nNOINL void repair_budget(State& st, double tcap, Rng& rng) {")
rep("u += XT; run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);",
 """static double FR = envd("FR", 0.7), OOT = envd("OOT", 0.03), ENG = envd("ENG", 1);
      if (OOT > 0) u = TL - OOT - elapsed_sec();
      u += XT; double t_0 = elapsed_sec();
      if (ENG > 0) { run_eng(st, t_0 + u * FR, t_0 + u, rng); if (has_best) st.init(best_pi.data()); }
      else { run_sa(st, t_0 + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5); }""")
rep("bool do_bm = (", 'static double SKB = envd("SKB", 1); bool do_bm = (SKB > 0 && has_best && !dense_pins && max_active > 64) ? false : (')
rep("double tcap = cap_add(TL * 0.54, 0.24);", 'static double SKV = envd("SKV", 0); double tcap = cap_add(TL * 0.54, SKV > 0 && has_best ? -1 : 0.24);')
rep("i < (cost_matters ? 5 : 2) &&", 'i < min(cost_matters ? 5 : 2, has_best ? (int)envd("GR", 5) : 5) &&')
rep("if (edge_matters && elapsed_sec() < tcap) phase_ap(", 'static double SKA = envd("SKA", 0); if (edge_matters && elapsed_sec() < tcap && !(SKA > 0 && has_best)) phase_ap(')
rep("i < 6; ++i) if ((i < 4 || has_dag)", 'i < (has_best ? (int)envd("NE", 6) : 6); ++i) if ((i < 4 || has_dag)')
rep("if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65)", 'static double ALL = envd("ALL", 1); if (has_best && (ALL > 0 || (!apw && !dense_pins && !rzb) || sym_ratio > 0.65)')
rep("max_active <= 64 ? min(0.95, TL * 0.25) : min(1.32, TL * 0.34));", "max_active <= 64 ? min(0.95, TL * 0.25) : min(1.32, TL * 0.34)); static double BT = envd(\"BT\", 0), LNK = envd(\"LNK\", 1); if (BT > 0 && !dense_pins && has_best) tcap = cap_add(TL * 0.56, BT);")
rep("bool linked = !no_constraints &&", "bool linked = !no_constraints && LNK > 0 &&")
s = s.replace("1.00 * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))", "CPS * sqrt(1.0 + max(mu_lam, cb > 0.85 ? CPB : 0.0))").replace("min(3.5, sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0)))", "min(3.5, CPS * sqrt(1.0 + max(mu_lam, cb > 0.85 ? CPB : 0.0)))")
rep("static float alt_mc[MAXN][MAXN];", """static float alt_mc[MAXN][MAXN]; static double CPS = envd("CPS", 1), CPB = envd("CPB", 6), MXW = envd("MXW", 0.5), MXT = envd("MXT", 0.30);""")
rep("double tau = sqrt(var) * 0.10;", "static double STAU = envd(\"STAU\", 0.10); double tau = sqrt(var) * STAU;")
rep("double t = max(1e-8, 0.30 * w_spread);", "double t = max(1e-8, MXT * w_spread);")
rep("float mv = 0.5f * (meet_cost[u][v] + (float)(", "float mv = (float)(1 - MXW) * meet_cost[u][v] + (float)MXW * ((float)(")
(R / "tmp/v21/src/eng.cpp").write_text(s)
