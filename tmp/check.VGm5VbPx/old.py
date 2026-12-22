import sys,json,statistics,itertools
from pathlib import Path
sys.path.insert(0,'tmp/v18_plan')
from harness import log_mean_decomp
import numpy as np
for name in ['s5_sealA100','s5_sealB100','s4_sel100','s3d_colab_dev50']:
 print(name)
 d=json.loads((Path('tmp/v18_plan/res')/(name+'.json')).read_text())
 seeds=d['seeds']
 x={(r['case'],r['seed'],r['cfg']):r for r in d['res']}
 assert len(x)==len(d['cases'])*len(seeds)*len(d['cfgs'])==len(d['res'])
 assert all(r['valid'] for r in d['res'])
 a,b=('v17','v18') if name.startswith('s5') else ('sk_both85','sk_both100') if name.startswith('s4') else ('sk10_fl85_ng','sk_nobad2_ng')
 rows=[]
 for c in d['cases']:
  data=[(x[c['case'],s,a],x[c['case'],s,b]) for s in seeds]
  diff=np.mean([[v for k,v in log_mean_decomp(u,w,c['features']['N']).items()] for u,w in data],axis=0)
  bestgap=max(w['pts'] for u,w in data)-statistics.mean(w['pts'] for u,w in data)
  rows.append([c['stratum'],c['pos'],c['features']['dag_local'],*diff[:3],diff[4],bestgap])
 print('group, n, qual, risk, cost, total, bestgap')
 for t in list(d['weights'])+['all']:
  a1=np.array([r[3:] for r in rows if t=='all' or r[0]==t])
  print(t,len(a1),np.round(a1.sum(0)*25/len(rows),4))
 for loc in [True,False]:
  a1=np.array([r[3:] for r in rows if r[2]==loc])
  if len(a1):print(loc,len(a1),np.round(a1.mean(0),4))
