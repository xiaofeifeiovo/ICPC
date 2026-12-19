#!/usr/bin/env python3
"""Run hopt across tmp/v15/pool/ (cold and/or warm-started from out_headroom) with <=2 workers.

Usage:
  python3 tmp/v15/helium/run_hopt_suite.py --time 30 --mode hybrid --warm --out tmp/v15/helium/res_hopt.json [--cases c1,c2] [--seeds 1] [--workers 2]
"""
import argparse, concurrent.futures as cf, json, re, subprocess, time
from pathlib import Path

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')
POOL = ROOT / 'tmp' / 'v15' / 'pool'
OUT_HR = ROOT / 'tmp' / 'v15' / 'out_headroom'
HOPT = ROOT / 'tmp' / 'v15' / 'helium' / 'hopt'
SCORER = ROOT / 'local_scorer'
BOUNDS = ROOT / 'tmp' / 'v15' / 'helium' / 'bounds.json'
WORK = ROOT / 'tmp' / 'v15' / 'helium'


def header(path):
    with open(path) as f:
        N = int(f.readline().split()[0])
        Q = sum(float(f.readline().split()[0]) for _ in range(N))
    return N, Q


def score_out(inp, outp, N, Q):
    if not outp.exists() or outp.stat().st_size == 0:
        return dict(valid=False, pts=0.0)
    r = subprocess.run([str(SCORER), str(inp), str(outp)], capture_output=True, text=True)
    d = {}
    for line in r.stdout.splitlines():
        k, _, v = line.partition(':')
        d[k.strip()] = v.strip()
    ok = d.get('valid') == 'yes'
    if not ok:
        return dict(valid=False, pts=0.0)
    c, B = (float(x) for x in d['cost'].split('/'))
    U = Q + 100.0 * (N - 1)
    return dict(
        valid=True,
        pts=float(d['points']),
        cb=c / B,
        cost=int(c),
        B=int(B),
        gain=float(d['gain']),
        risk=float(d['risk']),
        q=(Q + float(d['gain'])) / U if U > 0 else 1.0,
        r=float(d['risk']) / max(1, N - 1),
    )


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--bin', default=str(HOPT))
    ap.add_argument('--time', type=float, default=30.0)
    ap.add_argument('--mode', default='hybrid')
    ap.add_argument('--warm', action='store_true')
    ap.add_argument('--warm-cfg', default='v14_30')
    ap.add_argument('--seeds', default='1')
    ap.add_argument('--workers', type=int, default=2)
    ap.add_argument('--cases', default=None)
    ap.add_argument('--out', required=True)
    ap.add_argument('--keep-dir', default=None)
    a = ap.parse_args()

    files = sorted(POOL.glob('*.in'))
    if a.cases:
        want = set(a.cases.split(','))
        files = [f for f in files if f.stem in want or any(w in f.stem for w in want)]
    seeds = [int(x) for x in a.seeds.split(',')]
    hdr = {f.stem: header(f) for f in files}
    keep_dir = Path(a.keep_dir) if a.keep_dir else None
    if keep_dir:
        keep_dir.mkdir(parents=True, exist_ok=True)

    # Load existing v14 / v14_30 baseline scores
    base = {}
    for f in files:
        N, Q = hdr[f.stem]
        base[f.stem] = {}
        for cfg in ('v14', 'v14_30'):
            op = OUT_HR / f'{f.stem}.{cfg}.1.out'
            if op.exists() and op.stat().st_size > 0:
                base[f.stem][cfg] = score_out(f, op, N, Q)

    jobs = [(f, sd) for f in files for sd in seeds]

    def run_one(job):
        f, sd = job
        N, Q = hdr[f.stem]
        outp = (keep_dir / f'{f.stem}.{a.mode}.{"w" if a.warm else "c"}.{sd}.out') if keep_dir else (WORK / f'tmp_{f.stem}_{sd}_{a.mode}.out')
        cmd = [str(Path(a.bin).resolve()), '--time', str(a.time), '--seed', str(sd), '--mode', a.mode, '--out', str(outp)]
        warm_used = None
        if a.warm:
            wp = OUT_HR / f'{f.stem}.{a.warm_cfg}.1.out'
            if not wp.exists() or wp.stat().st_size == 0:
                wp = OUT_HR / f'{f.stem}.v14.1.out'
            if wp.exists() and wp.stat().st_size > 0:
                cmd += ['--warm', str(wp)]
                warm_used = wp.name
        t0 = time.perf_counter()
        with open(f) as fi:
            res = subprocess.run(cmd, stdin=fi, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
        dt = time.perf_counter() - t0
        sc = score_out(f, outp, N, Q)
        if not keep_dir and outp.exists():
            outp.unlink()
        rec = dict(
            case=f.stem, fam=f.stem.split('_')[2], seed=sd, mode=a.mode,
            warm=warm_used, time=round(dt, 2), **sc,
            v14=base[f.stem].get('v14'),
            v14_30=base[f.stem].get('v14_30'),
        )
        v14p = rec['v14']['pts'] if rec['v14'] and rec['v14']['valid'] else None
        v30p = rec['v14_30']['pts'] if rec['v14_30'] and rec['v14_30']['valid'] else None
        rec['d_v14'] = round(rec['pts'] - v14p, 6) if v14p is not None and rec['valid'] else None
        rec['d_v30'] = round(rec['pts'] - v30p, 6) if v30p is not None and rec['valid'] else None
        return rec

    results = []
    with cf.ThreadPoolExecutor(max_workers=min(2, a.workers)) as ex:
        for i, rec in enumerate(ex.map(run_one, jobs), 1):
            results.append(rec)
            dv14 = f"{rec['d_v14']:+.4f}" if rec['d_v14'] is not None else "   n/a"
            dv30 = f"{rec['d_v30']:+.4f}" if rec['d_v30'] is not None else "   n/a"
            print(f"[{i:2d}/{len(jobs)}] {rec['case']:42s} pts={rec['pts']:7.4f} "
                  f"dv14={dv14} dv30={dv30} cb={rec.get('cb',0):.4f} q={rec.get('q',0):.4f} r={rec.get('r',0):.4f}",
                  flush=True)

    Path(a.out).write_text(json.dumps(results, indent=2))
    print(f"Saved {len(results)} records to {a.out}")


if __name__ == '__main__':
    main()
