import numpy as np,json,math,itertools,collections
from pathlib import Path
root=Path('tmp/v19_plan/res')
D={i:json.loads((root/(i+'_dev50.json')).read_text()) for i in 'BCD'}
assert all(x['seeds']==[71,72] and x['cases']==D['B']['cases'] for x in D.values())
C=D['B']['cases']; W=D['B']['weights']
strata=np.array([c['stratum'] for c in C])
P=np.array([c['pos'] for c in C])
def get(x,cn,field='pts'):
 a={(r['case'],r['seed']):r[field] for r in x['res'] if r['cfg']==cn}
 return np.array([[a[(c['case'],s)] for s in x['seeds']] for c in x['cases']])
A={}
for i,x in D.items():
 k=[(r['case'],r['cfg'],r['seed']) for r in x['res']]
 assert len(k)==len(set(k))==100*len(x['cfgs']) and all(r['valid'] and r['scorer_valid'] and not r['stderr_len'] and not r['timed_out'] and not r['rc'] and r['wall']<5 for r in x['res'])
 for cfg,*_ in x['cfgs']:
  A[i if cfg=='V' else cfg]=get(x,cfg)
V=np.array([A[i] for i in 'BCD'])
def desc(K,Z):
 z=Z.mean(axis=1)
 rng=np.random.default_rng(1901)
 dv=sum(rng.choice(z[strata==s],size=(10000,2*w)).sum(1)/2 for s,w in W.items())
 print(K, 'delta/seed', np.round(Z.sum(0)/2,4), 'avg',round(np.sum(z)/2,4),'CI',np.round(np.percentile(dv,[2.5,97.5]),4),'SE',round(dv.std(),4),'wtl', (z>.005).sum(),(abs(z)<=.005).sum(),(z<-.005).sum(),'layers',np.round([z[strata==s].sum()/2 for s in W],4))
for a,b in ('BC','BD','CD'): desc(a+'-'+b,A[a]-A[b])
print('baseline ranges',np.round(np.quantile(np.ptp(V,axis=0),[0,.5,.9,.95,1]),5))
print('mean within triplet sd, pooled sd', np.std(V,axis=0,ddof=1).mean(),np.mean(np.var(V,axis=0,ddof=1))**.5, 'Delta25 A/A predicted sd',np.sqrt(np.var(V,axis=0,ddof=1).sum()*2)/4)
for s in W:
 v=np.var(V[:,strata==s,:],axis=0,ddof=1)
 print(s,'sd',np.mean(v)**.5,'var share',v.sum()/np.var(V,axis=0,ddof=1).sum(), 'nsha',sum(strata==s))
for k in A:
 if len(k)==2:desc(k+'-local',A[k]-A[k[0]]);desc(k+'-pool',A[k]-V.mean(0))
H=json.loads((root/'H_dev25.json').read_text())
assert len(set((r['case'],r['seed'],r['cfg']) for r in H['res']))==len(H['res'])==150 and all(r['valid'] for r in H['res'])
def decomp(a,b):
 p1,p0=get(H,a),get(H,b)
 logdiff=np.log(p1/p0)
 l=np.divide((p1-p0),logdiff,out=p0.copy(),where=logdiff!=0)
 dq=l*np.log(get(H,a,'q')/get(H,b,'q'))
 dr=l*(-.002)*(get(H,a,'risk')-get(H,b,'risk'))
 dc=l*(get(H,b,'cb')-get(H,a,'cb'))
 print('max err',abs(p1-p0-dq-dr-dc).max())
 return np.stack([p1-p0,dq,dr,dc],axis=2)
I=np.array([c['pos'] for c in H['cases']]); S=np.array([c['stratum'] for c in H['cases']])
m=~np.isin(I,[7,12,20]); Z=decomp('H1','H2');Y=decomp('H1','H0');X=decomp('H2','H0')
print('H1-H0 raw', Y.mean(1).sum(0),'H2-H0 raw',X.mean(1).sum(0),'H1-H2 raw',Z.mean(1).sum(0))
for s in list(W)+['ALL','SP','others']:
 f=((S==s) if s in W else (np.ones(len(m),bool) if s=='ALL' else (np.isin(S,['sp10','ssq'])==(s=='SP')))) & m
 print(s,'n',f.sum(),'H1',Y[f].mean(1).sum(0).round(4),'H2',X[f].mean(1).sum(0).round(4),'diff',Z[f].mean(1).sum(0).round(4),'seeds',Z[f,:,0].sum(0).round(4))
for j,p in enumerate(I):
 print(p,S[j],Y[j,:,0].round(4),X[j,:,0].round(4),Z[j].mean(0).round(4))
dlog=json.loads((root/'D_dlog_c0.json').read_text())
for cfg in ('V','D0','D1'):
 r=[r for _,_,c,r in dlog if cfg==c]
 print(cfg,{k:round(sum(x[k] for x in r),4) for k in r[0]})
