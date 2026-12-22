from pathlib import Path
d=Path(__file__).parent
s=(d.parent/'fit/solution_readable.cpp').read_text().splitlines(True)
def getline(start):
 return next(i for i,l in enumerate(s) if l.startswith(start))
t=''.join(s[:getline('  if (edge_matters) {\n')])
assert t.rstrip().endswith('double alpha = g_alpha(mg);')
t+="""
  rebuild_candidates(alpha);
  static int hits[2][501][501];
  int on=0;double dt=0;
  for(int it=0;it<2;it++){
    if(it){
      double ts=elapsed_sec();prepare_mix(ts+.065);dt=elapsed_sec()-ts;
      on=cmix!=meet_cost;
      rebuild_candidates(alpha);
    }
    for(int i=0;i<N;i++){
      for(int j=0;j<min(cand_out_cnt[i],4);j++)++hits[it][i][cand_out[i][j]];
      for(int j=0;j<min(cand_in_cnt[i],4);j++)++hits[it][cand_in[i][j]][i];
    }
  }
  FILE* ref=fopen(getenv("REF"),"r");
  int prev=-1,c[2]={};
  for(int k=1;k<=N;k++){
    int cur; if(fscanf(ref,"%d",&cur)!=1)abort();--cur;
    if(k>1)for(int j=0;j<2;j++)c[j]+=hits[j][prev][cur];
    prev=cur;
  }
  printf("%d %d %d %d %.9f %d %d %d %d %d %d\\n",N,M,has_best,on,dt,c[0],c[1],pinned_cnt,dense_pins,has_dag,no_win);
  return 0;
}
"""
(d/'solution_readable.cpp').write_text(t)
