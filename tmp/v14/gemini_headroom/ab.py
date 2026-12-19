#!/usr/bin/env python3
# ab.py --cfg NAME=BIN[:ENV=V,ENV2=V] ... --seeds 1,2 --sets bench,hold,mixed --workers 5 --out file.json
import sys, json, subprocess, time, os, argparse, random, concurrent.futures as cf
from pathlib import Path
W = Path(__file__).resolve().parent; ROOT = Path("/home/feifeishomeserver/ICPC")
ap = argparse.ArgumentParser()
ap.add_argument('--cfg', action='append', required=True)
ap.add_argument('--seeds', default='0'); ap.add_argument('--sets', default='bench,hold,mixed')
ap.add_argument('--workers', type=int, default=5); ap.add_argument('--filter', default=None)
ap.add_argument('--out', default=None); ap.add_argument('--skip_fast', action='store_true')
a = ap.parse_args()
cfgs = []
for c in a.cfg:
    name, rest = c.split('=', 1)
    if ':' in rest: b, envs = rest.split(':', 1); env = dict(kv.split('=') for kv in envs.split(','))
    else: b, env = rest, {}
    cfgs.append((name, b, env))
files = []
for s in a.sets.split(','):
    d = {'bench': ROOT / 'bench/cases', 'hold': W / 'hold/cases', 'mixed': W / 'mixed/cases'}.get(s, Path(s))
    files += sorted(d.glob('*.in'))
if a.filter: files = [f for f in files if any(x in f.name for x in a.filter.split(','))]
if a.skip_fast:
    fast = {'01_edge_n1_q0','02_edge_n2','03_small_n10_tight','04_small_n16_tradeoff','05_small_n30_hard','16_cost_pure_unif','19_cost_dense_dag_tight','22_win_tight_w6','30_feasible_exact_smith_chain'}
    files = [f for f in files if f.stem not in fast]
seeds = [int(x) for x in a.seeds.split(',')]
jobs = [(f, c, s) for f in files for s in seeds for c in range(len(cfgs))]
random.Random(1).shuffle(jobs)
tmpd = W / 'about'; tmpd.mkdir(exist_ok=True)
def run(j):
    f, ci, sd = j; name, b, env = cfgs[ci]
    o = tmpd / f'{f.stem}.{ci}.{sd}.{os.getpid()}.{random.random()}.out'
    e = dict(os.environ); e.update(env); e['SEED'] = str(sd)
    t0 = time.perf_counter()
    with open(f) as fi, open(o, 'w') as fo:
        subprocess.run([b], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=e, timeout=60)
    t = time.perf_counter() - t0
    r = subprocess.run([str(ROOT / 'local_scorer'), str(f), str(o)], capture_output=True, text=True)
    pts = 0.0; valid = False
    for line in r.stdout.splitlines():
        if line.startswith('points:'): pts = float(line.split(':')[1])
        if line.startswith('valid:'): valid = line.split(':')[1].strip() == 'yes'
    o.unlink(missing_ok=True)
    return (f.stem, ci, sd, pts if valid else 0.0, valid, t)
res = []
with cf.ThreadPoolExecutor(a.workers) as ex:
    for r in ex.map(run, jobs): res.append(r)
tab = {}
for st, ci, sd, p, v, t in res: tab.setdefault(st, {}).setdefault(ci, []).append((p, v, t))
def grp(k): return 'bench' if k[0].isdigit() else ('hold' if k[0] in 'hy' else 'mixed')
print('config totals (mean over seeds):')
tot = {}
for ci, (name, b, env) in enumerate(cfgs):
    g = {}
    for k in tab:
        m = sum(x[0] for x in tab[k][ci]) / len(tab[k][ci]); g[grp(k)] = g.get(grp(k), 0) + m
    inv = sum(not x[1] for k in tab for x in tab[k][ci]); mt = max(x[2] for k in tab for x in tab[k][ci])
    tot[ci] = sum(g.values())
    print(f'  {name:12s} total={tot[ci]:.4f} ' + ' '.join(f'{gg}={vv:.4f}' for gg, vv in sorted(g.items())) + f' invalid={inv} maxT={mt:.2f}')
if len(cfgs) > 1:
    for ci in range(1, len(cfgs)):
        w = l = 0; diffs = []
        for k in sorted(tab):
            m0 = sum(x[0] for x in tab[k][0]) / len(tab[k][0]); m1 = sum(x[0] for x in tab[k][ci]) / len(tab[k][ci])
            diffs.append((m1 - m0, k)); w += m1 > m0 + 1e-6; l += m1 < m0 - 1e-6
        diffs.sort()
        print(f'{cfgs[ci][0]} vs {cfgs[0][0]}: delta={tot[ci]-tot[0]:+.4f} W/L={w}/{l}')
        print('   worst:', ', '.join(f'{k}:{d:+.3f}' for d, k in diffs[:6]))
        print('   best :', ', '.join(f'{k}:{d:+.3f}' for d, k in diffs[-6:]))
if a.out: json.dump({'cfgs': cfgs, 'res': res}, open(a.out, 'w'))
