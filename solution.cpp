#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>
#ifndef TIME_LIMIT_SEC
#define TIME_LIMIT_SEC 4.35
#endif
#if defined(__GNUC__) && !defined(__clang__)
#define bU __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bU __attribute__((noinline))
#else
#define bU
#endif
#define A if
#define C int
#define H double
#define T return
#define h false
#define W bool
#define m true
#define g min
#define aA for
#define j max
#define w const
#define t auto
#define bm else
#define bM void
#define z push_back
#define ap static
#define aK break
#define ex continue
#define dV inline
#define pt data
#define nR clear
#define iP long
#define bs vector
#define dX second
#define b3 emplace_back
#define pw size
#define bO while
#define bW swap
#define gh sizeof
#define nT begin
#define pv empty
#define cZ first
#define f2 reserve
#define px move
#define dg memset
#define dJ clamp
#define dI struct
#define eP fabs
#define eC sort
#define f5 int16_t
#define fj fill
#define gQ __builtin_popcountll
#define gJ resize
#define gK reverse
#define hv memcpy
#define ig nth_element
#define iX uint8_t
#define kB __builtin_ctz
#define kC __builtin_ctzll
#define kP constexpr
#define d(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define aB(i,v) for(int i:v)
#define dv(i,n) for(int i=1;i<=(n);++i)
#define bq(i,a,b) for(int i=(a);i<(b);++i)
#define cy(v) v.begin(),v.end()
#define eX(i,a,b) for(int i=(a);i>=(b);--i)
#define aj bK,cT,bL
#define bH &&b1()<l
#define dm &&b1()
#define ek Z,a1,bn
#define cN C F,C N
#define aT Y,k,E
#define ak }bU bM
#define q )T h;
#define eF T h;
#define as d(B,J)
#define el b=dF(P.ew);
#define ad ao[D]
#define co aA(C B=0;B
#define al P.dt
#define at ax[D]
#define a8 [p+2]
#define bI d(D,J)
#define bj X[G]
#define iD P.X[G
#define bC .pt()
#define aU .nR();
#define aH a5[D]
#define b8 aN.pu(
#define fP ;Z;Z&=Z-1)
#define aL aC[D]
#define bi }bU W
#define cn std::px
#define ei aA(C f=0;f<
#define fu d(c,hT)aA(aO
#define aM {C D=
#define bG aN.nS
#define gV P.ew,P.dW,al
#define kr w C*X=P.X,*bN=P.bN;W fZ=h
#define ab X[F]
#define bY }bm A(
#define d7 dv(G,J)
#define eE A(al<=a7
#define hC S bK,S cT,S bL
#define ag [p+1]
#define d8 ;}dV bM
#define bR ;}dV
#define d9 X[F-1]
#define gW S Y,S k,S E
#define ej aR(G,F,N)
#define bS .c[c]
#define bt [&](C
#define ks E,ek);S aj;jW(P,ek,aj)
#define n ;}A(
#define aI }}A(
#define bB .pw()
#define kp H l,dz&aN,W dG){W fZ=h
#define dO X[N+1]
#define ft bs<gi>&aE
#define eh {C M=bN
#define b6 X[N]
#define b7 iQ&P
#define kq bV,b2))T m;A(b2
#define dl b8 1,J
#define n9 S aT;W a2;df(aX,aT,a2);A(!a2
#define cQ bN[c]
#define au ap C
#define eq F,N,aj)
#define er eO.py()
#define nE D]bS;Q;Q&=Q-1){C O=gk(c,Q)
#define ky aA(C F=1;F<J bH;++F)
#define nF (fM&&bG(100)<72&&(cv[D]||c1
#define hD *(J+2))
#define dS B].dX
#define nG aR(D,0,J)aR(O,0,J)
#define kz ad*ax[O]-ao[O]*at
#define ae [B]]
#define ah T m;
#define bk iP H
#define nH {A(E<1||E>J||(E>=F&&E<=N)
#define dq .dw(D);
#define dr d(B,G)
#define cp fZ=m
#define iF aB(O,e0[D])
#define dT E<=a7
#define gX lF(aE,a9
#define gY ,Y,k);ez
#define hE C ek;q5(F,
#define cq P.bj
#define fy cI.nT()
#define fS =nullptr
#define nB S&Y,S&k,S&G){w C*X=K.X
#define cO ,hT)
#define dp q0(P);
#define dP N-F+1
#define eo dF(fa)
#define dQ H b,H
#define kt a9[0]=a9[J+1]=J
#define dR f0(dH
#define nC aB(O,(cd?cH[D]:bv[D]))
#define cF .pv()
#define c2 B+1]
#define bJ :0.0
#define fR .z(D);
#define nD ((!bG(2)&&cv[D])||!c1
#define ku S&ch,S&jX,S&c8
#define kv ;A(nU(P,aj,b)&&
#define iE sqrt(s*r)
#define ba ;aA(C
#define cP G-1]
#define fx |=1ULL<<
#define ep F][N]
#define eH =-1e30
#define kw aB(c,cH[X[G]])
#define kx qA(P,F,N,fb,b
#define aV [B])
#define dA a[1]
#define eG B][E]
#define fv b1()>=l
#define nA X[E+1],X[E],X[E+1]
#define fw end())
#define bD [&](
#define bZ aK;}
#define dn .pz();
#define fQ .du(D)
#define em B][V]
#define en ;using
#define nJ dg(fb+F,0,gh(char)*
#define nK =-c;g3=j(g3,eP(c))
#define nL ;bO(E>='0'&&E<='9'){
#define eJ iR[G]
#define cr K.bl
#define dB ;W a2
#define es D][O]
#define cs }}bm
#define iJ P.q2(ek)
#define v ;A(!
#define c3 [V]]
#define nM cU[D].f3(cD[O]cO)
#define jP X+F,X+N+1
#define dC bH;++
#define dD F,N)
#define eK ;A(aP
#define jQ aR(B,0,J)
#define l4 K.Y,K.k,K.E
#define l5 .g2(cD[D]cO;
#define ct ;A(E
#define cR ;}bm
#define eL a[0]
#define eM K.cS
#define l6 cD[D].du(O)
#define dU P.ew
#define cu {C F
#define gc E=hU()
#define l0 aA(C V=0;V<g(
#define l1 P.lG(ek,aj);
#define y ){A(
#define bE 0.0,
#define iH B]=0.5*(
#define iI .du(c)&&
#define fT gh(C)
#define fz ao[O]
#define pa (cV>s&&cV<r)?cV:((s>0.0&&r<1e8)
#define nI aN.jV()*j(1e-4,hZ*
#define jM ].f3(dN cO
#define jN D].z(O)
#define bT w C*
#define bd C M=
#define g0 aA(w t&
#define jO aR(G,s,r)
#define l2 aB(c,cH[D])
#define hG ,W aG,H
#define l3 ,0,gh(aq)hD
#define eI a[2]
#define pb (eM[E]-eM[N]);ez(d9,dO,d9,ab gY
#define pc ;H an;S de;C c9;A(qB(M,an,de,c9)
#define pd j(0LL,a4(D,x)-aw[D])+j(0LL,a4
#define pe eL>dA){bW(eL,dA);bW(av[0],av[1
#define gd eQ*0.5
#define pZ aB(O,(cd?cH[b9]:bv[b9]))--bK[O
#define iG d(B,aJ)
#define hF -2.0e-6*
#define bb g(J,
#define bc P.X[
#define cG 1.0,
#define ds G+1]
#define gZ d(O,J)
#define ga f2(J)
#define gb hX[D]
#define ge ax[O]
#define hS aT,a2)
#define gf hW(cw,
#define iM d(c,hT)
#define jT Y=0,k=0
#define nO bS fP jU(gk(c,Z))
#define pn C hY=-1,jZ=-1,ja=-1;S cB=0,dh
#define nP ;A(O>an){an=O;
#define eN cN,C E
#define dE lE bC
#define po *expl(-(bk)E/(bk)a7)*expl(-2.0e-6L*(bk
#define iN }T fZ;bi
#define pp f bC+f bB,iS);aB(D,f)gu[D]=cK++
#define lC ;as aM gj[B];
#define lD a9[a++]=cq;
#define bu ,H l
#define eu [F-1]
#define iO b1()<l)
#define ev C x=
#define gg (f1+Y
#define pq aU bI cu=i?c:D,N=i?D:c v ee[ep
#define pr nG A(a2(D,O)){H c=i5(D,O,g3)
#define nQ aS(cq,iD+1],b)
#define ps aA(C k=K.be;k>=0;k=di[k].aQ)
#define c4 bH){
#define fY .nT()
#define fV aC[O]
#define fW M+1)
#define hL l-b1()
#define a0 )ex;
#define b0 );}}
#define et ;++f)
#define pg ,kq&&ac>a6*1.15&&al<bX(0.995)&&
#define ph {dy[cA[dS]=P;qC[E++]=cA[dS;
#define jR q8,q7,q6
#define pi aR(G,N+1,E)A(G-i6<aC[bj]q
#define pj &&!aD;++E)aD=hV(F+1,M-1,E)
#define iK 1;b9=m
#define iL (w iQ&K
#define nN aB(O,cH[D])A(
#define lB aR(M,K,k)
#define fX a5[O]
#define hM [p];ap
#define hN g1[f].
#define jS aG&&q9()
#define pk eh[dx[Z]ae;W aD=h;A(M>F+1)
#define pl (gt>0&&fL>0)?iT[bG(fL)]:dl
#define pm ;A(a>=M&&a<F)aD=hV(M,a,F)
#define hO ax[F]
#define hP cJ[B].
#define hQ (C D,C
#define hR q4(aE,
#define hH af.ey(
#define fU ;}aI
#define l7 A(hV(s,r,
#define l8 iQ P;P.ey(
#define hI q1[G]
#define pf ,X,aT,l))aK;A(dT){fD(X);
#define l9 ,aN,dG))cp
#define hJ bG(2)
#define lA )){cp;el}
#define hK q3[E]
namespace rS{using namespace std en S=iP iP en aO=unsigned iP iP en kf=uint32_t en kZ=int32_t en ls=chrono::steady_clock en aF=bs<C>en cL=bs<H>en cW=bs<pair<C,C>>en ef=bs<pair<H,C>>en cx=bs<bs<C>>;kP C p=500,qv=8,lt=64 en gv=array<C,p+2>;template<class fE>dV C o(w fE&O){
T(C)O bB d8 ec(ef&O,C G,W K=h){C aQ=o(O);A(G<aQ)ig(O fY,O fY+G,O.fw;A(K)eC(O fY,O fY+g(G,aQ));}ls::time_point o8;kP H dH=(H)TIME_LIMIT_SEC;dV H b1(){T chrono::duration<H>(ls::now()-o8).count()bR H f0(H E,H i){T g(E,b1()+i);}dI qs{ap kP size_t oB=1<<20;char N[oB];
size_t B=0,aQ=0;dV char hU(y B>=aQ){aQ=fread(N,1,oB,stdin);B=0 v aQ)T 0;}T N[B++]bR S py(){char gc;bO(E&&E<=' ')gc;S O=0 nL O=O*10+(E-'0');gc;}T O bR kZ mq(){char gc;bO(E&&E<=' ')gc;kZ O=0,a4=0;C i=0 nL O=O*10+(E-'0');gc n E=='.'){gc nL A(i<3){a4=a4*10+(E-'0');
++i;}gc;}}bO(i<3){a4*=10;++i;}T O*1000+a4;}};dI dz{aO K[4];explicit dz(aO rQ=0x9e3779b97f4a7c15ULL){t fA=[](aO&Z){aO bn=(Z+=0x9e3779b97f4a7c15ULL);bn=(bn^(bn>>30))*0xbf58476d1ce4e5b9ULL;bn=(bn^(bn>>27))*0x94d049bb133111ebULL;T bn^(bn>>31);};d(B,4)K[B]=fA(rQ);
}ap dV aO op(aO Z,C G){T(Z<<G)|(Z>>(64-G))bR aO hg(){w aO e=op(K[1]*5,7)*9,f=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=f;K[3]=op(K[3],45);T e bR C nS(C aQ){T(C)(((kf)hg()*(aO)aQ)>>32)bR C pu(C s,C r){T s+nS(r-s+1)bR H jV(){
T(hg()>>11)*(1.0/9007199254740992.0)bR H rL(){H D=jV();T log(D<1e-18?1e-18:D)bR C oW(C dc){aO Z=hg();kf e=(kf)(((Z>>32)*100)>>32);T(C)(((Z&0xFFFFFFFFULL)*(kf)g(e<25?3:(e<60?12:(e<85?30:dc)),dc))>>32 b0;dI aq{aO c[qv];dV bM pz(){dg(c,0,gh(c))d8 dw(C B){c[B>>6]fx(B&63)d8 gp(C B){
c[B>>6]&=~(1ULL<<(B&63))bR W du(C B)w{T(c[B>>6]>>(B&63))&1ULL d8 g2(w aq&be,C dj){d(B,dj)c[B]|=be.c[B]bR W f3(w aq&be,C dj)w{d(B,dj)A(c[B]&be.c aV ah eF}dV W pL(w aq&be,C dj)w{aO F=0;d(B,dj)F|=c[B]&~be.c[B];T F==0 bR C rz(C dj)w{C E=0;d(B,dj)E+=gQ(c aV;T E;
}};C J,j3,hT;S i7,a7,lr,kd,j2,ix=0,eV=0,f1=0,lv=0;H a6=bE f8=0.0;dV H kQ(){T(1.0+f8)*a6;}kZ oA ag,bf ag ag;f5 bw ag ag;S ao ag,ax ag,i8 ag,lM[p];C mC[p],mD[p],aC[p],a5[p];cW mE;aq cD[p],cU[p];W ee[p][p],dL[p],k0 a8;aF cH[p],bv[p],ed,iT;cW n4;C bh[p],hX[p],gu[p],g8[p],gj[p];
H jy[p];W cl=h;S jc ag,jd ag;float h3[p][p];aO ko[p],n8[p];H eD=bE kn=bE hZ=0.0;W ck=h,mf=h,aW=h,fo=h,kY=h,dd=h,am=h,i3=h;C eg=0,eY=0,gt=0;C c1[p],cv[p];C dx[p][lt],e4[p][lt];W aP=h;gv lE;S fa=-1,lb=0,e1=numeric_limits<S>::j();bk cX=-1.0L;H nj eH;C kM=0,kL=0,kK=0;
bU bk e6(gW y lv==0)T 100.0L po)k);A gg<=0)T 0.0L;T 100.0L*((bk)gg)/(bk)lv)po)k)bR H ho(gW){S oc=f1+Y;T(oc>0?log((H)oc):-30.0)-a6*E hF k;bi j7(S lO,S nV,S eS,S gy,S o2,S li){bk eZ=e6(lO,nV,eS),fq=e6(gy,o2,li);A(eZ>fq+1e-18L)ah A(eZ+1e-18L<fq q A(lO!=gy)T lO>gy;
A(eS!=li)T eS<li;T nV<o2;bi ld(gW){T dT&&(!aP||j7(aT,fa,lb,e1))bR S bX(H a4){T(S)((bk)a7*(bk)a4)bR W q9(){T kn>1e-12||hZ>1e-9 bR H dF(S Y){T 1.0/j(cG(H)gg))bR H aS hQ O,H gR){T gR*bf[es hF bw[es bR W oC(gW,S cB,S dh,S aY,W aG){
T aG?(E<aY):(dT&&(aY>a7||j7(aT,cB,dh,aY)))d8 cY(C*i,bT K){i[0]=i[J+1]=J;hv(i+1,K+1,fT*J)d8 q5(eN,C&Z,C&a1,C&bn){Z=E>N?F:E;a1=E>N?N:F-1;bn=E>N?E:N bR C gk(C c,aO Q){T(c<<6)|kC(Q)d8 kU(bT X,ku){S Z=i7,E=0,jT;d7 cu=bj;E+=hO*Z+i8[F]*ao[F];Z+=ao[F];A(G<J){Y+=bf[F][X[ds];
k+=bw[F][X[ds];}}ch=Y;jX=k;c8=E;bi df(bT X,ku,W&ii){au oK[p],cb[p],P=0;++P;ii=m;d7 cu=bj;A(F<0||F>=J||oK[F]==P){ii=h;eF}oK[F]=P;cb[F]=G;A(G<mC[F]||G>mD[F])ii=h;}aA(t[D,O]:mE)A(cb[D]>=cb[O])ii=h;kU(X,ch,jX,c8);T ii&&c8<=a7;ak pO(bT X,gW y!ld(aT))T;S jR dB v df(X,jR,a2)||!ld(jR))T;
aP=m;cY(dE,X);fa=q8;lb=q7;e1=q6;cX=e6(jR);nj=ho(jR)d8 ke(bT X,gW y E>a7)T v aP||cX<=0.0L||ho(aT)>=nj-1e-6)pO(X,aT);bi fD(bT X){S aT dB v df(X,hS q W oz=ld(aT);A(oz)pO(X,aT);T oz bR W iS(cN){S x=ao[F]*ax[N],e=ao[N]*hO;A(x!=e)T x<e;T hO!=ax[N]?hO>ax[N]:F<N;
ak lg(w cx&e0,W&a2){a2=m;aF me(J,0);bI iF++me[O];ed aU aF a;a.ga;bI A(!me[D])a fR d(aD,o(a))aM a[aD];ed fR iF A(!--me[O])a.z(O)n o(ed)!=J){a2=h;T;}bI{cD[D]dn cU[D]dn}aB(D,ed)iF{cD[O]dq cD[O]l5}eX(B,J-1,0)aM ed[B];iF{cU[D].dw(O);cU[D].g2(cU[O]cO;}}ak rH(){
bI{cH[D]aU bv[D]aU dL[D]=(aL==aH);}dg(k0,0,gh(W)hD;ck=h;gt=0;bI{A(dL[D]){++gt;A(aL>=1&&aL<=J)k0[aL]=m;}fu Q=cU[nE v nM{cH[jN;bv[O]fR ck=m;}}}kY=(gt>0);dd=(gt>=j(8,J/20));iT aU n4 aU aA(C G=1;G<=J;y k0[G]){++G;ex;}C K=G;bO(G<=J&&!k0[G]){iT.z(G);++G;}n4 .b3(K,G-1);
}bI gZ ee[es=(D==O||l6||aL+1>fX||aH+1<fV||(cU[D].du(O)&&nM);dg(g8,0,fT*J);aB(D,ed)nN g8[O]<g8[D]+1)g8[O]=g8[D]+1;ak lk(){eV=ix;bI{S lI=0;fu Q=cU[nE;A(hX[O]<gb)lI+=kz;}lM[D]=lI;eV+=lI;}ak oY(W qe bu){cx e0(J);bI e0[D]=cH[D]ba h1=0;h1<16&&(h1==0||iO;++h1){W a2=m;
lg(e0,a2)v a2)aK;W b9=h;aB(D,ed)iF A(fV<aL+1){fV=aL+iK;}eX(B,J-1,0)aM ed[B];iF A(aH>fX-1){aH=fX-iK;}}au q1 a8;d(i,2)gZ{ev J+1,e=0;w aq&K=i?cU[O]:cD[O];bT M=i?a5:aC;fu Q=K bS;Q;Q&=Q-1){C G=M[gk(c,Q)];++hI;x=g(x,G);e=j(e,G)n e>=x y!i){C E=0;aR(G,x,e)A(hI){E=j(E,G-1)+hI;
hI=0 n fV<E+1){fV=E+iK;cs{C E=J+1;eX(G,e,x)A(hI){E=g(E,G+1)-hI;hI=0 n fX>E-1){fX=E-iK;}}}}au c0 a8 a8;dv(F,J+1)dg(c0[F],0,fT hD;as++c0[aC ae[a5 ae;eX(F,J,1)dv(N,J)c0[ep+=c0[F+1][N]+c0[F][N-1]-c0[F+1][N-1];dv(F,J)aR(N,F,J){
C E=c0[ep ct==dP&&E<J&&(c0[1][N]-c0[1]eu>E||c0[F][J]-c0[N+1][J]>E))d(V,J)A(aC[V]<F||a5[V]>N y aC[V]>=F&&aC[V]<=N){aC[V]=N+iK n a5[V]>=F&&a5[V]<=N){a5[V]=F-iK;}}}W da=h;bI gZ A(D!=O&&aH<=fV&&!cD[O]fQ){e0[jN;cD[O]dq cD[O]l5 da=m n!da){S p3=lr;
bI bq(O,D+1,J)p3+=cD[O]fQ?ad*ge:(l6?fz*at:g(ad*ge,fz*at));S dk=a7-p3;A(dk>=0){bI bq(O,D+1,J)A(!cD[O]fQ&&!l6){S i=kz;A(i>dk){e0[O]fR da=m;bY-i>dk){e0[jN;da=m;aI!da&&(qe||dk<=a7/200)&&dk<a7/5+1){aA(C D=0;D<J dC D){aq ci=cD[D];ci dq gZ A(D!=O&&!cD[O]fQ&&!l6){
aq o3=cU[O];o3 .dw(O);S k=0;W bx=h;co<hT&&!bx;++B)aA(aO Q=ci.c[B];Q&&!bx;Q&=Q-1)cu=gk(B,Q);d(V,hT)aA(aO Z=o3 .c[V]&~cU[F].c[V]&~cD[F].c[V]fP{C N=gk(V,Z);S i=ao[F]*ax[N]-ao[N]*hO;A(i>0&&(k+=i)>dk){bx=m;bZ aI bx){e0[O]fR da=m;}}}}aI da){b9=m;lg(e0,a2)v a2)aK;
bI e0[D]aU bI fu Q=cU[nE v nM e0[jN;aI!b9)bZ W a2=m;lg(e0,a2);rH();ak qW(){au be[p],e[p];as{be[B]=aW?bh[B]:gj[B];e[be ae=B;}jc[0]=jd[0]=0;as aM be[B];jc[c2=jc[B]+ad;jd[c2=jd[B]+at;}t a4=bt D,C G)->S{T at*jc[G]+ad*(j2-jd[G]);};ap S aw[p];bI aw[D]=a4(D,dJ(e[D],aL-1,aH-1));
bI{h3[D][D]=0.0f;gZ A(D!=O)cu=j(aL,fV-1)-1,N=g(aH,fX-1)-1;S bx;A(aW){S Z=ad+fz,a1=at+ge;ev 0,aD=J;bO(x<aD){C Q=(x+aD)>>1;A(Z*ax[be[Q]]<=a1*ao[be[Q]])aD=Q;bm x=Q+1;}bx=pd(O,x)-aw[O])cR{C hh[5]={e[D],e[O],(e[D]+e[O])>>1,F,N};bx=1LL<<62;aB(x,hh){x=F<=N?dJ(x,j(0,F),bb N)):dJ(x,0,J);
bx=g(bx,pd(O,x)-aw[O])b0 h3[es=(float)((bx+j(0LL,kz)/2)*a6 b0}dI o4{dI dW{C fN,ir;S db;};bs<bs<dW>>Y;aF f6,h1,a;explicit o4(C aQ):Y(aQ),f6(aQ),h1(aQ){a.f2(aQ);}bM ly hQ O,S E){Y[D].z({O,o(Y[O]),E});Y[O].z({D,o(Y[D])-1,0});bi qO(C K,C f){fj(cy(f6),-1);a aU f6[K]=0;
a.z(K);d(aD,o(a))aM a[aD];aA(t&k:Y[D])A(k.db>0&&f6[k.fN]<0){f6[k.fN]=f6[D]+1;a.z(k.fN b0 T f6[f]>=0;}bU S nw hQ f,S a4 y D==f||!a4)T a4 ba&B=h1[D];B<o(Y[D]);++B){t&k=Y[D][B];A(k.db>0&&f6[k.fN]==f6[D]+1)A(S M=nw(k.fN,f,g(a4,k.db))){k.db-=M;Y[k.fN][k.ir].db+=M;
T M;}}T 0;}bU S qm(C K,C f){S a4=0;bO(qO(K,f)){fj(cy(h1),0);bO(S M=nw(K,f,1LL<<60))a4+=M;}T a4;}};bU bM mZ(w aF&b4,aF&gD,C&cK bu){C G=o(b4)v G)T;A(G==1||b1()>l){t f=b4;eC(f bC,pp;T;}S jq=0,oa=0;dr{gD[b4 ae=B;jq+=ao[b4 ae;oa+=ax[b4 ae;}aF gC,mP;{o4 i(G+2);
C gP=G,fE=G+1;S bQ=0;dr aM b4[B];S F=at*jq-ad*oa;A(F>0){i.ly(gP,B,F);bQ+=F;bY F<0)i.ly(B,fE,-F);nN gD[O]>=0)i.ly(gD[O],B,10000000000000000LL);}S ie=i.qm(gP,fE);A(bQ-ie>0)dr(i.f6[B]>=0?gC:mP).z(b4 aV;}aB(D,b4)gD[D]=-1;A(gC cF||mP cF){t f=b4;eC(f bC,pp;T;}mZ(gC,gD,cK,l);
mZ(mP,gD,cK,l);ak nt(H l){C cK=0;aF gD(J,-1),fc(J);iota(cy(fc),0);mZ(fc,gD,cK,l);bi qg(C rZ,W cd,w aq&pP,bT qb){au lo[p],fH[p];C gw=0;as A(!pP.du(B)){lo[B]=qb[B]v lo aV fH[gw++]=B;}aA(C G=rZ;cd?(G<=J):(G>=1);G+=cd?1:-1){C de=-1,an=cd?(J+1):0;d(B,gw)aM fH[B];
A(cd?(aL<=G&&aH<an):(aH>=G&&aL>an)){an=cd?aH:aL;de=B;aI de<0||(cd?(an<G):(an>G))q C D=fH[de];fH[de]=fH[--gw];nC A(!pP.du(O)&&!--lo[O])fH[gw++]=O;}ah}using qo=H(*)(C,C,C,bM*);bU W j8(C*X,W cd,qo qE,bM*hi,C gF=48 bu=1e9){aq bA;bA dn au bK[p];bI bK[D]=(C)(cd?bv[D]bB:cH[D]bB);
X[0]=X[J+1]=J;ef bg;bg.ga;W jb=aW||fo;d(K,J){C G=cd?(K+1):(J-K),cj=-1,rK=cd?X[cP:X[ds;bg aU bI A(!bA fQ&&!bK[D]&&(cd?aL<=G:aH>=G)){bg.b3(-qE(D,rK,G,hi),D);A(cj<0||(cd?(aH<a5[cj]||(aH==a5[cj]&&iS(D,cj))):(aL>aC[cj]||(aL==aC[cj]&&iS(cj,D)))))cj=D n cj<0 q C b9=-1;
A(gF>0&&o(bg)>1 y jb){b9=min_element(cy(bg))->dX;bA.dw(b9);pZ]cR{eC(cy(bg));C ns=0;aA(t[iz,D]:bg){(bM)iz;A(D==cj){b9=D;aK n(ns&3)==0 dm>l){gF=0;aK n ns++>=gF)aK;bA dq nC--bK[O];A(qg(G+(cd?1:-1),cd,bA,bK)){b9=D;bZ nC++bK[O];bA.gp(D)fU b9<0||(b9==cj&&!jb)){
b9=cj;bA.dw(b9);pZ];}bj=b9;}ah bi jJ(C cK,C ai,w cL&da,aF&k1 bu=1e9,cL*c5 fS,cL*d2 fS y cK<=0||ai<cK q H f7=1e30,bP eH;aA(H Z:da)A(Z<1e16){f7=g(f7,Z);bP=j(bP,Z)n f7>bP q H b5=j(1e-12,bP-f7);kP S lu=10000000000LL,qp=100000000000000LL,o9=1LL<<60;
bs<S>F(cK*ai),D(cK+1,0),O(ai+1,0),c7(ai+1);d(B,o(da))F[B]=(da[B]>=1e16)?qp:(S)llround((da[B]-f7)/b5*lu);aF M(ai+1,0),pS(ai+1,0);bs<char>bA(ai+1);dv(B,cK){A((B&31)==0 dm>l q M[0]=B;C fl=0;fj(cy(c7),o9);fj(cy(bA),0);do{bA[fl]=1;C oy=M[fl],hu=0;S jD=o9,r4=D[oy];
w S*hb=&F[(oy-1)*ai];dv(V,ai)A(!bA[V]){S E=hb[V-1]-r4-O[V]ct<c7[V]){c7[V]=E;pS[V]=fl n c7[V]<jD){jD=c7[V];hu=V;aI!hu q aR(V,0,ai){A(bA[V]){D[M c3+=jD;O[V]-=jD cR c7[V]-=jD;}fl=hu;}bO(M[fl]);do{C hu=pS[fl];M[fl]=M[hu];fl=hu;}bO(fl);}k1 .assign(cK,-1);
dv(V,ai)A(M[V]>=1&&M[V]<=cK)k1[M[V]-1]=V-1;d(B,cK)A(k1[B]<0||da[B*ai+k1 ae>=1e16 q A(c5){c5->gJ(cK);d(B,cK)(*c5)[B]=f7+(H)D[c2/lu*b5 n d2){d2->gJ(ai);d(V,ai)(*d2)[V]=(H)O[V+1]/lu*b5;}ah ak i4(H b){H e5=j(eV,aP?e1:eV)*a6;
H eT=(e5>0.65)?g(3.5,0.85*sqrt(1.0+j(f8,e5>0.85?6.0 bJ))):((e5>0.10)?0.35:0.02);C rX=g(J-1,40),p1=g(J-1,24);ef cA;cA.ga;cL cI;cI.ga;au dy[p],P=0;H a3=0;C g4=0;d(i,2)bI{++P;C E=0;cA aU cI aU gZ cu=i?O:D,N=i?D:O;A(F==N||ee[ep a0 H c=aS(F,N,b)-eT*h3[ep;
cA.b3(-c,O)v i)cI.z(c)n!i&&!cI cF){C Q=o(cI)/2;ig(fy,fy+Q,cI.fw;a3+=*max_element(fy+Q,cI.fw-cI[Q];++g4;}C*qC=i?e4[D]:dx[D];C h8=g(rX,o(cA));A(h8>0){ec(cA,h8,m);d(B,h8)ph aI p1>0&&o(cA)>h8&&eT>0.01){aA(t&p2:cA){C O=p2 .dX;p2 .cZ=-aS(i?O:D,i?D:O,b);}C ic=g(o(cA),h8+p1);
ec(cA,ic,m);co<ic&&E<lt;++B)A(dy[cA[dS]!=P)ph}}(i?cv[D]:c1[D])=E n g4>0)hZ=a3/g4;}dI iQ{C X a8,bN ag;S bl a8,cS a8,ik a8,ij a8,hz a8,hy a8;S ew=0,dW=0,dt=0;W k6=h;bU bM ey(bT F){cY(X,F);mN();ak mN(){bl[0]=cS[0]=ik[0]=ij[0]=hz[0]=hz[1]=hy[0]=hy[1]=0;kU(X,ew,dW,dt);
oi(1);ak oi(C s){aR(G,j(1,s),J)cu=bj;bN[F]=G;S mA=ao[F],jv=hO;ik[G]=ik[cP+mA*cS[cP;ij[G]=ij[cP+mA*jv;bl[G]=bl[cP+mA;cS[G]=cS[cP+jv;A(G>1){bd X[cP;hz[G]=hz[cP+bf[F][M]-bf[M][F];hy[G]=hy[cP+bw[F][M]-bw[M][F];}}k6=h d8 kT(y k6)oi(1);ak rG(C s,C r){aA(C G=j(1,s),k=bb r);
G<=k;++G)cu=bj;bN[F]=G;bl[G]=bl[cP+ao[F];cS[G]=cS[cP+hO;}k6=m d8 k7(cN,S&bK,S&cT,S&bL)w{A(!k6){bK=hz[N]-hz[F];cT=hy[N]-hy[F];bL=2*(ik[N]-ik eu)+(ij[N]-ij eu)-(cS eu+cS[N])*(bl[N]-bl eu);T;}bK=cT=0;S c8=0,ai=0,oo=0,on=0;ej aM bj,O=X[F+N-G];c8+=oo*at;oo+=ad;
ai+=on*ge;on+=fz;A(G<N){C c=X[ds;bK+=bf[c][D]-bf[D][c];cT+=bw[c][D]-bw[D][c];}}bL=ai-c8 bR W lj(cN)w aM ab,O=b6;A(N<aL||N>aH||F<fV||F>fX q l2 A(cQ<=N q aB(c,bv[O])A(cQ>=F q ah bi q2(eN)w{A(aW)ah C i6=dP,p7=E-N;ej A(G+p7>a5[bj]q pi A(i6<=p7){ej kw{C io=cQ;
A(io>N&&io<=E q cs{aR(G,N+1,E)aB(c,bv[X[G]]){C io=cQ;A(io>=F&&io<=N q}}ah bi kJ(cN)w{A(aW)ah ej{C dM=F+N-G;A(dM<aC[bj]||dM>a5[bj]q}ej kw A(cQ<=N q ah bi qV(eN)w{C i6=dP,pG=E>N?E-i6+1:E;d(f,i6)aM X[N-f];A(pG+f<aL||pG+f>aH q}A(E>N){pi ej kw A(cQ<=E q}bm{bq(G,E,F)A(G+i6>a5[bj]q ej{
kw A(cQ<=N q aB(c,bv[X[G]])A(cQ>=E&&cQ<F q}}T m d8 g6(hC,C s,C r){ew+=bK;dW+=cT;dt+=bL;rG(s,r);ak lV(cN,hC){bW(ab,b6);g6(aj,dD;ak lG(eN,hC){rotate(jP,X+E+1);g6(aj,F,E);ak oH(cN,hC){gK(jP);g6(aj,dD;ak qN(eN,hC){gK(jP)ct>N)rotate(jP,X+E+1);bm rotate(X+E,jP);
g6(aj,g(F,E),j(N,E)b0;dV bM ez(eN,C i,S&Y,S&k){Y+=bf[ep-bf[E][i];k+=bw[ep-bw[E][i]d8 lH iL,cN,S&Y,S&k,S&E){bT X=K.X;C D=ab,O=b6;E=(fz-ad)*(eM[N-1]-eM[F])+(at-ge)*(cr[N-1]-cr[F])+fz*at-ad*ge;Y=k=0;ez(d9,O,d9,D gY(D,dO,O,dO,Y,k);A(F+1==N)ez(O,D,D,O,Y,k);bm{
ez(O,X[F+1],D,X[F+1]gY(X[N-1],D,X[N-1],O,Y,k b0 dV bM jW iL,eN,nB;Y=k=0;G=(cr[E]-cr[N])*(eM[N]-eM eu)-(cr[N]-cr eu)*pb(X[E],ab,b6,dO gY(b6,nA,Y,k)d8 nY iL,cN,nB;K.k7(F,N,Y,k,G);ez(d9,b6,d9,ab gY(ab,dO,b6,dO,Y,k)d8 ql iL,eN,nB;K.k7(F,N,Y,k,G);S Z=cr[N]-cr eu,a1=eM[N]-eM eu ct>N){
G+=(cr[E]-cr[N])*a1-Z*pb(X[E],b6,b6,dO gY(ab,nA,Y,k)cR{G+=Z*(eM eu-eM[E-1])-(cr eu-cr[E-1])*a1;ez(X[E-1],b6,X[E-1],X[E]gY(ab,X[E],d9,ab gY(d9,dO,b6,dO,Y,k b0 dV bM q0 iL y K.dt<=a7)ke(K.X,K.ew,K.dW,K.dt)bR W nU iL,gW,H gR){
T K.dt+dT&&(f1+K.ew<=0||gR*Y hF k-a6*E>1e-13)&&j7(K.ew+Y,K.dW+k,K.dt+E,K.ew,K.dW,K.dt);}ap H mT ag ag,lT ag,lS ag;ap float nz ag ag;ap W lR=h,oG=h;bU bM qQ(dQ fd,H g3=bE C j4=0 bu=1e9,W ff=h){ap H h7 ag,eS ag,gI ag,e3 ag,k8 ag,kR ag;jQ h7[B]=eS[B]=gI[B]=e3[B]=-1e18;
t i5=bt D,C O,H Q){T(D==J||O==J)?0.0:(b*bf[es-fd*bw[es-Q*h3[es);};t a2=bt D,C O){T D==J?(O<J&&fV<=1):(O==J?(D<J&&aH>=J):!ee[es);};pr;h7[D]=j(h7[D],c);e3[O]=j(e3[O],c);}jQ{A(h7[B]<-1e17)h7[B]=0.0;A(e3[B]<-1e17)e3[B]=0.0;}pr;eS[O]=j(eS[O],c-h7[D]);gI[D]=j(gI[D],c-e3[O]);
}jQ{k8[iH h7[B]+(gI[B]<-1e17?0.0:gI aV);kR[iH(eS[B]<-1e17?0.0:eS aV+e3 aV n j4==1&&J>=6 c4 lR=h;C K=J+1;cL e7(K*K,1e18),p8(K*K,1e18),hk,hl,ll,lm;aF e;nG A(a2(D,O))e7[D*K+O]=p8[O*K+D]=-i5(D,O,g3);A(jJ(K,K,e7,e,l,&hk,&hl)&&jJ(K,K,p8,e,l,&ll,&lm)){W eB=m;d(B,K)A(j({
eP(hk aV,eP(hl aV,eP(ll aV,eP(lm aV})>1e6){eB=h;aK n eB){lR=m;oG=ff;jQ{lT[B]=-0.5*(hk[B]+lm aV;lS[B]=-0.5*(hl[B]+ll aV;}}aI j4>0&&lR){W f=(ff!=oG);jQ{k8[iH k8[B]+(f?lS[B]:lT aV);kR[iH kR[B]+(f?lT[B]:lS aV b0 nG{H c=i5(D,O,0.0)-k8[D]-kR[O];mT[es=c;nz[O][D]=(float)c;
}}ap aF hc[p],iv hM aq fr[p],gL hM float he[p],iy[p];S mY=0;bU W qR(dQ fd){C bg=0;cL cI;aF aa;cI.ga;aa.ga;d(c,J){fr[c]dn gL[c]dn hc[c]aU iv[c]aU he[c]=iy[c]=0.0f;}d(c,J){W b5=h;d(i,2){cI pq)cI.z(b*bf[ep-fd*bw[ep);}C aQ=o(cI);A(aQ<12 a0 bd aQ/2,a=(4*aQ)/5;
ig(fy,fy+a,cI.fw;H mK=cI[a],bP=*max_element(fy+a,cI.fw;ig(fy,fy+M,fy+a);H ob=cI[M],fC=bP-mK;A(fC<=1e-6||fC<=2.1*j(1e-9,mK-ob)a0 H qz=mK+0.15*fC;aa pq&&b*bf[ep-fd*bw[ep>=qz)aa.z(D)n!aa cF&&o(aa)<=g(16,aQ/5)){aq&Q=i?gL[c]:fr[c];aB(D,aa){Q dq(i?iv[D]:hc[D]).z(c);
}(i?iy[c]:he[c])=(float)(0.95*(bP-ob));b5=m;}}bg+=b5;}T bg>=j(8,J/4);ak nl(){S ip=0,bg=lr lC bg+=at*ip;ip+=ad;}mY=bg;au aZ[p],e2 hM H cC[p],bo[p];C cM=0 lC aZ[cM]=e2[cM]=B;cC[cM]=ad;bo[cM]=at;++cM;bO(cM>=2&&cC[cM-2]*bo[cM-1]>cC[cM-1]*bo[cM-2]){e2[cM-2]=e2[cM-1];
cC[cM-2]+=cC[cM-1];bo[cM-2]+=bo[cM-1];--cM;}}W nx=h;d(f,cM){H rE=bo[f]>0.0?cC[f]/bo[f]bJ;aR(B,aZ[f],e2[f])aM gj[B];jy[D]=bo[f]>0.0?rE*at:(H)ad;A(eP(jy[D]-ad)>1e-6*j(cG(H)ad))nx=m;}}cl=nx&&(bg>eV+j(1LL,a7/30));ak lK(){as{C rq=J+1-a5[B],cK=J+1-aC[B];aC[B]=rq;
a5[B]=cK;bW(cD[B],cU aV;bW(bv[B],cH aV;bW(ao[B],ax aV;}as bq(V,B+1,J){bW(bf[em,bf[V]aV;bW(bw[em,bw[V]aV;bW(ee[em,ee[V]aV;bW(h3[em,h3[V]aV;}gK(bh,bh+J);as hX[bh ae=B;lk();gK(gj,gj+J)v aW&&am)nl();}dI qu{C fB=0,P=0,dc=0;bs<aO>jI;aF jK,hr;dV C ox(aO G)w{
T(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(fB-1));}bM oF(C K){fB=K;jI.assign(fB,0);jK.assign(fB,0);hr.assign(fB,0);P=1;}bM ey(C db){C K=1;bO(K<db)K<<=1;oF(K);dc=0;}bM nR(){++P;dc=0;}bM qH(){t a2=cn(jI);t h5=cn(jK),jq=cn(hr);C ru=fB,rt=P;oF(fB<<1);d(B,ru)A(jq[B]==rt){
bd ox(a2 aV;bO(hr[M]==1)M=(fW&(fB-1);hr[M]=1;jI[M]=a2[B];jK[M]=h5[B];}}C qG(aO mh,C rr y dc*2+4>=fB)qH();bd ox(mh);bO(hr[M]==P y jI[M]==mh)T jK[M];M=(fW&(fB-1);}hr[M]=P;jI[M]=mh;jK[M]=rr;++dc;T-1;}};
bU W lN(dQ fd,H ac,C gO,W h0,C*mB,ku bu,W*kk fS,H g3=bE C j4=0,W ff=h,H*ng fS,bT kX fS,H r8=0.0 y kk)*kk=h;dI qq{W N;~qq(y N)lK(b0 nc{ff};A(ff)lK();cx iR(J+2),lY,gT;C mn=0;d7{as aM bh[B];A(aL<=G&&aH>=G)eJ fR}mn=j(mn,o(eJ));}W bF=(mn>64),bA=h0&&qR(b,fd);W gM=j4<0,hA=am&&!gM;
C cZ=-1;A(gM y!bA||!bF q bI A(!he[D]y cZ>=0||aL>1 q cZ=D;}}qQ(b,fd,g3,bA?0:j4,l,ff);H fC=b1();W d6=h0&&hA&&cl,fL=bF||bA||d6;W ki=h0&&hA&&a7>=eV&&(!d6||eV>=bX(0.90));S rj=(a7-eV)+(d6?a7/30:0);ap aq gF a8,lx a8,m9[p],la a8,lZ a8;ap W mp a8;au b5[p],dy[p],hw=0;
ap S m2[p],m3[p],oP[p],mV[p],k9 hM H mW hM aF fN ag;aq j5{},od{};A(fL){dg(gF l3;dg(lx l3;dg(mp,0,gh(W)hD;dg(la l3;bI{j5 dq mp[aH]=m;C e=gb;m2[e]=ad;m3[e]=at;oP[e]=lM[D];aR(G,a5[D],J)gF[G]dq aR(G,aC[D],a5[D]){lx[G]dq la[G].dw(e)fU bF){gT.gJ(J+2);bI{m9[D]dn aB(c,bv[D])m9[D].dw(c);
A(bv[D]cF)od dq}d7{gT[G]=eJ;eC(gT[G]fY,gT[G].end(),[](cN){T a5[F]<a5[N];});}ef cA;cA.ga;aR(D,0,J){cA aU fN[D]aU gZ A(D==J?fV<=1:(D!=O&&!ee[es))cA.b3(-mT[es,O);C f=g(32,o(cA));ec(cA,f,m);d(B,f)fN[D].z(cA[dS);aI d6){dg(lZ l3;A(bF)lY.gJ(J+2)lC b5[D]=B;mV[B]=ad;
k9[B]=at;mW[B]=jy[D];aR(G,aC[D],a5[D]){lZ[G].dw(B);A(bF)lY[G]fR}}}dI qr{aO Q,aD;H aw;C be,E,M;f5 F;};dI o7{H K;S O;f5 x;C aQ,M;};aq pY{};bs<qr>g5={{0ULL,0ULL,bE 0,1,-1,(f5)-1}},cJ;bs<aq>hj,my,fJ,mw,aa,mx,kO,mv,hh,mt;W kl=bF&&hA&&(!d6||ki);A(fL)hj.z(pY);A(bF)fJ.z(od);
A(bA)aa.z(pY);A(kl)kO.z(j5);A(d6)hh.z(j5);bs<o7>by={{bE 0,(f5)J,-1,-1}},di;bs<bs<f5>>mF(J+2);cx mH(J+2);qu e7;e7 .ey(j(512,gO*8));au mJ[p],np[p],oE hM S il ag,im ag,cC[p],bo[p],ln[p],no[p],jt ag,in ag;ap H ju ag,nv[p],nq[p],gx[64];C rY=bF?4:(gO>=2500?6:8),pA=bF?12:64;
W db=bF;ef gU,fp,bp;gU.ga;H p9=fC;d7{A((G&7)==0){H f=b1();A(f>l q A((h0||kX)&&!(G&31)){H a4=28*(l-f)/((f-p9+1e-7)*(J-G+1));A(a4<0.96)gO=g(gO,j(16,C(gO*a4)));p9=f;}}C gl=o(eJ),gS=(C)iR[ds bB v gl q aO qD=(!bF&&gl==64)?~0ULL:(!bF?((1ULL<<gl)-1ULL):0ULL);
aO jF=0,na=0,nb=0,oD=0,m0[64];C bz[64]v bF y kX)d(V,gS)A(kX[iR[ds c3>G)oD fx V;aB(D,iR[G])mJ[D]=-1;d(V,gS)mJ[iR[ds c3=V;d(B,gl)aM eJ[B];bz[B]=mJ[D];A(aH==G)jF fx B;A(aH==G+1)na fx B;A(aH<=G+2)nb fx B;aO F=0;d(V,gl)A(cD[D].du(eJ[V]))F fx V;m0[B]=F;cs d(B,gl)oE[eJ ae=B;
A(hA){il[0]=im[0]=0;as aM bh[B];W Y=aL>G;il[c2=il[B]+(Y?ad:0);im[c2=im[B]+(Y?at:0)n!bF)d(B,gl){C e=hX[eJ ae;cC[B]=il[e];bo[B]=im[e]n d6){jt[0]=in[0]=0;ju[0]=0.0 lC W Y=aL>G;jt[c2=jt[B]+(Y?ad:0);in[c2=in[B]+(Y?at:0);ju[c2=ju[B]+(Y?jy[D]bJ b0}mF[cP.gJ(by bB);
mH[cP.gJ(by bB);d(B,o(by)){mF[cP[B]=by[B].x;mH[cP[B]=by[B].M;}cJ aU di aU e7 aU C qc=g(bF?12:3,J-G);d(fk,o(g5)){w t&b2=g5[fk];C fh=b2 .E v fh a0 aq dN,e5;A(fL)iM dN bS=j5 bS&~hj[fk]bS;aO Q=b2 .Q,d5=0,jA=0,nk=0;W jB=h;C mb=0 v bF){d5=qD^Q;aO iC=jF&d5;
A(iC&(iC-1)a0 jA=iC?iC:d5 v iC&&G<J){aO pU=na&d5;C e3=gQ(pU);A(e3>2 a0 A(e3==2)jA&=pU n!iC&&G+1<J){aO pV=nb&d5;C j9=gQ(pV);A(j9>3 a0 A(j9==3)jA&=pV n!jA a0 aA(aO Z=Q fP{C B=kC(Z);A(bz[B]>=0)nk fx bz[B];cs{iM e5 bS=lx[G]bS&dN bS;aR(i,0,qc)A(i==0||((i<=3||!(i&1))&&mp[G+i])){
C E=0;iM E+=gQ(gF[G+i]bS&dN bS)ct>i+1){jB=m;aK n E==i+1){iM e5 bS&=gF[G+i]bS;mb=i+1;aK;aI jB a0 C iq=0;iM{e5 bS&=fJ[fk]bS;iq+=gQ(e5 bS)n!iq)ex n hA y!d6||ki){S kH=0,kI=0 v bF){aA(aO Z=d5 fP{C B=kC(Z),D=eJ[B];ln[B]=ad*(bo[B]+kI)-at*(cC[B]+kH)-lM[D];kH+=ad;
kI+=at;cs{fu Z=kO[fk]bS&la[G]bS fP{C e=gk(c,Z);ln[e]=m2[e]*(im[e]+kI)-m3[e]*(il[e]+kH)-oP[e];kH+=m2[e];kI+=m3[e]fU d6){S ip=0,mL=0;H oe=0.0;fu Z=hh[fk]bS&lZ[G]bS fP{C e=gk(c,Z);nv[e]=0.55*(mV[e]*(in[e]+mL)-k9[e]*(jt[e]+ip))+0.45*(mW[e]*(in[e]+mL)-k9[e]*(ju[e]+oe));
ip+=mV[e];mL+=k9[e];oe+=mW[e];}}}w o7*g1=&by[b2 .be];C lL[64];d(f,fh){H K=hN K;C a4=G==1?cZ:-1;A(bA&&hN x<J)aB(c,hc[g1[f].x])A(aa[fk]iI!fr[c jM y!gM)K-=he[c];bm{A(a4>=0)K eH;a4=c;}}lL[f]=a4;gx[f]=K;}t qB=bt M,H&an,S&de,C&c9)->W aM eJ[M];S c5=(hA&&(!d6||ki))?ln[bF?gb:M]:0;
H eT=hA?ac*(d6?nv[b5[D]]:(H)c5)bJ,jC=0.0;A(gM){aB(c,iv[D])A(dN.du(c)){H ml=0.30 v fr[c].pL(dN cO)ml+=0.15;A(fr[c].f3(fr[D]cO||gL[c].f3(gL[D]cO)ml+=0.25;jC-=ml*hZ;A(a5[c]<J){dN.gp(D);W qa=!gL[c jM;dN dq A(qa q}}bY bA y aa[fk]fQ y he[D]>0.0f&&!fr[D jM)jC+=he[D];
A(iy[D]>0.0f&&!gL[D jM)jC+=iy[D];}dN.gp(D);aB(c,iv[D])A(dN iI!gL[c jM)jC-=iy[c];dN dq}H eW=(G==J?mT[D][J]bJ)-eT+jC;w float*gr=nz[D];an eH;de=0;c9=-1;d(f,fh){A(gM&&((lL[f]>=0&&lL[f]!=D)||(G>1&&!fr[D].du(hN x)))a0 A(ki&&hN O+c5>rj a0 H O=gx[f]+gr[hN x]+eW nP de=hN O+c5;
c9=b2 .be+f;}}T c9>=0;};t oZ=bt M,H an,S de,C c9)aM eJ[M];aO pF=!bF?(nk|(bz[M]>=0?(1ULL<<bz[M]):0ULL)):0ULL,pE=b2 .aD^ko[D];C B=e7 .qG(!bF?pF:pE,o(cJ));A(B<0){B=o(cJ);cJ.z({pF,pE,an,-1,0,fk,(f5)D});}C k=o(di);di.z({an,de,(f5)D,hP be,c9});hP be=k;++hP E;A(an>hP aw)hP aw=an;
}v bF){aA(aO Z=jA fP{bd kC(Z);A((Q&m0[M])!=m0[M])ex pc)oZ(M,an,de,c9);cs{gU aU++hw;t jU=bt D)->W{A(!e5 fQ||dy[D]==hw q dy[D]=hw;bd oE[D]pc){nq[M]=an;no[M]=de;np[M]=c9;gU.b3(-an,M);ah}eF};A(gM&&G>1){d(f,fh)aB(D,hc[g1[f].x])jU(D);bY gM||(mb>0&&mb<=14)){fu Z=e5 nO cR{
C r7=bA?3:(fh<=2?14:9);t lz=bD w aF&O,C x){C Y=0;aB(D,O)A(jU(D)&&++Y>=x)bZ;d(f,fh){ev hN x;A(bA&&x<J)aB(D,hc[x])jU(D);lz(fN[x],r7)n bA)fu Z=e5 bS&aa[fk]nO;lz(gT[G],6);A(am)lz(d6?lY[G]:eJ,8);A(o(gU)<(bA?3:pA))fu Z=e5 nO;}C fs=gM&&G==1?o(gU):g(pA,o(gU));ec(gU,fs);
d(B,fs){bd gU[dS;oZ(M,nq[M],no[M],np[M])fU cJ cF q W h5=(o(cJ)>gO);A(h5)db=m;C mi=h5?gO:o(cJ);fp aU A(h5){d(B,o(cJ))fp.b3(-hP aw+(kX?r8*gQ(hP Q&oD)bJ),B);ec(fp,gO);}g5 aU by aU g5 .f2(mi);t it=bD W a4,bs<aq>&O y a4){O aU O.f2(mi b0;it(fL,my);it(bF,mw);it(bA,mx);
it(kl,mv);it(d6,mt);d(f,mi){w t&K=cJ[h5?fp[f].dX:f];C ih=o(by)v h5&&!bF){ps by.z(di[k])cR{bp aU ps bp.b3(-di[k].K,k);C fs=g(o(bp),rY);ec(bp,fs);d(V,fs)by.z(di[bp[V].dX]);}g5 .z({K.Q,K.aD,K.aw,ih,o(by)-ih,-1,(f5)-1});A(fL){aq F=hj[K.M];F.dw(K.F);my.z(F);A(bF){
aq e=fJ[K.M];e.gp(K.F);aB(O,cH[K.F])A(m9[O].pL(F cO)e.dw(O);mw.z(e)n bA){aq N=aa[K.M],e;N.gp(K.F);iM e bS=j5 bS&~F bS;aB(c,hc[K.F])A(e iI!N iI!fr[c].f3(e cO)N.dw(c);aB(c,iv[K.F])A(e iI!N iI!gL[c].f3(e cO)N.dw(c);mx.z(N)n kl){aq e=kO[K.M];e.gp(hX[K.F]);mv.z(e)n d6){
aq e=hh[K.M];e.gp(b5[K.F]);mt.z(e)fU fL)hj.bW(my);A(bF)fJ.bW(mw);A(bA)aa.bW(mx);A(kl)kO.bW(mv);A(d6)hh.bW(mt)n ng)*ng=b1()-fC;A(by cF q A(kk)*kk=!db;fp aU d(B,o(by))fp.b3(-by[B].K,B);eC(cy(fp));A(nc.N){lK();nc.N=h;}W eW=!h0&&!db,kW=h;C ai=g(o(fp),eW?8:24);
bk c9=-1.0L;S aY=1LL<<62;au cb a8;d(f,ai){C B=fp[f].dX,M=by[B].M;cb[0]=cb[J+1]=J;cb[J]=by[B].x;eX(G,J-1,1){cb[G]=mF[G][M];M=mH[G][M]n ff)gK(cb+1,cb+J+1);S aT dB;df(cb,hS v a2 a0 A(dT)ke(cb,aT);A((eW&&!f)||(!eW&&(dT?(!kW||c9<0||e6(aT)>c9):(!kW&&E<aY)))y dT)c9=e6(aT);
bm aY=E;kW=m;cY(mB,cb);ch=Y;jX=k;c8=E;}}T kW;bi qF(dQ fd,H ac,C*mB,ku bu){W eW=h;T lN(b,fd,ac,J<=18?30000:4096,h,mB,ch,jX,c8,l,&eW,bE 0,h)&&eW;}using qn=W(*)(H,H,H,C*,S&,S&,S&,H);bU W rT(qn kS bu){C X a8;S jT,E=0;W fZ=h;A(kS(bE bE a6,X,aT,l)){fD(X);cp;}
H b=dF(aP?fa:50000LL*(J-1)),s=bE r=1e9;co<9 dC B y!kS(b,2.0e-6,a6,X,aT,l))aK;cp;A(dT){fD(X);A gg>0){H cV=dF(Y);A(eP(cV-b)<=b*1e-9){i3=m;bZ(b*gg)<1.0?s:r)=b;b=pa?iE:cV);A(s>0.0&&r<=s*(1.0+1e-6))aK;ex;cs{H mm=a6,e7=a6*2.0 dB=h ba K=0;K<28 dC K y!kS(b,2.0e-6,e7 pf a2=m;
bZ mm=e7;e7*=2.5 n a2)aA(C K=0;K<12 dC K){H Q=0.5*(mm+e7)v kS(b,2.0e-6,Q pf e7=Q cR mm=Q;}}H cV=dF(aP?fa:Y);A(eP(cV-b)<=b*1e-5)aK;b=pa?iE:cV);iN lf(w aF&b4,dQ fn,aF&d4 bu,C cj=-1,C n5=-1,cL*c5 fS,cL*d2 fS){C G=o(b4)v G){d4 aU T m n G==1){d4=b4;ah}C K=G+1;
H g3=1e-6;cL Q(K*K,0.0);A(cj>=0&&cj<J)dr{H c=aS(cj,b4[B],b);Q[G*K+B]nK n n5>=0&&n5<J)dr{H c=aS(b4[B],n5,b);Q[B*K+G]nK;}dr aM b4[B];d(V,G)A(B!=V&&!ee[D][b4 c3){H c=aS(D,b4[V],b)-fn*h3[D][b4 c3;Q[B*K+V]nK;}}H hp=g3*40.0;dr{Q[B*K+B]=1e18;d(V,G)A(B!=V&&ee[b4 ae[b4 c3)Q[B*K+V]=hp;
}Q[G*K+G]=1e18;aF av v jJ(K,K,Q,av,l,c5,d2)q aF b2(K,-1);cx dK;d(B,K)A(b2[B]<0){aF E ba Z=B;b2[Z]<0;Z=av[Z]){b2[Z]=1;E.z(Z);}dK.z(cn(E));}aA(C F=o(dK);F>1 bH;--F){bd-1,a=-1,Z=-1,a1=-1;H an=1e30;d(B,o(dK))A(!dK[B]cF&&(M<0||dK[B]bB<dK[M]bB))M=B;w t&aa=dK[M];
C id=o(aa);d(be,o(dK))A(be!=M&&!dK[be]cF){w t&gq=dK[be];C s=o(gq);d(B,id)aM aa[B],d5=aa[(B+1)%id];H hj=Q[D*K+d5];d(V,s){C O=gq[V],pQ=gq[(V+1)%s];H i=Q[D*K+pQ]+Q[O*K+d5]-hj-Q[O*K+pQ];A(i<an){an=i;a=be;Z=B;a1=V;}}aI a<0)aK;w t&gq=dK[a];C s=o(gq);aF gG;gG.f2(s+id);
aR(f,0,a1)gG.z(gq[f]);dv(f,id)gG.z(aa[(Z+f)%id]);bq(f,a1+1,s)gG.z(gq[f]);dK[a]=cn(gG);dK[M]aU}d4 aU d4 .f2(G);d(i,2)g0 E:dK)A(!E cF){bd-1;d(B,o(E))A(E[B]==G)M=B;A((M>=0)!=(i==0)a0 bq(f,(M>=0?1:0),o(E)){C O=E[((M>=0?M:0)+f)%E bB];A(O<G)d4 .z(b4[O]b0 T o(d4)==G;
ak lc(C*X y!aW||J<=2)T;S aT;kU(X,aT);C e2=0;W kG=(dT);bk aw=kG?e6(aT):-1.0L;S aY=E;bq(e,1,J){C a4=X[e],K=X[e+1],x=X[e==1?J:e-1];Y+=bf[x][a4]-bf[a4][K];k+=bw[x][a4]-bw[a4][K];E+=(kd-ao[a4])*ax[a4]-ao[a4]*(j2-ax[a4]);A(dT){bk M=e6(aT)v kG||M>aw){kG=m;aw=M;e2=e;
aY=E;}bY!kG&&E<aY){aY=E;e2=e;aI e2>0)rotate(X+1,X+1+e2,X+J+1);}W mc(b7,w cW&rx,dQ ac hG ry bu);bU bM k3(C*X){l8 X);eE||al>bX(1.035))T;H el ei 35&&al>a7 et{pn=0,aY=0;H e2 eH;dv(F,J)aM P.ab,s=aL,r=aH;aB(c,bv[D])s=j(s,P.cQ+1);l2 r=g(r,P.cQ-1);aR(E,s,r)A(E!=F){
hE F,E,ek);S Y,k,G;jW(P,ek,Y,k,G);A(G>=0 a0 H e=(b*Y hF k-a6*G)/(-G*a6);A(e>e2&&iJ){e2=e;hY=Z;jZ=a1;ja=bn;cB=Y;dh=k;aY=G fU hY<0)aK;P.lG(hY,jZ,ja,cB,dh,aY);el}eE){cY(X,P.X);dp}bi jg(b7,w cW&a3,dQ ac hG l,W&bV,W&b2){bV=b2=h;C aJ=o(a3);
A(aJ<2||aJ>13||fv q C F=a3 .front().cZ,N=a3 .back().dX,ka=P.d9,k2=P.dO;W qM=(dP==aJ);C d3[13],jE[13],eW[13],dk[13],cf[13];S eb[13],cm[13];ap aq eB[13],hd[13];aO gS[13]={},o0[13]={};iG{C Z=a3[B].cZ,a1=a3[dS;d3[B]=a1-Z+1;jE[B]=bc Z];eW[B]=bc a1];eb[B]=P.bl[a1]-P.bl[Z-1];
cm[B]=P.cS[a1]-P.cS[Z-1];ev F,e=N-d3[B]+1;eB[B]dn hd[B]dn d(f,d3[B])aM bc Z+f];x=j(x,aL-f);e=g(e,aH-f);eB[B]dq hd[B]l5}dk[B]=x;cf[B]=e;}iG d(V,B)A(eB[V].f3(hd[B]cO){gS[B]fx V;o0[V]fx B n qM)iG{dk[B]=j(dk[B],F+gQ(gS aV);cf[B]=g(cf[B],N-gQ(o0 aV);A(dk[B]>cf[B]q}
au aX a8,eR a8;S cB=dU,dh=P.dW,aY=al;W f4=h;t cc=bD bT a){W fA=m;d(f,aJ)A(a[f]!=f){fA=h;aK n fA){b2=m;T;}cY(aX,P.X);bd F;d(f,aJ)aR(G,a3[a[f]].cZ,a3[a[f]].dX)aX[M++]=cq;n9)T ct>a7)bV=m;A(oC(aT,cB,dh,aY,aG)){cB=Y;dh=k;aY=E;f4=m;cY(eR,aX b0;t lQ=bt B,C V)->H{
T aG?0.0:aS(B==aJ?ka:eW[B],V==aJ+1?k2:jE[V],b);};{H i5[14][14],pR[14],fO[14];iG{pR[B]=lQ(aJ,B);fO[B]=lQ(B,aJ+1);d(V,aJ)i5[em=B==V?-1e18:lQ(B,V);}C gP=1<<aJ;w H eQ eH;ap H ar[(1<<13)*13];ap iX br[(1<<13)*13];au jm[1<<13];ap S jo[1<<13];fj(ar,ar+gP*aJ,eQ);jm[0]=0;
jo[0]=0;bq(Q,1,gP){ev Q&-Q,B=kB(x);jm[Q]=jm[Q^x]+d3[B];jo[Q]=jo[Q^x]+eb[B];}iG A(!gS[B]&&F>=dk[B]&&F<=cf aV ar[(1<<B)*aJ+B]=pR[B];bq(Q,1,gP-1){bd F+jm[Q],dN=(gP-1)^Q;W jB=h ba Z=dN fP A(M>cf[kB(Z)]){jB=m;aK n jB a0 w H*hb=&ar[Q*aJ];C gw[14],E=0 ba Z=Q fP{
ev kB(Z);A(hb[x]>gd)gw[E++]=x n!E a0 S rm=jo[Q]ba Z=dN fP aM kB(Z);A(M<dk[D]||M>cf[D]||(Q&(C)gS[D])!=(C)gS[D]a0 H eT=-ac*rm*cm[D],an=eQ;C aZ=-1;d(f,E){ev gw[f];H O=hb[x]+i5[x][D]nP aZ=x;aI aZ>=0){C B=(Q|(1<<D))*aJ+D;A(an+eT>ar aV{ar[B]=an+eT;br[B]=(iX)aZ;
}}}}C a4=gP-1,x=-1;H an=eQ;iG A(ar[a4*aJ+B]>gd&&ar[a4*aJ+B]+fO[B]>an){an=ar[a4*aJ+B]+fO[B];x=B n x<0 q C a[14]ba f=aJ-1,E=a4;f>=0;--f){a[f]=x;bd br[E*aJ+x];E^=1<<x;x=M;}cc(a)n!f4 q hv(P.X+F,eR+F,fT*(dP));P.g6(cB-dU,dh-P.dW,aY-al,dD;dp ah bi rW(b7,w cW&a3,H b hG l){
W bV=h,b2=h;A(aG)T jg(P,a3,bE a6,m,l,bV,b2);H ac=al>=bX(0.96)?kQ():a6;A(jg(P,a3,b,ac,h,l pg jg(P,a3,b,j(a6,ac*0.35),h,l,kq||!bV q aA(H Q:{2.5,8.0,25.0,90.0}y fv)aK;A(jg(P,a3,b,ac*Q,h,l,kq||!bV)bZ eF}bU cW oR(cN,aF az){eC(cy(az));az.erase(unique(cy(az)),az.fw;
cW mX;C E=F;aB(Z,az)A(Z>=E&&Z<N){mX.b3(E,Z);E=Z+1;}mX.b3(E,N);T mX;}bU cW m5(w b7,cN,C aJ,H b,W aG,dz&aN,C mr){C gB=dP;aJ=g(aJ,gB);ef fg;fg.f2(gB-1);bq(G,F,N)aM cq,O=iD+1];H K=aG?0.0:(aS(D,O,b));A(mr!=0&&ad*ge>fz*at)K-=(kz)*a6*20.0;A(mr==2)K+=nI 0.6);fg.b3(K,G);
}aF az;A(mr==3&&o(fg)>aJ-1){C mG=g(o(fg),3*(aJ-1));ec(fg,mG);d(B,mG)bW(fg[B],fg[b8 B,mG-1)])cR ec(fg,aJ-1);d(B,aJ-1)az.z(fg[dS);T oR(F,N,cn(az));}bU C rR(w b7,w cW&rF,cW&d4,W*ca){dg(ca,0,gh(W)hD;d4 aU aq n3,d5;n3 dn d5 dn C is=0;aA(t[K,k]:rF y o(d4)>=130)aK;
A(K<1||k>J||K>k||ca[K-1]||ca[k+1]a0 C gB=k-K+1;A(o(d4)+1>J-(is+gB)+1 a0 W cz=h;lB aM bc M];A(ca[M]||dL[D]||n3 fQ){cz=m;aK;aI cz a0 aq le,bx;le dn bx dn lB aM bc M];le dq bx l5 bx.g2(cU[D]cO n bx.f3(d5 cO a0 d4 .b3(K,k);d5 .g2(le cO;n3 .g2(bx cO;is+=gB;lB ca[M]=m;
}eC(cy(d4));T is;bi mc(b7,w cW&hb,dQ ac hG bP bu){ap W ca a8;cW aZ;C is=rR(P,hb,aZ,ca),G=o(aZ);A(G<2 q A(kY)aR(M,aZ.front().cZ,aZ.back().dX)A(dL[bc M]]q au ce a8,m7 ag,ch[p],oI[p],ne[p],fG a8,m1 a8,eO a8;ap S cC[p],bo[p],eb a8,cm a8,kg a8,kh a8;C Q=0;dv(M,J)A(!ca[M]){
m7[bc M]]=Q;ce[Q++]=bc M];}C cE=Q+1;A(G>cE q fj(fG,fG+cE,-1)ba M=1,B=0,Y=0;M<=J;++M y B<G&&M==aZ[B].cZ){ch[B]=Y;fG[Y]=B++n!ca[M])++Y;}C s=0,r=Q;A(kY){eX(Y,ch[0]-1,0)A(dL[ce[Y]]){s=Y+1;bZ bq(Y,ch[G-1],Q)A(dL[ce[Y]]){r=Y;bZ}C ai=r-s+1;A(ai<G q dr{t[K,k]=aZ[B];
cC[B]=P.bl[k]-P.bl[K-1];bo[B]=P.cS[k]-P.cS[K-1];ev s,e=r;lB{aB(c,bv[P.X[M]])A(P.cQ<K)x=j(x,m7[c]+1);aB(c,cH[P.X[M]])A(P.cQ>k)e=g(e,m7[c]);}oI[B]=x;ne[B]=e;}eb[0]=kg[0]=cm[Q]=kh[Q]=0;d(B,Q){eb[c2=eb[B]+ao[ce ae;kg[c2=kg[B]+(fG[B]>=0?cC[fG ae:0);}eX(B,Q-1,0){
cm[B]=cm[c2+ax[ce ae;kh[B]=kh[c2+(fG[c2>=0?bo[fG[c2]:0);}aA(C Y=0,F=0;Y<cE;++Y){m1[Y]=Y+1+F;A(fG[Y]>=0)F+=aZ[fG[Y]].dX-aZ[fG[Y]].cZ+1;}cL hw(G*ai,1e18);C oU=g(is,10);dr{t[K,k]=aZ[B];C qP=bc K],d0=bc k];aR(Y,oI[B],ne[B]){A(!aW&&Y!=ch aV{W a2=m;aR(f,0,k-K)aM bc K+f];
A(m1[Y]+f+oU<aL||m1[Y]+f-oU>aH){a2=h;aK;aI!a2 a0}C oX=Y?ce[Y-1]:J,br=Y<Q?ce[Y]:J;H bg=aG?0.0:(aS(oX,qP,b)+aS(d0,br,b)-aS(oX,br,b));H bV=eb[Y]+bP*(kg[Y]-(ch[B]<Y?cC[B]:0));H jv=cm[Y]+bP*(kh[Y]-(ch[B]>Y?bo[B]:0));
hw[B*ai+(Y-s)]=-(bg-ac*(bo[B]*bV+cC[B]*jv)b0 aF lX v jJ(G,ai,hw,lX,l)q W fA=m;dr A(lX[B]+s!=ch aV fA=h;A(fA q fj(eO,eO+cE,-1);dr eO[lX[B]+s]=B;au aX a8;aX[0]=aX[J+1]=J;bd 1;d(Y,cE){A(eO[Y]>=0)aR(Z,aZ[eO[Y]].cZ,aZ[eO[Y]].dX)aX[M++]=bc Z];
A(Y<Q)aX[M++]=ce[Y]n M!=J+1 q n9||!oC(aT,gV,aG)q P.ey(aX);dp ah}aF gz(w b7,H b,C mk);bU W qA(b7,cN,w char*fb,dQ ac,W&bV,W&b2){bV=b2=h;C d3=dP;A(d3<3 q au ci[p],dZ[p],bz[p],cV hM S jr ag,js ag;bd 0,a=0;ej(fb[G]?ci[M++]:dZ[a++])=cq v M||!a||(fW*(a+1)>32768 q jr[0]=js[0]=0;
d(B,M){jr[c2=jr[B]+ao[ci ae;bz[B]=0;}d(V,a){js[V+1]=js[V]+ao[dZ c3;cV[V]=0 n ck)d(B,M)d(V,a){A(cD[ci ae.du(dZ[V]))bz[B]=V+1;bm A(cD[dZ c3 .du(ci aV)cV[V]=j(cV[V],B+1);}C ce=a+1,n1=(fW*ce*2;w H eQ eH;ap H ar[65536];ap iX br[65536];fj(ar,ar+n1,eQ);
C ka=P.d9,k2=P.dO v bz[0]&&aC[ci[0]]<=F&&F<=a5[ci[0]])ar[ce*2]=aS(ka,ci[0],b)v cV[0]&&aC[dZ[0]]<=F&&F<=a5[dZ[0]])ar[3]=aS(ka,dZ[0],b);aR(B,0,M)aR(V,0,a){A((!B&&!V)||(B==M&&V==a)a0 C aw=(B*ce+V)*2;H iY=B?ar[aw]:eQ,iZ=V?ar[aw+1]:eQ;
W ih=iY>gd,e8=iZ>gd v ih&&!e8 a0 C bQ=F+B+V,r2=B?ci[B-1]:J,r3=V?dZ[V-1]:J;S bL=jr[B]+js[V];t om=bt c,C cJ){H an=ih?iY+aS(r2,c,b):eQ;iX d0=0;A(e8){H O=iZ+aS(r3,c,b)nP d0=1;}}H pH=an-ac*(ax[c]*bL);A(pH>ar[cJ]){ar[cJ]=pH;br[cJ]=d0;}};
A(B<M&&V>=bz[B]&&aC[ci ae<=bQ&&bQ<=a5[ci ae)om(ci[B],((B+1)*ce+V)*2);A(V<a&&B>=cV[V]&&aC[dZ c3<=bQ&&bQ<=a5[dZ c3)om(dZ[V],(B*ce+V+1)*2+1);}C hp=(M*ce+a)*2;H hn=ar[hp]>gd?ar[hp]+aS(ci[M-1],k2,b):eQ;H jF=ar[hp+1]>gd?ar[hp+1]+aS(dZ[a-1],k2,b):eQ;A(hn<gd&&jF<gd q C K=jF>hn,g5=M,nr=a;
au aX a8;cY(aX,P.X);W fA=m;eX(G,N,F){iX bQ=br[(g5*ce+nr)*2+K];C O=K?dZ[--nr]:ci[--g5];A(O!=cq)fA=h;aX[G]=O;K=(C)bQ n fA){b2=m;eF}n9 q A(E>a7){bV=m;eF}eE&&!j7(aT,gV)q hv(P.X+F,aX+F,fT*d3);P.g6(Y-dU,k-P.dW,E-al,dD;dp ah bi ri(b7,cN,w char*fb,dQ l){H ac=al>=bX(0.99)?kQ():a6;
W bV=h,b2=h;A(kx,ac pg kx,j(a6,ac*0.35),kq||!bV q H s=ac,r=ac*2.5 ba K=0;K<5 dC K y kx,r,bV,b2))ah A(!bV)aK;s=r;r*=3.0 n!bV)aA(C K=0;K<4 dC K){H h2=iE;A(kx,h2,bV,b2))ah(bV?s:r)=h2;}eF bi re(b7,H&b bu,dz&aN,W dG y J<6||fv q kr;ap char fb a8;t mR=bD cN y!ri(P,F,N,fb,b,l)q cp;
el ah};t n0=bD cN,C Z,C a1){F=j(1,F);N=bb N);ev dP,M=a1-Z+1,a=x-M;A(x<4||M<1||a<1||(fW*(a+1)>32000 q nJ x);aR(G,Z,a1)fb[G]=1;T mR(dD;};C aJ=(aW||eg>=80)?g(75,j(16,J/4)):g(48,j(12,eg/2));ei(dG?10:6)bH et{t iB=gz(P,b,16)dB=h;co<g(o(iB),f?4:(dG?8:5))&&!a2 dC B){
C Q=iB[B],F=j(1,Q-aJ+1),N=bb Q+aJ),D=X[Q],O=X[Q+1];d(V,g(3,c1[D]))eh[dx[D]c3;A(M>Q&&M-Q<=125)N=j(N,bb M+6));}d(V,g(3,cv[O]))eh[e4[O]c3;A(M<=Q&&Q-M<=125)F=g(F,j(1,M-6));}bO((Q-F+2)*(N-Q+1)>32000 y Q-F>N-Q)++F;bm--N n n0(F,N,F,Q)){a2=m;bZ l0 2,c1[D])&&!a2 dC V)eh[dx[D]c3;
A(M<Q&&Q-M<=85){C a=31000/(Q-fW-2,Z=j(1,M-12);a2=n0(Z,bb Q+g(aJ,j(8,a-(M-Z)))),M,Q-1 b0 l0 2,cv[O])&&!a2 dC V)eh[e4[O]c3;A(M>Q+1&&M-Q-1<=85){C a=31000/(M-Q)-2,a1=bb M+12);a2=n0(j(1,Q-g(aJ,j(8,a-(a1-fW))+1),a1,Q+1,M-1)fU!a2)aK n ck&&!dd)ei(dG?4:2)bH et aM X[dl)],E=D;
aF b9={D};bO(o(b9)<36&&!bv[E]cF){E=bv[E][bG(o(bv[E]))];b9 .z(E);}E=D;bO(o(b9)<36&&!cH[E]cF){E=cH[E][bG(o(cH[E]))];b9 .z(E);}bd o(b9);A(M<3 a0 C s=J,r=1;aB(Z,b9){s=g(s,bN[Z]);r=j(r,bN[Z]);}C Q=bb M+30000/(fW),F=j(1,s-j(0,Q-(r-s+1))/2),N=bb F+Q-1);F=j(1,N-Q+1);
nJ(dP));aB(Z,b9)A(bN[Z]>=F&&bN[Z]<=N)fb[bN[Z]]=1;mR(dD n iO{bd g(24,j(6,J/20)),Q=bb M+28000/(fW),F=Q>=J?1:dl-Q+1),N=bb F+Q-1);ef O;O.f2(dP);ej O.b3(aS(X[cP,bj,b)+aS(bj,X[ds,b)+nI 0.5),G);C G=g(M,o(O)/2);A(G>=2){ec(O,G);nJ(dP));dr fb[O[dS]=1;mR(dD;}iN nf(b7,cN,dQ rn bu){
C Q=dP;A(Q<8||Q>180||fv q A(!aW){ej A(aC[cq]>F||a5[cq]<N q aq i;i dn ej aM cq;A(i fQ q i.g2(cU[D]cO;}}aF b4(P.X+F,P.X+N+1),b5 v lf(b4,b,rn,b5,l,P.d9,P.dO)q au aX a8;cY(aX,P.X);d(B,Q)aX[F+B]=b5[B];S aT dB v df(aX,hS q eE&&!j7(aT,gV)q P.ey(aX);dp ah}bU aF gz(w b7,H b,C rb y J<2)T{
};ef O;O.f2(J-1);bq(G,1,J)A(!(dL[cq]&&dL[iD+1]]))O.b3(nQ,G);A(O cF)bq(G,1,J)O.b3(nQ,G);C fs=g(rb,o(O));ec(O,fs,m);aF e;e.f2(fs);d(B,fs)e.z(O[dS);T e;}dI qt{iQ&K;H b,mk;C d1[7]={},rV=0;W f3(C aQ,H jG){C ht=C(min_element(d1,d1+aQ)-d1);C F=d1[ht];S oM=cr[F],bL=0;
C oS[7],pK[7];bq(B,1,aQ){C Z=d1[(ht+1)%aQ],a1=J;d(V,aQ)A(d1[V]>Z&&d1[V]<a1){a1=d1[V];ht=V n a1==J q oS[B]=Z;pK[B]=a1;bL+=(oM-cr[Z])*(eM[a1]-eM[Z]);oM+=cr[a1]-cr[Z]n jG<=a6*bL||K.dt+bL>a7 q gv a;cY(a bC,K.X);bq(B,1,aQ)aR(V,oS[B]+1,pK[B])a[++F]=K.X[V]v fD(a bC)q K.ey(a bC);
b=dF(K.ew);ah bi oj(C aQ,H jG y(++rV&511)==0 dm>=mk)ah C G=d1[aQ-1],D=K.bj;jG-=aS(D,K.X[ds,b);A(aQ>=5&&(aQ&1)){H i=jG+aS(D,K.X[d1[0]+1],b);A(i>0.0&&f3(aQ,i))T m n aQ>=7 q d(B,g(aQ<3?12:5,c1[D])){C O=dx[D][B],N=K.bN[O]-1 v N||find(d1,d1+aQ,N)!=d1+aQ a0 H cE=jG+aS(D,O,b);
A(cE<0 a0 d1[aQ]=N;A(oj(aQ+1,cE))ah}eF}bM rM(){aA(C G:gz(K,b,160)y b1()>=mk)T;d1[0]=G;oj(1,0.0 b0};bU W r1(b7,H&b,W gr,eN)nH q bT X=P.X;t lJ=bD){dp el ah};S aj;hE N,E,ek)ct>N?(E<=a5[b6]):(E>=aC[ab])){jW(P,ek,aj)kv iJ){l1 T lJ();aI gr&&N>F&&(E>N?(E<=a5[ab]):(E>=aC[b6]))){
ql(P,F,N,E,aj)kv P.qV(F,N,E)){P.qN(F,N,E,aj);T lJ();aI gr&&E>N+1&&N>F){S Y,k,G;P.k7(eq;P.k7(N+1,E,Y,k,G);bK+=Y;cT+=k;bL+=G;ez(d9,b6,d9,ab,bK,cT);ez(ab,X[E],b6,dO,bK,cT);ez(dO,nA,bK,cT)kv P.kJ(dD&&P.kJ(N+1,E)){gK(P.X+F,P.X+N+1);gK(P.X+N+1,P.X+E+1);P.g6(aj,F,E);
P.kT();T lJ(b0 eF bi rN(b7 bu,C ay=18 y J<4 q kr,gr=(eD>0.35);A(gr)P.kT();H el t cz=gz(P,b,16);t hV=bD eN){T r1(P,b,gr,F,N,E);};t cc=bt s,C r,W h9)aM X[s],O=X[r];d(V,g(ay,cv[D])){C a=bN[e4[D]c3;l7 a>r?a:a+1))ah}d(V,g(ay,c1[O])){C a=bN[dx[O]c3;l7 a<s?a:a-1))T m n h9){
aB(E,cz)l7 E>r?E:E+1))ah l7 1)||hV(s,r,J))ah}eF};ky{C Z=ab;d(B,g(ay,c1[Z]))pk aD=cc(F+1,M-1,m);bm A(M<F&&B<g(ay,8)){aB(E,cz)A(!aD&&E>=M&&E<F)aD=hV(M,E,F)v aD&&M>1)l0 ay,c1[X[M-1]])&&!aD;++V){C a=bN[dx[X[M-1]]c3-1 pm n!aD&&F<J)l0 ay,cv[X[F+1]])&&!aD;++V){C a=bN[e4[X[F+1]]c3 pm;
aI aD){cp;bZ}}ei g(o(cz),18)bH et cu=cz[f];A(F<1||F>=J a0 C Z=ab;d(B,g(8,c1[Z]))pk{aA(C E=M;E<=J pj ba E=1;E<=F pj;bY M<F)aA(C a=M;a<F&&!aD;++a)aD=hV(M,a,F);A(aD){cp;bZ}}aA(C N=2;N<=J dC N){C O=b6;d(B,g(ay,cv[O]))eh[e4[O]ae;A(M<N-1&&cc(M+1,N-1,h)){cp;bZ}}
T fZ d8 qk(w b7,eN,C a[3],C av[3],S&bK,S&cT,S&bL){eL=F;dA=N;eI=E;av[0]=bc E];av[1]=P.ab;av[2]=P.b6;A(pe])n dA>eI){bW(dA,eI);bW(av[1],av[2])n pe]);}t kV=bt B){T B==eL?av[0]:(B==dA?av[1]:(B==eI?av[2]:P.X aV);};C b2[6]={eL-1,eL,dA-1,dA,eI-1,eI};C d5=(C)(unique(b2,b2+6)-b2);
bK=cT=0;d(f,d5){C G=b2[f];bK+=bf[kV(G)][kV(G+1)]-bf[cq][iD+1]];cT+=bw[kV(G)][kV(G+1)]-bw[cq][iD+1]];}S e8=P.bl[dA-1]-P.bl[eL],eZ=P.cS[dA-1]-P.cS[eL],h4=P.bl[eI-1]-P.bl[dA],c0=P.cS[eI-1]-P.cS[dA];t nm=bt r6,C n6,C n7){
T ao[r6]*(eZ+c0+ax[n6]+ax[n7])+ao[n6]*(c0+ax[n7])+ax[n6]*e8+ax[n7]*(e8+h4);};bL=nm(av[0],av[1],av[2])-nm(bc eL],bc dA],bc eI])bR W qU(w b7,w C a[3],w C av[3]y!ck)ah t dM=bt c){T c==av[0]?eL:(c==av[1]?dA:(c==av[2]?eI:P.cQ));};d(f,3){
aB(c,cH[av[f]])A(dM(c)<=a[f]q aB(c,bv[av[f]])A(dM(c)>=a[f]q}ah bi rO(b7 bu,C ay=14 y J<3 q kr;H el aA(C F=1;F<=J dC F){C iW=ab;A(dL[iW]a0 d(qK,g(ay,cv[iW])){C N=bN[e4[iW][qK]]+1;A(N<1||N>J||N==F||N<aC[iW]||N>a5[iW]a0 C h9=b6;A(dL[h9]a0 d(qL,g(ay,cv[h9])){
C E=bN[e4[h9][qL]]+1 ct<1||E>J||E==F||E==N||E<aC[h9]||E>a5[h9]a0 C fM=X[E];A(F<aC[fM]||F>a5[fM]||dL[fM]a0 C a[3],av[3];S aj;qk(P,F,N,E,a,av,aj)kv qU(P,a,av)){bc eL]=av[0];bc dA]=av[1];bc eI]=av[2];P.g6(aj,eL,eI);dp el cp;goto rp;}}}rp:;iN ha(b7 hG l,W g9=h){
kr;H el t iA=bD){eE){dp el}};t kF=bD hC)->W{A(aG)T bL<0;A(al+bL>a7 q T al>a7||nU(P,aj,b);}ba bQ=0;bQ<4 dC bQ){W f4=h;C rl=(aG||g9)?g(J-1,20):g(J-1,6)ba F=1;F<=J dC F)aM ab v jS){pn=0,aY=0;H aw eH;t iV=bt E y E<1||E>J||E==F||E<aL||E>aH)T;hE F,ks v kF(aj))T;
H K=b*bK hF cT-a6*bL;A(K>aw&&iJ){aw=K;hY=Z;jZ=a1;ja=bn;cB=bK;dh=cT;aY=bL;}};d(B,cv[D])eh[e4[D]ae;iV(M<F?M+1:M);}d(B,c1[D])eh[dx[D]ae;iV(M>F?M-1:M)n hY>0){P.lG(hY,jZ,ja,cB,dh,aY);iA();f4=cp;ex;}}aA(C d3=(aG||g9?1:2);d3<=rl&&F+d3-1<=J;++d3){C N=F+d3-1,O=b6;
W c7=h;t ji=bt E)->W nH||(E>N?E>fX:E<aL)q hE N,ks v kF(aj)||!iJ q l1 iA();ah};A(aG||g9){C b5=(J>250&&d3>5)?2:1,gE=bb fX),ib=j(1,aL);bq(G,F,N)gE=g(gE,a5[bj]+N-G);aR(G,N+1,gE)A(G-d3<aC[bj]){gE=G-1;bZ aA(C E=N+1;E<=gE&&!c7;E+=b5)c7=ji(E);aR(G,F+1,N)ib=j(ib,aC[bj]-(G-F));
eX(G,F-1,ib)A(G+d3>a5[bj]){ib=G+1;bZ aA(C E=F-1;E>=ib&&!c7;E-=b5)c7=ji(E)cR{co<g(cv[D],24)&&!c7;++B)eh[e4[D]ae;c7=ji(M>N?M:fW;}co<g(c1[O],24)&&!c7;++B)eh[dx[O]ae;c7=ji(M<F?M:M-1);aI c7){f4=cp;bZ}}ky aM ab,ic=bb aH);aR(N,F+1,ic)A(aC[b6]<=F){S aj;lH(P,eq;A(kF(aj)&&P.lj(dD){
P.lV(eq;iA();f4=cp;D=ab;ic=bb aH)fU!jS&&(!dd||g9||kK<=0)c4 W aD=rN(P,l,dd?10:(g9?20:14));A(aD){f4=cp;iA();}kK=aD?0:2;bY kK>0)--kK;A((eD>0.45||aG||g9||kM<=0)c4 P.kT();W aD=h;t mz=bD cN y N<=F+1||N>a5[ab]||F<aC[b6]q S aj;nY(P,eq;A(kF(aj)&&P.kJ(dD){P.oH(eq;P.kT();
iA();aD=f4=cp;ah}eF}v aG&&eD>0.45){ky aM ab;d(B,g(24,c1[D]))eh[dx[D]ae;A(M>F+1&&mz(F+1,M))aK;A(M<F-1&&mz(M+1,F))bZ aI!aD||g9||aG)ky aR(N,F+2,J){A(N>a5[ab])aK;mz(dD;}kM=aD?0:5;bY kM>0)--kM v jS&&(dd||mf||g9||kL<=0)c4 W aD=rO(P,l,(dd||mf)?16:10);A(aD){f4=cp;
iA();}kL=aD?0:5;bY kL>0)--kL v f4)bZ T fZ;bi rc(b7,H&b,kp;A(aW){ap w C rP[]={2,3,4,6,8};ei(dG?22:10)bH et{C b5=b8 bb 22),bb dG?160:95)),F;A(am&&f<6&&J>=30){C ay=rP[bG(5)],rk=b8 1,ay-1)*J/ay;F=dJ(rk-b5/2+b8-8,8),1,J-b5+1)cR F=dl-b5+1);H fn=(am&&(f&1))?(f%4==1?0.35:1.5)bJ;
A(nf(P,F,F+b5-1,b,fn,l lA cs{cW jf ba K=1;K<=J;){aq i{};C k=K;bO(k<=J&&!i.du(bc k])&&!dL[bc k]]){i.g2(cU[bc k]]cO;++k n k-1>=K+1)jf.b3(K,k-1);K=(k==K)?K+1:k;}ei g(o(jf),dG?16:6)bH et{t[F,N]=jf[bG(o(jf))];A(dP<8 a0 A(dP>100){F=b8 F,N-80);N=F+80;}
H fn=am?(f%3==0?0.0:(f%3==1?0.35:1.2))bJ;A(nf(P,F,N,b,fn,l lA}iN rd(b7 hG&b,kp;H ac=al>=bX(0.99)?kQ():a6;t pN=bD w cW&aZ,H bP y aZ bB<2)T;A(mc(P,aZ,b,aG?a6:ac,aG,bP,l)||(!aG&&al>=bX(0.90)bH&&mc(P,aZ,b,j(a6*4.0,ac*3.5),h,bP,l)lA};C s=1,r=J;A(kY){C Q=0;aA(t[K,k]:n4)A(k-K+1>Q){
Q=k-K+1;s=K;r=k n Q<10 q}C eB=r-s+1,jL=g(eB/3,aW?(dG?120:70):g(40,j(6,eg/2)));A(jL<2 q t dj=bt G){T aS(iD-1],cq,b)+nQ;};cW aZ;ef O;t n2=bD ef&a,C G,H bP){ec(a,G);aZ aU dr aZ.b3(a[dS,a[dS);pN(aZ,bP);};A(am&&!aG){jO O.b3((ao[cq]*(H)j2+ax[cq]*(H)kd)*(1.0+0.05*aN.jV()),G);
eC(cy(O))v hJ)n2(O,g(eB,jL*2),0.5);bm{bd j(4,eB/3);ef K;d(B,M)K.b3(dj(O[dS),O[dS);n2(K,g(M,b8 10,28)),1.0);aI!aG c4 O aU jO O.b3(dj(G)+nI 0.4),G);n2(O,g(eB,jL*2),1.0)n iO{C N=!bG(3)&&eB>=24?2:1;aZ aU aA(C G=s;G+N-1<=r;G+=N+1)aZ.b3(G,G+N-1)ba B=o(aZ)-1;B>0;
--B)bW(aZ[B],aZ[bG(B+1)]);A(o(aZ)>jL)aZ.gJ(jL);pN(aZ,hJ?1.0 bJ);iN rf(b7 hG&b,kp;t cc=bD w cW&a3 y b1()<l&&rW(P,a3,b,aG,l lA};A(J>=3 c4 C aJ=bb dG?12:10),je=j(2,aJ/2);cW a3 ba F=1;F<=J-aJ+1 bH;F+=je){a3 aU bq(G,F,F+aJ)a3 .b3(G,G);cc(a3)n J>aJ){a3 aU aR(G,J-aJ+1,J)a3 .b3(G,G);
cc(a3);aI J>12 c4 cc(m5(P,1,J,dG?13:12,b,aG,aN,0));cc(m5(P,1,J,12,b,aG,aN,1));t iB=gz(P,b,24);ei g(o(iB),dG?10:4)bH et{aF az={iB[f]};C rU=aW?J:g(120,j(20,eg/2))ba V=0;V<o(az)&&o(az)<12;++V){d(i,2)aM bc az[V]+i],count=i?cv[D]:c1[D];d(B,g(count,10)){
bd i?P.bN[e4[D]ae:P.bN[dx[D]ae-1;A(M&&M<J&&abs(M-iB[f])<=rU&&find(cy(az),M)==az.fw{az.z(M);bZ}aI o(az)<4 a0 eC(cy(az));cc(oR(az.front()+1,az.back(),az));}ei(dG?16:8)bH et{C b5=b8 bb 18),J),F=dl-b5+1);cc(m5(P,F,F+b5-1,dG?b8 11,13):11,b,aG,aN,f%4));}iN iu(b7,W aG,kp;
H el A(!jS&&J>=6 bH y re(P,b,g(l,b1()+(hL)*0.55)l9;A((aW||eg>=60)bH&&rc(P,b,g(l,b1()+(hL)*0.45)l9 n!dd&&J>=10 bH&&(aW||eg>=20)&&rd(P,aG,b,l l9;A(rf(P,aG,b,l l9;T fZ;ak oQ(b7 bu,dz&aN){au af a8,eT[p];cY(af,P.X);t nZ=bt&gA,C&ea,S&E){gA=ea=0;S Y,k;d7 cu=af[G];
eT[F]=G;gA+=j(0,aC[F]-G)+j(0,G-a5[F]);}bI nN eT[D]>=eT[O])++ea;kU(af,aT);};C gA,ea;S E;nZ(gA,ea,E);t jE=bt B,C M,S Z){T(Z>a7?(Z-a7)*a6*100.0 bJ)+B*5.0+M*20.0;};H by=jE(gA,ea,E),cc=b1()ba B=0;!aP;++B y(B&255)==0 dm>=l)aK;H fE=2.0*pow(2.5e-4,g(cG(b1()-cc)/j(1e-4,l-cc)));
C F=dl),N=dl);A((gA||ea)&&bG(4)){ei 8&&F>=aC[af[F]]&&F<=a5[af[F]]et{C G=dl);A(G<aC[af[G]]||G>a5[af[G]])F=G;}N=dJ(b8 aC[af[F]],a5[af[F]]),1,J)n F==N a0 bW(af[F],af[N]);C cJ,dM;S ai;nZ(cJ,dM,ai);H di=jE(cJ,dM,ai);A(di<=by||aN.rL()*fE<by-di){gA=cJ;ea=dM;E=ai;
by=di v gA&&!ea&&dT&&fD(af)){P.ey(af);T;cs bW(af[F],af[N]);}ak mS(b7 bu,dz&aN,H jh=cG H h8=cG W aG=h){H cc=b1(),lq=l-cc;A(lq<=0.002||J<=2)T;bT X=P.X,*bN=P.bN;t jz=bt D){T bN[e4[D][aN.oW(cv[D])]];};t gH=bt D){T bN[dx[D][aN.oW(c1[D])]];};H fF,jY;A(aG){fF=j(cG 0.02*a7/j(1,J));
jY=1e-4 cR{H d0=j(hZ*0.55,kn*0.7),hn=ho(gV);cL cE;ei 350&&cE bB<180 et cu=dl),D=ab,E;A(cv[D]&&(f&1)){E=jz(D)ct<F)++E;bY c1[D]){E=gH(D)ct>F)--E cR E=b8 aL,aH)ct==F||E<aL||E>aH a0 hE F,ks;H hm=ho(dU+bK,P.dW+cT,al+bL)-hn;A(hm<-1e-9&&hm>-0.2)cE.z(-hm)n cE bB>=16){
C a=o(cE)/2;ig(cE fY,cE fY+a,cE.fw;d0=cE[a]*0.55;}d0=dJ(d0,8e-5,0.04);fF=d0*jh*0.68;jY=g(fF*0.4,j(1.5e-7,d0*0.035*h8));}H i1=al>a7?8.0+2.0*f8:1.0+f8,fm=bE mg=0.0;t oO=bD){S a=f1+dU;fm=a>0?log((H)a):-30.0;mg=a>0?1.0/a bJ;};oO();t g1=bD gW)->H{A(aG)T-(H)E;
H Z=(Y-dU)*mg,gC=(mg>0.0&&eP(Z)<0.04)?(fm+Z*(1.0-Z*(0.5-Z/3.0))):gg>0?log((H)gg)):-30.0);T gC-a6*E hF k-(E>a7?i1*(E-a7)*a6 bJ);};H kN=g1(gV),fE=fF,gE=log(jY/fF),lP=0.0;C hU=0,kc=0,m8=0;W jj=aG||lq<=1.0;S aY=al;au cw a8;A(aG)cY(cw,X);ap H ia[1025];
A(ia[1]==0.0)dv(a,1024)ia[a]=log(a/1024.0);t lw=bD hC)->W{H i=g1(dU+bK,P.dW+cT,al+bL)-kN;A(i>=0.0)ah A(i<-12.0*fE q aO Z=aN.hg();C a=(C)(Z>>54);H a4=(Z&0xFFFFFFFFULL)*2.3283064365386963e-10;T(a?ia[a]+a4*(ia[a+1]-ia[a]):log((a4+1e-12)/1024.0))*fE<i;};t lp=bD y!jj)++m8;
A(aG){kN=-(H)al;A(al<aY){aY=al;cY(cw,X);cs{oO();kN=g1(gV);}dp};t hf=bD eN)nH||(E>N?E>a5[b6]:E<aC[ab]))T;hE N,ks;A(lw(aj)&&iJ){l1 lp(b0;W fM=!jS;C eS=350,e3=gt>=j(3,J/25)?600:900,j9=960,nn=j9+(eD>0.65?240:(eD>0.35?80:0));C r5=nn+(fM&&!dd?330:0);S ch=dU;C fL=o(iT);
t mI=bD){T pl);};t ny=bt D,C&s,C&r){s=aL;r=aH;A(ck&&fo){aB(c,bv[D])s=j(s,cQ+1);l2 r=g(r,cQ-1 b0;aF cz=fM?gz(P,dF(dU),44):aF{};aA(aO B=0;;++B y!jj)++kc;A(aG&&al<=a7)aK v aG&&(B&63)==0){lP+=al>a7;++hU n(B&4095)==0){H dj=b1();A(dj>=l)aK;
H br=(dj-cc)/lq v jj&&kc>=16384 y br<0.08&&m8<kc*0.06&&fF<0.04){fF=g(0.04,fF*1.65);gE=log(jY/fF)cR jj=m;kc=m8=0;}fE=fF*exp(gE*br)v aG&&hU>0){H ca=lP/hU;lP=0.0;hU=0;A(br>0.88?(ca>0.0||al>a7):ca>0.3)i1=g(1e6,i1*(br>0.88?1.6:1.25));bm A(ca<0.08&&al>=bX(0.97))i1=j(0.25,i1*0.85);
kN=g1(gV)n fM&&(B&16383)==0)cz=gz(P,dF(dU),44)v aG&&(B&65535)==0&&llabs(dU-ch)>j(5000LL,(f1+ch)/25)){ch=dU;i4(dF(dU)b0 C Q=bG(r5);A(Q<eS)cu=mI(),D=ab,s,r,E;ny(D,s,r);A(s>=r a0 A nF[D])){A nD[D]){E=jz(D)ct<F)++E cR{E=gH(D)ct>F)--E n E<s||E>r)E=b8 s,r)cR{C i=hJ?J:bb j(8,eg/2));
E=b8 j(s,F-i),g(r,F+i));}hf(F,F,E);bY Q<e3)cu,N,E=-1,e=bG(100),K=o(cz)v aW&&!aG&&e>=48){C aD=b8 2,bb 4<<bG(4))),M=dl-aD+1);hf(M,b8 M,M+aD-2),M+aD-1);ex;bY fM&&K&&e<28){C G=cz[bG(g(K,18))],Z=bj v c1[Z]a0 bd gH(Z);A(M>G+1){F=G+1;N=M-1;bY M<G){C a=K>=2&&!hJ?cz[bG(K)]:b8 M,G-1);
F=M;N=(a>=M&&a<G)?a:b8 M,G-1);E=G cR ex;bY K>=3&&e<60){ev bG(100)<70?g(K,18):K,Z=cz[bG(x)],a1=cz[bG(x)];A(Z==a1 a0 A(Z>a1)bW(Z,a1);F=Z+1;N=a1 cR{C Z=bG(100),x=b8 2,j(2,g(J-1,Z<45?5:(Z<78?20:j(2,J/3)))));F=dl-x+1);N=F+x-1;}C D=ab,O=b6 ct<1){A nF[O])){A nD[O]){
bd jz(D);E=M>N?M:M+1 cR{bd gH(O);E=M<F?M:M-1;cs E=(K&&!hJ)?cz[bG(K)]:b8 aL,fX);}hf(F,N,E);bY Q<j9)cu=mI(),D=ab,s,r;ny(D,s,r);A(s>=r a0 C N=(!bG(5)&&F<r)?F+1:(nF[D]))?(nD[D])?jz(D)+1:gH(D)-1):b8 s,r));A(N<s||N>r||N==F a0 A(F>N)bW(dD;A(N>a5[ab]||F<aC[b6]a0 S aj;
lH(P,eq;A(lw(aj)&&P.lj(dD){P.lV(eq;lp();}bY Q<nn)cu=mI();A(F>=J a0 ev bb a5[ab]);A(x<=F a0 C N=(fM&&eD>0.45&&bG(100)<70&&F>1&&c1[d9])?gH(d9):b8 F+1,hJ?g(x,F+j(4,g(60,eg))):x);A(N<=F||N>x||F<aC[b6]a0 S aj;nY(P,eq;A(lw(aj)&&P.kJ(dD){P.oH(eq;lp();cs{
C Z=dl-1)v c1[X[Z]]a0 C a1=gH(X[Z])-1;A(a1==Z||!a1||!c1[X[a1]]a0 C bn=gH(X[a1])-1;A(Z<a1 y bn>a1)hf(Z+1,a1,bn);bm A(bn<Z)hf(bn+1,Z,a1);bY a1<bn&&bn<Z)hf(a1+1,bn,Z);aI aG y al>aY)P.ey(cw);bY aP&&e1>=bX(0.94))f8=dJ(0.5*f8+0.5*i1,bE 200.0);bm f8*=0.5;ak rJ(b7 bu,dz&aN){
eE)T;ha(P,m,f0(l,0.14),m);eE)T;iu(P,m,f0(l,0.14),aN,m);eE)T;mS(P,l,aN,cG cG m);eE){dp T n iO ha(P,m,l,m);ak r9(b7,dz&aN,C m6 y J<8||m6<=0)T;A(aW&&eD>0.5&&J>=16&&bG(3)!=0){C eZ=b8 2,J/3),c0=b8 eZ+2,2*J/3),pJ=b8 c0+2,J-2);au a9 a8;kt;C a=1;
dv(G,eZ)lD aR(G,pJ+1,J)lD aR(G,c0+1,pJ)lD aR(G,eZ+1,c0)lD S cE,di,ai dB;df(a9,cE,di,ai,a2);A(a2&&ai<=bX(1.04)){P.ey(a9);dp T;}}C lU=0,fL=o(iT);S p5=bX(1.04);ei m6*14&&lU<m6 et{S aj v dd&&!hJ){
C gB=b8 1,g(j(1,J/6),30)),F=dl-gB+1),N=F+gB-1,E=b8 aC[P.ab],a5[P.b6])ct>=F&&E<=N a0 hE N,E,ek);A(iJ){jW(P,ek,aj);A(al+bL<=p5){l1 dp++lU;}cs cu=pl-1);C D=P.ab,r=bb aH);A(ck)l2 A(P.cQ-1<r)r=P.cQ-1;A(F>=J||dL[D]||r<=F a0 C N=b8 F+1,r);A(dL[P.b6]a0 A(P.lj(dD){
lH(P,eq;A(al+bL<=p5){P.lV(eq;dp++lU;}}}}ak i2(bT X){ap char bV[1<<16];char*M=bV;d7{A(G>1)*M++ =' ';C O=bj+1,iU=0;char f[8];bO(O){f[iU++]=(char)('0'+O%10);O/=10;}bO(iU)*M++ =f[--iU];}*M++ ='\n';fwrite(bV,1,(size_t)(M-bV),stdout);}dI gi{gv X;S jT,E=0 dB=h,fK=h;
bk az=-1;C cg=0;};dI o6{H fH,qY;};dI o5{H fH;bT ro;};H nX hQ,C,bM*M){C Q=*(bT)M;T Q==0?-(H)aH*1e6-gb:Q==1?(H)aL*1e6+gb:Q==2?-(H)gb:Q==3?(H)gb:Q==4?-(H)gu[D]:(H)gu[D];}H qh hQ br,C G,bM*M){w t&E=*(w o6*)M;T(br<J?aS(br,D,E.fH)bJ)-E.qY*0.002*gu[D]/J+(aH-G<5?1e-4/j(1,aH-G+1)bJ);
}H qf hQ br,C,bM*M){w t&E=*(w o5*)M;T((br<J&&E.ro[br]==D)?10.0 bJ)+(br<J?aS(br,D,E.fH)bJ)-0.0004*(am?(H)gu[D]:0.5*(aL+aH))/J;}H qi hQ,C,bM*M){T-gu[D]+((dz*)M)->jV()*100.0;ak lF(ft,bT F,C cg){gi K;cY(K.X bC,F);K.cg=cg;df(K.X bC,l4,K.a2)v K.a2)T;K.fK=K.dT;A(K.fK){
K.az=e6(l4);ke(K.X bC,l4);}aE.z(cn(K))bR W qX(w gi&F,w gi&N){T F.fK!=N.fK?F.fK>N.fK:(F.fK?F.az>N.az:F.E<N.E);ak m4(ft){bq(B,1,o(aE)){gi G=cn(aE aV;C V=B;bO(V>0&&qX(G,aE[V-1])){aE[V]=cn(aE[V-1]);--V;}aE[V]=cn(G);}ak ol(ft,bT a9,dQ l,C cg,C fh,W qI){S aT dB;
df(a9,hS;A(a2){gX,cg);T;}au aX a8,bQ[p],dM[p];A(ck){H ac=am?(qI?a6*3.0:a6)bJ;d(i,2){cY(aX,a9);d7 bQ[aX[G]]=G;C K=i?-1:1;as aM ed[i?J-1-B:B],Q=i?J+1:0,M=bQ[D];aB(c,(i?cH[D]:bv[D]))Q=i?g(Q,bQ[c]):j(Q,bQ[c]);A(i?(M>Q):(M<Q)){C N=Q,e=i?j(1,aL):bb aH);H aw eH;
S eb=0,cm=0 ba a=M+K;i?(a>=e):(a<=e);a+=K){C c=aX[a];eb+=ao[c];cm+=ax[c];A(i?(a<=Q):(a>=Q)){C Z=i?aX[a-1]:c,a1=i?c:aX[a+1];S bL=i?(ad*cm-at*eb):(at*eb-ad*cm);H bg=aS(Z,D,b)+aS(D,a1,b)-aS(Z,a1,b)-ac*bL;A(bg>aw){aw=bg;N=a;}}}aA(C G=M;G!=N;G+=K){aX[G]=aX[G+K];
bQ[aX[G]]=G;}aX[N]=D;bQ[D]=N;}}df(aX,hS;A(a2 y E>a7&&am)k3(aX);lF(aE,aX,cg)fU fh>0){fj(dM,dM+J,-1);bq(G,1,J)A(!ee[a9[G]][a9[ds])dM[a9[G]]=a9[ds;o5 hi{b,dM};A(j8(aX,m,qf,&hi,fh,l))lF(aE,aX,cg b0 bU S mQ(ft,w aF&fc,H b,C cg bu,cL*rv fS,cL*rw fS y fv)T-1;
aF jx v lf(fc,b,bE jx,l,-1,-1,rv,rw))T-1;S Y=0;co+1<J;++B)Y+=bf[jx ae[jx[c2];au a9 a8;kt;as a9[c2=jx[B];A(aW){lc(a9);gX,cg);A(eD>0.7){gK(a9+1,a9+J+1);lc(a9);gX,cg+100);cs ol(aE,a9,b,l,cg,40,h);T Y;ak q4(ft,w cx&hq,dQ l,C cg,H fn y fv)T;au a9 a8;kt;bd 1;g0 Y:hq){
aF K;C k=M>1?a9[M-1]:-1;A(o(Y)<=1||!lf(Y,b,fn,K,l,k,-1))K=Y;aB(D,K)a9[M++]=D n M==J+1)ol(aE,a9,b,l,cg,(!fo||!ck)?32:0,m);ak oV(ft,dQ l,w cL&c5,w cL&d2){W ov=(o(c5)>=J&&o(d2)>=J);ap W ca[p];C mu=0;as{ca[B]=((ax[B]*kd+ao[B]*j2)*a6<0.02);mu+=ca[B];}cL nh=c5,ni=d2;
t k4=bD cx gm,H ac,C cg,H fn,W r0=h y!ov||gm bB<2||fv)T;au i9[p];S cC[32],bo[32],bl[32],cm[32];H q3[32],hs[32],e8[32],h4[32]ba c6=0;c6<4 dC c6){C bz=o(gm);A(bz<2||bz>32)aK;d(E,bz){cC[E]=bo[E]=0;aB(D,gm[E]){i9[D]=E;cC[E]+=ad;bo[E]+=at;}}bl[0]=cm[bz-1]=0;
bq(E,1,bz)bl[E]=bl[E-1]+cC[E-1];eX(E,bz-2,0)cm[E]=cm[E+1]+bo[E+1];W jb=(c6==0&&mu>0&&mu<J/2);cx pD(bz);C c7=0;bI{d(E,bz)hK=hs[E]=e8[E]=h4[E]eH;gZ A(O!=D&&(!jb||!ca[O])){C E=i9[O];H hB=aS(O,D,b)+nh[O],km=aS(D,O,b)+ni[O];A(hB>hK){hs[E]=hK;hK=hB;bY hB>hs[E])hs[E]=hB;
A(km>e8[E]){h4[E]=e8[E];e8[E]=km;bY km>h4[E])h4[E]=km;}C aY=i9[D];H aw eH;d(E,bz)A(hK>-1e29){S rs=cC[E]-(i9[D]==E?ad:0),X=bo[E]-(i9[D]==E?at:0);H qw=(r0&&hs[E]>-1e29)?(0.5*(hK+hs[E]+e8[E]+h4[E])):(hK+e8[E]);H bg=qw-ac*a6*(at*(bl[E]+(rs>>1))+ad*(cm[E]+(X>>1)));
A(bg>aw){aw=bg;aY=E;}}c7+=(aY!=i9[D]);pD[aY]fR}gm aU aA(t&Y:pD)A(!Y cF)gm.z(cn(Y))v c7)aK n gm bB>=2)hR gm,b,l,cg,fn);};cx a3;co<J;){C V=B+1;bO(V<J&&ao[bh ae*ax[bh c3==ao[bh c3*ax[bh ae)++V;a3 .b3(bh+B,bh+V);B=V n a3 bB>=2&&a3 bB<=32){hR a3,b,l,31,0.0);
A(a3 bB<=16 y ov c4 C K=J+1;cL Q(K*K,0.0),hk,hl;aF e;as{Q[B*K+B]=1e18;d(V,J)A(B!=V)Q[V*K+B]=-aS(B,V,b);}Q[J*K+J]=1e18;A(jJ(K,K,Q,e,l,&hk,&hl))as{nh[iH c5[B]+hl aV;ni[iH d2[B]+hk aV;}}k4(a3,cG 30,bE h);k4(a3,cG 130,bE m b0 aA(C ay:{2,3,4,6,8,12,16})A(ay*3<=J c4 cx cB;
d(B,ay)cB.b3(bh+B*J/ay,bh+(B+1)*J/ay);hR cB,b,l,32+ay,0.25);A(ay<=3 bH)hR cB,b,l,160+ay,1.8);A((ay==2&&ix<bX(0.75))||(ay>=3&&ay<=8)){k4(cB,cG 140+ay,0.35,h);A(ay<=6)k4(cB,2.2,150+ay,0.6,h)n ay==8)aA(C a4=0;a4<3 dC a4){H db=(a4==0?0.005:(a4==1?0.02:0.06))*a7;
cx g4;co<J;){aF Y;S nd=0,ou=0,iq=0;bO(B<J)aM bh[B];S gT=ad*ou-at*nd v Y cF&&iq+gT>db)aK;iq+=gT;nd+=ad;ou+=at;Y fR++B;}g4 .z(cn(Y))n g4 bB>=2&&g4 bB<=40)hR g4,b,l,170+a4,0.4 b0 ak rA(ft,H&b bu){aF fc(J);iota(cy(fc),0);cL c5,d2,jk,kb;S gy=mQ(aE,fc,b,20,l,&c5,&d2);
A(gy>=0&&b*(f1+gy)<0.94 c4 H s=b,r=g(b*25.0,dF(gy));bk c9=aP?cX:-1.0L;co<(aW?7:4)&&r>s*(aW?1.015:1.05)bH;++B){H Q=iE;S Y=mQ(aE,fc,Q,29,l,&jk,&kb);A(Y<0)aK;(Q*gg)<1.0?s:r)=Q eK&&cX>c9){c9=cX;c5=jk;d2=kb;}}b=iE;A(aW bH&&mQ(aE,fc,b,29,l,&jk,&kb)>=0){c5=cn(jk);
d2=cn(kb);aI aW&&am&&J>=20)oV(aE,b,l,c5,d2)v aW c4 t iV=bD w cx&hq,C jh y hq bB<2||fv)T;bd 1,bP=0;g0 Y:hq){C K=o(Y),r=M+K-1;bP=j(bP,K);aB(D,Y)A(aL>r||aH<M)T;M=r+1 n M!=J+1||bP<4)T;hR hq,b,l,jh,am?0.25 bJ);A(am&&bP>=24 c4 cx a3;W b5=h;g0 Y:hq){C K=o(Y);W md=(K>=24);
A(md&&ck){aq i{};aB(D,Y)i.g2(cU[D]cO;aB(D,Y)A(i fQ){md=h;aK;aI!md){a3 .z(Y);ex;}b5=m;t F=Y;eC(F bC,F bC+K,iS);a3 .b3(F fY,F fY+K/2);a3 .b3(F fY+K/2,F.fw n b5)hR a3,b,l,jh+2,0.35 b0;C ow=0 v fo){au fI a8,fJ a8;dg(fI,0,fT hD;dg(fJ,0,fT hD;as{++fI[aC ae;++fJ[a5 ae;
}d7{fI[G]+=fI[cP;fJ[G]+=fJ[cP;}cx jH;C ea=0;d7 A(fI[G]==G&&fJ[G]==G){aF N;as A(aC[B]>ea&&a5[B]<=G)N.z(B);jH.z(cn(N));ea=G n jH bB>=2&&jH bB<=40){ow=o(jH);iV(jH,50);aI ck c4 C Q=*max_element(g8,g8+J);A(Q>=1&&Q<=30&&Q+1!=ow){cx fm(Q+1);as fm[g8 ae.z(B);iV(fm,56);
aI am&&J>=20&&j3<=J&&fo&&!cl bH)oV(aE,b,f0(l,0.22),c5,d2 b0 W i0(bT h6,bT hx,H b);bU bM rB(ft,H b,W c6,dz&aN){au a9 a8,eR a8;H l=dR*0.56,eY<=64?g(0.95,dH*0.25):g(1.32,dH*0.34));W qd=(!aW&&(c6||(am&&eY<=64)))||(aW&&c6&&am);A(qd c4 H cw=aP?eo:b,mj=0.02;S jT,E=0;
W kj=h;C qT=j(512,96000000/j(1,J*36));t hW=bD H gR,H ac,C qS,W h0,C qy,H rh,C qx,W ff,C*pI fS y fv q W D=h;H o1=0.0 v lN(gR,2.0e-6,ac,g(qS,qT),h0,a9,aT,l,&D,rh,qx,ff,&o1)q mj=j(0.008,o1)ct>a7&&am){k3(a9)dB;df(a9,hS;}gX,qy);kj=D;A(pI)cY(pI,a9);ah};A(eY<=64){
C go=dJ(450000/j(1,J*j(8,eY)),220,900);H mo=(c6&&am)?0.5 bJ,ms=am?a6 bJ;C j6=c6?2:0;t kD=bD H F){T c6?F bJ;};W f9=hW(kD(cw),ms,go,m,70,mo,c6?1:0,h,eR);H gs=mj eK)cw=eo;C fe=go v kj c4 fe=dJ((C)(go*((hL)*0.45/gs)),go+120,eY<=40?18000:4000);
f9=hW(kD(cw),ms,fe,m,71,mo,j6,h,eR)||f9 eK)cw=eo n f9&&kj&&dT c4 H kE=dF(Y);W qJ=(a7==eV);co<(c6?3:1)bH;++B y!hW(kD(kE),a6,j(3000,fe),qJ,73+B,bE 0,h)||!kj||E>a7)aK v c6){i3=m;bZ H cV=dF(Y);A(eP(cV-kE)<=kE*1e-7){i3=m;bZ kE=cV;
aI!i3 c4 C lh=dJ((C)(go*((hL)*0.85/gs)),220,g(fe,2400));A(hW(kD(cw),ms,lh,m,72,mo,j6,m)&&f9)i0(eR,a9,cw);A(am&&c6 c4 gf a6*3.0,g(1100,go*2),m,76,cG 2,h)eK&&e1>=bX(0.96)bH)gf a6*10.0,g(900,go*2),m,77,cG 2,h);}cs{H qj=l;l=f0(l,0.52);W p6=!aW&&hW(b,bE 1400,m,78,bE-1,h);
l=qj;C gn=aW?180:(cl?320:(eY<=120?640:380));H rD=mY>bX(0.95)?5.0:(mY>bX(0.85)?2.0:1.0);H jp=am?(cl?a6*rD:a6)bJ,rg=am?(cl?0.0:0.75)bJ;bk cb=aP?cX:-1.0L;W f9=gf jp,gn,m,70,rg,cl?0:1,h,eR);H gs=mj;S p4=E;
W ra=f9&&cb>0.0L&&(aW?(E>a7||e6(aT)<cb*0.992L):((!cl||p6)&&dT&&e6(aT)<cb*0.975L))eK)cw=eo v ra c4 H e=hL;C nW=(C)(gn*(e*0.45/gs)),ie=(C)(gn*(e*0.80/gs)),fe=gn,j6=cl?0:2;H pC=cl?((!f9||p4>a7)?jp*1.8:j(a6,jp*(p4<bX(0.995)?0.65:0.80))):jp;H pB=am?(cl?0.0:1.0)bJ;
A(nW>=gn+60||(cl&&ie>=220)){fe=dJ(nW,g(ie,cl?220:gn+60),g(ie,cl?1400:2200));f9=gf pC,fe,m,71,pB,j6,h,eR)||f9 eK)cw=eo;}H gI=hL;A(gI>=gs*0.40){C lh=dJ((C)(gn*(gI*0.85/gs)),180,g(fe,cl?1100:1600));
A(gf pC,lh,m,72,pB,j6,m)&&f9)i0(eR,a9,cw)n am&&!cl&&aP&&e1>=bX(0.96)bH)gf a6*3.5,g(1000,fe),m,76,cG 2,h);A(dd&&aP&&am&&!p6){l=dR*0.64,1.05)dB=gf 2*a6,800,m,79,cG 2,m,eR);A(gf 2*a6,720,m,79,cG 2,h)&&a2)i0(eR,a9,cw b0 aI aE cF){gi K;K.X[0]=K.X[J+1]=J;as K.X[c2=ed[B];
df(K.X bC,l4,K.a2);aE.z(cn(K));}m4(aE)v aP){oY(m,dR*0.52,0.15));lk();A(ck)nt(dR*0.56,0.12));H fq=dR*0.62,0.22)ba a=0;a<3 dm<fq;++a){C Q=a==0?4:(a==1?2:5);A(j8(a9,a<2,nX,&Q,128,fq))gX,80+a);}m4(aE)ba e=0;!aP dm<dH*0.90;++e){C ht=g(e,o(aE)-1);
l8 aE[ht].X bC)v aE[ht].a2)oQ(P,dR*0.94,0.6),aN);bm{rJ(P,dR*0.90,0.45),aN);eE&&fD(P.X))aK;A(e>=2&&!aP)oQ(P,dR*0.94,0.6),aN)n e>=6&&!aP dm<dH*0.88&&j8(a9,m,qi,&aN,32,dR*0.90,0.08))){gX,85+e);m4(aE)fU aP&&am&&e1>=bX(0.988)){H aw=bE hn=ho(fa,lb,0);g0 aa:aE)A(!aa.fK&&aa.a2&&aa.E>e1){
H nu=(aa.E-e1)*a6,hm=ho(aa.Y,aa.k,0)-hn;A(nu>1e-4&&hm>0.0)aw=j(aw,hm/nu);}f8=dJ(aw-cG bE 40.0);A(e1>=bX(0.995))f8=j(f8,3.0);}bi i0(bT h6,bT hx,H b){au g7 a8,ma[p][2],fC[p][2],a9 a8;ap S cB[p][2],dh[p][2],aY[p][2];ap int8_t oT[p][2],b9[p];C Q=0,i=0;g7[0]=0;
aO pW=0,pX=0,hd=0,ot=0;d7{pW^=ko[h6[G]];pX^=ko[hx[G]];hd+=n8[h6[G]];ot+=n8[hx[G]];A(pW==pX&&hd==ot)g7[++Q]=G n Q<2 q S pT=i7;d(B,Q){C s=g7[B]+1,r=g7[c2;jO A(h6[G]!=hx[G]){++i;bZ d(E,2){bT a=E?hx:h6;S Z=pT,aa=0,jT;jO aM a[G];aa+=at*Z+i8[D]*ad;Z+=ad;A(G<r){
Y+=bf[D][a[ds];k+=bw[D][a[ds];}}cB[eG=Y;dh[eG=k;aY[eG=aa;ma[eG=a[s];fC[eG=a[r];}jO pT+=ao[h6[G]]n i<2 q kt;W fZ=h;bk c9=aP?cX:-1.0L;t mM=bD H ac,S&c8,W&e9)->W{t iz=bt B,C E){T b*cB[eG hF dh[eG-ac*aY[eG;};H ar[2]={iz(0,0),iz(0,1)};bq(B,1,Q){H b4[2];d(E,2){
H iY=ar[0]+aS(fC[B-1][0],ma[eG,b),iZ=ar[1]+aS(fC[B-1][1],ma[eG,b);oT[eG=iZ>iY;b4[E]=j(iY,iZ)+iz(B,E);}ar[0]=b4[0];ar[1]=b4[1];}C E=ar[1]>ar[0],dy=0;eX(B,Q-1,0){b9[B]=(int8_t)E;dy|=1<<E;A(B)E=oT[eG n dy!=3){c8=0;e9=h;eF}d(B,Q)hv(a9+g7[B]+1,(b9[B]?hx:h6)+g7[B]+1,fT*(g7[c2-g7 aV);
S Y,k dB;df(a9,Y,k,c8,a2);e9=a2&&c8<=a7;A(e9){ke(a9,Y,k,c8);bk M=e6(Y,k,c8);A(M>c9){c9=M;cp;}}T a2;};S c8=0;W e9=h;A(mM(a6,c8,e9)&&!e9&&c8>a7){H s=a6,r=a6*2.5 ba K=0;K<10&&!e9;++K){mM(r,c8,e9)v e9){s=r;r*=3.0;aI e9)d(K,6){H h2=iE;mM(h2,c8,e9);(e9?r:s)=h2;
}}T fZ;ak rI(C jw bu){gv ok=lE,d4,s,r,og;C of=jw<2?13:22;W ir=jw&1;d7 aM ok[G];og[D]=ir?J+1-G:G;s[D]=aL;r[D]=aH;aL=j(aL,G-of);aH=g(aH,G+of);}S aT;H gR=eo;
H ac=ir&&e1>bX(0.99)?g(kQ(),5*a6):a6 dB=lN(gR,2e-6,ac,jw<2?480:300,h,d4 bC,aT,l,nullptr,bE 0,ir,nullptr,og bC,hZ*(jw<2?0.12:0.23));bI{aL=s[D];aH=r[D]n a2)i0(d4 bC,ok bC,gR);ak rC(ft,H b,W c6,dz&aN y c6)i4(aP?eo:b);C d0=(!aE cF&&aE[0].fK)?aE[0].cg:0;bs<gv>gN eK)gN.z(lE);
g0 aa:aE y!aa.fK&&aP)ex dB=m;g0 K:gN){C i=0;d7 i+=(K[G]!=aa.bj);A(i<j(4,J/10)){a2=h;aK;aI a2){gN.z(aa.X);A(gN bB>=4)aK;aI gN cF)gN.z(aE[0].X);bs<pair<bk,gv>>bp;t k5=bD w b7 y al>a7)T;H F=dF(dU);g0 k:bp)i0(P.X,k.dX bC,F);bk az=e6(gV);C h2=j(6,J/15),fI=-1,bx=J+1,fO=-1;
d(B,o(bp)){C i=0;d7 i+=(bp[dS[G]!=cq);A(i<bx){bx=i;fI=B n fO<0||bp[B].cZ<bp[fO].cZ)fO=B;}t dy=bD){gv Z;cY(Z bC,P.X);T make_pair(az,Z);};A(bx<h2 y fI>=0&&az>bp[fI].cZ+1e-12L)bp[fI]=dy();bY o(bp)<6)bp.z(dy());bm A(fO>=0&&az>bp[fO].cZ+1e-12L)bp[fO]=dy();};H l=dR*0.54,0.24);
co<o(gN)bH;++B){H K=f0(l,B?0.045:0.12);l8 gN[B]bC);eE){ha(P,h,b1()+(K-b1())*0.55,h);iu(P,h,K,aN,h);k5(P);aI aP&&c6)i4(eo);W lW=((d0>=20&&d0<60)||(d0>=120&&d0<180))&&aW&&!am&&eD<=0.70;W mU=(eV>=bX(0.997))||(gt>J/2)eK&&((!lW&&!dd&&!mU)||eD>0.65)dm<dH*0.72){
W aD=(eD>0.65);H D=aD?g(1.57,(dH-b1())*0.75):g(2.38,(dH-b1())*0.81);A(D>0.04){l8 dE);mS(P,b1()+D,aN,aD?0.65:0.55,aD?0.15:1.5);A(al>a7&&al<=bX(1.04)){k3(P.X);P.mN();}eE dm<dH-0.05){ha(P,h,dR-0.04,0.08),h);
k5(P)n c6)i4(eo b0 H oL=(lW||mU)?0.06:(dd?0.16:0.22),cf=(lW||mU)?0.12:(dd?0.28:0.45);l=dH-0.01;iQ af;hH aP?dE:aE[0].X bC);S fm=fa;bk jl=cX;C a3=0,eA=0;H n1[]={0.30,0.70,1.35};C iU[]={0,3,7};bO(iO{++eA;A(c6&&aP&&J>=40 dm+0.14<l y!aW&&eY>25&&eA%4==2&&eA<16)rI(eA/4,f0(l,0.26));
A(eg>=50&&eA%5==1&&eA<18&&(aW||eA>1)){hH dE);qt{af,eo,f0(l,0.065)}.rM(b0 H gC=hL;A(gC<0.012)aK;H K=g(0.24,gC),iw=b1()+K;A(a3>=2&&eA%3==2&&bp bB>=2){aF Y;d(B,o(bp))A(!aP||bp[B].cZ>=cX*0.985L)Y.z(B);A(Y bB>=2)hH bp[Y[bG(o(Y))]].dX bC);bm A(aP)hH dE);bY aP)hH dE);
C G=(eA-1)%3,bQ=iU[G]+(a3>=3?g(10,a3):0);A(bQ>0&&eA>1)r9(af,aN,g(bQ,j(4,g(20,J/8))));H gx=(a3>=3&&eA%3==0)?j(cf,0.42):cf;bk fq=cX;A(gx>0.04)mS(af,b1()+K*gx,aN,n1[G],0.25);W oN=aP&&cX>fq+1e-12L;fq=cX;A(af.dt>a7&&af.dt<=bX(1.04)){k3(af.X);af.mN()n af.dt<=a7 dm<iw){
ha(af,h,b1()+(iw-b1())*0.50,a3>=2||eA==1);iu(af,h,iw,aN,m);k5(af);bY aP dm<iw){hH dE);iu(af,h,iw,aN,m);k5(af);}W hB=aP&&cX>fq+1e-12L;A(oN||(gx>=0.12&&hB&&bQ>0))cf=g(0.65,cf*1.25+0.06);bm A(gx>0.04)cf=j(oL,cf*0.78);A(hB&&!oN&&!bQ)cf=j(oL,cf*0.88)eK&&cX>jl+1e-12L){
jl=cX;a3=0;A(c6&&llabs(fa-fm)>j(2000LL,(f1+fm)/50)){fm=fa;i4(eo);cs{++a3 eK c4 hH dE);ha(af,h,f0(l,0.05),a3%2==0);iu(af,h,f0(l,0.06),aN,m);A(cX>jl+1e-12L){jl=cX;a3=0;aI a3>=8)a3=0;}}au a9 a8;A(aW&&aP){cY(a9,dE);lc(a9);fD(a9)n aP){S aT dB v df(dE,hS){aP=h;
g0 aa:aE)A(fD(aa.X bC))bZ}}}C main(){using namespace rS;o8=ls::now();ap qs eO;J=(C)er;A(J<=0)T 0;i7=er;a7=er;hT=(J+63)>>6;a6=1.0/a7;as{oA[B]=eO.mq();ao[B]=er;ax[B]=er;i8[B]=er;f1+=oA[B];lr+=ax[B]*i7+i8[B]*ao[B];kd+=ao[B];j2+=ax[B];}lv=f1+100000LL*(J-1);as d(V,J)bf[em=eO.mq();
as d(V,J)bw[em=(f5)eO.mq();j3=(C)er;mE.gJ(j3);d(B,j3)aM(C)er-1,O=(C)er-1;mE[B]={D,O};cH[jN;bv[O]fR}as{mC[B]=aC[B]=(C)er;mD[B]=a5[B]=(C)er n J==1){C M[3]={1,0,1};i2(M);T 0 n J==2){C eZ[4]={2,0,1,2},c0[4]={2,1,0,2};fD(eZ);fD(c0);i2(aP?dE:eZ);T 0;}
dz aN(0x2291A20261217ULL^(aO)(J*1000003+j3)^(aO)a7);as{ko[B]=aN.hg();n8[B]=aN.hg();}iota(bh,bh+J,0);eC(bh,bh+J,iS);S mO=0;{S hi=i7,oh=i7;ix=0;as aM bh[B],O=bh[J-1-B];gb=B;ix+=at*hi+i8[D]*ad;hi+=ad;mO+=ge*oh+i8[O]*fz;oh+=fz;}}am=((mO-ix)*a6>0.002)||(mO>a7);
oY(h,g(dH*0.08,0.25));lk();S pM=0;as pM+=a5[B]-aC[B]+1;eg=(C)(pM/J);mf=(eg<=j(12,J/5));eY=0;d7{C E=0;as A(aC[B]<=G&&a5[B]>=G)++E;eY=j(eY,E);}fo=m;co<J&&fo;++B)A(mC[B]>1||mD[B]<J)fo=h;aW=!ck&&fo;H p0=1.0/j(cG(H)(f1+50000LL*(J-1)));{H oq=0,os=0,oJ=0,f7=1e30,bP eH;
C dc=0,je=J>200?2:1;co<J;B+=je)aA(C V=B+1;V<J;V+=je){H F=aS(B,V,p0),N=aS(V,B,p0);oq+=F+N;os+=F*F+N*N;oJ+=eP(F-N);f7=g({f7,F,N});bP=j({bP,F,N});dc+=2 n dc){H Q=oq/dc,kA=sqrt(j(bE os/dc-Q*Q));kn=kA>1e-12?kA:(bP-f7);eD=kA>1e-12?dJ(1.0-(oJ/(dc/2))/(1.5*kA),bE 1.0)bJ;
}}W fi=(kn>1e-12)v fi){co<J&&!fi;++B)d(V,J)A(B!=V&&(bf[em||bw[em)){fi=m;aK;aI J<=18||eY<=14){rT(qF,g(dH*0.50,1.5))eK&&i3){i2(dE);T 0;aI ck)nt(dR*0.20,0.35));bm as gu[B]=hX[B];bs<gi>aE;C a9 a8;H l=dR*0.22,0.30);hv(gj,ck?ed bC:bh,fT*J);S aY=1LL<<62;
d(B,6)A((B<4||ck)&&(B<2||iO&&j8(a9,!(B&1),nX,&B,B<2?0:64,l)){gX,B+1)v aE cF&&aE.back().E<aY){aY=aE.back().E;hv(gj,a9+1,fT*J);aI!aW&&am)nl();A(fi)qW();S gG=0;as{kZ Q=0;d(V,J)A(!ee[em)Q=j(Q,bf[em);gG+=Q;}H b=dF(gG);A(fi){i4(b);H qZ[]={bE 0.25,cG 4.0,16.0};co<(am?5:2)dm<dH*0.22;
++B){o6 E{b,qZ[B]};A(j8(a9,m,qh,&E,32,dH*0.25))gX,10+B);aI!fi&&aP&&e1<=eV){i2(dE);T 0;}l=dR*0.30,0.50);A(fi bH)rA(aE,b,l);rB(aE,b,fi,aN)eK&&i3){i2(dE);T 0;}rC(aE,b,fi,aN);i2(aP?dE:aE[0].X bC);T 0;}
