from pathlib import Path
d=Path(__file__).parent
src=(d.parent/'soft/solution_readable.cpp').read_text().splitlines(keepends=True)
def lines(a,b):
 return ''.join(src[a-1:b])
s=lines(1,514)+'static double probe_tau = 0;\n'+lines(515,520)+'  if(probe_tau>0)tau=probe_tau;\n'+lines(521,2772)
s+=lines(2773,2775)+'  for(int t=0;t<2;t++){\n'+lines(2777,2780)+lines(2782,2785)
s+='''  i64 mg=0;
  for(int u=0;u<N;u++){i32 mx=0;for(int v=0;v<N;v++)if(!forbid_adj[u][v])mx=max(mx,S_mat[u][v]);mg+=mx;}
  double al=g_alpha(mg);
  double cb=max(dag_pair_lb,has_best?best_cost:dag_pair_lb)*invB;
  double vtau=0;
'''
s+=lines(2788,2795)+lines(2799,2800)+'''  for(int test=0;test<5;test++) {
    // 0=V, 1=no DAG blend, 2=DAG blend, 3=DAG blend (held tau), 4=V (blend tau)
    static double utau=0;
    double start=elapsed_sec();
    if(test==4){for(int u=0;u<N;u++)for(int v=0;v<N;v++)meet_cost[u][v]=raw[u][v];}
    if(test>0 && test<4) {
      double theta=max(1.e-8,w_spread*.3);
'''+lines(2805,2823)+'''          z[u][k]=f[u][k]+extra;
'''+lines(2825,2836)+'''        meet_cost[u][v]=.5f*(prices[u][v]+raw[u][v]);
'''+lines(2838,2845)+'''    if(!test)vtau=tau;
    if(test==2)utau=tau;
    probe_tau=test==3?vtau:test==4?utau:0;
'''+lines(2846,2850)+'''    for(int t=1;t<2;t++){
'''+lines(2852,2874)
(d/'solution_readable.cpp').write_text(s)
