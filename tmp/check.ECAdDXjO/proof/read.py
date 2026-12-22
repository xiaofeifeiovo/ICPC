from pathlib import Path
import os,json,subprocess,numpy as np
d=Path(__file__).parent
r=json.load(open(d.parent/'validate/recall.json'))
lst=[]
for n,s,p,pts,rows in r:
 inp=Path('tmp/v18_plan/data/dev50')/(n+'.in')
 target=Path('tmp/check.VGm5VbPx')/(n+'.out')
 line=subprocess.check_output([str(d/'test')],stdin=inp.open(),env=dict(os.environ,REF=str(target))).decode().strip()
 x=np.fromstring(line,sep=' ')
 A=np.array(rows)[:,5:].reshape(5,2,2,5)[:,:,0,:].sum(1)
 before=A[0,2];after=A[2,2] if x[3] else before
 print(p,line, before,after)
 assert x[5]==before and x[6]==after
 lst.append([p,*x.tolist()])
(d/'check.json').write_text(json.dumps(lst,indent=1))
X=np.array(lst);T=X[X[:,4]>0,5]
print(len(T),np.percentile(T,[0,50,90,100]),'skipped',X[X[:,4]==0,0])
print('rate using guard',np.mean(X[:,6:8]/(2*(X[:,1:2]-1)),0))
