#!/usr/bin/env python3
"""Build V, B0, B1, B2 sources (clean SEED-hooked, prod-compressed size check, and instrumented diag)."""
import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / "tmp" / "v19_work"
SRC_DIR = WORK / "src_b"
SRC_DIR.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(ROOT / "bench"))
import compress as C

BASE_SRC = (ROOT / "solution_readable.cpp").read_text()

OLD_RNG = "Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);"
NEW_RNG = 'Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'

BLK_ANCHOR = """      } else if (uc && s && r < 28) {
        int k = bad[rng.ri(min(s, 18))], x = pi[k]; if (!cand_out_cnt[x]) continue;
        int p = pco(x);
        if (p > k + 1) { a = k + 1; b = p - 1; }
        else if (p < k) { int q = s >= 2 && !rng.ri(2) ? bad[rng.ri(s)] : rng.rr(p, k - 1); a = p; b = (q >= p && q < k) ? q : rng.rr(p, k - 1); c = k; }
        else continue;
      } else if (s >= 3 && r < 60) {"""

UC_ANCHOR = "  bool uc = !pc && has_ew();"


def add_seed_hook(code: str) -> str:
    assert OLD_RNG in code
    return code.replace(OLD_RNG, NEW_RNG, 1)


def make_b_variant(kind: str) -> str:
    code = BASE_SRC
    if kind == "V":
        return code
    assert UC_ANCHOR in code
    code = code.replace(
        UC_ANCHOR,
        UC_ANCHOR + "\n  bool sb_on = !no_constraints && uc && !dense_pins && !pc && dur > 1.0;",
        1,
    )
    assert BLK_ANCHOR in code
    if kind == "B0":
        branch = """      } else if (sb_on && r >= 28 && r < 38) {
        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);
        continue;"""
    elif kind == "B1":
        branch = """      } else if (sb_on && r >= 28 && r < 38) {
        int k = rng.rr(1, N - 1), x = pi[k]; if (!cand_out_cnt[x]) continue;
        int p = pco(x);
        if (p > k + 1) { int H = min(4, N - p + 1), h = H > 1 ? rng.rr(2, H) : 1; tsh(k + 1, p - 1, p + h - 1); }
        else if (p < k) { int H = min(4, k - p), h = H > 1 ? rng.rr(2, H) : 1; tsh(p, p + h - 1, k); }
        continue;"""
    elif kind == "B2":
        branch = """      } else if (sb_on && r >= 28 && r < 38) {
        if (!s) continue;
        int k = bad[rng.ri(min(s, 18))], x = pi[k]; if (!cand_out_cnt[x]) continue;
        int p = pco(x);
        if (p > k + 1) { int H = min(4, N - p + 1), h = H > 1 ? rng.rr(2, H) : 1; tsh(k + 1, p - 1, p + h - 1); }
        else if (p < k) { int H = min(4, k - p), h = H > 1 ? rng.rr(2, H) : 1; tsh(p, p + h - 1, k); }
        continue;"""
    else:
        raise ValueError(kind)

    rep = BLK_ANCHOR.replace(
        "      } else if (s >= 3 && r < 60) {",
        branch + "\n      } else if (s >= 3 && r < 60) {",
        1,
    )
    return code.replace(BLK_ANCHOR, rep, 1)


def make_b_diag(kind: str) -> str:
    """Instrumented diagnostic build for B: records per-move accepted/s, best-refresh/s,
    move distances, and structural rejection reasons (window vs DAG) in main SA (dur > 1.0 && !pc).
    Does NOT alter RNG sequence.
    """
    code = add_seed_hook(make_b_variant(kind))
    code = "#include <string>\n" + code

    diag_struct = """
struct BDiag {
  bool active = false, ran = false;
  double dur = 0.0;
  u64 iters = 0;
  // 0=shift1, 1=blk_rot, 2=blk_cout, 3=blk_new(28..37), 4=blk_bad2, 5=blk_rand, 6=swap1, 7=rev, 8=c3cut
  u64 att[9] = {}, noop[9] = {}, wpre[9] = {}, eval[9] = {}, accp[9] = {}, acc[9] = {}, imp[9] = {};
  u64 rej_win[9] = {}, rej_dag[9] = {}, rej_both[9] = {};
  u64 acc_span[9] = {}, acc_dist[9] = {}, acc_slen[9] = {};
  u64 eval_span[9] = {}, eval_dist[9] = {}, eval_slen[9] = {};
  void dump() {
    const char* fn = getenv("BDIAG_FILE");
    if (!fn || !*fn) return;
    FILE* f = fopen(fn, "w");
    if (!f) return;
    const char* mn[9] = {"shift1","blk_rot","blk_cout","blk_new","blk_bad2","blk_rand","swap1","rev","c3cut"};
    fprintf(f, "{\\"ran\\":%d,\\"dur\\":%.5f,\\"iters\\":%llu,\\"best_pts\\":%.6Lf,\\"moves\\":{",
            (int)ran, dur, (unsigned long long)iters, best_pts);
    for (int i = 0; i < 9; ++i) {
      fprintf(f, "%s\\"%s\\":{\\"att\\":%llu,\\"noop\\":%llu,\\"wpre\\":%llu,\\"eval\\":%llu,\\"accp\\":%llu,\\"acc\\":%llu,\\"imp\\":%llu,\\"rej_win\\":%llu,\\"rej_dag\\":%llu,\\"rej_both\\":%llu,\\"acc_span\\":%llu,\\"acc_dist\\":%llu,\\"acc_slen\\":%llu,\\"eval_span\\":%llu,\\"eval_dist\\":%llu,\\"eval_slen\\":%llu}",
              i ? "," : "", mn[i],
              (unsigned long long)att[i], (unsigned long long)noop[i], (unsigned long long)wpre[i],
              (unsigned long long)eval[i], (unsigned long long)accp[i], (unsigned long long)acc[i], (unsigned long long)imp[i],
              (unsigned long long)rej_win[i], (unsigned long long)rej_dag[i], (unsigned long long)rej_both[i],
              (unsigned long long)acc_span[i], (unsigned long long)acc_dist[i], (unsigned long long)acc_slen[i],
              (unsigned long long)eval_span[i], (unsigned long long)eval_dist[i], (unsigned long long)eval_slen[i]);
    }
    fprintf(f, "}}\\n");
    fclose(f);
  }
} BD;
"""
    anchor1 = "double best_fast = -1e30;"
    assert anchor1 in code
    code = code.replace(anchor1, anchor1 + diag_struct, 1)

    sa_head = "  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0;"
    sa_head_new = sa_head + """
  bool is_bsa = BD.active && !pc && dur > 1.0;
  int cur_mt = 0; double bsa_t0 = elapsed_sec();
  if (is_bsa) BD.ran = true;"""
    assert sa_head in code
    code = code.replace(sa_head, sa_head_new, 1)

    done_old = """  auto done = [&]() {
    if (!td) ++ta;
    if (pc) { cf = -(double)st.cost; if (st.cost < bc) { bc = st.cost; copy_pi(ba, pi); } }
    else { slg(); cf = ep(st.G, st.E, st.cost); }
    try_st(st);
  };
  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };"""
    done_new = """  auto done = [&]() {
    if (!td) ++ta;
    if (is_bsa) ++BD.acc[cur_mt];
    long double bp0 = best_pts;
    if (pc) { cf = -(double)st.cost; if (st.cost < bc) { bc = st.cost; copy_pi(ba, pi); } }
    else { slg(); cf = ep(st.G, st.E, st.cost); }
    try_st(st);
    if (is_bsa && has_best && best_pts > bp0 + 1e-12L) ++BD.imp[cur_mt];
  };
  auto rec_shift_rej = [&](int x, int y, int z) {
    int lx = y - x + 1, ly = z - y;
    bool wok = true, dok = true;
    for (int k = x; k <= y && wok; ++k) if (k + ly > R[pi[k]]) wok = false;
    for (int k = y + 1; k <= z && wok; ++k) if (k - lx < L[pi[k]]) wok = false;
    if (lx <= ly) { for (int k = x; k <= y && dok; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > y && pw <= z) { dok = false; break; } } }
    else { for (int k = y + 1; k <= z && dok; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= x && pw <= y) { dok = false; break; } } }
    if (!wok && !dok) ++BD.rej_both[cur_mt];
    else if (!wok) ++BD.rej_win[cur_mt];
    else if (!dok) ++BD.rej_dag[cur_mt];
  };
  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b)) { if (is_bsa) ++BD.noop[cur_mt]; return; }
    if (c > b ? c > R[pi[b]] : c < L[pi[a]]) { if (is_bsa) ++BD.wpre[cur_mt]; return; }
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    int lx = y - x + 1, ly = z - y, sp = z - x + 1, sl = min(lx, ly), md = max(lx, ly);
    if (is_bsa) { ++BD.eval[cur_mt]; BD.eval_span[cur_mt] += sp; BD.eval_slen[cur_mt] += sl; BD.eval_dist[cur_mt] += md; }
    if (acc(dg, de, dc)) {
      if (is_bsa) ++BD.accp[cur_mt];
      if (st.can_shift_r(x, y, z)) {
        if (is_bsa) { BD.acc_span[cur_mt] += sp; BD.acc_slen[cur_mt] += sl; BD.acc_dist[cur_mt] += md; }
        st.app_shift_r(x, y, z, dg, de, dc); done();
      } else if (is_bsa) rec_shift_rej(x, y, z);
    }
  };"""
    assert done_old in code
    code = code.replace(done_old, done_new, 1)

    # Track total iterations and duration at exit of run_sa
    exit_old = "  if (pc) { if (st.cost > bc) st.init(ba); }"
    exit_new = "  if (is_bsa) { BD.dur = elapsed_sec() - bsa_t0; }\n  if (pc) { if (st.cost > bc) st.init(ba); }"
    assert exit_old in code
    code = code.replace(exit_old, exit_new, 1)

    loop_cnt_old = "    if (!td) ++tn;"
    loop_cnt_new = "    if (!td) ++tn;\n    if (is_bsa) ++BD.iters;"
    assert loop_cnt_old in code
    code = code.replace(loop_cnt_old, loop_cnt_new, 1)

    # Instrument move dispatch
    code = code.replace(
        "    if (m < c1) {\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n      if (lo >= hi) continue;",
        "    if (m < c1) {\n      cur_mt = 0; if (is_bsa) ++BD.att[0];\n      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);\n      if (lo >= hi) { if (is_bsa) ++BD.noop[0]; continue; }",
        1,
    )
    code = code.replace(
        "      if (!no_constraints && !pc && r >= 48) {\n        // Long shifts tend to hit a deadline or a precedence arc.\n        // Rotate local blocks of varying scale, keeping both interiors.\n        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);",
        "      if (!no_constraints && !pc && r >= 48) {\n        cur_mt = 1; if (is_bsa) ++BD.att[1];\n        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);",
        1,
    )
    code = code.replace(
        "      } else if (uc && s && r < 28) {\n        int k = bad[rng.ri(min(s, 18))], x = pi[k]; if (!cand_out_cnt[x]) continue;\n        int p = pco(x);\n        if (p > k + 1) { a = k + 1; b = p - 1; }\n        else if (p < k) { int q = s >= 2 && !rng.ri(2) ? bad[rng.ri(s)] : rng.rr(p, k - 1); a = p; b = (q >= p && q < k) ? q : rng.rr(p, k - 1); c = k; }\n        else continue;",
        "      } else if (uc && s && r < 28) {\n        cur_mt = 2; if (is_bsa) ++BD.att[2];\n        int k = bad[rng.ri(min(s, 18))], x = pi[k]; if (!cand_out_cnt[x]) { if (is_bsa) ++BD.noop[2]; continue; }\n        int p = pco(x);\n        if (p > k + 1) { a = k + 1; b = p - 1; }\n        else if (p < k) { int q = s >= 2 && !rng.ri(2) ? bad[rng.ri(s)] : rng.rr(p, k - 1); a = p; b = (q >= p && q < k) ? q : rng.rr(p, k - 1); c = k; }\n        else { if (is_bsa) ++BD.noop[2]; continue; }",
        1,
    )
    if kind != "V":
        code = code.replace(
            "      } else if (sb_on && r >= 28 && r < 38) {",
            "      } else if (sb_on && r >= 28 && r < 38) {\n        cur_mt = 3; if (is_bsa) ++BD.att[3];",
            1,
        )
        if kind in ("B1", "B2"):
            code = code.replace(
                "if (!cand_out_cnt[x]) continue;\n        int p = pco(x);\n        if (p > k + 1) { int H = min(4, N - p + 1), h = H > 1 ? rng.rr(2, H) : 1; tsh(k + 1, p - 1, p + h - 1); }\n        else if (p < k) { int H = min(4, k - p), h = H > 1 ? rng.rr(2, H) : 1; tsh(p, p + h - 1, k); }",
                "if (!cand_out_cnt[x]) { if (is_bsa) ++BD.noop[3]; continue; }\n        int p = pco(x);\n        if (p > k + 1) { int H = min(4, N - p + 1), h = H > 1 ? rng.rr(2, H) : 1; tsh(k + 1, p - 1, p + h - 1); }\n        else if (p < k) { int H = min(4, k - p), h = H > 1 ? rng.rr(2, H) : 1; tsh(p, p + h - 1, k); }\n        else if (is_bsa) ++BD.noop[3];",
                1,
            )
    code = code.replace(
        "      } else if (s >= 3 && r < 60) {\n        int l = rng.ri(100) < 70 ? min(s, 18) : s, x = bad[rng.ri(l)], y = bad[rng.ri(l)];\n        if (x == y) continue;",
        "      } else if (s >= 3 && r < 60) {\n        cur_mt = 4; if (is_bsa) ++BD.att[4];\n        int l = rng.ri(100) < 70 ? min(s, 18) : s, x = bad[rng.ri(l)], y = bad[rng.ri(l)];\n        if (x == y) { if (is_bsa) ++BD.noop[4]; continue; }",
        1,
    )
    code = code.replace(
        "      } else {\n        int x = rng.ri(100), l = rng.rr(2, max(2, min(N - 1, x < 45 ? 5 : (x < 78 ? 20 : max(2, N / 3)))));",
        "      } else {\n        cur_mt = 5; if (is_bsa) ++BD.att[5];\n        int x = rng.ri(100), l = rng.rr(2, max(2, min(N - 1, x < 45 ? 5 : (x < 78 ? 20 : max(2, N / 3)))));",
        1,
    )

    sw_old = """    } else if (m < c3) {
      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);
      if (lo >= hi) continue;
      int b = (!rng.ri(5) && a < hi) ? a + 1 : ((uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) ? (((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) ? pci(u) + 1 : pco(u) - 1) : rng.rr(lo, hi));
      if (b < lo || b > hi || b == a) continue;
      if (a > b) swap(a, b);
      if (b > R[pi[a]] || a < L[pi[b]]) continue;
      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); }
    } else if (m < c4) {
      int a = pu(); if (a >= N) continue; int l = min(N, R[pi[a]]); if (l <= a) continue;
      int b = (uc && sym_ratio > 0.45 && rng.ri(100) < 70 && a > 1 && cand_out_cnt[pi[a - 1]]) ? pco(pi[a - 1]) : rng.rr(a + 1, rng.ri(2) ? min(l, a + max(4, min(60, avg_win))) : l);
      if (b <= a || b > l || a < L[pi[b]]) continue;
      i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); done(); }
    } else {
      // A cyclic reassignment of three cut heads is a block shift.
      // Draw two of its new arcs from the candidate graph.
      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) continue;
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);
    }"""

    sw_new = """    } else if (m < c3) {
      cur_mt = 6; if (is_bsa) ++BD.att[6];
      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);
      if (lo >= hi) { if (is_bsa) ++BD.noop[6]; continue; }
      int b = (!rng.ri(5) && a < hi) ? a + 1 : ((uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) ? (((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) ? pci(u) + 1 : pco(u) - 1) : rng.rr(lo, hi));
      if (b < lo || b > hi || b == a) { if (is_bsa) ++BD.noop[6]; continue; }
      if (a > b) swap(a, b);
      if (b > R[pi[a]] || a < L[pi[b]]) { if (is_bsa) ++BD.wpre[6]; continue; }
      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      if (is_bsa) { ++BD.eval[6]; BD.eval_span[6] += (b - a + 1); BD.eval_dist[6] += (b - a); BD.eval_slen[6] += 1; }
      if (acc(dg, de, dc)) {
        if (is_bsa) ++BD.accp[6];
        if (st.can_swap1(a, b)) {
          if (is_bsa) { BD.acc_span[6] += (b - a + 1); BD.acc_dist[6] += (b - a); BD.acc_slen[6] += 1; }
          st.app_swap1(a, b, dg, de, dc); done();
        } else if (is_bsa) {
          bool wok = (b >= L[pi[a]] && b <= R[pi[a]] && a >= L[pi[b]] && a <= R[pi[b]]);
          bool dok = true;
          for (int w : tout[pi[a]]) if (pos[w] <= b) { dok = false; break; }
          for (int w : tin[pi[b]]) if (pos[w] >= a) { dok = false; break; }
          if (!wok && !dok) ++BD.rej_both[6]; else if (!wok) ++BD.rej_win[6]; else if (!dok) ++BD.rej_dag[6];
        }
      }
    } else if (m < c4) {
      cur_mt = 7; if (is_bsa) ++BD.att[7];
      int a = pu(); if (a >= N) { if (is_bsa) ++BD.noop[7]; continue; }
      int l = min(N, R[pi[a]]); if (l <= a) { if (is_bsa) ++BD.noop[7]; continue; }
      int b = (uc && sym_ratio > 0.45 && rng.ri(100) < 70 && a > 1 && cand_out_cnt[pi[a - 1]]) ? pco(pi[a - 1]) : rng.rr(a + 1, rng.ri(2) ? min(l, a + max(4, min(60, avg_win))) : l);
      if (b <= a || b > l || a < L[pi[b]]) { if (is_bsa) ++BD.wpre[7]; continue; }
      i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
      if (is_bsa) { ++BD.eval[7]; BD.eval_span[7] += (b - a + 1); BD.eval_dist[7] += (b - a); BD.eval_slen[7] += (b - a + 1); }
      if (acc(dg, de, dc)) {
        if (is_bsa) ++BD.accp[7];
        if (st.can_rev(a, b)) {
          if (is_bsa) { BD.acc_span[7] += (b - a + 1); BD.acc_dist[7] += (b - a); BD.acc_slen[7] += (b - a + 1); }
          st.app_rev(a, b, dg, de, dc); done();
        } else if (is_bsa) {
          bool wok = true, dok = true;
          for (int k = a; k <= b && wok; ++k) { int np = a + b - k; if (np < L[pi[k]] || np > R[pi[k]]) wok = false; }
          for (int k = a; k <= b && dok; ++k) for (int w : tout[pi[k]]) if (pos[w] <= b) { dok = false; break; }
          if (!wok && !dok) ++BD.rej_both[7]; else if (!wok) ++BD.rej_win[7]; else if (!dok) ++BD.rej_dag[7];
        }
      }
    } else {
      cur_mt = 8; if (is_bsa) ++BD.att[8];
      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) { if (is_bsa) ++BD.noop[8]; continue; }
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) { if (is_bsa) ++BD.noop[8]; continue; }
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
        else if (is_bsa) ++BD.noop[8];
      } else if (y < z && z < x) tsh(y + 1, z, x);
      else if (is_bsa) ++BD.noop[8];
    }"""
    assert sw_old in code
    code = code.replace(sw_old, sw_new, 1)

    m_old = "  propagate(false, min(TL * 0.08, 0.25));"
    m_new = "  BD.active = (getenv(\"BDIAG_FILE\") != nullptr);\n  propagate(false, min(TL * 0.08, 0.25));"
    assert m_old in code
    code = code.replace(m_old, m_new, 1)

    m_end = "  print_sol(has_best ? best_pi.data() : inits[0].pi.data());"
    m_end_new = "  BD.dump();\n  print_sol(has_best ? best_pi.data() : inits[0].pi.data());"
    assert m_end in code
    code = code.replace(m_end, m_end_new, 1)
    return code


def main():
    v18_crlf = len((ROOT / "solution.cpp").read_bytes()) + (ROOT / "solution.cpp").read_bytes().count(b"\n")
    for kind in ("V", "B0", "B1", "B2"):
        prod = make_b_variant(kind)
        seed_src = add_seed_hook(prod)
        diag_src = make_b_diag(kind)
        (SRC_DIR / f"{kind}_prod.cpp").write_text(prod)
        (SRC_DIR / f"{kind}_seed.cpp").write_text(seed_src)
        (SRC_DIR / f"{kind}_diag.cpp").write_text(diag_src)
        if kind != "V":
            sub_p = SRC_DIR / f"{kind}_sub.cpp"
            C.compress(SRC_DIR / f"{kind}_prod.cpp", sub_p)
            b = sub_p.read_bytes()
            nl = b.count(b"\n")
            crlf = len(b) + nl
            print(f"[{kind}] compressed: LF={len(b)} B, lines={nl}, CRLF={crlf} B (delta vs v18: {crlf - v18_crlf:+d} B, headroom={65536 - crlf} B)")
    print("Built all B sources successfully.")


if __name__ == "__main__":
    main()
