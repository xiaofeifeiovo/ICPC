#!/usr/bin/env python3
"""Check sym_ratio (with R vs S-only) and cand_out/cand_in overlap across spool2, cpool, pool."""
import math, numpy as np
from pathlib import Path
from diag_struct import load

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')

def sym_ratio_v15(I):
    N = I['N']; S, R, Q = I['S'], I['R'], I['Q']
    init_al = 1.0 / max(1.0, float(Q.sum()) + 50.0 * (N - 1))
    w = init_al * S - 0.002 * R
    step = 2 if N > 200 else 1
    idx = np.arange(0, N, step)
    A = w[np.ix_(idx, idx)]; B = A.T
    iu = np.triu_indices(len(idx), k=1)
    a, b = A[iu], B[iu]
    vals = np.concatenate([a, b])
    sig = float(vals.std())
    sd = float(np.abs(a - b).mean())
    sr_v15 = max(0.0, min(1.0, 1.0 - sd / (1.5 * sig))) if sig > 1e-12 else 0.0
    # S only
    As = S[np.ix_(idx, idx)]; a, b = As[iu], As.T[iu]
    sigs = float(np.concatenate([a, b]).std())
    sr_S = max(0.0, min(1.0, 1.0 - float(np.abs(a - b).mean()) / (1.5 * sigs))) if sigs > 1e-12 else 0.0
    return sr_v15, sr_S

for pname in ['spool2', 'cpool', 'pool']:
    d = ROOT / 'tmp/v15' / pname
    print(f'\n=== {pname} ===')
    for f in sorted(d.glob('*.in')):
        if pname == 'pool' and not any(x in f.name for x in ['F1s', 'F1q', 'o1501_01', 'o1501_34', 'o1501_43']):
            continue
        I = load(f)
        s15, sS = sym_ratio_v15(I)
        if pname == 'pool' or 'ssq' in f.name or 'sp10' in f.name or 'cn10q' in f.name:
            # also check fraction of high S (>=50) edges
            N = I['N']; hi_frac = (I['S'] >= 50).sum() / (N * (N - 1))
            print(f'{f.stem:40s} N={N:3d} M={len(I["E"]):4d} sym_v15={s15:.3f} sym_S={sS:.3f} hiS={hi_frac:.3f}')
