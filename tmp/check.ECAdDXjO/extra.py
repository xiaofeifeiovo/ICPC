import os,json,numpy as np
from pathlib import Path
t=Path(os.environ['TMPDIR'])
for sub in ['off','soft','validate']:
 r=json.loads((t/sub/'recall.json').read_text())
 s=np.array([q[1] for q in r]);a=np.array([q[4] for q in r]).reshape(len(r),-1,1 if sub=='validate' else 3,25)
 D=a[:,:,:,5:].reshape(len(r),-1,a.shape[2],2,2,5)
 for ref in ((0,) if sub=='validate' else (0,1)):
  print(sub,ref)
  allx= D[:,:,ref:3 if ref else 1,:,0 if sub=='validate' else 1,:].sum((2,3))
  mask=(allx[:,0,0]>0)
  mx=allx[mask];h=mx[:,:,1:]/mx[:,:,:1]*100
  print('n',mask.sum(),'num',mx[0,0],'avg',np.round(h.mean(0),4),'pos',(h[:,:,3]-h[:,:1,3]>1e-6).sum(0))
  if sub=='validate':
   m=next(i for i,j in enumerate(r) if j[2]==7)
   h[m]=h[m,0]
   print('guard macro',h.mean(0).round(4),'pos',(h[:,:,3]-h[:,:1,3]>1e-6).sum(0))
   for l in dict.fromkeys(s):
    y=h[s==l]
    print(l,'n',len(y), 'delta',(y[:,2]-y[:,0]).mean(0).round(4))
print('checks')
for tag in ['B','C','D','H']:
 p=Path('tmp/v19_plan/res')/(tag+('_dev25.json' if tag=='H' else '_dev50.json'))
 q=json.loads(p.read_text())
 print(tag,len(q['res']),sum(r['rc']!=0 or not r['valid'] or not r['scorer_valid'] or r['timed_out'] or r['stderr_len'] for r in q['res']))
