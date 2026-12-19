from pathlib import Path
D = Path('/Users/feifeixiao/Desktop/ICPC/tmp/v15/helium3')
s = (D / 'v15_base.cpp').read_text()
hdr = "#ifndef ABL_LR\n#define ABL_LR 0\n#endif\n#ifndef ABL_BC\n#define ABL_BC 0\n#endif\n#ifndef ABL_LD\n#define ABL_LD 0\n#endif\n"
s = s.replace("namespace sol {", hdr + "namespace sol {", 1)
s = s.replace("    if (sym_ratio > 0.35) { rebuild_from(lo); return; }", "#if !ABL_LR\n    if (sym_ratio > 0.35) { rebuild_from(lo); return; }\n#endif", 1)
old = "    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }"
new = "#if ABL_BC\n    if (lx <= ly) { for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; } }\n    else { for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw <= b) return false; } }\n#else\n    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }\n#endif"
assert old in s; s = s.replace(old, new, 1)
s = s.replace("      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);", "#if ABL_LD\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u], c;\n#else\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n#endif", 1)
s = s.replace("      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);", "#if ABL_LD\n      int a = pu(), u = pi[a], lo = L[u], hi = R[u];\n#else\n      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);\n#endif", 1)
s = s.replace("  for (u64 i = 0; ; ++i) {", "  u64 it_cnt_ = 0;\n  for (u64 i = 0; ; ++i, ++it_cnt_) {", 1)
s = s.replace("  if (pc) { if (st.cost > bc) st.init(ba); }", "  if (!pc && dur > 1.0 && getenv(\"SHOW_ITERS\")) fprintf(stderr, \"ITERS=%.2fM dur=%.3f\\n\", it_cnt_ / 1e6, elapsed_sec() - ts);\n  if (pc) { if (st.cost > bc) st.init(ba); }", 1)
(D / 'v15_abl3.cpp').write_text(s)
