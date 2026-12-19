#!/usr/bin/env python3
"""Run v15_diag on pool and spool2 with 2 workers, save diag_64.json and print summary."""
import json, os, subprocess, collections, statistics as st, concurrent.futures as cf
from pathlib import Path

ROOT = Path('/Users/feifeixiao/Desktop/ICPC')
HERE = Path(__file__).resolve().parent
BIN = str(HERE / 'v15_diag')

files = sorted(list((ROOT / 'tmp/v15/pool').glob('*.in')) + list((ROOT / 'tmp/v15/spool2').glob('*.in')))
print(f'Running diag on {len(files)} cases, seed 11, 2 workers...')

def run(f):
    e = dict(os.environ); e['SEED'] = '11'
    with open(f) as fi:
        p = subprocess.run([BIN], stdin=fi, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, env=e, timeout=30)
    line = [l for l in p.stderr.splitlines() if l.startswith('DIAG ')][-1]
    d = json.loads(line[5:])
    d['case'] = f.stem
    d['fam'] = f.stem.split('_')[2]
    return d

rows = []
with cf.ThreadPoolExecutor(2) as ex:
    for r in ex.map(run, files):
        rows.append(r)

json.dump(rows, open(HERE / 'diag_64.json', 'w'), indent=1)

fams = sorted({r['fam'] for r in rows})
print('\n=== PHASE TIMINGS (mean seconds) ===')
cols = ['t_prop','t_sid','t_edf','t_ap','t_bl','t_bm','t_ms','bsa_t0','bsa_u','t_bsa','t_ils']
print(f'{"fam":5s} {"n":>2s} ' + ' '.join(f'{c:>6s}' for c in cols) + '  skip   h  bl_ok')
for fm in fams:
    rs = [r for r in rows if r['fam'] == fm]
    vals = ' '.join(f'{st.mean(r[c] for r in rs):6.3f}' for c in cols)
    sk = sum(r['bsa_skip'] for r in rs); hh = sum(r['bsa_h'] for r in rs); bo = sum(r['bl_ok'] for r in rs)
    print(f'{fm:5s} {len(rs):2d} {vals}   {sk:2d}  {hh:2d}    {bo:2d}')

print('\n=== SCORE PROGRESSION (sum of delta pts) ===')
print(f'{"fam":5s} {"n":>2s}  edf->ap  ap->bl  bl->bm  bm->ms  ms->bsa bsa->end  ms_i/r')
for fm in fams:
    rs = [r for r in rows if r['fam'] == fm]
    d = lambda a, b: sum(r[b] - r[a] for r in rs)
    print(f'{fm:5s} {len(rs):2d}  {d("p_edf","p_ap"):+7.2f} {d("p_ap","p_bl"):+7.2f} {d("p_bl","p_bm"):+7.2f} {d("p_bm","p_ms"):+7.2f} {d("p_ms","p_bsa"):+7.2f} {d("p_bsa","p_end"):+8.2f}  {sum(r["ms_i"] for r in rs)}/{sum(r["ms_r"] for r in rs)}')

print('\n=== ILS & LNS DETAILS (mean/totals) ===')
print(f'{"fam":5s} {"rds":>4s} {"si":>3s} {"vi":>3s} {"rb":>4s} {"rw":>4s} {"sti":>3s} {"elu":>3s} | t_rb  t_rw  t_isa t_ivnd t_ilns t_istg | mdp(i/t)  bap(i/t)  gap(i/t)  sn(i/t)')
for fm in fams:
    rs = [r for r in rows if r['fam'] == fm]
    sm = lambda k: sum(r[k] for r in rs)
    mn = lambda k: st.mean(r[k] for r in rs)
    print(f'{fm:5s} {mn("rds"):4.1f} {sm("si"):3d} {sm("vi"):3d} {sm("rbi")}/{sm("rb"):<2d} {sm("rwi")}/{sm("rw"):<2d} {sm("sti"):3d} {sm("elu"):3d} | '
          f'{mn("t_rb"):5.3f} {mn("t_rw"):5.3f} {mn("t_isa"):5.3f} {mn("t_ivnd"):6.3f} {mn("t_ilns"):6.3f} {mn("t_istg"):6.3f} | '
          f'{sm("i_mdp"):2d}/{mn("t_mdp"):.2f}  {sm("i_bap"):2d}/{mn("t_bap"):.2f}  {sm("i_gap"):2d}/{mn("t_gap"):.2f}  {sm("i_sn"):2d}/{mn("t_sn"):.2f}')

print('\n=== CAND RANK DIST of best_pi edges (%) [0-2, 3-11, 12-29, 30-39, 40-63, MISS] ===')
print(f'{"fam":5s} {"cb_p":>5s} {"cp_p":>5s} {"mu_p":>5s} {"cp_o":>5s} {"sym":>5s} {"pav":>3s} | cand_out%                    | pure_eval%')
for fm in fams:
    rs = [r for r in rows if r['fam'] == fm]
    rk = [sum(r['rk'][i] for r in rs) for i in range(6)]; tot = max(1, sum(rk))
    erk = [sum(r['erk'][i] for r in rs) for i in range(6)]; etot = max(1, sum(erk))
    print(f'{fm:5s} {st.mean(r["cb_pre"] for r in rs):5.3f} {st.mean(r["cp_pre"] for r in rs):5.3f} {st.mean(r["mu_post"] for r in rs):5.2f} {st.mean(r["cp_post"] for r in rs):5.3f} {st.mean(r["sym"] for r in rs):5.3f} {sum(r["pav"] for r in rs):3d} | '
          + ' '.join(f'{100*x/tot:4.1f}' for x in rk) + ' | ' + ' '.join(f'{100*x/etot:4.1f}' for x in erk))

print('\n=== ILS PER-k (rd%3: k=0 {0.3,0}, k=1 {0.7,3}, k=2 {1.35,7}) ===')
for k in range(3):
    print(f'k={k}: rds={sum(r["rdk"][k] for r in rows)}  si={sum(r["sik"][k] for r in rows)}  vi={sum(r["vik"][k] for r in rows)}')
