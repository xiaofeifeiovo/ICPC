import json,os,sys,hashlib,numpy as np,subprocess
from pathlib import Path
tmp=Path(__file__).parent
d=Path('tmp/v18_plan')
s=Path('tmp/check.VGm5VbPx')
meta=json.loads((d/'data/dev50/manifest.json').read_text())['cases']
p={r['case']:float(r['score'].split('points: ')[-1]) for r in map(json.loads,(s/'health.jsonl').read_text().splitlines())}
out=[]
for c in meta:
 if c['copy']!=1:continue
 n=c['case']
 path=d/'data/dev50'/(n+'.in')
 assert hashlib.sha256(path.read_bytes()).hexdigest()==c['sha256']
 ref=s/(n+'.out')
 file=tmp/'ref.txt'
 file.write_text((ref.read_text()+'\n')*2)
 data=subprocess.check_output([str(tmp/'probe')],stdin=path.open(),env=dict(os.environ,REF=str(file))).decode().splitlines()
 score=np.fromstring(data[0],sep=' ')
 assert np.max(abs(score-p[n]))<1.e-7
 rows=np.array([[float(x) for x in ln.split()] for ln in data[1:]])
 out.append([n,c['stratum'],c['pos'],score.tolist(),rows.tolist()])
(tmp/'recall.json').write_text(json.dumps(out,indent=1))
