#!/usr/bin/env python3
"""v20 solution_readable.cpp + engine -> v21 readable. usage: port.py IN OUT"""
import sys, os
s = open(sys.argv[1]).read()
def rep(a, b, n=1):
    global s
    assert s.count(a) == n, (s.count(a), a[:100])
    s = s.replace(a, b)
def cut(a, b):  # drop [a, b)
    global s
    i = s.index(a); j = s.index(b, i); s = s[:i] + s[j:]
eng = open(os.environ.get("ENG", "tmp/v21/engine_final.inc")).read()
cut("NOINL void run_sa(State& st,", "NOINL void repair_budget(")
rep("NOINL void repair_budget(", eng + "\nNOINL void repair_budget(")
rep("  run_sa(st, tcap, rng, 1.0, 1.0, true);\n", "  run_eng(st, tcap, tcap, rng);\n")
cut("NOINL void perturb(", "NOINL void print_sol(")
i = s.index("NOINL void refine_band(int pass"); j = s.index("NOINL void phase_ils("); s = s[:i] + s[j:]
i = s.rindex("//", 0, s.index("struct Rewire {")) if False else s.index("struct Rewire {")
j = s.index("NOINL bool try_cand_blk("); s = s[:i] + s[j:]
rep("  if (st.cost <= B) { try_st(st); return; }\n  if (elapsed_sec() < tcap) run_vnd(st, true, tcap, true);", "  if (st.cost <= B) try_st(st);\n  else if (!has_best && elapsed_sec() < tcap) run_vnd(st, true, tcap, true);")
# final phase
i = s.index("  vector<pair<long double, Arr>> el;"); j = s.index("  double tcap = cap_add(TL * 0.54, 0.24);"); s = s[:i] + s[j:]
rep("run_lns(st, false, s, rng, false); reg(st); }", "run_lns(st, false, s, rng, false); }")
i = s.index("  bool apw = ((bt >= 20"); j = s.index("  static int tpi[MAXN + 2];\n  if (no_constraints && has_best)"); 
s = s[:i] + """  if (has_best && elapsed_sec() < TL - 0.02) {
    State st; st.init(best_pi.data()); double t = elapsed_sec(), e = TL - 0.005;
    run_eng(st, t + (e - t) * 0.7, e, rng);
  }
""" + s[j:]
rep("  int bt = (!inits.empty() && inits[0].feas) ? inits[0].tag : 0;\n", "")
# beam only where it is near exact, or when nothing feasible is known
rep("  if (do_bm && elapsed_sec() < tcap) {", """  // Wide windows leave the annealer free to reach anything the beam finds.
  // Narrower ones do not: online test 3 loses 2 points without the beam.
  double ww = 0; for (int i = 0; i < N; ++i) ww += origR[i] - origL[i] + 1;
  if (has_best && !dense_pins && max_active > 64 && !no_win && ww > 0.6 * N * N) do_bm = false;
  if (do_bm && elapsed_sec() < tcap) {""")
open(sys.argv[2], "w").write(s)
