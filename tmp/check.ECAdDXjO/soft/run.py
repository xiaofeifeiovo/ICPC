import json,os,sys,hashlib,numpy as np,subprocess
from pathlib import Path
tmp=Path(__file__).parent
d=Path('tmp/v18_plan')
s=Path('tmp/check.VGm5VbPx')
meta=json.loads((d/'data/dev50/manifest.json').read_text())['cases']
p={(r['case'],r['seed']):r['pts'] for r in json.loads((s/'pilot.json').read_text())['res'] if r['cfg']=='v18'}
h={(r['case'],r['seed']):r['pts'] for r in json.loads((d/'res/r1_h012.json').read_text())['res'] if r['cfg']=='H1'}
out=[]
for c in meta:
 if c['copy']:continue
 n=c['case']
 path=d/'data/dev50'/(n+'.in')
 assert hashlib.sha256(path.read_bytes()).hexdigest()==c['sha256']
 outs=[s/'pilot_out'/f'{n}.v18.s{j}.out' for j in (61,62)]+[d/'diag/h012_out'/f'{n}.H1.s{j}.out' for j in (41,42)]
 file=tmp/'ref.txt'
 file.write_text('\n'.join(x.read_text() for x in outs))
 data=subprocess.check_output([str(tmp/'probe')],stdin=path.open(),env=dict(os.environ,REF=str(file))).decode().splitlines()
 score=np.fromstring(data[0],sep=' ')
 assert np.max(abs(score-[p[n,61],p[n,62],h[n,41],h[n,42]]))<1.e-7,(score,n)
 rows=np.array([[float(x) for x in ln.split()] for ln in data[1:]])
 out.append([n,c['stratum'],c['pos'],score.tolist(),rows.tolist()])
(tmp/'recall.json').write_text(json.dumps(out,indent=1))
