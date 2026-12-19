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
#define bn else
#define bM void
#define z push_back
#define ar static
#define aL break
#define ex continue
#define dW inline
#define po data
#define nN clear
#define iN long
#define bt vector
#define dZ second
#define b4 emplace_back
#define pr size
#define bO while
#define bW swap
#define g1 sizeof
#define nP begin
#define pq empty
#define ca first
#define f2 reserve
#define ps move
#define dh memset
#define dJ clamp
#define dI struct
#define eR fabs
#define eE sort
#define f5 int16_t
#define fk fill
#define gR __builtin_popcountll
#define gK resize
#define gL reverse
#define hu memcpy
#define id nth_element
#define iV uint8_t
#define jX __builtin_ctz
#define kA __builtin_ctzll
#define kN constexpr
#define d(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define aD(i,v) for(int i:v)
#define dx(i,n) for(int i=1;i<=(n);++i)
#define br(i,a,b) for(int i=(a);i<(b);++i)
#define cy(v) v.begin(),v.end()
#define eZ(i,a,b) for(int i=(a);i>=(b);--i)
#define al bK,cT,bL
#define bH &&b2()<l
#define dp &&b2()
#define el Z,a1,bo
#define cO C F,C N
#define aT Y,k,D
#define am }bU bM
#define q )T h;
#define at d(B,J)
#define eG T h;
#define dP b=dG(P.ew);
#define ad aq[E]
#define cq aA(C B=0;B
#define an P.dv
#define au ay[E]
#define a8 [p+2]
#define bI d(E,J)
#define bj X[G]
#define iB P.X[G
#define bD .po()
#define aU .nN();
#define aI a5[E]
#define b9 aF.pp(
#define fP ;Z;Z&=Z-1)
#define aM aB[E]
#define bi }bU W
#define cp std::ps
#define ek aA(C f=0;f<
#define fu d(c,hS)aA(aO
#define aN {C E=
#define ak aF.nO
#define gX P.ew,P.dX,an
#define kp w C*X=P.X,*bN=P.bN;W fa=h
#define ab X[F]
#define bY }bn A(
#define d7 dx(G,J)
#define eF A(an<=a7
#define hE S bK,S cT,S bL
#define ah [p+1]
#define d8 ;}dW bM
#define bR ;}dW
#define d9 X[F-1]
#define gY S Y,S k,S D
#define fQ aR(G,F,N)
#define bS .c[c]
#define bu [&](C
#define kq D,el);S al;jU(P,el,al)
#define n ;}A(
#define aJ }}A(
#define bC .pr()
#define kn H l,e1&aF,W cW){W fa=h
#define dO X[N+1]
#define ft bt<gj>&aE
#define ej {C M=bN
#define b7 X[N]
#define b8 iO&P
#define ko bV,b3))T m;A(b3
#define dn b9 1,J
#define n5 S aT;W a2;dg(aX,aT,a2);A(!a2
#define eq F,N,al)
#define av ar C
#define er eQ.pt()
#define ce bN[c]
#define nA E]bS;Q;Q&=Q-1){C O=gl(c,Q)
#define kw aA(C F=1;F<J bH;++F)
#define nB (fM&&ak(100)<72&&(cv[E]||c1
#define fT *(J+2))
#define dT B].dZ
#define nC aR(E,0,J)aR(O,0,J)
#define kx ad*ay[O]-aq[O]*au
#define ae [B]]
#define ai T m;
#define bk iN H
#define nD {A(D<1||D>J||(D>=F&&D<=N)
#define ds .dy(E);
#define dt d(B,G)
#define bl fa=m
#define iD aD(O,e2[E])
#define dU D<=a7
#define gZ lA(aE,a9
#define ga ,Y,k);ez
#define hF C el;py(F,
#define cr P.bj
#define fy cJ.nP()
#define fU =nullptr
#define n7 S&Y,S&k,S&G){w C*X=K.X
#define cP ,hS)
#define dr pv(P);
#define dQ N-F+1
#define eo dG(fb)
#define dR H b,H
#define kr a9[0]=a9[J+1]=J
#define dS f0(dH
#define n8 aD(O,(cf?cI[E]:c9[E]))
#define cG .pq()
#define c2 B+1]
#define bJ :0.0
#define fS .z(E);
#define n9 ((!ak(2)&&cv[E])||!c1
#define ks S&cj,S&jV,S&c8
#define kt ;A(nQ(P,al,b)&&
#define iC sqrt(s*r)
#define ba ;aA(C
#define cQ G-1]
#define fx |=1ULL<<
#define ep F][N]
#define eI =-1e30
#define ku aD(c,cI[X[G]])
#define kv q4(P,F,N,fc,b
#define aV [B])
#define dA a[1]
#define eH B][D]
#define fv b2()>=l
#define n6 X[D+1],X[D],X[D+1]
#define fw end())
#define bE [&](
#define bZ aL;}
#define dq .pu();
#define fR .dw(E)
#define em B][V]
#define en ;using
#define nF dh(fc+F,0,g1(char)*
#define nG =-c;g4=j(g4,eR(c))
#define nH ;bO(D>='0'&&D<='9'){
#define eK iP[G]
#define ct K.bm
#define dB ;W a2
#define es E][O]
#define iH P.pz(el)
#define v ;A(!
#define c3 [V]]
#define eL ,0,g1
#define nI cU[E].f3(cE[O]cP)
#define dC }}bn
#define jN X+F,X+N+1
#define dD bH;++
#define dE F,N)
#define eM ;A(aP
#define jO aR(B,0,J)
#define l1 K.Y,K.k,K.D
#define l2 .g3(cE[E]cP;
#define cu ;A(D
#define cR ;}bn
#define eN a[0]
#define l3 cE[E].dw(O)
#define eO K.cS
#define dV P.ew
#define cs {C F
#define gf D=hT()
#define ky aA(C V=0;V<g(
#define kz P.lB(el,al);
#define y ){A(
#define bF 0.0,
#define iF B]=0.5*(
#define iG .dw(c)&&
#define fz aq[O]
#define pU (cV>s&&cV<r)?cV:((s>0.0&&r<1e8)
#define pV j(0LL,a4(E,x)-ax[E])+j(0LL,a4
#define nE aF.jT()*j(1e-4,hY*
#define jK ].f3(dN cP
#define jL E].z(O)
#define bT w C*
#define bd C M=
#define g0 aA(w t&
#define jM aR(G,s,r)
#define l0 aD(c,cI[E])
#define hH ,W aH,H
#define eJ a[2]
#define pW (eO[D]-eO[N]);ez(d9,dO,d9,ab ga
#define pX ;H ap;S df;C cA;A(q5(M,ap,df,cA)
#define pY eN>dA){bW(eN,dA);bW(aw[0],aw[1
#define gg eS*0.5
#define pZ aD(O,(cf?cI[bA]:c9[bA]))--bK[O
#define iE d(B,aK)
#define hG -2.0e-6*
#define bb g(J,
#define bc P.X[
#define cH 1.0,
#define du G+1]
#define gb d(O,J)
#define gc f2(J)
#define gd hW[E]
#define ge ay[O]
#define hR aT,a2)
#define gh hV(cw,
#define iK d(c,hS)
#define jR Y=0,k=0
#define nK bS fP jS(gl(c,Z))
#define ph C hX=-1,jY=-1,jZ=-1;S cC=0,di
#define nL ;A(O>ap){ap=O;
#define eP cO,C D
#define dF l9 bD
#define pi *expl(-(bk)D/(bk)a7)*expl(-2.0e-6L*(bk
#define iL }T fa;bi
#define pj f bD+f bC,iQ);aD(E,f)gv[E]=cL++
#define l7 ;at aN gk[B];
#define l8 a9[a++]=cr;
#define bv ,H l
#define eu [F-1]
#define iM b2()<l)
#define ev C x=
#define gi (f1+Y
#define pk aU bI cs=i?c:E,N=i?E:c v eg[ep
#define pl aR(G,N+1,D)A(G-iS<aB[bj]q fQ
#define pm nC A(a2(E,O)){H c=i4(E,O,g4)
#define nM aS(cr,iB+1],b)
#define pn aA(C k=K.be;k>=0;k=dj[k].aQ)
#define c4 bH){
#define fZ .nP()
#define fW aB[O]
#define fX M+1)
#define hJ l-b2()
#define a0 )ex;
#define b1 );}}
#define pb ,ko&&ac>a6*1.15&&an<bX(0.995)&&
#define pc {e0[cB[dT]=P;q6[D++]=cB[dT;
#define jP q2,q1,q0
#define pd &&!aC;++D)aC=hU(F+1,M-1,D)
#define iI 1;bA=m
#define iJ (w iO&K
#define nJ aD(O,cI[E])A(
#define l6 aR(M,K,k)
#define et ;++f)
#define fY a5[O]
#define hK [p];ar
#define hL g2[f].
#define jQ aH&&q3()
#define pe ej[dz[Z]ae;W aC=h;A(M>F+1)
#define pf (gu>0&&fL>0)?iR[ak(fL)]:dn
#define pg ;A(a>=M&&a<F)aC=hU(M,a,F)
#define hM ay[F]
#define hN cK[B].
#define hO (C E,C
#define hP px(aE,
#define hQ ag.ey(
#define fV ;}aJ
#define l4 A(hU(s,r,
#define l5 iO P;P.ey(
#define hI pw[G]
#define pa ,X,aT,l))aL;A(dU){fD(X);
namespace rS{using namespace std en S=iN iN en aO=unsigned iN iN en kd=uint32_t en kX=int32_t en ln=chrono::steady_clock en aG=bt<C>en cM=bt<H>en cX=bt<pair<C,C>>en eh=bt<pair<H,C>>en cx=bt<bt<C>>;kN C p=500,qp=8,lo=64 en gw=array<C,p+2>;template<class fE>dW C o(w fE&O){
T(C)O bC d8 ee(eh&O,C G,W K=h){C aQ=o(O);A(G<aQ)id(O fZ,O fZ+G,O.fw;A(K)eE(O fZ,O fZ+g(G,aQ));}ln::time_point o4;kN H dH=(H)TIME_LIMIT_SEC;dW H b2(){T chrono::duration<H>(ln::now()-o4).count()bR H f0(H D,H i){T g(D,b2()+i);}dI qm{ar kN size_t o7=1<<20;char N[o7];
size_t B=0,aQ=0;dW char hT(y B>=aQ){aQ=fread(N,1,o7,stdin);B=0 v aQ)T 0;}T N[B++]bR S pt(){char gf;bO(D&&D<=' ')gf;S O=0 nH O=O*10+(D-'0');gf;}T O bR kX ml(){char gf;bO(D&&D<=' ')gf;kX O=0,a4=0;C i=0 nH O=O*10+(D-'0');gf n D=='.'){gf nH A(i<3){a4=a4*10+(D-'0');
++i;}gf;}}bO(i<3){a4*=10;++i;}T O*1000+a4;}};dI e1{aO K[4];explicit e1(aO rQ=0x9e3779b97f4a7c15ULL){t fA=[](aO&Z){aO bo=(Z+=0x9e3779b97f4a7c15ULL);bo=(bo^(bo>>30))*0xbf58476d1ce4e5b9ULL;bo=(bo^(bo>>27))*0x94d049bb133111ebULL;T bo^(bo>>31);};d(B,4)K[B]=fA(rQ);
}ar dW aO ok(aO Z,C G){T(Z<<G)|(Z>>(64-G))bR aO hf(){w aO e=ok(K[1]*5,7)*9,f=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=f;K[3]=ok(K[3],45);T e bR C nO(C aQ){T(C)(((kd)hf()*(aO)aQ)>>32)bR C pp(C s,C r){T s+nO(r-s+1)bR H jT(){
T(hf()>>11)*(1.0/9007199254740992.0)bR H rL(){H E=jT();T log(E<1e-18?1e-18:E)bR C oR(C dd){aO Z=hf();kd e=(kd)(((Z>>32)*100)>>32);T(C)(((Z&0xFFFFFFFFULL)*(kd)g(e<25?3:(e<60?12:(e<85?30:dd)),dd))>>32 b1;dI af{aO c[qp];dW bM pu(){dh(c eL(c))d8 dy(C B){c[B>>6]fx(B&63)d8 gq(C B){
c[B>>6]&=~(1ULL<<(B&63))bR W dw(C B)w{T(c[B>>6]>>(B&63))&1ULL d8 g3(w af&be,C dk){d(B,dk)c[B]|=be.c[B]bR W f3(w af&be,C dk)w{d(B,dk)A(c[B]&be.c aV ai eG}dW W pG(w af&be,C dk)w{aO F=0;d(B,dk)F|=c[B]&~be.c[B];T F==0 bR C rz(C dk)w{C D=0;d(B,dk)D+=gR(c aV;T D;
}};C J,iz,hS;S i5,a7,lm,kb,ix,iu=0,eX=0,f1=0,lq=0;H a6=bF f8=0.0;dW H kO(){T(1.0+f8)*a6;}kX o6 ah,bf ah ah;f5 bw ah ah;S aq ah,ay ah,i6 ah,lG[p];C m7[p],m8[p],aB[p],a5[p];cX m9;af cE[p],cU[p];W eg[p][p],dL[p],jy a8;aG cI[p],c9[p],ef,iR;cX n0;C bh[p],hW[p],gv[p],g8[p],gk[p];
H jw[p];W cn=h;S ja ah,jb ah;float h5[p][p];aO km[p],n4[p];H dm=bF kl=bF hY=0.0;W cm=h,ma=h,aW=h,gH=h,kW=h,de=h,ao=h,i2=h;C ei=0,ea=0,gu=0;C c1[p],cv[p];C dz[p][lo],e6[p][lo];W aP=h;gw l9;S fb=-1,lV=0,e3=numeric_limits<S>::j();bk cY=-1.0L;H nf eI;C kK=0,kJ=0,kI=0;
bU bk e8(gY y lq==0)T 100.0L pi)k);A gi<=0)T 0.0L;T 100.0L*((bk)gi)/(bk)lq)pi)k)bR H hn(gY){S oY=f1+Y;T(oY>0?log((H)oY):-30.0)-a6*D hG k;bi j5(S lI,S nR,S eV,S gz,S ny,S lc){bk eb=e8(lI,nR,eV),fq=e8(gz,ny,lc);A(eb>fq+1e-18L)ai A(eb+1e-18L<fq q A(lI!=gz)T lI>gz;
A(eV!=lc)T eV<lc;T nR<ny;bi lX(gY){T dU&&(!aP||j5(aT,fb,lV,e3))bR S bX(H a4){T(S)((bk)a7*(bk)a4)bR W q3(){T kl>1e-12||hY>1e-9 bR H dG(S Y){T 1.0/j(cH(H)gi))bR H aS hO O,H gS){T gS*bf[es hG bw[es bR W o8(gY,S cC,S di,S aY,W aH){
T aH?(D<aY):(dU&&(aY>a7||j5(aT,cC,di,aY)))d8 cZ(C*i,bT K){i[0]=i[J+1]=J;hu(i+1,K+1,g1(C)*J)d8 py(eP,C&Z,C&a1,C&bo){Z=D>N?F:D;a1=D>N?N:F-1;bo=D>N?D:N bR C gl(C c,aO Q){T(c<<6)|kA(Q)d8 kS(bT X,ks){S Z=i5,D=0,jR;d7 cs=bj;D+=hM*Z+i6[F]*aq[F];Z+=aq[F];A(G<J){Y+=bf[F][X[du];
k+=bw[F][X[du];}}cj=Y;jV=k;c8=D;bi dg(bT X,ks,W&ig){av oF[p],cc[p],P=0;++P;ig=m;d7 cs=bj;A(F<0||F>=J||oF[F]==P){ig=h;eG}oF[F]=P;cc[F]=G;A(G<m7[F]||G>m8[F])ig=h;}aA(t[E,O]:m9)A(cc[E]>=cc[O])ig=h;kS(X,cj,jV,c8);T ig&&c8<=a7;am pJ(bT X,gY y!lX(aT))T;S jP dB v dg(X,jP,a2)||!lX(jP))T;
aP=m;cZ(dF,X);fb=q2;lV=q1;e3=q0;cY=e8(jP);nf=hn(jP)d8 kc(bT X,gY y D>a7)T v aP||cY<=0.0L||hn(aT)>=nf-1e-6)pJ(X,aT);bi fD(bT X){S aT dB v dg(X,hR q W ov=lX(aT);A(ov)pJ(X,aT);T ov bR W iQ(cO){S x=aq[F]*ay[N],e=aq[N]*hM;A(x!=e)T x<e;T hM!=ay[N]?hM>ay[N]:F<N;
am la(w cx&e2,W&a2){a2=m;aG mZ(J,0);bI iD++mZ[O];ef aU aG a;a.gc;bI A(!mZ[E])a fS d(aC,o(a))aN a[aC];ef fS iD A(!--mZ[O])a.z(O)n o(ef)!=J){a2=h;T;}bI{cE[E]dq cU[E]dq}aD(E,ef)iD{cE[O]ds cE[O]l2}eZ(B,J-1,0)aN ef[B];iD{cU[E].dy(O);cU[E].g3(cU[O]cP;}}am rH(){
bI{cI[E]aU c9[E]aU dL[E]=(aM==aI);}dh(jy eL(W)fT;cm=h;gu=0;bI{A(dL[E]){++gu;A(aM>=1&&aM<=J)jy[aM]=m;}fu Q=cU[nA v nI{cI[jL;c9[O]fS cm=m;}}}kW=(gu>0);de=(gu>=j(8,J/20));iR aU n0 aU aA(C G=1;G<=J;y jy[G]){++G;ex;}C K=G;bO(G<=J&&!jy[G]){iR.z(G);++G;}n0 .b4(K,G-1);
}bI gb eg[es=(E==O||l3||aM+1>fY||aI+1<fW||(cU[E].dw(O)&&nI);dh(g8 eL(C)*J);aD(E,ef)nJ g8[O]<g8[E]+1)g8[O]=g8[E]+1;am le(){eX=iu;bI{S lC=0;fu Q=cU[nA;A(hW[O]<gd)lC+=kx;}lG[E]=lC;eX+=lC;}am oT(W qX bv){cx e2(J);bI e2[E]=cI[E]ba h3=0;h3<16&&(h3==0||iM;++h3){
W a2=m;la(e2,a2)v a2)aL;W bA=h;aD(E,ef)iD A(fW<aM+1){fW=aM+iI;}eZ(B,J-1,0)aN ef[B];iD A(aI>fY-1){aI=fY-iI;}}av pw a8;d(i,2)gb{ev J+1,e=0;w af&K=i?cU[O]:cE[O];bT M=i?a5:aB;fu Q=K bS;Q;Q&=Q-1){C G=M[gl(c,Q)];++hI;x=g(x,G);e=j(e,G)n e>=x y!i){C D=0;aR(G,x,e)A(hI){
D=j(D,G-1)+hI;hI=0 n fW<D+1){fW=D+iI;dC{C D=J+1;eZ(G,e,x)A(hI){D=g(D,G+1)-hI;hI=0 n fY>D-1){fY=D-iI;}}}}av c0 a8 a8;dx(F,J+1)dh(c0[F]eL(C)fT;at++c0[aB ae[a5 ae;eZ(F,J,1)dx(N,J)c0[ep+=c0[F+1][N]+c0[F][N-1]-c0[F+1][N-1];dx(F,J)aR(N,F,J){
C D=c0[ep cu==dQ&&D<J&&(c0[1][N]-c0[1]eu>D||c0[F][J]-c0[N+1][J]>D))d(V,J)A(aB[V]<F||a5[V]>N y aB[V]>=F&&aB[V]<=N){aB[V]=N+iI n a5[V]>=F&&a5[V]<=N){a5[V]=F-iI;}}}W db=h;bI gb A(E!=O&&aI<=fW&&!cE[O]fR){e2[jL;cE[O]ds cE[O]l2 db=m n!db){S oz=lm;
bI br(O,E+1,J)oz+=cE[O]fR?ad*ge:(l3?fz*au:g(ad*ge,fz*au));S dl=a7-oz;A(dl>=0){bI br(O,E+1,J)A(!cE[O]fR&&!l3){S i=kx;A(i>dl){e2[O]fS db=m;bY-i>dl){e2[jL;db=m;aJ!db&&(qX||dl<=a7/200)&&dl<a7/5+1){aA(C E=0;E<J dD E){af ck=cE[E];ck ds gb A(E!=O&&!cE[O]fR&&!l3){
af nz=cU[O];nz.dy(O);S k=0;W bx=h;cq<hS&&!bx;++B)aA(aO Q=ck.c[B];Q&&!bx;Q&=Q-1)cs=gl(B,Q);d(V,hS)aA(aO Z=nz.c[V]&~cU[F].c[V]&~cE[F].c[V]fP{C N=gl(V,Z);S i=aq[F]*ay[N]-aq[N]*hM;A(i>0&&(k+=i)>dl){bx=m;bZ aJ bx){e2[O]fS db=m;}}}}aJ db){bA=m;la(e2,a2)v a2)aL;
bI e2[E]aU bI fu Q=cU[nA v nI e2[jL;aJ!bA)bZ W a2=m;la(e2,a2);rH();am qP(){av be[p],e[p];at{be[B]=aW?bh[B]:gk[B];e[be ae=B;}ja[0]=jb[0]=0;at aN be[B];ja[c2=ja[B]+ad;jb[c2=jb[B]+au;}t a4=bu E,C G)->S{T au*ja[G]+ad*(ix-jb[G]);};ar S ax[p];bI ax[E]=a4(E,dJ(e[E],aM-1,aI-1));
bI{h5[E][E]=0.0f;gb A(E!=O)cs=j(aM,fW-1)-1,N=g(aI,fY-1)-1;S bx;A(aW){S Z=ad+fz,a1=au+ge;ev 0,aC=J;bO(x<aC){C Q=(x+aC)>>1;A(Z*ay[be[Q]]<=a1*aq[be[Q]])aC=Q;bn x=Q+1;}bx=pV(O,x)-ax[O])cR{C hg[5]={e[E],e[O],(e[E]+e[O])>>1,F,N};bx=1LL<<62;aD(x,hg){x=F<=N?dJ(x,j(0,F),bb N)):dJ(x,0,J);
bx=g(bx,pV(O,x)-ax[O])b1 h5[es=(float)((bx+j(0LL,kx)/2)*a6 b1}dI o0{dI dX{C fN,io;S dc;};bt<bt<dX>>Y;aG f6,h3,a;explicit o0(C aQ):Y(aQ),f6(aQ),h3(aQ){a.f2(aQ);}bM lt hO O,S D){Y[E].z({O,o(Y[O]),D});Y[O].z({E,o(Y[E])-1,0});bi qH(C K,C f){fk(cy(f6),-1);a aU f6[K]=0;
a.z(K);d(aC,o(a))aN a[aC];aA(t&k:Y[E])A(k.dc>0&&f6[k.fN]<0){f6[k.fN]=f6[E]+1;a.z(k.fN b1 T f6[f]>=0;}bU S ns hO f,S a4 y E==f||!a4)T a4 ba&B=h3[E];B<o(Y[E]);++B){t&k=Y[E][B];A(k.dc>0&&f6[k.fN]==f6[E]+1)A(S M=ns(k.fN,f,g(a4,k.dc))){k.dc-=M;Y[k.fN][k.io].dc+=M;
T M;}}T 0;}bU S qf(C K,C f){S a4=0;bO(qH(K,f)){fk(cy(h3),0);bO(S M=ns(K,f,1LL<<60))a4+=M;}T a4;}};bU bM mV(w aG&b5,aG&gD,C&cL bv){C G=o(b5)v G)T;A(G==1||b2()>l){t f=b5;eE(f bD,pj;T;}S jo=0,oV=0;dt{gD[b5 ae=B;jo+=aq[b5 ae;oV+=ay[b5 ae;}aG gC,mL;{o0 i(G+2);
C gQ=G,fE=G+1;S bQ=0;dt aN b5[B];S F=au*jo-ad*oV;A(F>0){i.lt(gQ,B,F);bQ+=F;bY F<0)i.lt(B,fE,-F);nJ gD[O]>=0)i.lt(gD[O],B,10000000000000000LL);}S ic=i.qf(gQ,fE);A(bQ-ic>0)dt(i.f6[B]>=0?gC:mL).z(b5 aV;}aD(E,b5)gD[E]=-1;A(gC cG||mL cG){t f=b5;eE(f bD,pj;T;}mV(gC,gD,cL,l);
mV(mL,gD,cL,l);am np(H l){C cL=0;aG gD(J,-1),fd(J);iota(cy(fd),0);mV(fd,gD,cL,l);bi qZ(C rY,W cf,w af&pK,bT qU){av li[p],fH[p];C gx=0;at A(!pK.dw(B)){li[B]=qU[B]v li aV fH[gx++]=B;}aA(C G=rY;cf?(G<=J):(G>=1);G+=cf?1:-1){C df=-1,ap=cf?(J+1):0;d(B,gx)aN fH[B];
A(cf?(aM<=G&&aI<ap):(aI>=G&&aM>ap)){ap=cf?aI:aM;df=B;aJ df<0||(cf?(ap<G):(ap>G))q C E=fH[df];fH[df]=fH[--gx];n8 A(!pK.dw(O)&&!--li[O])fH[gx++]=O;}ai}using qi=H(*)(C,C,C,bM*);bU W j6(C*X,W cf,qi q7,bM*hh,C gF=48 bv=1e9){af bB;bB dq av bK[p];bI bK[E]=(C)(cf?c9[E]bC:cI[E]bC);
X[0]=X[J+1]=J;eh bg;bg.gc;W k9=aW||gH;d(K,J){C G=cf?(K+1):(J-K),cl=-1,rK=cf?X[cQ:X[du;bg aU bI A(!bB fR&&!bK[E]&&(cf?aM<=G:aI>=G)){bg.b4(-q7(E,rK,G,hh),E);A(cl<0||(cf?(aI<a5[cl]||(aI==a5[cl]&&iQ(E,cl))):(aM>aB[cl]||(aM==aB[cl]&&iQ(cl,E)))))cl=E n cl<0 q C bA=-1;
A(gF>0&&o(bg)>1 y k9){bA=min_element(cy(bg))->dZ;bB.dy(bA);pZ]cR{eE(cy(bg));C no=0;aA(t[iw,E]:bg){(bM)iw;A(E==cl){bA=E;aL n(no&3)==0 dp>l){gF=0;aL n no++>=gF)aL;bB ds n8--bK[O];A(qZ(G+(cf?1:-1),cf,bB,bK)){bA=E;bZ n8++bK[O];bB.gq(E)fV bA<0||(bA==cl&&!k9)){
bA=cl;bB.dy(bA);pZ];}bj=bA;}ai bi jH(C cL,C aj,w cM&db,aG&jz bv=1e9,cM*c5 fU,cM*d2 fU y cL<=0||aj<cL q H f7=1e30,bP eI;aA(H Z:db)A(Z<1e16){f7=g(f7,Z);bP=j(bP,Z)n f7>bP q H b6=j(1e-12,bP-f7);kN S lp=10000000000LL,qj=100000000000000LL,o5=1LL<<60;
bt<S>F(cL*aj),E(cL+1,0),O(aj+1,0),c7(aj+1);d(B,o(db))F[B]=(db[B]>=1e16)?qj:(S)llround((db[B]-f7)/b6*lp);aG M(aj+1,0),pN(aj+1,0);bt<char>bB(aj+1);dx(B,cL){A((B&31)==0 dp>l q M[0]=B;C fm=0;fk(cy(c7),o5);fk(cy(bB),0);do{bB[fm]=1;C ou=M[fm],ht=0;S jB=o5,qz=E[ou];
w S*ha=&F[(ou-1)*aj];dx(V,aj)A(!bB[V]){S D=ha[V-1]-qz-O[V]cu<c7[V]){c7[V]=D;pN[V]=fm n c7[V]<jB){jB=c7[V];ht=V;aJ!ht q aR(V,0,aj){A(bB[V]){E[M c3+=jB;O[V]-=jB cR c7[V]-=jB;}fm=ht;}bO(M[fm]);do{C ht=pN[fm];M[fm]=M[ht];fm=ht;}bO(fm);}jz.assign(cL,-1);
dx(V,aj)A(M[V]>=1&&M[V]<=cL)jz[M[V]-1]=V-1;d(B,cL)A(jz[B]<0||db[B*aj+jz ae>=1e16 q A(c5){c5->gK(cL);d(B,cL)(*c5)[B]=f7+(H)E[c2/lp*b6 n d2){d2->gK(aj);d(V,aj)(*d2)[V]=(H)O[V+1]/lp*b6;}ai am i3(H b){H e7=j(eX,aP?e3:eX)*a6;
H eW=(e7>0.65)?g(3.5,0.85*sqrt(1.0+j(f8,e7>0.85?6.0 bJ))):((e7>0.10)?0.35:0.02);C qG=g(J-1,40),ox=g(J-1,24);eh cB;cB.gc;cM cJ;cJ.gc;av e0[p],P=0;H a3=0;C gW=0;d(i,2)bI{++P;C D=0;cB aU cJ aU gb cs=i?O:E,N=i?E:O;A(F==N||eg[ep a0 H c=aS(F,N,b)-eW*h5[ep;
cB.b4(-c,O)v i)cJ.z(c)n!i&&!cJ cG){C Q=o(cJ)/2;id(fy,fy+Q,cJ.fw;a3+=*max_element(fy+Q,cJ.fw-cJ[Q];++gW;}C*q6=i?e6[E]:dz[E];C hA=g(qG,o(cB));A(hA>0){ee(cB,hA,m);d(B,hA)pc aJ ox>0&&o(cB)>hA&&eW>0.01){aA(t&oy:cB){C O=oy.dZ;oy.ca=-aS(i?O:E,i?E:O,b);}C ia=g(o(cB),hA+ox);
ee(cB,ia,m);cq<ia&&D<lo;++B)A(e0[cB[dT]!=P)pc}}(i?cv[E]:c1[E])=D n gW>0)hY=a3/gW;}dI iO{C X a8,bN ah;S bm a8,cS a8,ii a8,ih a8,hy a8,hx a8;S ew=0,dX=0,dv=0;W k4=h;bU bM ey(bT F){cZ(X,F);mI();am mI(){bm[0]=cS[0]=ii[0]=ih[0]=hy[0]=hy[1]=hx[0]=hx[1]=0;kS(X,ew,dX,dv);
mJ(1);am mJ(C s){aR(G,j(1,s),J)cs=bj;bN[F]=G;S mu=aq[F],jt=hM;ii[G]=ii[cQ+mu*cS[cQ;ih[G]=ih[cQ+mu*jt;bm[G]=bm[cQ+mu;cS[G]=cS[cQ+jt;A(G>1){bd X[cQ;hy[G]=hy[cQ+bf[F][M]-bf[M][F];hx[G]=hx[cQ+bw[F][M]-bw[M][F];}}k4=h d8 kR(y k4)mJ(1);am rG(C s,C r y dm>0.35){
mJ(s);T;}aA(C G=j(1,s),k=bb r);G<=k;++G)cs=bj;bN[F]=G;bm[G]=bm[cQ+aq[F];cS[G]=cS[cQ+hM;}k4=m d8 k5(cO,S&bK,S&cT,S&bL)w{A(!k4){bK=hy[N]-hy[F];cT=hx[N]-hx[F];bL=2*(ii[N]-ii eu)+(ih[N]-ih eu)-(cS eu+cS[N])*(bm[N]-bm eu);T;}bK=cT=0;S c8=0,aj=0,oj=0,oi=0;fQ aN bj,O=X[F+N-G];
c8+=oj*au;oj+=ad;aj+=oi*ge;oi+=fz;A(G<N){C c=X[du;bK+=bf[c][E]-bf[E][c];cT+=bw[c][E]-bw[E][c];}}bL=aj-c8 bR W ld(cO)w aN ab,O=b7;A(N<aM||N>aI||F<fW||F>fY q l0 A(ce<=N q aD(c,c9[O])A(ce>=F q ai bi pz(eP)w{A(aW)ai C iS=dQ,rf=D-N;fQ A(G+rf>a5[bj]q pl ku{C oW=ce;
A(oW>N&&oW<=D q}ai bi kH(cO)w{A(aW)ai fQ{C dM=F+N-G;A(dM<aB[bj]||dM>a5[bj]q}fQ ku A(ce<=N q ai bi qO(eP)w{C iS=dQ,pB=D>N?D-iS+1:D;d(f,iS)aN X[N-f];A(pB+f<aM||pB+f>aI q}A(D>N){pl ku A(ce<=D q}bn{br(G,D,F)A(G+iS>a5[bj]q fQ{ku A(ce<=N q aD(c,c9[X[G]])A(ce>=D&&ce<F q}
}T m d8 g6(hE,C s,C r){ew+=bK;dX+=cT;dv+=bL;rG(s,r);am lP(cO,hE){bW(ab,b7);g6(al,dE;am lB(eP,hE){rotate(jN,X+D+1);g6(al,F,D);am oD(cO,hE){gL(jN);g6(al,dE;am qs(eP,hE){gL(jN)cu>N)rotate(jN,X+D+1);bn rotate(X+D,jN);g6(al,g(F,D),j(N,D)b1;dW bM ez(eP,C i,S&Y,S&k){
Y+=bf[ep-bf[D][i];k+=bw[ep-bw[D][i]d8 ll iJ,cO,S&Y,S&k,S&D){bT X=K.X;C E=ab,O=b7;D=(fz-ad)*(eO[N-1]-eO[F])+(au-ge)*(ct[N-1]-ct[F])+fz*au-ad*ge;Y=k=0;ez(d9,O,d9,E ga(E,dO,O,dO,Y,k);A(F+1==N)ez(O,E,E,O,Y,k);bn{ez(O,X[F+1],E,X[F+1]ga(X[N-1],E,X[N-1],O,Y,k b1 dW bM jU iJ,eP,n7;
Y=k=0;G=(ct[D]-ct[N])*(eO[N]-eO eu)-(ct[N]-ct eu)*pW(X[D],ab,b7,dO ga(b7,n6,Y,k)d8 nU iJ,cO,n7;K.k5(F,N,Y,k,G);ez(d9,b7,d9,ab ga(ab,dO,b7,dO,Y,k)d8 qe iJ,eP,n7;K.k5(F,N,Y,k,G);S Z=ct[N]-ct eu,a1=eO[N]-eO eu cu>N){G+=(ct[D]-ct[N])*a1-Z*pW(X[D],b7,b7,dO ga(ab,n6,Y,k)cR{
G+=Z*(eO eu-eO[D-1])-(ct eu-ct[D-1])*a1;ez(X[D-1],b7,X[D-1],X[D]ga(ab,X[D],d9,ab ga(d9,dO,b7,dO,Y,k b1 dW bM pv iJ y K.dv<=a7)kc(K.X,K.ew,K.dX,K.dv)bR W nQ iJ,gY,H gS){T K.dv+dU&&(f1+K.ew<=0||gS*Y hG k-a6*D>1e-13)&&j5(K.ew+Y,K.dX+k,K.dv+D,K.ew,K.dX,K.dv);
}ar H mP ah ah,lN ah,lM ah;ar float nv ah ah;ar W lx=h,oC=h;bU bM qJ(dR fe,H g4=bF C j2=0 bv=1e9,W fg=h){ar H h9 ah,eV ah,gJ ah,e5 ah,k6 ah,kP ah;jO h9[B]=eV[B]=gJ[B]=e5[B]=-1e18;t i4=bu E,C O,H Q){T(E==J||O==J)?0.0:(b*bf[es-fe*bw[es-Q*h5[es);};t a2=bu E,C O){
T E==J?(O<J&&fW<=1):(O==J?(E<J&&aI>=J):!eg[es);};pm;h9[E]=j(h9[E],c);e5[O]=j(e5[O],c);}jO{A(h9[B]<-1e17)h9[B]=0.0;A(e5[B]<-1e17)e5[B]=0.0;}pm;eV[O]=j(eV[O],c-h9[E]);gJ[E]=j(gJ[E],c-e5[O]);}jO{k6[iF h9[B]+(gJ[B]<-1e17?0.0:gJ aV);
kP[iF(eV[B]<-1e17?0.0:eV aV+e5 aV n j2==1&&J>=6 c4 lx=h;C K=J+1;cM e9(K*K,1e18),p3(K*K,1e18),hj,hk,lf,lg;aG e;nC A(a2(E,O))e9[E*K+O]=p3[O*K+E]=-i4(E,O,g4);A(jH(K,K,e9,e,l,&hj,&hk)&&jH(K,K,p3,e,l,&lf,&lg)){W eD=m;d(B,K)A(j({eR(hj aV,eR(hk aV,eR(lf aV,eR(lg aV}
)>1e6){eD=h;aL n eD){lx=m;oC=fg;jO{lN[B]=-0.5*(hj[B]+lg aV;lM[B]=-0.5*(hk[B]+lf aV;}}aJ j2>0&&lx){W f=(fg!=oC);jO{k6[iF k6[B]+(f?lM[B]:lN aV);kP[iF kP[B]+(f?lN[B]:lM aV b1 nC{H c=i4(E,O,0.0)-k6[E]-kP[O];mP[es=c;nv[O][E]=(float)c;}}
ar aG hb[p],is hK af fr[p],gM hK float hd[p],iv[p];S mU=0;bU W qK(dR fe){C bg=0;cM cJ;aG aa;cJ.gc;aa.gc;d(c,J){fr[c]dq gM[c]dq hb[c]aU is[c]aU hd[c]=iv[c]=0.0f;}d(c,J){W b6=h;d(i,2){cJ pk)cJ.z(b*bf[ep-fe*bw[ep);}C aQ=o(cJ);A(aQ<12 a0 bd aQ/2,a=(4*aQ)/5;id(fy,fy+a,cJ.fw;
H mF=cJ[a],bP=*max_element(fy+a,cJ.fw;id(fy,fy+M,fy+a);H oX=cJ[M],fC=bP-mF;A(fC<=1e-6||fC<=2.1*j(1e-9,mF-oX)a0 H qu=mF+0.15*fC;aa pk&&b*bf[ep-fe*bw[ep>=qu)aa.z(E)n!aa cG&&o(aa)<=g(16,aQ/5)){af&Q=i?gM[c]:fr[c];aD(E,aa){Q ds(i?is[E]:hb[E]).z(c);}
(i?iv[c]:hd[c])=(float)(0.95*(bP-oX));b6=m;}}bg+=b6;}T bg>=j(8,J/4);am nh(){S im=0,bg=lm l7 bg+=au*im;im+=ad;}mU=bg;av aZ[p],e4 hK H cD[p],bp[p];C cN=0 l7 aZ[cN]=e4[cN]=B;cD[cN]=ad;bp[cN]=au;++cN;bO(cN>=2&&cD[cN-2]*bp[cN-1]>cD[cN-1]*bp[cN-2]){e4[cN-2]=e4[cN-1];
cD[cN-2]+=cD[cN-1];bp[cN-2]+=bp[cN-1];--cN;}}W nt=h;d(f,cN){H rE=bp[f]>0.0?cD[f]/bp[f]bJ;aR(B,aZ[f],e4[f])aN gk[B];jw[E]=bp[f]>0.0?rE*au:(H)ad;A(eR(jw[E]-ad)>1e-6*j(cH(H)ad))nt=m;}}cn=nt&&(bg>eX+j(1LL,a7/30));am lE(){at{C rq=J+1-a5[B],cL=J+1-aB[B];aB[B]=rq;
a5[B]=cL;bW(cE[B],cU aV;bW(c9[B],cI aV;bW(aq[B],ay aV;}at br(V,B+1,J){bW(bf[em,bf[V]aV;bW(bw[em,bw[V]aV;bW(eg[em,eg[V]aV;bW(h5[em,h5[V]aV;}gL(bh,bh+J);at hW[bh ae=B;le();gL(gk,gk+J)v aW&&ao)nh();}dI qo{C fB=0,P=0,dd=0;bt<aO>jG;aG jI,hq;dW C ot(aO G)w{
T(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(fB-1));}bM oB(C K){fB=K;jG.assign(fB,0);jI.assign(fB,0);hq.assign(fB,0);P=1;}bM ey(C dc){C K=1;bO(K<dc)K<<=1;oB(K);dd=0;}bM nN(){++P;dd=0;}bM qA(){t a2=cp(jG);t h7=cp(jI),jo=cp(hq);C ru=fB,rt=P;oB(fB<<1);d(B,ru)A(jo[B]==rt){
bd ot(a2 aV;bO(hq[M]==1)M=(fX&(fB-1);hq[M]=1;jG[M]=a2[B];jI[M]=h7[B];}}C q9(aO mc,C rr y dd*2+4>=fB)qA();bd ot(mc);bO(hq[M]==P y jG[M]==mc)T jI[M];M=(fX&(fB-1);}hq[M]=P;jG[M]=mc;jI[M]=rr;++dd;T-1;}};
bU W lH(dR fe,H ac,C gP,W h1,C*m6,ks bv,W*ki fU,H g4=bF C j2=0,W fg=h,H*nc fU,bT kV fU,H r3=0.0 y ki)*ki=h;dI qk{W N;~qk(y N)lE(b1 nY{fg};A(fg)lE();cx iP(J+2),lS,gU;C mi=0;d7{at aN bh[B];A(aM<=G&&aI>=G)eK fS}mi=j(mi,o(eK));}W bG=(mi>64),bB=h1&&qK(b,fe);W gN=j2<0,hC=ao&&!gN;
C ca=-1;A(gN y!bB||!bG q bI A(!hd[E]y ca>=0||aM>1 q ca=E;}}qJ(b,fe,g4,bB?0:j2,l,fg);H fC=b2();W d6=h1&&hC&&cn,fL=bG||bB||d6;W kg=h1&&hC&&a7>=eX&&(!d6||eX>=bX(0.90));S rj=(a7-eX)+(d6?a7/30:0);ar af gF a8,ls a8,m5[p],lU a8,lT a8;ar W mk a8;av b6[p],e0[p],hv=0;
ar S ly[p],lz[p],oK[p],mR[p],k7 hK H mS hK aG fN ah;af j3{},oZ{};A(fL){dh(gF eL(af)fT;dh(ls eL(af)fT;dh(mk eL(W)fT;dh(lU eL(af)fT;bI{j3 ds mk[aI]=m;C e=gd;ly[e]=ad;lz[e]=au;oK[e]=lG[E];aR(G,a5[E],J)gF[G]ds aR(G,aB[E],a5[E]){ls[G]ds lU[G].dy(e)fV bG){gU.gK(J+2);
bI{m5[E]dq aD(c,c9[E])m5[E].dy(c);A(c9[E]cG)oZ ds}d7{gU[G]=eK;eE(gU[G]fZ,gU[G].end(),[](cO){T a5[F]<a5[N];});}eh cB;cB.gc;aR(E,0,J){cB aU fN[E]aU gb A(E==J?fW<=1:(E!=O&&!eg[es))cB.b4(-mP[es,O);C f=g(32,o(cB));ee(cB,f,m);d(B,f)fN[E].z(cB[dT);aJ d6){dh(lT eL(af)fT;
A(bG)lS.gK(J+2)l7 b6[E]=B;mR[B]=ad;k7[B]=au;mS[B]=jw[E];aR(G,aB[E],a5[E]){lT[G].dy(B);A(bG)lS[G]fS}}}dI ql{aO Q,aC;H ax;C be,D,M;f5 F;};dI o3{H K;S O;f5 x;C aQ,M;};af pT{};bt<ql>g5={{0ULL,0ULL,bF 0,1,-1,(f5)-1}},cK;bt<af>hi,mt,fJ,mr,aa,ms,kM,mq,hg,mo;W kj=bG&&hC&&(!d6||kg);
A(fL)hi.z(pT);A(bG)fJ.z(oZ);A(bB)aa.z(pT);A(kj)kM.z(j3);A(d6)hg.z(j3);bt<o3>by={{bF 0,(f5)J,-1,-1}},dj;bt<bt<f5>>mA(J+2);cx mC(J+2);qo e9;e9 .ey(j(512,gP*8));av mE[p],nl[p],oA hK S ij ah,ik ah,cD[p],bp[p],lh[p],nk[p],jr ah,il ah;ar H js ah,nr[p],nm[p],gy[64];
C rX=bG?4:(gP>=2500?6:8),p5=bG?12:64;W dc=bG;eh gV,fp,bq;gV.gc;H p4=fC;d7{A((G&7)==0){H f=b2();A(f>l q A((h1||kV)&&!(G&31)){H a4=28*(l-f)/((f-p4+1e-7)*(J-G+1));A(a4<0.96)gP=g(gP,j(16,C(gP*a4)));p4=f;}}
C gm=o(eK),gT=(C)iP[du bC v gm q aO qg=(!bG&&gm==64)?~0ULL:(!bG?((1ULL<<gm)-1ULL):0ULL);aO jD=0,nW=0,nX=0,o9=0,lv[64];C bz[64]v bG y kV)d(V,gT)A(kV[iP[du c3>G)o9 fx V;aD(E,iP[G])mE[E]=-1;d(V,gT)mE[iP[du c3=V;d(B,gm)aN eK[B];bz[B]=mE[E];A(aI==G)jD fx B;A(aI==G+1)nW fx B;
A(aI<=G+2)nX fx B;aO F=0;d(V,gm)A(cE[E].dw(eK[V]))F fx V;lv[B]=F;dC d(B,gm)oA[eK ae=B;A(hC){ij[0]=ik[0]=0;at aN bh[B];W Y=aM>G;ij[c2=ij[B]+(Y?ad:0);ik[c2=ik[B]+(Y?au:0)n!bG)d(B,gm){C e=hW[eK ae;cD[B]=ij[e];bp[B]=ik[e]n d6){jr[0]=il[0]=0;js[0]=0.0 l7 W Y=aM>G;
jr[c2=jr[B]+(Y?ad:0);il[c2=il[B]+(Y?au:0);js[c2=js[B]+(Y?jw[E]bJ b1}mA[cQ.gK(by bC);mC[cQ.gK(by bC);d(B,o(by)){mA[cQ[B]=by[B].x;mC[cQ[B]=by[B].M;}cK aU dj aU e9 aU C qV=g(bG?12:3,J-G);d(fl,o(g5)){w t&b3=g5[fl];C fi=b3 .D v fi a0 af dN,e7;A(fL)iK dN bS=j3 bS&~hi[fl]bS;
aO Q=b3 .Q,d5=0,j8=0,ng=0;W j9=h;C mW=0 v bG){d5=qg^Q;aO iA=jD&d5;A(iA&(iA-1)a0 j8=iA?iA:d5 v iA&&G<J){aO pP=nW&d5;C e5=gR(pP);A(e5>2 a0 A(e5==2)j8&=pP n!iA&&G+1<J){aO pQ=nX&d5;C j7=gR(pQ);A(j7>3 a0 A(j7==3)j8&=pQ n!j8 a0 aA(aO Z=Q fP{C B=kA(Z);A(bz[B]>=0)ng fx bz[B];
dC{iK e7 bS=ls[G]bS&dN bS;aR(i,0,qV)A(i==0||((i<=3||!(i&1))&&mk[G+i])){C D=0;iK D+=gR(gF[G+i]bS&dN bS)cu>i+1){j9=m;aL n D==i+1){iK e7 bS&=gF[G+i]bS;mW=i+1;aL;aJ j9 a0 C in=0;iK{e7 bS&=fJ[fl]bS;in+=gR(e7 bS)n!in)ex n hC y!d6||kg){S kF=0,kG=0 v bG){aA(aO Z=d5 fP{
C B=kA(Z),E=eK[B];lh[B]=ad*(bp[B]+kG)-au*(cD[B]+kF)-lG[E];kF+=ad;kG+=au;dC{fu Z=kM[fl]bS&lU[G]bS fP{C e=gl(c,Z);lh[e]=ly[e]*(ik[e]+kG)-lz[e]*(ij[e]+kF)-oK[e];kF+=ly[e];kG+=lz[e]fV d6){S im=0,mG=0;H oa=0.0;fu Z=hg[fl]bS&lT[G]bS fP{C e=gl(c,Z);
nr[e]=0.55*(mR[e]*(il[e]+mG)-k7[e]*(jr[e]+im))+0.45*(mS[e]*(il[e]+mG)-k7[e]*(js[e]+oa));im+=mR[e];mG+=k7[e];oa+=mS[e];}}}w o3*g2=&by[b3 .be];C lF[64];d(f,fi){H K=hL K;C a4=G==1?ca:-1;A(bB&&hL x<J)aD(c,hb[g2[f].x])A(aa[fl]iG!fr[c jK y!gN)K-=hd[c];bn{A(a4>=0)K eI;
a4=c;}}lF[f]=a4;gy[f]=K;}t q5=bu M,H&ap,S&df,C&cA)->W aN eK[M];S c5=(hC&&(!d6||kg))?lh[bG?gd:M]:0;H eW=hC?ac*(d6?nr[b6[E]]:(H)c5)bJ,jA=0.0;A(gN){aD(c,is[E])A(dN.dw(c)){H mg=0.30 v fr[c].pG(dN cP)mg+=0.15;A(fr[c].f3(fr[E]cP||gM[c].f3(gM[E]cP)mg+=0.25;jA-=mg*hY;
A(a5[c]<J){dN.gq(E);W qT=!gM[c jK;dN ds A(qT q}}bY bB y aa[fl]fR y hd[E]>0.0f&&!fr[E jK)jA+=hd[E];A(iv[E]>0.0f&&!gM[E jK)jA+=iv[E];}dN.gq(E);aD(c,is[E])A(dN iG!gM[c jK)jA-=iv[c];dN ds}H eY=(G==J?mP[E][J]bJ)-eW+jA;w float*gs=nv[E];ap eI;df=0;cA=-1;d(f,fi){
A(gN&&((lF[f]>=0&&lF[f]!=E)||(G>1&&!fr[E].dw(hL x)))a0 A(kg&&hL O+c5>rj a0 H O=gy[f]+gs[hL x]+eY nL df=hL O+c5;cA=b3 .be+f;}}T cA>=0;};t oU=bu M,H ap,S df,C cA)aN eK[M];aO pA=!bG?(ng|(bz[M]>=0?(1ULL<<bz[M]):0ULL)):0ULL,p9=b3 .aC^km[E];C B=e9 .q9(!bG?pA:p9,o(cK));
A(B<0){B=o(cK);cK.z({pA,p9,ap,-1,0,fl,(f5)E});}C k=o(dj);dj.z({ap,df,(f5)E,hN be,cA});hN be=k;++hN D;A(ap>hN ax)hN ax=ap;}v bG){aA(aO Z=j8 fP{bd kA(Z);A((Q&lv[M])!=lv[M])ex pX)oU(M,ap,df,cA);dC{gV aU++hv;t jS=bu E)->W{A(!e7 fR||e0[E]==hv q e0[E]=hv;bd oA[E]pX){
nm[M]=ap;nk[M]=df;nl[M]=cA;gV.b4(-ap,M);ai}eG};A(gN&&G>1){d(f,fi)aD(E,hb[g2[f].x])jS(E);bY gN||(mW>0&&mW<=14)){fu Z=e7 nK cR{C r2=bB?3:(fi<=2?14:9);t lu=bE w aG&O,C x){C Y=0;aD(E,O)A(jS(E)&&++Y>=x)bZ;d(f,fi){ev hL x;A(bB&&x<J)aD(E,hb[x])jS(E);lu(fN[x],r2)n bB)fu Z=e7 bS&aa[fl]nK;
lu(gU[G],6);A(ao)lu(d6?lS[G]:eK,8);A(o(gV)<(bB?3:p5))fu Z=e7 nK;}C fs=gN&&G==1?o(gV):g(p5,o(gV));ee(gV,fs);d(B,fs){bd gV[dT;oU(M,nm[M],nk[M],nl[M])fV cK cG q W h7=(o(cK)>gP);A(h7)dc=m;C md=h7?gP:o(cK);fp aU A(h7){d(B,o(cK))fp.b4(-hN ax+(kV?r3*gR(hN Q&o9)bJ),B);
ee(fp,gP);}g5 aU by aU g5 .f2(md);t iq=bE W a4,bt<af>&O y a4){O aU O.f2(md b1;iq(fL,mt);iq(bG,mr);iq(bB,ms);iq(kj,mq);iq(d6,mo);d(f,md){w t&K=cK[h7?fp[f].dZ:f];C ie=o(by)v h7&&!bG){pn by.z(dj[k])cR{bq aU pn bq.b4(-dj[k].K,k);C fs=g(o(bq),rX);ee(bq,fs);d(V,fs)by.z(dj[bq[V].dZ]);
}g5 .z({K.Q,K.aC,K.ax,ie,o(by)-ie,-1,(f5)-1});A(fL){af F=hi[K.M];F.dy(K.F);mt.z(F);A(bG){af e=fJ[K.M];e.gq(K.F);aD(O,cI[K.F])A(m5[O].pG(F cP)e.dy(O);mr.z(e)n bB){af N=aa[K.M],e;N.gq(K.F);iK e bS=j3 bS&~F bS;aD(c,hb[K.F])A(e iG!N iG!fr[c].f3(e cP)N.dy(c);
aD(c,is[K.F])A(e iG!N iG!gM[c].f3(e cP)N.dy(c);ms.z(N)n kj){af e=kM[K.M];e.gq(hW[K.F]);mq.z(e)n d6){af e=hg[K.M];e.gq(b6[K.F]);mo.z(e)fV fL)hi.bW(mt);A(bG)fJ.bW(mr);A(bB)aa.bW(ms);A(kj)kM.bW(mq);A(d6)hg.bW(mo)n nc)*nc=b2()-fC;A(by cG q A(ki)*ki=!dc;
fp aU d(B,o(by))fp.b4(-by[B].K,B);eE(cy(fp));A(nY.N){lE();nY.N=h;}W eY=!h1&&!dc,kU=h;C aj=g(o(fp),eY?8:24);bk cA=-1.0L;S aY=1LL<<62;av cc a8;d(f,aj){C B=fp[f].dZ,M=by[B].M;cc[0]=cc[J+1]=J;cc[J]=by[B].x;eZ(G,J-1,1){cc[G]=mA[G][M];M=mC[G][M]n fg)gL(cc+1,cc+J+1);
S aT dB;dg(cc,hR v a2 a0 A(dU)kc(cc,aT);A((eY&&!f)||(!eY&&(dU?(!kU||cA<0||e8(aT)>cA):(!kU&&D<aY)))y dU)cA=e8(aT);bn aY=D;kU=m;cZ(m6,cc);cj=Y;jV=k;c8=D;}}T kU;bi q8(dR fe,H ac,C*m6,ks bv){W eY=h;T lH(b,fe,ac,J<=18?30000:4096,h,m6,cj,jV,c8,l,&eY,bF 0,h)&&eY;
}using qh=W(*)(H,H,H,C*,S&,S&,S&,H);bU W rT(qh kQ bv){C X a8;S jR,D=0;W fa=h;A(kQ(bF bF a6,X,aT,l)){fD(X);bl;}H b=dG(aP?fb:50000LL*(J-1)),s=bF r=1e9;cq<9 dD B y!kQ(b,2.0e-6,a6,X,aT,l))aL;bl;A(dU){fD(X);A gi>0){H cV=dG(Y);A(eR(cV-b)<=b*1e-9){i2=m;bZ(b*gi)<1.0?s:r)=b;
b=pU?iC:cV);A(s>0.0&&r<=s*(1.0+1e-6))aL;ex;dC{H mh=a6,e9=a6*2.0 dB=h ba K=0;K<28 dD K y!kQ(b,2.0e-6,e9 pa a2=m;bZ mh=e9;e9*=2.5 n a2)aA(C K=0;K<12 dD K){H Q=0.5*(mh+e9)v kQ(b,2.0e-6,Q pa e9=Q cR mh=Q;}}H cV=dG(aP?fb:Y);A(eR(cV-b)<=b*1e-5)aL;b=pU?iC:cV);
iL lZ(w aG&b5,dR fo,aG&d4 bv,C cl=-1,C n1=-1,cM*c5 fU,cM*d2 fU){C G=o(b5)v G){d4 aU T m n G==1){d4=b5;ai}C K=G+1;H g4=1e-6;cM Q(K*K,0.0);A(cl>=0&&cl<J)dt{H c=aS(cl,b5[B],b);Q[G*K+B]nG n n1>=0&&n1<J)dt{H c=aS(b5[B],n1,b);Q[B*K+G]nG;}dt aN b5[B];d(V,G)A(B!=V&&!eg[E][b5 c3){
H c=aS(E,b5[V],b)-fo*h5[E][b5 c3;Q[B*K+V]nG;}}H ho=g4*40.0;dt{Q[B*K+B]=1e18;d(V,G)A(B!=V&&eg[b5 ae[b5 c3)Q[B*K+V]=ho;}Q[G*K+G]=1e18;aG aw v jH(K,K,Q,aw,l,c5,d2)q aG b3(K,-1);cx dK;d(B,K)A(b3[B]<0){aG D ba Z=B;b3[Z]<0;Z=aw[Z]){b3[Z]=1;D.z(Z);}dK.z(cp(D));}
aA(C F=o(dK);F>1 bH;--F){bd-1,a=-1,Z=-1,a1=-1;H ap=1e30;d(B,o(dK))A(!dK[B]cG&&(M<0||dK[B]bC<dK[M]bC))M=B;w t&aa=dK[M];C ib=o(aa);d(be,o(dK))A(be!=M&&!dK[be]cG){w t&gr=dK[be];C s=o(gr);d(B,ib)aN aa[B],d5=aa[(B+1)%ib];H hi=Q[E*K+d5];d(V,s){C O=gr[V],pL=gr[(V+1)%s];
H i=Q[E*K+pL]+Q[O*K+d5]-hi-Q[O*K+pL];A(i<ap){ap=i;a=be;Z=B;a1=V;}}aJ a<0)aL;w t&gr=dK[a];C s=o(gr);aG gG;gG.f2(s+ib);aR(f,0,a1)gG.z(gr[f]);dx(f,ib)gG.z(aa[(Z+f)%ib]);br(f,a1+1,s)gG.z(gr[f]);dK[a]=cp(gG);dK[M]aU}d4 aU d4 .f2(G);d(i,2)g0 D:dK)A(!D cG){bd-1;
d(B,o(D))A(D[B]==G)M=B;A((M>=0)!=(i==0)a0 br(f,(M>=0?1:0),o(D)){C O=D[((M>=0?M:0)+f)%D bC];A(O<G)d4 .z(b5[O]b1 T o(d4)==G;am lW(C*X y!aW||J<=2)T;S aT;kS(X,aT);C e4=0;W kE=(dU);bk ax=kE?e8(aT):-1.0L;S aY=D;br(e,1,J){C a4=X[e],K=X[e+1],x=X[e==1?J:e-1];Y+=bf[x][a4]-bf[a4][K];
k+=bw[x][a4]-bw[a4][K];D+=(kb-aq[a4])*ay[a4]-aq[a4]*(ix-ay[a4]);A(dU){bk M=e8(aT)v kE||M>ax){kE=m;ax=M;e4=e;aY=D;}bY!kE&&D<aY){aY=D;e4=e;aJ e4>0)rotate(X+1,X+1+e4,X+J+1);}W mX(b8,w cX&rx,dR ac hH ry bv);bU bM k1(C*X){l5 X);eF||an>bX(1.035))T;H dP ek 35&&an>a7 et{
ph=0,aY=0;H e4 eI;dx(F,J)aN P.ab,s=aM,r=aI;aD(c,c9[E])s=j(s,P.ce+1);l0 r=g(r,P.ce-1);aR(D,s,r)A(D!=F){hF F,D,el);S Y,k,G;jU(P,el,Y,k,G);A(G>=0 a0 H e=(b*Y hG k-a6*G)/(-G*a6);A(e>e4&&iH){e4=e;hX=Z;jY=a1;jZ=bo;cC=Y;di=k;aY=G fV hX<0)aL;P.lB(hX,jY,jZ,cC,di,aY);
dP}eF){cZ(X,P.X);dr}bi je(b8,w cX&a3,dR ac hH l,W&bV,W&b3){bV=b3=h;C aK=o(a3);A(aK<2||aK>13||fv q C F=a3 .front().ca,N=a3 .back().dZ,kY=P.d9,k0=P.dO;W qF=(dQ==aK);C d3[13],jC[13],eY[13],dl[13],ch[13];S ed[13],co[13];ar af eD[13],hc[13];aO gT[13]={},nw[13]={
};iE{C Z=a3[B].ca,a1=a3[dT;d3[B]=a1-Z+1;jC[B]=bc Z];eY[B]=bc a1];ed[B]=P.bm[a1]-P.bm[Z-1];co[B]=P.cS[a1]-P.cS[Z-1];ev F,e=N-d3[B]+1;eD[B]dq hc[B]dq d(f,d3[B])aN bc Z+f];x=j(x,aM-f);e=g(e,aI-f);eD[B]ds hc[B]l2}dl[B]=x;ch[B]=e;}iE d(V,B)A(eD[V].f3(hc[B]cP){
gT[B]fx V;nw[V]fx B n qF)iE{dl[B]=j(dl[B],F+gR(gT aV);ch[B]=g(ch[B],N-gR(nw aV);A(dl[B]>ch[B]q}av aX a8,eT a8;S cC=dV,di=P.dX,aY=an;W f4=h;t cd=bE bT a){W fA=m;d(f,aK)A(a[f]!=f){fA=h;aL n fA){b3=m;T;}cZ(aX,P.X);bd F;d(f,aK)aR(G,a3[a[f]].ca,a3[a[f]].dZ)aX[M++]=cr;
n5)T cu>a7)bV=m;A(o8(aT,cC,di,aY,aH)){cC=Y;di=k;aY=D;f4=m;cZ(eT,aX b1;t lK=bu B,C V)->H{T aH?0.0:aS(B==aK?kY:eY[B],V==aK+1?k0:jC[V],b);};{H i4[14][14],pM[14],fO[14];iE{pM[B]=lK(aK,B);fO[B]=lK(B,aK+1);d(V,aK)i4[em=B==V?-1e18:lK(B,V);}C gQ=1<<aK;w H eS eI;ar H as[(1<<13)*13];
ar iV bs[(1<<13)*13];av jk[1<<13];ar S jl[1<<13];fk(as,as+gQ*aK,eS);jk[0]=0;jl[0]=0;br(Q,1,gQ){ev Q&-Q,B=jX(x);jk[Q]=jk[Q^x]+d3[B];jl[Q]=jl[Q^x]+ed[B];}iE A(!gT[B]&&F>=dl[B]&&F<=ch aV as[(1<<B)*aK+B]=pM[B];br(Q,1,gQ-1){bd F+jk[Q],dN=(gQ-1)^Q;W j9=h ba Z=dN fP A(M>ch[jX(Z)]){
j9=m;aL n j9 a0 w H*ha=&as[Q*aK];C gx[14],D=0 ba Z=Q fP{ev jX(Z);A(ha[x]>gg)gx[D++]=x n!D a0 S rm=jl[Q]ba Z=dN fP aN jX(Z);A(M<dl[E]||M>ch[E]||(Q&(C)gT[E])!=(C)gT[E]a0 H eW=-ac*rm*co[E],ap=eS;C aZ=-1;d(f,D){ev gx[f];H O=ha[x]+i4[x][E]nL aZ=x;aJ aZ>=0){C B=(Q|(1<<E))*aK+E;
A(ap+eW>as aV{as[B]=ap+eW;bs[B]=(iV)aZ;}}}}C a4=gQ-1,x=-1;H ap=eS;iE A(as[a4*aK+B]>gg&&as[a4*aK+B]+fO[B]>ap){ap=as[a4*aK+B]+fO[B];x=B n x<0 q C a[14]ba f=aK-1,D=a4;f>=0;--f){a[f]=x;bd bs[D*aK+x];D^=1<<x;x=M;}cd(a)n!f4 q hu(P.X+F,eT+F,g1(C)*(dQ));P.g6(cC-dV,di-P.dX,aY-an,dE;
dr ai bi rW(b8,w cX&a3,H b hH l){W bV=h,b3=h;A(aH)T je(P,a3,bF a6,m,l,bV,b3);H ac=an>=bX(0.96)?kO():a6;A(je(P,a3,b,ac,h,l pb je(P,a3,b,j(a6,ac*0.35),h,l,ko||!bV q aA(H Q:{2.5,8.0,25.0,90.0}y fv)aL;A(je(P,a3,b,ac*Q,h,l,ko||!bV)bZ eG}bU cX oM(cO,aG b0){eE(cy(b0));
b0 .erase(unique(cy(b0)),b0 .fw;cX mT;C D=F;aD(Z,b0)A(Z>=D&&Z<N){mT.b4(D,Z);D=Z+1;}mT.b4(D,N);T mT;}bU cX m1(w b8,cO,C aK,H b,W aH,e1&aF,C mm){C gB=dQ;aK=g(aK,gB);eh fh;fh.f2(gB-1);br(G,F,N)aN cr,O=iB+1];H K=aH?0.0:(aS(E,O,b));A(mm!=0&&ad*ge>fz*au)K-=(kx)*a6*20.0;
A(mm==2)K+=nE 0.6);fh.b4(K,G);}aG b0;A(mm==3&&o(fh)>aK-1){C mB=g(o(fh),3*(aK-1));ee(fh,mB);d(B,mB)bW(fh[B],fh[b9 B,mB-1)])cR ee(fh,aK-1);d(B,aK-1)b0 .z(fh[dT);T oM(F,N,cp(b0));}bU C rR(w b8,w cX&rF,cX&d4,W*cb){dh(cb eL(W)fT;d4 aU af mz,d5;mz dq d5 dq C ip=0;
aA(t[K,k]:rF y o(d4)>=130)aL;A(K<1||k>J||K>k||cb[K-1]||cb[k+1]a0 C gB=k-K+1;A(o(d4)+1>J-(ip+gB)+1 a0 W cz=h;l6 aN bc M];A(cb[M]||dL[E]||mz fR){cz=m;aL;aJ cz a0 af lY,bx;lY dq bx dq l6 aN bc M];lY ds bx l2 bx.g3(cU[E]cP n bx.f3(d5 cP a0 d4 .b4(K,k);d5 .g3(lY cP;
mz.g3(bx cP;ip+=gB;l6 cb[M]=m;}eE(cy(d4));T ip;bi mX(b8,w cX&ha,dR ac hH bP bv){ar W cb a8;cX aZ;C ip=rR(P,ha,aZ,cb),G=o(aZ);A(G<2 q A(kW)aR(M,aZ.front().ca,aZ.back().dZ)A(dL[bc M]]q av cg a8,m3 ah,cj[p],oE[p],na[p],fG a8,lw a8,eQ a8;ar S cD[p],bp[p],ed a8,co a8,ke a8,kf a8;
C Q=0;dx(M,J)A(!cb[M]){m3[bc M]]=Q;cg[Q++]=bc M];}C cF=Q+1;A(G>cF q fk(fG,fG+cF,-1)ba M=1,B=0,Y=0;M<=J;++M y B<G&&M==aZ[B].ca){cj[B]=Y;fG[Y]=B++n!cb[M])++Y;}C s=0,r=Q;A(kW){eZ(Y,cj[0]-1,0)A(dL[cg[Y]]){s=Y+1;bZ br(Y,cj[G-1],Q)A(dL[cg[Y]]){r=Y;bZ}C aj=r-s+1;
A(aj<G q dt{t[K,k]=aZ[B];cD[B]=P.bm[k]-P.bm[K-1];bp[B]=P.cS[k]-P.cS[K-1];ev s,e=r;l6{aD(c,c9[P.X[M]])A(P.ce<K)x=j(x,m3[c]+1);aD(c,cI[P.X[M]])A(P.ce>k)e=g(e,m3[c]);}oE[B]=x;na[B]=e;}ed[0]=ke[0]=co[Q]=kf[Q]=0;d(B,Q){ed[c2=ed[B]+aq[cg ae;ke[c2=ke[B]+(fG[B]>=0?cD[fG ae:0);
}eZ(B,Q-1,0){co[B]=co[c2+ay[cg ae;kf[B]=kf[c2+(fG[c2>=0?bp[fG[c2]:0);}aA(C Y=0,F=0;Y<cF;++Y){lw[Y]=Y+1+F;A(fG[Y]>=0)F+=aZ[fG[Y]].dZ-aZ[fG[Y]].ca+1;}cM hv(G*aj,1e18);C oP=g(ip,10);dt{t[K,k]=aZ[B];C qI=bc K],d0=bc k];aR(Y,oE[B],na[B]){A(!aW&&Y!=cj aV{W a2=m;
aR(f,0,k-K)aN bc K+f];A(lw[Y]+f+oP<aM||lw[Y]+f-oP>aI){a2=h;aL;aJ!a2 a0}C oS=Y?cg[Y-1]:J,bs=Y<Q?cg[Y]:J;H bg=aH?0.0:(aS(oS,qI,b)+aS(d0,bs,b)-aS(oS,bs,b));H bV=ed[Y]+bP*(ke[Y]-(cj[B]<Y?cD[B]:0));H jt=co[Y]+bP*(kf[Y]-(cj[B]>Y?bp[B]:0));
hv[B*aj+(Y-s)]=-(bg-ac*(bp[B]*bV+cD[B]*jt)b1 aG lR v jH(G,aj,hv,lR,l)q W fA=m;dt A(lR[B]+s!=cj aV fA=h;A(fA q fk(eQ,eQ+cF,-1);dt eQ[lR[B]+s]=B;av aX a8;aX[0]=aX[J+1]=J;bd 1;d(Y,cF){A(eQ[Y]>=0)aR(Z,aZ[eQ[Y]].ca,aZ[eQ[Y]].dZ)aX[M++]=bc Z];
A(Y<Q)aX[M++]=cg[Y]n M!=J+1 q n5||!o8(aT,gX,aH)q P.ey(aX);dr ai}aG h0(w b8,H b,C mf);bU W q4(b8,cO,w char*fc,dR ac,W&bV,W&b3){bV=b3=h;C d3=dQ;A(d3<3 q av ck[p],da[p],bz[p],cV hK S jp ah,jq ah;bd 0,a=0;fQ(fc[G]?ck[M++]:da[a++])=cr v M||!a||(fX*(a+1)>32768 q jp[0]=jq[0]=0;
d(B,M){jp[c2=jp[B]+aq[ck ae;bz[B]=0;}d(V,a){jq[V+1]=jq[V]+aq[da c3;cV[V]=0 n cm)d(B,M)d(V,a){A(cE[ck ae.dw(da[V]))bz[B]=V+1;bn A(cE[da c3 .dw(ck aV)cV[V]=j(cV[V],B+1);}C cg=a+1,mx=(fX*cg*2;w H eS eI;ar H as[65536];ar iV bs[65536];fk(as,as+mx,eS);
C kY=P.d9,k0=P.dO v bz[0]&&aB[ck[0]]<=F&&F<=a5[ck[0]])as[cg*2]=aS(kY,ck[0],b)v cV[0]&&aB[da[0]]<=F&&F<=a5[da[0]])as[3]=aS(kY,da[0],b);aR(B,0,M)aR(V,0,a){A((!B&&!V)||(B==M&&V==a)a0 C ax=(B*cg+V)*2;H iW=B?as[ax]:eS,iX=V?as[ax+1]:eS;
W ie=iW>gg,eA=iX>gg v ie&&!eA a0 C bQ=F+B+V,qx=B?ck[B-1]:J,qy=V?da[V-1]:J;S bL=jp[B]+jq[V];t oh=bu c,C cK){H ap=ie?iW+aS(qx,c,b):eS;iV d0=0;A(eA){H O=iX+aS(qy,c,b)nL d0=1;}}H pC=ap-ac*(ay[c]*bL);A(pC>as[cK]){as[cK]=pC;bs[cK]=d0;}};
A(B<M&&V>=bz[B]&&aB[ck ae<=bQ&&bQ<=a5[ck ae)oh(ck[B],((B+1)*cg+V)*2);A(V<a&&B>=cV[V]&&aB[da c3<=bQ&&bQ<=a5[da c3)oh(da[V],(B*cg+V+1)*2+1);}C ho=(M*cg+a)*2;H hm=as[ho]>gg?as[ho]+aS(ck[M-1],k0,b):eS;H jD=as[ho+1]>gg?as[ho+1]+aS(da[a-1],k0,b):eS;A(hm<gg&&jD<gg q C K=jD>hm,g5=M,nn=a;
av aX a8;cZ(aX,P.X);W fA=m;eZ(G,N,F){iV bQ=bs[(g5*cg+nn)*2+K];C O=K?da[--nn]:ck[--g5];A(O!=cr)fA=h;aX[G]=O;K=(C)bQ n fA){b3=m;eG}n5 q A(D>a7){bV=m;eG}eF&&!j5(aT,gX)q hu(P.X+F,aX+F,g1(C)*d3);P.g6(Y-dV,k-P.dX,D-an,dE;dr ai bi ri(b8,cO,w char*fc,dR l){H ac=an>=bX(0.99)?kO():a6;
W bV=h,b3=h;A(kv,ac pb kv,j(a6,ac*0.35),ko||!bV q H s=ac,r=ac*2.5 ba K=0;K<5 dD K y kv,r,bV,b3))ai A(!bV)aL;s=r;r*=3.0 n!bV)aA(C K=0;K<4 dD K){H h4=iC;A(kv,h4,bV,b3))ai(bV?s:r)=h4;}eG bi rd(b8,H&b bv,e1&aF,W cW y J<6||fv q kp;ar char fc a8;t mN=bE cO y!ri(P,F,N,fc,b,l)q bl;
dP ai};t mw=bE cO,C Z,C a1){F=j(1,F);N=bb N);ev dQ,M=a1-Z+1,a=x-M;A(x<4||M<1||a<1||(fX*(a+1)>32000 q nF x);aR(G,Z,a1)fc[G]=1;T mN(dE;};C aK=(aW||ei>=80)?g(75,j(16,J/4)):g(48,j(12,ei/2));ek(cW?10:6)bH et{t i9=h0(P,b,16)dB=h;cq<g(o(i9),f?4:(cW?8:5))&&!a2 dD B){
C Q=i9[B],F=j(1,Q-aK+1),N=bb Q+aK),E=X[Q],O=X[Q+1];d(V,g(3,c1[E]))ej[dz[E]c3;A(M>Q&&M-Q<=125)N=j(N,bb M+6));}d(V,g(3,cv[O]))ej[e6[O]c3;A(M<=Q&&Q-M<=125)F=g(F,j(1,M-6));}bO((Q-F+2)*(N-Q+1)>32000 y Q-F>N-Q)++F;bn--N n mw(F,N,F,Q)){a2=m;bZ ky 2,c1[E])&&!a2 dD V)ej[dz[E]c3;
A(M<Q&&Q-M<=85){C a=31000/(Q-fX-2,Z=j(1,M-12);a2=mw(Z,bb Q+g(aK,j(8,a-(M-Z)))),M,Q-1 b1 ky 2,cv[O])&&!a2 dD V)ej[e6[O]c3;A(M>Q+1&&M-Q-1<=85){C a=31000/(M-Q)-2,a1=bb M+12);a2=mw(j(1,Q-g(aK,j(8,a-(a1-fX))+1),a1,Q+1,M-1)fV!a2)aL n cm&&!de)ek(cW?4:2)bH et aN X[dn)],D=E;
aG bA={E};bO(o(bA)<36&&!c9[D]cG){D=c9[D][ak(o(c9[D]))];bA.z(D);}D=E;bO(o(bA)<36&&!cI[D]cG){D=cI[D][ak(o(cI[D]))];bA.z(D);}bd o(bA);A(M<3 a0 C s=J,r=1;aD(Z,bA){s=g(s,bN[Z]);r=j(r,bN[Z]);}C Q=bb M+30000/(fX),F=j(1,s-j(0,Q-(r-s+1))/2),N=bb F+Q-1);F=j(1,N-Q+1);
nF(dQ));aD(Z,bA)A(bN[Z]>=F&&bN[Z]<=N)fc[bN[Z]]=1;mN(dE n iM{bd g(24,j(6,J/20)),Q=bb M+28000/(fX),F=Q>=J?1:dn-Q+1),N=bb F+Q-1);eh O;O.f2(dQ);fQ O.b4(aS(X[cQ,bj,b)+aS(bj,X[du,b)+nE 0.5),G);C G=g(M,o(O)/2);A(G>=2){ee(O,G);nF(dQ));dt fc[O[dT]=1;mN(dE;}iL nb(b8,cO,dR rn bv){
C Q=dQ;A(Q<8||Q>180||fv q A(!aW){fQ A(aB[cr]>F||a5[cr]<N q af i;i dq fQ aN cr;A(i fR q i.g3(cU[E]cP;}}aG b5(P.X+F,P.X+N+1),b6 v lZ(b5,b,rn,b6,l,P.d9,P.dO)q av aX a8;cZ(aX,P.X);d(B,Q)aX[F+B]=b6[B];S aT dB v dg(aX,hR q eF&&!j5(aT,gX)q P.ey(aX);dr ai}bU aG h0(w b8,H b,C ra y J<2)T{
};eh O;O.f2(J-1);br(G,1,J)A(!(dL[cr]&&dL[iB+1]]))O.b4(nM,G);A(O cG)br(G,1,J)O.b4(nM,G);C fs=g(ra,o(O));ee(O,fs,m);aG e;e.f2(fs);d(B,fs)e.z(O[dT);T e;}dI qn{iO&K;H b,mf;C d1[7]={},rV=0;W f3(C aQ,H jE){C hs=C(min_element(d1,d1+aQ)-d1);C F=d1[hs];S oH=ct[F],bL=0;
C oN[7],oO[7];br(B,1,aQ){C Z=d1[(hs+1)%aQ],a1=J;d(V,aQ)A(d1[V]>Z&&d1[V]<a1){a1=d1[V];hs=V n a1==J q oN[B]=Z;oO[B]=a1;bL+=(oH-ct[Z])*(eO[a1]-eO[Z]);oH+=ct[a1]-ct[Z]n jE<=a6*bL||K.dv+bL>a7 q gw a;cZ(a bD,K.X);br(B,1,aQ)aR(V,oN[B]+1,oO[B])a[++F]=K.X[V]v fD(a bD)q K.ey(a bD);
b=dG(K.ew);ai bi oe(C aQ,H jE y(++rV&511)==0 dp>=mf)ai C G=d1[aQ-1],E=K.bj;jE-=aS(E,K.X[du,b);A(aQ>=5&&(aQ&1)){H i=jE+aS(E,K.X[d1[0]+1],b);A(i>0.0&&f3(aQ,i))T m n aQ>=7 q d(B,g(aQ<3?12:5,c1[E])){C O=dz[E][B],N=K.bN[O]-1 v N||find(d1,d1+aQ,N)!=d1+aQ a0 H cF=jE+aS(E,O,b);
A(cF<0 a0 d1[aQ]=N;A(oe(aQ+1,cF))ai}eG}bM rM(){aA(C G:h0(K,b,160)y b2()>=mf)T;d1[0]=G;oe(1,0.0 b1};bU W qw(b8,H&b,W gs,eP)nD q bT X=P.X;t lD=bE){dr dP ai};S al;hF N,D,el)cu>N?(D<=a5[b7]):(D>=aB[ab])){jU(P,el,al)kt iH){kz T lD();aJ gs&&N>F&&(D>N?(D<=a5[ab]):(D>=aB[b7]))){
qe(P,F,N,D,al)kt P.qO(F,N,D)){P.qs(F,N,D,al);T lD();aJ gs&&D>N+1&&N>F){S Y,k,G;P.k5(eq;P.k5(N+1,D,Y,k,G);bK+=Y;cT+=k;bL+=G;ez(d9,b7,d9,ab,bK,cT);ez(ab,X[D],b7,dO,bK,cT);ez(dO,n6,bK,cT)kt P.kH(dE&&P.kH(N+1,D)){gL(P.X+F,P.X+N+1);gL(P.X+N+1,P.X+D+1);P.g6(al,F,D);
P.kR();T lD(b1 eG bi rN(b8 bv,C az=18 y J<4 q kp,gs=(dm>0.35);A(gs)P.kR();H dP t cz=h0(P,b,16);t hU=bE eP){T qw(P,b,gs,F,N,D);};t cd=bu s,C r,W hB)aN X[s],O=X[r];d(V,g(az,cv[E])){C a=bN[e6[E]c3;l4 a>r?a:a+1))ai}d(V,g(az,c1[O])){C a=bN[dz[O]c3;l4 a<s?a:a-1))T m n hB){
aD(D,cz)l4 D>r?D:D+1))ai l4 1)||hU(s,r,J))ai}eG};kw{C Z=ab;d(B,g(az,c1[Z]))pe aC=cd(F+1,M-1,m);bn A(M<F&&B<g(az,8)){aD(D,cz)A(!aC&&D>=M&&D<F)aC=hU(M,D,F)v aC&&M>1)ky az,c1[X[M-1]])&&!aC;++V){C a=bN[dz[X[M-1]]c3-1 pg n!aC&&F<J)ky az,cv[X[F+1]])&&!aC;++V){C a=bN[e6[X[F+1]]c3 pg;
aJ aC){bl;bZ}}ek g(o(cz),18)bH et cs=cz[f];A(F<1||F>=J a0 C Z=ab;d(B,g(8,c1[Z]))pe{aA(C D=M;D<=J pd ba D=1;D<=F pd;bY M<F)aA(C a=M;a<F&&!aC;++a)aC=hU(M,a,F);A(aC){bl;bZ}}aA(C N=2;N<=J dD N){C O=b7;d(B,g(az,cv[O]))ej[e6[O]ae;A(M<N-1&&cd(M+1,N-1,h)){bl;bZ}}
T fa d8 qd(w b8,eP,C a[3],C aw[3],S&bK,S&cT,S&bL){eN=F;dA=N;eJ=D;aw[0]=bc D];aw[1]=P.ab;aw[2]=P.b7;A(pY])n dA>eJ){bW(dA,eJ);bW(aw[1],aw[2])n pY]);}t kT=bu B){T B==eN?aw[0]:(B==dA?aw[1]:(B==eJ?aw[2]:P.X aV);};C b3[6]={eN-1,eN,dA-1,dA,eJ-1,eJ};C d5=(C)(unique(b3,b3+6)-b3);
bK=cT=0;d(f,d5){C G=b3[f];bK+=bf[kT(G)][kT(G+1)]-bf[cr][iB+1]];cT+=bw[kT(G)][kT(G+1)]-bw[cr][iB+1]];}S eA=P.bm[dA-1]-P.bm[eN],eb=P.cS[dA-1]-P.cS[eN],h6=P.bm[eJ-1]-P.bm[dA],c0=P.cS[eJ-1]-P.cS[dA];t ni=bu r1,C n2,C n3){
T aq[r1]*(eb+c0+ay[n2]+ay[n3])+aq[n2]*(c0+ay[n3])+ay[n2]*eA+ay[n3]*(eA+h6);};bL=ni(aw[0],aw[1],aw[2])-ni(bc eN],bc dA],bc eJ])bR W qN(w b8,w C a[3],w C aw[3]y!cm)ai t dM=bu c){T c==aw[0]?eN:(c==aw[1]?dA:(c==aw[2]?eJ:P.ce));};d(f,3){
aD(c,cI[aw[f]])A(dM(c)<=a[f]q aD(c,c9[aw[f]])A(dM(c)>=a[f]q}ai bi rO(b8 bv,C az=14 y J<3 q kp;H dP aA(C F=1;F<=J dD F){C iU=ab;A(dL[iU]a0 d(qD,g(az,cv[iU])){C N=bN[e6[iU][qD]]+1;A(N<1||N>J||N==F||N<aB[iU]||N>a5[iU]a0 C hB=b7;A(dL[hB]a0 d(qE,g(az,cv[hB])){
C D=bN[e6[hB][qE]]+1 cu<1||D>J||D==F||D==N||D<aB[hB]||D>a5[hB]a0 C fM=X[D];A(F<aB[fM]||F>a5[fM]||dL[fM]a0 C a[3],aw[3];S al;qd(P,F,N,D,a,aw,al)kt qN(P,a,aw)){bc eN]=aw[0];bc dA]=aw[1];bc eJ]=aw[2];P.g6(al,eN,eJ);dr dP bl;goto rp;}}}rp:;iL hZ(b8 hH l,W g9=h){
kp;H dP t i8=bE){eF){dr dP}};t kD=bE hE)->W{A(aH)T bL<0;A(an+bL>a7 q T an>a7||nQ(P,al,b);}ba bQ=0;bQ<4 dD bQ){W f4=h;C rl=(aH||g9)?g(J-1,20):g(J-1,6)ba F=1;F<=J dD F)aN ab v jQ){ph=0,aY=0;H ax eI;t iT=bu D y D<1||D>J||D==F||D<aM||D>aI)T;hF F,kq v kD(al))T;
H K=b*bK hG cT-a6*bL;A(K>ax&&iH){ax=K;hX=Z;jY=a1;jZ=bo;cC=bK;di=cT;aY=bL;}};d(B,cv[E])ej[e6[E]ae;iT(M<F?M+1:M);}d(B,c1[E])ej[dz[E]ae;iT(M>F?M-1:M)n hX>0){P.lB(hX,jY,jZ,cC,di,aY);i8();f4=bl;ex;}}aA(C d3=(aH||g9?1:2);d3<=rl&&F+d3-1<=J;++d3){C N=F+d3-1,O=b7;
W c7=h;t jg=bu D)->W nD||(D>N?D>fY:D<aM)q hF N,kq v kD(al)||!iH q kz i8();ai};A(aH||g9){C b6=(J>250&&d3>5)?2:1,gE=bb fY),iZ=j(1,aM);br(G,F,N)gE=g(gE,a5[bj]+N-G);aR(G,N+1,gE)A(G-d3<aB[bj]){gE=G-1;bZ aA(C D=N+1;D<=gE&&!c7;D+=b6)c7=jg(D);aR(G,F+1,N)iZ=j(iZ,aB[bj]-(G-F));
eZ(G,F-1,iZ)A(G+d3>a5[bj]){iZ=G+1;bZ aA(C D=F-1;D>=iZ&&!c7;D-=b6)c7=jg(D)cR{cq<g(cv[E],24)&&!c7;++B)ej[e6[E]ae;c7=jg(M>N?M:fX;}cq<g(c1[O],24)&&!c7;++B)ej[dz[O]ae;c7=jg(M<F?M:M-1);aJ c7){f4=bl;bZ}}kw aN ab,ia=bb aI);aR(N,F+1,ia)A(aB[b7]<=F){S al;ll(P,eq;A(kD(al)&&P.ld(dE){
P.lP(eq;i8();f4=bl;E=ab;ia=bb aI)fV!jQ&&(!de||g9||kI<=0)c4 W aC=rN(P,l,de?10:(g9?20:14));A(aC){f4=bl;i8();}kI=aC?0:2;bY kI>0)--kI;A((dm>0.45||aH||g9||kK<=0)c4 P.kR();W aC=h;t mv=bE cO y N<=F+1||N>a5[ab]||F<aB[b7]q S al;nU(P,eq;A(kD(al)&&P.kH(dE){P.oD(eq;P.kR();
i8();aC=f4=bl;ai}eG}v aH&&dm>0.45){kw aN ab;d(B,g(24,c1[E]))ej[dz[E]ae;A(M>F+1&&mv(F+1,M))aL;A(M<F-1&&mv(M+1,F))bZ aJ!aC||g9||aH)kw aR(N,F+2,J){A(N>a5[ab])aL;mv(dE;}kK=aC?0:5;bY kK>0)--kK v jQ&&(de||ma||g9||kJ<=0)c4 W aC=rO(P,l,(de||ma)?16:10);A(aC){f4=bl;
i8();}kJ=aC?0:5;bY kJ>0)--kJ v f4)bZ T fa;bi rb(b8,H&b,kn;A(aW){ar w C rP[]={2,3,4,6,8};ek(cW?22:10)bH et{C b6=b9 bb 22),bb cW?160:95)),F;A(ao&&f<6&&J>=30){C az=rP[ak(5)],rk=b9 1,az-1)*J/az;F=dJ(rk-b6/2+b9-8,8),1,J-b6+1)cR F=dn-b6+1);H fo=(ao&&(f&1))?(f%4==1?0.35:1.5)bJ;
A(nb(P,F,F+b6-1,b,fo,l)){bl;dP}dC{cX jd ba K=1;K<=J;){af i{};C k=K;bO(k<=J&&!i.dw(bc k])&&!dL[bc k]]){i.g3(cU[bc k]]cP;++k n k-1>=K+1)jd.b4(K,k-1);K=(k==K)?K+1:k;}ek g(o(jd),cW?16:6)bH et{t[F,N]=jd[ak(o(jd))];A(dQ<8 a0 A(dQ>100){F=b9 F,N-80);N=F+80;}
H fo=ao?(f%3==0?0.0:(f%3==1?0.35:1.2))bJ;A(nb(P,F,N,b,fo,l)){bl;dP}}iL rc(b8 hH&b,kn;H ac=an>=bX(0.99)?kO():a6;t pI=bE w cX&aZ,H bP y aZ bC<2)T;A(mX(P,aZ,b,aH?a6:ac,aH,bP,l)||(!aH&&an>=bX(0.90)bH&&mX(P,aZ,b,j(a6*4.0,ac*3.5),h,bP,l))){bl;dP}};C s=1,r=J;A(kW){
C Q=0;aA(t[K,k]:n0)A(k-K+1>Q){Q=k-K+1;s=K;r=k n Q<10 q}C eD=r-s+1,jJ=g(eD/3,aW?(cW?120:70):g(40,j(6,ei/2)));A(jJ<2 q t dk=bu G){T aS(iB-1],cr,b)+nM;};cX aZ;eh O;t my=bE eh&a,C G,H bP){ee(a,G);aZ aU dt aZ.b4(a[dT,a[dT);pI(aZ,bP);};A(ao&&!aH){
jM O.b4((aq[cr]*(H)ix+ay[cr]*(H)kb)*(1.0+0.05*aF.jT()),G);eE(cy(O))v ak(2))my(O,g(eD,jJ*2),0.5);bn{bd j(4,eD/3);eh K;d(B,M)K.b4(dk(O[dT),O[dT);my(K,g(M,b9 10,28)),1.0);aJ!aH c4 O aU jM O.b4(dk(G)+nE 0.4),G);my(O,g(eD,jJ*2),1.0)n iM{C N=!ak(3)&&eD>=24?2:1;
aZ aU aA(C G=s;G+N-1<=r;G+=N+1)aZ.b4(G,G+N-1)ba B=o(aZ)-1;B>0;--B)bW(aZ[B],aZ[ak(B+1)]);A(o(aZ)>jJ)aZ.gK(jJ);pI(aZ,ak(2)?1.0 bJ);iL re(b8 hH&b,kn;t cd=bE w cX&a3 y b2()<l&&rW(P,a3,b,aH,l)){bl;dP}};A(J>=3 c4 C aK=bb cW?12:10),jc=j(2,aK/2);cX a3 ba F=1;F<=J-aK+1 bH;
F+=jc){a3 aU br(G,F,F+aK)a3 .b4(G,G);cd(a3)n J>aK){a3 aU aR(G,J-aK+1,J)a3 .b4(G,G);cd(a3);aJ J>12 c4 cd(m1(P,1,J,cW?13:12,b,aH,aF,0));cd(m1(P,1,J,12,b,aH,aF,1));t i9=h0(P,b,24);ek g(o(i9),cW?10:4)bH et{aG b0={i9[f]};C rU=aW?J:g(120,j(20,ei/2))ba V=0;V<o(b0)&&o(b0)<12;
++V){d(i,2)aN bc b0[V]+i],count=i?cv[E]:c1[E];d(B,g(count,10)){bd i?P.bN[e6[E]ae:P.bN[dz[E]ae-1;A(M&&M<J&&abs(M-i9[f])<=rU&&find(cy(b0),M)==b0 .fw{b0 .z(M);bZ}aJ o(b0)<4 a0 eE(cy(b0));cd(oM(b0 .front()+1,b0 .back(),b0));}ek(cW?16:8)bH et{C b6=b9 bb 18),J),F=dn-b6+1);
cd(m1(P,F,F+b6-1,cW?b9 11,13):11,b,aH,aF,f%4));}iL ir(b8,W aH,kn;H dP A(!jQ&&J>=6 bH y rd(P,b,g(l,b2()+(hJ)*0.55),aF,cW))bl;A((aW||ei>=60)bH&&rb(P,b,g(l,b2()+(hJ)*0.45),aF,cW))bl n!de&&J>=10 bH&&(aW||ei>=20)&&rc(P,aH,b,l,aF,cW))bl;A(re(P,aH,b,l,aF,cW))bl;
T fa;am oL(b8 bv,e1&aF){av ag a8,eW[p];cZ(ag,P.X);t nV=bu&gA,C&ec,S&D){gA=ec=0;S Y,k;d7 cs=ag[G];eW[F]=G;gA+=j(0,aB[F]-G)+j(0,G-a5[F]);}bI nJ eW[E]>=eW[O])++ec;kS(ag,aT);};C gA,ec;S D;nV(gA,ec,D);t jC=bu B,C M,S Z){T(Z>a7?(Z-a7)*a6*100.0 bJ)+B*5.0+M*20.0;
};H by=jC(gA,ec,D),cd=b2()ba B=0;!aP;++B y(B&255)==0 dp>=l)aL;H fE=2.0*pow(2.5e-4,g(cH(b2()-cd)/j(1e-4,l-cd)));C F=dn),N=dn);A((gA||ec)&&ak(4)){ek 8&&F>=aB[ag[F]]&&F<=a5[ag[F]]et{C G=dn);A(G<aB[ag[G]]||G>a5[ag[G]])F=G;}N=dJ(b9 aB[ag[F]],a5[ag[F]]),1,J)n F==N a0 bW(ag[F],ag[N]);
C cK,dM;S aj;nV(cK,dM,aj);H dj=jC(cK,dM,aj);A(dj<=by||aF.rL()*fE<by-dj){gA=cK;ec=dM;D=aj;by=dj v gA&&!ec&&dU&&fD(ag)){P.ey(ag);T;dC bW(ag[F],ag[N]);}am mO(b8 bv,e1&aF,H jf=cH H hA=cH W aH=h){H cd=b2(),lk=l-cd;A(lk<=0.002||J<=2)T;bT X=P.X,*bN=P.bN;t jx=bu E){
T bN[e6[E][aF.oR(cv[E])]];};t gI=bu E){T bN[dz[E][aF.oR(c1[E])]];};H fF,jW;A(aH){fF=j(cH 0.02*a7/j(1,J));jW=1e-4 cR{H d0=j(hY*0.55,kl*0.7),hm=hn(gX);cM cF;ek 350&&cF bC<180 et cs=dn),E=ab,D;A(cv[E]&&(f&1)){D=jx(E)cu<F)++D;bY c1[E]){
D=gI(E)cu>F)--D cR D=b9 aM,aI)cu==F||D<aM||D>aI a0 hF F,kq;H hl=hn(dV+bK,P.dX+cT,an+bL)-hm;A(hl<-1e-9&&hl>-0.2)cF.z(-hl)n cF bC>=16){C a=o(cF)/2;id(cF fZ,cF fZ+a,cF.fw;d0=cF[a]*0.55;}d0=dJ(d0,8e-5,0.04);fF=d0*jf*0.68;jW=g(fF*0.4,j(1.5e-7,d0*0.035*hA));}
H i0=an>a7?8.0+2.0*f8:1.0+f8,fn=bF mb=0.0;t oJ=bE){S a=f1+dV;fn=a>0?log((H)a):-30.0;mb=a>0?1.0/a bJ;};oJ();t g2=bE gY)->H{A(aH)T-(H)D;H Z=(Y-dV)*mb,gC=(mb>0.0&&eR(Z)<0.04)?(fn+Z*(1.0-Z*(0.5-Z/3.0))):gi>0?log((H)gi)):-30.0);T gC-a6*D hG k-(D>a7?i0*(D-a7)*a6 bJ);
};H kL=g2(gX),fE=fF,gE=log(jW/fF),lJ=0.0;C hT=0,ka=0,m4=0;W jh=aH||lk<=1.0;S aY=an;av cw a8;A(aH)cZ(cw,X);ar H iY[1025];A(iY[1]==0.0)dx(a,1024)iY[a]=log(a/1024.0);t lr=bE hE)->W{H i=g2(dV+bK,P.dX+cT,an+bL)-kL;A(i>=0.0)ai A(i<-12.0*fE q aO Z=aF.hf();C a=(C)(Z>>54);
H a4=(Z&0xFFFFFFFFULL)*2.3283064365386963e-10;T(a?iY[a]+a4*(iY[a+1]-iY[a]):log((a4+1e-12)/1024.0))*fE<i;};t lj=bE y!jh)++m4;A(aH){kL=-(H)an;A(an<aY){aY=an;cZ(cw,X);dC{oJ();kL=g2(gX);}dr};t he=bE eP)nD||(D>N?D>a5[b7]:D<aB[ab]))T;hF N,kq;A(lr(al)&&iH){kz lj(b1;
W fM=!jQ;C eV=350,e5=gu>=j(3,J/25)?600:900,j7=960,nj=j7+(dm>0.65?240:(dm>0.35?80:0));C r0=nj+(fM&&!de?330:0);S cj=dV;C fL=o(iR);t mD=bE){T pf);};t nu=bu E,C&s,C&r){s=aM;r=aI;A(cm){aD(c,c9[E])s=j(s,ce+1);l0 r=g(r,ce-1 b1;aG cz=fM?h0(P,dG(dV),44):aG{};aA(aO B=0;
;++B y!jh)++ka;A(aH&&an<=a7)aL v aH&&(B&63)==0){lJ+=an>a7;++hT n(B&4095)==0){H dk=b2();A(dk>=l)aL;H bs=(dk-cd)/lk v jh&&ka>=16384 y bs<0.08&&m4<ka*0.06&&fF<0.04){fF=g(0.04,fF*1.65);gE=log(jW/fF)cR jh=m;ka=m4=0;}fE=fF*exp(gE*bs)v aH&&hT>0){H cb=lJ/hT;lJ=0.0;
hT=0;A(bs>0.88?(cb>0.0||an>a7):cb>0.3)i0=g(1e6,i0*(bs>0.88?1.6:1.25));bn A(cb<0.08&&an>=bX(0.97))i0=j(0.25,i0*0.85);kL=g2(gX)n fM&&(B&16383)==0)cz=h0(P,dG(dV),44)v aH&&(B&65535)==0&&llabs(dV-cj)>j(5000LL,(f1+cj)/25)){cj=dV;i3(dG(dV)b1 C Q=ak(r0);A(Q<eV)cs=mD(),E=ab,s,r,D;
nu(E,s,r);A(s>=r a0 A nB[E])){A n9[E]){D=jx(E)cu<F)++D cR{D=gI(E)cu>F)--D n D<s||D>r)D=b9 s,r)cR{C i=ak(2)?J:bb j(8,ei/2));D=b9 j(s,F-i),g(r,F+i));}he(F,F,D);bY Q<e5)cs,N,D=-1,e=ak(100),K=o(cz)v aW&&!aH&&e>=48){C aC=b9 2,bb 4<<ak(4))),M=dn-aC+1);he(M,b9 M,M+aC-2),M+aC-1);
ex;bY fM&&K&&e<28){C G=cz[ak(g(K,18))],Z=bj v c1[Z]a0 bd gI(Z);A(M>G+1){F=G+1;N=M-1;bY M<G){C a=K>=2&&!ak(2)?cz[ak(K)]:b9 M,G-1);F=M;N=(a>=M&&a<G)?a:b9 M,G-1);D=G cR ex;bY K>=3&&e<60){ev ak(100)<70?g(K,18):K,Z=cz[ak(x)],a1=cz[ak(x)];A(Z==a1 a0 A(Z>a1)bW(Z,a1);
F=Z+1;N=a1 cR{C Z=ak(100),x=b9 2,j(2,g(J-1,Z<45?5:(Z<78?20:j(2,J/3)))));F=dn-x+1);N=F+x-1;}C E=ab,O=b7 cu<1){A nB[O])){A n9[O]){bd jx(E);D=M>N?M:M+1 cR{bd gI(O);D=M<F?M:M-1;dC D=(K&&!ak(2))?cz[ak(K)]:b9 aM,fY);}he(F,N,D);bY Q<j7)cs=mD(),E=ab,s,r;nu(E,s,r);
A(s>=r a0 C N=(!ak(5)&&F<r)?F+1:(nB[E]))?(n9[E])?jx(E)+1:gI(E)-1):b9 s,r));A(N<s||N>r||N==F a0 A(F>N)bW(dE;A(N>a5[ab]||F<aB[b7]a0 S al;ll(P,eq;A(lr(al)&&P.ld(dE){P.lP(eq;lj();}bY Q<nj)cs=mD();A(F>=J a0 ev bb a5[ab]);
A(x<=F a0 C N=(fM&&dm>0.45&&ak(100)<70&&F>1&&c1[d9])?gI(d9):b9 F+1,ak(2)?g(x,F+j(4,g(60,ei))):x);A(N<=F||N>x||F<aB[b7]a0 S al;nU(P,eq;A(lr(al)&&P.kH(dE){P.oD(eq;lj();dC{C Z=dn-1)v c1[X[Z]]a0 C a1=gI(X[Z])-1;A(a1==Z||!a1||!c1[X[a1]]a0 C bo=gI(X[a1])-1;A(Z<a1 y bo>a1)he(Z+1,a1,bo);
bn A(bo<Z)he(bo+1,Z,a1);bY a1<bo&&bo<Z)he(a1+1,bo,Z);aJ aH y an>aY)P.ey(cw);bY aP&&e3>=bX(0.94))f8=dJ(0.5*f8+0.5*i0,bF 200.0);bn f8*=0.5;am rJ(b8 bv,e1&aF){eF)T;hZ(P,m,f0(l,0.14),m);eF)T;ir(P,m,f0(l,0.14),aF,m);eF)T;mO(P,l,aF,cH cH m);eF){dr T n iM hZ(P,m,l,m);
am r4(b8,e1&aF,C m2 y J<8||m2<=0)T;A(aW&&dm>0.5&&J>=16&&ak(3)!=0){C eb=b9 2,J/3),c0=b9 eb+2,2*J/3),pE=b9 c0+2,J-2);av a9 a8;kr;C a=1;dx(G,eb)l8 aR(G,pE+1,J)l8 aR(G,c0+1,pE)l8 aR(G,eb+1,c0)l8 S cF,dj,aj dB;dg(a9,cF,dj,aj,a2);A(a2&&aj<=bX(1.04)){P.ey(a9);dr T;
}}C lO=0,fL=o(iR);S p1=bX(1.04);ek m2*14&&lO<m2 et{S al v de&&!ak(2)){C gB=b9 1,g(j(1,J/6),30)),F=dn-gB+1),N=F+gB-1,D=b9 aB[P.ab],a5[P.b7])cu>=F&&D<=N a0 hF N,D,el);A(iH){jU(P,el,al);A(an+bL<=p1){kz dr++lO;}dC cs=pf-1);C E=P.ab,r=bb aI);A(cm)l0 A(P.ce-1<r)r=P.ce-1;
A(F>=J||dL[E]||r<=F a0 C N=b9 F+1,r);A(dL[P.b7]a0 A(P.ld(dE){ll(P,eq;A(an+bL<=p1){P.lP(eq;dr++lO;}}}}am i1(bT X){ar char bV[1<<17];char*M=bV;d7{A(G>1)*M++ =' ';C O=bj+1,iy=0;char f[8];bO(O){f[iy++]=(char)('0'+O%10);O/=10;}bO(iy)*M++ =f[--iy];}*M++ ='\n';
fwrite(bV,1,(size_t)(M-bV),stdout);}dI gj{gw X;S jR,D=0 dB=h,fK=h;bk b0=-1;C ci=0;};dI o2{H fH,qR;};dI o1{H fH;bT ro;};H nT hO,C,bM*M){C Q=*(bT)M;T Q==0?-(H)aI*1e6-gd:Q==1?(H)aM*1e6+gd:Q==2?-(H)gd:Q==3?(H)gd:Q==4?-(H)gv[E]:(H)gv[E];}H qa hO bs,C G,bM*M){w t&D=*(w o2*)M;
T(bs<J?aS(bs,E,D.fH)bJ)-D.qR*0.002*gv[E]/J+(aI-G<5?1e-4/j(1,aI-G+1)bJ);}H qY hO bs,C,bM*M){w t&D=*(w o1*)M;T((bs<J&&D.ro[bs]==E)?10.0 bJ)+(bs<J?aS(bs,E,D.fH)bJ)-0.0004*(ao?(H)gv[E]:0.5*(aM+aI))/J;}H qb hO,C,bM*M){T-gv[E]+((e1*)M)->jT()*100.0;am lA(ft,bT F,C ci){
gj K;cZ(K.X bD,F);K.ci=ci;dg(K.X bD,l1,K.a2)v K.a2)T;K.fK=K.dU;A(K.fK){K.b0=e8(l1);kc(K.X bD,l1);}aE.z(cp(K))bR W qQ(w gj&F,w gj&N){T F.fK!=N.fK?F.fK>N.fK:(F.fK?F.b0>N.b0:F.D<N.D);am m0(ft){br(B,1,o(aE)){gj G=cp(aE aV;C V=B;bO(V>0&&qQ(G,aE[V-1])){aE[V]=cp(aE[V-1]);
--V;}aE[V]=cp(G);}am og(ft,bT a9,dR l,C ci,C fi,W qB){S aT dB;dg(a9,hR;A(a2){gZ,ci);T;}av aX a8,bQ[p],dM[p];A(cm){H ac=ao?(qB?a6*3.0:a6)bJ;d(i,2){cZ(aX,a9);d7 bQ[aX[G]]=G;C K=i?-1:1;at aN ef[i?J-1-B:B],Q=i?J+1:0,M=bQ[E];aD(c,(i?cI[E]:c9[E]))Q=i?g(Q,bQ[c]):j(Q,bQ[c]);
A(i?(M>Q):(M<Q)){C N=Q,e=i?j(1,aM):bb aI);H ax eI;S ed=0,co=0 ba a=M+K;i?(a>=e):(a<=e);a+=K){C c=aX[a];ed+=aq[c];co+=ay[c];A(i?(a<=Q):(a>=Q)){C Z=i?aX[a-1]:c,a1=i?c:aX[a+1];S bL=i?(ad*co-au*ed):(au*ed-ad*co);H bg=aS(Z,E,b)+aS(E,a1,b)-aS(Z,a1,b)-ac*bL;A(bg>ax){
ax=bg;N=a;}}}aA(C G=M;G!=N;G+=K){aX[G]=aX[G+K];bQ[aX[G]]=G;}aX[N]=E;bQ[E]=N;}}dg(aX,hR;A(a2 y D>a7&&ao)k1(aX);lA(aE,aX,ci)fV fi>0){fk(dM,dM+J,-1);br(G,1,J)A(!eg[a9[G]][a9[du])dM[a9[G]]=a9[du;o1 hh{b,dM};
A(j6(aX,m,qY,&hh,fi,l))lA(aE,aX,ci b1 bU S mM(ft,w aG&fd,H b,C ci bv,cM*rv fU,cM*rw fU y fv)T-1;aG jv v lZ(fd,b,bF jv,l,-1,-1,rv,rw))T-1;S Y=0;cq+1<J;++B)Y+=bf[jv ae[jv[c2];av a9 a8;kr;at a9[c2=jv[B];A(aW){lW(a9);gZ,ci);A(dm>0.7){gL(a9+1,a9+J+1);lW(a9);gZ,ci+100);
dC og(aE,a9,b,l,ci,40,h);T Y;am px(ft,w cx&hp,dR l,C ci,H fo y fv)T;av a9 a8;kr;bd 1;g0 Y:hp){aG K;C k=M>1?a9[M-1]:-1;A(o(Y)<=1||!lZ(Y,b,fo,K,l,k,-1))K=Y;aD(E,K)a9[M++]=E n M==J+1)og(aE,a9,b,l,ci,(!gH||!cm)?32:0,m);am oQ(ft,dR l,w cM&c5,w cM&d2){W oq=(o(c5)>=J&&o(d2)>=J);
ar W cb[p];C mp=0;at{cb[B]=((ay[B]*kb+aq[B]*ix)*a6<0.02);mp+=cb[B];}cM nd=c5,ne=d2;t k2=bE cx gn,H ac,C ci,H fo,W qv=h y!oq||gn bC<2||fv)T;av i7[p];S cD[32],bp[32],bm[32],co[32];H h2[32],hr[32],eA[32],h6[32]ba c6=0;c6<4 dD c6){C bz=o(gn);A(bz<2||bz>32)aL;
d(D,bz){cD[D]=bp[D]=0;aD(E,gn[D]){i7[E]=D;cD[D]+=ad;bp[D]+=au;}}bm[0]=co[bz-1]=0;br(D,1,bz)bm[D]=bm[D-1]+cD[D-1];eZ(D,bz-2,0)co[D]=co[D+1]+bp[D+1];W k9=(c6==0&&mp>0&&mp<J/2);cx p8(bz);C c7=0;bI{d(D,bz)h2[D]=hr[D]=eA[D]=h6[D]eI;gb A(O!=E&&(!k9||!cb[O])){C D=i7[O];
H hD=aS(O,E,b)+nd[O],kk=aS(E,O,b)+ne[O];A(hD>h2[D]){hr[D]=h2[D];h2[D]=hD;bY hD>hr[D])hr[D]=hD;A(kk>eA[D]){h6[D]=eA[D];eA[D]=kk;bY kk>h6[D])h6[D]=kk;}C aY=i7[E];H ax eI;d(D,bz)A(h2[D]>-1e29){S rs=cD[D]-(i7[E]==D?ad:0),X=bp[D]-(i7[E]==D?au:0);
H qq=(qv&&hr[D]>-1e29)?(0.5*(h2[D]+hr[D]+eA[D]+h6[D])):(h2[D]+eA[D]);H bg=qq-ac*a6*(au*(bm[D]+(rs>>1))+ad*(co[D]+(X>>1)));A(bg>ax){ax=bg;aY=D;}}c7+=(aY!=i7[E]);p8[aY]fS}gn aU aA(t&Y:p8)A(!Y cG)gn.z(cp(Y))v c7)aL n gn bC>=2)hP gn,b,l,ci,fo);};cx a3;cq<J;){
C V=B+1;bO(V<J&&aq[bh ae*ay[bh c3==aq[bh c3*ay[bh ae)++V;a3 .b4(bh+B,bh+V);B=V n a3 bC>=2&&a3 bC<=32){hP a3,b,l,31,0.0);A(a3 bC<=16 y oq c4 C K=J+1;cM Q(K*K,0.0),hj,hk;aG e;at{Q[B*K+B]=1e18;d(V,J)A(B!=V)Q[V*K+B]=-aS(B,V,b);}Q[J*K+J]=1e18;A(jH(K,K,Q,e,l,&hj,&hk))at{
nd[iF c5[B]+hk aV;ne[iF d2[B]+hj aV;}}k2(a3,cH 30,bF h);k2(a3,cH 130,bF m b1 aA(C az:{2,3,4,6,8,12,16})A(az*3<=J c4 cx cC;d(B,az)cC.b4(bh+B*J/az,bh+(B+1)*J/az);hP cC,b,l,32+az,0.25);A(az<=3 bH)hP cC,b,l,160+az,1.8);A((az==2&&iu<bX(0.75))||(az>=3&&az<=8)){
k2(cC,cH 140+az,0.35,h);A(az<=6)k2(cC,2.2,150+az,0.6,h)n az==8)aA(C a4=0;a4<3 dD a4){H dc=(a4==0?0.005:(a4==1?0.02:0.06))*a7;cx gW;cq<J;){aG Y;S nZ=0,op=0,in=0;bO(B<J)aN bh[B];S gU=ad*op-au*nZ v Y cG&&in+gU>dc)aL;in+=gU;nZ+=ad;op+=au;Y fS++B;}
gW.z(cp(Y))n gW bC>=2&&gW bC<=40)hP gW,b,l,170+a4,0.4 b1 am rA(ft,H&b bv){aG fd(J);iota(cy(fd),0);cM c5,d2,ji,jj;S gz=mM(aE,fd,b,20,l,&c5,&d2);A(gz>=0&&b*(f1+gz)<0.94 c4 H s=b,r=g(b*25.0,dG(gz));bk cA=aP?cY:-1.0L;cq<(aW?7:4)&&r>s*(aW?1.015:1.05)bH;++B){H Q=iC;
S Y=mM(aE,fd,Q,29,l,&ji,&jj);A(Y<0)aL;(Q*gi)<1.0?s:r)=Q eM&&cY>cA){cA=cY;c5=ji;d2=jj;}}b=iC;A(aW bH&&mM(aE,fd,b,29,l,&ji,&jj)>=0){c5=cp(ji);d2=cp(jj);aJ aW&&ao&&J>=20)oQ(aE,b,l,c5,d2)v aW c4 t iT=bE w cx&hp,C jf y hp bC<2||fv)T;bd 1,bP=0;g0 Y:hp){C K=o(Y),r=M+K-1;
bP=j(bP,K);aD(E,Y)A(aM>r||aI<M)T;M=r+1 n M!=J+1||bP<4)T;hP hp,b,l,jf,ao?0.25 bJ);A(ao&&bP>=24 c4 cx a3;W b6=h;g0 Y:hp){C K=o(Y);W mY=(K>=24);A(mY&&cm){af i{};aD(E,Y)i.g3(cU[E]cP;aD(E,Y)A(i fR){mY=h;aL;aJ!mY){a3 .z(Y);ex;}b6=m;t F=Y;eE(F bD,F bD+K,iQ);a3 .b4(F fZ,F fZ+K/2);
a3 .b4(F fZ+K/2,F.fw n b6)hP a3,b,l,jf+2,0.35 b1;C os=0 v gH){av fI a8,fJ a8;dh(fI eL(C)fT;dh(fJ eL(C)fT;at{++fI[aB ae;++fJ[a5 ae;}d7{fI[G]+=fI[cQ;fJ[G]+=fJ[cQ;}cx jF;C ec=0;d7 A(fI[G]==G&&fJ[G]==G){aG N;at A(aB[B]>ec&&a5[B]<=G)N.z(B);jF.z(cp(N));ec=G n jF bC>=2&&jF bC<=40){
os=o(jF);iT(jF,50);aJ cm c4 C Q=*max_element(g8,g8+J);A(Q>=1&&Q<=30&&Q+1!=os){cx fn(Q+1);at fn[g8 ae.z(B);iT(fn,56);aJ ao&&J>=20&&iz<=J&&gH&&!cn bH)oQ(aE,b,f0(l,0.22),c5,d2 b1 W hz(bT h8,bT hw,H b);bU bM rB(ft,H b,W c6,e1&aF){av a9 a8,eT a8;
H l=dS*0.56,ea<=64?g(0.95,dH*0.25):g(1.32,dH*0.34));W qW=(!aW&&(c6||(ao&&ea<=64)))||(aW&&c6&&ao);A(qW c4 H cw=aP?eo:b,me=0.02;S jR,D=0;W kh=h;C qM=j(512,96000000/j(1,J*36));t hV=bE H gS,H ac,C qL,W h1,C qt,H rh,C qr,W fg,C*pD fU y fv q W E=h;
H nx=0.0 v lH(gS,2.0e-6,ac,g(qL,qM),h1,a9,aT,l,&E,rh,qr,fg,&nx)q me=j(0.008,nx)cu>a7&&ao){k1(a9)dB;dg(a9,hR;}gZ,qt);kh=E;A(pD)cZ(pD,a9);ai};A(ea<=64){C gp=dJ(450000/j(1,J*j(8,ea)),220,900);H mj=(c6&&ao)?0.5 bJ,mn=ao?a6 bJ;C j4=c6?2:0;t kB=bE H F){T c6?F bJ;
};W f9=hV(kB(cw),mn,gp,m,70,mj,c6?1:0,h,eT);H gt=me eM)cw=eo;C ff=gp v kh c4 ff=dJ((C)(gp*((hJ)*0.45/gt)),gp+120,ea<=40?18000:4000);f9=hV(kB(cw),mn,ff,m,71,mj,j4,h,eT)||f9 eM)cw=eo n f9&&kh&&dU c4 H kC=dG(Y);W qC=(a7==eX);cq<(c6?3:1)bH;
++B y!hV(kB(kC),a6,j(3000,ff),qC,73+B,bF 0,h)||!kh||D>a7)aL v c6){i2=m;bZ H cV=dG(Y);A(eR(cV-kC)<=kC*1e-7){i2=m;bZ kC=cV;aJ!i2 c4 C lb=dJ((C)(gp*((hJ)*0.85/gt)),220,g(ff,2400));A(hV(kB(cw),mn,lb,m,72,mj,j4,m)&&f9)hz(eT,a9,cw);
A(ao&&c6 c4 gh a6*3.0,g(1100,gp*2),m,76,cH 2,h)eM&&e3>=bX(0.96)bH)gh a6*10.0,g(900,gp*2),m,77,cH 2,h);}dC{H qc=l;l=f0(l,0.52);W p2=!aW&&hV(b,bF 1400,m,78,bF-1,h);l=qc;C go=aW?180:(cn?320:(ea<=120?640:380));H rD=mU>bX(0.95)?5.0:(mU>bX(0.85)?2.0:1.0);
H jm=ao?(cn?a6*rD:a6)bJ,rg=ao?(cn?0.0:0.75)bJ;bk cc=aP?cY:-1.0L;W f9=gh jm,go,m,70,rg,cn?0:1,h,eT);H gt=me;S p0=D;W rZ=f9&&cc>0.0L&&(aW?(D>a7||e8(aT)<cc*0.992L):((!cn||p2)&&dU&&e8(aT)<cc*0.975L))eM)cw=eo v rZ c4 H e=hJ;
C nS=(C)(go*(e*0.45/gt)),ic=(C)(go*(e*0.80/gt)),ff=go,j4=cn?0:2;H p7=cn?((!f9||p0>a7)?jm*1.8:j(a6,jm*(p0<bX(0.995)?0.65:0.80))):jm;H p6=ao?(cn?0.0:1.0)bJ;A(nS>=go+60||(cn&&ic>=220)){ff=dJ(nS,g(ic,cn?220:go+60),g(ic,cn?1400:2200));f9=gh p7,ff,m,71,p6,j4,h,eT)||f9 eM)cw=eo;
}H gJ=hJ;A(gJ>=gt*0.40){C lb=dJ((C)(go*(gJ*0.85/gt)),180,g(ff,cn?1100:1600));A(gh p7,lb,m,72,p6,j4,m)&&f9)hz(eT,a9,cw)n ao&&!cn&&aP&&e3>=bX(0.96)bH)gh a6*3.5,g(1000,ff),m,76,cH 2,h);A(de&&aP&&ao&&!p2){l=dS*0.64,1.05)dB=gh 2*a6,800,m,79,cH 2,m,eT);
A(gh 2*a6,720,m,79,cH 2,h)&&a2)hz(eT,a9,cw b1 aJ aE cG){gj K;K.X[0]=K.X[J+1]=J;at K.X[c2=ef[B];dg(K.X bD,l1,K.a2);aE.z(cp(K));}m0(aE)v aP){oT(m,dS*0.52,0.15));le();A(cm)np(dS*0.56,0.12));H fq=dS*0.62,0.22)ba a=0;a<3 dp<fq;++a){C Q=a==0?4:(a==1?2:5);
A(j6(a9,a<2,nT,&Q,128,fq))gZ,80+a);}m0(aE)ba e=0;!aP dp<dH*0.90;++e){C hs=g(e,o(aE)-1);l5 aE[hs].X bD)v aE[hs].a2)oL(P,dS*0.94,0.6),aF);bn{rJ(P,dS*0.90,0.45),aF);eF&&fD(P.X))aL;A(e>=2&&!aP)oL(P,dS*0.94,0.6),aF)n e>=6&&!aP dp<dH*0.88&&j6(a9,m,qb,&aF,32,dS*0.90,0.08))){
gZ,85+e);m0(aE)fV aP&&ao&&e3>=bX(0.988)){H ax=bF hm=hn(fb,lV,0);g0 aa:aE)A(!aa.fK&&aa.a2&&aa.D>e3){H nq=(aa.D-e3)*a6,hl=hn(aa.Y,aa.k,0)-hm;A(nq>1e-4&&hl>0.0)ax=j(ax,hl/nq);}f8=dJ(ax-cH bF 40.0);A(e3>=bX(0.995))f8=j(f8,3.0);}bi hz(bT h8,bT hw,H b){av g7 a8,lL[p][2],fC[p][2],a9 a8;
ar S cC[p][2],di[p][2],aY[p][2];ar int8_t pF[p][2],bA[p];C Q=0,i=0;g7[0]=0;aO pR=0,pS=0,hc=0,on=0;d7{pR^=km[h8[G]];pS^=km[hw[G]];hc+=n4[h8[G]];on+=n4[hw[G]];A(pR==pS&&hc==on)g7[++Q]=G n Q<2 q S pO=i5;d(B,Q){C s=g7[B]+1,r=g7[c2;jM A(h8[G]!=hw[G]){++i;bZ d(D,2){
bT a=D?hw:h8;S Z=pO,aa=0,jR;jM aN a[G];aa+=au*Z+i6[E]*ad;Z+=ad;A(G<r){Y+=bf[E][a[du];k+=bw[E][a[du];}}cC[eH=Y;di[eH=k;aY[eH=aa;lL[eH=a[s];fC[eH=a[r];}jM pO+=aq[h8[G]]n i<2 q kr;W fa=h;bk cA=aP?cY:-1.0L;t mH=bE H ac,S&c8,W&eB)->W{t iw=bu B,C D){T b*cC[eH hG di[eH-ac*aY[eH;
};H as[2]={iw(0,0),iw(0,1)};br(B,1,Q){H b5[2];d(D,2){H iW=as[0]+aS(fC[B-1][0],lL[eH,b),iX=as[1]+aS(fC[B-1][1],lL[eH,b);pF[eH=iX>iW;b5[D]=j(iW,iX)+iw(B,D);}as[0]=b5[0];as[1]=b5[1];}C D=as[1]>as[0],e0=0;eZ(B,Q-1,0){bA[B]=(int8_t)D;e0|=1<<D;A(B)D=pF[eH n e0!=3){
c8=0;eB=h;eG}d(B,Q)hu(a9+g7[B]+1,(bA[B]?hw:h8)+g7[B]+1,g1(C)*(g7[c2-g7 aV);S Y,k dB;dg(a9,Y,k,c8,a2);eB=a2&&c8<=a7;A(eB){kc(a9,Y,k,c8);bk M=e8(Y,k,c8);A(M>cA){cA=M;bl;}}T a2;};S c8=0;W eB=h;A(mH(a6,c8,eB)&&!eB&&c8>a7){H s=a6,r=a6*2.5 ba K=0;K<10&&!eB;++K){
mH(r,c8,eB)v eB){s=r;r*=3.0;aJ eB)d(K,6){H h4=iC;mH(h4,c8,eB);(eB?r:s)=h4;}}T fa;am rI(C ju bv){gw of=l9,d4,s,r,oc;C ob=ju<2?13:22;W io=ju&1;d7 aN of[G];oc[E]=io?J+1-G:G;s[E]=aM;r[E]=aI;aM=j(aM,G-ob);aI=g(aI,G+ob);}S aT;H gS=eo;
H ac=io&&e3>bX(0.99)?g(kO(),5*a6):a6 dB=lH(gS,2e-6,ac,ju<2?480:300,h,d4 bD,aT,l,nullptr,bF 0,io,nullptr,oc bD,hY*(ju<2?0.12:0.23));bI{aM=s[E];aI=r[E]n a2)hz(d4 bD,of bD,gS);am rC(ft,H b,W c6,e1&aF y c6)i3(aP?eo:b);C d0=(!aE cG&&aE[0].fK)?aE[0].ci:0;bt<gw>gO eM)gO.z(l9);
g0 aa:aE y!aa.fK&&aP)ex dB=m;g0 K:gO){C i=0;d7 i+=(K[G]!=aa.bj);A(i<j(4,J/10)){a2=h;aL;aJ a2){gO.z(aa.X);A(gO bC>=4)aL;aJ gO cG)gO.z(aE[0].X);bt<pair<bk,gw>>bq;t k3=bE w b8 y an>a7)T;H F=dG(dV);g0 k:bq)hz(P.X,k.dZ bD,F);bk b0=e8(gX);C h4=j(6,J/15),fI=-1,bx=J+1,fO=-1;
d(B,o(bq)){C i=0;d7 i+=(bq[dT[G]!=cr);A(i<bx){bx=i;fI=B n fO<0||bq[B].ca<bq[fO].ca)fO=B;}t e0=bE){gw Z;cZ(Z bD,P.X);T make_pair(b0,Z);};A(bx<h4 y fI>=0&&b0>bq[fI].ca+1e-12L)bq[fI]=e0();bY o(bq)<6)bq.z(e0());bn A(fO>=0&&b0>bq[fO].ca+1e-12L)bq[fO]=e0();};H l=dS*0.54,0.24);
cq<o(gO)bH;++B){H K=f0(l,B?0.045:0.12);l5 gO[B]bD);eF){hZ(P,h,b2()+(K-b2())*0.55,h);ir(P,h,K,aF,h);k3(P);aJ aP&&c6)i3(eo);W lQ=((d0>=20&&d0<60)||(d0>=120&&d0<180))&&aW&&!ao&&dm<=0.70;W mQ=(eX>=bX(0.997))||(gu>J/2)eM&&((!lQ&&!de&&!mQ)||dm>0.65)dp<dH*0.72){
W aC=(dm>0.65);H E=aC?g(1.57,(dH-b2())*0.75):g(2.38,(dH-b2())*0.81);A(E>0.04){l5 dF);mO(P,b2()+E,aF,aC?0.65:0.55,aC?0.15:0.30);A(an>a7&&an<=bX(1.04)){k1(P.X);P.mI();}eF dp<dH-0.05){hZ(P,h,dS-0.04,0.08),h);
k3(P)n c6)i3(eo b1 H oG=(lQ||mQ)?0.06:(de?0.16:0.22),ch=(lQ||mQ)?0.12:(de?0.28:0.45);l=dH-0.01;iO ag;hQ aP?dF:aE[0].X bD);S fn=fb;bk kZ=cY;C a3=0,eC=0;H mx[]={0.30,0.70,1.35};C iy[]={0,3,7};bO(iM{++eC;A(c6&&aP&&J>=40 dp+0.14<l y!aW&&ea>25&&eC%4==2&&eC<16)rI(eC/4,f0(l,0.26));
A(ei>=50&&eC%5==1&&eC<18&&(aW||eC>1)){hQ dF);qn{ag,eo,f0(l,0.065)}.rM(b1 H gC=hJ;A(gC<0.012)aL;H K=g(0.24,gC),it=b2()+K;A(a3>=2&&eC%3==2&&bq bC>=2){aG Y;d(B,o(bq))A(!aP||bq[B].ca>=cY*0.985L)Y.z(B);A(Y bC>=2)hQ bq[Y[ak(o(Y))]].dZ bD);bn A(aP)hQ dF);bY aP)hQ dF);
C G=(eC-1)%3,bQ=iy[G]+(a3>=3?g(10,a3):0);A(bQ>0&&eC>1)r4(ag,aF,g(bQ,j(4,g(20,J/8))));H gy=(a3>=3&&eC%3==0)?j(ch,0.42):ch;bk fq=cY;A(gy>0.04)mO(ag,b2()+K*gy,aF,mx[G],0.25);W oI=aP&&cY>fq+1e-12L;fq=cY;A(ag.dv>a7&&ag.dv<=bX(1.04)){k1(ag.X);ag.mI()n ag.dv<=a7 dp<it){
hZ(ag,h,b2()+(it-b2())*0.50,a3>=2||eC==1);ir(ag,h,it,aF,m);k3(ag);bY aP dp<it){hQ dF);ir(ag,h,it,aF,m);k3(ag);}W hD=aP&&cY>fq+1e-12L;A(oI||(gy>=0.12&&hD&&bQ>0))ch=g(0.65,ch*1.25+0.06);bn A(gy>0.04)ch=j(oG,ch*0.78);A(hD&&!oI&&!bQ)ch=j(oG,ch*0.88)eM&&cY>kZ+1e-12L){
kZ=cY;a3=0;A(c6&&llabs(fb-fn)>j(2000LL,(f1+fn)/50)){fn=fb;i3(eo);dC{++a3 eM c4 hQ dF);hZ(ag,h,f0(l,0.05),a3%2==0);ir(ag,h,f0(l,0.06),aF,m);A(cY>kZ+1e-12L){kZ=cY;a3=0;aJ a3>=8)a3=0;}}av a9 a8;A(aW&&aP){cZ(a9,dF);lW(a9);fD(a9)n aP){S aT dB v dg(dF,hR){aP=h;
g0 aa:aE)A(fD(aa.X bD))bZ}}}C main(){using namespace rS;o4=ln::now();ar qm eQ;J=(C)er;A(J<=0)T 0;i5=er;a7=er;hS=(J+63)>>6;a6=1.0/a7;at{o6[B]=eQ.ml();aq[B]=er;ay[B]=er;i6[B]=er;f1+=o6[B];lm+=ay[B]*i5+i6[B]*aq[B];kb+=aq[B];ix+=ay[B];}lq=f1+100000LL*(J-1);at d(V,J)bf[em=eQ.ml();
at d(V,J)bw[em=(f5)eQ.ml();iz=(C)er;m9 .gK(iz);d(B,iz)aN(C)er-1,O=(C)er-1;m9[B]={E,O};cI[jL;c9[O]fS}at{m7[B]=aB[B]=(C)er;m8[B]=a5[B]=(C)er n J==1){C M[3]={1,0,1};i1(M);T 0 n J==2){C eb[4]={2,0,1,2},c0[4]={2,1,0,2};fD(eb);fD(c0);i1(aP?dF:eb);T 0;}
e1 aF(0x2291A20261217ULL^(aO)(J*1000003+iz)^(aO)a7);at{km[B]=aF.hf();n4[B]=aF.hf();}iota(bh,bh+J,0);eE(bh,bh+J,iQ);S mK=0;{S hh=i5,od=i5;iu=0;at aN bh[B],O=bh[J-1-B];gd=B;iu+=au*hh+i6[E]*ad;hh+=ad;mK+=ge*od+i6[O]*fz;od+=fz;}}ao=((mK-iu)*a6>0.002)||(mK>a7);
oT(h,g(dH*0.08,0.25));le();S pH=0;at pH+=a5[B]-aB[B]+1;ei=(C)(pH/J);ma=(ei<=j(12,J/5));ea=0;d7{C D=0;at A(aB[B]<=G&&a5[B]>=G)++D;ea=j(ea,D);}gH=m;cq<J&&gH;++B)A(m7[B]>1||m8[B]<J)gH=h;aW=!cm&&gH;H ow=1.0/j(cH(H)(f1+50000LL*(J-1)));{H ol=0,om=0,oo=0,f7=1e30,bP eI;
C dd=0,jc=J>200?2:1;cq<J;B+=jc)aA(C V=B+1;V<J;V+=jc){H F=aS(B,V,ow),N=aS(V,B,ow);ol+=F+N;om+=F*F+N*N;oo+=eR(F-N);f7=g({f7,F,N});bP=j({bP,F,N});dd+=2 n dd){H Q=ol/dd,k8=sqrt(j(bF om/dd-Q*Q));kl=k8>1e-12?k8:(bP-f7);dm=k8>1e-12?dJ(1.0-(oo/(dd/2))/(1.5*k8),bF 1.0)bJ;
}}W fj=(kl>1e-12)v fj){cq<J&&!fj;++B)d(V,J)A(B!=V&&(bf[em||bw[em)){fj=m;aL;aJ J<=18||ea<=14){rT(q8,g(dH*0.50,1.5))eM&&i2){i1(dF);T 0;aJ cm)np(dS*0.20,0.35));bn at gv[B]=hW[B];bt<gj>aE;C a9 a8;H l=dS*0.22,0.30);hu(gk,cm?ef bD:bh,g1(C)*J);S aY=1LL<<62;
d(B,6)A((B<4||cm)&&(B<2||iM&&j6(a9,!(B&1),nT,&B,B<2?0:64,l)){gZ,B+1)v aE cG&&aE.back().D<aY){aY=aE.back().D;hu(gk,a9+1,g1(C)*J);aJ!aW&&ao)nh();A(fj)qP();S gG=0;at{kX Q=0;d(V,J)A(!eg[em)Q=j(Q,bf[em);gG+=Q;}H b=dG(gG);A(fj){i3(b);H qS[]={bF 0.25,cH 4.0,16.0}
;cq<(ao?5:2)dp<dH*0.22;++B){o2 D{b,qS[B]};A(j6(a9,m,qa,&D,32,dH*0.25))gZ,10+B);aJ!fj&&aP&&e3<=eX){i1(dF);T 0;}l=dS*0.30,0.50);A(fj bH)rA(aE,b,l);rB(aE,b,fj,aF)eM&&i2){i1(dF);T 0;}rC(aE,b,fj,aF);i1(aP?dF:aE[0].X bD);T 0;}
