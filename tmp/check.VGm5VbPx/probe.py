from pathlib import Path
import hashlib, os
T = Path(os.environ['TMPDIR'])
src=Path('solution_readable.cpp').read_bytes()
assert hashlib.sha256(src).hexdigest()=='26a4cc0003093934ace6b57e9c79fa1b52755610c94110f3e4d3de79bab801fa'
add={
1995:'''
  bool track18 = !pc && dur > 1;
  int op=0, phase=0;
  u64 cnt[3][8][12]={}, cuts[3][8]={};
  int saveL[44]={}, saveR[44]={};
  u64 *cur=cnt[0][0];
  const long double start18=best_pts;
''',
1999:'''    long double old18=best_pts;''',
2000:'''    if(track18) { ++cur[4]; if (best_pts>old18+1e-12L) ++cur[5]; }''',
2002:'''    if(track18) ++cur[1];''',
2004:'''    if(track18) {
      ++cur[2];
      if((cur[2] & 1023)==37) {
        ++cur[6]; if(st.can_shift_r(x,y,z)) ++cur[7];
      }
    }''',
2031:'''      phase=min(2,int(pr*3));''',
2038:'''      if(track18 && uc && (i&16383)==0) {
        for(int j=0;j<vsz(bad);++j) {saveL[j]=pi[bad[j]];saveR[j]=pi[bad[j]+1];}
      }''',
2040:'''    if(track18 && uc && ((i * 0x9e3779b97f4a7c15ULL)>>52)==17) {
      int n=min(vsz(bad),18); VI real18=get_worst_cuts(st,g_alpha(st.G),n);
      auto& z=cuts[phase]; ++z[0];
      for(int j=0;j<n;++j){
        int k=bad[j],u=saveL[j],v=saveR[j],p=pos[u];
        ++z[1]; z[2]+=(pi[k]==u && pi[k+1]==v); z[3]+=(p<N && pi[p+1]==v);
        z[4]+=find(real18.begin(),real18.end(),k)!=real18.end();
        z[5]+=find(real18.begin(),real18.end(),p)!=real18.end();
        z[6]+=(p==N); z[7]+=(i&16383);
      }
    }''',
2041:'''    auto select18=[&](int kind){ op=kind; cur=cnt[phase][op]; if(track18) ++cur[0]; };''',
2042:'      select18(0);',
2053:'        select18(1);',
2059:'        select18(2);',
2065:'        select18(3);',
2070:'        select18(4);',
2082:'      select18(5);',
2091:'      select18(6);',
2097:'      select18(7);',
2100:'      if(track18 && !cand_out_cnt[pi[x]]) ++cur[8];',
2102:'      if(track18) { if(y==x) ++cur[9]; else if(!y || !cand_out_cnt[pi[y]]) ++cur[8]; }',
2104:'      if(track18) {if(z==y || z==x) ++cur[10]; else if(!((x<y && (z>y || z<x)) || (y<z && z<x))) ++cur[11];}',
2110:'''  if(track18 && getenv("FILE18")) {
    FILE* f18=fopen(getenv("FILE18"),"w");
    if(f18) {
      fprintf(f18,"%d %.7f %.7Lf %.7Lf\\n",N,dur,start18,best_pts);
      for(int t=0;t<3;++t) {
        for(auto v:cuts[t])fprintf(f18,"%llu ",v);
        fprintf(f18,"\\n");
        for(auto &arr:cnt[t]) {
          for(auto v:arr)fprintf(f18,"%llu ",v);
          fprintf(f18,"\\n");
        }
      }
      fclose(f18);
    }
  }'''
}
with (T/'solution_readable.cpp').open('w') as f:
 for i,line in enumerate(src.decode().splitlines(),1):
  print(line,file=f)
  if i in add: print(add[i],file=f)
