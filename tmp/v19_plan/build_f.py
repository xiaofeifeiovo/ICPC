#!/usr/bin/env python3
"""Build Track F variants: V_feat, F_cut, F_long (SEED-hooked, prod compress check, and diag)."""
import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / "tmp" / "v19_r2_work"
SRC_DIR = WORK / "src_f"
SRC_DIR.mkdir(parents=True, exist_ok=True)

BASE_SRC = (ROOT / "solution_readable.cpp").read_text()

OLD_RNG = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
NEW_RNG = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'

DECL_ANCHOR = "bool has_dag = false, intervals_tight = false, no_constraints = false, no_win = false, has_pinned = false, dense_pins = false, cost_matters = false, proved_exact = false;"
READ_S_ANCHOR = "  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) R_mat[i][j] = (int16_t)in.milli();"

SA_BLOCK_OLD = """  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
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


def add_seed_hook(code: str) -> str:
    assert OLD_RNG in code
    return code.replace(OLD_RNG, NEW_RNG, 1)


def make_f_variant(kind: str) -> str:
    """kind in {'V_feat', 'F_cut', 'F_long'}."""
    code = BASE_SRC
    assert DECL_ANCHOR in code
    code = code.replace(DECL_ANCHOR, DECL_ANCHOR + "\nbool sparse_gain = false;", 1)

    feat_snippet = """  if (N >= 250) {
    i64 c50 = 0, c10 = 0, tot = (i64)N * (N - 1);
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) if (i != j) {
      i32 s = S_mat[i][j];
      if (s >= 50000) ++c50;
      if (s <= 10000) ++c10;
    }
    double d50 = (double)c50 / tot, d10 = (double)c10 / tot;
    sparse_gain = (d50 >= 0.03 && d50 <= 0.25 && d10 >= 0.65);
  }
"""
    assert READ_S_ANCHOR in code
    code = code.replace(READ_S_ANCHOR, feat_snippet + READ_S_ANCHOR, 1)

    u_mod = "      u += fd;\n" if kind == "F_long" else ""
    tcap_line = "  tcap = TL - 0.01 - fd;" if kind == "F_cut" else "  tcap = TL - 0.01;"
    if kind == "V_feat":
        # Keep identical feature calculation; compute fd into volatile sink so compiler cannot drop feature scan
        sa_new = """  double fd = 0.0;
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    bool h = (sym_ratio > 0.65);
    double r = TL - elapsed_sec();
    double u = h ? min(1.57, r * 0.75) : min(2.38, r * 0.81);
    if (sparse_gain && !h && !dense_pins && !rzb && u > 1.0) fd = min(0.22, max(0.0, r - u - 0.30));
    static volatile double _vf_sink = 0.0; _vf_sink = fd; (void)_vf_sink;
    if (u > 0.04) {
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);
      if (st.cost > B && st.cost <= fB(1.04)) { ratio_repair(st.pi); st.rebuild_all(); }
      if (st.cost <= B && elapsed_sec() < TL - 0.05) { run_vnd(st, false, cap_add(TL - 0.04, 0.08), false); reg(st); }
      if (em) rebuild_candidates(g_alpha(best_G));
    }
  }
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = TL - 0.01;"""
    else:
        sa_new = f"""  double fd = 0.0;
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {{
    bool h = (sym_ratio > 0.65);
    double r = TL - elapsed_sec();
    double u = h ? min(1.57, r * 0.75) : min(2.38, r * 0.81);
    if (sparse_gain && !h && !dense_pins && !rzb && u > 1.0) {{
      fd = min(0.22, max(0.0, r - u - 0.30));
{u_mod}    }}
    if (u > 0.04) {{
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);
      if (st.cost > B && st.cost <= fB(1.04)) {{ ratio_repair(st.pi); st.rebuild_all(); }}
      if (st.cost <= B && elapsed_sec() < TL - 0.05) {{ run_vnd(st, false, cap_add(TL - 0.04, 0.08), false); reg(st); }}
      if (em) rebuild_candidates(g_alpha(best_G));
    }}
  }}
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
{tcap_line}"""
    assert SA_BLOCK_OLD in code
    return code.replace(SA_BLOCK_OLD, sa_new, 1)


def make_f_diag(kind: str) -> str:
    """Diagnostic build for V_feat and F_long.
    Also records best feasible score achieved before t_cut = TL - 0.01 - fd along the exact same trajectory.
    """
    code = add_seed_hook(make_f_variant(kind))
    diag_struct = """
struct FDiag {
  int sparse_hit = 0, sa_ran = 0, ils_rounds = 0;
  double sa_t0 = 0.0, r_rem = 0.0, u_orig = 0.0, fd = 0.0, u_used = 0.0;
  double t_cut = 1e9;
  u64 sa_iters = 0;
  double pts_pre_sa = 0.0, pts_post_sa = 0.0, pts_at_tcut = 0.0, pts_final = 0.0;
  double ils_sec = 0.0;
  void on_best() {
    if (has_best && elapsed_sec() <= t_cut) pts_at_tcut = (double)best_pts;
  }
  void dump() {
    const char* fn = getenv("FDIAG_FILE");
    if (!fn || !*fn) return;
    FILE* f = fopen(fn, "w");
    if (!f) return;
    fprintf(f, "{\\"sparse_hit\\":%d,\\"sa_ran\\":%d,\\"sa_t0\\":%.5f,\\"r_rem\\":%.5f,\\"u_orig\\":%.5f,"
               "\\"fd\\":%.5f,\\"u_used\\":%.5f,\\"sa_iters\\":%llu,\\"ils_rounds\\":%d,\\"ils_sec\\":%.5f,"
               "\\"pts_pre_sa\\":%.6f,\\"pts_post_sa\\":%.6f,\\"pts_at_tcut\\":%.6f,\\"pts_final\\":%.6f}\\n",
            sparse_hit, sa_ran, sa_t0, r_rem, u_orig, fd, u_used,
            (unsigned long long)sa_iters, ils_rounds, ils_sec,
            pts_pre_sa, pts_post_sa, pts_at_tcut, pts_final);
    fclose(f);
  }
} FD;
"""
    anchor = "double best_fast = -1e30;"
    assert anchor in code
    code = code.replace(anchor, anchor + diag_struct, 1)

    # Record best_pts inside try_best_slow whenever best_pts updates
    tbs_anchor = "  best_fast = fast_obj(vg, ve, vc);"
    assert tbs_anchor in code
    code = code.replace(tbs_anchor, tbs_anchor + "\n  FD.on_best();", 1)

    # Record sa_iters in run_sa
    sa_t0_anchor = "  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0;"
    assert sa_t0_anchor in code
    code = code.replace(sa_t0_anchor, sa_t0_anchor + "\n  bool _fd_main = (!pc && dur > 1.0);", 1)
    sa_brk = "      double nw = elapsed_sec(); if (nw >= tcap) break;"
    assert sa_brk in code
    code = code.replace(sa_brk, "      double nw = elapsed_sec(); if (nw >= tcap) { if (_fd_main) FD.sa_iters = i; break; }", 1)

    # Hook phase_ils
    hook1 = "    if (u > 0.04) {"
    assert hook1 in code
    code = code.replace(
        hook1,
        """    FD.sparse_hit = sparse_gain ? 1 : 0; FD.sa_ran = 1; FD.sa_t0 = TL - r; FD.r_rem = r;
    FD.fd = fd; FD.u_used = u; FD.u_orig = h ? min(1.57, r * 0.75) : min(2.38, r * 0.81);
    FD.t_cut = TL - 0.01 - fd;
    FD.pts_pre_sa = has_best ? (double)best_pts : 0.0; FD.on_best();
    if (u > 0.04) {""",
        1,
    )

    ils_start = "  double sf = (apw || rzb) ? 0.06"
    assert ils_start in code
    code = code.replace(
        ils_start,
        "  FD.pts_post_sa = has_best ? (double)best_pts : 0.0;\n  double _fd_ils0 = elapsed_sec();\n" + ils_start,
        1,
    )

    rd_anchor = "    ++rd;\n"
    assert rd_anchor in code
    code = code.replace(rd_anchor, "    ++rd; FD.ils_rounds = rd;\n", 1)

    ils_end = "  static int tpi[MAXN + 2];\n  if (no_constraints && has_best)"
    assert ils_end in code
    code = code.replace(ils_end, "  FD.ils_sec = elapsed_sec() - _fd_ils0;\n" + ils_end, 1)

    fin_anchor = "  print_sol(has_best ? best_pi.data() : inits[0].pi.data());"
    assert fin_anchor in code
    code = code.replace(
        fin_anchor,
        "  FD.pts_final = has_best ? (double)best_pts : 0.0; FD.dump();\n" + fin_anchor,
        1,
    )
    return code


def check_compress(name: str, prod_src: str):
    iso = WORK / f"iso_{name}"
    if iso.exists():
        shutil.rmtree(iso)
    (iso / "bench").mkdir(parents=True)
    shutil.copy2(ROOT / "bench" / "compress.py", iso / "bench" / "compress.py")
    (iso / "solution_readable.cpp").write_text(prod_src)
    res = subprocess.run([sys.executable, "bench/compress.py"], cwd=iso, capture_output=True, text=True, check=True)
    assert "Bijection VERIFIED" in res.stdout, res.stdout + res.stderr
    sol = (iso / "solution.cpp").read_bytes()
    lf, lines = len(sol), sol.count(b"\n")
    crlf = lf + lines
    sha = hashlib.sha256(sol).hexdigest()
    assert crlf < 65536
    print(f"  [compress {name}] LF={lf} B, lines={lines}, CRLF={crlf} B (margin {65536 - crlf} B), sha={sha[:12]} OK")


def main():
    print("Building Round 2 Track F variants...")
    for kind in ("V_feat", "F_cut", "F_long"):
        s_src = add_seed_hook(make_f_variant(kind))
        (SRC_DIR / f"{kind}.cpp").write_text(s_src)
        print(f"  wrote {kind}.cpp (SEED-hooked, {len(s_src)} B, sha={hashlib.sha256(s_src.encode()).hexdigest()[:12]})")
        if kind in ("V_feat", "F_long"):
            d_src = make_f_diag(kind)
            (SRC_DIR / f"{kind}_diag.cpp").write_text(d_src)
            print(f"  wrote {kind}_diag.cpp (diag, {len(d_src)} B)")
        if kind == "F_long":
            prod_src = make_f_variant(kind)
            (SRC_DIR / "F_long_prod.cpp").write_text(prod_src)
            check_compress("F_long", prod_src)


if __name__ == "__main__":
    main()
