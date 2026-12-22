import json,numpy as np
from pathlib import Path
r=json.loads((Path(__file__).parent/'recall.json').read_text())
s=np.array([q[1] for q in r]);a=np.array([q[4] for q in r]).reshape(len(r),5,25)
D=a[:,:,5:].reshape(len(r),5,2,2,5)[:,:,:,0,:]
print('times ms',np.percentile(a[:,:,2],[50,100],axis=0)*1e3,'tau ratio',np.median(a[:,:,3]/a[:,0:1,3],axis=0))
print('count input edges', D[:,0,0,0].sum())
for st in ['all','F1','sp10','ssq','corr','F2','F3']:
 z=D if st=='all' else D[s==st]
 print(st,'out/in pooled. top1/4/12/weighted hit; rows V,nodag,blend,held,V_other_tau')
 w=z.sum(2)
 v=w[:,:,1:]/w[:,:,:1]*100
 print('delta list-hit pos / zero',((v[:,:,3]-v[:,:1,3])>1.e-6).sum(0), (np.abs(v[:,:,3]-v[:,:1,3])<1.e-6).sum(0))
 print('macro: ',np.round(v.mean(0),3))
 print('micro: ',np.round((w[:,:,1:].sum(0)/w[:,:,:1].sum(0))*100,3))
print('each p,delta vs V',[(i[2],(x[2,:,4].sum()/x[2,:,0].sum()-x[0,:,4].sum()/x[0,:,0].sum())*100) for i,x in zip(r,D)])
