#!/usr/bin/env python3
"""Interleaved multi-config runner on an instance pool, with score decomposition per family.

python3 tmp/v15/run_pool.py --cfg v14=tmp/v15/bin/v14 --cfg v14_30=tmp/v15/bin/v14_30 \
    --set tmp/v15/pool --seeds 1 --workers 2 --out tmp/v15/res_x.json [--keep DIR] [--filter F1,F3]

Each run records points, validity, wall time, Cost/B, quality (Q+G)/U and risk per edge E/(N-1).
The family is the third '_' field of the case name (ogen.py names: o<seed>_<idx>_<FAM>_n...).
A config may carry environment variables: NAME=BIN:VAR=VAL,VAR2=VAL2. SEED is set per run.
"""
import argparse, json, os, random, subprocess, time, collections, concurrent.futures as cf
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def header(path):
    """N and Q (sum of Q_i, as given) from the first N+1 lines of an instance."""
    with open(path) as f:
        N = int(f.readline().split()[0])
        Q = 0.0
        for _ in range(N):
            Q += float(f.readline().split()[0])
    return N, Q


def fam(name):
    p = name.split('_')
    return p[2] if len(p) > 2 else 'other'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--cfg', action='append', required=True)
    ap.add_argument('--set', action='append', required=True)
    ap.add_argument('--seeds', default='1')
    ap.add_argument('--workers', type=int, default=2)
    ap.add_argument('--out', required=True)
    ap.add_argument('--keep', default=None, help='directory to keep the outputs')
    ap.add_argument('--filter', default=None)
    ap.add_argument('--timeout', type=float, default=120)
    a = ap.parse_args()
    cfgs = []
    for c in a.cfg:
        name, rest = c.split('=', 1)
        b, env = (rest.split(':', 1) + [''])[:2]
        cfgs.append((name, str(Path(b).resolve()), dict(kv.split('=') for kv in env.split(',') if kv)))
    files = sorted(f for d in a.set for f in Path(d).glob('*.in'))
    if a.filter:
        files = [f for f in files if any(x in f.name for x in a.filter.split(','))]
    seeds = [int(x) for x in a.seeds.split(',')]
    jobs = [(f, ci, sd) for f in files for sd in seeds for ci in range(len(cfgs))]
    random.Random(7).shuffle(jobs)
    keep = Path(a.keep) if a.keep else None
    if keep: keep.mkdir(parents=True, exist_ok=True)
    tmpd = ROOT / 'tmp' / 'v15' / 'out_tmp'; tmpd.mkdir(parents=True, exist_ok=True)
    hdr = {f: header(f) for f in files}

    def run(j):
        f, ci, sd = j; name, b, env = cfgs[ci]
        o = (keep / f'{f.stem}.{name}.{sd}.out') if keep else tmpd / f'{f.stem}.{ci}.{sd}.{os.getpid()}.{random.random()}.out'
        e = dict(os.environ); e.update(env); e['SEED'] = str(sd)
        t0 = time.perf_counter()
        with open(f) as fi, open(o, 'w') as fo:
            try:
                subprocess.run([b], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=e, timeout=a.timeout)
            except subprocess.TimeoutExpired:
                pass
        t = time.perf_counter() - t0
        r = subprocess.run([str(ROOT / 'local_scorer'), str(f), str(o)], capture_output=True, text=True)
        d = {}
        for line in r.stdout.splitlines():
            k, _, v = line.partition(':'); d[k.strip()] = v.strip()
        if not keep: o.unlink(missing_ok=True)
        N, Q = hdr[f]
        ok = d.get('valid') == 'yes'
        rec = dict(case=f.stem, fam=fam(f.stem), cfg=name, seed=sd, valid=ok, t=round(t, 3),
                   pts=float(d.get('points', 0)) if ok else 0.0)
        if ok:
            c, B = (float(x) for x in d['cost'].split('/'))
            U = Q + 100 * (N - 1)
            rec.update(cb=c / B, q=(Q + float(d['gain'])) / U if U > 0 else 1.0, r=float(d['risk']) / max(1, N - 1))
        return rec

    res = []
    with cf.ThreadPoolExecutor(a.workers) as ex:
        for rec in ex.map(run, jobs):
            res.append(rec)
    json.dump({'cfgs': cfgs, 'res': res}, open(a.out, 'w'))
    summarize(res, [c[0] for c in cfgs])


def summarize(res, names):
    tab = collections.defaultdict(lambda: collections.defaultdict(list))
    for r in res:
        tab[(r['fam'], r['case'])][r['cfg']].append(r)
    mean = lambda xs, k: sum(x[k] for x in xs) / len(xs)
    print('runs %d, invalid %d, maxT %.2f' % (len(res), sum(not r['valid'] for r in res), max(r['t'] for r in res)))
    fams = sorted({k[0] for k in tab})
    print('%-6s %3s ' % ('fam', 'n') + ' '.join('%12s' % n for n in names) + '   (sum of mean points; deltas vs %s)' % names[0])
    for fm in fams + ['ALL']:
        ks = [k for k in tab if fm in ('ALL', k[0]) and all(n in tab[k] for n in names)]
        tot = [sum(mean(tab[k][n], 'pts') for k in ks) for n in names]
        print('%-6s %3d ' % (fm, len(ks)) + ' '.join('%12.3f' % x for x in tot[:1]) +
              ' '.join('%+12.3f' % (x - tot[0]) for x in tot[1:]))
    print('per-config means over valid runs: Cost/B, quality, risk/edge')
    for n in names:
        rs = [r for r in res if r['cfg'] == n and r['valid']]
        print('  %-10s cb %.4f  q %.4f  r %.4f' % (n, mean(rs, 'cb'), mean(rs, 'q'), mean(rs, 'r')))


if __name__ == '__main__':
    main()
