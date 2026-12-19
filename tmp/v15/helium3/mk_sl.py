from pathlib import Path
D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_base.cpp').read_text()
hdr = """
#ifndef SL_CORE
#define SL_CORE 0
#endif
#ifndef SL_C3IN
#define SL_C3IN 0
#endif
#ifndef SL_C3R
#define SL_C3R 0
#endif
"""
s = s.replace("namespace sol {", hdr + "\nnamespace sol {", 1)
s = s.replace(
    "    if (sym_ratio > 0.35) { rebuild_from(lo); return; }",
    "#if !SL_CORE\n    if (sym_ratio > 0.35) { rebuild_from(lo); return; }\n#endif", 1)
old_can = """    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }"""
new_can = """    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
#if SL_CORE
    if (lx <= ly) { for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; } }
    else { for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw <= b) return false; } }
#else
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
#endif"""
assert old_can in s; s = s.replace(old_can, new_can, 1)
s = s.replace(
    "      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);",
    "#if SL_CORE\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u], c;\n#else\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n#endif", 1)
s = s.replace(
    "      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);",
    "#if SL_CORE\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u];\n#else\n      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n#endif", 1)
old_c3 = """      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) continue;
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);"""
new_c3 = """      int x = rng.rr(1, N - 1), y, z;
#if SL_C3IN
      bool bk = !rng.ri(2);
      if (!bk) {
        if (!cand_out_cnt[pi[x]]) continue;
        y = pco(pi[x]) - 1;
        if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
      } else {
        if (!cand_in_cnt[pi[x + 1]]) continue;
        y = pci(pi[x + 1]);
        if (y == x || y >= N || !cand_in_cnt[pi[y + 1]]) continue;
      }
#else
      if (!cand_out_cnt[pi[x]]) continue;
      y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
#endif
#if SL_C3R
      for (int rt = 0; rt < 3; ++rt) {
#endif
#if SL_C3IN
        int ax = x;
        if (!bk) z = pco(pi[y]) - 1;
        else { z = pci(pi[y + 1]); if (z <= 0 || z >= N) continue; swap(ax, z); }
        if (z <= 0 || z >= N) continue;
        if (ax < y) {
          if (z > y) { tsh(ax + 1, y, z);
#if SL_C3R
            break;
#endif
          } else if (z < ax) { tsh(z + 1, ax, y);
#if SL_C3R
            break;
#endif
          }
        } else if (y < z && z < ax) { tsh(y + 1, z, ax);
#if SL_C3R
          break;
#endif
        }
#else
        z = pco(pi[y]) - 1;
        if (x < y) {
          if (z > y) { tsh(x + 1, y, z);
#if SL_C3R
            break;
#endif
          } else if (z < x) { tsh(z + 1, x, y);
#if SL_C3R
            break;
#endif
          }
        } else if (y < z && z < x) { tsh(y + 1, z, x);
#if SL_C3R
          break;
#endif
        }
#endif
#if SL_C3R
      }
#endif"""
assert old_c3 in s; s = s.replace(old_c3, new_c3, 1)
s = s.replace("  for (u64 i = 0; ; ++i) {", "  u64 it_cnt_ = 0;\n  for (u64 i = 0; ; ++i, ++it_cnt_) {", 1)
s = s.replace("  if (pc) { if (st.cost > bc) st.init(ba); }",
              "  if (!pc && dur > 1.0 && getenv(\"SHOW_ITERS\")) fprintf(stderr, \"ITERS=%.2fM dur=%.3f\\n\", it_cnt_ / 1e6, elapsed_sec() - ts);\n  if (pc) { if (st.cost > bc) st.init(ba); }", 1)
(D / 'v15_sl.cpp').write_text(s)
print('Wrote v15_sl.cpp')
