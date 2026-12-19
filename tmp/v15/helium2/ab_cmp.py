#!/usr/bin/env python3
"""Summarize run_pool.py JSON with pool/spool2 subtotals, z-score, W/L, maxT, and per-family deltas."""
import json, collections, statistics as st, sys

path = sys.argv[1]
base = sys.argv[2] if len(sys.argv) > 2 else 'base'
d = json.load(open(path))
res = d['res']
inv = sum(not r['valid'] for r in res)
maxt = max(r['t'] for r in res)
over = sum(r['t'] > 4.45 for r in res)
print(f'File: {path}  runs={len(res)}  invalid={inv}  maxT={maxt:.2f}s  >4.45s={over}')

t = collections.defaultdict(lambda: collections.defaultdict(dict))
cb = collections.defaultdict(lambda: collections.defaultdict(list))
q = collections.defaultdict(lambda: collections.defaultdict(list))
rk = collections.defaultdict(lambda: collections.defaultdict(list))
for r in res:
    t[r['case']][r['cfg']][r['seed']] = r['pts']
    if r['valid']:
        cb[r['cfg']][r['fam']].append(r['cb'])
        q[r['cfg']][r['fam']].append(r['q'])
        rk[r['cfg']][r['fam']].append(r['r'])

cfgs = sorted({r['cfg'] for r in res} - {base})
seeds = sorted({r['seed'] for r in res})
ns = len(seeds)
print(f'Base: {base}  seeds={seeds}  cases={len(t)}')
print(f'{"cfg":12s} {"ALL":>8s} {"se":>6s} {"z":>5s} {"W/L":>6s} {"pool":>7s} {"sp":>7s} | per-family')
for c in cfgs:
    diffs = [v[c][s] - v[base][s] for v in t.values() for s in v[base] if s in v[c]]
    n_c = len([v for v in t.values() if c in v and base in v])
    se = (st.pstdev(diffs) * (len(diffs) ** 0.5) / ns) if len(diffs) > 1 else 0.0
    tot = sum(diffs) / ns
    z = tot / se if se > 1e-9 else 0.0
    m = lambda v, k: st.mean(v[k].values())
    w = sum(m(v, c) > m(v, base) + 0.005 for v in t.values() if c in v and base in v)
    l = sum(m(v, c) < m(v, base) - 0.005 for v in t.values() if c in v and base in v)
    fam = collections.defaultdict(float)
    for k, v in t.items():
        if c in v and base in v:
            fam[k.split('_')[2]] += m(v, c) - m(v, base)
    pool_d = sum(val for f, val in fam.items() if f not in ('sp10', 'ssq'))
    sp_d = sum(val for f, val in fam.items() if f in ('sp10', 'ssq'))
    fstr = ' '.join(f'{f} {val:+.3f}' for f, val in sorted(fam.items()))
    print(f'{c:12s} {tot:+8.3f} {se:6.3f} {z:+5.2f} {w:2d}/{l:<3d} {pool_d:+7.3f} {sp_d:+7.3f} | {fstr}')
