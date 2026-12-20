#!/usr/bin/env python3
"""Build V, E0, E1, E2 sources for Round 2 (clean prod, SEED-hooked, and instrumented diag).

Also verifies bench/compress.py bijection and LF/CRLF byte budgets in isolated subdirs.
"""
import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / "tmp" / "v19_r2_work"
SRC_DIR = WORK / "src_e"
SRC_DIR.mkdir(parents=True, exist_ok=True)

BASE_SRC = (ROOT / "solution_readable.cpp").read_text()

OLD_RNG = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
NEW_RNG = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'

PROP_ANCHOR = "    if (!ch) break;\n  }\n  bool ok = true; build_tc(adj, ok); rebuild_tred();"
PROP_REPL = "    if (dtb && ch) prop2_chg = true;\n    if (!ch) break;\n  }\n  bool ok = true; build_tc(adj, ok); if (dtb && !ok) prop2_chg = true; rebuild_tred();"

FLIP_ANCHOR = "NOINL void flip_problem() {\n"
FLIP_REPL = "NOINL void flip_problem() {\n  flipped = !flipped;\n"

REBUILD_HEAD_ANCHOR = "NOINL void rebuild_candidates(double alpha) {\n"
REBUILD_W1_OLD = "        double w = e_val(u, v, alpha) - cp * meet_cost[u][v];"
REBUILD_W1_NEW = "        double w = e_val(u, v, alpha) - cp * mc[u][v];"
REBUILD_W2_OLD = "      double w = e_val(a, b, alpha) - cp * meet_cost[a][b];\n      tv.emplace_back(-(usk ? (w - (d ? sdu[a] : sdv[b])) : w), v); if (!d) vs.push_back(w);"
REBUILD_W2_NEW = "      double w = e_val(a, b, alpha) - cp * mc[a][b];\n      tv.emplace_back(-(usk ? (w - (d ? sdu[a] : sdv[b])) : w), v);\n      if (!d) vs.push_back(e_val(a, b, alpha) - cp * meet_cost[a][b]);"

ILS_ANCHOR = "NOINL void phase_ils(vector<CS>& inits, double alpha, bool em, Rng& rng) {\n"


def add_seed_hook(code: str) -> str:
    assert OLD_RNG in code
    return code.replace(OLD_RNG, NEW_RNG, 1)


def prepare_mix_code(kind: str, use_volatile_gate: bool) -> str:
    """Return C++ source for prepare_mix for E0, E1, or E2."""
    gate_decl = ""
    gate_cond = "elapsed_sec() <= stop"
    if use_volatile_gate:
        val = 0 if kind == "E0" else 1
        gate_decl = f"static volatile int cmix_en = {val};\n"
        gate_cond = "elapsed_sec() <= stop && cmix_en"
    else:
        assert kind in ("E1", "E2")

    if kind == "E1":
        # h = b: skip le/ge prefix-suffix sums and DAG tin/tout traversal
        return f"""static float (*cmix)[MAXN] = meet_cost;
static bool prop2_chg = false, flipped = false;
inline bool is_fin(double x) {{ return fabs(x) < 1e300; }}
{gate_decl}NOINL void prepare_mix(double stop) {{
  static float alt[MAXN][MAXN];
  static double z[MAXN][MAXN + 2], rn[MAXN];
  cmix = meet_cost;
  double t = max(1e-8, 0.30 * w_spread);
  if (N < 4 || !has_dag || no_win || dense_pins || !cost_matters || prop2_chg || t <= 1e-8 || !is_fin(t) || !(invB > 0.0) || !is_fin(invB)) return;
  for (int u = 0; u < N; ++u) {{
    if (elapsed_sec() > stop) return;
    int l = L[u], r = R[u]; if (l < 1 || l > r || r > N) return;
    for (int k = 0; k < l; ++k) z[u][k] = 0.0;
    for (int k = r + 1; k <= N + 1; ++k) z[u][k] = 0.0;
    auto f = [&](int k) -> i64 {{ return P[u] * sm_prefO[k - 1] + O[u] * (totP - sm_prefP[k - 1]); }};
    i64 m = f(l);
    for (int k = l + 1; k <= r; ++k) m = min(m, f(k));
    double s = 0.0;
    for (int k = l; k <= r; ++k) {{
      double v = exp(-((double)(f(k) - m) * invB) / t);
      z[u][k] = v; s += v * v;
    }}
    if (!(s > 0.0) || !is_fin(s)) return;
    rn[u] = 1.0 / sqrt(s);
    if (!is_fin(rn[u])) return;
  }}
  for (int u = 0; u < N; ++u) {{
    if (elapsed_sec() > stop) return;
    alt[u][u] = meet_cost[u][u];
    for (int v = 0; v < N; ++v) if (u != v) {{
      if (forbid_adj[u][v]) {{ alt[u][v] = meet_cost[u][v]; continue; }}
      int a = max(L[u], L[v] - 1), b = min(R[u], R[v] - 1);
      const double *zu = z[u], *zv = z[v] + 1;
      double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
      int k = a;
      for (; k + 3 <= b; k += 4) {{
        s0 += zu[k] * zv[k]; s1 += zu[k + 1] * zv[k + 1];
        s2 += zu[k + 2] * zv[k + 2]; s3 += zu[k + 3] * zv[k + 3];
      }}
      double s = (s0 + s1) + (s2 + s3);
      for (; k <= b; ++k) s += zu[k] * zv[k];
      double ov = s * rn[u] * rn[v];
      if (!is_fin(ov)) return;
      double c = -t * log(clamp(ov, 1e-12, 1.0));
      float mv = 0.5f * (meet_cost[u][v] + (float)(c + (max(0LL, O[u] * P[v] - O[v] * P[u]) / 2) * invB));
      if (!is_fin(mv)) return;
      alt[u][v] = mv;
    }}
  }}
  if ({gate_cond}) cmix = alt;
}}
"""
    else:
        # E2 and E0: full 1-round DAG cumulative compatibility
        return f"""static float (*cmix)[MAXN] = meet_cost;
static bool prop2_chg = false, flipped = false;
inline bool is_fin(double x) {{ return fabs(x) < 1e300; }}
{gate_decl}NOINL void prepare_mix(double stop) {{
  static float alt[MAXN][MAXN];
  static double z[MAXN][MAXN + 2], le[MAXN][MAXN + 2], ge[MAXN][MAXN + 2], rn[MAXN];
  cmix = meet_cost;
  double t = max(1e-8, 0.30 * w_spread);
  if (N < 4 || !has_dag || no_win || dense_pins || !cost_matters || prop2_chg || t <= 1e-8 || !is_fin(t) || !(invB > 0.0) || !is_fin(invB)) return;
  for (int u = 0; u < N; ++u) {{
    if (elapsed_sec() > stop) return;
    int l = L[u], r = R[u]; if (l < 1 || l > r || r > N) return;
    for (int k = 0; k < l; ++k) z[u][k] = 0.0;
    for (int k = r + 1; k <= N + 1; ++k) z[u][k] = 0.0;
    auto f = [&](int k) -> i64 {{ return P[u] * sm_prefO[k - 1] + O[u] * (totP - sm_prefP[k - 1]); }};
    i64 m = f(l);
    for (int k = l + 1; k <= r; ++k) m = min(m, f(k));
    for (int k = l; k <= r; ++k) z[u][k] = exp(-((double)(f(k) - m) * invB) / t);
    le[u][0] = 0.0;
    for (int k = 1; k <= N; ++k) le[u][k] = le[u][k - 1] + z[u][k];
    le[u][N + 1] = le[u][N];
    ge[u][N + 1] = 0.0;
    for (int k = N; k >= 1; --k) ge[u][k] = ge[u][k + 1] + z[u][k];
    ge[u][0] = ge[u][1];
    double s = le[u][N];
    if (!(s > 0.0) || !is_fin(s)) return;
    double is = 1.0 / s;
    for (int k = 0; k <= N + 1; ++k) {{
      le[u][k] = -t * log(max(1e-12, le[u][k] * is));
      ge[u][k] = -t * log(max(1e-12, ge[u][k] * is));
    }}
    for (int k = l; k <= r; ++k) z[u][k] = (double)(f(k) - m) * invB;
  }}
  for (int u = 0; u < N; ++u) {{
    if (elapsed_sec() > stop) return;
    double m = 1e300, s = 0.0;
    for (int k = L[u]; k <= R[u]; ++k) {{
      double q = 0.0;
      for (int a : tin[u]) q += le[a][k - 1];
      for (int b : tout[u]) q += ge[b][k + 1];
      z[u][k] += q;
      if (z[u][k] < m) m = z[u][k];
    }}
    if (!is_fin(m)) return;
    for (int k = L[u]; k <= R[u]; ++k) {{
      z[u][k] = exp((m - z[u][k]) / t);
      s += z[u][k] * z[u][k];
    }}
    if (!(s > 0.0) || !is_fin(s)) return;
    rn[u] = 1.0 / sqrt(s);
    if (!is_fin(rn[u])) return;
  }}
  for (int u = 0; u < N; ++u) {{
    if (elapsed_sec() > stop) return;
    alt[u][u] = meet_cost[u][u];
    for (int v = 0; v < N; ++v) if (u != v) {{
      if (forbid_adj[u][v]) {{ alt[u][v] = meet_cost[u][v]; continue; }}
      int a = max(L[u], L[v] - 1), b = min(R[u], R[v] - 1);
      const double *zu = z[u], *zv = z[v] + 1;
      double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
      int k = a;
      for (; k + 3 <= b; k += 4) {{
        s0 += zu[k] * zv[k]; s1 += zu[k + 1] * zv[k + 1];
        s2 += zu[k + 2] * zv[k + 2]; s3 += zu[k + 3] * zv[k + 3];
      }}
      double s = (s0 + s1) + (s2 + s3);
      for (; k <= b; ++k) s += zu[k] * zv[k];
      double ov = s * rn[u] * rn[v];
      if (!is_fin(ov)) return;
      double c = -t * log(clamp(ov, 1e-12, 1.0));
      float mv = 0.5f * (meet_cost[u][v] + (float)(c + (max(0LL, O[u] * P[v] - O[v] * P[u]) / 2) * invB));
      if (!is_fin(mv)) return;
      alt[u][v] = mv;
    }}
  }}
  if ({gate_cond}) cmix = alt;
}}
"""


def make_e_variant(kind: str, use_volatile_gate: bool = True) -> str:
    code = BASE_SRC
    if kind == "V":
        return code
    assert kind in ("E0", "E1", "E2")

    # Add prop2_chg flag in propagate (declare before propagate)
    decl_anchor = "float meet_cost[MAXN][MAXN];\n"
    assert decl_anchor in code
    code = code.replace(decl_anchor, decl_anchor + "bool prop2_chg = false, flipped = false;\n", 1)

    assert PROP_ANCHOR in code
    code = code.replace(PROP_ANCHOR, PROP_REPL, 1)

    assert FLIP_ANCHOR in code
    code = code.replace(FLIP_ANCHOR, FLIP_REPL, 1)

    # Insert prepare_mix right before rebuild_candidates (without duplicate prop2_chg/flipped)
    pm = prepare_mix_code(kind, use_volatile_gate).replace("static bool prop2_chg = false, flipped = false;\n", "")
    assert REBUILD_HEAD_ANCHOR in code
    code = code.replace(
        REBUILD_HEAD_ANCHOR,
        pm + "\n" + REBUILD_HEAD_ANCHOR + "  const float (*mc)[MAXN] = flipped ? meet_cost : cmix;\n",
        1,
    )
    assert REBUILD_W1_OLD in code
    code = code.replace(REBUILD_W1_OLD, REBUILD_W1_NEW, 1)
    assert REBUILD_W2_OLD in code
    code = code.replace(REBUILD_W2_OLD, REBUILD_W2_NEW, 1)

    # Call prepare_mix at start of phase_ils before first rebuild_candidates
    assert ILS_ANCHOR in code
    code = code.replace(
        ILS_ANCHOR,
        ILS_ANCHOR + "  if (em && has_best && elapsed_sec() < TL * 0.65) prepare_mix(cap_add(TL * 0.68, 0.065));\n",
        1,
    )
    return code


def make_e_diag(kind: str) -> str:
    """Instrumented diagnostic build for V, E0, E1, E2 (never alters RNG sequence)."""
    code = add_seed_hook(make_e_variant(kind, use_volatile_gate=(kind in ("E0", "E1", "E2"))))

    diag_struct = """
struct EDiag {
  int mix_called = 0, mix_active = 0;
  const char* mix_reason = "not_called";
  double mix_ms = 0.0;
  int reb_cnt = 0;
  double reb_ms = 0.0;
  double avg_rank_shift = 0.0;
  int rank_pairs = 0;
  int sa_ran = 0;
  u64 sa_iters = 0;
  double sa_T0_init = 0.0, sa_T0_final = 0.0, sa_T1 = 0.0, sa_dur = 0.0;
  double ils_sec = 0.0;
  struct Snap { double pts = 0.0; i64 G = 0, E = 0, C = 0; int has = 0; };
  Snap s_beam, s_vnd, s_sa, s_fin;
  void snap(Snap& s) {
    s.has = has_best ? 1 : 0;
    s.pts = has_best ? (double)best_pts : 0.0;
    s.G = best_G; s.E = best_E; s.C = best_cost;
  }
  void dump() {
    const char* fn = getenv("EDIAG_FILE");
    if (!fn || !*fn) return;
    FILE* f = fopen(fn, "w");
    if (!f) return;
    fprintf(f, "{\\"mix_called\\":%d,\\"mix_active\\":%d,\\"mix_reason\\":\\"%s\\",\\"mix_ms\\":%.4f,"
               "\\"reb_cnt\\":%d,\\"reb_ms\\":%.4f,\\"avg_rank_shift\\":%.4f,\\"rank_pairs\\":%d,"
               "\\"sa_ran\\":%d,\\"sa_iters\\":%llu,\\"sa_T0_init\\":%.8e,\\"sa_T0_final\\":%.8e,"
               "\\"sa_T1\\":%.8e,\\"sa_dur\\":%.5f,\\"ils_sec\\":%.5f,"
               "\\"stages\\":{\\"beam\\":{\\"pts\\":%.6f,\\"G\\":%lld,\\"E\\":%lld,\\"C\\":%lld},"
               "\\"init_vnd\\":{\\"pts\\":%.6f,\\"G\\":%lld,\\"E\\":%lld,\\"C\\":%lld},"
               "\\"main_sa\\":{\\"pts\\":%.6f,\\"G\\":%lld,\\"E\\":%lld,\\"C\\":%lld},"
               "\\"final\\":{\\"pts\\":%.6f,\\"G\\":%lld,\\"E\\":%lld,\\"C\\":%lld}}}\\n",
            mix_called, mix_active, mix_reason, mix_ms,
            reb_cnt, reb_ms, avg_rank_shift, rank_pairs,
            sa_ran, (unsigned long long)sa_iters, sa_T0_init, sa_T0_final, sa_T1, sa_dur, ils_sec,
            s_beam.pts, (long long)s_beam.G, (long long)s_beam.E, (long long)s_beam.C,
            s_vnd.pts, (long long)s_vnd.G, (long long)s_vnd.E, (long long)s_vnd.C,
            s_sa.pts, (long long)s_sa.G, (long long)s_sa.E, (long long)s_sa.C,
            s_fin.pts, (long long)s_fin.G, (long long)s_fin.E, (long long)s_fin.C);
    fclose(f);
  }
} ED;
bool ed_in_ils = false;
"""
    anchor = "double best_fast = -1e30;"
    assert anchor in code
    code = code.replace(anchor, anchor + diag_struct, 1)

    # Instrument prepare_mix if present
    if kind != "V":
        # Track detailed fallback reasons and timing in prepare_mix
        old_pm_start = "  cmix = meet_cost;\n  double t = max(1e-8, 0.30 * w_spread);\n  if (N < 4 || !has_dag || no_win || dense_pins || !cost_matters || prop2_chg || t <= 1e-8 || !is_fin(t) || !(invB > 0.0) || !is_fin(invB)) return;"
        new_pm_start = """  double _t0 = elapsed_sec();
  ED.mix_called = 1;
  cmix = meet_cost;
  double t = max(1e-8, 0.30 * w_spread);
  if (N < 4) { ED.mix_reason = "guard_N"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }
  if (!has_dag) { ED.mix_reason = "guard_dag"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }
  if (no_win) { ED.mix_reason = "guard_nowin"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }
  if (dense_pins) { ED.mix_reason = "guard_dpins"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }
  if (!cost_matters) { ED.mix_reason = "guard_cost"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }
  if (prop2_chg) { ED.mix_reason = "guard_prop2"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }
  if (t <= 1e-8 || !is_fin(t) || !(invB > 0.0) || !is_fin(invB)) { ED.mix_reason = "guard_theta"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }"""
        assert old_pm_start in code
        code = code.replace(old_pm_start, new_pm_start, 1)

        code = code.replace(
            "if (elapsed_sec() > stop) return;",
            'if (elapsed_sec() > stop) { ED.mix_reason = "timeout"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }',
        )
        code = code.replace(
            "if (l < 1 || l > r || r > N) return;",
            'if (l < 1 || l > r || r > N) { ED.mix_reason = "empty_win"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }',
        )
        for nan_chk in [
            "if (!(s > 0.0) || !is_fin(s)) return;",
            "if (!is_fin(rn[u])) return;",
            "if (!is_fin(m)) return;",
            "if (!is_fin(ov)) return;",
            "if (!is_fin(mv)) return;",
        ]:
            code = code.replace(
                nan_chk,
                nan_chk.replace("return;", '{ ED.mix_reason = "nan_inf"; ED.mix_ms = (elapsed_sec() - _t0) * 1e3; return; }'),
            )
        old_end = "  if (elapsed_sec() <= stop && cmix_en) cmix = alt;\n}"
        new_end = """  ED.mix_ms = (elapsed_sec() - _t0) * 1e3;
  if (elapsed_sec() <= stop && cmix_en) { cmix = alt; ED.mix_active = 1; ED.mix_reason = "ok"; }
  else if (elapsed_sec() > stop) { ED.mix_reason = "timeout_end"; }
  else { ED.mix_reason = "e0_disabled"; }
}"""
        assert old_end in code
        code = code.replace(old_end, new_end, 1)

    # Instrument rebuild_candidates timing & count inside phase_ils, plus rank shift on first rebuild
    reb_head = "NOINL void rebuild_candidates(double alpha) {\n"
    assert reb_head in code
    code = code.replace(
        reb_head,
        reb_head + "  double _rt0 = ed_in_ils ? elapsed_sec() : 0.0;\n",
        1,
    )
    reb_end = "  if (cg > 0) top_edge_gain = sg / cg;\n}"
    assert reb_end in code
    code = code.replace(
        reb_end,
        """  if (cg > 0) top_edge_gain = sg / cg;
  if (ed_in_ils) { ++ED.reb_cnt; ED.reb_ms += (elapsed_sec() - _rt0) * 1e3; }
}""",
        1,
    )

    # Instrument phase_ils stages + rank shift measurement (without touching RNG)
    ils_line = "  if (em) rebuild_candidates(has_best ? g_alpha(best_G) : alpha);"
    assert ils_line in code
    if kind != "V":
        # Measure rank shift right at first rebuild in phase_ils (using temp copy of V tables)
        # Note: measure BEFORE setting ed_in_ils = true so reb_cnt/reb_ms only counts actual rebuilds
        rank_snippet = """  ED.snap(ED.s_beam);
  if (em && cmix != meet_cost) {
    auto _saved_cmix = cmix;
    cmix = meet_cost;
    rebuild_candidates(has_best ? g_alpha(best_G) : alpha);
    static int _vo[MAXN][MAXK], _vi[MAXN][MAXK], _voc[MAXN], _vic[MAXN];
    for (int u = 0; u < N; ++u) {
      _voc[u] = cand_out_cnt[u]; _vic[u] = cand_in_cnt[u];
      memcpy(_vo[u], cand_out[u], sizeof(int) * _voc[u]);
      memcpy(_vi[u], cand_in[u], sizeof(int) * _vic[u]);
    }
    cmix = _saved_cmix;
    ed_in_ils = true;
    rebuild_candidates(has_best ? g_alpha(best_G) : alpha);
    long long _rsum = 0; int _rcnt = 0;
    for (int u = 0; u < N; ++u) {
      int k = min(12, _voc[u]);
      for (int r = 0; r < k; ++r) {
        int v = _vo[u][r], p2 = cand_out_cnt[u];
        for (int j = 0; j < cand_out_cnt[u]; ++j) if (cand_out[u][j] == v) { p2 = j; break; }
        _rsum += abs(p2 - r); ++_rcnt;
      }
      k = min(12, _vic[u]);
      for (int r = 0; r < k; ++r) {
        int v = _vi[u][r], p2 = cand_in_cnt[u];
        for (int j = 0; j < cand_in_cnt[u]; ++j) if (cand_in[u][j] == v) { p2 = j; break; }
        _rsum += abs(p2 - r); ++_rcnt;
      }
    }
    ED.rank_pairs = _rcnt; ED.avg_rank_shift = _rcnt ? (double)_rsum / _rcnt : 0.0;
  } else {
    ed_in_ils = true;
    if (em) rebuild_candidates(has_best ? g_alpha(best_G) : alpha);
  }"""
        code = code.replace(ils_line, rank_snippet, 1)
        # Also record why prepare_mix wasn't called if skipped at call site
        call_old = "  if (em && has_best && elapsed_sec() < TL * 0.65) prepare_mix(cap_add(TL * 0.68, 0.065));"
        call_new = """  if (em && has_best && elapsed_sec() < TL * 0.65) prepare_mix(cap_add(TL * 0.68, 0.065));
  else if (!em || !has_best) ED.mix_reason = "guard_em_best";
  else ED.mix_reason = "guard_tcap";"""
        assert call_old in code
        code = code.replace(call_old, call_new, 1)
    else:
        code = code.replace(
            ils_line,
            "  ED.snap(ED.s_beam);\n  ed_in_ils = true;\n  " + ils_line.strip(),
            1,
        )

    # Instrument main SA (dur > 1.0 && !pc)
    sa_t0_anchor = "  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0;"
    assert sa_t0_anchor in code
    code = code.replace(
        sa_t0_anchor,
        sa_t0_anchor + "\n  bool _ed_main = (!pc && dur > 1.0); if (_ed_main) { ED.sa_ran = 1; ED.sa_T0_init = T0; ED.sa_T1 = T1; ED.sa_dur = dur; }",
        1,
    )
    sa_break_anchor = "      double nw = elapsed_sec(); if (nw >= tcap) break;"
    assert sa_break_anchor in code
    code = code.replace(
        sa_break_anchor,
        "      double nw = elapsed_sec(); if (nw >= tcap) { if (_ed_main) { ED.sa_iters = i; ED.sa_T0_final = T0; } break; }",
        1,
    )

    # Stage snapshots around main SA and ILS loop
    vnd_anchor = "  if (has_best && em) rebuild_candidates(g_alpha(best_G));"
    assert vnd_anchor in code
    code = code.replace(vnd_anchor, "  ED.snap(ED.s_vnd);\n" + vnd_anchor, 1)

    ils_loop_anchor = "  double sf = (apw || rzb) ? 0.06"
    assert ils_loop_anchor in code
    code = code.replace(
        ils_loop_anchor,
        "  ED.snap(ED.s_sa);\n  double _ed_ils_t0 = elapsed_sec();\n" + ils_loop_anchor,
        1,
    )

    ils_end_anchor = "  static int tpi[MAXN + 2];\n  if (no_constraints && has_best)"
    assert ils_end_anchor in code
    code = code.replace(
        ils_end_anchor,
        "  ED.ils_sec = elapsed_sec() - _ed_ils_t0;\n" + ils_end_anchor,
        1,
    )

    fin_anchor = "  print_sol(has_best ? best_pi.data() : inits[0].pi.data());"
    assert fin_anchor in code
    code = code.replace(fin_anchor, "  ED.snap(ED.s_fin); ED.dump();\n" + fin_anchor, 1)

    return code


def check_compress_in_isolated_dir(name: str, prod_src: str):
    iso = WORK / f"iso_{name}"
    if iso.exists():
        shutil.rmtree(iso)
    (iso / "bench").mkdir(parents=True)
    shutil.copy2(ROOT / "bench" / "compress.py", iso / "bench" / "compress.py")
    (iso / "solution_readable.cpp").write_text(prod_src)
    res = subprocess.run(
        [sys.executable, "bench/compress.py"],
        cwd=iso,
        capture_output=True,
        text=True,
        check=True,
    )
    assert "Bijection VERIFIED" in res.stdout, res.stdout + res.stderr
    sol = (iso / "solution.cpp").read_bytes()
    lf = len(sol)
    lines = sol.count(b"\n")
    crlf = lf + lines
    sha = hashlib.sha256(sol).hexdigest()
    assert crlf < 65536, f"{name} CRLF {crlf} >= 65536"
    print(f"  [compress {name}] LF={lf} B, lines={lines}, CRLF={crlf} B (margin {65536 - crlf} B), sha={sha[:12]} OK")
    return lf, crlf, sha, iso / "solution.cpp"


def main():
    print("Building Round 2 Track E variants...")
    for kind in ("V", "E0", "E1", "E2"):
        # Clean SEED-hooked version for paired runs
        s_src = add_seed_hook(make_e_variant(kind, use_volatile_gate=(kind in ("E0", "E1", "E2"))))
        p_s = SRC_DIR / f"{kind}.cpp"
        p_s.write_text(s_src)
        sha_s = hashlib.sha256(s_src.encode()).hexdigest()[:12]
        print(f"  wrote {p_s.name} (SEED-hooked, {len(s_src)} B, sha={sha_s})")

        # Diagnostic version
        d_src = make_e_diag(kind)
        p_d = SRC_DIR / f"{kind}_diag.cpp"
        p_d.write_text(d_src)
        print(f"  wrote {p_d.name} (diag, {len(d_src)} B)")

        # Production compression & size check for E1 and E2 (without SEED hook / volatile)
        if kind in ("E1", "E2"):
            prod_src = make_e_variant(kind, use_volatile_gate=False)
            (SRC_DIR / f"{kind}_prod.cpp").write_text(prod_src)
            check_compress_in_isolated_dir(kind, prod_src)


if __name__ == "__main__":
    main()
