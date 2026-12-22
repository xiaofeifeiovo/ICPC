from pathlib import Path
import hashlib,json,os
import numpy as np
root=Path(os.environ['TMPDIR'])
records=[json.loads(row) for row in (root/'health.jsonl').read_text().splitlines()]
manifest=json.loads(Path('tmp/v18_plan/data/dev50/manifest.json').read_text())
assert len(records)==50 and {r['case'] for r in records}=={c['case'] for c in manifest['cases']}
meta={c['case']:c for c in manifest['cases']}
out={'description':'v18 main anneal only (dur > 1 s, !pc). Apple Clang 16.0.0 -O2 -std=c++17, 4.35 s. dev50, default RNG. Two workers. No score A/B in this file.','source':hashlib.sha256(Path('solution_readable.cpp').read_bytes()).hexdigest(),'cut_cols':['snapshots','items','same_edge_at_position','edge_still_present','current_worst18_at_old_position','current_worst18_at_tail_position','tail_last','sum_iteration_age'],'moves':['shift1','blk_rot','blk_cout','blk_bad2','blk_rand','swap','reverse','c3cut'],'move_cols':['trials','tsh','ev_shift_r','reserved','accepted','new_best','can_shift_sample','can_shift_pass','c3_missing','c3_y_is_x','c3_z_is_x_or_y','c3_wrong_order'],'cases':[]}
for r in records:
 f=root/(r['case']+'.txt')
 c=meta[r['case']]
 assert 'valid: yes' in r['score'] and f.exists()==r['run']
 r.update(sha256=c['sha256'])
 if f.exists():
  lines=f.read_text().splitlines()
  assert len(lines)==28
  n,d,a,b=map(float,lines[0].split())
  assert int(n)==c['features']['N'] and d>1
  v=[list(map(int,z.split())) for z in lines[1:]]
  cuts=np.array(v[::9])
  counts=np.array([w for j,w in enumerate(v) if j%9]).reshape(3,8,12)
  assert np.all(counts[:,7,0]==counts[:,7,1]+counts[:,7,8:].sum(axis=1))
  assert np.all(cuts[:,0]*18==cuts[:,1])
  assert (counts[:,:,7]<=counts[:,:,6]).all()
  r.update(duration=d,score_in=a,score_out=b,cuts_by_third=cuts.tolist(),moves_by_third=counts.tolist())
 out['cases'].append(r)
cs=[r for r in records if r['run']]
out['total_moves']=np.sum([r['moves_by_third'] for r in cs],axis=(0,1)).tolist()
out['total_cuts']=np.sum([r['cuts_by_third'] for r in cs],axis=0).tolist()
print(len(cs),out['total_cuts'],out['total_moves'])
(root/'v18_diagnostics.json').write_text(json.dumps(out,ensure_ascii=False,indent=1)+'\n')
