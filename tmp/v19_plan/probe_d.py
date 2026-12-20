#!/usr/bin/env python3
"""Diagnostic probe for Backup D (wide-frontier beam 1-step lookahead):
Counts how often `wd && hp && !strict && !us` triggers in `frontier_beam`,
how often `build_strand_masks` (`us`) is active, how often truncation (`vsz(cdv) > mb`) occurs,
and how often top-4 `to[u]` successors of a candidate `u` are unavailable at layer k+1!
Zero change to solver behavior or RNG.
"""
import json, os, subprocess, concurrent.futures as cf, collections
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / "tmp" / "v19_work"
SRC = (ROOT / "solution_readable.cpp").read_text()

probe_struct = """
struct DProbe {
  int fb_calls = 0, fb_wd = 0, fb_wd_hp = 0, fb_us = 0, fb_target = 0;
  u64 layers_target = 0, ideals_target = 0, trunc_ideals = 0;
  u64 cands_in_trunc = 0, top4_empty = 0, top4_best_blocked = 0, top4_all_blocked = 0;
  double sum_gap = 0.0, sum_gap_clipped = 0.0;
  void dump() {
    const char* fn = getenv("DPROBE_FILE");
    if (!fn || !*fn) return;
    FILE* f = fopen(fn, "w");
    if (!f) return;
    fprintf(f, "{\\"fb_calls\\":%d,\\"fb_wd\\":%d,\\"fb_wd_hp\\":%d,\\"fb_us\\":%d,\\"fb_target\\":%d,"
               "\\"layers_target\\":%llu,\\"ideals_target\\":%llu,\\"trunc_ideals\\":%llu,"
               "\\"cands_in_trunc\\":%llu,\\"top4_empty\\":%llu,\\"top4_best_blocked\\":%llu,"
               "\\"top4_all_blocked\\":%llu,\\"sum_gap\\":%.6f,\\"sum_gap_clipped\\":%.6f}\\n",
            fb_calls, fb_wd, fb_wd_hp, fb_us, fb_target,
            (unsigned long long)layers_target, (unsigned long long)ideals_target, (unsigned long long)trunc_ideals,
            (unsigned long long)cands_in_trunc, (unsigned long long)top4_empty, (unsigned long long)top4_best_blocked,
            (unsigned long long)top4_all_blocked, sum_gap, sum_gap_clipped);
    fclose(f);
  }
} DP;
"""

code = "#include <string>\n" + SRC
code = code.replace("double best_fast = -1e30;", "double best_fast = -1e30;\n" + probe_struct, 1)

# Count frontier_beam flags
fb_old = "  bool strict = am < 0, use_cost = cost_matters && !strict;"
fb_new = """  bool strict = am < 0, use_cost = cost_matters && !strict;
  ++DP.fb_calls; if (wd) ++DP.fb_wd; if (wd && hp) ++DP.fb_wd_hp; if (us) ++DP.fb_us;
  bool dp_tgt = wd && hp && !strict && !us;
  if (dp_tgt) ++DP.fb_target;"""
assert fb_old in code
code = code.replace(fb_old, fb_new, 1)

# Count layers & ideals & top4 blocked inside wide frontier truncation
lay_old = "    int tk = strict && k == 1 ? vsz(cdv) : min(mb, vsz(cdv));"
lay_new = """    if (dp_tgt && k < N) {
      ++DP.ideals_target;
      if (vsz(cdv) > mb) {
        ++DP.trunc_ideals;
        for (const auto& kv : cdv) {
          int u = act[k][kv.second];
          ++DP.cands_in_trunc;
          int tlim = min(4, vsz(to[u]));
          if (tlim == 0 || top_edge_gain <= 1e-12) { ++DP.top4_empty; continue; }
          double b_all = -1e30, b_ok = -1e30;
          bool any_ok = false;
          // After placing u at k: used becomes cu[ii] | {u}; remaining becomes rm \ {u}
          for (int q = 0; q < tlim; ++q) {
            int v = to[u][q];
            double rv = rw_gl[u][v];
            if (rv > b_all) b_all = rv;
            // Available at k+1: v != u, v in rm (not in cu[ii]), L[v] <= k+1 <= R[v], all direct preds tin[v] in cu[ii] | {u}
            bool ok = (v != u) && rm.test(v) && (L[v] <= k + 1) && (R[v] >= k + 1);
            if (ok) {
              for (int pr : tin[v]) if (pr != u && !cu[ii].test(pr)) { ok = false; break; }
            }
            if (ok) { any_ok = true; if (rv > b_ok) b_ok = rv; }
          }
          if (!any_ok) {
            ++DP.top4_all_blocked; ++DP.top4_best_blocked;
            DP.sum_gap += top_edge_gain; DP.sum_gap_clipped += top_edge_gain;
          } else {
            double gap = b_all - b_ok;
            if (gap > 1e-12) {
              ++DP.top4_best_blocked;
              DP.sum_gap += gap;
              DP.sum_gap_clipped += min(top_edge_gain, max(0.0, gap));
            }
          }
        }
      }
    }
    int tk = strict && k == 1 ? vsz(cdv) : min(mb, vsz(cdv));"""
assert lay_old in code
code = code.replace(lay_old, lay_new, 1)

# Dump inside print_sol
code = code.replace("NOINL void print_sol(const int* pi) {", "NOINL void print_sol(const int* pi) {\n  DP.dump();", 1)

src_p = WORK / "d_probe.cpp"
bin_p = WORK / "bin_mac" / "d_probe"
src_p.write_text(code)
subprocess.run(["g++", "-O2", "-std=c++17", str(src_p), "-o", str(bin_p)], check=True)

man = json.loads((WORK / "dev50" / "manifest.json").read_text())
cases = [c for c in man["cases"] if c["copy"] == 0]
pdir = WORK / "d_probe_out"
pdir.mkdir(exist_ok=True)

def run1(c):
    df = pdir / f"{c['case']}.json"
    env = dict(os.environ, DPROBE_FILE=str(df))
    # Only need enough time to finish beam (~1.6s), use full 4.35s? Wait, TL=1.5 is only for beam? No, beam uses TL*0.45! Keep 4.35s or wait: 25 cases x 4.35s / 2 = 55s. Let's run with 4.35s to capture refine_band too!
    with open(c["path"], "rb") as fi:
        subprocess.run([str(bin_p)], stdin=fi, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=env, check=True, timeout=15)
    return c["case"], c["stratum"], json.loads(df.read_text())

rows = []
with cf.ThreadPoolExecutor(max_workers=2) as ex:
    for r in ex.map(run1, cases):
        rows.append(r)

by_st = collections.defaultdict(list)
for cn, st, d in rows:
    by_st[st].append((cn, d))

print("\n=== Backup D Trigger & Top-4 Blocked Frequency (dev50 copy 0, 25 cases) ===")
for st in man["weights"]:
    items = by_st[st]
    if not items: continue
    n = len(items)
    fb = sum(d["fb_calls"] for _, d in items)
    wd = sum(d["fb_wd"] for _, d in items)
    us = sum(d["fb_us"] for _, d in items)
    tgt = sum(d["fb_target"] for _, d in items)
    id_t = sum(d["ideals_target"] for _, d in items)
    tr_t = sum(d["trunc_ideals"] for _, d in items)
    cnd = sum(d["cands_in_trunc"] for _, d in items)
    bb = sum(d["top4_best_blocked"] for _, d in items)
    ab = sum(d["top4_all_blocked"] for _, d in items)
    print(f"  {st:<5s} (n={n:2d}): fb={fb:3d} wd={wd:3d} us={us:3d} tgt(wd&hp&!s&!us)={tgt:3d} | "
          f"ideals={id_t:8d} trunc={tr_t:7d} ({100*tr_t/max(1,id_t):5.1f}%) | "
          f"cands={cnd:9d} bestBlk={100*bb/max(1,cnd):5.1f}% all4Blk={100*ab/max(1,cnd):5.1f}%")
(WORK / "d_probe_summary.json").write_text(json.dumps(rows))
