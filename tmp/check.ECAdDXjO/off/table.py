import json,numpy as np
from pathlib import Path
r=json.loads((Path(__file__).parent/'recall.json').read_text())
s=np.array([q[1] for q in r]);a=np.array([q[4] for q in r]).reshape(len(r),-1,3,25)
D=a[:,:,:,5:].reshape(len(r),-1,3,2,2,5)
print('all n=25. all/new counts',D[:,0,:,0,:,0].sum(0))
print('times (ms)',np.percentile(a[:,:,0,2],[50,100],axis=0)*1e3,'tau ratio',np.median(a[:,:,0,3]/a[:,0:1,0,3],axis=0))
for st in ['all','F1','sp10','ssq','corr','F2','F3']:
 z=D if st=='all' else D[s==st]
 print(st,'out/in pooled. top1/4/12/weighted hit; rows V,exact,half,full,blend,cold,hot')
 for i in range(z.shape[1]):
  def val(g):
   t=g.reshape(-1,5).sum(0)
   return f'{t[1]*100/t[0]:.2f}/{t[2]*100/t[0]:.2f}/{t[3]*100/t[0]:.2f}/{t[4]*100/t[0]:.3f}'
  print(i, 'v18 all',val(z[:,i,0,:,0]),'new',val(z[:,i,0,:,1]),'v17H1 all',val(z[:,i,1:,:,0]),'new',val(z[:,i,1:,:,1]))
print('case-wise H1', 'delta of expected hit, new edges only')
n=D[:,:,1:,:,1,0].sum((2,3)); m=np.divide(D[:,:,1:,:,1,4].sum((2,3)),n,where=n>0,out=np.zeros_like(n))*100
print('num positive', (m>m[:,0:1]).sum(0),'avg delta',(m-m[:,0:1]).mean(0))
for j in range(len(r)):
 print(r[j][2],r[j][1],(m[j]-m[j,0]).round(3))
