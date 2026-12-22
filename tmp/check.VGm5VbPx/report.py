from pathlib import Path
import os,json
import numpy as np
T=Path(os.environ['TMPDIR'])
log=[json.loads(l) for l in (T/'health.jsonl').read_text().splitlines()]
print('runs',len(log),len(set(r['case'] for r in log)),max(r['wall'] for r in log),max(r['cpu'] for r in log))
d=[]
for r in log:
 if not r['run']: print('skip',r['case']); continue
 rows=(T/(r['case']+'.txt')).read_text().splitlines()
 n,u,a,b=map(float,rows[0].split());sc=float(r['score'].split('points: ')[1])
 assert sc+1e-6>=b>=a
 v=[list(map(int,l.split())) for l in rows[1:]]
 c=np.array(v[::9]);m=np.array([w for i,w in enumerate(v) if i%9]).reshape(3,8,12)
 assert (m[:,7,0]==m[:,7,1]+m[:,7,8:].sum(1)).all(), (r['case'],m[:,7,:])
 assert (m[:,[0,1,2,3,7],1]>=m[:,[0,1,2,3,7],2]).all()
 assert (m[:,[0,1,2,3,7],2]>=m[:,[0,1,2,3,7],4]).all()
 d.append([r['group'],c,m,b-a,sc-b,n,u])
for g in ['all','F1','sp10','ssq','corr','F2','F3']:
 ss=[e for e in d if g=='all' or e[0]==g]
 if not ss:continue
 print(g,len(ss),'BSA and postSA gains (sum): ',np.round(np.sum([e[3:5] for e in ss],axis=0),4), 'SA ran',sum(e[3]>0 for e in ss))
 c=sum(e[1] for e in ss);m=sum(e[2] for e in ss)
 print('cuts',np.round(100*c[:,2:7]/c[:,1:2],2).tolist())
 if g=='all':
  print('raw',c)
  print('macro avg',np.round(np.mean([100*e[1][:,2:7]/e[1][:,1:2] for e in ss],axis=0),2))
  print('paired win',np.sum([e[1][:,5]>e[1][:,4] for e in ss],axis=0))
  print('per phase x3 ,total')
  for mm in [*m,m.sum(0)]:
   print('c3, % reached tsh,followed by reasons',np.round(mm[7,[1,8,9,10,11]]*100/mm[7,0],3),mm[7].tolist())
   print('hits',mm[:,5], 'trials',mm[:,0].sum())
  print('id att tsh ev probes feasible acc imp, rates of call/eval/feasible/acc')
  for j,(a,h,e,_,acc,imp,p,ok,*_) in enumerate(m.sum(0)):
   if not a:continue
   print(j,a,h,e,p,ok,acc,imp,np.round(np.array([h/a,e/a,ok/max(1,p),acc/a])*100,3))
 else:
  print('noC3,eval%,feas%,acc%,imps%',np.round([100-100*m[:,7,1].sum()/m[:,7,0].sum(),100*m[:,7,2].sum()/m[:,7,0].sum(),100*m[:,7,7].sum()/max(1,m[:,7,6].sum()),100*m[:,7,4].sum()/m[:,7,0].sum(),100*m[:,7,5].sum()/max(1,m[:,:,5].sum())],3))
