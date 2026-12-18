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
#define n true
#define g min
#define aA for
#define j max
#define v const
#define t auto
#define bm else
#define bM void
#define z push_back
#define aq static
#define aK break
#define ex continue
#define dV inline
#define po data
#define nM clear
#define iO long
#define br vector
#define dY second
#define b3 emplace_back
#define pr size
#define bO while
#define bW swap
#define g0 sizeof
#define nO begin
#define pq empty
#define cX first
#define f2 reserve
#define ps move
#define dg memset
#define dJ clamp
#define dI struct
#define eQ fabs
#define eD sort
#define f4 int16_t
#define fj fill
#define gO __builtin_popcountll
#define gH resize
#define gI reverse
#define hu memcpy
#define ie nth_element
#define iW uint8_t
#define jX __builtin_ctz
#define jY __builtin_ctzll
#define kN constexpr
#define d(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define aD(i,v) for(int i:v)
#define dw(i,n) for(int i=1;i<=(n);++i)
#define bq(i,a,b) for(int i=(a);i<(b);++i)
#define cx(v) v.begin(),v.end()
#define eY(i,a,b) for(int i=(a);i>=(b);--i)
#define ak bK,cR,bL
#define bH &&b1()<l
#define dn &&b1()
#define em Z,a1,bn
#define cN C F,C N
#define aT Y,k,E
#define al }bU bM
#define q )T h;
#define at d(B,J)
#define eF T h;
#define en b=dF(P.ew);
#define ad ap[D]
#define co aA(C B=0;B
#define am P.du
#define au ax[D]
#define a8 [p+2]
#define bI d(D,J)
#define bi X[G]
#define iC P.X[G
#define bC .po()
#define aG a5[D]
#define aU .nM();
#define b8 aN.pp(
#define fP ;Z;Z&=Z-1)
#define aM aB[D]
#define bj }bU W
#define cn std::ps
#define el aA(C f=0;f<
#define fs d(c,hS)aA(aO
#define aL {C D=
#define bG aN.nN
#define gV P.ew,P.dW,am
#define km v C*X=P.X,*bN=P.bN;W fZ=h
#define ab X[F]
#define bY }bm A(
#define d6 dw(G,J)
#define eE A(am<=a7
#define hC S bK,S cR,S bL
#define ah [p+1]
#define d7 ;}dV bM
#define bR ;}dV
#define d8 X[F-1]
#define gW S Y,S k,S E
#define fO aR(G,F,N)
#define bS .c[c]
#define bs [&](C
#define kn E,em);S ak;jT(P,em,ak)
#define m ;}A(
#define aI }}A(
#define ko H l,e0&aN,W dG){W fZ=h
#define dO X[N+1]
#define ft br<gh>&aE
#define bB .pr()
#define ei {C M=bN
#define b6 X[N]
#define b7 iP&P
#define kl bV,b2))T n;A(b2
#define dm b8 1,J
#define n4 S aT;W a2;df(aX,aT,a2);A(!a2
#define ej F,N,ak)
#define as aq C
#define ek eP.pt()
#define cb bN[c]
#define nB D]bS;Q;Q&=Q-1){C O=gj(c,Q)
#define ku aA(C F=1;F<J bH;++F)
#define nC (fM&&bG(100)<72&&(cu[D]||c0
#define fS *(J+2))
#define dS B].dY
#define nD aR(D,0,J)aR(O,0,J)
#define kv ad*ax[O]-ap[O]*au
#define ae [B]]
#define ai T n;
#define bk iO H
#define nE {A(E<1||E>J||(E>=F&&E<=N)
#define dq .dx(D);
#define dr d(B,G)
#define cp fZ=n
#define iE aD(O,e1[D])
#define dT E<=a7
#define gX lA(aE,a9
#define gY ,Y,k);ez
#define hD C em;pz(F,
#define cq P.bi
#define fx cI.nO()
#define fT =nullptr
#define nF S&Y,S&k,S&G){v C*X=K.X
#define cP ,hS)
#define ds pv(P);
#define dP N-F+1
#define eq dF(fa)
#define dQ H b,H
#define kp a9[0]=a9[J+1]=J
#define dR f0(dH
#define n8 aD(O,(cd?cH[D]:c8[D]))
#define cF .pq()
#define c1 B+1]
#define bJ :0.0
#define fR .z(D);
#define n9 ((!bG(2)&&cu[D])||!c0
#define kq S&ch,S&jW,S&c7
#define kr ;A(nP(P,ak,b)&&
#define iD sqrt(s*r)
#define ba ;aA(C
#define cO G-1]
#define fv |=1ULL<<
#define er F][N]
#define eG =-1e30
#define ks aD(c,cH[X[G]])
#define kt q5(P,F,N,fb,b
#define aV [B])
#define d9 a[1]
#define eH B][E]
#define fw b1()>=l
#define nA X[E+1],X[E],X[E+1]
#define fu end())
#define bD [&](
#define bZ aK;}
#define dp .pu();
#define fQ .dv(D)
#define eo B][V]
#define ep ;using
#define n5 dg(fb+F,0,g0(char)*
#define n6 =-c;g3=j(g3,eQ(c))
#define n7 ;bO(E>='0'&&E<='9'){
#define eJ iQ[G]
#define cr K.bl
#define dA ;W a2
#define es D][O]
#define iJ P.q0(em)
#define x ;A(!
#define c2 [V]]
#define eK ,0,g0
#define nG cS[D].f3(cD[O]cP)
#define dB }}bm
#define jO X+F,X+N+1
#define dC bH;++
#define dD F,N)
#define eL ;A(aP
#define jP aR(B,0,J)
#define ky K.Y,K.k,K.E
#define kz .g2(cD[D]cP;
#define cs ;A(E
#define eM a[0]
#define eN K.cQ
#define l0 cD[D].dv(O)
#define nH aN.jV()*j(1e-4,hY*
#define dU P.ew
#define ct {C F
#define gf E=hT()
#define l1 aA(C V=0;V<g(
#define kw P.lB(em,ak);
#define bE 0.0,
#define iG B]=0.5*(
#define iH .dv(c)&&
#define cc ;}bm
#define fy ap[O]
#define pU (cT>s&&cT<r)?cT:((s>0.0&&r<1e8)
#define jL ].f3(dN cP
#define jM D].z(O)
#define y ){A(
#define bT v C*
#define bc C M=
#define fz aA(v t&
#define jN aR(G,s,r)
#define kx aD(c,cH[D])
#define hF ,W aH,H
#define eI a[2]
#define iI d(B,aJ)
#define pV (eN[E]-eN[N]);ez(d8,dO,d8,ab gY
#define pW ;H ao;S de;C c9;A(q6(M,ao,de,c9)
#define pX j(0LL,a4(D,w)-aw[D])+j(0LL,a4
#define pY eM>d9){bW(eM,d9);bW(av[0],av[1
#define ge eR*0.5
#define pZ aD(O,(cd?cH[b9]:c8[b9]))--bK[O
#define hG -2.0e-6*
#define bd g(J,
#define bb P.X[
#define cG 1.0,
#define dt G+1]
#define gZ d(O,J)
#define ga f2(J)
#define gb hW[D]
#define gc ax[O]
#define hE aT,a2)
#define gd hV(cv,
#define iF d(c,hS)
#define jS Y=0,k=0
#define nJ bS fP jU(gj(c,Z))
#define ph C hX=-1,jZ=-1,ja=-1;S cB=0,dh
#define nK ;A(O>ao){ao=O;
#define eO cN,C E
#define dE l9 bC
#define pi *expl(-(bk)E/(bk)a7)*expl(-2.0e-6L*(bk
#define iM }T fZ;bj
#define pj f bC+f bB,iR);aD(D,f)gs[D]=cK++
#define l7 ;at aL gi[B];
#define l8 a9[a++]=cq;
#define bt ,H l
#define eu [F-1]
#define iN b1()<l)
#define ev C w=
#define gg (f1+Y
#define pk aU bI ct=i?c:D,N=i?D:c x ef[er
#define pl aR(G,N+1,E)A(G-iT<aB[bi]q fO
#define pm nD A(a2(D,O)){H c=i4(D,O,g3)
#define nL aS(cq,iC+1],b)
#define pn aA(C k=K.be;k>=0;k=di[k].aQ)
#define c3 bH){
#define fW .nO()
#define fX aB[O]
#define fY M+1)
#define hR l-b1()
#define a0 )ex;
#define b0 );}}
#define pb ,kl&&ac>a6*1.15&&am<bX(0.995)&&
#define pc {dz[cA[dS]=P;q7[E++]=cA[dS;
#define jQ q3,q2,q1
#define pd &&!aC;++E)aC=hU(F+1,M-1,E)
#define iK 1;b9=n
#define iL (v iP&K
#define nI aD(O,cH[D])A(
#define l4 aR(M,K,k)
#define et ;++f)
#define fU a5[O]
#define hK [p];aq
#define hL g1[f].
#define jR aH&&q4()
#define pe ei[dy[Z]ae;W aC=h;A(M>F+1)
#define pf (gr>0&&fL>0)?iS[bG(fL)]:dm
#define pg ;A(a>=M&&a<F)aC=hU(M,a,F)
#define hM ax[F]
#define hN cJ[B].
#define hO (C D,C
#define hP py(aE,
#define hQ ag.ey(
#define fV ;}aI
#define l5 A(hU(s,r,
#define l6 iP P;P.ey(
#define hH pw[G]
#define pa ,X,aT,l))aK;A(dT){fD(X);
#define l2 )){cp;en}
#define l3 ,aN,dG))cp
#define hI bG(2)
#define hJ px[E]
namespace rP{using namespace std ep S=iO iO ep aO=unsigned iO iO ep kb=uint32_t ep kX=int32_t ep ln=chrono::steady_clock ep aF=br<C>ep cL=br<H>ep cU=br<pair<C,C>>ep eg=br<pair<H,C>>ep cw=br<br<C>>;kN C p=500,qq=8,lo=64 ep gt=array<C,p+2>;template<class fE>dV C o(v fE&O){
T(C)O bB d7 ed(eg&O,C G,W K=h){C aQ=o(O);A(G<aQ)ie(O fW,O fW+G,O.fu;A(K)eD(O fW,O fW+g(G,aQ));}ln::time_point o3;kN H dH=(H)TIME_LIMIT_SEC;dV H b1(){T chrono::duration<H>(ln::now()-o3).count()bR H f0(H E,H i){T g(E,b1()+i);}dI qn{aq kN size_t o6=1<<20;char N[o6];
size_t B=0,aQ=0;dV char hT(y B>=aQ){aQ=fread(N,1,o6,stdin);B=0 x aQ)T 0;}T N[B++]bR S pt(){char gf;bO(E&&E<=' ')gf;S O=0 n7 O=O*10+(E-'0');gf;}T O bR kX ml(){char gf;bO(E&&E<=' ')gf;kX O=0,a4=0;C i=0 n7 O=O*10+(E-'0');gf m E=='.'){gf n7 A(i<3){a4=a4*10+(E-'0');
++i;}gf;}}bO(i<3){a4*=10;++i;}T O*1000+a4;}};dI e0{aO K[4];explicit e0(aO rN=0x9e3779b97f4a7c15ULL){t f9=[](aO&Z){aO bn=(Z+=0x9e3779b97f4a7c15ULL);bn=(bn^(bn>>30))*0xbf58476d1ce4e5b9ULL;bn=(bn^(bn>>27))*0x94d049bb133111ebULL;T bn^(bn>>31);};d(B,4)K[B]=f9(rN);
}aq dV aO ok(aO Z,C G){T(Z<<G)|(Z>>(64-G))bR aO hf(){v aO e=ok(K[1]*5,7)*9,f=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=f;K[3]=ok(K[3],45);T e bR C nN(C aQ){T(C)(((kb)hf()*(aO)aQ)>>32)bR C pp(C s,C r){T s+nN(r-s+1)bR H jV(){
T(hf()>>11)*(1.0/9007199254740992.0)bR H rI(){H D=jV();T log(D<1e-18?1e-18:D)bR C pI(C dc){aO Z=hf();kb e=(kb)(((Z>>32)*100)>>32);T(C)(((Z&0xFFFFFFFFULL)*(kb)g(e<25?3:(e<60?12:(e<85?30:dc)),dc))>>32 b0;dI af{aO c[qq];dV bM pu(){dg(c eK(c))d7 dx(C B){c[B>>6]fv(B&63)d7 gm(C B){
c[B>>6]&=~(1ULL<<(B&63))bR W dv(C B)v{T(c[B>>6]>>(B&63))&1ULL d7 g2(v af&be,C dj){d(B,dj)c[B]|=be.c[B]bR W f3(v af&be,C dj)v{d(B,dj)A(c[B]&be.c aV ai eF}dV W oP(v af&be,C dj)v{aO F=0;d(B,dj)F|=c[B]&~be.c[B];T F==0 bR C rz(C dj)v{C E=0;d(B,dj)E+=gO(c aV;T E;
}};C J,j2,hS;S i5,a7,lm,jj,iy,iv=0,eW=0,f1=0,lr=0;H a6=bE f7=0.0;dV H kO(){T(1.0+f7)*a6;}kX o5 ah,bf ah ah;f4 bu ah ah;S ap ah,ax ah,i6 ah,lD[p];C mw[p],mx[p],aB[p],a5[p];cU m9;af cD[p],cS[p];W ef[p][p],dL[p],jy a8;aF cH[p],c8[p],ee,iS;cU mz;C bh[p],hW[p],gs[p],g6[p],gi[p];
H jw[p];W cl=h;S kA ah,jb ah;float h3[p][p];aO kk[p],n3[p];H dl=bE kj=bE hY=0.0;W ck=h,ma=h,aW=h,gE=h,kW=h,dd=h,an=h,i2=h;C eh=0,eZ=0,gr=0;C c0[p],cu[p];C dy[p][lo],e5[p][lo];W aP=h;gt l9;S fa=-1,lT=0,e2=numeric_limits<S>::j();bk cV=-1.0L;H na eG;C kK=0,kJ=0,kI=0;
bU bk e7(gW y lr==0)T 100.0L pi)k);A gg<=0)T 0.0L;T 100.0L*((bk)gg)/(bk)lr)pi)k)bR H hn(gW){S oY=f1+Y;T(oY>0?log((H)oY):-30.0)-a6*E hG k;bj j6(S lF,S nv,S eU,S gx,S nu,S la){bk ea=e7(lF,nv,eU),fp=e7(gx,nu,la);A(ea>fp+1e-18L)ai A(ea+1e-18L<fp q A(lF!=gx)T lF>gx;
A(eU!=la)T eU<la;T nv<nu;bj lV(gW){T dT&&(!aP||j6(aT,fa,lT,e2))bR S bX(H a4){T(S)((bk)a7*(bk)a4)bR W q4(){T kj>1e-12||hY>1e-9 bR H dF(S Y){T 1.0/j(cG(H)gg))bR H aS hO O,H gP){T gP*bf[es hG bu[es bR W o7(gW,S cB,S dh,S aY,W aH){
T aH?(E<aY):(dT&&(aY>a7||j6(aT,cB,dh,aY)))d7 cW(C*i,bT K){i[0]=i[J+1]=J;hu(i+1,K+1,g0(C)*J)d7 pz(eO,C&Z,C&a1,C&bn){Z=E>N?F:E;a1=E>N?N:F-1;bn=E>N?E:N bR C gj(C c,aO Q){T(c<<6)|jY(Q)d7 kS(bT X,kq){S Z=i5,E=0,jS;d6 ct=bi;E+=hM*Z+i6[F]*ap[F];Z+=ap[F];A(G<J){Y+=bf[F][X[dt];
k+=bu[F][X[dt];}}ch=Y;jW=k;c7=E;bj df(bT X,kq,W&ih){as op[p],cZ[p],P=0;++P;ih=n;d6 ct=bi;A(F<0||F>=J||op[F]==P){ih=h;eF}op[F]=P;cZ[F]=G;A(G<mw[F]||G>mx[F])ih=h;}aA(t[D,O]:m9)A(cZ[D]>=cZ[O])ih=h;kS(X,ch,jW,c7);T ih&&c7<=a7;al pJ(bT X,gW y!lV(aT))T;S jQ dA x df(X,jQ,a2)||!lV(jQ))T;
aP=n;cW(dE,X);fa=q3;lT=q2;e2=q1;cV=e7(jQ);na=hn(jQ)d7 jk(bT X,gW y E>a7)T x aP||cV<=0.0L||hn(aT)>=na-1e-6)pJ(X,aT);bj fD(bT X){S aT dA x df(X,hE q W ov=lV(aT);A(ov)pJ(X,aT);T ov bR W iR(cN){S w=ap[F]*ax[N],e=ap[N]*hM;A(w!=e)T w<e;T hM!=ax[N]?hM>ax[N]:F<N;
al lY(v cw&e1,W&a2){a2=n;aF mZ(J,0);bI iE++mZ[O];ee aU aF a;a.ga;bI A(!mZ[D])a fR d(aC,o(a))aL a[aC];ee fR iE A(!--mZ[O])a.z(O)m o(ee)!=J){a2=h;T;}bI{cD[D]dp cS[D]dp}aD(D,ee)iE{cD[O]dq cD[O]kz}eY(B,J-1,0)aL ee[B];iE{cS[D].dx(O);cS[D].g2(cS[O]cP;}}al rE(){
bI{cH[D]aU c8[D]aU dL[D]=(aM==aG);}dg(jy eK(W)fS;ck=h;gr=0;bI{A(dL[D]){++gr;A(aM>=1&&aM<=J)jy[aM]=n;}fs Q=cS[nB x nG{cH[jM;c8[O]fR ck=n;}}}kW=(gr>0);dd=(gr>=j(8,J/20));iS aU mz aU aA(C G=1;G<=J;y jy[G]){++G;ex;}C K=G;bO(G<=J&&!jy[G]){iS.z(G);++G;}mz.b3(K,G-1);
}bI gZ ef[es=(D==O||l0||aM+1>fU||aG+1<fX||(cS[D].dv(O)&&nG);dg(g6 eK(C)*J);aD(D,ee)nI g6[O]<g6[D]+1)g6[O]=g6[D]+1;al lc(){eW=iv;bI{S lj=0;fs Q=cS[nB;A(hW[O]<gb)lj+=kv;}lD[D]=lj;eW+=lj;}al oT(W qV bt){cw e1(J);bI e1[D]=cH[D]ba h0=0;h0<16&&(h0==0||iN;++h0){
W a2=n;lY(e1,a2)x a2)aK;W b9=h;aD(D,ee)iE A(fX<aM+1){fX=aM+iK;}eY(B,J-1,0)aL ee[B];iE A(aG>fU-1){aG=fU-iK;}}as pw a8;d(i,2)gZ{ev J+1,e=0;v af&K=i?cS[O]:cD[O];bT M=i?a5:aB;fs Q=K bS;Q;Q&=Q-1){C G=M[gj(c,Q)];++hH;w=g(w,G);e=j(e,G)m e>=w y!i){C E=0;aR(G,w,e)A(hH){
E=j(E,G-1)+hH;hH=0 m fX<E+1){fX=E+iK;dB{C E=J+1;eY(G,e,w)A(hH){E=g(E,G+1)-hH;hH=0 m fU>E-1){fU=E-iK;}}}}as by a8 a8;dw(F,J+1)dg(by[F]eK(C)fS;at++by[aB ae[a5 ae;eY(F,J,1)dw(N,J)by[er+=by[F+1][N]+by[F][N-1]-by[F+1][N-1];dw(F,J)aR(N,F,J){
C E=by[er cs==dP&&E<J&&(by[1][N]-by[1]eu>E||by[F][J]-by[N+1][J]>E))d(V,J)A(aB[V]<F||a5[V]>N y aB[V]>=F&&aB[V]<=N){aB[V]=N+iK m a5[V]>=F&&a5[V]<=N){a5[V]=F-iK;}}}W da=h;bI gZ A(D!=O&&aG<=fX&&!cD[O]fQ){e1[jM;cD[O]dq cD[O]kz da=n m!da){S oz=lm;
bI bq(O,D+1,J)oz+=cD[O]fQ?ad*gc:(l0?fy*au:g(ad*gc,fy*au));S dk=a7-oz;A(dk>=0){bI bq(O,D+1,J)A(!cD[O]fQ&&!l0){S i=kv;A(i>dk){e1[O]fR da=n;bY-i>dk){e1[jM;da=n;aI!da&&(qV||dk<=a7/200)&&dk<a7/5+1){aA(C D=0;D<J dC D){af ci=cD[D];ci dq gZ A(D!=O&&!cD[O]fQ&&!l0){
af ny=cS[O];ny.dx(O);S k=0;W bv=h;co<hS&&!bv;++B)aA(aO Q=ci.c[B];Q&&!bv;Q&=Q-1)ct=gj(B,Q);d(V,hS)aA(aO Z=ny.c[V]&~cS[F].c[V]&~cD[F].c[V]fP{C N=gj(V,Z);S i=ap[F]*ax[N]-ap[N]*hM;A(i>0&&(k+=i)>dk){bv=n;bZ aI bv){e1[O]fR da=n;}}}}aI da){b9=n;lY(e1,a2)x a2)aK;
bI e1[D]aU bI fs Q=cS[nB x nG e1[jM;aI!b9)bZ W a2=n;lY(e1,a2);rE();al qN(){as be[p],e[p];at{be[B]=aW?bh[B]:gi[B];e[be ae=B;}kA[0]=jb[0]=0;at aL be[B];kA[c1=kA[B]+ad;jb[c1=jb[B]+au;}t a4=bs D,C G)->S{T au*kA[G]+ad*(iy-jb[G]);};aq S aw[p];bI aw[D]=a4(D,dJ(e[D],aM-1,aG-1));
bI{h3[D][D]=0.0f;gZ A(D!=O)ct=j(aM,fX-1)-1,N=g(aG,fU-1)-1;S bv;A(aW){S Z=ad+fy,a1=au+gc;ev 0,aC=J;bO(w<aC){C Q=(w+aC)>>1;A(Z*ax[be[Q]]<=a1*ap[be[Q]])aC=Q;bm w=Q+1;}bv=pX(O,w)-aw[O])cc{C hg[5]={e[D],e[O],(e[D]+e[O])>>1,F,N};bv=1LL<<62;aD(w,hg){w=F<=N?dJ(w,j(0,F),bd N)):dJ(w,0,J);
bv=g(bv,pX(O,w)-aw[O])b0 h3[es=(float)((bv+j(0LL,kv)/2)*a6 b0}dI nz{dI dW{C fC,ip;S db;};br<br<dW>>Y;aF f5,h0,a;explicit nz(C aQ):Y(aQ),f5(aQ),h0(aQ){a.f2(aQ);}bM lu hO O,S E){Y[D].z({O,o(Y[O]),E});Y[O].z({D,o(Y[D])-1,0});bj qu(C K,C f){fj(cx(f5),-1);a aU f5[K]=0;
a.z(K);d(aC,o(a))aL a[aC];aA(t&k:Y[D])A(k.db>0&&f5[k.fC]<0){f5[k.fC]=f5[D]+1;a.z(k.fC b0 T f5[f]>=0;}bU S nn hO f,S a4 y D==f||!a4)T a4 ba&B=h0[D];B<o(Y[D]);++B){t&k=Y[D][B];A(k.db>0&&f5[k.fC]==f5[D]+1)A(S M=nn(k.fC,f,g(a4,k.db))){k.db-=M;Y[k.fC][k.ip].db+=M;
T M;}}T 0;}bU S qd(C K,C f){S a4=0;bO(qu(K,f)){fj(cx(h0),0);bO(S M=nn(K,f,1LL<<60))a4+=M;}T a4;}};bU bM mV(v aF&b4,aF&gB,C&cK bt){C G=o(b4)x G)T;A(G==1||b1()>l){t f=b4;eD(f bC,pj;T;}S jo=0,oV=0;dr{gB[b4 ae=B;jo+=ap[b4 ae;oV+=ax[b4 ae;}aF gA,mL;{nz i(G+2);
C gN=G,fE=G+1;S bQ=0;dr aL b4[B];S F=au*jo-ad*oV;A(F>0){i.lu(gN,B,F);bQ+=F;bY F<0)i.lu(B,fE,-F);nI gB[O]>=0)i.lu(gB[O],B,10000000000000000LL);}S id=i.qd(gN,fE);A(bQ-id>0)dr(i.f5[B]>=0?gA:mL).z(b4 aV;}aD(D,b4)gB[D]=-1;A(gA cF||mL cF){t f=b4;eD(f bC,pj;T;}mV(gA,gB,cK,l);
mV(mL,gB,cK,l);al nk(H l){C cK=0;aF gB(J,-1),fc(J);iota(cx(fc),0);mV(fc,gB,cK,l);bj qX(C qG,W cd,v af&pK,bT qS){as lg[p],fG[p];C gu=0;at A(!pK.dv(B)){lg[B]=qS[B]x lg aV fG[gu++]=B;}aA(C G=qG;cd?(G<=J):(G>=1);G+=cd?1:-1){C de=-1,ao=cd?(J+1):0;d(B,gu)aL fG[B];
A(cd?(aM<=G&&aG<ao):(aG>=G&&aM>ao)){ao=cd?aG:aM;de=B;aI de<0||(cd?(ao<G):(ao>G))q C D=fG[de];fG[de]=fG[--gu];n8 A(!pK.dv(O)&&!--lg[O])fG[gu++]=O;}ai}using qj=H(*)(C,C,C,bM*);bU W j7(C*X,W cd,qj qf,bM*hh,C gC=48 bt=1e9){af bA;bA dp as bK[p];bI bK[D]=(C)(cd?c8[D]bB:cH[D]bB);
X[0]=X[J+1]=J;eg bg;bg.ga;W k9=aW||gE;d(K,J){C G=cd?(K+1):(J-K),cj=-1,rH=cd?X[cO:X[dt;bg aU bI A(!bA fQ&&!bK[D]&&(cd?aM<=G:aG>=G)){bg.b3(-qf(D,rH,G,hh),D);A(cj<0||(cd?(aG<a5[cj]||(aG==a5[cj]&&iR(D,cj))):(aM>aB[cj]||(aM==aB[cj]&&iR(cj,D)))))cj=D m cj<0 q C b9=-1;
A(gC>0&&o(bg)>1 y k9){b9=min_element(cx(bg))->dY;bA.dx(b9);pZ]cc{eD(cx(bg));C nj=0;aA(t[ix,D]:bg){(bM)ix;A(D==cj){b9=D;aK m(nj&3)==0 dn>l){gC=0;aK m nj++>=gC)aK;bA dq n8--bK[O];A(qX(G+(cd?1:-1),cd,bA,bK)){b9=D;bZ n8++bK[O];bA.gm(D)fV b9<0||(b9==cj&&!k9)){
b9=cj;bA.dx(b9);pZ];}bi=b9;}ai bj jI(C cK,C aj,v cL&da,aF&jz bt=1e9,cL*c4 fT,cL*d1 fT y cK<=0||aj<cK q H f6=1e30,bP eG;aA(H Z:da)A(Z<1e16){f6=g(f6,Z);bP=j(bP,Z)m f6>bP q H b5=j(1e-12,bP-f6);kN S lp=10000000000LL,qk=100000000000000LL,o4=1LL<<60;
br<S>F(cK*aj),D(cK+1,0),O(aj+1,0),c6(aj+1);d(B,o(da))F[B]=(da[B]>=1e16)?qk:(S)llround((da[B]-f6)/b5*lp);aF M(aj+1,0),pN(aj+1,0);br<char>bA(aj+1);dw(B,cK){A((B&31)==0 dn>l q M[0]=B;C fl=0;fj(cx(c6),o4);fj(cx(bA),0);do{bA[fl]=1;C ou=M[fl],ht=0;S jC=o4,r0=D[ou];
v S*ha=&F[(ou-1)*aj];dw(V,aj)A(!bA[V]){S E=ha[V-1]-r0-O[V]cs<c6[V]){c6[V]=E;pN[V]=fl m c6[V]<jC){jC=c6[V];ht=V;aI!ht q aR(V,0,aj){A(bA[V]){D[M c2+=jC;O[V]-=jC cc c6[V]-=jC;}fl=ht;}bO(M[fl]);do{C ht=pN[fl];M[fl]=M[ht];fl=ht;}bO(fl);}jz.assign(cK,-1);
dw(V,aj)A(M[V]>=1&&M[V]<=cK)jz[M[V]-1]=V-1;d(B,cK)A(jz[B]<0||da[B*aj+jz ae>=1e16 q A(c4){c4->gH(cK);d(B,cK)(*c4)[B]=f6+(H)D[c1/lp*b5 m d1){d1->gH(aj);d(V,aj)(*d1)[V]=(H)O[V+1]/lp*b5;}ai al i3(H b){H e6=j(eW,aP?e2:eW)*a6;
H eV=(e6>0.65)?g(3.5,0.85*sqrt(1.0+j(f7,e6>0.85?6.0 bJ))):((e6>0.10)?0.35:0.02);C qE=g(J-1,40),ox=g(J-1,24);eg cA;cA.ga;cL cI;cI.ga;as dz[p],P=0;H a3=0;C gT=0;d(i,2)bI{++P;C E=0;cA aU cI aU gZ ct=i?O:D,N=i?D:O;A(F==N||ef[er a0 H c=aS(F,N,b)-eV*h3[er;
cA.b3(-c,O)x i)cI.z(c)m!i&&!cI cF){C Q=o(cI)/2;ie(fx,fx+Q,cI.fu;a3+=*max_element(fx+Q,cI.fu-cI[Q];++gT;}C*q7=i?e5[D]:dy[D];C h8=g(qE,o(cA));A(h8>0){ed(cA,h8,n);d(B,h8)pc aI ox>0&&o(cA)>h8&&eV>0.01){aA(t&oy:cA){C O=oy.dY;oy.cX=-aS(i?O:D,i?D:O,b);}C ib=g(o(cA),h8+ox);
ed(cA,ib,n);co<ib&&E<lo;++B)A(dz[cA[dS]!=P)pc}}(i?cu[D]:c0[D])=E m gT>0)hY=a3/gT;}dI iP{C X a8,bN ah;S bl a8,cQ a8,ij a8,ii a8,hy a8,hx a8;S ew=0,dW=0,du=0;W k4=h;bU bM ey(bT F){cW(X,F);mI();al mI(){bl[0]=cQ[0]=ij[0]=ii[0]=hy[0]=hy[1]=hx[0]=hx[1]=0;kS(X,ew,dW,du);
mJ(1);al mJ(C s){aR(G,j(1,s),J)ct=bi;bN[F]=G;S mu=ap[F],jt=hM;ij[G]=ij[cO+mu*cQ[cO;ii[G]=ii[cO+mu*jt;bl[G]=bl[cO+mu;cQ[G]=cQ[cO+jt;A(G>1){bc X[cO;hy[G]=hy[cO+bf[F][M]-bf[M][F];hx[G]=hx[cO+bu[F][M]-bu[M][F];}}k4=h d7 kR(y k4)mJ(1);al rD(C s,C r y dl>0.35){
mJ(s);T;}aA(C G=j(1,s),k=bd r);G<=k;++G)ct=bi;bN[F]=G;bl[G]=bl[cO+ap[F];cQ[G]=cQ[cO+hM;}k4=n d7 k5(cN,S&bK,S&cR,S&bL)v{A(!k4){bK=hy[N]-hy[F];cR=hx[N]-hx[F];bL=2*(ij[N]-ij eu)+(ii[N]-ii eu)-(cQ eu+cQ[N])*(bl[N]-bl eu);T;}bK=cR=0;S c7=0,aj=0,oj=0,oi=0;fO aL bi,O=X[F+N-G];
c7+=oj*au;oj+=ad;aj+=oi*gc;oi+=fy;A(G<N){C c=X[dt;bK+=bf[c][D]-bf[D][c];cR+=bu[c][D]-bu[D][c];}}bL=aj-c7 bR W lb(cN)v aL ab,O=b6;A(N<aM||N>aG||F<fX||F>fU q kx A(cb<=N q aD(c,c8[O])A(cb>=F q ai bj q0(eO)v{A(aW)ai C iT=dP,rc=E-N;fO A(G+rc>a5[bi]q pl ks{C oW=cb;
A(oW>N&&oW<=E q}ai bj kH(cN)v{A(aW)ai fO{C dM=F+N-G;A(dM<aB[bi]||dM>a5[bi]q}fO ks A(cb<=N q ai bj qM(eO)v{C iT=dP,pB=E>N?E-iT+1:E;d(f,iT)aL X[N-f];A(pB+f<aM||pB+f>aG q}A(E>N){pl ks A(cb<=E q}bm{bq(G,E,F)A(G+iT>a5[bi]q fO{ks A(cb<=N q aD(c,c8[X[G]])A(cb>=E&&cb<F q}
}T n d7 g4(hC,C s,C r){ew+=bK;dW+=cR;du+=bL;rD(s,r);al lN(cN,hC){bW(ab,b6);g4(ak,dD;al lB(eO,hC){rotate(jO,X+E+1);g4(ak,F,E);al oC(cN,hC){gI(jO);g4(ak,dD;al qt(eO,hC){gI(jO)cs>N)rotate(jO,X+E+1);bm rotate(X+E,jO);g4(ak,g(F,E),j(N,E)b0;dV bM ez(eO,C i,S&Y,S&k){
Y+=bf[er-bf[E][i];k+=bu[er-bu[E][i]d7 li iL,cN,S&Y,S&k,S&E){bT X=K.X;C D=ab,O=b6;E=(fy-ad)*(eN[N-1]-eN[F])+(au-gc)*(cr[N-1]-cr[F])+fy*au-ad*gc;Y=k=0;ez(d8,O,d8,D gY(D,dO,O,dO,Y,k);A(F+1==N)ez(O,D,D,O,Y,k);bm{ez(O,X[F+1],D,X[F+1]gY(X[N-1],D,X[N-1],O,Y,k b0 dV bM jT iL,eO,nF;
Y=k=0;G=(cr[E]-cr[N])*(eN[N]-eN eu)-(cr[N]-cr eu)*pV(X[E],ab,b6,dO gY(b6,nA,Y,k)d7 nQ iL,cN,nF;K.k5(F,N,Y,k,G);ez(d8,b6,d8,ab gY(ab,dO,b6,dO,Y,k)d7 qc iL,eO,nF;K.k5(F,N,Y,k,G);S Z=cr[N]-cr eu,a1=eN[N]-eN eu cs>N){G+=(cr[E]-cr[N])*a1-Z*pV(X[E],b6,b6,dO gY(ab,nA,Y,k)cc{
G+=Z*(eN eu-eN[E-1])-(cr eu-cr[E-1])*a1;ez(X[E-1],b6,X[E-1],X[E]gY(ab,X[E],d8,ab gY(d8,dO,b6,dO,Y,k b0 dV bM pv iL y K.du<=a7)jk(K.X,K.ew,K.dW,K.du)bR W nP iL,gW,H gP){T K.du+dT&&(f1+K.ew<=0||gP*Y hG k-a6*E>1e-13)&&j6(K.ew+Y,K.dW+k,K.du+E,K.ew,K.dW,K.du);
}aq H mP ah ah,m0 ah,lz ah;aq float nq ah ah;aq W ly=h,oB=h;bU bM qw(dQ fd,H g3=bE C j3=0 bt=1e9,W ff=h){aq H h7 ah,eU ah,gG ah,e4 ah,k6 ah,kP ah;jP h7[B]=eU[B]=gG[B]=e4[B]=-1e18;t i4=bs D,C O,H Q){T(D==J||O==J)?0.0:(b*bf[es-fd*bu[es-Q*h3[es);};t a2=bs D,C O){
T D==J?(O<J&&fX<=1):(O==J?(D<J&&aG>=J):!ef[es);};pm;h7[D]=j(h7[D],c);e4[O]=j(e4[O],c);}jP{A(h7[B]<-1e17)h7[B]=0.0;A(e4[B]<-1e17)e4[B]=0.0;}pm;eU[O]=j(eU[O],c-h7[D]);gG[D]=j(gG[D],c-e4[O]);}jP{k6[iG h7[B]+(gG[B]<-1e17?0.0:gG aV);
kP[iG(eU[B]<-1e17?0.0:eU aV+e4 aV m j3==1&&J>=6 c3 ly=h;C K=J+1;cL e8(K*K,1e18),p3(K*K,1e18),hj,hk,ld,le;aF e;nD A(a2(D,O))e8[D*K+O]=p3[O*K+D]=-i4(D,O,g3);A(jI(K,K,e8,e,l,&hj,&hk)&&jI(K,K,p3,e,l,&ld,&le)){W eC=n;d(B,K)A(j({eQ(hj aV,eQ(hk aV,eQ(ld aV,eQ(le aV}
)>1e6){eC=h;aK m eC){ly=n;oB=ff;jP{m0[B]=-0.5*(hj[B]+le aV;lz[B]=-0.5*(hk[B]+ld aV;}}aI j3>0&&ly){W f=(ff!=oB);jP{k6[iG k6[B]+(f?lz[B]:m0 aV);kP[iG kP[B]+(f?m0[B]:lz aV b0 nD{H c=i4(D,O,0.0)-k6[D]-kP[O];mP[es=c;nq[O][D]=(float)c;}}
aq aF hb[p],it hK af fq[p],gJ hK float hd[p],iw[p];S mU=0;bU W qI(dQ fd){C bg=0;cL cI;aF aa;cI.ga;aa.ga;d(c,J){fq[c]dp gJ[c]dp hb[c]aU it[c]aU hd[c]=iw[c]=0.0f;}d(c,J){W b5=h;d(i,2){cI pk)cI.z(b*bf[er-fd*bu[er);}C aQ=o(cI);A(aQ<12 a0 bc aQ/2,a=(4*aQ)/5;ie(fx,fx+a,cI.fu;
H mF=cI[a],bP=*max_element(fx+a,cI.fu;ie(fx,fx+M,fx+a);H oX=cI[M],fB=bP-mF;A(fB<=1e-6||fB<=2.1*j(1e-9,mF-oX)a0 H rV=mF+0.15*fB;aa pk&&b*bf[er-fd*bu[er>=rV)aa.z(D)m!aa cF&&o(aa)<=g(16,aQ/5)){af&Q=i?gJ[c]:fq[c];aD(D,aa){Q dq(i?it[D]:hb[D]).z(c);}
(i?iw[c]:hd[c])=(float)(0.95*(bP-oX));b5=n;}}bg+=b5;}T bg>=j(8,J/4);al nc(){S in=0,bg=lm l7 bg+=au*in;in+=ad;}mU=bg;as aZ[p],e3 hK H cC[p],bo[p];C cM=0 l7 aZ[cM]=e3[cM]=B;cC[cM]=ad;bo[cM]=au;++cM;bO(cM>=2&&cC[cM-2]*bo[cM-1]>cC[cM-1]*bo[cM-2]){e3[cM-2]=e3[cM-1];
cC[cM-2]+=cC[cM-1];bo[cM-2]+=bo[cM-1];--cM;}}W no=h;d(f,cM){H rB=bo[f]>0.0?cC[f]/bo[f]bJ;aR(B,aZ[f],e3[f])aL gi[B];jw[D]=bo[f]>0.0?rB*au:(H)ad;A(eQ(jw[D]-ad)>1e-6*j(cG(H)ad))no=n;}}cl=no&&(bg>eW+j(1LL,a7/30));al ll(){at{C rn=J+1-a5[B],cK=J+1-aB[B];aB[B]=rn;
a5[B]=cK;bW(cD[B],cS aV;bW(c8[B],cH aV;bW(ap[B],ax aV;}at bq(V,B+1,J){bW(bf[eo,bf[V]aV;bW(bu[eo,bu[V]aV;bW(ef[eo,ef[V]aV;bW(h3[eo,h3[V]aV;}gI(bh,bh+J);at hW[bh ae=B;lc();gI(gi,gi+J)x aW&&an)nc();}dI qp{C fA=0,P=0,dc=0;br<aO>jH;aF jJ,hq;dV C ot(aO G)v{
T(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(fA-1));}bM oA(C K){fA=K;jH.assign(fA,0);jJ.assign(fA,0);hq.assign(fA,0);P=1;}bM ey(C db){C K=1;bO(K<db)K<<=1;oA(K);dc=0;}bM nM(){++P;dc=0;}bM q8(){t a2=cn(jH);t h5=cn(jJ),jo=cn(hq);C rr=fA,rq=P;oA(fA<<1);d(B,rr)A(jo[B]==rq){
bc ot(a2 aV;bO(hq[M]==1)M=(fY&(fA-1);hq[M]=1;jH[M]=a2[B];jJ[M]=h5[B];}}C qh(aO mc,C ro y dc*2+4>=fA)q8();bc ot(mc);bO(hq[M]==P y jH[M]==mc)T jJ[M];M=(fY&(fA-1);}hq[M]=P;jH[M]=mc;jJ[M]=ro;++dc;T-1;}};
bU W lE(dQ fd,H ac,C gM,W gz,C*mv,kq bt,W*kg fT,H g3=bE C j3=0,W ff=h,H*oG fT,bT kV fT,H rv=0.0 y kg)*kg=h;dI ql{W N;~ql(y N)ll(b0 nU{ff};A(ff)ll();cw iQ(J+2),lQ,gR;C mi=0;d6{at aL bh[B];A(aM<=G&&aG>=G)eJ fR}mi=j(mi,o(eJ));}W bF=(mi>64),bA=gz&&qI(b,fd);W gK=j3<0,hA=an&&!gK;
C cX=-1;A(gK y!bA||!bF q bI A(!hd[D]y cX>=0||aM>1 q cX=D;}}qw(b,fd,g3,bA?0:j3,l,ff);H fB=b1();W d5=gz&&hA&&cl,fL=bF||bA||d5;W ke=gz&&hA&&a7>=eW&&(!d5||eW>=bX(0.90));S rg=(a7-eW)+(d5?a7/30:0);aq af gC a8,lt a8,m4[p],lS a8,lR a8;aq W mk a8;as b5[p],dz[p],hv=0;
aq S mW[p],mX[p],oK[p],mR[p],k7 hK H mS hK aF fC ah;af j4{},oZ{};A(fL){dg(gC eK(af)fS;dg(lt eK(af)fS;dg(mk eK(W)fS;dg(lS eK(af)fS;bI{j4 dq mk[aG]=n;C e=gb;mW[e]=ad;mX[e]=au;oK[e]=lD[D];aR(G,a5[D],J)gC[G]dq aR(G,aB[D],a5[D]){lt[G]dq lS[G].dx(e)fV bF){gR.gH(J+2);
bI{m4[D]dp aD(c,c8[D])m4[D].dx(c);A(c8[D]cF)oZ dq}d6{gR[G]=eJ;eD(gR[G]fW,gR[G].end(),[](cN){T a5[F]<a5[N];});}eg cA;cA.ga;aR(D,0,J){cA aU fC[D]aU gZ A(D==J?fX<=1:(D!=O&&!ef[es))cA.b3(-mP[es,O);C f=g(32,o(cA));ed(cA,f,n);d(B,f)fC[D].z(cA[dS);aI d5){dg(lR eK(af)fS;
A(bF)lQ.gH(J+2)l7 b5[D]=B;mR[B]=ad;k7[B]=au;mS[B]=jw[D];aR(G,aB[D],a5[D]){lR[G].dx(B);A(bF)lQ[G]fR}}}dI qm{aO Q,aC;H aw;C be,E,M;f4 F;};dI o2{H K;S O;f4 w;C aQ,M;};af pT{};br<qm>gU={{0ULL,0ULL,bE 0,1,-1,(f4)-1}},cJ;br<af>hi,mt,fI,mr,aa,ms,kM,mq,hg,mo;W kh=bF&&hA&&(!d5||ke);
A(fL)hi.z(pT);A(bF)fI.z(oZ);A(bA)aa.z(pT);A(kh)kM.z(j4);A(d5)hg.z(j4);br<o2>bw={{bE 0,(f4)J,-1,-1}},di;br<br<f4>>mA(J+2);cw mC(J+2);qp e8;e8 .ey(j(512,gM*8));as mE[p],ng[p],o9 hK S ik ah,il ah,cC[p],bo[p],lf[p],nf[p],jr ah,im ah;aq H js ah,nm[p],nh[p],gq[64];
C qF=bF?4:(gM>=2500?6:8),p5=bF?12:64;W db=bF;eg gS,fo,bp;gS.ga;H p4=fB;d6{A((G&7)==0){H f=b1();A(f>l q A((gz||kV)&&!(G&31)){H a4=28*(l-f)/((f-p4+1e-7)*(J-G+1));A(a4<0.96)gM=g(gM,j(16,C(gM*a4)));p4=f;}}
C gv=o(eJ),gQ=(C)iQ[dt bB x gv q aO qe=(!bF&&gv==64)?~0ULL:(!bF?((1ULL<<gv)-1ULL):0ULL);aO jE=0,nS=0,nT=0,o8=0,lw[64];C bx[64]x bF y kV)d(V,gQ)A(kV[iQ[dt c2>G)o8 fv V;aD(D,iQ[G])mE[D]=-1;d(V,gQ)mE[iQ[dt c2=V;d(B,gv)aL eJ[B];bx[B]=mE[D];A(aG==G)jE fv B;A(aG==G+1)nS fv B;
A(aG<=G+2)nT fv B;aO F=0;d(V,gv)A(cD[D].dv(eJ[V]))F fv V;lw[B]=F;dB d(B,gv)o9[eJ ae=B;A(hA){ik[0]=il[0]=0;at aL bh[B];W Y=aM>G;ik[c1=ik[B]+(Y?ad:0);il[c1=il[B]+(Y?au:0)m!bF)d(B,gv){C e=hW[eJ ae;cC[B]=ik[e];bo[B]=il[e]m d5){jr[0]=im[0]=0;js[0]=0.0 l7 W Y=aM>G;
jr[c1=jr[B]+(Y?ad:0);im[c1=im[B]+(Y?au:0);js[c1=js[B]+(Y?jw[D]bJ b0}mA[cO.gH(bw bB);mC[cO.gH(bw bB);d(B,o(bw)){mA[cO[B]=bw[B].w;mC[cO[B]=bw[B].M;}cJ aU di aU e8 aU C qT=g(bF?12:3,J-G);d(fk,o(gU)){v t&b2=gU[fk];C fh=b2 .E x fh a0 af dN,e6;A(fL)iF dN bS=j4 bS&~hi[fk]bS;
aO Q=b2 .Q,d4=0,j9=0,nb=0;W jA=h;C lJ=0 x bF){d4=qe^Q;aO iB=jE&d4;A(iB&(iB-1)a0 j9=iB?iB:d4 x iB&&G<J){aO pP=nS&d4;C e4=gO(pP);A(e4>2 a0 A(e4==2)j9&=pP m!iB&&G+1<J){aO pQ=nT&d4;C j8=gO(pQ);A(j8>3 a0 A(j8==3)j9&=pQ m!j9 a0 aA(aO Z=Q fP{C B=jY(Z);A(bx[B]>=0)nb fv bx[B];
dB{iF e6 bS=lt[G]bS&dN bS;aR(i,0,qT)A(i==0||((i<=3||!(i&1))&&mk[G+i])){C E=0;iF E+=gO(gC[G+i]bS&dN bS)cs>i+1){jA=n;aK m E==i+1){iF e6 bS&=gC[G+i]bS;lJ=i+1;aK;aI jA a0 C io=0;iF{e6 bS&=fI[fk]bS;io+=gO(e6 bS)m!io)ex m hA y!d5||ke){S kF=0,kG=0 x bF){aA(aO Z=d4 fP{
C B=jY(Z),D=eJ[B];lf[B]=ad*(bo[B]+kG)-au*(cC[B]+kF)-lD[D];kF+=ad;kG+=au;dB{fs Z=kM[fk]bS&lS[G]bS fP{C e=gj(c,Z);lf[e]=mW[e]*(il[e]+kG)-mX[e]*(ik[e]+kF)-oK[e];kF+=mW[e];kG+=mX[e]fV d5){S in=0,mG=0;H oa=0.0;fs Z=hg[fk]bS&lR[G]bS fP{C e=gj(c,Z);
nm[e]=0.55*(mR[e]*(im[e]+mG)-k7[e]*(jr[e]+in))+0.45*(mS[e]*(im[e]+mG)-k7[e]*(js[e]+oa));in+=mR[e];mG+=k7[e];oa+=mS[e];}}}v o2*g1=&bw[b2 .be];C lC[64];d(f,fh){H K=hL K;C a4=G==1?cX:-1;A(bA&&hL w<J)aD(c,hb[g1[f].w])A(aa[fk]iH!fq[c jL y!gK)K-=hd[c];bm{A(a4>=0)K eG;
a4=c;}}lC[f]=a4;gq[f]=K;}t q6=bs M,H&ao,S&de,C&c9)->W aL eJ[M];S c4=(hA&&(!d5||ke))?lf[bF?gb:M]:0;H eV=hA?ac*(d5?nm[b5[D]]:(H)c4)bJ,jB=0.0;A(gK){aD(c,it[D])A(dN.dv(c)){H mg=0.30 x fq[c].oP(dN cP)mg+=0.15;A(fq[c].f3(fq[D]cP||gJ[c].f3(gJ[D]cP)mg+=0.25;jB-=mg*hY;
A(a5[c]<J){dN.gm(D);W qR=!gJ[c jL;dN dq A(qR q}}bY bA y aa[fk]fQ y hd[D]>0.0f&&!fq[D jL)jB+=hd[D];A(iw[D]>0.0f&&!gJ[D jL)jB+=iw[D];}dN.gm(D);aD(c,it[D])A(dN iH!gJ[c jL)jB-=iw[c];dN dq}H eX=(G==J?mP[D][J]bJ)-eV+jB;v float*go=nq[D];ao eG;de=0;c9=-1;d(f,fh){
A(gK&&((lC[f]>=0&&lC[f]!=D)||(G>1&&!fq[D].dv(hL w)))a0 A(ke&&hL O+c4>rg a0 H O=gq[f]+go[hL w]+eX nK de=hL O+c4;c9=b2 .be+f;}}T c9>=0;};t oU=bs M,H ao,S de,C c9)aL eJ[M];aO pA=!bF?(nb|(bx[M]>=0?(1ULL<<bx[M]):0ULL)):0ULL,p9=b2 .aC^kk[D];C B=e8 .qh(!bF?pA:p9,o(cJ));
A(B<0){B=o(cJ);cJ.z({pA,p9,ao,-1,0,fk,(f4)D});}C k=o(di);di.z({ao,de,(f4)D,hN be,c9});hN be=k;++hN E;A(ao>hN aw)hN aw=ao;}x bF){aA(aO Z=j9 fP{bc jY(Z);A((Q&lw[M])!=lw[M])ex pW)oU(M,ao,de,c9);dB{gS aU++hv;t jU=bs D)->W{A(!e6 fQ||dz[D]==hv q dz[D]=hv;bc o9[D]pW){
nh[M]=ao;nf[M]=de;ng[M]=c9;gS.b3(-ao,M);ai}eF};A(gK&&G>1){d(f,fh)aD(D,hb[g1[f].w])jU(D);bY gK||(lJ>0&&lJ<=14)){fs Z=e6 nJ cc{C ru=bA?3:(fh<=2?14:9);t lv=bD v aF&O,C w){C Y=0;aD(D,O)A(jU(D)&&++Y>=w)bZ;d(f,fh){ev hL w;A(bA&&w<J)aD(D,hb[w])jU(D);lv(fC[w],ru)m bA)fs Z=e6 bS&aa[fk]nJ;
lv(gR[G],6);A(an)lv(d5?lQ[G]:eJ,8);A(o(gS)<(bA?3:p5))fs Z=e6 nJ;}C fr=gK&&G==1?o(gS):g(p5,o(gS));ed(gS,fr);d(B,fr){bc gS[dS;oU(M,nh[M],nf[M],ng[M])fV cJ cF q W h5=(o(cJ)>gM);A(h5)db=n;C md=h5?gM:o(cJ);fo aU A(h5){d(B,o(cJ))fo.b3(-hN aw+(kV?rv*gO(hN Q&o8)bJ),B);
ed(fo,gM);}gU aU bw aU gU.f2(md);t ir=bD W a4,br<af>&O y a4){O aU O.f2(md b0;ir(fL,mt);ir(bF,mr);ir(bA,ms);ir(kh,mq);ir(d5,mo);d(f,md){v t&K=cJ[h5?fo[f].dY:f];C ig=o(bw)x h5&&!bF){pn bw.z(di[k])cc{bp aU pn bp.b3(-di[k].K,k);C fr=g(o(bp),qF);ed(bp,fr);d(V,fr)bw.z(di[bp[V].dY]);
}gU.z({K.Q,K.aC,K.aw,ig,o(bw)-ig,-1,(f4)-1});A(fL){af F=hi[K.M];F.dx(K.F);mt.z(F);A(bF){af e=fI[K.M];e.gm(K.F);aD(O,cH[K.F])A(m4[O].oP(F cP)e.dx(O);mr.z(e)m bA){af N=aa[K.M],e;N.gm(K.F);iF e bS=j4 bS&~F bS;aD(c,hb[K.F])A(e iH!N iH!fq[c].f3(e cP)N.dx(c);
aD(c,it[K.F])A(e iH!N iH!gJ[c].f3(e cP)N.dx(c);ms.z(N)m kh){af e=kM[K.M];e.gm(hW[K.F]);mq.z(e)m d5){af e=hg[K.M];e.gm(b5[K.F]);mo.z(e)fV fL)hi.bW(mt);A(bF)fI.bW(mr);A(bA)aa.bW(ms);A(kh)kM.bW(mq);A(d5)hg.bW(mo)m oG)*oG=b1()-fB;A(bw cF q A(kg)*kg=!db;
fo aU d(B,o(bw))fo.b3(-bw[B].K,B);eD(cx(fo));A(nU.N){ll();nU.N=h;}W eX=!gz&&!db,kU=h;C aj=g(o(fo),eX?8:24);bk c9=-1.0L;S aY=1LL<<62;as cZ a8;d(f,aj){C B=fo[f].dY,M=bw[B].M;cZ[0]=cZ[J+1]=J;cZ[J]=bw[B].w;eY(G,J-1,1){cZ[G]=mA[G][M];M=mC[G][M]m ff)gI(cZ+1,cZ+J+1);
S aT dA;df(cZ,hE x a2 a0 A(dT)jk(cZ,aT);A((eX&&!f)||(!eX&&(dT?(!kU||c9<0||e7(aT)>c9):(!kU&&E<aY)))y dT)c9=e7(aT);bm aY=E;kU=n;cW(mv,cZ);ch=Y;jW=k;c7=E;}}T kU;bj qg(dQ fd,H ac,C*mv,kq bt){W eX=h;T lE(b,fd,ac,J<=18?30000:4096,h,mv,ch,jW,c7,l,&eX,bE 0,h)&&eX;
}using qi=W(*)(H,H,H,C*,S&,S&,S&,H);bU W rQ(qi kQ bt){C X a8;S jS,E=0;W fZ=h;A(kQ(bE bE a6,X,aT,l)){fD(X);cp;}H b=dF(aP?fa:50000LL*(J-1)),s=bE r=1e9;co<9 dC B y!kQ(b,2.0e-6,a6,X,aT,l))aK;cp;A(dT){fD(X);A gg>0){H cT=dF(Y);A(eQ(cT-b)<=b*1e-9){i2=n;bZ(b*gg)<1.0?s:r)=b;
b=pU?iD:cT);A(s>0.0&&r<=s*(1.0+1e-6))aK;ex;dB{H mh=a6,e8=a6*2.0 dA=h ba K=0;K<28 dC K y!kQ(b,2.0e-6,e8 pa a2=n;bZ mh=e8;e8*=2.5 m a2)aA(C K=0;K<12 dC K){H Q=0.5*(mh+e8)x kQ(b,2.0e-6,Q pa e8=Q cc mh=Q;}}H cT=dF(aP?fa:Y);A(eQ(cT-b)<=b*1e-5)aK;b=pU?iD:cT);
iM lX(v aF&b4,dQ fn,aF&d3 bt,C cj=-1,C n0=-1,cL*c4 fT,cL*d1 fT){C G=o(b4)x G){d3 aU T n m G==1){d3=b4;ai}C K=G+1;H g3=1e-6;cL Q(K*K,0.0);A(cj>=0&&cj<J)dr{H c=aS(cj,b4[B],b);Q[G*K+B]n6 m n0>=0&&n0<J)dr{H c=aS(b4[B],n0,b);Q[B*K+G]n6;}dr aL b4[B];d(V,G)A(B!=V&&!ef[D][b4 c2){
H c=aS(D,b4[V],b)-fn*h3[D][b4 c2;Q[B*K+V]n6;}}H ho=g3*40.0;dr{Q[B*K+B]=1e18;d(V,G)A(B!=V&&ef[b4 ae[b4 c2)Q[B*K+V]=ho;}Q[G*K+G]=1e18;aF av x jI(K,K,Q,av,l,c4,d1)q aF b2(K,-1);cw dK;d(B,K)A(b2[B]<0){aF E ba Z=B;b2[Z]<0;Z=av[Z]){b2[Z]=1;E.z(Z);}dK.z(cn(E));}
aA(C F=o(dK);F>1 bH;--F){bc-1,a=-1,Z=-1,a1=-1;H ao=1e30;d(B,o(dK))A(!dK[B]cF&&(M<0||dK[B]bB<dK[M]bB))M=B;v t&aa=dK[M];C ic=o(aa);d(be,o(dK))A(be!=M&&!dK[be]cF){v t&gn=dK[be];C s=o(gn);d(B,ic)aL aa[B],d4=aa[(B+1)%ic];H hi=Q[D*K+d4];d(V,s){C O=gn[V],pL=gn[(V+1)%s];
H i=Q[D*K+pL]+Q[O*K+d4]-hi-Q[O*K+pL];A(i<ao){ao=i;a=be;Z=B;a1=V;}}aI a<0)aK;v t&gn=dK[a];C s=o(gn);aF gD;gD.f2(s+ic);aR(f,0,a1)gD.z(gn[f]);dw(f,ic)gD.z(aa[(Z+f)%ic]);bq(f,a1+1,s)gD.z(gn[f]);dK[a]=cn(gD);dK[M]aU}d3 aU d3 .f2(G);d(i,2)fz E:dK)A(!E cF){bc-1;
d(B,o(E))A(E[B]==G)M=B;A((M>=0)!=(i==0)a0 bq(f,(M>=0?1:0),o(E)){C O=E[((M>=0?M:0)+f)%E bB];A(O<G)d3 .z(b4[O]b0 T o(d3)==G;al lU(C*X y!aW||J<=2)T;S aT;kS(X,aT);C e3=0;W kE=(dT);bk aw=kE?e7(aT):-1.0L;S aY=E;bq(e,1,J){C a4=X[e],K=X[e+1],w=X[e==1?J:e-1];Y+=bf[w][a4]-bf[a4][K];
k+=bu[w][a4]-bu[a4][K];E+=(jj-ap[a4])*ax[a4]-ap[a4]*(iy-ax[a4]);A(dT){bk M=e7(aT)x kE||M>aw){kE=n;aw=M;e3=e;aY=E;}bY!kE&&E<aY){aY=E;e3=e;aI e3>0)rotate(X+1,X+1+e3,X+J+1);}W lK(b7,v cU&rx,dQ ac hF ry bt);bU bM k1(C*X){l6 X);eE||am>bX(1.035))T;H en el 35&&am>a7 et{
ph=0,aY=0;H e3 eG;dw(F,J)aL P.ab,s=aM,r=aG;aD(c,c8[D])s=j(s,P.cb+1);kx r=g(r,P.cb-1);aR(E,s,r)A(E!=F){hD F,E,em);S Y,k,G;jT(P,em,Y,k,G);A(G>=0 a0 H e=(b*Y hG k-a6*G)/(-G*a6);A(e>e3&&iJ){e3=e;hX=Z;jZ=a1;ja=bn;cB=Y;dh=k;aY=G fV hX<0)aK;P.lB(hX,jZ,ja,cB,dh,aY);
en}eE){cW(X,P.X);ds}bj je(b7,v cU&a3,dQ ac hF l,W&bV,W&b2){bV=b2=h;C aJ=o(a3);A(aJ<2||aJ>13||fw q C F=a3 .front().cX,N=a3 .back().dY,kY=P.d8,k0=P.dO;W qD=(dP==aJ);C d2[13],jD[13],eX[13],dk[13],cf[13];S ec[13],cm[13];aq af eC[13],hc[13];aO gQ[13]={},nr[13]={
};iI{C Z=a3[B].cX,a1=a3[dS;d2[B]=a1-Z+1;jD[B]=bb Z];eX[B]=bb a1];ec[B]=P.bl[a1]-P.bl[Z-1];cm[B]=P.cQ[a1]-P.cQ[Z-1];ev F,e=N-d2[B]+1;eC[B]dp hc[B]dp d(f,d2[B])aL bb Z+f];w=j(w,aM-f);e=g(e,aG-f);eC[B]dq hc[B]kz}dk[B]=w;cf[B]=e;}iI d(V,B)A(eC[V].f3(hc[B]cP){
gQ[B]fv V;nr[V]fv B m qD)iI{dk[B]=j(dk[B],F+gO(gQ aV);cf[B]=g(cf[B],N-gO(nr aV);A(dk[B]>cf[B]q}as aX a8,eT a8;S cB=dU,dh=P.dW,aY=am;W fK=h;t ca=bD bT a){W f9=n;d(f,aJ)A(a[f]!=f){f9=h;aK m f9){b2=n;T;}cW(aX,P.X);bc F;d(f,aJ)aR(G,a3[a[f]].cX,a3[a[f]].dY)aX[M++]=cq;
n4)T cs>a7)bV=n;A(o7(aT,cB,dh,aY,aH)){cB=Y;dh=k;aY=E;fK=n;cW(eT,aX b0;t lH=bs B,C V)->H{T aH?0.0:aS(B==aJ?kY:eX[B],V==aJ+1?k0:jD[V],b);};{H i4[14][14],pM[14],fN[14];iI{pM[B]=lH(aJ,B);fN[B]=lH(B,aJ+1);d(V,aJ)i4[eo=B==V?-1e18:lH(B,V);}C gN=1<<aJ;v H eR eG;aq H ar[(1<<13)*13];
aq iW bz[(1<<13)*13];as ka[1<<13];aq S jl[1<<13];fj(ar,ar+gN*aJ,eR);ka[0]=0;jl[0]=0;bq(Q,1,gN){ev Q&-Q,B=jX(w);ka[Q]=ka[Q^w]+d2[B];jl[Q]=jl[Q^w]+ec[B];}iI A(!gQ[B]&&F>=dk[B]&&F<=cf aV ar[(1<<B)*aJ+B]=pM[B];bq(Q,1,gN-1){bc F+ka[Q],dN=(gN-1)^Q;W jA=h ba Z=dN fP A(M>cf[jX(Z)]){
jA=n;aK m jA a0 v H*ha=&ar[Q*aJ];C gu[14],E=0 ba Z=Q fP{ev jX(Z);A(ha[w]>ge)gu[E++]=w m!E a0 S rj=jl[Q]ba Z=dN fP aL jX(Z);A(M<dk[D]||M>cf[D]||(Q&(C)gQ[D])!=(C)gQ[D]a0 H eV=-ac*rj*cm[D],ao=eR;C aZ=-1;d(f,E){ev gu[f];H O=ha[w]+i4[w][D]nK aZ=w;aI aZ>=0){C B=(Q|(1<<D))*aJ+D;
A(ao+eV>ar aV{ar[B]=ao+eV;bz[B]=(iW)aZ;}}}}C a4=gN-1,w=-1;H ao=eR;iI A(ar[a4*aJ+B]>ge&&ar[a4*aJ+B]+fN[B]>ao){ao=ar[a4*aJ+B]+fN[B];w=B m w<0 q C a[14]ba f=aJ-1,E=a4;f>=0;--f){a[f]=w;bc bz[E*aJ+w];E^=1<<w;w=M;}ca(a)m!fK q hu(P.X+F,eT+F,g0(C)*(dP));P.g4(cB-dU,dh-P.dW,aY-am,dD;
ds ai bj rT(b7,v cU&a3,H b hF l){W bV=h,b2=h;A(aH)T je(P,a3,bE a6,n,l,bV,b2);H ac=am>=bX(0.96)?kO():a6;A(je(P,a3,b,ac,h,l pb je(P,a3,b,j(a6,ac*0.35),h,l,kl||!bV q aA(H Q:{2.5,8.0,25.0,90.0}y fw)aK;A(je(P,a3,b,ac*Q,h,l,kl||!bV)bZ eF}bU cU oM(cN,aF az){eD(cx(az));
az.erase(unique(cx(az)),az.fu;cU mT;C E=F;aD(Z,az)A(Z>=E&&Z<N){mT.b3(E,Z);E=Z+1;}mT.b3(E,N);T mT;}bU cU m1(v b7,cN,C aJ,H b,W aH,e0&aN,C mm){C g9=dP;aJ=g(aJ,g9);eg fg;fg.f2(g9-1);bq(G,F,N)aL cq,O=iC+1];H K=aH?0.0:(aS(D,O,b));A(mm!=0&&ad*gc>fy*au)K-=(kv)*a6*20.0;
A(mm==2)K+=nH 0.6);fg.b3(K,G);}aF az;A(mm==3&&o(fg)>aJ-1){C mB=g(o(fg),3*(aJ-1));ed(fg,mB);d(B,mB)bW(fg[B],fg[b8 B,mB-1)])cc ed(fg,aJ-1);d(B,aJ-1)az.z(fg[dS);T oM(F,N,cn(az));}bU C rO(v b7,v cU&rC,cU&d3,W*cY){dg(cY eK(W)fS;d3 aU af my,d4;my dp d4 dp C iq=0;
aA(t[K,k]:rC y o(d3)>=130)aK;A(K<1||k>J||K>k||cY[K-1]||cY[k+1]a0 C g9=k-K+1;A(o(d3)+1>J-(iq+g9)+1 a0 W cy=h;l4 aL bb M];A(cY[M]||dL[D]||my fQ){cy=n;aK;aI cy a0 af lW,bv;lW dp bv dp l4 aL bb M];lW dq bv kz bv.g2(cS[D]cP m bv.f3(d4 cP a0 d3 .b3(K,k);d4 .g2(lW cP;
my.g2(bv cP;iq+=g9;l4 cY[M]=n;}eD(cx(d3));T iq;bj lK(b7,v cU&ha,dQ ac hF bP bt){aq W cY a8;cU aZ;C iq=rO(P,ha,aZ,cY),G=o(aZ);A(G<2 q A(kW)aR(M,aZ.front().cX,aZ.back().dY)A(dL[bb M]]q as ce a8,m3 ah,ch[p],oD[p],oE[p],fF a8,lx a8,eP a8;aq S cC[p],bo[p],ec a8,cm a8,kc a8,kd a8;
C Q=0;dw(M,J)A(!cY[M]){m3[bb M]]=Q;ce[Q++]=bb M];}C cE=Q+1;A(G>cE q fj(fF,fF+cE,-1)ba M=1,B=0,Y=0;M<=J;++M y B<G&&M==aZ[B].cX){ch[B]=Y;fF[Y]=B++m!cY[M])++Y;}C s=0,r=Q;A(kW){eY(Y,ch[0]-1,0)A(dL[ce[Y]]){s=Y+1;bZ bq(Y,ch[G-1],Q)A(dL[ce[Y]]){r=Y;bZ}C aj=r-s+1;
A(aj<G q dr{t[K,k]=aZ[B];cC[B]=P.bl[k]-P.bl[K-1];bo[B]=P.cQ[k]-P.cQ[K-1];ev s,e=r;l4{aD(c,c8[P.X[M]])A(P.cb<K)w=j(w,m3[c]+1);aD(c,cH[P.X[M]])A(P.cb>k)e=g(e,m3[c]);}oD[B]=w;oE[B]=e;}ec[0]=kc[0]=cm[Q]=kd[Q]=0;d(B,Q){ec[c1=ec[B]+ap[ce ae;kc[c1=kc[B]+(fF[B]>=0?cC[fF ae:0);
}eY(B,Q-1,0){cm[B]=cm[c1+ax[ce ae;kd[B]=kd[c1+(fF[c1>=0?bo[fF[c1]:0);}aA(C Y=0,F=0;Y<cE;++Y){lx[Y]=Y+1+F;A(fF[Y]>=0)F+=aZ[fF[Y]].dY-aZ[fF[Y]].cX+1;}cL hv(G*aj,1e18);C pG=g(iq,10);dr{t[K,k]=aZ[B];C qv=bb K],cz=bb k];aR(Y,oD[B],oE[B]){A(!aW&&Y!=ch aV{W a2=n;
aR(f,0,k-K)aL bb K+f];A(lx[Y]+f+pG<aM||lx[Y]+f-pG>aG){a2=h;aK;aI!a2 a0}C oS=Y?ce[Y-1]:J,bz=Y<Q?ce[Y]:J;H bg=aH?0.0:(aS(oS,qv,b)+aS(cz,bz,b)-aS(oS,bz,b));H bV=ec[Y]+bP*(kc[Y]-(ch[B]<Y?cC[B]:0));H jt=cm[Y]+bP*(kd[Y]-(ch[B]>Y?bo[B]:0));
hv[B*aj+(Y-s)]=-(bg-ac*(bo[B]*bV+cC[B]*jt)b0 aF lP x jI(G,aj,hv,lP,l)q W f9=n;dr A(lP[B]+s!=ch aV f9=h;A(f9 q fj(eP,eP+cE,-1);dr eP[lP[B]+s]=B;as aX a8;aX[0]=aX[J+1]=J;bc 1;d(Y,cE){A(eP[Y]>=0)aR(Z,aZ[eP[Y]].cX,aZ[eP[Y]].dY)aX[M++]=bb Z];
A(Y<Q)aX[M++]=ce[Y]m M!=J+1 q n4||!o7(aT,gV,aH)q P.ey(aX);ds ai}aF gy(v b7,H b,C mf);bU W q5(b7,cN,v char*fb,dQ ac,W&bV,W&b2){bV=b2=h;C d2=dP;A(d2<3 q as ci[p],dZ[p],bx[p],cT hK S jp ah,jq ah;bc 0,a=0;fO(fb[G]?ci[M++]:dZ[a++])=cq x M||!a||(fY*(a+1)>32768 q jp[0]=jq[0]=0;
d(B,M){jp[c1=jp[B]+ap[ci ae;bx[B]=0;}d(V,a){jq[V+1]=jq[V]+ap[dZ c2;cT[V]=0 m ck)d(B,M)d(V,a){A(cD[ci ae.dv(dZ[V]))bx[B]=V+1;bm A(cD[dZ c2 .dv(ci aV)cT[V]=j(cT[V],B+1);}C ce=a+1,m7=(fY*ce*2;v H eR eG;aq H ar[65536];aq iW bz[65536];fj(ar,ar+m7,eR);
C kY=P.d8,k0=P.dO x bx[0]&&aB[ci[0]]<=F&&F<=a5[ci[0]])ar[ce*2]=aS(kY,ci[0],b)x cT[0]&&aB[dZ[0]]<=F&&F<=a5[dZ[0]])ar[3]=aS(kY,dZ[0],b);aR(B,0,M)aR(V,0,a){A((!B&&!V)||(B==M&&V==a)a0 C aw=(B*ce+V)*2;H iX=B?ar[aw]:eR,iY=V?ar[aw+1]:eR;
W ig=iX>ge,e9=iY>ge x ig&&!e9 a0 C bQ=F+B+V,qy=B?ci[B-1]:J,qz=V?dZ[V-1]:J;S bL=jp[B]+jq[V];t oh=bs c,C cJ){H ao=ig?iX+aS(qy,c,b):eR;iW cz=0;A(e9){H O=iY+aS(qz,c,b)nK cz=1;}}H pC=ao-ac*(ax[c]*bL);A(pC>ar[cJ]){ar[cJ]=pC;bz[cJ]=cz;}};
A(B<M&&V>=bx[B]&&aB[ci ae<=bQ&&bQ<=a5[ci ae)oh(ci[B],((B+1)*ce+V)*2);A(V<a&&B>=cT[V]&&aB[dZ c2<=bQ&&bQ<=a5[dZ c2)oh(dZ[V],(B*ce+V+1)*2+1);}C ho=(M*ce+a)*2;H hm=ar[ho]>ge?ar[ho]+aS(ci[M-1],k0,b):eR;H jE=ar[ho+1]>ge?ar[ho+1]+aS(dZ[a-1],k0,b):eR;A(hm<ge&&jE<ge q C K=jE>hm,gU=M,ni=a;
as aX a8;cW(aX,P.X);W f9=n;eY(G,N,F){iW bQ=bz[(gU*ce+ni)*2+K];C O=K?dZ[--ni]:ci[--gU];A(O!=cq)f9=h;aX[G]=O;K=(C)bQ m f9){b2=n;eF}n4 q A(E>a7){bV=n;eF}eE&&!j6(aT,gV)q hu(P.X+F,aX+F,g0(C)*d2);P.g4(Y-dU,k-P.dW,E-am,dD;ds ai bj rf(b7,cN,v char*fb,dQ l){H ac=am>=bX(0.99)?kO():a6;
W bV=h,b2=h;A(kt,ac pb kt,j(a6,ac*0.35),kl||!bV q H s=ac,r=ac*2.5 ba K=0;K<5 dC K y kt,r,bV,b2))ai A(!bV)aK;s=r;r*=3.0 m!bV)aA(C K=0;K<4 dC K){H h2=iD;A(kt,h2,bV,b2))ai(bV?s:r)=h2;}eF bj ra(b7,H&b bt,e0&aN,W dG y J<6||fw q km;aq char fb a8;t mN=bD cN y!rf(P,F,N,fb,b,l)q cp;
en ai};t m6=bD cN,C Z,C a1){F=j(1,F);N=bd N);ev dP,M=a1-Z+1,a=w-M;A(w<4||M<1||a<1||(fY*(a+1)>32000 q n5 w);aR(G,Z,a1)fb[G]=1;T mN(dD;};C aJ=(aW||eh>=80)?g(75,j(16,J/4)):g(48,j(12,eh/2));el(dG?10:6)bH et{t iA=gy(P,b,16)dA=h;co<g(o(iA),f?4:(dG?8:5))&&!a2 dC B){
C Q=iA[B],F=j(1,Q-aJ+1),N=bd Q+aJ),D=X[Q],O=X[Q+1];d(V,g(3,c0[D]))ei[dy[D]c2;A(M>Q&&M-Q<=125)N=j(N,bd M+6));}d(V,g(3,cu[O]))ei[e5[O]c2;A(M<=Q&&Q-M<=125)F=g(F,j(1,M-6));}bO((Q-F+2)*(N-Q+1)>32000 y Q-F>N-Q)++F;bm--N m m6(F,N,F,Q)){a2=n;bZ l1 2,c0[D])&&!a2 dC V)ei[dy[D]c2;
A(M<Q&&Q-M<=85){C a=31000/(Q-fY-2,Z=j(1,M-12);a2=m6(Z,bd Q+g(aJ,j(8,a-(M-Z)))),M,Q-1 b0 l1 2,cu[O])&&!a2 dC V)ei[e5[O]c2;A(M>Q+1&&M-Q-1<=85){C a=31000/(M-Q)-2,a1=bd M+12);a2=m6(j(1,Q-g(aJ,j(8,a-(a1-fY))+1),a1,Q+1,M-1)fV!a2)aK m ck&&!dd)el(dG?4:2)bH et aL X[dm)],E=D;
aF b9={D};bO(o(b9)<36&&!c8[E]cF){E=c8[E][bG(o(c8[E]))];b9 .z(E);}E=D;bO(o(b9)<36&&!cH[E]cF){E=cH[E][bG(o(cH[E]))];b9 .z(E);}bc o(b9);A(M<3 a0 C s=J,r=1;aD(Z,b9){s=g(s,bN[Z]);r=j(r,bN[Z]);}C Q=bd M+30000/(fY),F=j(1,s-j(0,Q-(r-s+1))/2),N=bd F+Q-1);F=j(1,N-Q+1);
n5(dP));aD(Z,b9)A(bN[Z]>=F&&bN[Z]<=N)fb[bN[Z]]=1;mN(dD m iN{bc g(24,j(6,J/20)),Q=bd M+28000/(fY),F=Q>=J?1:dm-Q+1),N=bd F+Q-1);eg O;O.f2(dP);fO O.b3(aS(X[cO,bi,b)+aS(bi,X[dt,b)+nH 0.5),G);C G=g(M,o(O)/2);A(G>=2){ed(O,G);n5(dP));dr fb[O[dS]=1;mN(dD;}iM oF(b7,cN,dQ rk bt){
C Q=dP;A(Q<8||Q>180||fw q A(!aW){fO A(aB[cq]>F||a5[cq]<N q af i;i dp fO aL cq;A(i fQ q i.g2(cS[D]cP;}}aF b4(P.X+F,P.X+N+1),b5 x lX(b4,b,rk,b5,l,P.d8,P.dO)q as aX a8;cW(aX,P.X);d(B,Q)aX[F+B]=b5[B];S aT dA x df(aX,hE q eE&&!j6(aT,gV)q P.ey(aX);ds ai}bU aF gy(v b7,H b,C rX y J<2)T{
};eg O;O.f2(J-1);bq(G,1,J)A(!(dL[cq]&&dL[iC+1]]))O.b3(nL,G);A(O cF)bq(G,1,J)O.b3(nL,G);C fr=g(rX,o(O));ed(O,fr,n);aF e;e.f2(fr);d(B,fr)e.z(O[dS);T e;}dI qo{iP&K;H b,mf;C d0[7]={},rS=0;W f3(C aQ,H jF){C hs=C(min_element(d0,d0+aQ)-d0);C F=d0[hs];S os=cr[F],bL=0;
C oN[7],oO[7];bq(B,1,aQ){C Z=d0[(hs+1)%aQ],a1=J;d(V,aQ)A(d0[V]>Z&&d0[V]<a1){a1=d0[V];hs=V m a1==J q oN[B]=Z;oO[B]=a1;bL+=(os-cr[Z])*(eN[a1]-eN[Z]);os+=cr[a1]-cr[Z]m jF<=a6*bL||K.du+bL>a7 q gt a;cW(a bC,K.X);bq(B,1,aQ)aR(V,oN[B]+1,oO[B])a[++F]=K.X[V]x fD(a bC)q K.ey(a bC);
b=dF(K.ew);ai bj oe(C aQ,H jF y(++rS&511)==0 dn>=mf)ai C G=d0[aQ-1],D=K.bi;jF-=aS(D,K.X[dt,b);A(aQ>=5&&(aQ&1)){H i=jF+aS(D,K.X[d0[0]+1],b);A(i>0.0&&f3(aQ,i))T n m aQ>=7 q d(B,g(aQ<3?12:5,c0[D])){C O=dy[D][B],N=K.bN[O]-1 x N||find(d0,d0+aQ,N)!=d0+aQ a0 H cE=jF+aS(D,O,b);
A(cE<0 a0 d0[aQ]=N;A(oe(aQ+1,cE))ai}eF}bM rJ(){aA(C G:gy(K,b,160)y b1()>=mf)T;d0[0]=G;oe(1,0.0 b0};bU W qx(b7,H&b,W go,eO)nE q bT X=P.X;t lk=bD){ds en ai};S ak;hD N,E,em)cs>N?(E<=a5[b6]):(E>=aB[ab])){jT(P,em,ak)kr iJ){kw T lk();aI go&&N>F&&(E>N?(E<=a5[ab]):(E>=aB[b6]))){
qc(P,F,N,E,ak)kr P.qM(F,N,E)){P.qt(F,N,E,ak);T lk();aI go&&E>N+1&&N>F){S Y,k,G;P.k5(ej;P.k5(N+1,E,Y,k,G);bK+=Y;cR+=k;bL+=G;ez(d8,b6,d8,ab,bK,cR);ez(ab,X[E],b6,dO,bK,cR);ez(dO,nA,bK,cR)kr P.kH(dD&&P.kH(N+1,E)){gI(P.X+F,P.X+N+1);gI(P.X+N+1,P.X+E+1);P.g4(ak,F,E);
P.kR();T lk(b0 eF bj rK(b7 bt,C ay=18 y J<4 q km,go=(dl>0.35);A(go)P.kR();H en t cy=gy(P,b,16);t hU=bD eO){T qx(P,b,go,F,N,E);};t ca=bs s,C r,W h9)aL X[s],O=X[r];d(V,g(ay,cu[D])){C a=bN[e5[D]c2;l5 a>r?a:a+1))ai}d(V,g(ay,c0[O])){C a=bN[dy[O]c2;l5 a<s?a:a-1))T n m h9){
aD(E,cy)l5 E>r?E:E+1))ai l5 1)||hU(s,r,J))ai}eF};ku{C Z=ab;d(B,g(ay,c0[Z]))pe aC=ca(F+1,M-1,n);bm A(M<F&&B<g(ay,8)){aD(E,cy)A(!aC&&E>=M&&E<F)aC=hU(M,E,F)x aC&&M>1)l1 ay,c0[X[M-1]])&&!aC;++V){C a=bN[dy[X[M-1]]c2-1 pg m!aC&&F<J)l1 ay,cu[X[F+1]])&&!aC;++V){C a=bN[e5[X[F+1]]c2 pg;
aI aC){cp;bZ}}el g(o(cy),18)bH et ct=cy[f];A(F<1||F>=J a0 C Z=ab;d(B,g(8,c0[Z]))pe{aA(C E=M;E<=J pd ba E=1;E<=F pd;bY M<F)aA(C a=M;a<F&&!aC;++a)aC=hU(M,a,F);A(aC){cp;bZ}}aA(C N=2;N<=J dC N){C O=b6;d(B,g(ay,cu[O]))ei[e5[O]ae;A(M<N-1&&ca(M+1,N-1,h)){cp;bZ}}
T fZ d7 qb(v b7,eO,C a[3],C av[3],S&bK,S&cR,S&bL){eM=F;d9=N;eI=E;av[0]=bb E];av[1]=P.ab;av[2]=P.b6;A(pY])m d9>eI){bW(d9,eI);bW(av[1],av[2])m pY]);}t kT=bs B){T B==eM?av[0]:(B==d9?av[1]:(B==eI?av[2]:P.X aV);};C b2[6]={eM-1,eM,d9-1,d9,eI-1,eI};C d4=(C)(unique(b2,b2+6)-b2);
bK=cR=0;d(f,d4){C G=b2[f];bK+=bf[kT(G)][kT(G+1)]-bf[cq][iC+1]];cR+=bu[kT(G)][kT(G+1)]-bu[cq][iC+1]];}S e9=P.bl[d9-1]-P.bl[eM],ea=P.cQ[d9-1]-P.cQ[eM],h4=P.bl[eI-1]-P.bl[d9],by=P.cQ[eI-1]-P.cQ[d9];t nd=bs r2,C n1,C n2){
T ap[r2]*(ea+by+ax[n1]+ax[n2])+ap[n1]*(by+ax[n2])+ax[n1]*e9+ax[n2]*(e9+h4);};bL=nd(av[0],av[1],av[2])-nd(bb eM],bb d9],bb eI])bR W qL(v b7,v C a[3],v C av[3]y!ck)ai t dM=bs c){T c==av[0]?eM:(c==av[1]?d9:(c==av[2]?eI:P.cb));};d(f,3){
aD(c,cH[av[f]])A(dM(c)<=a[f]q aD(c,c8[av[f]])A(dM(c)>=a[f]q}ai bj rL(b7 bt,C ay=14 y J<3 q km;H en aA(C F=1;F<=J dC F){C iV=ab;A(dL[iV]a0 d(qB,g(ay,cu[iV])){C N=bN[e5[iV][qB]]+1;A(N<1||N>J||N==F||N<aB[iV]||N>a5[iV]a0 C h9=b6;A(dL[h9]a0 d(qC,g(ay,cu[h9])){
C E=bN[e5[h9][qC]]+1 cs<1||E>J||E==F||E==N||E<aB[h9]||E>a5[h9]a0 C fM=X[E];A(F<aB[fM]||F>a5[fM]||dL[fM]a0 C a[3],av[3];S ak;qb(P,F,N,E,a,av,ak)kr qL(P,a,av)){bb eM]=av[0];bb d9]=av[1];bb eI]=av[2];P.g4(ak,eM,eI);ds en cp;goto rm;}}}rm:;iM hZ(b7 hF l,W g7=h){
km;H en t i9=bD){eE){ds en}};t kD=bD hC)->W{A(aH)T bL<0;A(am+bL>a7 q T am>a7||nP(P,ak,b);}ba bQ=0;bQ<4 dC bQ){W fK=h;C ri=(aH||g7)?g(J-1,20):g(J-1,6)ba F=1;F<=J dC F)aL ab x jR){ph=0,aY=0;H aw eG;t iU=bs E y E<1||E>J||E==F||E<aM||E>aG)T;hD F,kn x kD(ak))T;
H K=b*bK hG cR-a6*bL;A(K>aw&&iJ){aw=K;hX=Z;jZ=a1;ja=bn;cB=bK;dh=cR;aY=bL;}};d(B,cu[D])ei[e5[D]ae;iU(M<F?M+1:M);}d(B,c0[D])ei[dy[D]ae;iU(M>F?M-1:M)m hX>0){P.lB(hX,jZ,ja,cB,dh,aY);i9();fK=cp;ex;}}aA(C d2=(aH||g7?1:2);d2<=ri&&F+d2-1<=J;++d2){C N=F+d2-1,O=b6;
W c6=h;t jg=bs E)->W nE||(E>N?E>fU:E<aM)q hD N,kn x kD(ak)||!iJ q kw i9();ai};A(aH||g7){C b5=(J>250&&d2>5)?2:1,h1=bd fU),ia=j(1,aM);bq(G,F,N)h1=g(h1,a5[bi]+N-G);aR(G,N+1,h1)A(G-d2<aB[bi]){h1=G-1;bZ aA(C E=N+1;E<=h1&&!c6;E+=b5)c6=jg(E);aR(G,F+1,N)ia=j(ia,aB[bi]-(G-F));
eY(G,F-1,ia)A(G+d2>a5[bi]){ia=G+1;bZ aA(C E=F-1;E>=ia&&!c6;E-=b5)c6=jg(E)cc{co<g(cu[D],24)&&!c6;++B)ei[e5[D]ae;c6=jg(M>N?M:fY;}co<g(c0[O],24)&&!c6;++B)ei[dy[O]ae;c6=jg(M<F?M:M-1);aI c6){fK=cp;bZ}}ku aL ab,ib=bd aG);aR(N,F+1,ib)A(aB[b6]<=F){S ak;li(P,ej;A(kD(ak)&&P.lb(dD){
P.lN(ej;i9();fK=cp;D=ab;ib=bd aG)fV!jR&&(!dd||g7||kI<=0)c3 W aC=rK(P,l,dd?10:(g7?20:14));A(aC){fK=cp;i9();}kI=aC?0:2;bY kI>0)--kI;A((dl>0.45||aH||g7||kK<=0)c3 P.kR();W aC=h;t m5=bD cN y N<=F+1||N>a5[ab]||F<aB[b6]q S ak;nQ(P,ej;A(kD(ak)&&P.kH(dD){P.oC(ej;P.kR();
i9();aC=fK=cp;ai}eF}x aH&&dl>0.45){ku aL ab;d(B,g(24,c0[D]))ei[dy[D]ae;A(M>F+1&&m5(F+1,M))aK;A(M<F-1&&m5(M+1,F))bZ aI!aC||g7||aH)ku aR(N,F+2,J){A(N>a5[ab])aK;m5(dD;}kK=aC?0:5;bY kK>0)--kK x jR&&(dd||ma||g7||kJ<=0)c3 W aC=rL(P,l,(dd||ma)?16:10);A(aC){fK=cp;
i9();}kJ=aC?0:5;bY kJ>0)--kJ x fK)bZ T fZ;bj rY(b7,H&b,ko;A(aW){aq v C rM[]={2,3,4,6,8};el(dG?22:10)bH et{C b5=b8 bd 22),bd dG?160:95)),F;A(an&&f<6&&J>=30){C ay=rM[bG(5)],rh=b8 1,ay-1)*J/ay;F=dJ(rh-b5/2+b8-8,8),1,J-b5+1)cc F=dm-b5+1);H fn=(an&&(f&1))?(f%4==1?0.35:1.5)bJ;
A(oF(P,F,F+b5-1,b,fn,l l2 dB{cU jd ba K=1;K<=J;){af i{};C k=K;bO(k<=J&&!i.dv(bb k])&&!dL[bb k]]){i.g2(cS[bb k]]cP;++k m k-1>=K+1)jd.b3(K,k-1);K=(k==K)?K+1:k;}el g(o(jd),dG?16:6)bH et{t[F,N]=jd[bG(o(jd))];A(dP<8 a0 A(dP>100){F=b8 F,N-80);N=F+80;}
H fn=an?(f%3==0?0.0:(f%3==1?0.35:1.2))bJ;A(oF(P,F,N,b,fn,l l2}iM rZ(b7 hF&b,ko;H ac=am>=bX(0.99)?kO():a6;t oR=bD v cU&aZ,H bP y aZ bB<2)T;A(lK(P,aZ,b,aH?a6:ac,aH,bP,l)||(!aH&&am>=bX(0.90)bH&&lK(P,aZ,b,j(a6*4.0,ac*3.5),h,bP,l)l2};C s=1,r=J;A(kW){C Q=0;aA(t[K,k]:mz)A(k-K+1>Q){
Q=k-K+1;s=K;r=k m Q<10 q}C eC=r-s+1,jK=g(eC/3,aW?(dG?120:70):g(40,j(6,eh/2)));A(jK<2 q t dj=bs G){T aS(iC-1],cq,b)+nL;};cU aZ;eg O;t m8=bD eg&a,C G,H bP){ed(a,G);aZ aU dr aZ.b3(a[dS,a[dS);oR(aZ,bP);};A(an&&!aH){jN O.b3((ap[cq]*(H)iy+ax[cq]*(H)jj)*(1.0+0.05*aN.jV()),G);
eD(cx(O))x hI)m8(O,g(eC,jK*2),0.5);bm{bc j(4,eC/3);eg K;d(B,M)K.b3(dj(O[dS),O[dS);m8(K,g(M,b8 10,28)),1.0);aI!aH c3 O aU jN O.b3(dj(G)+nH 0.4),G);m8(O,g(eC,jK*2),1.0)m iN{C N=!bG(3)&&eC>=24?2:1;aZ aU aA(C G=s;G+N-1<=r;G+=N+1)aZ.b3(G,G+N-1)ba B=o(aZ)-1;B>0;
--B)bW(aZ[B],aZ[bG(B+1)]);A(o(aZ)>jK)aZ.gH(jK);oR(aZ,hI?1.0 bJ);iM rb(b7 hF&b,ko;t ca=bD v cU&a3 y b1()<l&&rT(P,a3,b,aH,l l2};A(J>=3 c3 C aJ=bd dG?12:10),jc=j(2,aJ/2);cU a3 ba F=1;F<=J-aJ+1 bH;F+=jc){a3 aU bq(G,F,F+aJ)a3 .b3(G,G);ca(a3)m J>aJ){a3 aU aR(G,J-aJ+1,J)a3 .b3(G,G);
ca(a3);aI J>12 c3 ca(m1(P,1,J,dG?13:12,b,aH,aN,0));ca(m1(P,1,J,12,b,aH,aN,1));t iA=gy(P,b,24);el g(o(iA),dG?10:4)bH et{aF az={iA[f]};C rR=aW?J:g(120,j(20,eh/2))ba V=0;V<o(az)&&o(az)<12;++V){d(i,2)aL bb az[V]+i],count=i?cu[D]:c0[D];d(B,g(count,10)){
bc i?P.bN[e5[D]ae:P.bN[dy[D]ae-1;A(M&&M<J&&abs(M-iA[f])<=rR&&find(cx(az),M)==az.fu{az.z(M);bZ}aI o(az)<4 a0 eD(cx(az));ca(oM(az.front()+1,az.back(),az));}el(dG?16:8)bH et{C b5=b8 bd 18),J),F=dm-b5+1);ca(m1(P,F,F+b5-1,dG?b8 11,13):11,b,aH,aN,f%4));}iM is(b7,W aH,ko;
H en A(!jR&&J>=6 bH y ra(P,b,g(l,b1()+(hR)*0.55)l3;A((aW||eh>=60)bH&&rY(P,b,g(l,b1()+(hR)*0.45)l3 m!dd&&J>=10 bH&&(aW||eh>=20)&&rZ(P,aH,b,l l3;A(rb(P,aH,b,l l3;T fZ;al oL(b7 bt,e0&aN){as ag a8,eV[p];cW(ag,P.X);t nR=bs&g8,C&eb,S&E){g8=eb=0;S Y,k;d6 ct=ag[G];
eV[F]=G;g8+=j(0,aB[F]-G)+j(0,G-a5[F]);}bI nI eV[D]>=eV[O])++eb;kS(ag,aT);};C g8,eb;S E;nR(g8,eb,E);t jD=bs B,C M,S Z){T(Z>a7?(Z-a7)*a6*100.0 bJ)+B*5.0+M*20.0;};H bw=jD(g8,eb,E),ca=b1()ba B=0;!aP;++B y(B&255)==0 dn>=l)aK;H fE=2.0*pow(2.5e-4,g(cG(b1()-ca)/j(1e-4,l-ca)));
C F=dm),N=dm);A((g8||eb)&&bG(4)){el 8&&F>=aB[ag[F]]&&F<=a5[ag[F]]et{C G=dm);A(G<aB[ag[G]]||G>a5[ag[G]])F=G;}N=dJ(b8 aB[ag[F]],a5[ag[F]]),1,J)m F==N a0 bW(ag[F],ag[N]);C cJ,dM;S aj;nR(cJ,dM,aj);H di=jD(cJ,dM,aj);A(di<=bw||aN.rI()*fE<bw-di){g8=cJ;eb=dM;E=aj;
bw=di x g8&&!eb&&dT&&fD(ag)){P.ey(ag);T;dB bW(ag[F],ag[N]);}al mO(b7 bt,e0&aN,H jf=cG H h8=cG W aH=h){H ca=b1(),nt=l-ca;A(nt<=0.002||J<=2)T;bT X=P.X,*bN=P.bN;t jx=bs D){T bN[e5[D][aN.pI(cu[D])]];};t gF=bs D){T bN[dy[D][aN.pI(c0[D])]];};H i7,lq;A(aH){i7=j(cG 0.02*a7/j(1,J));
lq=1e-4 cc{H cz=j(hY*0.55,kj*0.7),hm=hn(gV);cL cE;el 350&&cE bB<180 et ct=dm),D=ab,E;A(cu[D]&&(f&1)){E=jx(D)cs<F)++E;bY c0[D]){E=gF(D)cs>F)--E cc E=b8 aM,aG)cs==F||E<aM||E>aG a0 hD F,kn;H hl=hn(dU+bK,P.dW+cR,am+bL)-hm;A(hl<-1e-9&&hl>-0.2)cE.z(-hl)m cE bB>=16){
C a=o(cE)/2;ie(cE fW,cE fW+a,cE.fu;cz=cE[a]*0.55;}cz=dJ(cz,8e-5,0.04);i7=cz*jf*0.68;lq=g(i7*0.4,j(1.5e-7,cz*0.035*h8));}H i0=am>a7?8.0+2.0*f7:1.0+f7,fm=bE mb=0.0;t oJ=bD){S a=f1+dU;fm=a>0?log((H)a):-30.0;mb=a>0?1.0/a bJ;};oJ();t g1=bD gW)->H{A(aH)T-(H)E;
H Z=(Y-dU)*mb,gA=(mb>0.0&&eQ(Z)<0.04)?(fm+Z*(1.0-Z*(0.5-Z/3.0))):gg>0?log((H)gg)):-30.0);T gA-a6*E hG k-(E>a7?i0*(E-a7)*a6 bJ);};H kL=g1(gV),fE=i7,h1=log(lq/i7),lG=0.0;C hT=0;S aY=am;as cv a8;A(aH)cW(cv,X);aq H iZ[1025];A(iZ[1]==0.0)dw(a,1024)iZ[a]=log(a/1024.0);
t ls=bD hC)->W{H i=g1(dU+bK,P.dW+cR,am+bL)-kL;A(i>=0.0)ai A(i<-12.0*fE q aO Z=aN.hf();C a=(C)(Z>>54);H a4=(Z&0xFFFFFFFFULL)*2.3283064365386963e-10;T(a?iZ[a]+a4*(iZ[a+1]-iZ[a]):log((a4+1e-12)/1024.0))*fE<i;};t lh=bD y aH){kL=-(H)am;A(am<aY){aY=am;cW(cv,X);
dB{oJ();kL=g1(gV);}ds};t he=bD eO)nE||(E>N?E>a5[b6]:E<aB[ab]))T;hD N,kn;A(ls(ak)&&iJ){kw lh(b0;W fM=!jR;C eU=350,e4=gr>=j(3,J/25)?600:900,j8=960,ne=j8+(dl>0.65?240:(dl>0.35?80:0));C r1=ne+(fM&&!dd?330:0);S ch=dU;C fL=o(iS);t mD=bD){T pf);};t np=bs D,C&s,C&r){
s=aM;r=aG;A(ck){aD(c,c8[D])s=j(s,cb+1);kx r=g(r,cb-1 b0;aF cy=fM?gy(P,dF(dU),44):aF{};aA(aO B=0;;++B y aH&&am<=a7)aK x aH&&(B&63)==0){lG+=am>a7;++hT m(B&4095)==0){H dj=b1();A(dj>=l)aK;H bz=(dj-ca)/nt;fE=i7*exp(h1*bz)x aH&&hT>0){H cY=lG/hT;lG=0.0;hT=0;
A(bz>0.88?(cY>0.0||am>a7):cY>0.3)i0=g(1e6,i0*(bz>0.88?1.6:1.25));bm A(cY<0.08&&am>=bX(0.97))i0=j(0.25,i0*0.85);kL=g1(gV)m fM&&(B&16383)==0)cy=gy(P,dF(dU),44)x aH&&(B&65535)==0&&llabs(dU-ch)>j(5000LL,(f1+ch)/25)){ch=dU;i3(dF(dU)b0 C Q=bG(r1);A(Q<eU)ct=mD(),D=ab,s,r,E;
np(D,s,r);A(s>=r a0 A nC[D])){A n9[D]){E=jx(D)cs<F)++E cc{E=gF(D)cs>F)--E m E<s||E>r)E=b8 s,r)cc{C i=hI?J:bd j(8,eh/2));E=b8 j(s,F-i),g(r,F+i));}he(F,F,E);bY Q<e4)ct,N,E=-1,e=bG(100),K=o(cy)x aW&&!aH&&e>=48){C aC=b8 2,bd 4<<bG(4))),M=dm-aC+1);he(M,b8 M,M+aC-2),M+aC-1);
ex;bY fM&&K&&e<28){C G=cy[bG(g(K,18))],Z=bi x c0[Z]a0 bc gF(Z);A(M>G+1){F=G+1;N=M-1;bY M<G){C a=K>=2&&!hI?cy[bG(K)]:b8 M,G-1);F=M;N=(a>=M&&a<G)?a:b8 M,G-1);E=G cc ex;bY K>=3&&e<60){ev bG(100)<70?g(K,18):K,Z=cy[bG(w)],a1=cy[bG(w)];A(Z==a1 a0 A(Z>a1)bW(Z,a1);
F=Z+1;N=a1 cc{C Z=bG(100),w=b8 2,j(2,g(J-1,Z<45?5:(Z<78?20:j(2,J/3)))));F=dm-w+1);N=F+w-1;}C D=ab,O=b6 cs<1){A nC[O])){A n9[O]){bc jx(D);E=M>N?M:M+1 cc{bc gF(O);E=M<F?M:M-1;dB E=(K&&!hI)?cy[bG(K)]:b8 aM,fU);}he(F,N,E);bY Q<j8)ct=mD(),D=ab,s,r;np(D,s,r);
A(s>=r a0 C N=(!bG(5)&&F<r)?F+1:(nC[D]))?(n9[D])?jx(D)+1:gF(D)-1):b8 s,r));A(N<s||N>r||N==F a0 A(F>N)bW(dD;A(N>a5[ab]||F<aB[b6]a0 S ak;li(P,ej;A(ls(ak)&&P.lb(dD){P.lN(ej;lh();}bY Q<ne)ct=mD();A(F>=J a0 ev bd a5[ab]);
A(w<=F a0 C N=(fM&&dl>0.45&&bG(100)<70&&F>1&&c0[d8])?gF(d8):b8 F+1,hI?g(w,F+j(4,g(60,eh))):w);A(N<=F||N>w||F<aB[b6]a0 S ak;nQ(P,ej;A(ls(ak)&&P.kH(dD){P.oC(ej;lh();dB{C Z=dm-1)x c0[X[Z]]a0 C a1=gF(X[Z])-1;A(a1==Z||!a1||!c0[X[a1]]a0 C bn=gF(X[a1])-1;A(Z<a1 y bn>a1)he(Z+1,a1,bn);
bm A(bn<Z)he(bn+1,Z,a1);bY a1<bn&&bn<Z)he(a1+1,bn,Z);aI aH y am>aY)P.ey(cv);bY aP&&e2>=bX(0.94))f7=dJ(0.5*f7+0.5*i0,bE 200.0);bm f7*=0.5;al rG(b7 bt,e0&aN){eE)T;hZ(P,n,f0(l,0.14),n);eE)T;is(P,n,f0(l,0.14),aN,n);eE)T;mO(P,l,aN,cG cG n);eE){ds T m iN hZ(P,n,l,n);
al rw(b7,e0&aN,C m2 y J<8||m2<=0)T;A(aW&&dl>0.5&&J>=16&&bG(3)!=0){C ea=b8 2,J/3),by=b8 ea+2,2*J/3),pE=b8 by+2,J-2);as a9 a8;kp;C a=1;dw(G,ea)l8 aR(G,pE+1,J)l8 aR(G,by+1,pE)l8 aR(G,ea+1,by)l8 S cE,di,aj dA;df(a9,cE,di,aj,a2);A(a2&&aj<=bX(1.04)){P.ey(a9);ds T;
}}C lM=0,fL=o(iS);S p1=bX(1.04);el m2*14&&lM<m2 et{S ak x dd&&!hI){C g9=b8 1,g(j(1,J/6),30)),F=dm-g9+1),N=F+g9-1,E=b8 aB[P.ab],a5[P.b6])cs>=F&&E<=N a0 hD N,E,em);A(iJ){jT(P,em,ak);A(am+bL<=p1){kw ds++lM;}dB ct=pf-1);C D=P.ab,r=bd aG);A(ck)kx A(P.cb-1<r)r=P.cb-1;
A(F>=J||dL[D]||r<=F a0 C N=b8 F+1,r);A(dL[P.b6]a0 A(P.lb(dD){li(P,ej;A(am+bL<=p1){P.lN(ej;ds++lM;}}}}al i1(bT X){aq char bV[1<<16];char*M=bV;d6{A(G>1)*M++ =' ';C O=bi+1,iz=0;char f[8];bO(O){f[iz++]=(char)('0'+O%10);O/=10;}bO(iz)*M++ =f[--iz];}*M++ ='\n';
fwrite(bV,1,(size_t)(M-bV),stdout);}dI gh{gt X;S jS,E=0 dA=h,fJ=h;bk az=-1;C cg=0;};dI o1{H fG,qP;};dI o0{H fG;bT rl;};H nx hO,C,bM*M){C Q=*(bT)M;T Q==0?-(H)aG*1e6-gb:Q==1?(H)aM*1e6+gb:Q==2?-(H)gb:Q==3?(H)gb:Q==4?-(H)gs[D]:(H)gs[D];}H qY hO bz,C G,bM*M){v t&E=*(v o1*)M;
T(bz<J?aS(bz,D,E.fG)bJ)-E.qP*0.002*gs[D]/J+(aG-G<5?1e-4/j(1,aG-G+1)bJ);}H qW hO bz,C,bM*M){v t&E=*(v o0*)M;T((bz<J&&E.rl[bz]==D)?10.0 bJ)+(bz<J?aS(bz,D,E.fG)bJ)-0.0004*(an?(H)gs[D]:0.5*(aM+aG))/J;}H qZ hO,C,bM*M){T-gs[D]+((e0*)M)->jV()*100.0;al lA(ft,bT F,C cg){
gh K;cW(K.X bC,F);K.cg=cg;df(K.X bC,ky,K.a2)x K.a2)T;K.fJ=K.dT;A(K.fJ){K.az=e7(ky);jk(K.X bC,ky);}aE.z(cn(K))bR W qO(v gh&F,v gh&N){T F.fJ!=N.fJ?F.fJ>N.fJ:(F.fJ?F.az>N.az:F.E<N.E);al mY(ft){bq(B,1,o(aE)){gh G=cn(aE aV;C V=B;bO(V>0&&qO(G,aE[V-1])){aE[V]=cn(aE[V-1]);
--V;}aE[V]=cn(G);}al og(ft,bT a9,dQ l,C cg,C fh,W q9){S aT dA;df(a9,hE;A(a2){gX,cg);T;}as aX a8,bQ[p],dM[p];A(ck){H ac=an?(q9?a6*3.0:a6)bJ;d(i,2){cW(aX,a9);d6 bQ[aX[G]]=G;C K=i?-1:1;at aL ee[i?J-1-B:B],Q=i?J+1:0,M=bQ[D];aD(c,(i?cH[D]:c8[D]))Q=i?g(Q,bQ[c]):j(Q,bQ[c]);
A(i?(M>Q):(M<Q)){C N=Q,e=i?j(1,aM):bd aG);H aw eG;S ec=0,cm=0 ba a=M+K;i?(a>=e):(a<=e);a+=K){C c=aX[a];ec+=ap[c];cm+=ax[c];A(i?(a<=Q):(a>=Q)){C Z=i?aX[a-1]:c,a1=i?c:aX[a+1];S bL=i?(ad*cm-au*ec):(au*ec-ad*cm);H bg=aS(Z,D,b)+aS(D,a1,b)-aS(Z,a1,b)-ac*bL;A(bg>aw){
aw=bg;N=a;}}}aA(C G=M;G!=N;G+=K){aX[G]=aX[G+K];bQ[aX[G]]=G;}aX[N]=D;bQ[D]=N;}}df(aX,hE;A(a2 y E>a7&&an)k1(aX);lA(aE,aX,cg)fV fh>0){fj(dM,dM+J,-1);bq(G,1,J)A(!ef[a9[G]][a9[dt])dM[a9[G]]=a9[dt;o0 hh{b,dM};
A(j7(aX,n,qW,&hh,fh,l))lA(aE,aX,cg b0 bU S mM(ft,v aF&fc,H b,C cg bt,cL*rs fT,cL*rt fT y fw)T-1;aF jv x lX(fc,b,bE jv,l,-1,-1,rs,rt))T-1;S Y=0;co+1<J;++B)Y+=bf[jv ae[jv[c1];as a9 a8;kp;at a9[c1=jv[B];A(aW){lU(a9);gX,cg);A(dl>0.7){gI(a9+1,a9+J+1);lU(a9);gX,cg+100);
dB og(aE,a9,b,l,cg,40,h);T Y;al py(ft,v cw&hp,dQ l,C cg,H fn y fw)T;as a9 a8;kp;bc 1;fz Y:hp){aF K;C k=M>1?a9[M-1]:-1;A(o(Y)<=1||!lX(Y,b,fn,K,l,k,-1))K=Y;aD(D,K)a9[M++]=D m M==J+1)og(aE,a9,b,l,cg,(!gE||!ck)?32:0,n);al pH(ft,dQ l,v cL&c4,v cL&d1){W nX=(o(c4)>=J&&o(d1)>=J);
aq W cY[p];C mp=0;at{cY[B]=((ax[B]*jj+ap[B]*iy)*a6<0.02);mp+=cY[B];}cL oH=c4,nZ=d1;t k2=bD cw gw,H ac,C cg,H fn,W rW=h y!nX||gw bB<2||fw)T;as i8[p];S cC[32],bo[32],bl[32],cm[32];H px[32],hr[32],e9[32],h4[32]ba c5=0;c5<4 dC c5){C bx=o(gw);A(bx<2||bx>32)aK;
d(E,bx){cC[E]=bo[E]=0;aD(D,gw[E]){i8[D]=E;cC[E]+=ad;bo[E]+=au;}}bl[0]=cm[bx-1]=0;bq(E,1,bx)bl[E]=bl[E-1]+cC[E-1];eY(E,bx-2,0)cm[E]=cm[E+1]+bo[E+1];W k9=(c5==0&&mp>0&&mp<J/2);cw p8(bx);C c6=0;bI{d(E,bx)hJ=hr[E]=e9[E]=h4[E]eG;gZ A(O!=D&&(!k9||!cY[O])){C E=i8[O];
H hB=aS(O,D,b)+oH[O],ki=aS(D,O,b)+nZ[O];A(hB>hJ){hr[E]=hJ;hJ=hB;bY hB>hr[E])hr[E]=hB;A(ki>e9[E]){h4[E]=e9[E];e9[E]=ki;bY ki>h4[E])h4[E]=ki;}C aY=i8[D];H aw eG;d(E,bx)A(hJ>-1e29){S rp=cC[E]-(i8[D]==E?ad:0),X=bo[E]-(i8[D]==E?au:0);
H qr=(rW&&hr[E]>-1e29)?(0.5*(hJ+hr[E]+e9[E]+h4[E])):(hJ+e9[E]);H bg=qr-ac*a6*(au*(bl[E]+(rp>>1))+ad*(cm[E]+(X>>1)));A(bg>aw){aw=bg;aY=E;}}c6+=(aY!=i8[D]);p8[aY]fR}gw aU aA(t&Y:p8)A(!Y cF)gw.z(cn(Y))x c6)aK m gw bB>=2)hP gw,b,l,cg,fn);};cw a3;co<J;){C V=B+1;
bO(V<J&&ap[bh ae*ax[bh c2==ap[bh c2*ax[bh ae)++V;a3 .b3(bh+B,bh+V);B=V m a3 bB>=2&&a3 bB<=32){hP a3,b,l,31,0.0);A(a3 bB<=16 y nX c3 C K=J+1;cL Q(K*K,0.0),hj,hk;aF e;at{Q[B*K+B]=1e18;d(V,J)A(B!=V)Q[V*K+B]=-aS(B,V,b);}Q[J*K+J]=1e18;A(jI(K,K,Q,e,l,&hj,&hk))at{
oH[iG c4[B]+hk aV;nZ[iG d1[B]+hj aV;}}k2(a3,cG 30,bE h);k2(a3,cG 130,bE n b0 aA(C ay:{2,3,4,6,8,12,16})A(ay*3<=J c3 cw cB;d(B,ay)cB.b3(bh+B*J/ay,bh+(B+1)*J/ay);hP cB,b,l,32+ay,0.25);A(ay<=3 bH)hP cB,b,l,160+ay,1.8);A((ay==2&&iv<bX(0.75))||(ay>=3&&ay<=8)){
k2(cB,cG 140+ay,0.35,h);A(ay<=6)k2(cB,2.2,150+ay,0.6,h)m ay==8)aA(C a4=0;a4<3 dC a4){H db=(a4==0?0.005:(a4==1?0.02:0.06))*a7;cw gT;co<J;){aF Y;S nV=0,nW=0,io=0;bO(B<J)aL bh[B];S gR=ad*nW-au*nV x Y cF&&io+gR>db)aK;io+=gR;nV+=ad;nW+=au;Y fR++B;}
gT.z(cn(Y))m gT bB>=2&&gT bB<=40)hP gT,b,l,170+a4,0.4 b0 al r3(ft,H&b bt){aF fc(J);iota(cx(fc),0);cL c4,d1,jh,ji;S gx=mM(aE,fc,b,20,l,&c4,&d1);A(gx>=0&&b*(f1+gx)<0.94 c3 H s=b,r=g(b*25.0,dF(gx));bk c9=aP?cV:-1.0L;co<(aW?7:4)&&r>s*(aW?1.015:1.05)bH;++B){H Q=iD;
S Y=mM(aE,fc,Q,29,l,&jh,&ji);A(Y<0)aK;(Q*gg)<1.0?s:r)=Q eL&&cV>c9){c9=cV;c4=jh;d1=ji;}}b=iD;A(aW bH&&mM(aE,fc,b,29,l,&jh,&ji)>=0){c4=cn(jh);d1=cn(ji);aI aW&&an&&J>=20)pH(aE,b,l,c4,d1)x aW c3 t iU=bD v cw&hp,C jf y hp bB<2||fw)T;bc 1,bP=0;fz Y:hp){C K=o(Y),r=M+K-1;
bP=j(bP,K);aD(D,Y)A(aM>r||aG<M)T;M=r+1 m M!=J+1||bP<4)T;hP hp,b,l,jf,an?0.25 bJ);A(an&&bP>=24 c3 cw a3;W b5=h;fz Y:hp){C K=o(Y);W lL=(K>=24);A(lL&&ck){af i{};aD(D,Y)i.g2(cS[D]cP;aD(D,Y)A(i fQ){lL=h;aK;aI!lL){a3 .z(Y);ex;}b5=n;t F=Y;eD(F bC,F bC+K,iR);a3 .b3(F fW,F fW+K/2);
a3 .b3(F fW+K/2,F.fu m b5)hP a3,b,l,jf+2,0.35 b0;C nY=0 x gE){as fH a8,fI a8;dg(fH eK(C)fS;dg(fI eK(C)fS;at{++fH[aB ae;++fI[a5 ae;}d6{fH[G]+=fH[cO;fI[G]+=fI[cO;}cw jG;C eb=0;d6 A(fH[G]==G&&fI[G]==G){aF N;at A(aB[B]>eb&&a5[B]<=G)N.z(B);jG.z(cn(N));eb=G m jG bB>=2&&jG bB<=40){
nY=o(jG);iU(jG,50);aI ck c3 C Q=*max_element(g6,g6+J);A(Q>=1&&Q<=30&&Q+1!=nY){cw fm(Q+1);at fm[g6 ae.z(B);iU(fm,56);aI an&&J>=20&&j2<=J&&gE&&!cl bH)pH(aE,b,f0(l,0.22),c4,d1 b0 W hz(bT h6,bT hw,H b);bU bM r4(ft,H b,W c5,e0&aN){as a9 a8,eT a8;
H l=dR*0.56,eZ<=64?g(0.95,dH*0.25):g(1.32,dH*0.34));W qU=(!aW&&(c5||(an&&eZ<=64)))||(aW&&c5&&an);A(qU c3 H cv=aP?eq:b,me=0.02;S jS,E=0;W kf=h;C qK=j(512,96000000/j(1,J*36));t hV=bD H gP,H ac,C qJ,W gz,C rU,H re,C qs,W ff,C*pD fT y fw q W D=h;
H ns=0.0 x lE(gP,2.0e-6,ac,g(qJ,qK),gz,a9,aT,l,&D,re,qs,ff,&ns)q me=j(0.008,ns)cs>a7&&an){k1(a9)dA;df(a9,hE;}gX,rU);kf=D;A(pD)cW(pD,a9);ai};A(eZ<=64){C gl=dJ(450000/j(1,J*j(8,eZ)),220,900);H mj=(c5&&an)?0.5 bJ,mn=an?a6 bJ;C j5=c5?2:0;t kB=bD H F){T c5?F bJ;
};W f8=hV(kB(cv),mn,gl,n,70,mj,c5?1:0,h,eT);H gp=me eL)cv=eq;C fe=gl x kf c3 fe=dJ((C)(gl*((hR)*0.45/gp)),gl+120,eZ<=40?18000:4000);f8=hV(kB(cv),mn,fe,n,71,mj,j5,h,eT)||f8 eL)cv=eq m f8&&kf&&dT c3 H kC=dF(Y);W qA=(a7==eW);co<(c5?3:1)bH;
++B y!hV(kB(kC),a6,j(3000,fe),qA,73+B,bE 0,h)||!kf||E>a7)aK x c5){i2=n;bZ H cT=dF(Y);A(eQ(cT-kC)<=kC*1e-7){i2=n;bZ kC=cT;aI!i2 c3 C lZ=dJ((C)(gl*((hR)*0.85/gp)),220,g(fe,2400));A(hV(kB(cv),mn,lZ,n,72,mj,j5,n)&&f8)hz(eT,a9,cv);
A(an&&c5 c3 gd a6*3.0,g(1100,gl*2),n,76,cG 2,h)eL&&e2>=bX(0.96)bH)gd a6*10.0,g(900,gl*2),n,77,cG 2,h);}dB{H qa=l;l=f0(l,0.52);W p2=!aW&&hV(b,bE 1400,n,78,bE-1,h);l=qa;C gk=aW?180:(cl?320:(eZ<=120?640:380));H rA=mU>bX(0.95)?5.0:(mU>bX(0.85)?2.0:1.0);
H jm=an?(cl?a6*rA:a6)bJ,rd=an?(cl?0.0:0.75)bJ;bk cZ=aP?cV:-1.0L;W f8=gd jm,gk,n,70,rd,cl?0:1,h,eT);H gp=me;S p0=E;W qH=f8&&cZ>0.0L&&(aW?(E>a7||e7(aT)<cZ*0.992L):((!cl||p2)&&dT&&e7(aT)<cZ*0.975L))eL)cv=eq x qH c3 H e=hR;
C nw=(C)(gk*(e*0.45/gp)),id=(C)(gk*(e*0.80/gp)),fe=gk,j5=cl?0:2;H p7=cl?((!f8||p0>a7)?jm*1.8:j(a6,jm*(p0<bX(0.995)?0.65:0.80))):jm;H p6=an?(cl?0.0:1.0)bJ;A(nw>=gk+60||(cl&&id>=220)){fe=dJ(nw,g(id,cl?220:gk+60),g(id,cl?1400:2200));f8=gd p7,fe,n,71,p6,j5,h,eT)||f8 eL)cv=eq;
}H gG=hR;A(gG>=gp*0.40){C lZ=dJ((C)(gk*(gG*0.85/gp)),180,g(fe,cl?1100:1600));A(gd p7,lZ,n,72,p6,j5,n)&&f8)hz(eT,a9,cv)m an&&!cl&&aP&&e2>=bX(0.96)bH)gd a6*3.5,g(1000,fe),n,76,cG 2,h);A(dd&&aP&&an&&!p2){l=dR*0.64,1.05)dA=gd 2*a6,800,n,79,cG 2,n,eT);
A(gd 2*a6,720,n,79,cG 2,h)&&a2)hz(eT,a9,cv b0 aI aE cF){gh K;K.X[0]=K.X[J+1]=J;at K.X[c1=ee[B];df(K.X bC,ky,K.a2);aE.z(cn(K));}mY(aE)x aP){oT(n,dR*0.52,0.15));lc();A(ck)nk(dR*0.56,0.12));H fp=dR*0.62,0.22)ba a=0;a<3 dn<fp;++a){C Q=a==0?4:(a==1?2:5);
A(j7(a9,a<2,nx,&Q,128,fp))gX,80+a);}mY(aE)ba e=0;!aP dn<dH*0.90;++e){C hs=g(e,o(aE)-1);l6 aE[hs].X bC)x aE[hs].a2)oL(P,dR*0.94,0.6),aN);bm{rG(P,dR*0.90,0.45),aN);eE&&fD(P.X))aK;A(e>=2&&!aP)oL(P,dR*0.94,0.6),aN)m e>=6&&!aP dn<dH*0.88&&j7(a9,n,qZ,&aN,32,dR*0.90,0.08))){
gX,85+e);mY(aE)fV aP&&an&&e2>=bX(0.988)){H aw=bE hm=hn(fa,lT,0);fz aa:aE)A(!aa.fJ&&aa.a2&&aa.E>e2){H nl=(aa.E-e2)*a6,hl=hn(aa.Y,aa.k,0)-hm;A(nl>1e-4&&hl>0.0)aw=j(aw,hl/nl);}f7=dJ(aw-cG bE 40.0);A(e2>=bX(0.995))f7=j(f7,3.0);}bj hz(bT h6,bT hw,H b){as g5 a8,lI[p][2],fB[p][2],a9 a8;
aq S cB[p][2],dh[p][2],aY[p][2];aq int8_t pF[p][2],b9[p];C Q=0,i=0;g5[0]=0;aO pR=0,pS=0,hc=0,on=0;d6{pR^=kk[h6[G]];pS^=kk[hw[G]];hc+=n3[h6[G]];on+=n3[hw[G]];A(pR==pS&&hc==on)g5[++Q]=G m Q<2 q S pO=i5;d(B,Q){C s=g5[B]+1,r=g5[c1;jN A(h6[G]!=hw[G]){++i;bZ d(E,2){
bT a=E?hw:h6;S Z=pO,aa=0,jS;jN aL a[G];aa+=au*Z+i6[D]*ad;Z+=ad;A(G<r){Y+=bf[D][a[dt];k+=bu[D][a[dt];}}cB[eH=Y;dh[eH=k;aY[eH=aa;lI[eH=a[s];fB[eH=a[r];}jN pO+=ap[h6[G]]m i<2 q kp;W fZ=h;bk c9=aP?cV:-1.0L;t mH=bD H ac,S&c7,W&eA)->W{t ix=bs B,C E){T b*cB[eH hG dh[eH-ac*aY[eH;
};H ar[2]={ix(0,0),ix(0,1)};bq(B,1,Q){H b4[2];d(E,2){H iX=ar[0]+aS(fB[B-1][0],lI[eH,b),iY=ar[1]+aS(fB[B-1][1],lI[eH,b);pF[eH=iY>iX;b4[E]=j(iX,iY)+ix(B,E);}ar[0]=b4[0];ar[1]=b4[1];}C E=ar[1]>ar[0],dz=0;eY(B,Q-1,0){b9[B]=(int8_t)E;dz|=1<<E;A(B)E=pF[eH m dz!=3){
c7=0;eA=h;eF}d(B,Q)hu(a9+g5[B]+1,(b9[B]?hw:h6)+g5[B]+1,g0(C)*(g5[c1-g5 aV);S Y,k dA;df(a9,Y,k,c7,a2);eA=a2&&c7<=a7;A(eA){jk(a9,Y,k,c7);bk M=e7(Y,k,c7);A(M>c9){c9=M;cp;}}T a2;};S c7=0;W eA=h;A(mH(a6,c7,eA)&&!eA&&c7>a7){H s=a6,r=a6*2.5 ba K=0;K<10&&!eA;++K){
mH(r,c7,eA)x eA){s=r;r*=3.0;aI eA)d(K,6){H h2=iD;mH(h2,c7,eA);(eA?r:s)=h2;}}T fZ;al rF(C ju bt){gt of=l9,d3,s,r,oc;C ob=ju<2?13:22;W ip=ju&1;d6 aL of[G];oc[D]=ip?J+1-G:G;s[D]=aM;r[D]=aG;aM=j(aM,G-ob);aG=g(aG,G+ob);}S aT;H gP=eq;
H ac=ip&&e2>bX(0.99)?g(kO(),5*a6):a6 dA=lE(gP,2e-6,ac,ju<2?480:300,h,d3 bC,aT,l,nullptr,bE 0,ip,nullptr,oc bC,hY*(ju<2?0.12:0.23));bI{aM=s[D];aG=r[D]m a2)hz(d3 bC,of bC,gP);al r5(ft,H b,W c5,e0&aN y c5)i3(aP?eq:b);C cz=(!aE cF&&aE[0].fJ)?aE[0].cg:0;br<gt>gL eL)gL.z(l9);
fz aa:aE y!aa.fJ&&aP)ex dA=n;fz K:gL){C i=0;d6 i+=(K[G]!=aa.bi);A(i<j(4,J/10)){a2=h;aK;aI a2){gL.z(aa.X);A(gL bB>=4)aK;aI gL cF)gL.z(aE[0].X);br<pair<bk,gt>>bp;t k3=bD v b7 y am>a7)T;H F=dF(dU);fz k:bp)hz(P.X,k.dY bC,F);bk az=e7(gV);C h2=j(6,J/15),fH=-1,bv=J+1,fN=-1;
d(B,o(bp)){C i=0;d6 i+=(bp[dS[G]!=cq);A(i<bv){bv=i;fH=B m fN<0||bp[B].cX<bp[fN].cX)fN=B;}t dz=bD){gt Z;cW(Z bC,P.X);T make_pair(az,Z);};A(bv<h2 y fH>=0&&az>bp[fH].cX+1e-12L)bp[fH]=dz();bY o(bp)<6)bp.z(dz());bm A(fN>=0&&az>bp[fN].cX+1e-12L)bp[fN]=dz();};H l=dR*0.54,0.24);
co<o(gL)bH;++B){H K=f0(l,B?0.045:0.12);l6 gL[B]bC);eE){hZ(P,h,b1()+(K-b1())*0.55,h);is(P,h,K,aN,h);k3(P);aI aP&&c5)i3(eq);W lO=((cz>=20&&cz<60)||(cz>=120&&cz<180))&&aW&&!an&&dl<=0.70;W mQ=(eW>=bX(0.997))||(gr>J/2)eL&&((!lO&&!dd&&!mQ)||dl>0.65)dn<dH*0.72){
W aC=(dl>0.65);H D=aC?g(1.57,(dH-b1())*0.75):g(2.38,(dH-b1())*0.81);A(D>0.04){l6 dE);mO(P,b1()+D,aN,aC?0.65:0.55,aC?0.15:0.30);A(am>a7&&am<=bX(1.04)){k1(P.X);P.mI();}eE dn<dH-0.05){hZ(P,h,dR-0.04,0.08),h);
k3(P)m c5)i3(eq b0 H oq=(lO||mQ)?0.06:(dd?0.16:0.22),cf=(lO||mQ)?0.12:(dd?0.28:0.45);l=dH-0.01;iP ag;hQ aP?dE:aE[0].X bC);S fm=fa;bk kZ=cV;C a3=0,eB=0;H m7[]={0.30,0.70,1.35};C iz[]={0,3,7};bO(iN{++eB;A(c5&&aP&&J>=40 dn+0.14<l y!aW&&eZ>25&&eB%4==2&&eB<16)rF(eB/4,f0(l,0.26));
A(eh>=50&&eB%5==1&&eB<18&&(aW||eB>1)){hQ dE);qo{ag,eq,f0(l,0.065)}.rJ(b0 H gA=hR;A(gA<0.012)aK;H K=g(0.24,gA),iu=b1()+K;A(a3>=2&&eB%3==2&&bp bB>=2){aF Y;d(B,o(bp))A(!aP||bp[B].cX>=cV*0.985L)Y.z(B);A(Y bB>=2)hQ bp[Y[bG(o(Y))]].dY bC);bm A(aP)hQ dE);bY aP)hQ dE);
C G=(eB-1)%3,bQ=iz[G]+(a3>=3?g(10,a3):0);A(bQ>0&&eB>1)rw(ag,aN,g(bQ,j(4,g(20,J/8))));H gq=(a3>=3&&eB%3==0)?j(cf,0.42):cf;bk fp=cV;A(gq>0.04)mO(ag,b1()+K*gq,aN,m7[G],0.25);W oI=aP&&cV>fp+1e-12L;fp=cV;A(ag.du>a7&&ag.du<=bX(1.04)){k1(ag.X);ag.mI()m ag.du<=a7 dn<iu){
hZ(ag,h,b1()+(iu-b1())*0.50,a3>=2||eB==1);is(ag,h,iu,aN,n);k3(ag);bY aP dn<iu){hQ dE);is(ag,h,iu,aN,n);k3(ag);}W hB=aP&&cV>fp+1e-12L;A(oI||(gq>=0.12&&hB&&bQ>0))cf=g(0.65,cf*1.25+0.06);bm A(gq>0.04)cf=j(oq,cf*0.78);A(hB&&!oI&&!bQ)cf=j(oq,cf*0.88)eL&&cV>kZ+1e-12L){
kZ=cV;a3=0;A(c5&&llabs(fa-fm)>j(2000LL,(f1+fm)/50)){fm=fa;i3(eq);dB{++a3 eL c3 hQ dE);hZ(ag,h,f0(l,0.05),a3%2==0);is(ag,h,f0(l,0.06),aN,n);A(cV>kZ+1e-12L){kZ=cV;a3=0;aI a3>=8)a3=0;}}as a9 a8;A(aW&&aP){cW(a9,dE);lU(a9);fD(a9)m aP){S aT dA x df(dE,hE){aP=h;
fz aa:aE)A(fD(aa.X bC))bZ}}}C main(){using namespace rP;o3=ln::now();aq qn eP;J=(C)ek;A(J<=0)T 0;i5=ek;a7=ek;hS=(J+63)>>6;a6=1.0/a7;at{o5[B]=eP.ml();ap[B]=ek;ax[B]=ek;i6[B]=ek;f1+=o5[B];lm+=ax[B]*i5+i6[B]*ap[B];jj+=ap[B];iy+=ax[B];}lr=f1+100000LL*(J-1);at d(V,J)bf[eo=eP.ml();
at d(V,J)bu[eo=(f4)eP.ml();j2=(C)ek;m9 .gH(j2);d(B,j2)aL(C)ek-1,O=(C)ek-1;m9[B]={D,O};cH[jM;c8[O]fR}at{mw[B]=aB[B]=(C)ek;mx[B]=a5[B]=(C)ek m J==1){C M[3]={1,0,1};i1(M);T 0 m J==2){C ea[4]={2,0,1,2},by[4]={2,1,0,2};fD(ea);fD(by);i1(aP?dE:ea);T 0;}
e0 aN(0x2291A20261217ULL^(aO)(J*1000003+j2)^(aO)a7);at{kk[B]=aN.hf();n3[B]=aN.hf();}iota(bh,bh+J,0);eD(bh,bh+J,iR);S mK=0;{S hh=i5,od=i5;iv=0;at aL bh[B],O=bh[J-1-B];gb=B;iv+=au*hh+i6[D]*ad;hh+=ad;mK+=gc*od+i6[O]*fy;od+=fy;}}an=((mK-iv)*a6>0.002)||(mK>a7);
oT(h,g(dH*0.08,0.25));lc();S oQ=0;at oQ+=a5[B]-aB[B]+1;eh=(C)(oQ/J);ma=(eh<=j(12,J/5));eZ=0;d6{C E=0;at A(aB[B]<=G&&a5[B]>=G)++E;eZ=j(eZ,E);}gE=n;co<J&&gE;++B)A(mw[B]>1||mx[B]<J)gE=h;aW=!ck&&gE;H ow=1.0/j(cG(H)(f1+50000LL*(J-1)));{H ol=0,om=0,oo=0,f6=1e30,bP eG;
C dc=0,jc=J>200?2:1;co<J;B+=jc)aA(C V=B+1;V<J;V+=jc){H F=aS(B,V,ow),N=aS(V,B,ow);ol+=F+N;om+=F*F+N*N;oo+=eQ(F-N);f6=g({f6,F,N});bP=j({bP,F,N});dc+=2 m dc){H Q=ol/dc,k8=sqrt(j(bE om/dc-Q*Q));kj=k8>1e-12?k8:(bP-f6);dl=k8>1e-12?dJ(1.0-(oo/(dc/2))/(1.5*k8),bE 1.0)bJ;
}}W fi=(kj>1e-12)x fi){co<J&&!fi;++B)d(V,J)A(B!=V&&(bf[eo||bu[eo)){fi=n;aK;aI J<=18||eZ<=14){rQ(qg,g(dH*0.50,1.5))eL&&i2){i1(dE);T 0;aI ck)nk(dR*0.20,0.35));bm at gs[B]=hW[B];br<gh>aE;C a9 a8;H l=dR*0.22,0.30);hu(gi,ck?ee bC:bh,g0(C)*J);S aY=1LL<<62;
d(B,6)A((B<4||ck)&&(B<2||iN&&j7(a9,!(B&1),nx,&B,B<2?0:64,l)){gX,B+1)x aE cF&&aE.back().E<aY){aY=aE.back().E;hu(gi,a9+1,g0(C)*J);aI!aW&&an)nc();A(fi)qN();S gD=0;at{kX Q=0;d(V,J)A(!ef[eo)Q=j(Q,bf[eo);gD+=Q;}H b=dF(gD);A(fi){i3(b);H qQ[]={bE 0.25,cG 4.0,16.0}
;co<(an?5:2)dn<dH*0.22;++B){o1 E{b,qQ[B]};A(j7(a9,n,qY,&E,32,dH*0.25))gX,10+B);aI!fi&&aP&&e2<=eW){i1(dE);T 0;}l=dR*0.30,0.50);A(fi bH)r3(aE,b,l);r4(aE,b,fi,aN)eL&&i2){i1(dE);T 0;}r5(aE,b,fi,aN);i1(aP?dE:aE[0].X bC);T 0;}
