#!/usr/bin/env python3
"""Build B4 out-of-sample replication + extensions (V, B4_bp_beam, B4_sid, B4_pav, B4_fullcomb) for dev2011."""
import hashlib
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORK = Path(os.environ.get("TMPDIR", str(ROOT / "tmp/v20_work")))
SRC_DIR = WORK / "src_bp2"
SRC_DIR.mkdir(parents=True, exist_ok=True)

BASE_SRC = (ROOT / "solution_readable.cpp").read_text()

OLD_RNG = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
NEW_RNG = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'

OLD_PREP = BASE_SRC[BASE_SRC.index("static float (*cmix)[MAXN] = meet_cost;"):BASE_SRC.index("\nNOINL void rebuild_candidates(")]


def make_prep(use_sid: bool, full_comb: bool) -> str:
    if use_sid:
        pref_setup = """  static i64 po[MAXN + 1], pp[MAXN + 1];
  po[0] = L0; pp[0] = 0;
  for (int i = 0; i < N; ++i) { int u = sid_ord[i]; po[i + 1] = po[i] + O[u]; pp[i + 1] = pp[i] + P[u]; }
"""
        f_expr = "P[u] * po[k - 1] + O[u] * (totP - pp[k - 1])"
    else:
        pref_setup = ""
        f_expr = "P[u] * sm_prefO[k - 1] + O[u] * (totP - sm_prefP[k - 1])"

    comb_line = "z[u][k] += qi + qo;" if full_comb else "z[u][k] += di * qi + do_ * qo;"
    comb_decls = "" if full_comb else "double di = tin[u].size() > 1 ? 1.0 / sqrt((double)tin[u].size()) : 1.0, do_ = tout[u].size() > 1 ? 1.0 / sqrt((double)tout[u].size()) : 1.0;"

    return f"""static float alt_mc[MAXN][MAXN];
static float (*cmix)[MAXN] = meet_cost;
inline bool is_fin(double x) {{ return fabs(x) < 1e300; }}
NOINL void prepare_mix(double stop) {{
  static double z[MAXN][MAXN + 2], le[MAXN][MAXN + 2], ge[MAXN][MAXN + 2], rn[MAXN], tmp[MAXN + 2];
  cmix = meet_cost;
  double t = max(1e-8, 0.30 * w_spread);
  if (N < 4 || !has_dag || no_win || dense_pins || !cost_matters || prop2_chg || t <= 1e-8 || !is_fin(t) || !(invB > 0.0) || !is_fin(invB)) return;
{pref_setup}  for (int u = 0; u < N; ++u) {{
    if (elapsed_sec() > stop) return;
    int l = L[u], r = R[u]; if (l < 1 || l > r || r > N) return;
    for (int k = 0; k < l; ++k) z[u][k] = 0.0;
    for (int k = r + 1; k <= N + 1; ++k) z[u][k] = 0.0;
    auto f = [&](int k) -> i64 {{ return {f_expr}; }};
    i64 m = f(l);
    for (int k = l + 1; k <= r; ++k) m = min(m, f(k));
    for (int k = l; k <= r; ++k) z[u][k] = (double)(f(k) - m) * invB;
  }}
  for (int u : topo) {{
    if (elapsed_sec() > stop) return;
    int l = L[u], r = R[u];
    double di = tin[u].size() > 1 ? 1.0 / sqrt((double)tin[u].size()) : 1.0, m = 1e300;
    for (int k = l; k <= r; ++k) {{
      double q = 0.0; for (int a : tin[u]) q += le[a][k - 1];
      tmp[k] = z[u][k] + di * q; if (tmp[k] < m) m = tmp[k];
    }}
    if (!is_fin(m)) return;
    double acc = 0.0;
    for (int k = 0; k < l; ++k) le[u][k] = 0.0;
    for (int k = l; k <= r; ++k) {{ acc += exp((m - tmp[k]) / t); le[u][k] = acc; }}
    for (int k = r + 1; k <= N + 1; ++k) le[u][k] = acc;
    if (!(acc > 0.0) || !is_fin(acc)) return;
    double ia = 1.0 / acc;
    for (int k = 0; k <= N + 1; ++k) le[u][k] = -t * log(max(1e-12, le[u][k] * ia));
  }}
  for (int i = N - 1; i >= 0; --i) {{
    if (elapsed_sec() > stop) return;
    int u = topo[i], l = L[u], r = R[u];
    double do_ = tout[u].size() > 1 ? 1.0 / sqrt((double)tout[u].size()) : 1.0, m = 1e300;
    for (int k = l; k <= r; ++k) {{
      double q = 0.0; for (int b : tout[u]) q += ge[b][k + 1];
      tmp[k] = z[u][k] + do_ * q; if (tmp[k] < m) m = tmp[k];
    }}
    if (!is_fin(m)) return;
    double acc = 0.0;
    for (int k = N + 1; k > r; --k) ge[u][k] = 0.0;
    for (int k = r; k >= l; --k) {{ acc += exp((m - tmp[k]) / t); ge[u][k] = acc; }}
    for (int k = l - 1; k >= 0; --k) ge[u][k] = acc;
    if (!(acc > 0.0) || !is_fin(acc)) return;
    double ia = 1.0 / acc;
    for (int k = 0; k <= N + 1; ++k) ge[u][k] = -t * log(max(1e-12, ge[u][k] * ia));
  }}
  for (int u = 0; u < N; ++u) {{
    if (elapsed_sec() > stop) return;
    {comb_decls}
    double m = 1e300, s = 0.0;
    for (int k = L[u]; k <= R[u]; ++k) {{
      double qi = 0.0, qo = 0.0;
      for (int a : tin[u]) qi += le[a][k - 1];
      for (int b : tout[u]) qo += ge[b][k + 1];
      {comb_line}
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
    alt_mc[u][u] = meet_cost[u][u];
    for (int v = 0; v < N; ++v) if (u != v) {{
      if (forbid_adj[u][v]) {{ alt_mc[u][v] = meet_cost[u][v]; continue; }}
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
      alt_mc[u][v] = mv;
    }}
  }}
  if (elapsed_sec() <= stop) cmix = alt_mc;
}}"""


def make_variant(kind: str) -> str:
    if kind == "V":
        return BASE_SRC
    code = BASE_SRC
    use_sid = kind == "B4_sid"
    full_comb = kind == "B4_fullcomb"
    use_pav = kind == "B4_pav"

    code = code.replace(OLD_PREP, make_prep(use_sid, full_comb), 1)

    old_bcall = "  phase_beam_p0(inits, alpha, edge_matters, rng);"
    new_bcall = "  if (edge_matters && elapsed_sec() < TL * 0.40) prepare_mix(cap_add(TL * 0.45, 0.065));\n  phase_beam_p0(inits, alpha, edge_matters, rng);"
    assert old_bcall in code
    code = code.replace(old_bcall, new_bcall, 1)

    old_icall = "  if (em && has_best && elapsed_sec() < TL * 0.65) prepare_mix(cap_add(TL * 0.68, 0.065));"
    new_icall = "  if (prop2_chg) cmix = meet_cost;\n  else if (em && has_best && cmix == meet_cost && elapsed_sec() < TL * 0.65) prepare_mix(cap_add(TL * 0.68, 0.065));"
    assert old_icall in code
    code = code.replace(old_icall, new_icall, 1)

    old_flip = "swap(forbid_adj[i][j], forbid_adj[j][i]); swap(meet_cost[i][j], meet_cost[j][i]);"
    new_flip = "swap(forbid_adj[i][j], forbid_adj[j][i]); swap(meet_cost[i][j], meet_cost[j][i]); if (cmix == alt_mc) swap(alt_mc[i][j], alt_mc[j][i]);"
    assert old_flip in code
    code = code.replace(old_flip, new_flip, 1)

    old_ew = "auto ew = [&](int u, int v, double m) { return (u == N || v == N) ? 0.0 : (alpha * S_mat[u][v] - beta * R_mat[u][v] - m * meet_cost[u][v]); };"
    new_ew = "auto ew = [&](int u, int v, double m) { return (u == N || v == N) ? 0.0 : (alpha * S_mat[u][v] - beta * R_mat[u][v] - m * cmix[u][v]); };"
    assert old_ew in code
    code = code.replace(old_ew, new_ew, 1)

    old_rc = "const float (*mc)[MAXN] = flipped ? meet_cost : cmix;"
    new_rc = "const float (*mc)[MAXN] = cmix;"
    assert old_rc in code
    code = code.replace(old_rc, new_rc, 1)

    if use_pav:
        old_mc1 = "double mu1 = cost_matters ? (has_pav_diff ? invB * pm : invB) : 0.0, mc1 = cost_matters ? (has_pav_diff ? 0.0 : 0.75) : 0.0;"
        new_mc1 = "double mu1 = cost_matters ? (has_pav_diff ? invB * pm : invB) : 0.0, mc1 = cost_matters ? (has_pav_diff ? (cmix == alt_mc ? 0.50 : 0.0) : 0.75) : 0.0;"
        old_mc2 = "double mc2 = cost_matters ? (has_pav_diff ? 0.0 : 1.0) : 0.0;"
        new_mc2 = "double mc2 = cost_matters ? (has_pav_diff ? (cmix == alt_mc ? 0.75 : 0.0) : 1.0) : 0.0;"
        assert old_mc1 in code and old_mc2 in code
        code = code.replace(old_mc1, new_mc1, 1).replace(old_mc2, new_mc2, 1)
    return code


def check_compress(name: str, prod_src: str):
    iso = WORK / f"iso_bp2_{name}"
    if iso.exists():
        shutil.rmtree(iso)
    (iso / "bench").mkdir(parents=True)
    shutil.copy2(ROOT / "bench" / "compress.py", iso / "bench" / "compress.py")
    (iso / "solution_readable.cpp").write_text(prod_src)
    res = subprocess.run([sys.executable, "bench/compress.py"], cwd=iso, capture_output=True, text=True)
    if res.returncode != 0:
        print(f"  [compress {name}] FAILED:\n{res.stdout}\n{res.stderr}")
        sys.exit(1)
    assert "Bijection VERIFIED" in res.stdout
    sol = (iso / "solution.cpp").read_bytes()
    lf = len(sol); lines = sol.count(b"\n"); crlf = lf + lines
    sha = hashlib.sha256(sol).hexdigest()
    print(f"  [compress {name}] LF={lf} B, lines={lines}, CRLF={crlf} B (margin {65536 - crlf} B), sha={sha[:12]} OK")
    subprocess.run(["g++", "-O2", "-std=c++17", "-Wall", "-Wextra", "-Wshadow", "-Werror", "-fsyntax-only", str(iso / "solution.cpp")], check=True)


def main():
    for kind in ("V", "B4_bp_beam", "B4_sid", "B4_pav", "B4_fullcomb"):
        prod = make_variant(kind)
        (SRC_DIR / f"{kind}_prod.cpp").write_text(prod)
        subprocess.run(["g++", "-O2", "-std=c++17", "-Wall", "-Wextra", "-Wshadow", "-Werror", "-fsyntax-only", str(SRC_DIR / f"{kind}_prod.cpp")], check=True)
        if kind != "V":
            check_compress(kind, prod)
        seeded = prod.replace(OLD_RNG, NEW_RNG, 1)
        (SRC_DIR / f"{kind}.cpp").write_text(seeded)
        print(f"  built {kind}.cpp (SEED-hooked)")


if __name__ == "__main__":
    main()
