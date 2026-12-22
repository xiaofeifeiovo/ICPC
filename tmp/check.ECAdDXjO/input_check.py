import os,json,hashlib,numpy as np
from pathlib import Path
t=Path(os.environ['TMPDIR'])
prev=set()
for j in [*Path('tmp/v18_plan/data').glob('*/manifest.json'),Path('tmp/v19_plan/data/dev50/manifest.json')]:
 prev.update(c['sha256'] for c in json.loads(j.read_text())['cases'])
for path in [Path('tmp/v18_plan/data/dev50'),Path('tmp/check.VGm5VbPx/dev50'),t/'dev50']:
 cs=json.loads((path/'manifest.json').read_text())['cases'];active=[];tag=[];seen=set()
 for c in cs:
  f=path/(c['case']+'.in')
  assert hashlib.sha256(f.read_bytes()).hexdigest()==c['sha256'] and c['sha256'] not in seen
  seen.add(c['sha256'])
  n=c['features']['N']
  with f.open() as h:
   assert n==int(h.readline().split()[0])
   for i in range(n):h.readline()
   off=np.fromstring(' '.join(h.readline() for i in range(n)),sep=' ').reshape(n,n)[~np.eye(n,dtype=bool)]
  r=(off>=50).mean();l=(off<=10).mean()
  ok=n>=250 and .03<=r<=.25 and l>=.65
  if ok:active.append(c['case'])
  if c['stratum'] in ['sp10','ssq']:tag.append(c['case'])
 print(path,'overlap',len(seen&prev),'hashok',len(seen),'ids',len(active),len(tag),'mis',set(active)^set(tag))
 print('hash',hashlib.sha256(('\n'.join(sorted(seen))+'\n').encode()).hexdigest())
print('previous',len(prev))
