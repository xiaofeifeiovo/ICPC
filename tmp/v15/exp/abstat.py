import json,collections,statistics as st,sys
d=json.load(open(sys.argv[1])); base=sys.argv[2] if len(sys.argv)>2 else 'base'
t=collections.defaultdict(lambda: collections.defaultdict(dict))
for r in d['res']: t[r['case']][r['cfg']][r['seed']]=r['pts']
cfgs=sorted({r['cfg'] for r in d['res']}-{base}); ns=len({r['seed'] for r in d['res']})
for c in cfgs:
    diffs=[v[c][s]-v[base][s] for v in t.values() for s in v[base]]
    m=lambda v,k: st.mean(v[k].values())
    w=sum(m(v,c)>m(v,base)+0.005 for v in t.values()); l=sum(m(v,c)<m(v,base)-0.005 for v in t.values())
    fam=collections.defaultdict(float)
    for k,v in t.items(): fam[k.split('_')[2]]+=m(v,c)-m(v,base)
    print('%-9s %+.3f se %.3f W/L %d/%d  '%(c,sum(diffs)/ns,st.pstdev(diffs)*len(diffs)**0.5/ns,w,l)+' '.join('%s %+.3f'%kv for kv in sorted(fam.items())))
