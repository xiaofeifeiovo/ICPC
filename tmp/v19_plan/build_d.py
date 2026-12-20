#!/usr/bin/env python3
"""Build Backup D variants (D0=timing control with coeff 0.0, D1=lookahead penalty coeff 0.25)
plus lightweight beam-stage logger variants (V_dlog, D0_dlog, D1_dlog) to measure beam completion rate,
beam wall time, pts_after_beam, and pts_final.
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / "tmp" / "v19_work"
SRC_DIR = WORK / "src_d"
SRC_DIR.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(ROOT / "bench"))
import compress as C

BASE_SRC = (ROOT / "solution_readable.cpp").read_text()
OLD_RNG = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
NEW_RNG = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'


def make_d_variant(coeff: float, timing_dummy: bool = False, identity: bool = False) -> str:
    code = BASE_SRC
    if identity:
        return code
    anchor = """        int tk = strict && k == 1 ? vsz(cdv) : min(mb, vsz(cdv));
        topk(cdv, tk);"""
    assert anchor in code
    if timing_dummy:
        apply_line = "              volatile double sink_d = gap; (void)sink_d;"
    else:
        apply_line = f"              kv.first += {coeff:.6g} * gap;"

    patch = f"""        if (hp && !strict && !us && !(ht > 0 && ht <= 14) && k < N && vsz(cdv) > mb && top_edge_gain > 1e-12) {{
          double cap_g = top_edge_gain;
          for (auto& kv : cdv) {{
            int u = act[k][kv.second];
            const VI& tvu = to[u]; int tl4 = min(4, vsz(tvu));
            if (tl4 > 0) {{
              double b_all = rw_gl[u][tvu[0]], gap = cap_g;
              for (int q = 0; q < tl4; ++q) {{
                int v = tvu[q];
                if (L[v] > k + 1 || R[v] < k + 1) continue;
                bool ok = cr[ii].test(v);
                if (!ok && has_dag && rm.test(v) && tm[v].test(u)) {{
                  ok = true;
                  for (int pr : tin[v]) if (pr != u && !cu[ii].test(pr)) {{ ok = false; break; }}
                }}
                if (ok) {{ gap = clamp(b_all - rw_gl[u][v], 0.0, cap_g); break; }}
              }}
{apply_line}
            }}
          }}
        }}
        int tk = strict && k == 1 ? vsz(cdv) : min(mb, vsz(cdv));
        topk(cdv, tk);"""
    return code.replace(anchor, patch, 1)


def add_dlog(code: str) -> str:
    code = "#include <string>\n" + code
    st = """
struct DLog {
  int fb_calls = 0, fb_ok = 0, fb_tgt = 0, fb_tgt_ok = 0, fb_tgt_to = 0;
  double t_beam = 0.0, t_fb_tgt = 0.0, pts_ap = 0.0, pts_beam = 0.0, pts_final = 0.0;
  void dump() {
    const char* fn = getenv("DLOG_FILE");
    if (!fn || !*fn) return;
    if (FILE* f = fopen(fn, "w")) {
      fprintf(f, "{\\"fb_calls\\":%d,\\"fb_ok\\":%d,\\"fb_tgt\\":%d,\\"fb_tgt_ok\\":%d,\\"fb_tgt_to\\":%d,"
                 "\\"t_beam\\":%.4f,\\"t_fb_tgt\\":%.4f,\\"pts_ap\\":%.6f,\\"pts_beam\\":%.6f,\\"pts_final\\":%.6f}\\n",
              fb_calls, fb_ok, fb_tgt, fb_tgt_ok, fb_tgt_to, t_beam, t_fb_tgt, pts_ap, pts_beam, pts_final);
      fclose(f);
    }
  }
} DL;
"""
    code = code.replace("double best_fast = -1e30;", "double best_fast = -1e30;\n" + st, 1)
    # Track frontier_beam calls and completion
    fb_old = "  bool strict = am < 0, use_cost = cost_matters && !strict;"
    fb_new = """  bool strict = am < 0, use_cost = cost_matters && !strict;
  bool dl_tgt = wd && hp && !strict && !us;
  double dl_t0 = elapsed_sec();
  ++DL.fb_calls; if (dl_tgt) ++DL.fb_tgt;"""
    assert fb_old in code
    code = code.replace(fb_old, fb_new, 1)

    to_old = "      if (t > tcap) return false;"
    to_new = "      if (t > tcap) { if (dl_tgt) { ++DL.fb_tgt_to; DL.t_fb_tgt += elapsed_sec() - dl_t0; } return false; }"
    assert to_old in code
    code = code.replace(to_old, to_new, 1)

    ok_old = "  if (bdt) *bdt = elapsed_sec() - tl;\n  if (ce.empty()) return false;"
    ok_new = "  if (dl_tgt) DL.t_fb_tgt += elapsed_sec() - dl_t0;\n  if (bdt) *bdt = elapsed_sec() - tl;\n  if (ce.empty()) return false;"
    assert ok_old in code
    code = code.replace(ok_old, ok_new, 1)

    ret_old = "  return gt;\n}\n\nNOINL bool frontier_dp("
    ret_new = "  if (gt) { ++DL.fb_ok; if (dl_tgt) ++DL.fb_tgt_ok; }\n  return gt;\n}\n\nNOINL bool frontier_dp("
    assert ret_old in code
    code = code.replace(ret_old, ret_new, 1)

    # Track phase_beam_p0 timing & pts
    m_old = """  if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);
  phase_beam_p0(inits, alpha, edge_matters, rng);"""
    m_new = """  if (edge_matters && elapsed_sec() < tcap) phase_ap(inits, alpha, tcap);
  DL.pts_ap = has_best ? (double)best_pts : 0.0;
  double dl_tb = elapsed_sec();
  phase_beam_p0(inits, alpha, edge_matters, rng);
  DL.t_beam = elapsed_sec() - dl_tb;
  DL.pts_beam = has_best ? (double)best_pts : 0.0;"""
    assert m_old in code
    code = code.replace(m_old, m_new, 1)

    ps_old = "NOINL void print_sol(const int* pi) {"
    ps_new = "NOINL void print_sol(const int* pi) {\n  DL.pts_final = has_best ? (double)best_pts : 0.0; DL.dump();"
    assert ps_old in code
    code = code.replace(ps_old, ps_new, 1)
    return code


def main():
    v18_crlf = len((ROOT / "solution.cpp").read_bytes()) + (ROOT / "solution.cpp").read_bytes().count(b"\n")
    for name, coeff, dummy, ident in (("V", 0.0, False, True), ("D0", 0.0, True, False), ("D1", 0.25, False, False)):
        prod = make_d_variant(coeff, dummy, ident)
        seed = prod.replace(OLD_RNG, NEW_RNG, 1)
        dlog = add_dlog(seed)
        if not ident:
            (SRC_DIR / f"{name}_prod.cpp").write_text(prod)
            (SRC_DIR / f"{name}_seed.cpp").write_text(seed)
        (SRC_DIR / f"{name}_dlog.cpp").write_text(dlog)
        if name == "D1":
            sub_p = SRC_DIR / f"{name}_sub.cpp"
            C.compress(SRC_DIR / f"{name}_prod.cpp", sub_p)
            b = sub_p.read_bytes()
            nl = b.count(b"\n")
            crlf = len(b) + nl
            print(f"[{name}] compressed: LF={len(b)} B, lines={nl}, CRLF={crlf} B (delta vs v18: {crlf - v18_crlf:+d} B, headroom={65536 - crlf} B)")
    print("Built D0/D1 and V/D0/D1 dlog sources successfully.")


if __name__ == "__main__":
    main()
