#!/usr/bin/env python3
"""Generate submission-ready macro-free readable + compressed sources (SEED hook removed!).
Candidates:
  1. spdlite   : LAZY_DRG + LAZY_REV + bidirectional can_shift_r (NO deletions needed!)
  2. ul_tb_inl : spdlite + memmove/delta app_shift_r + delta-acc + neg12T + 4-term Taylor + split RNG
                 + inline can_shift_r/app_shift_r (removes neutral hungarian_gap_insert/lns_gap_insert
                 to leave >1 KB CRLF headroom!)
  3. spdlite_ng: same as spdlite, also checks whether dropping SEED matches solution.cpp byte convention
  4. combo     : placeholder if ul_c3in passes!
"""
import sys
from pathlib import Path

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')
D = ROOT / 'tmp/v15/helium3'
sys.path.insert(0, str(ROOT / 'bench'))
from compress import compress, verify_bijection

SEED_LINE = '  Rng rng((getenv("SEED") ? strtoull(getenv("SEED"), 0, 10) * 0x9E3779B97F4A7C15ULL : 0ULL) ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'
ORIG_RNG = '  Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);'


def strip_gap_insert(s):
    """Remove neutral hungarian_gap_insert + lns_gap_insert (~2.4 KB compressed, ab_nogap +0.26 neutral)."""
    fwd = 'bool hungarian_gap_insert(State& st, const VP& blks, double alpha, double mu, bool pc, double mix, double tcap);\n'
    assert fwd in s
    s = s.replace(fwd, '', 1)

    i0 = s.index('NOINL int select_indep_blks(')
    i1 = s.index('VI get_worst_cuts(')
    s = s[:i0] + s[i1:]

    j0 = s.index('NOINL bool lns_gap_insert(')
    j1 = s.index('NOINL bool lns_supernode(')
    s = s[:j0] + s[j1:]

    call = '  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;\n'
    assert call in s
    s = s.replace(call, '', 1)
    return s


def apply_spdlite(s):
    # 1. LAZY_REV in rebuild_range (keep ensure_rev() in run_vnd / run_cand_3opt!)
    old = '    if (sym_ratio > 0.35) { rebuild_from(lo); return; }\n'
    assert old in s
    s = s.replace(old, '', 1)
    # 2. Bidirectional can_shift_r (checks O(min(|X|, |Y|)) DAG edges instead of always |X|)
    old = """    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }"""
    new = """    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    if (lx <= ly) { for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; } }
    else { for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw <= b) return false; } }"""
    assert old in s
    s = s.replace(old, new, 1)
    # 3. LAZY_DRG in shift1 and swap1 (skip ~200M tin/tout scans before Metropolis; checked on accept!)
    old = """  auto drg = [&](int u, int& lo, int& hi) {
    lo = L[u]; hi = R[u];
    if (has_dag) { for (int w : tin[u]) lo = max(lo, pos[w] + 1); for (int w : tout[u]) hi = min(hi, pos[w] - 1); }
  };\n"""
    assert old in s
    s = s.replace(old, '', 1)
    old = '      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);'
    assert old in s
    s = s.replace(old, '      int a = pu(), u = pi[a], lo = L[u], hi = R[u], c;', 1)
    old = '      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);'
    assert old in s
    s = s.replace(old, '      int a = pu(), u = pi[a], lo = L[u], hi = R[u];', 1)
    return s


def apply_tb_extras(s, do_inline=True, keep_noinl_for_gcc=False):
    if do_inline and not keep_noinl_for_gcc:
        old = '  NOINL bool can_shift_r(int a, int b, int c) const {'
        assert old in s
        s = s.replace(old, '  inline bool can_shift_r(int a, int b, int c) const {', 1)
        old = '  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c); }'
        new_hdr = '  inline void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) {'
    else:
        old = '  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c); }'
        new_hdr = '  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) {'
    new_app = new_hdr + """
    int lx = b - a + 1, ly = c - b;
    static int tb[MAXN]; static i64 tO[MAXN], tP[MAXN];
    i64 oX = pO[b] - pO[a - 1], pX = pP[b] - pP[a - 1], oY = pO[c] - pO[b], pY = pP[c] - pP[b];
    if (lx <= ly) {
      memcpy(tb, pi + a, sizeof(int) * lx); memcpy(tO, pO + a, sizeof(i64) * lx); memcpy(tP, pP + a, sizeof(i64) * lx);
      memmove(pi + a, pi + b + 1, sizeof(int) * ly); memcpy(pi + a + ly, tb, sizeof(int) * lx);
      for (int k = 0; k < ly; ++k) { pO[a + k] = pO[b + 1 + k] - oX; pP[a + k] = pP[b + 1 + k] - pX; }
      for (int k = 0; k < lx; ++k) { pO[a + ly + k] = tO[k] + oY; pP[a + ly + k] = tP[k] + pY; }
    } else {
      memcpy(tb, pi + b + 1, sizeof(int) * ly); memcpy(tO, pO + b + 1, sizeof(i64) * ly); memcpy(tP, pP + b + 1, sizeof(i64) * ly);
      memmove(pi + a + ly, pi + a, sizeof(int) * lx); memcpy(pi + a, tb, sizeof(int) * ly);
      for (int k = lx - 1; k >= 0; --k) { pO[a + ly + k] = pO[a + k] + oY; pP[a + ly + k] = pP[a + k] + pY; }
      for (int k = 0; k < ly; ++k) { pO[a + k] = tO[k] - oX; pP[a + k] = tP[k] - pX; }
    }
    for (int k = a; k <= c; ++k) pos[pi[k]] = k;
    G += dg; E += de; cost += dc; rev_dirty = true;
  }"""
    assert old in s
    s = s.replace(old, new_app, 1)
    old = '  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0;'
    new = '  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0, neg12T = -12.0 * T; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0; i64 slackB = B - st.cost;'
    assert old in s; s = s.replace(old, new, 1)
    old = '      T = T0 * exp(lr * pr);'
    assert old in s; s = s.replace(old, '      T = T0 * exp(lr * pr); neg12T = -12.0 * T;', 1)
    old = """  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
    double d = ep(st.G + dg, st.E + de, st.cost + dc) - cf;
    if (d >= 0.0) return true;
    if (d < -12.0 * T) return false;"""
    new = """  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
    double d;
    if (!pc) {
      double x = dg * iq;
      double lf = (iq > 0.0 && fabs(x) < 0.14) ? (x * (1.0 - x * (0.5 - x * (0.3333333333333333 - x * 0.25)))) : (Q_s + st.G + dg > 0 ? log((double)(Q_s + st.G + dg)) - lg : -30.0 - lg);
      d = lf - invB * dc - 2.0e-6 * de;
      if (dc > slackB || slackB < 0) { i64 nc = st.cost + dc; d -= (nc > B ? pen * (nc - B) * invB : 0.0) - (st.cost > B ? pen * (st.cost - B) * invB : 0.0); }
    } else d = -(double)dc;
    if (d >= 0.0) return true;
    if (d < neg12T) return false;"""
    assert old in s; s = s.replace(old, new, 1)
    old = '    else { slg(); cf = ep(st.G, st.E, st.cost); }'
    assert old in s; s = s.replace(old, '    else { slg(); slackB = B - st.cost; }', 1)
    old = """        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);"""
    new = """        u64 z_ = rng.u64n();
        int h = 2 + (int)((((u32)(z_ >> 48)) * (u64)(min(N, 4 << (z_ & 3)) - 1)) >> 16);
        int p = 1 + (int)((((u32)((z_ >> 20) & 0xFFFFU)) * (u64)(N - h + 1)) >> 16);
        tsh(p, p + (int)((((u32)((z_ >> 4) & 0xFFFFU)) * (u64)(h - 1)) >> 16), p + h - 1);"""
    assert old in s; s = s.replace(old, new, 1)
    return s


def emit(name, src):
    r = D / f'cand_{name}_readable.cpp'
    c = D / f'cand_{name}.cpp'
    r.write_text(src)
    info = compress(r, c, target_crlf=62800)
    verify_bijection(r, c)
    print(f'cand_{name}: {info}')


if __name__ == '__main__':
    base = (D / 'v15_base.cpp').read_text()
    assert SEED_LINE in base
    # Verify removing SEED gives exact v15_solution_readable!
    clean = base.replace(SEED_LINE, ORIG_RNG, 1)
    which = sys.argv[1:] or ['spdlite']
    if 'spdlite' in which:
        emit('spdlite', apply_spdlite(clean))
    if 'spdlite_ng' in which:
        emit('spdlite_ng', strip_gap_insert(apply_spdlite(clean)))
    if 'tbcore_ng' in which:
        emit('tbcore_ng', strip_gap_insert(apply_tb_extras(apply_spdlite(clean), do_inline=True)))
    if 'tbcore_noinl_ng' in which:
        emit('tbcore_noinl_ng', strip_gap_insert(apply_tb_extras(apply_spdlite(clean), do_inline=False)))
