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
#define g false
#define W bool
#define n true
#define h min
#define aA for
#define i max
#define v const
#define t auto
#define bm else
#define bM void
#define z push_back
#define ar static
#define aK break
#define ey continue
#define dV inline
#define pp data
#define nN clear
#define iP long
#define br vector
#define dY second
#define b3 emplace_back
#define ps size
#define bO while
#define bW swap
#define g0 sizeof
#define nO begin
#define pr empty
#define cY first
#define f3 reserve
#define pt move
#define d0 clamp
#define dg memset
#define dJ struct
#define eQ fabs
#define eC sort
#define f5 int16_t
#define fj fill
#define gO __builtin_popcountll
#define gH resize
#define gI reverse
#define hw memcpy
#define ig nth_element
#define iX uint8_t
#define jY __builtin_ctz
#define jZ __builtin_ctzll
#define kN constexpr
#define d(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define aD(i,v) for(int i:v)
#define eP(i,n) for(int i=1;i<=(n);++i)
#define bq(i,a,b) for(int i=(a);i<(b);++i)
#define cx(v) v.begin(),v.end()
#define eY(i,a,b) for(int i=(a);i>=(b);--i)
#define aj bK,cS,bL
#define bH &&b1()<l
#define dn &&b1()
#define em Z,a1,bn
#define cO C F,C N
#define aT Y,j,E
#define ak }bU bM
#define q )T g;
#define at d(B,J)
#define eE T g;
#define en a=dG(P.ex);
#define ad ao[D]
#define co aA(C B=0;B
#define ap P.du
#define au ax[D]
#define a6 [p+2]
#define bI d(D,J)
#define bj X[G]
#define iD P.X[G
#define bD .pp()
#define aG a5[D]
#define aU .nN();
#define b8 aN.pq(
#define fO ;Z;Z&=Z-1)
#define aM aB[D]
#define bi }bU W
#define cn std::pt
#define el aA(C e=0;e<
#define ft d(c,hT)aA(aQ
#define aL {C D=
#define bG aN.gh
#define gV P.ex,P.dW,ap
#define kn v C*X=P.X,*bN=P.bN;W fY=g
#define ab X[F]
#define bX }bm A(
#define d7 eP(G,J)
#define eD A(ap<=a8
#define hD S bK,S cS,S bL
#define ah [p+1]
#define d8 ;}dV bM
#define bR ;}dV
#define d9 X[F-1]
#define gW S Y,S j,S E
#define fN aR(G,F,N)
#define bS .c[c]
#define bs [&](C
#define ko E,em);S aj;jU(P,em,aj)
#define m ;}A(
#define aI }}A(
#define kp H l,dz&aN,W dH){W fY=g
#define dO X[N+1]
#define fs br<gi>&aE
#define bC .ps()
#define ej {C M=bN
#define b6 X[N]
#define b7 iQ&P
#define km bV,b2))T n;A(b2
#define dm b8 1,J
#define n5 S aT;W a2;df(aX,aT,a2);A(!a2
#define ek F,N,aj)
#define as ar C
#define er eO.pu()
#define cb bN[c]
#define nC D]bS;Q;Q&=Q-1){C O=gk(c,Q)
#define kv aA(C F=1;F<J bH;++F)
#define nD (fM&&bG(100)<72&&(cu[D]||c0
#define fR *(J+2))
#define dS B].dY
#define nE aR(D,0,J)aR(O,0,J)
#define kw ad*ax[O]-ao[O]*au
#define ae [B]]
#define nF {A(E<1||E>J||(E>=F&&E<=N)
#define bk iP H
#define al T n;
#define dr .dw(D);
#define ds d(B,G)
#define cp fY=n
#define iF aD(O,e0[D])
#define dT E<=a8
#define gX lB(aE,a9
#define gY ,Y,j);f0
#define hE C em;q1(F,
#define cq P.bj
#define fx cI.nO()
#define fS =nullptr
#define nG S&Y,S&j,S&G){v C*X=K.X
#define cQ ,hT)
#define dq pw(P);
#define dP N-F+1
#define ep dG(fZ)
#define dQ H a,H
#define kq a9[0]=a9[J+1]=J
#define dR f1(dI
#define nA aD(O,(cd?cH[D]:c8[D]))
#define cF .pr()
#define c1 B+1]
#define bJ :0.0
#define fQ .z(D);
#define nB ((!bG(2)&&cu[D])||!c0
#define kr S&ch,S&jX,S&c7
#define ks ;A(nP(P,aj,a)&&
#define iE sqrt(s*r)
#define bZ ;aA(C
#define cP G-1]
#define fv |=1ULL<<
#define eq F][N]
#define eF =-1e30
#define kt aD(c,cH[X[G]])
#define ku q6(P,F,N,fa,a
#define aV [B])
#define dA b[1]
#define eG B][E]
#define fw b1()>=l
#define n6 X[E+1],X[E],X[E+1]
#define fu end())
#define n7 =-c;g3=i(g3,eQ(c))
#define bE [&](
#define bY aK;}
#define dp .pv();
#define fP .dv(D)
#define eo ;using
#define n8 dg(fa+F,0,g0(char)*
#define n9 ;bO(E>='0'&&E<='9'){
#define es B][V]
#define eI iR[G]
#define cr K.bl
#define dB ;W a2
#define et D][O]
#define iJ P.py(em)
#define x ;A(!
#define c2 [V]]
#define eJ ,0,g0
#define nH cT[D].f4(cD[O]cQ)
#define dC }}bm
#define jP X+F,X+N+1
#define dD bH;++
#define dE F,N)
#define eK ;A(aO
#define jQ aR(B,0,J)
#define l0 K.Y,K.j,K.E
#define l1 .g2(cD[D]cQ;
#define b9 0.0,
#define cs ;A(E
#define eL b[0]
#define l2 cD[D].dv(O)
#define nI aN.jW()*i(1e-4,ha*
#define eM K.cR
#define dU P.ex
#define ct {C F
#define ge E=hU()
#define kx aA(C V=0;V<h(
#define ky P.lC(em,aj);
#define iG B]=0.5*(
#define iH .dv(c)&&
#define cc ;}bm
#define fy ao[O]
#define pV (cU>s&&cU<r)?cU:((s>0.0&&r<1e8)
#define jM ].f4(dN cQ
#define jN D].z(O)
#define y ){A(
#define bT v C*
#define bc C M=
#define fz aA(v t&
#define jO aR(G,s,r)
#define kz aD(c,cH[D])
#define hG ,W aH,H
#define eH b[2]
#define iI d(B,aJ)
#define pW (eM[E]-eM[N]);f0(d9,dO,d9,ab gY
#define pX ;H an;S de;C c9;A(q7(M,an,de,c9)
#define pY i(0LL,a7(D,w)-aw[D])+i(0LL,a7
#define pZ eL>dA){bW(eL,dA);bW(av[0],av[1
#define gf eS*0.5
#define pa aD(O,(cd?cH[bA]:c8[bA]))--bK[O
#define hH -2.0e-6*
#define ba h(J,
#define bb P.X[
#define cG 1.0,
#define dt G+1]
#define gZ d(O,J)
#define ga f3(J)
#define gb hX[D]
#define gc ax[O]
#define hF aT,a2)
#define gd hW(cv,
#define iM d(c,hT)
#define jT Y=0,j=0
#define nK bS fO jV(gk(c,Z))
#define pi C hY=-1,ja=-1,jb=-1;S cB=0,dh
#define nL ;A(O>an){an=O;
#define eN cO,C E
#define dF lA bD
#define pj *expl(-(bk)E/(bk)a8)*expl(-2.0e-6L*(bk
#define iN }T fY;bi
#define pk e bD+e bC,iS);aD(D,e)gr[D]=cK++
#define l8 ;at aL gj[B];
#define l9 a9[b++]=cq;
#define bt ,H l
#define ev [F-1]
#define iO b1()<l)
#define ew C w=
#define gg (f2+Y
#define pl aU bI ct=k?c:D,N=k?D:c x eg[eq
#define pm aR(G,N+1,E)A(G-iU<aB[bj]q fN
#define pn nE A(a2(D,O)){H c=hZ(D,O,g3)
#define nM aS(cq,iD+1],a)
#define po aA(C j=K.bd;j>=0;j=di[j].aP)
#define c3 bH){
#define fV .nO()
#define fW aB[O]
#define fX M+1)
#define hL l-b1()
#define a0 )ey;
#define b0 );}}
#define pc ,km&&ac>a3*1.15&&ap<bh(0.995)&&
#define pd {dy[cA[dS]=P;q8[E++]=cA[dS;
#define jR q4,q3,q2
#define pe &&!aC;++E)aC=hV(F+1,M-1,E)
#define iK 1;bA=n
#define iL (v iQ&K
#define nJ aD(O,cH[D])A(
#define l6 aR(M,K,j)
#define eu ;++e)
#define fT a5[O]
#define hM [p];ar
#define hN g1[e].
#define jS aH&&q5()
#define pf ej[dx[Z]ae;W aC=g;A(M>F+1)
#define pg (i5>0&&fL>0)?iT[bG(fL)]:dm
#define ph ;A(b>=M&&b<F)aC=hV(M,b,F)
#define hO ax[F]
#define hP cJ[B].
#define hQ (C D,C
#define hR q0(aE,
#define hS ag.ez(
#define fU ;}aI
#define l7 A(hV(s,r,
#define l3 iQ P;P.ez(
#define hI px[G]
#define pb ,X,aT,l))aK;A(dT){fE(X);
#define hJ bG(2)
#define l4 )){cp;en}
#define l5 ,aN,dH))cp
#define hK pz[E]
namespace rP{using namespace std eo S=iP iP eo aQ=unsigned iP iP eo r0=uint32_t eo kX=int32_t eo lo=chrono::steady_clock eo aF=br<C>eo cL=br<H>eo cV=br<pair<C,C>>eo eh=br<pair<H,C>>eo cw=br<br<C>>;kN C p=500,qr=8,lp=64 eo gs=array<C,p+2>;template<class fb>dV C o(v fb&O){
T(C)O bC d8 ee(eh&O,C G,W K=g){C aP=o(O);A(G<aP)ig(O fV,O fV+G,O.fu;A(K)eC(O fV,O fV+h(G,aP));}lo::time_point o3;kN H dI=(H)TIME_LIMIT_SEC;dV H b1(){T chrono::duration<H>(lo::now()-o3).count()bR H f1(H E,H k){T h(E,b1()+k);}dJ qo{ar kN size_t o6=1<<20;char N[o6];
size_t B=0,aP=0;dV char hU(y B>=aP){aP=fread(N,1,o6,stdin);B=0 x aP)T 0;}T N[B++]bR S pu(){char ge;bO(E&&E<=' ')ge;S O=0 n9 O=O*10+(E-'0');ge;}T O bR kX mn(){char ge;bO(E&&E<=' ')ge;kX O=0,a7=0;C k=0 n9 O=O*10+(E-'0');ge m E=='.'){ge n9 A(k<3){a7=a7*10+(E-'0');
++k;}ge;}}bO(k<3){a7*=10;++k;}T O*1000+a7;}};dJ dz{aQ K[4];explicit dz(aQ rN=0x9e3779b97f4a7c15ULL){t f9=[](aQ&Z){aQ bn=(Z+=0x9e3779b97f4a7c15ULL);bn=(bn^(bn>>30))*0xbf58476d1ce4e5b9ULL;bn=(bn^(bn>>27))*0x94d049bb133111ebULL;T bn^(bn>>31);};d(B,4)K[B]=f9(rN);
}ar dV aQ ol(aQ Z,C G){T(Z<<G)|(Z>>(64-G))bR aQ kc(){v aQ f=ol(K[1]*5,7)*9,e=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=e;K[3]=ol(K[3],45);T f bR C gh(C aP){T(C)(((r0)kc()*(aQ)aP)>>32)bR C pq(C s,C r){T s+gh(r-s+1)bR H jW(){
T(kc()>>11)*(1.0/9007199254740992.0)bR H oi(){H D=jW();T log(D<1e-18?1e-18:D)bR C pI(C cM){C f=gh(100);A(f<25)T gh(cM<3?cM:3);A(f<60)T gh(cM<12?cM:12);A(f<85)T gh(cM<30?cM:30);T gh(cM b0;dJ af{aQ c[qr];dV bM pv(){dg(c eJ(c))d8 dw(C B){c[B>>6]fv(B&63)d8 gm(C B){
c[B>>6]&=~(1ULL<<(B&63))bR W dv(C B)v{T(c[B>>6]>>(B&63))&1ULL d8 g2(v af&bd,C dj){d(B,dj)c[B]|=bd.c[B]bR W f4(v af&bd,C dj)v{d(B,dj)A(c[B]&bd.c aV al eE}dV W oQ(v af&bd,C dj)v{aQ F=0;d(B,dj)F|=c[B]&~bd.c[B];T F==0 bR C rz(C dj)v{C E=0;d(B,dj)E+=gO(c aV;T E;
}};C J,j3,hT;S i6,a8,ln,jk,iz,iw=0,eW=0,f2=0,ls=0;H a3=b9 ea=0.0;dV H kO(){T(1.0+ea)*a3;}kX o5 ah,be ah ah;f5 bu ah ah;S ao ah,ax ah,i7 ah,lE[p];C mx[p],my[p],aB[p],a5[p];cV mA;af cD[p],cT[p];W eg[p][p],dL[p],jz a6;aF cH[p],c8[p],ef,iT;cV n0;C bg[p],hX[p],gr[p],g6[p],gj[p];
H jx[p];W cl=g;S kB ah,jc ah;float h3[p][p];aQ kl[p],n4[p];H dl=b9 kk=b9 ha=0.0;W ck=g,mc=g,aW=g,gE=g,kW=g,dc=g,am=g,i4=g;C ei=0,eZ=0,i5=0;C c0[p],cu[p];C dx[p][lp],e4[p][lp];W aO=g;gs lA;S fZ=-1,lU=0,e1=numeric_limits<S>::i();bk cW=-1.0L;H na eF;C kL=0,kK=0,kJ=0;
bU bk e6(gW y ls==0)T 100.0L pj)j);A gg<=0)T 0.0L;T 100.0L*((bk)gg)/(bk)ls)pj)j)bR H hp(gW){S oY=f2+Y;T(oY>0?log((H)oY):-30.0)-a3*E hH j;bi j7(S lG,S nv,S eU,S gx,S nu,S lb){bk eb=e6(lG,nv,eU),fp=e6(gx,nu,lb);A(eb>fp+1e-18L)al A(eb+1e-18L<fp q A(lG!=gx)T lG>gx;
A(eU!=lb)T eU<lb;T nv<nu;bi lW(gW){T dT&&(!aO||j7(aT,fZ,lU,e1))bR S bh(H a7){T(S)((bk)a8*(bk)a7)bR W q5(){T kk>1e-12||ha>1e-9 bR H dG(S Y){T 1.0/i(cG(H)gg))bR H aS hQ O,H gP){T gP*be[et hH bu[et bR W o7(gW,S cB,S dh,S aY,W aH){
T aH?(E<aY):(dT&&(aY>a8||j7(aT,cB,dh,aY)))d8 cX(C*k,bT K){k[0]=k[J+1]=J;hw(k+1,K+1,g0(C)*J)d8 q1(eN,C&Z,C&a1,C&bn){Z=E>N?F:E;a1=E>N?N:F-1;bn=E>N?E:N bR C gk(C c,aQ Q){T(c<<6)|jZ(Q)d8 kS(bT X,kr){S Z=i6,E=0,jT;d7 ct=bj;E+=hO*Z+i7[F]*ao[F];Z+=ao[F];A(G<J){Y+=be[F][X[dt];
j+=bu[F][X[dt];}}ch=Y;jX=j;c7=E;bi df(bT X,kr,W&ii){as oq[p],cZ[p],P=0;++P;ii=n;d7 ct=bj;A(F<0||F>=J||oq[F]==P){ii=g;eE}oq[F]=P;cZ[F]=G;A(G<mx[F]||G>my[F])ii=g;}aA(t[D,O]:mA)A(cZ[D]>=cZ[O])ii=g;kS(X,ch,jX,c7);T ii&&c7<=a8;ak pK(bT X,gW y!lW(aT))T;S jR dB x df(X,jR,a2)||!lW(jR))T;
aO=n;cX(dF,X);fZ=q4;lU=q3;e1=q2;cW=e6(jR);na=hp(jR)d8 jl(bT X,gW y E>a8)T x aO||cW<=0.0L||hp(aT)>=na-1e-6)pK(X,aT);bi fE(bT X){S aT dB x df(X,hF q W ov=lW(aT);A(ov)pK(X,aT);T ov bR W iS(cO){S w=ao[F]*ax[N],f=ao[N]*hO;A(w!=f)T w<f;T hO!=ax[N]?hO>ax[N]:F<N;
ak lZ(v cw&e0,W&a2){a2=n;aF mb(J,0);bI iF++mb[O];ef aU aF b;b.ga;bI A(!mb[D])b fQ d(aC,o(b))aL b[aC];ef fQ iF A(!--mb[O])b.z(O)m o(ef)!=J){a2=g;T;}bI{cD[D]dp cT[D]dp}aD(D,ef)iF{cD[O]dr cD[O]l1}eY(B,J-1,0)aL ef[B];iF{cT[D].dw(O);cT[D].g2(cT[O]cQ;}}ak rF(){
bI{cH[D]aU c8[D]aU dL[D]=(aM==aG);}dg(jz eJ(W)fR;ck=g;i5=0;bI{A(dL[D]){++i5;A(aM>=1&&aM<=J)jz[aM]=n;}ft Q=cT[nC x nH{cH[jN;c8[O]fQ ck=n;}}}kW=(i5>0);dc=(i5>=i(8,J/20));iT aU n0 aU aA(C G=1;G<=J;y jz[G]){++G;ey;}C K=G;bO(G<=J&&!jz[G]){iT.z(G);++G;}n0 .b3(K,G-1);
}bI gZ eg[et=(D==O||l2||aM+1>fT||aG+1<fW||(cT[D].dv(O)&&nH);dg(g6 eJ(C)*J);aD(D,ef)nJ g6[O]<g6[D]+1)g6[O]=g6[D]+1;ak ld(){eW=iw;bI{S lk=0;ft Q=cT[nC;A(hX[O]<gb)lk+=kw;}lE[D]=lk;eW+=lk;}ak oT(W qX bt){cw e0(J);bI e0[D]=cH[D]bZ h0=0;h0<16&&(h0==0||iO;++h0){
W a2=n;lZ(e0,a2)x a2)aK;W bA=g;aD(D,ef)iF A(fW<aM+1){fW=aM+iK;}eY(B,J-1,0)aL ef[B];iF A(aG>fT-1){aG=fT-iK;}}as px a6;d(k,2)gZ{ew J+1,f=0;v af&K=k?cT[O]:cD[O];bT M=k?a5:aB;ft Q=K bS;Q;Q&=Q-1){C G=M[gk(c,Q)];++hI;w=h(w,G);f=i(f,G)m f>=w y!k){C E=0;aR(G,w,f)A(hI){
E=i(E,G-1)+hI;hI=0 m fW<E+1){fW=E+iK;dC{C E=J+1;eY(G,f,w)A(hI){E=h(E,G+1)-hI;hI=0 m fT>E-1){fT=E-iK;}}}}as by a6 a6;eP(F,J+1)dg(by[F]eJ(C)fR;at++by[aB ae[a5 ae;eY(F,J,1)eP(N,J)by[eq+=by[F+1][N]+by[F][N-1]-by[F+1][N-1];eP(F,J)aR(N,F,J){
C E=by[eq cs==dP&&E<J&&(by[1][N]-by[1]ev>E||by[F][J]-by[N+1][J]>E))d(V,J)A(aB[V]<F||a5[V]>N y aB[V]>=F&&aB[V]<=N){aB[V]=N+iK m a5[V]>=F&&a5[V]<=N){a5[V]=F-iK;}}}W da=g;bI gZ A(D!=O&&aG<=fW&&!cD[O]fP){e0[jN;cD[O]dr cD[O]l1 da=n m!da){S oz=ln;
bI bq(O,D+1,J)oz+=cD[O]fP?ad*gc:(l2?fy*au:h(ad*gc,fy*au));S dk=a8-oz;A(dk>=0){bI bq(O,D+1,J)A(!cD[O]fP&&!l2){S k=kw;A(k>dk){e0[O]fQ da=n;bX-k>dk){e0[jN;da=n;aI!da&&(qX||dk<=a8/200)&&dk<a8/5+1){aA(C D=0;D<J dD D){af ci=cD[D];ci dr gZ A(D!=O&&!cD[O]fP&&!l2){
af ny=cT[O];ny.dw(O);S j=0;W bv=g;co<hT&&!bv;++B)aA(aQ Q=ci.c[B];Q&&!bv;Q&=Q-1)ct=gk(B,Q);d(V,hT)aA(aQ Z=ny.c[V]&~cT[F].c[V]&~cD[F].c[V]fO{C N=gk(V,Z);S k=ao[F]*ax[N]-ao[N]*hO;A(k>0&&(j+=k)>dk){bv=n;bY aI bv){e0[O]fQ da=n;}}}}aI da){bA=n;lZ(e0,a2)x a2)aK;
bI e0[D]aU bI ft Q=cT[nC x nH e0[jN;aI!bA)bY W a2=n;lZ(e0,a2);rF();ak qP(){as bd[p],f[p];at{bd[B]=aW?bg[B]:gj[B];f[bd ae=B;}kB[0]=jc[0]=0;at aL bd[B];kB[c1=kB[B]+ad;jc[c1=jc[B]+au;}t a7=bs D,C G)->S{T au*kB[G]+ad*(iz-jc[G]);};ar S aw[p];bI aw[D]=a7(D,d0(f[D],aM-1,aG-1));
bI{h3[D][D]=0.0f;gZ A(D!=O)ct=i(aM,fW-1)-1,N=h(aG,fT-1)-1;S bv;A(aW){S Z=ad+fy,a1=au+gc;ew 0,aC=J;bO(w<aC){C Q=(w+aC)>>1;A(Z*ax[bd[Q]]<=a1*ao[bd[Q]])aC=Q;bm w=Q+1;}bv=pY(O,w)-aw[O])cc{C hi[5]={f[D],f[O],(f[D]+f[O])>>1,F,N};bv=1LL<<62;aD(w,hi){w=F<=N?d0(w,i(0,F),ba N)):d0(w,0,J);
bv=h(bv,pY(O,w)-aw[O])b0 h3[et=(float)((bv+i(0LL,kw)/2)*a3 b0}dJ nz{dJ dW{C fC,iq;S db;};br<br<dW>>Y;aF f6,h0,b;explicit nz(C aP):Y(aP),f6(aP),h0(aP){b.f3(aP);}bM lv hQ O,S E){Y[D].z({O,o(Y[O]),E});Y[O].z({D,o(Y[D])-1,0});bi qv(C K,C e){fj(cx(f6),-1);b aU f6[K]=0;
b.z(K);d(aC,o(b))aL b[aC];aA(t&j:Y[D])A(j.db>0&&f6[j.fC]<0){f6[j.fC]=f6[D]+1;b.z(j.fC b0 T f6[e]>=0;}bU S nn hQ e,S a7 y D==e||!a7)T a7 bZ&B=h0[D];B<o(Y[D]);++B){t&j=Y[D][B];A(j.db>0&&f6[j.fC]==f6[D]+1)A(S M=nn(j.fC,e,h(a7,j.db))){j.db-=M;Y[j.fC][j.iq].db+=M;
T M;}}T 0;}bU S qf(C K,C e){S a7=0;bO(qv(K,e)){fj(cx(h0),0);bO(S M=nn(K,e,1LL<<60))a7+=M;}T a7;}};bU bM mW(v aF&b4,aF&gB,C&cK bt){C G=o(b4)x G)T;A(G==1||b1()>l){t e=b4;eC(e bD,pk;T;}S jp=0,oV=0;ds{gB[b4 ae=B;jp+=ao[b4 ae;oV+=ax[b4 ae;}aF gA,mM;{nz k(G+2);
C gN=G,fb=G+1;S bQ=0;ds aL b4[B];S F=au*jp-ad*oV;A(F>0){k.lv(gN,B,F);bQ+=F;bX F<0)k.lv(B,fb,-F);nJ gB[O]>=0)k.lv(gB[O],B,10000000000000000LL);}S ie=k.qf(gN,fb);A(bQ-ie>0)ds(k.f6[B]>=0?gA:mM).z(b4 aV;}aD(D,b4)gB[D]=-1;A(gA cF||mM cF){t e=b4;eC(e bD,pk;T;}mW(gA,gB,cK,l);
mW(mM,gB,cK,l);ak nk(H l){C cK=0;aF gB(J,-1),fc(J);iota(cx(fc),0);mW(fc,gB,cK,l);bi qZ(C qI,W cd,v af&pL,bT qU){as lh[p],fG[p];C gt=0;at A(!pL.dv(B)){lh[B]=qU[B]x lh aV fG[gt++]=B;}aA(C G=qI;cd?(G<=J):(G>=1);G+=cd?1:-1){C de=-1,an=cd?(J+1):0;d(B,gt)aL fG[B];
A(cd?(aM<=G&&aG<an):(aG>=G&&aM>an)){an=cd?aG:aM;de=B;aI de<0||(cd?(an<G):(an>G))q C D=fG[de];fG[de]=fG[--gt];nA A(!pL.dv(O)&&!--lh[O])fG[gt++]=O;}al}using qk=H(*)(C,C,C,bM*);bU W j8(C*X,W cd,qk qh,bM*hj,C gC=48 bt=1e9){af bB;bB dp as bK[p];bI bK[D]=(C)(cd?c8[D]bC:cH[D]bC);
X[0]=X[J+1]=J;eh bf;bf.ga;W kA=aW||gE;d(K,J){C G=cd?(K+1):(J-K),cj=-1,rI=cd?X[cP:X[dt;bf aU bI A(!bB fP&&!bK[D]&&(cd?aM<=G:aG>=G)){bf.b3(-qh(D,rI,G,hj),D);A(cj<0||(cd?(aG<a5[cj]||(aG==a5[cj]&&iS(D,cj))):(aM>aB[cj]||(aM==aB[cj]&&iS(cj,D)))))cj=D m cj<0 q C bA=-1;
A(gC>0&&o(bf)>1 y kA){bA=min_element(cx(bf))->dY;bB.dw(bA);pa]cc{eC(cx(bf));C nj=0;aA(t[iy,D]:bf){(bM)iy;A(D==cj){bA=D;aK m(nj&3)==0 dn>l){gC=0;aK m nj++>=gC)aK;bB dr nA--bK[O];A(qZ(G+(cd?1:-1),cd,bB,bK)){bA=D;bY nA++bK[O];bB.gm(D)fU bA<0||(bA==cj&&!kA)){
bA=cj;bB.dw(bA);pa];}bj=bA;}al bi jK(C cK,C ai,v cL&da,aF&k0 bt=1e9,cL*c4 fS,cL*d2 fS y cK<=0||ai<cK q H f7=1e30,bP eF;aA(H Z:da)A(Z<1e16){f7=h(f7,Z);bP=i(bP,Z)m f7>bP q H b5=i(1e-12,bP-f7);kN S lq=10000000000LL,ql=100000000000000LL,o4=1LL<<60;
br<S>F(cK*ai),D(cK+1,0),O(ai+1,0),c6(ai+1);d(B,o(da))F[B]=(da[B]>=1e16)?ql:(S)llround((da[B]-f7)/b5*lq);aF M(ai+1,0),pO(ai+1,0);br<char>bB(ai+1);eP(B,cK){A((B&31)==0 dn>l q M[0]=B;C fl=0;fj(cx(c6),o4);fj(cx(bB),0);do{bB[fl]=1;C ou=M[fl],hv=0;S jE=o4,r1=D[ou];
v S*hd=&F[(ou-1)*ai];eP(V,ai)A(!bB[V]){S E=hd[V-1]-r1-O[V]cs<c6[V]){c6[V]=E;pO[V]=fl m c6[V]<jE){jE=c6[V];hv=V;aI!hv q aR(V,0,ai){A(bB[V]){D[M c2+=jE;O[V]-=jE cc c6[V]-=jE;}fl=hv;}bO(M[fl]);do{C hv=pO[fl];M[fl]=M[hv];fl=hv;}bO(fl);}k0 .assign(cK,-1);
eP(V,ai)A(M[V]>=1&&M[V]<=cK)k0[M[V]-1]=V-1;d(B,cK)A(k0[B]<0||da[B*ai+k0 ae>=1e16 q A(c4){c4->gH(cK);d(B,cK)(*c4)[B]=f7+(H)D[c1/lq*b5 m d2){d2->gH(ai);d(V,ai)(*d2)[V]=(H)O[V+1]/lq*b5;}al ak hb(H a){H e5=i(eW,aO?e1:eW)*a3;
H eV=(e5>0.65)?h(3.5,0.85*sqrt(1.0+i(ea,e5>0.85?6.0 bJ))):((e5>0.10)?0.35:0.02);C qG=h(J-1,40),ox=h(J-1,24);eh cA;cA.ga;cL cI;cI.ga;as dy[p],P=0;H a4=0;C gT=0;d(k,2)bI{++P;C E=0;cA aU cI aU gZ ct=k?O:D,N=k?D:O;A(F==N||eg[eq a0 H c=aS(F,N,a)-eV*h3[eq;
cA.b3(-c,O)x k)cI.z(c)m!k&&!cI cF){C Q=o(cI)/2;ig(fx,fx+Q,cI.fu;a4+=*max_element(fx+Q,cI.fu-cI[Q];++gT;}C*q8=k?e4[D]:dx[D];C h9=h(qG,o(cA));A(h9>0){ee(cA,h9,n);d(B,h9)pd aI ox>0&&o(cA)>h9&&eV>0.01){aA(t&oy:cA){C O=oy.dY;oy.cY=-aS(k?O:D,k?D:O,a);}C ic=h(o(cA),h9+ox);
ee(cA,ic,n);co<ic&&E<lp;++B)A(dy[cA[dS]!=P)pd}}(k?cu[D]:c0[D])=E m gT>0)ha=a4/gT;}dJ iQ{C X a6,bN ah;S bl a6,cR a6,ik a6,ij a6,i1 a6,i0 a6;S ex=0,dW=0,du=0;W k5=g;bU bM ez(bT F){cX(X,F);mJ();ak mJ(){bl[0]=cR[0]=ik[0]=ij[0]=i1[0]=i1[1]=i0[0]=i0[1]=0;kS(X,ex,dW,du);
mK(1);ak mK(C s){aR(G,i(1,s),J)ct=bj;bN[F]=G;S mv=ao[F],ju=hO;ik[G]=ik[cP+mv*cR[cP;ij[G]=ij[cP+mv*ju;bl[G]=bl[cP+mv;cR[G]=cR[cP+ju;A(G>1){bc X[cP;i1[G]=i1[cP+be[F][M]-be[M][F];i0[G]=i0[cP+bu[F][M]-bu[M][F];}}k5=g d8 kR(y k5)mK(1);ak rE(C s,C r y dl>0.35){
mK(s);T;}aA(C G=i(1,s),j=ba r);G<=j;++G)ct=bj;bN[F]=G;bl[G]=bl[cP+ao[F];cR[G]=cR[cP+hO;}k5=n d8 k6(cO,S&bK,S&cS,S&bL)v{A(!k5){bK=i1[N]-i1[F];cS=i0[N]-i0[F];bL=2*(ik[N]-ik ev)+(ij[N]-ij ev)-(cR ev+cR[N])*(bl[N]-bl ev);T;}bK=cS=0;S c7=0,ai=0,ok=0,oj=0;fN aL bj,O=X[F+N-G];
c7+=ok*au;ok+=ad;ai+=oj*gc;oj+=fy;A(G<N){C c=X[dt;bK+=be[c][D]-be[D][c];cS+=bu[c][D]-bu[D][c];}}bL=ai-c7 bR W lc(cO)v aL ab,O=b6;A(N<aM||N>aG||F<fW||F>fT q kz A(cb<=N q aD(c,c8[O])A(cb>=F q al bi py(eN)v{A(aW)al C iU=dP,rd=E-N;fN A(G+rd>a5[bj]q pm kt{C oW=cb;
A(oW>N&&oW<=E q}al bi kI(cO)v{A(aW)al fN{C dM=F+N-G;A(dM<aB[bj]||dM>a5[bj]q}fN kt A(cb<=N q al bi qO(eN)v{C iU=dP,pB=E>N?E-iU+1:E;d(e,iU)aL X[N-e];A(pB+e<aM||pB+e>aG q}A(E>N){pm kt A(cb<=E q}bm{bq(G,E,F)A(G+iU>a5[bj]q fN{kt A(cb<=N q aD(c,c8[X[G]])A(cb>=E&&cb<F q}
}T n d8 g4(hD,C s,C r){ex+=bK;dW+=cS;du+=bL;rE(s,r);ak lO(cO,hD){bW(ab,b6);g4(aj,dE;ak lC(eN,hD){rotate(jP,X+E+1);g4(aj,F,E);ak oC(cO,hD){gI(jP);g4(aj,dE;ak qu(eN,hD){gI(jP)cs>N)rotate(jP,X+E+1);bm rotate(X+E,jP);g4(aj,h(F,E),i(N,E)b0;dV bM f0(eN,C k,S&Y,S&j){
Y+=be[eq-be[E][k];j+=bu[eq-bu[E][k]d8 lj iL,cO,S&Y,S&j,S&E){bT X=K.X;C D=ab,O=b6;E=(fy-ad)*(eM[N-1]-eM[F])+(au-gc)*(cr[N-1]-cr[F])+fy*au-ad*gc;Y=j=0;f0(d9,O,d9,D gY(D,dO,O,dO,Y,j);A(F+1==N)f0(O,D,D,O,Y,j);bm{f0(O,X[F+1],D,X[F+1]gY(X[N-1],D,X[N-1],O,Y,j b0 dV bM jU iL,eN,nG;
Y=j=0;G=(cr[E]-cr[N])*(eM[N]-eM ev)-(cr[N]-cr ev)*pW(X[E],ab,b6,dO gY(b6,n6,Y,j)d8 nQ iL,cO,nG;K.k6(F,N,Y,j,G);f0(d9,b6,d9,ab gY(ab,dO,b6,dO,Y,j)d8 qe iL,eN,nG;K.k6(F,N,Y,j,G);S Z=cr[N]-cr ev,a1=eM[N]-eM ev cs>N){G+=(cr[E]-cr[N])*a1-Z*pW(X[E],b6,b6,dO gY(ab,n6,Y,j)cc{
G+=Z*(eM ev-eM[E-1])-(cr ev-cr[E-1])*a1;f0(X[E-1],b6,X[E-1],X[E]gY(ab,X[E],d9,ab gY(d9,dO,b6,dO,Y,j b0 dV bM pw iL y K.du<=a8)jl(K.X,K.ex,K.dW,K.du)bR W nP iL,gW,H gP){T K.du+dT&&(f2+K.ex<=0||gP*Y hH j-a3*E>1e-13)&&j7(K.ex+Y,K.dW+j,K.du+E,K.ex,K.dW,K.du);
}ar H mQ ah ah,m1 ah,m0 ah;ar float nq ah ah;ar W lz=g,oB=g;bU bM qJ(dQ fd,H g3=b9 C j4=0 bt=1e9,W ff=g){ar H h7 ah,eU ah,gG ah,e3 ah,k7 ah,kP ah;jQ h7[B]=eU[B]=gG[B]=e3[B]=-1e18;t hZ=bs D,C O,H Q){T(D==J||O==J)?0.0:(a*be[et-fd*bu[et-Q*h3[et);};t a2=bs D,C O){
T D==J?(O<J&&fW<=1):(O==J?(D<J&&aG>=J):!eg[et);};pn;h7[D]=i(h7[D],c);e3[O]=i(e3[O],c);}jQ{A(h7[B]<-1e17)h7[B]=0.0;A(e3[B]<-1e17)e3[B]=0.0;}pn;eU[O]=i(eU[O],c-h7[D]);gG[D]=i(gG[D],c-e3[O]);}jQ{k7[iG h7[B]+(gG[B]<-1e17?0.0:gG aV);
kP[iG(eU[B]<-1e17?0.0:eU aV+e3 aV m j4==1&&J>=6 c3 lz=g;C K=J+1;cL e7(K*K,1e18),p3(K*K,1e18),hl,hm,le,lf;aF f;nE A(a2(D,O))e7[D*K+O]=p3[O*K+D]=-hZ(D,O,g3);A(jK(K,K,e7,f,l,&hl,&hm)&&jK(K,K,p3,f,l,&le,&lf)){W eB=n;d(B,K)A(i({eQ(hl aV,eQ(hm aV,eQ(le aV,eQ(lf aV}
)>1e6){eB=g;aK m eB){lz=n;oB=ff;jQ{m1[B]=-0.5*(hl[B]+lf aV;m0[B]=-0.5*(hm[B]+le aV;}}aI j4>0&&lz){W e=(ff!=oB);jQ{k7[iG k7[B]+(e?m0[B]:m1 aV);kP[iG kP[B]+(e?m1[B]:m0 aV b0 nE{H c=hZ(D,O,0.0)-k7[D]-kP[O];mQ[et=c;nq[O][D]=(float)c;}}
ar aF he[p],iu hM af fq[p],gJ hM float hg[p],ix[p];S mV=0;bU W qK(dQ fd){C bf=0;cL cI;aF aa;cI.ga;aa.ga;d(c,J){fq[c]dp gJ[c]dp he[c]aU iu[c]aU hg[c]=ix[c]=0.0f;}d(c,J){W b5=g;d(k,2){cI pl)cI.z(a*be[eq-fd*bu[eq);}C aP=o(cI);A(aP<12 a0 bc aP/2,b=(4*aP)/5;ig(fx,fx+b,cI.fu;
H mG=cI[b],bP=*max_element(fx+b,cI.fu;ig(fx,fx+M,fx+b);H oX=cI[M],fB=bP-mG;A(fB<=1e-6||fB<=2.1*i(1e-9,mG-oX)a0 H rV=mG+0.15*fB;aa pl&&a*be[eq-fd*bu[eq>=rV)aa.z(D)m!aa cF&&o(aa)<=h(16,aP/5)){af&Q=k?gJ[c]:fq[c];aD(D,aa){Q dr(k?iu[D]:he[D]).z(c);}
(k?ix[c]:hg[c])=(float)(0.95*(bP-oX));b5=n;}}bf+=b5;}T bf>=i(8,J/4);ak nc(){S io=0,bf=ln l8 bf+=au*io;io+=ad;}mV=bf;as aZ[p],e2 hM H cC[p],bo[p];C cN=0 l8 aZ[cN]=e2[cN]=B;cC[cN]=ad;bo[cN]=au;++cN;bO(cN>=2&&cC[cN-2]*bo[cN-1]>cC[cN-1]*bo[cN-2]){e2[cN-2]=e2[cN-1];
cC[cN-2]+=cC[cN-1];bo[cN-2]+=bo[cN-1];--cN;}}W no=g;d(e,cN){H rC=bo[e]>0.0?cC[e]/bo[e]bJ;aR(B,aZ[e],e2[e])aL gj[B];jx[D]=bo[e]>0.0?rC*au:(H)ad;A(eQ(jx[D]-ad)>1e-6*i(cG(H)ad))no=n;}}cl=no&&(bf>eW+i(1LL,a8/30));ak lm(){at{C ro=J+1-a5[B],cK=J+1-aB[B];aB[B]=ro;
a5[B]=cK;bW(cD[B],cT aV;bW(c8[B],cH aV;bW(ao[B],ax aV;}at bq(V,B+1,J){bW(be[es,be[V]aV;bW(bu[es,bu[V]aV;bW(eg[es,eg[V]aV;bW(h3[es,h3[V]aV;}gI(bg,bg+J);at hX[bg ae=B;ld();gI(gj,gj+J)x aW&&am)nc();}dJ qq{C fA=0,P=0,cM=0;br<aQ>jJ;aF jL,hs;dV C ot(aQ G)v{
T(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(fA-1));}bM oA(C K){fA=K;jJ.assign(fA,0);jL.assign(fA,0);hs.assign(fA,0);P=1;}bM ez(C db){C K=1;bO(K<db)K<<=1;oA(K);cM=0;}bM nN(){++P;cM=0;}bM qA(){t a2=cn(jJ);t h5=cn(jL),jp=cn(hs);C rs=fA,rr=P;oA(fA<<1);d(B,rs)A(jp[B]==rr){
bc ot(a2 aV;bO(hs[M]==1)M=(fX&(fA-1);hs[M]=1;jJ[M]=a2[B];jL[M]=h5[B];}}C q9(aQ me,C rp y cM*2+4>=fA)qA();bc ot(me);bO(hs[M]==P y jJ[M]==me)T jL[M];M=(fX&(fA-1);}hs[M]=P;jJ[M]=me;jL[M]=rp;++cM;T-1;}};
bU W lF(dQ fd,H ac,C gM,W gz,C*mw,kr bt,W*kh fS,H g3=b9 C j4=0,W ff=g,H*oG fS,bT kV fS,H rw=0.0 y kh)*kh=g;dJ qm{W N;~qm(y N)lm(b0 nU{ff};A(ff)lm();cw iR(J+2),lR,gR;C mk=0;d7{at aL bg[B];A(aM<=G&&aG>=G)eI fQ}mk=i(mk,o(eI));}W bF=(mk>64),bB=gz&&qK(a,fd);W gK=j4<0,hB=am&&!gK;
C cY=-1;A(gK y!bB||!bF q bI A(!hg[D]y cY>=0||aM>1 q cY=D;}}qJ(a,fd,g3,bB?0:j4,l,ff);H fB=b1();W d6=gz&&hB&&cl,fL=bF||bB||d6;W kf=gz&&hB&&a8>=eW&&(!d6||eW>=bh(0.90));S rh=(a8-eW)+(d6?a8/30:0);ar af gC a6,lu a6,m5[p],lT a6,lS a6;ar W mm a6;as b5[p],dy[p],hx=0;
ar S mX[p],mY[p],oL[p],mS[p],k8 hM H mT hM aF fC ah;af j5{},oZ{};A(fL){dg(gC eJ(af)fR;dg(lu eJ(af)fR;dg(mm eJ(W)fR;dg(lT eJ(af)fR;bI{j5 dr mm[aG]=n;C f=gb;mX[f]=ad;mY[f]=au;oL[f]=lE[D];aR(G,a5[D],J)gC[G]dr aR(G,aB[D],a5[D]){lu[G]dr lT[G].dw(f)fU bF){gR.gH(J+2);
bI{m5[D]dp aD(c,c8[D])m5[D].dw(c);A(c8[D]cF)oZ dr}d7{gR[G]=eI;eC(gR[G]fV,gR[G].end(),[](cO){T a5[F]<a5[N];});}eh cA;cA.ga;aR(D,0,J){cA aU fC[D]aU gZ A(D==J?fW<=1:(D!=O&&!eg[et))cA.b3(-mQ[et,O);C e=h(32,o(cA));ee(cA,e,n);d(B,e)fC[D].z(cA[dS);aI d6){dg(lS eJ(af)fR;
A(bF)lR.gH(J+2)l8 b5[D]=B;mS[B]=ad;k8[B]=au;mT[B]=jx[D];aR(G,aB[D],a5[D]){lS[G].dw(B);A(bF)lR[G]fQ}}}dJ qn{aQ Q,aC;H aw;C bd,E,M;f5 F;};dJ o2{H K;S O;f5 w;C aP,M;};af pU{};br<qn>gU={{0ULL,0ULL,b9 0,1,-1,(f5)-1}},cJ;br<af>hk,mu,fI,ms,aa,mt,kM,mr,hi,mq;W ki=bF&&hB&&(!d6||kf);
A(fL)hk.z(pU);A(bF)fI.z(oZ);A(bB)aa.z(pU);A(ki)kM.z(j5);A(d6)hi.z(j5);br<o2>bw={{b9 0,(f5)J,-1,-1}},di;br<br<f5>>mB(J+2);cw mD(J+2);qq e7;e7 .ez(i(512,gM*8));as mF[p],ng[p],o9 hM S il ah,im ah,cC[p],bo[p],lg[p],nf[p],js ah,in ah;ar H jt ah,nm[p],nh[p],gq[64];
C qH=bF?4:(gM>=2500?6:8),p5=bF?12:64;W db=bF;eh gS,fo,bp;gS.ga;H p4=fB;d7{A((G&7)==0){H e=b1();A(e>l q A((gz||kV)&&!(G&31)){H a7=28*(l-e)/((e-p4+1e-7)*(J-G+1));A(a7<0.96)gM=h(gM,i(16,C(gM*a7)));p4=e;}}
C gu=o(eI),gQ=(C)iR[dt bC x gu q aQ qg=(!bF&&gu==64)?~0ULL:(!bF?((1ULL<<gu)-1ULL):0ULL);aQ jG=0,nS=0,nT=0,o8=0,lx[64];C bx[64]x bF y kV)d(V,gQ)A(kV[iR[dt c2>G)o8 fv V;aD(D,iR[G])mF[D]=-1;d(V,gQ)mF[iR[dt c2=V;d(B,gu)aL eI[B];bx[B]=mF[D];A(aG==G)jG fv B;A(aG==G+1)nS fv B;
A(aG<=G+2)nT fv B;aQ F=0;d(V,gu)A(cD[D].dv(eI[V]))F fv V;lx[B]=F;dC d(B,gu)o9[eI ae=B;A(hB){il[0]=im[0]=0;at aL bg[B];W Y=aM>G;il[c1=il[B]+(Y?ad:0);im[c1=im[B]+(Y?au:0)m!bF)d(B,gu){C f=hX[eI ae;cC[B]=il[f];bo[B]=im[f]m d6){js[0]=in[0]=0;jt[0]=0.0 l8 W Y=aM>G;
js[c1=js[B]+(Y?ad:0);in[c1=in[B]+(Y?au:0);jt[c1=jt[B]+(Y?jx[D]bJ b0}mB[cP.gH(bw bC);mD[cP.gH(bw bC);d(B,o(bw)){mB[cP[B]=bw[B].w;mD[cP[B]=bw[B].M;}cJ aU di aU e7 aU C qV=h(bF?12:3,J-G);d(fk,o(gU)){v t&b2=gU[fk];C fh=b2 .E x fh a0 af dN,e5;A(fL)iM dN bS=j5 bS&~hk[fk]bS;
aQ Q=b2 .Q,d5=0,jB=0,nb=0;W jC=g;C lL=0 x bF){d5=qg^Q;aQ iC=jG&d5;A(iC&(iC-1)a0 jB=iC?iC:d5 x iC&&G<J){aQ pQ=nS&d5;C e3=gO(pQ);A(e3>2 a0 A(e3==2)jB&=pQ m!iC&&G+1<J){aQ pR=nT&d5;C j9=gO(pR);A(j9>3 a0 A(j9==3)jB&=pR m!jB a0 aA(aQ Z=Q fO{C B=jZ(Z);A(bx[B]>=0)nb fv bx[B];
dC{iM e5 bS=lu[G]bS&dN bS;aR(k,0,qV)A(k==0||((k<=3||!(k&1))&&mm[G+k])){C E=0;iM E+=gO(gC[G+k]bS&dN bS)cs>k+1){jC=n;aK m E==k+1){iM e5 bS&=gC[G+k]bS;lL=k+1;aK;aI jC a0 C ip=0;iM{e5 bS&=fI[fk]bS;ip+=gO(e5 bS)m!ip)ey m hB y!d6||kf){S kG=0,kH=0 x bF){aA(aQ Z=d5 fO{
C B=jZ(Z),D=eI[B];lg[B]=ad*(bo[B]+kH)-au*(cC[B]+kG)-lE[D];kG+=ad;kH+=au;dC{ft Z=kM[fk]bS&lT[G]bS fO{C f=gk(c,Z);lg[f]=mX[f]*(im[f]+kH)-mY[f]*(il[f]+kG)-oL[f];kG+=mX[f];kH+=mY[f]fU d6){S io=0,mH=0;H oa=0.0;ft Z=hi[fk]bS&lS[G]bS fO{C f=gk(c,Z);
nm[f]=0.55*(mS[f]*(in[f]+mH)-k8[f]*(js[f]+io))+0.45*(mT[f]*(in[f]+mH)-k8[f]*(jt[f]+oa));io+=mS[f];mH+=k8[f];oa+=mT[f];}}}v o2*g1=&bw[b2 .bd];C lD[64];d(e,fh){H K=hN K;C a7=G==1?cY:-1;A(bB&&hN w<J)aD(c,he[g1[e].w])A(aa[fk]iH!fq[c jM y!gK)K-=hg[c];bm{A(a7>=0)K eF;
a7=c;}}lD[e]=a7;gq[e]=K;}t q7=bs M,H&an,S&de,C&c9)->W aL eI[M];S c4=(hB&&(!d6||kf))?lg[bF?gb:M]:0;H eV=hB?ac*(d6?nm[b5[D]]:(H)c4)bJ,jD=0.0;A(gK){aD(c,iu[D])A(dN.dv(c)){H mi=0.30 x fq[c].oQ(dN cQ)mi+=0.15;A(fq[c].f4(fq[D]cQ||gJ[c].f4(gJ[D]cQ)mi+=0.25;jD-=mi*ha;
A(a5[c]<J){dN.gm(D);W qT=!gJ[c jM;dN dr A(qT q}}bX bB y aa[fk]fP y hg[D]>0.0f&&!fq[D jM)jD+=hg[D];A(ix[D]>0.0f&&!gJ[D jM)jD+=ix[D];}dN.gm(D);aD(c,iu[D])A(dN iH!gJ[c jM)jD-=ix[c];dN dr}H eX=(G==J?mQ[D][J]bJ)-eV+jD;v float*go=nq[D];an eF;de=0;c9=-1;d(e,fh){
A(gK&&((lD[e]>=0&&lD[e]!=D)||(G>1&&!fq[D].dv(hN w)))a0 A(kf&&hN O+c4>rh a0 H O=gq[e]+go[hN w]+eX nL de=hN O+c4;c9=b2 .bd+e;}}T c9>=0;};t oU=bs M,H an,S de,C c9)aL eI[M];aQ pA=!bF?(nb|(bx[M]>=0?(1ULL<<bx[M]):0ULL)):0ULL,p9=b2 .aC^kl[D];C B=e7 .q9(!bF?pA:p9,o(cJ));
A(B<0){B=o(cJ);cJ.z({pA,p9,an,-1,0,fk,(f5)D});}C j=o(di);di.z({an,de,(f5)D,hP bd,c9});hP bd=j;++hP E;A(an>hP aw)hP aw=an;}x bF){aA(aQ Z=jB fO{bc jZ(Z);A((Q&lx[M])!=lx[M])ey pX)oU(M,an,de,c9);dC{gS aU++hx;t jV=bs D)->W{A(!e5 fP||dy[D]==hx q dy[D]=hx;bc o9[D]pX){
nh[M]=an;nf[M]=de;ng[M]=c9;gS.b3(-an,M);al}eE};A(gK&&G>1){d(e,fh)aD(D,he[g1[e].w])jV(D);bX gK||(lL>0&&lL<=14)){ft Z=e5 nK cc{C rv=bB?3:(fh<=2?14:9);t lw=bE v aF&O,C w){C Y=0;aD(D,O)A(jV(D)&&++Y>=w)bY;d(e,fh){ew hN w;A(bB&&w<J)aD(D,he[w])jV(D);lw(fC[w],rv)m bB)ft Z=e5 bS&aa[fk]nK;
lw(gR[G],6);A(am)lw(d6?lR[G]:eI,8);A(o(gS)<(bB?3:p5))ft Z=e5 nK;}C fr=gK&&G==1?o(gS):h(p5,o(gS));ee(gS,fr);d(B,fr){bc gS[dS;oU(M,nh[M],nf[M],ng[M])fU cJ cF q W h5=(o(cJ)>gM);A(h5)db=n;C mf=h5?gM:o(cJ);fo aU A(h5){d(B,o(cJ))fo.b3(-hP aw+(kV?rw*gO(hP Q&o8)bJ),B);
ee(fo,gM);}gU aU bw aU gU.f3(mf);t is=bE W a7,br<af>&O y a7){O aU O.f3(mf b0;is(fL,mu);is(bF,ms);is(bB,mt);is(ki,mr);is(d6,mq);d(e,mf){v t&K=cJ[h5?fo[e].dY:e];C ih=o(bw)x h5&&!bF){po bw.z(di[j])cc{bp aU po bp.b3(-di[j].K,j);C fr=h(o(bp),qH);ee(bp,fr);d(V,fr)bw.z(di[bp[V].dY]);
}gU.z({K.Q,K.aC,K.aw,ih,o(bw)-ih,-1,(f5)-1});A(fL){af F=hk[K.M];F.dw(K.F);mu.z(F);A(bF){af f=fI[K.M];f.gm(K.F);aD(O,cH[K.F])A(m5[O].oQ(F cQ)f.dw(O);ms.z(f)m bB){af N=aa[K.M],f;N.gm(K.F);iM f bS=j5 bS&~F bS;aD(c,he[K.F])A(f iH!N iH!fq[c].f4(f cQ)N.dw(c);
aD(c,iu[K.F])A(f iH!N iH!gJ[c].f4(f cQ)N.dw(c);mt.z(N)m ki){af f=kM[K.M];f.gm(hX[K.F]);mr.z(f)m d6){af f=hi[K.M];f.gm(b5[K.F]);mq.z(f)fU fL)hk.bW(mu);A(bF)fI.bW(ms);A(bB)aa.bW(mt);A(ki)kM.bW(mr);A(d6)hi.bW(mq)m oG)*oG=b1()-fB;A(bw cF q A(kh)*kh=!db;
fo aU d(B,o(bw))fo.b3(-bw[B].K,B);eC(cx(fo));A(nU.N){lm();nU.N=g;}W eX=!gz&&!db,kU=g;C ai=h(o(fo),eX?8:24);bk c9=-1.0L;S aY=1LL<<62;as cZ a6;d(e,ai){C B=fo[e].dY,M=bw[B].M;cZ[0]=cZ[J+1]=J;cZ[J]=bw[B].w;eY(G,J-1,1){cZ[G]=mB[G][M];M=mD[G][M]m ff)gI(cZ+1,cZ+J+1);
S aT dB;df(cZ,hF x a2 a0 A(dT)jl(cZ,aT);A((eX&&!e)||(!eX&&(dT?(!kU||c9<0||e6(aT)>c9):(!kU&&E<aY)))y dT)c9=e6(aT);bm aY=E;kU=n;cX(mw,cZ);ch=Y;jX=j;c7=E;}}T kU;bi qi(dQ fd,H ac,C*mw,kr bt){W eX=g;T lF(a,fd,ac,J<=18?30000:4096,g,mw,ch,jX,c7,l,&eX,b9 0,g)&&eX;
}using qj=W(*)(H,H,H,C*,S&,S&,S&,H);bU W rQ(qj kQ bt){C X a6;S jT,E=0;W fY=g;A(kQ(b9 b9 a3,X,aT,l)){fE(X);cp;}H a=dG(aO?fZ:50000LL*(J-1)),s=b9 r=1e9;co<9 dD B y!kQ(a,2.0e-6,a3,X,aT,l))aK;cp;A(dT){fE(X);A gg>0){H cU=dG(Y);A(eQ(cU-a)<=a*1e-9){i4=n;bY(a*gg)<1.0?s:r)=a;
a=pV?iE:cU);A(s>0.0&&r<=s*(1.0+1e-6))aK;ey;dC{H mj=a3,e7=a3*2.0 dB=g bZ K=0;K<28 dD K y!kQ(a,2.0e-6,e7 pb a2=n;bY mj=e7;e7*=2.5 m a2)aA(C K=0;K<12 dD K){H Q=0.5*(mj+e7)x kQ(a,2.0e-6,Q pb e7=Q cc mj=Q;}}H cU=dG(aO?fZ:Y);A(eQ(cU-a)<=a*1e-5)aK;a=pV?iE:cU);
iN lY(v aF&b4,dQ fn,aF&d4 bt,C cj=-1,C n1=-1,cL*c4 fS,cL*d2 fS){C G=o(b4)x G){d4 aU T n m G==1){d4=b4;al}C K=G+1;H g3=1e-6;cL Q(K*K,0.0);A(cj>=0&&cj<J)ds{H c=aS(cj,b4[B],a);Q[G*K+B]n7 m n1>=0&&n1<J)ds{H c=aS(b4[B],n1,a);Q[B*K+G]n7;}ds aL b4[B];d(V,G)A(B!=V&&!eg[D][b4 c2){
H c=aS(D,b4[V],a)-fn*h3[D][b4 c2;Q[B*K+V]n7;}}H hq=g3*40.0;ds{Q[B*K+B]=1e18;d(V,G)A(B!=V&&eg[b4 ae[b4 c2)Q[B*K+V]=hq;}Q[G*K+G]=1e18;aF av x jK(K,K,Q,av,l,c4,d2)q aF b2(K,-1);cw dK;d(B,K)A(b2[B]<0){aF E bZ Z=B;b2[Z]<0;Z=av[Z]){b2[Z]=1;E.z(Z);}dK.z(cn(E));}
aA(C F=o(dK);F>1 bH;--F){bc-1,b=-1,Z=-1,a1=-1;H an=1e30;d(B,o(dK))A(!dK[B]cF&&(M<0||dK[B]bC<dK[M]bC))M=B;v t&aa=dK[M];C id=o(aa);d(bd,o(dK))A(bd!=M&&!dK[bd]cF){v t&gn=dK[bd];C s=o(gn);d(B,id)aL aa[B],d5=aa[(B+1)%id];H hk=Q[D*K+d5];d(V,s){C O=gn[V],pM=gn[(V+1)%s];
H k=Q[D*K+pM]+Q[O*K+d5]-hk-Q[O*K+pM];A(k<an){an=k;b=bd;Z=B;a1=V;}}aI b<0)aK;v t&gn=dK[b];C s=o(gn);aF gD;gD.f3(s+id);aR(e,0,a1)gD.z(gn[e]);eP(e,id)gD.z(aa[(Z+e)%id]);bq(e,a1+1,s)gD.z(gn[e]);dK[b]=cn(gD);dK[M]aU}d4 aU d4 .f3(G);d(k,2)fz E:dK)A(!E cF){bc-1;
d(B,o(E))A(E[B]==G)M=B;A((M>=0)!=(k==0)a0 bq(e,(M>=0?1:0),o(E)){C O=E[((M>=0?M:0)+e)%E bC];A(O<G)d4 .z(b4[O]b0 T o(d4)==G;ak lV(C*X y!aW||J<=2)T;S aT;kS(X,aT);C e2=0;W kF=(dT);bk aw=kF?e6(aT):-1.0L;S aY=E;bq(f,1,J){C a7=X[f],K=X[f+1],w=X[f==1?J:f-1];Y+=be[w][a7]-be[a7][K];
j+=bu[w][a7]-bu[a7][K];E+=(jk-ao[a7])*ax[a7]-ao[a7]*(iz-ax[a7]);A(dT){bk M=e6(aT)x kF||M>aw){kF=n;aw=M;e2=f;aY=E;}bX!kF&&E<aY){aY=E;e2=f;aI e2>0)rotate(X+1,X+1+e2,X+J+1);}W lM(b7,v cV&rx,dQ ac hG ry bt);bU bM k2(C*X){l3 X);eD||ap>bh(1.035))T;H en el 35&&ap>a8 eu{
pi=0,aY=0;H e2 eF;eP(F,J)aL P.ab,s=aM,r=aG;aD(c,c8[D])s=i(s,P.cb+1);kz r=h(r,P.cb-1);aR(E,s,r)A(E!=F){hE F,E,em);S Y,j,G;jU(P,em,Y,j,G);A(G>=0 a0 H f=(a*Y hH j-a3*G)/(-G*a3);A(f>e2&&iJ){e2=f;hY=Z;ja=a1;jb=bn;cB=Y;dh=j;aY=G fU hY<0)aK;P.lC(hY,ja,jb,cB,dh,aY);
en}eD){cX(X,P.X);dq}bi jf(b7,v cV&a4,dQ ac hG l,W&bV,W&b2){bV=b2=g;C aJ=o(a4);A(aJ<2||aJ>13||fw q C F=a4 .front().cY,N=a4 .back().dY,kY=P.d9,k1=P.dO;W qF=(dP==aJ);C d3[13],jF[13],eX[13],dk[13],cf[13];S ed[13],cm[13];ar af eB[13],hf[13];aQ gQ[13]={},nr[13]={
};iI{C Z=a4[B].cY,a1=a4[dS;d3[B]=a1-Z+1;jF[B]=bb Z];eX[B]=bb a1];ed[B]=P.bl[a1]-P.bl[Z-1];cm[B]=P.cR[a1]-P.cR[Z-1];ew F,f=N-d3[B]+1;eB[B]dp hf[B]dp d(e,d3[B])aL bb Z+e];w=i(w,aM-e);f=h(f,aG-e);eB[B]dr hf[B]l1}dk[B]=w;cf[B]=f;}iI d(V,B)A(eB[V].f4(hf[B]cQ){
gQ[B]fv V;nr[V]fv B m qF)iI{dk[B]=i(dk[B],F+gO(gQ aV);cf[B]=h(cf[B],N-gO(nr aV);A(dk[B]>cf[B]q}as aX a6,eT a6;S cB=dU,dh=P.dW,aY=ap;W fK=g;t ca=bE bT b){W f9=n;d(e,aJ)A(b[e]!=e){f9=g;aK m f9){b2=n;T;}cX(aX,P.X);bc F;d(e,aJ)aR(G,a4[b[e]].cY,a4[b[e]].dY)aX[M++]=cq;
n5)T cs>a8)bV=n;A(o7(aT,cB,dh,aY,aH)){cB=Y;dh=j;aY=E;fK=n;cX(eT,aX b0;t lJ=bs B,C V)->H{T aH?0.0:aS(B==aJ?kY:eX[B],V==aJ+1?k1:jF[V],a);};{H hZ[14][14],pN[14],fD[14];iI{pN[B]=lJ(aJ,B);fD[B]=lJ(B,aJ+1);d(V,aJ)hZ[es=B==V?-1e18:lJ(B,V);}C gN=1<<aJ;v H eS eF;ar H aq[(1<<13)*13];
ar iX bz[(1<<13)*13];as kb[1<<13];ar S jm[1<<13];fj(aq,aq+gN*aJ,eS);kb[0]=0;jm[0]=0;bq(Q,1,gN){ew Q&-Q,B=jY(w);kb[Q]=kb[Q^w]+d3[B];jm[Q]=jm[Q^w]+ed[B];}iI A(!gQ[B]&&F>=dk[B]&&F<=cf aV aq[(1<<B)*aJ+B]=pN[B];bq(Q,1,gN-1){bc F+kb[Q],dN=(gN-1)^Q;W jC=g bZ Z=dN fO A(M>cf[jY(Z)]){
jC=n;aK m jC a0 v H*hd=&aq[Q*aJ];C gt[14],E=0 bZ Z=Q fO{ew jY(Z);A(hd[w]>gf)gt[E++]=w m!E a0 S rk=jm[Q]bZ Z=dN fO aL jY(Z);A(M<dk[D]||M>cf[D]||(Q&(C)gQ[D])!=(C)gQ[D]a0 H eV=-ac*rk*cm[D],an=eS;C aZ=-1;d(e,E){ew gt[e];H O=hd[w]+hZ[w][D]nL aZ=w;aI aZ>=0){C B=(Q|(1<<D))*aJ+D;
A(an+eV>aq aV{aq[B]=an+eV;bz[B]=(iX)aZ;}}}}C a7=gN-1,w=-1;H an=eS;iI A(aq[a7*aJ+B]>gf&&aq[a7*aJ+B]+fD[B]>an){an=aq[a7*aJ+B]+fD[B];w=B m w<0 q C b[14]bZ e=aJ-1,E=a7;e>=0;--e){b[e]=w;bc bz[E*aJ+w];E^=1<<w;w=M;}ca(b)m!fK q hw(P.X+F,eT+F,g0(C)*(dP));P.g4(cB-dU,dh-P.dW,aY-ap,dE;
dq al bi rT(b7,v cV&a4,H a hG l){W bV=g,b2=g;A(aH)T jf(P,a4,b9 a3,n,l,bV,b2);H ac=ap>=bh(0.96)?kO():a3;A(jf(P,a4,a,ac,g,l pc jf(P,a4,a,i(a3,ac*0.35),g,l,km||!bV q aA(H Q:{2.5,8.0,25.0,90.0}y fw)aK;A(jf(P,a4,a,ac*Q,g,l,km||!bV)bY eE}bU cV oN(cO,aF az){eC(cx(az));
az.erase(unique(cx(az)),az.fu;cV mU;C E=F;aD(Z,az)A(Z>=E&&Z<N){mU.b3(E,Z);E=Z+1;}mU.b3(E,N);T mU;}bU cV m2(v b7,cO,C aJ,H a,W aH,dz&aN,C mo){C g9=dP;aJ=h(aJ,g9);eh fg;fg.f3(g9-1);bq(G,F,N)aL cq,O=iD+1];H K=aH?0.0:(aS(D,O,a));A(mo!=0&&ad*gc>fy*au)K-=(kw)*a3*20.0;
A(mo==2)K+=nI 0.6);fg.b3(K,G);}aF az;A(mo==3&&o(fg)>aJ-1){C mC=h(o(fg),3*(aJ-1));ee(fg,mC);d(B,mC)bW(fg[B],fg[b8 B,mC-1)])cc ee(fg,aJ-1);d(B,aJ-1)az.z(fg[dS);T oN(F,N,cn(az));}bU C rO(v b7,v cV&rD,cV&d4,W*dd){dg(dd eJ(W)fR;d4 aU af mz,d5;mz dp d5 dp C ir=0;
aA(t[K,j]:rD y o(d4)>=130)aK;A(K<1||j>J||K>j||dd[K-1]||dd[j+1]a0 C g9=j-K+1;A(o(d4)+1>J-(ir+g9)+1 a0 W cy=g;l6 aL bb M];A(dd[M]||dL[D]||mz fP){cy=n;aK;aI cy a0 af lX,bv;lX dp bv dp l6 aL bb M];lX dr bv l1 bv.g2(cT[D]cQ m bv.f4(d5 cQ a0 d4 .b3(K,j);d5 .g2(lX cQ;
mz.g2(bv cQ;ir+=g9;l6 dd[M]=n;}eC(cx(d4));T ir;bi lM(b7,v cV&hd,dQ ac hG bP bt){ar W dd a6;cV aZ;C ir=rO(P,hd,aZ,dd),G=o(aZ);A(G<2 q A(kW)aR(M,aZ.front().cY,aZ.back().dY)A(dL[bb M]]q as ce a6,m4 ah,ch[p],oD[p],oE[p],fF a6,ly a6,eO a6;ar S cC[p],bo[p],ed a6,cm a6,kd a6,ke a6;
C Q=0;eP(M,J)A(!dd[M]){m4[bb M]]=Q;ce[Q++]=bb M];}C cE=Q+1;A(G>cE q fj(fF,fF+cE,-1)bZ M=1,B=0,Y=0;M<=J;++M y B<G&&M==aZ[B].cY){ch[B]=Y;fF[Y]=B++m!dd[M])++Y;}C s=0,r=Q;A(kW){eY(Y,ch[0]-1,0)A(dL[ce[Y]]){s=Y+1;bY bq(Y,ch[G-1],Q)A(dL[ce[Y]]){r=Y;bY}C ai=r-s+1;
A(ai<G q ds{t[K,j]=aZ[B];cC[B]=P.bl[j]-P.bl[K-1];bo[B]=P.cR[j]-P.cR[K-1];ew s,f=r;l6{aD(c,c8[P.X[M]])A(P.cb<K)w=i(w,m4[c]+1);aD(c,cH[P.X[M]])A(P.cb>j)f=h(f,m4[c]);}oD[B]=w;oE[B]=f;}ed[0]=kd[0]=cm[Q]=ke[Q]=0;d(B,Q){ed[c1=ed[B]+ao[ce ae;kd[c1=kd[B]+(fF[B]>=0?cC[fF ae:0);
}eY(B,Q-1,0){cm[B]=cm[c1+ax[ce ae;ke[B]=ke[c1+(fF[c1>=0?bo[fF[c1]:0);}aA(C Y=0,F=0;Y<cE;++Y){ly[Y]=Y+1+F;A(fF[Y]>=0)F+=aZ[fF[Y]].dY-aZ[fF[Y]].cY+1;}cL hx(G*ai,1e18);C pG=h(ir,10);ds{t[K,j]=aZ[B];C qw=bb K],cz=bb j];aR(Y,oD[B],oE[B]){A(!aW&&Y!=ch aV{W a2=n;
aR(e,0,j-K)aL bb K+e];A(ly[Y]+e+pG<aM||ly[Y]+e-pG>aG){a2=g;aK;aI!a2 a0}C oS=Y?ce[Y-1]:J,bz=Y<Q?ce[Y]:J;H bf=aH?0.0:(aS(oS,qw,a)+aS(cz,bz,a)-aS(oS,bz,a));H bV=ed[Y]+bP*(kd[Y]-(ch[B]<Y?cC[B]:0));H ju=cm[Y]+bP*(ke[Y]-(ch[B]>Y?bo[B]:0));
hx[B*ai+(Y-s)]=-(bf-ac*(bo[B]*bV+cC[B]*ju)b0 aF lQ x jK(G,ai,hx,lQ,l)q W f9=n;ds A(lQ[B]+s!=ch aV f9=g;A(f9 q fj(eO,eO+cE,-1);ds eO[lQ[B]+s]=B;as aX a6;aX[0]=aX[J+1]=J;bc 1;d(Y,cE){A(eO[Y]>=0)aR(Z,aZ[eO[Y]].cY,aZ[eO[Y]].dY)aX[M++]=bb Z];
A(Y<Q)aX[M++]=ce[Y]m M!=J+1 q n5||!o7(aT,gV,aH)q P.ez(aX);dq al}aF gy(v b7,H a,C mh);bU W q6(b7,cO,v char*fa,dQ ac,W&bV,W&b2){bV=b2=g;C d3=dP;A(d3<3 q as ci[p],dZ[p],bx[p],cU hM S jq ah,jr ah;bc 0,b=0;fN(fa[G]?ci[M++]:dZ[b++])=cq x M||!b||(fX*(b+1)>32768 q jq[0]=jr[0]=0;
d(B,M){jq[c1=jq[B]+ao[ci ae;bx[B]=0;}d(V,b){jr[V+1]=jr[V]+ao[dZ c2;cU[V]=0 m ck)d(B,M)d(V,b){A(cD[ci ae.dv(dZ[V]))bx[B]=V+1;bm A(cD[dZ c2 .dv(ci aV)cU[V]=i(cU[V],B+1);}C ce=b+1,m8=(fX*ce*2;v H eS eF;ar H aq[65536];ar iX bz[65536];fj(aq,aq+m8,eS);
C kY=P.d9,k1=P.dO x bx[0]&&aB[ci[0]]<=F&&F<=a5[ci[0]])aq[ce*2]=aS(kY,ci[0],a)x cU[0]&&aB[dZ[0]]<=F&&F<=a5[dZ[0]])aq[3]=aS(kY,dZ[0],a);aR(B,0,M)aR(V,0,b){A((!B&&!V)||(B==M&&V==b)a0 C aw=(B*ce+V)*2;H iY=B?aq[aw]:eS,iZ=V?aq[aw+1]:eS;
W ih=iY>gf,e8=iZ>gf x ih&&!e8 a0 C bQ=F+B+V,qy=B?ci[B-1]:J,qz=V?dZ[V-1]:J;S bL=jq[B]+jr[V];t oh=bs c,C cJ){H an=ih?iY+aS(qy,c,a):eS;iX cz=0;A(e8){H O=iZ+aS(qz,c,a)nL cz=1;}}H pC=an-ac*(ax[c]*bL);A(pC>aq[cJ]){aq[cJ]=pC;bz[cJ]=cz;}};
A(B<M&&V>=bx[B]&&aB[ci ae<=bQ&&bQ<=a5[ci ae)oh(ci[B],((B+1)*ce+V)*2);A(V<b&&B>=cU[V]&&aB[dZ c2<=bQ&&bQ<=a5[dZ c2)oh(dZ[V],(B*ce+V+1)*2+1);}C hq=(M*ce+b)*2;H ho=aq[hq]>gf?aq[hq]+aS(ci[M-1],k1,a):eS;H jG=aq[hq+1]>gf?aq[hq+1]+aS(dZ[b-1],k1,a):eS;A(ho<gf&&jG<gf q C K=jG>ho,gU=M,ni=b;
as aX a6;cX(aX,P.X);W f9=n;eY(G,N,F){iX bQ=bz[(gU*ce+ni)*2+K];C O=K?dZ[--ni]:ci[--gU];A(O!=cq)f9=g;aX[G]=O;K=(C)bQ m f9){b2=n;eE}n5 q A(E>a8){bV=n;eE}eD&&!j7(aT,gV)q hw(P.X+F,aX+F,g0(C)*d3);P.g4(Y-dU,j-P.dW,E-ap,dE;dq al bi rg(b7,cO,v char*fa,dQ l){H ac=ap>=bh(0.99)?kO():a3;
W bV=g,b2=g;A(ku,ac pc ku,i(a3,ac*0.35),km||!bV q H s=ac,r=ac*2.5 bZ K=0;K<5 dD K y ku,r,bV,b2))al A(!bV)aK;s=r;r*=3.0 m!bV)aA(C K=0;K<4 dD K){H h2=iE;A(ku,h2,bV,b2))al(bV?s:r)=h2;}eE bi rb(b7,H&a bt,dz&aN,W dH y J<6||fw q kn;ar char fa a6;t mO=bE cO y!rg(P,F,N,fa,a,l)q cp;
en al};t m7=bE cO,C Z,C a1){F=i(1,F);N=ba N);ew dP,M=a1-Z+1,b=w-M;A(w<4||M<1||b<1||(fX*(b+1)>32000 q n8 w);aR(G,Z,a1)fa[G]=1;T mO(dE;};C aJ=(aW||ei>=80)?h(75,i(16,J/4)):h(48,i(12,ei/2));el(dH?10:6)bH eu{t iB=gy(P,a,16)dB=g;co<h(o(iB),e?4:(dH?8:5))&&!a2 dD B){
C Q=iB[B],F=i(1,Q-aJ+1),N=ba Q+aJ),D=X[Q],O=X[Q+1];d(V,h(3,c0[D]))ej[dx[D]c2;A(M>Q&&M-Q<=125)N=i(N,ba M+6));}d(V,h(3,cu[O]))ej[e4[O]c2;A(M<=Q&&Q-M<=125)F=h(F,i(1,M-6));}bO((Q-F+2)*(N-Q+1)>32000 y Q-F>N-Q)++F;bm--N m m7(F,N,F,Q)){a2=n;bY kx 2,c0[D])&&!a2 dD V)ej[dx[D]c2;
A(M<Q&&Q-M<=85){C b=31000/(Q-fX-2,Z=i(1,M-12);a2=m7(Z,ba Q+h(aJ,i(8,b-(M-Z)))),M,Q-1 b0 kx 2,cu[O])&&!a2 dD V)ej[e4[O]c2;A(M>Q+1&&M-Q-1<=85){C b=31000/(M-Q)-2,a1=ba M+12);a2=m7(i(1,Q-h(aJ,i(8,b-(a1-fX))+1),a1,Q+1,M-1)fU!a2)aK m ck&&!dc)el(dH?4:2)bH eu aL X[dm)],E=D;
aF bA={D};bO(o(bA)<36&&!c8[E]cF){E=c8[E][bG(o(c8[E]))];bA.z(E);}E=D;bO(o(bA)<36&&!cH[E]cF){E=cH[E][bG(o(cH[E]))];bA.z(E);}bc o(bA);A(M<3 a0 C s=J,r=1;aD(Z,bA){s=h(s,bN[Z]);r=i(r,bN[Z]);}C Q=ba M+30000/(fX),F=i(1,s-i(0,Q-(r-s+1))/2),N=ba F+Q-1);F=i(1,N-Q+1);
n8(dP));aD(Z,bA)A(bN[Z]>=F&&bN[Z]<=N)fa[bN[Z]]=1;mO(dE m iO{bc h(24,i(6,J/20)),Q=ba M+28000/(fX),F=Q>=J?1:dm-Q+1),N=ba F+Q-1);eh O;O.f3(dP);fN O.b3(aS(X[cP,bj,a)+aS(bj,X[dt,a)+nI 0.5),G);C G=h(M,o(O)/2);A(G>=2){ee(O,G);n8(dP));ds fa[O[dS]=1;mO(dE;}iN oF(b7,cO,dQ rl bt){
C Q=dP;A(Q<8||Q>180||fw q A(!aW){fN A(aB[cq]>F||a5[cq]<N q af k;k dp fN aL cq;A(k fP q k.g2(cT[D]cQ;}}aF b4(P.X+F,P.X+N+1),b5 x lY(b4,a,rl,b5,l,P.d9,P.dO)q as aX a6;cX(aX,P.X);d(B,Q)aX[F+B]=b5[B];S aT dB x df(aX,hF q eD&&!j7(aT,gV)q P.ez(aX);dq al}bU aF gy(v b7,H a,C rY y J<2)T{
};eh O;O.f3(J-1);bq(G,1,J)A(!(dL[cq]&&dL[iD+1]]))O.b3(nM,G);A(O cF)bq(G,1,J)O.b3(nM,G);C fr=h(rY,o(O));ee(O,fr,n);aF f;f.f3(fr);d(B,fr)f.z(O[dS);T f;}dJ qp{iQ&K;H a,mh;C d1[7]={},rS=0;W f4(C aP,H jH){C hu=C(min_element(d1,d1+aP)-d1);C F=d1[hu];S oI=cr[F],bL=0;
C oO[7],oP[7];bq(B,1,aP){C Z=d1[(hu+1)%aP],a1=J;d(V,aP)A(d1[V]>Z&&d1[V]<a1){a1=d1[V];hu=V m a1==J q oO[B]=Z;oP[B]=a1;bL+=(oI-cr[Z])*(eM[a1]-eM[Z]);oI+=cr[a1]-cr[Z]m jH<=a3*bL||K.du+bL>a8 q gs b;cX(b bD,K.X);bq(B,1,aP)aR(V,oO[B]+1,oP[B])b[++F]=K.X[V]x fE(b bD)q K.ez(b bD);
a=dG(K.ex);al bi oe(C aP,H jH y(++rS&511)==0 dn>=mh)al C G=d1[aP-1],D=K.bj;jH-=aS(D,K.X[dt,a);A(aP>=5&&(aP&1)){H k=jH+aS(D,K.X[d1[0]+1],a);A(k>0.0&&f4(aP,k))T n m aP>=7 q d(B,h(aP<3?12:5,c0[D])){C O=dx[D][B],N=K.bN[O]-1 x N||find(d1,d1+aP,N)!=d1+aP a0 H cE=jH+aS(D,O,a);
A(cE<0 a0 d1[aP]=N;A(oe(aP+1,cE))al}eE}bM rJ(){aA(C G:gy(K,a,160)y b1()>=mh)T;d1[0]=G;oe(1,0.0 b0};bU W qx(b7,H&a,W go,eN)nF q bT X=P.X;t ll=bE){dq en al};S aj;hE N,E,em)cs>N?(E<=a5[b6]):(E>=aB[ab])){jU(P,em,aj)ks iJ){ky T ll();aI go&&N>F&&(E>N?(E<=a5[ab]):(E>=aB[b6]))){
qe(P,F,N,E,aj)ks P.qO(F,N,E)){P.qu(F,N,E,aj);T ll();aI go&&E>N+1&&N>F){S Y,j,G;P.k6(ek;P.k6(N+1,E,Y,j,G);bK+=Y;cS+=j;bL+=G;f0(d9,b6,d9,ab,bK,cS);f0(ab,X[E],b6,dO,bK,cS);f0(dO,n6,bK,cS)ks P.kI(dE&&P.kI(N+1,E)){gI(P.X+F,P.X+N+1);gI(P.X+N+1,P.X+E+1);P.g4(aj,F,E);
P.kR();T ll(b0 eE bi rK(b7 bt,C ay=18 y J<4 q kn,go=(dl>0.35);A(go)P.kR();H en t cy=gy(P,a,16);t hV=bE eN){T qx(P,a,go,F,N,E);};t ca=bs s,C r,W hA)aL X[s],O=X[r];d(V,h(ay,cu[D])){C b=bN[e4[D]c2;l7 b>r?b:b+1))al}d(V,h(ay,c0[O])){C b=bN[dx[O]c2;l7 b<s?b:b-1))T n m hA){
aD(E,cy)l7 E>r?E:E+1))al l7 1)||hV(s,r,J))al}eE};kv{C Z=ab;d(B,h(ay,c0[Z]))pf aC=ca(F+1,M-1,n);bm A(M<F&&B<h(ay,8)){aD(E,cy)A(!aC&&E>=M&&E<F)aC=hV(M,E,F)x aC&&M>1)kx ay,c0[X[M-1]])&&!aC;++V){C b=bN[dx[X[M-1]]c2-1 ph m!aC&&F<J)kx ay,cu[X[F+1]])&&!aC;++V){C b=bN[e4[X[F+1]]c2 ph;
aI aC){cp;bY}}el h(o(cy),18)bH eu ct=cy[e];A(F<1||F>=J a0 C Z=ab;d(B,h(8,c0[Z]))pf{aA(C E=M;E<=J pe bZ E=1;E<=F pe;bX M<F)aA(C b=M;b<F&&!aC;++b)aC=hV(M,b,F);A(aC){cp;bY}}aA(C N=2;N<=J dD N){C O=b6;d(B,h(ay,cu[O]))ej[e4[O]ae;A(M<N-1&&ca(M+1,N-1,g)){cp;bY}}
T fY d8 qd(v b7,eN,C b[3],C av[3],S&bK,S&cS,S&bL){eL=F;dA=N;eH=E;av[0]=bb E];av[1]=P.ab;av[2]=P.b6;A(pZ])m dA>eH){bW(dA,eH);bW(av[1],av[2])m pZ]);}t kT=bs B){T B==eL?av[0]:(B==dA?av[1]:(B==eH?av[2]:P.X aV);};C b2[6]={eL-1,eL,dA-1,dA,eH-1,eH};C d5=(C)(unique(b2,b2+6)-b2);
bK=cS=0;d(e,d5){C G=b2[e];bK+=be[kT(G)][kT(G+1)]-be[cq][iD+1]];cS+=bu[kT(G)][kT(G+1)]-bu[cq][iD+1]];}S e8=P.bl[dA-1]-P.bl[eL],eb=P.cR[dA-1]-P.cR[eL],h4=P.bl[eH-1]-P.bl[dA],by=P.cR[eH-1]-P.cR[dA];t nd=bs r3,C n2,C n3){
T ao[r3]*(eb+by+ax[n2]+ax[n3])+ao[n2]*(by+ax[n3])+ax[n2]*e8+ax[n3]*(e8+h4);};bL=nd(av[0],av[1],av[2])-nd(bb eL],bb dA],bb eH])bR W qN(v b7,v C b[3],v C av[3]y!ck)al t dM=bs c){T c==av[0]?eL:(c==av[1]?dA:(c==av[2]?eH:P.cb));};d(e,3){
aD(c,cH[av[e]])A(dM(c)<=b[e]q aD(c,c8[av[e]])A(dM(c)>=b[e]q}al bi rL(b7 bt,C ay=14 y J<3 q kn;H en aA(C F=1;F<=J dD F){C iW=ab;A(dL[iW]a0 d(qD,h(ay,cu[iW])){C N=bN[e4[iW][qD]]+1;A(N<1||N>J||N==F||N<aB[iW]||N>a5[iW]a0 C hA=b6;A(dL[hA]a0 d(qE,h(ay,cu[hA])){
C E=bN[e4[hA][qE]]+1 cs<1||E>J||E==F||E==N||E<aB[hA]||E>a5[hA]a0 C fM=X[E];A(F<aB[fM]||F>a5[fM]||dL[fM]a0 C b[3],av[3];S aj;qd(P,F,N,E,b,av,aj)ks qN(P,b,av)){bb eL]=av[0];bb dA]=av[1];bb eH]=av[2];P.g4(aj,eL,eH);dq en cp;goto rn;}}}rn:;iN hc(b7 hG l,W g7=g){
kn;H en t iA=bE){eD){dq en}};t kE=bE hD)->W{A(aH)T bL<0;A(ap+bL>a8 q T ap>a8||nP(P,aj,a);}bZ bQ=0;bQ<4 dD bQ){W fK=g;C rj=(aH||g7)?h(J-1,20):h(J-1,6)bZ F=1;F<=J dD F)aL ab x jS){pi=0,aY=0;H aw eF;t iV=bs E y E<1||E>J||E==F||E<aM||E>aG)T;hE F,ko x kE(aj))T;
H K=a*bK hH cS-a3*bL;A(K>aw&&iJ){aw=K;hY=Z;ja=a1;jb=bn;cB=bK;dh=cS;aY=bL;}};d(B,cu[D])ej[e4[D]ae;iV(M<F?M+1:M);}d(B,c0[D])ej[dx[D]ae;iV(M>F?M-1:M)m hY>0){P.lC(hY,ja,jb,cB,dh,aY);iA();fK=cp;ey;}}aA(C d3=(aH||g7?1:2);d3<=rj&&F+d3-1<=J;++d3){C N=F+d3-1,O=b6;
W c6=g;t jh=bs E)->W nF||(E>N?E>fT:E<aM)q hE N,ko x kE(aj)||!iJ q ky iA();al};A(aH||g7){C b5=(J>250&&d3>5)?2:1,h1=ba fT),ib=i(1,aM);bq(G,F,N)h1=h(h1,a5[bj]+N-G);aR(G,N+1,h1)A(G-d3<aB[bj]){h1=G-1;bY aA(C E=N+1;E<=h1&&!c6;E+=b5)c6=jh(E);aR(G,F+1,N)ib=i(ib,aB[bj]-(G-F));
eY(G,F-1,ib)A(G+d3>a5[bj]){ib=G+1;bY aA(C E=F-1;E>=ib&&!c6;E-=b5)c6=jh(E)cc{co<h(cu[D],24)&&!c6;++B)ej[e4[D]ae;c6=jh(M>N?M:fX;}co<h(c0[O],24)&&!c6;++B)ej[dx[O]ae;c6=jh(M<F?M:M-1);aI c6){fK=cp;bY}}kv aL ab,ic=ba aG);aR(N,F+1,ic)A(aB[b6]<=F){S aj;lj(P,ek;A(kE(aj)&&P.lc(dE){
P.lO(ek;iA();fK=cp;D=ab;ic=ba aG)fU!jS&&(!dc||g7||kJ<=0)c3 W aC=rK(P,l,dc?10:(g7?20:14));A(aC){fK=cp;iA();}kJ=aC?0:2;bX kJ>0)--kJ;A((dl>0.45||aH||g7||kL<=0)c3 P.kR();W aC=g;t m6=bE cO y N<=F+1||N>a5[ab]||F<aB[b6]q S aj;nQ(P,ek;A(kE(aj)&&P.kI(dE){P.oC(ek;P.kR();
iA();aC=fK=cp;al}eE}x aH&&dl>0.45){kv aL ab;d(B,h(24,c0[D]))ej[dx[D]ae;A(M>F+1&&m6(F+1,M))aK;A(M<F-1&&m6(M+1,F))bY aI!aC||g7||aH)kv aR(N,F+2,J){A(N>a5[ab])aK;m6(dE;}kL=aC?0:5;bX kL>0)--kL x jS&&(dc||mc||g7||kK<=0)c3 W aC=rL(P,l,(dc||mc)?16:10);A(aC){fK=cp;
iA();}kK=aC?0:5;bX kK>0)--kK x fK)bY T fY;bi rZ(b7,H&a,kp;A(aW){ar v C rM[]={2,3,4,6,8};el(dH?22:10)bH eu{C b5=b8 ba 22),ba dH?160:95)),F;A(am&&e<6&&J>=30){C ay=rM[bG(5)],ri=b8 1,ay-1)*J/ay;F=d0(ri-b5/2+b8-8,8),1,J-b5+1)cc F=dm-b5+1);H fn=(am&&(e&1))?(e%4==1?0.35:1.5)bJ;
A(oF(P,F,F+b5-1,a,fn,l l4 dC{cV je bZ K=1;K<=J;){af k{};C j=K;bO(j<=J&&!k.dv(bb j])&&!dL[bb j]]){k.g2(cT[bb j]]cQ;++j m j-1>=K+1)je.b3(K,j-1);K=(j==K)?K+1:j;}el h(o(je),dH?16:6)bH eu{t[F,N]=je[bG(o(je))];A(dP<8 a0 A(dP>100){F=b8 F,N-80);N=F+80;}
H fn=am?(e%3==0?0.0:(e%3==1?0.35:1.2))bJ;A(oF(P,F,N,a,fn,l l4}iN ra(b7 hG&a,kp;H ac=ap>=bh(0.99)?kO():a3;t pJ=bE v cV&aZ,H bP y aZ bC<2)T;A(lM(P,aZ,a,aH?a3:ac,aH,bP,l)||(!aH&&ap>=bh(0.90)bH&&lM(P,aZ,a,i(a3*4.0,ac*3.5),g,bP,l)l4};C s=1,r=J;A(kW){C Q=0;aA(t[K,j]:n0)A(j-K+1>Q){
Q=j-K+1;s=K;r=j m Q<10 q}C eB=r-s+1,ia=h(eB/3,aW?(dH?120:70):h(40,i(6,ei/2)));A(ia<2 q t dj=bs G){T aS(iD-1],cq,a)+nM;};cV aZ;eh O;t m9=bE eh&b,C G,H bP){ee(b,G);aZ aU ds aZ.b3(b[dS,b[dS);pJ(aZ,bP);};A(am&&!aH){jO O.b3((ao[cq]*(H)iz+ax[cq]*(H)jk)*(1.0+0.05*aN.jW()),G);
eC(cx(O))x hJ)m9(O,h(eB,ia*2),0.5);bm{bc i(4,eB/3);eh K;d(B,M)K.b3(dj(O[dS),O[dS);m9(K,h(M,b8 10,28)),1.0);aI!aH c3 O aU jO O.b3(dj(G)+nI 0.4),G);m9(O,h(eB,ia*2),1.0)m iO{C N=!bG(3)&&eB>=24?2:1;aZ aU aA(C G=s;G+N-1<=r;G+=N+1)aZ.b3(G,G+N-1)bZ B=o(aZ)-1;B>0;
--B)bW(aZ[B],aZ[bG(B+1)]);A(o(aZ)>ia)aZ.gH(ia);pJ(aZ,hJ?1.0 bJ);iN rc(b7 hG&a,kp;t ca=bE v cV&a4 y b1()<l&&rT(P,a4,a,aH,l l4};A(J>=3 c3 C aJ=ba dH?12:10),jd=i(2,aJ/2);cV a4 bZ F=1;F<=J-aJ+1 bH;F+=jd){a4 aU bq(G,F,F+aJ)a4 .b3(G,G);ca(a4)m J>aJ){a4 aU aR(G,J-aJ+1,J)a4 .b3(G,G);
ca(a4);aI J>12 c3 ca(m2(P,1,J,dH?13:12,a,aH,aN,0));ca(m2(P,1,J,12,a,aH,aN,1));t iB=gy(P,a,24);el h(o(iB),dH?10:4)bH eu{aF az={iB[e]};C rR=aW?J:h(120,i(20,ei/2))bZ V=0;V<o(az)&&o(az)<12;++V){d(k,2)aL bb az[V]+k],count=k?cu[D]:c0[D];d(B,h(count,10)){
bc k?P.bN[e4[D]ae:P.bN[dx[D]ae-1;A(M&&M<J&&abs(M-iB[e])<=rR&&find(cx(az),M)==az.fu{az.z(M);bY}aI o(az)<4 a0 eC(cx(az));ca(oN(az.front()+1,az.back(),az));}el(dH?16:8)bH eu{C b5=b8 ba 18),J),F=dm-b5+1);ca(m2(P,F,F+b5-1,dH?b8 11,13):11,a,aH,aN,e%4));}iN it(b7,W aH,kp;
H en A(!jS&&J>=6 bH y rb(P,a,h(l,b1()+(hL)*0.55)l5;A((aW||ei>=60)bH&&rZ(P,a,h(l,b1()+(hL)*0.45)l5 m!dc&&J>=10 bH&&(aW||ei>=20)&&ra(P,aH,a,l l5;A(rc(P,aH,a,l l5;T fY;ak oM(b7 bt,dz&aN){as ag a6,eV[p];cX(ag,P.X);t nR=bs&g8,C&ec,S&E){g8=ec=0;S Y,j;d7 ct=ag[G];
eV[F]=G;g8+=i(0,aB[F]-G)+i(0,G-a5[F]);}bI nJ eV[D]>=eV[O])++ec;kS(ag,aT);};C g8,ec;S E;nR(g8,ec,E);t jF=bs B,C M,S Z){T(Z>a8?(Z-a8)*a3*100.0 bJ)+B*5.0+M*20.0;};H bw=jF(g8,ec,E),ca=b1()bZ B=0;!aO;++B y(B&255)==0 dn>=l)aK;H fb=2.0*pow(2.5e-4,h(cG(b1()-ca)/i(1e-4,l-ca)));
C F=dm),N=dm);A((g8||ec)&&bG(4)){el 8&&F>=aB[ag[F]]&&F<=a5[ag[F]]eu{C G=dm);A(G<aB[ag[G]]||G>a5[ag[G]])F=G;}N=d0(b8 aB[ag[F]],a5[ag[F]]),1,J)m F==N a0 bW(ag[F],ag[N]);C cJ,dM;S ai;nR(cJ,dM,ai);H di=jF(cJ,dM,ai);A(di<=bw||aN.oi()*fb<bw-di){g8=cJ;ec=dM;E=ai;
bw=di x g8&&!ec&&dT&&fE(ag)){P.ez(ag);T;dC bW(ag[F],ag[N]);}ak mP(b7 bt,dz&aN,H jg=cG H h9=cG W aH=g){H ca=b1(),nt=l-ca;A(nt<=0.002||J<=2)T;bT X=P.X,*bN=P.bN;t jy=bs D){T bN[e4[D][aN.pI(cu[D])]];};t gF=bs D){T bN[dx[D][aN.pI(c0[D])]];};H i8,lr;A(aH){i8=i(cG 0.02*a8/i(1,J));
lr=1e-4 cc{H cz=i(ha*0.55,kk*0.7),ho=hp(gV);cL cE;el 350&&cE bC<180 eu ct=dm),D=ab,E;A(cu[D]&&(e&1)){E=jy(D)cs<F)++E;bX c0[D]){E=gF(D)cs>F)--E cc E=b8 aM,aG)cs==F||E<aM||E>aG a0 hE F,ko;H hn=hp(dU+bK,P.dW+cS,ap+bL)-ho;A(hn<-1e-9&&hn>-0.2)cE.z(-hn)m cE bC>=16){
C b=o(cE)/2;ig(cE fV,cE fV+b,cE.fu;cz=cE[b]*0.55;}cz=d0(cz,8e-5,0.04);i8=cz*jg*0.68;lr=h(i8*0.4,i(1.5e-7,cz*0.035*h9));}H kZ=ea,h8=ap>a8?i(50.0,ea*4.0):i(18.0,ea*2.0),fm=b9 md=0.0;t oK=bE){S b=f2+dU;fm=b>0?log((H)b):-30.0;md=b>0?1.0/b bJ;};oK();t g1=bE gW)->H{
A(aH)T-(H)E;H Z=(Y-dU)*md,gA=(md>0.0&&eQ(Z)<0.04)?(fm+Z*(1.0-Z*(0.5-Z/3.0))):gg>0?log((H)gg)):-30.0);H e=kZ+h8*((E-a8)*a3);T gA-a3*E hH j-(e>0.0?0.5*e*e/h8 bJ);};H jA=g1(gV),fb=i8,h1=log(lr/i8),lI=0.0;C hU=0;S aY=ap;as cv a6;A(aH)cX(cv,X);t lt=bE hD)->W{
H hy=g1(dU+bK,P.dW+cS,ap+bL);T hy>=jA||aN.oi()*fb<hy-jA;};t li=bE y aH){jA=-(H)ap;A(ap<aY){aY=ap;cX(cv,X);dC{oK();jA=g1(gV);}dq};t hh=bE eN)nF||(E>N?E>a5[b6]:E<aB[ab]))T;hE N,ko;A(lt(aj)&&iJ){ky li(b0;W fM=!jS;C eU=350,e3=600,j9=860,ne=j9+(dl>0.65?240:(dl>0.35?80:20));
C r2=ne+(fM&&!dc?330:0);S ch=dU;C fL=o(iT);t mE=bE){T pg);};t np=bs D,C&s,C&r){s=aM;r=aG;A(ck){aD(c,c8[D])s=i(s,cb+1);kz r=h(r,cb-1 b0;aF cy=fM?gy(P,dG(dU),44):aF{};aA(aQ B=0;;++B y aH&&ap<=a8)aK x aH&&(B&63)==0){lI+=(ap-a8)*a3;++hU m(B&4095)==0){H dj=b1();
A(dj>=l)aK;H bz=(dj-ca)/nt;fb=i8*exp(h1*bz)x aH&&hU>0){H lH=lI/hU;lI=0.0;hU=0;kZ=d0(kZ+0.35*h8*lH,b9 500.0);A(lH>0.0||(bz>0.88&&ap>a8))h8=h(1e7,h8*(bz>0.88?2.8:1.7));bm A(lH<-0.015)h8=i(8.0,h8*0.82);
jA=g1(gV)m fM&&(B&16383)==0)cy=gy(P,dG(dU),44)x aH&&(B&65535)==0&&llabs(dU-ch)>i(5000LL,(f2+ch)/25)){ch=dU;hb(dG(dU)b0 C Q=bG(r2);A(Q<eU)ct=mE(),D=ab,s,r,E;np(D,s,r);A(s>=r a0 A nD[D])){A nB[D]){E=jy(D)cs<F)++E cc{E=gF(D)cs>F)--E m E<s||E>r)E=b8 s,r)cc{C k=hJ?J:ba i(8,ei/2));
E=b8 i(s,F-k),h(r,F+k));}hh(F,F,E);bX Q<e3)ct,N,E=-1,f=bG(100),K=o(cy)x aW&&!aH&&f>=48){C aC=b8 2,ba 4<<bG(4))),M=dm-aC+1);hh(M,b8 M,M+aC-2),M+aC-1);ey;bX fM&&K&&f<28){C G=cy[bG(h(K,18))],Z=bj x c0[Z]a0 bc gF(Z);A(M>G+1){F=G+1;N=M-1;bX M<G){C b=K>=2&&!hJ?cy[bG(K)]:b8 M,G-1);
F=M;N=(b>=M&&b<G)?b:b8 M,G-1);E=G cc ey;bX K>=3&&f<60){ew bG(100)<70?h(K,18):K,Z=cy[bG(w)],a1=cy[bG(w)];A(Z==a1 a0 A(Z>a1)bW(Z,a1);F=Z+1;N=a1 cc{C Z=bG(100),w=b8 2,i(2,h(J-1,Z<45?5:(Z<78?20:i(2,J/3)))));F=dm-w+1);N=F+w-1;}C D=ab,O=b6 cs<1){A nD[O])){A nB[O]){
bc jy(D);E=M>N?M:M+1 cc{bc gF(O);E=M<F?M:M-1;dC E=(K&&!hJ)?cy[bG(K)]:b8 aM,fT);}hh(F,N,E);bX Q<j9)ct=mE(),D=ab,s,r;np(D,s,r);A(s>=r a0 C N=(!bG(5)&&F<r)?F+1:(nD[D]))?(nB[D])?jy(D)+1:gF(D)-1):b8 s,r));A(N<s||N>r||N==F a0 A(F>N)bW(dE;A(N>a5[ab]||F<aB[b6]a0 S aj;
lj(P,ek;A(lt(aj)&&P.lc(dE){P.lO(ek;li();}bX Q<ne)ct=mE();A(F>=J a0 ew ba a5[ab]);A(w<=F a0 C N=(fM&&dl>0.45&&bG(100)<70&&F>1&&c0[d9])?gF(d9):b8 F+1,hJ?h(w,F+i(4,h(60,ei))):w);A(N<=F||N>w||F<aB[b6]a0 S aj;nQ(P,ek;A(lt(aj)&&P.kI(dE){P.oC(ek;li();dC{
C Z=dm-1)x c0[X[Z]]a0 C a1=gF(X[Z])-1;A(a1==Z||!a1||!c0[X[a1]]a0 C bn=gF(X[a1])-1;A(Z<a1 y bn>a1)hh(Z+1,a1,bn);bm A(bn<Z)hh(bn+1,Z,a1);bX a1<bn&&bn<Z)hh(a1+1,bn,Z);aI aH y ap>aY)P.ez(cv);bX aO&&e1>=bh(0.94))ea=d0(0.5*ea+0.5*kZ,b9 200.0);bm ea*=0.5;ak rH(b7 bt,dz&aN){
eD)T;hc(P,n,f1(l,0.14),n);eD)T;it(P,n,f1(l,0.14),aN,n);eD)T;mP(P,l,aN,cG cG n);eD){dq T m iO hc(P,n,l,n);ak r4(b7,dz&aN,C m3 y J<8||m3<=0)T;A(aW&&dl>0.5&&J>=16&&bG(3)!=0){C eb=b8 2,J/3),by=b8 eb+2,2*J/3),pE=b8 by+2,J-2);as a9 a6;kq;C b=1;
eP(G,eb)l9 aR(G,pE+1,J)l9 aR(G,by+1,pE)l9 aR(G,eb+1,by)l9 S cE,di,ai dB;df(a9,cE,di,ai,a2);A(a2&&ai<=bh(1.04)){P.ez(a9);dq T;}}C lN=0,fL=o(iT);S p1=bh(1.04);el m3*14&&lN<m3 eu{S aj x dc&&!hJ){
C g9=b8 1,h(i(1,J/6),30)),F=dm-g9+1),N=F+g9-1,E=b8 aB[P.ab],a5[P.b6])cs>=F&&E<=N a0 hE N,E,em);A(iJ){jU(P,em,aj);A(ap+bL<=p1){ky dq++lN;}dC ct=pg-1);C D=P.ab,r=ba aG);A(ck)kz A(P.cb-1<r)r=P.cb-1;A(F>=J||dL[D]||r<=F a0 C N=b8 F+1,r);A(dL[P.b6]a0 A(P.lc(dE){
lj(P,ek;A(ap+bL<=p1){P.lO(ek;dq++lN;}}}}ak i3(bT X){ar char bV[1<<16];char*M=bV;d7{A(G>1)*M++ =' ';C O=bj+1,j2=0;char e[8];bO(O){e[j2++]=(char)('0'+O%10);O/=10;}bO(j2)*M++ =e[--j2];}*M++ ='\n';fwrite(bV,1,(size_t)(M-bV),stdout);}dJ gi{gs X;S jT,E=0 dB=g,fJ=g;
bk az=-1;C cg=0;};dJ o1{H fG,qR;};dJ o0{H fG;bT rm;};H nx hQ,C,bM*M){C Q=*(bT)M;T Q==0?-(H)aG*1e6-gb:Q==1?(H)aM*1e6+gb:Q==2?-(H)gb:Q==3?(H)gb:Q==4?-(H)gr[D]:(H)gr[D];}H qa hQ bz,C G,bM*M){v t&E=*(v o1*)M;T(bz<J?aS(bz,D,E.fG)bJ)-E.qR*0.002*gr[D]/J+(aG-G<5?1e-4/i(1,aG-G+1)bJ);
}H qY hQ bz,C,bM*M){v t&E=*(v o0*)M;T((bz<J&&E.rm[bz]==D)?10.0 bJ)+(bz<J?aS(bz,D,E.fG)bJ)-0.0004*(am?(H)gr[D]:0.5*(aM+aG))/J;}H qb hQ,C,bM*M){T-gr[D]+((dz*)M)->jW()*100.0;ak lB(fs,bT F,C cg){gi K;cX(K.X bD,F);K.cg=cg;df(K.X bD,l0,K.a2)x K.a2)T;K.fJ=K.dT;A(K.fJ){
K.az=e6(l0);jl(K.X bD,l0);}aE.z(cn(K))bR W qQ(v gi&F,v gi&N){T F.fJ!=N.fJ?F.fJ>N.fJ:(F.fJ?F.az>N.az:F.E<N.E);ak mZ(fs){bq(B,1,o(aE)){gi G=cn(aE aV;C V=B;bO(V>0&&qQ(G,aE[V-1])){aE[V]=cn(aE[V-1]);--V;}aE[V]=cn(G);}ak og(fs,bT a9,dQ l,C cg,C fh,W qB){S aT dB;
df(a9,hF;A(a2){gX,cg);T;}as aX a6,bQ[p],dM[p];A(ck){H ac=am?(qB?a3*3.0:a3)bJ;d(k,2){cX(aX,a9);d7 bQ[aX[G]]=G;C K=k?-1:1;at aL ef[k?J-1-B:B],Q=k?J+1:0,M=bQ[D];aD(c,(k?cH[D]:c8[D]))Q=k?h(Q,bQ[c]):i(Q,bQ[c]);A(k?(M>Q):(M<Q)){C N=Q,f=k?i(1,aM):ba aG);H aw eF;
S ed=0,cm=0 bZ b=M+K;k?(b>=f):(b<=f);b+=K){C c=aX[b];ed+=ao[c];cm+=ax[c];A(k?(b<=Q):(b>=Q)){C Z=k?aX[b-1]:c,a1=k?c:aX[b+1];S bL=k?(ad*cm-au*ed):(au*ed-ad*cm);H bf=aS(Z,D,a)+aS(D,a1,a)-aS(Z,a1,a)-ac*bL;A(bf>aw){aw=bf;N=b;}}}aA(C G=M;G!=N;G+=K){aX[G]=aX[G+K];
bQ[aX[G]]=G;}aX[N]=D;bQ[D]=N;}}df(aX,hF;A(a2 y E>a8&&am)k2(aX);lB(aE,aX,cg)fU fh>0){fj(dM,dM+J,-1);bq(G,1,J)A(!eg[a9[G]][a9[dt])dM[a9[G]]=a9[dt;o0 hj{a,dM};A(j8(aX,n,qY,&hj,fh,l))lB(aE,aX,cg b0 bU S mN(fs,v aF&fc,H a,C cg bt,cL*rt fS,cL*ru fS y fw)T-1;
aF jw x lY(fc,a,b9 jw,l,-1,-1,rt,ru))T-1;S Y=0;co+1<J;++B)Y+=be[jw ae[jw[c1];as a9 a6;kq;at a9[c1=jw[B];A(aW){lV(a9);gX,cg);A(dl>0.7){gI(a9+1,a9+J+1);lV(a9);gX,cg+100);dC og(aE,a9,a,l,cg,40,g);T Y;ak q0(fs,v cw&hr,dQ l,C cg,H fn y fw)T;as a9 a6;kq;bc 1;fz Y:hr){
aF K;C j=M>1?a9[M-1]:-1;A(o(Y)<=1||!lY(Y,a,fn,K,l,j,-1))K=Y;aD(D,K)a9[M++]=D m M==J+1)og(aE,a9,a,l,cg,(!gE||!ck)?32:0,n);ak pH(fs,dQ l,v cL&c4,v cL&d2){W nX=(o(c4)>=J&&o(d2)>=J);ar W dd[p];C hy=0;at{dd[B]=((ax[B]*jk+ao[B]*iz)*a3<0.02);hy+=dd[B];}cL oH=c4,nZ=d2;
t k3=bE cw gv,H ac,C cg,H fn,W rW=g y!nX||gv bC<2||fw)T;as i9[p];S cC[32],bo[32],bl[32],cm[32];H pz[32],ht[32],e8[32],h4[32]bZ c5=0;c5<4 dD c5){C bx=o(gv);A(bx<2||bx>32)aK;d(E,bx){cC[E]=bo[E]=0;aD(D,gv[E]){i9[D]=E;cC[E]+=ad;bo[E]+=au;}}bl[0]=cm[bx-1]=0;
bq(E,1,bx)bl[E]=bl[E-1]+cC[E-1];eY(E,bx-2,0)cm[E]=cm[E+1]+bo[E+1];W kA=(c5==0&&hy>0&&hy<J/2);cw p8(bx);C c6=0;bI{d(E,bx)hK=ht[E]=e8[E]=h4[E]eF;gZ A(O!=D&&(!kA||!dd[O])){C E=i9[O];H hC=aS(O,D,a)+oH[O],kj=aS(D,O,a)+nZ[O];A(hC>hK){ht[E]=hK;hK=hC;bX hC>ht[E])ht[E]=hC;
A(kj>e8[E]){h4[E]=e8[E];e8[E]=kj;bX kj>h4[E])h4[E]=kj;}C aY=i9[D];H aw eF;d(E,bx)A(hK>-1e29){S rq=cC[E]-(i9[D]==E?ad:0),X=bo[E]-(i9[D]==E?au:0);H qs=(rW&&ht[E]>-1e29)?(0.5*(hK+ht[E]+e8[E]+h4[E])):(hK+e8[E]);H bf=qs-ac*a3*(au*(bl[E]+(rq>>1))+ad*(cm[E]+(X>>1)));
A(bf>aw){aw=bf;aY=E;}}c6+=(aY!=i9[D]);p8[aY]fQ}gv aU aA(t&Y:p8)A(!Y cF)gv.z(cn(Y))x c6)aK m gv bC>=2)hR gv,a,l,cg,fn);};cw a4;co<J;){C V=B+1;bO(V<J&&ao[bg ae*ax[bg c2==ao[bg c2*ax[bg ae)++V;a4 .b3(bg+B,bg+V);B=V m a4 bC>=2&&a4 bC<=32){hR a4,a,l,31,0.0);
A(a4 bC<=16 y nX c3 C K=J+1;cL Q(K*K,0.0),hl,hm;aF f;at{Q[B*K+B]=1e18;d(V,J)A(B!=V)Q[V*K+B]=-aS(B,V,a);}Q[J*K+J]=1e18;A(jK(K,K,Q,f,l,&hl,&hm))at{oH[iG c4[B]+hm aV;nZ[iG d2[B]+hl aV;}}k3(a4,cG 30,b9 g);k3(a4,cG 130,b9 n b0 aA(C ay:{2,3,4,6,8,12,16})A(ay*3<=J c3 cw cB;
d(B,ay)cB.b3(bg+B*J/ay,bg+(B+1)*J/ay);hR cB,a,l,32+ay,0.25);A(ay<=3 bH)hR cB,a,l,160+ay,1.8);A((ay==2&&iw<bh(0.75))||(ay>=3&&ay<=8)){k3(cB,cG 140+ay,0.35,g);A(ay<=6)k3(cB,2.2,150+ay,0.6,g)m ay==8)aA(C a7=0;a7<3 dD a7){H db=(a7==0?0.005:(a7==1?0.02:0.06))*a8;
cw gT;co<J;){aF Y;S nV=0,nW=0,ip=0;bO(B<J)aL bg[B];S gR=ad*nW-au*nV x Y cF&&ip+gR>db)aK;ip+=gR;nV+=ad;nW+=au;Y fQ++B;}gT.z(cn(Y))m gT bC>=2&&gT bC<=40)hR gT,a,l,170+a7,0.4 b0 ak r5(fs,H&a bt){aF fc(J);iota(cx(fc),0);cL c4,d2,ji,jj;S gx=mN(aE,fc,a,20,l,&c4,&d2);
A(gx>=0&&a*(f2+gx)<0.94 c3 H s=a,r=h(a*25.0,dG(gx));bk c9=aO?cW:-1.0L;co<(aW?7:4)&&r>s*(aW?1.015:1.05)bH;++B){H Q=iE;S Y=mN(aE,fc,Q,29,l,&ji,&jj);A(Y<0)aK;(Q*gg)<1.0?s:r)=Q eK&&cW>c9){c9=cW;c4=ji;d2=jj;}}a=iE;A(aW bH&&mN(aE,fc,a,29,l,&ji,&jj)>=0){c4=cn(ji);
d2=cn(jj);aI aW&&am&&J>=20)pH(aE,a,l,c4,d2)x aW c3 t iV=bE v cw&hr,C jg y hr bC<2||fw)T;bc 1,bP=0;fz Y:hr){C K=o(Y),r=M+K-1;bP=i(bP,K);aD(D,Y)A(aM>r||aG<M)T;M=r+1 m M!=J+1||bP<4)T;hR hr,a,l,jg,am?0.25 bJ);A(am&&bP>=24 c3 cw a4;W b5=g;fz Y:hr){C K=o(Y);W ma=(K>=24);
A(ma&&ck){af k{};aD(D,Y)k.g2(cT[D]cQ;aD(D,Y)A(k fP){ma=g;aK;aI!ma){a4 .z(Y);ey;}b5=n;t F=Y;eC(F bD,F bD+K,iS);a4 .b3(F fV,F fV+K/2);a4 .b3(F fV+K/2,F.fu m b5)hR a4,a,l,jg+2,0.35 b0;C nY=0 x gE){as fH a6,fI a6;dg(fH eJ(C)fR;dg(fI eJ(C)fR;at{++fH[aB ae;++fI[a5 ae;
}d7{fH[G]+=fH[cP;fI[G]+=fI[cP;}cw jI;C ec=0;d7 A(fH[G]==G&&fI[G]==G){aF N;at A(aB[B]>ec&&a5[B]<=G)N.z(B);jI.z(cn(N));ec=G m jI bC>=2&&jI bC<=40){nY=o(jI);iV(jI,50);aI ck c3 C Q=*max_element(g6,g6+J);A(Q>=1&&Q<=30&&Q+1!=nY){cw fm(Q+1);at fm[g6 ae.z(B);iV(fm,56);
aI am&&J>=20&&j3<=J&&gE&&!cl bH)pH(aE,a,f1(l,0.22),c4,d2 b0 W i2(bT h6,bT hz,H a);bU bM r6(fs,H a,W c5,dz&aN){as a9 a6,eT a6;H l=dR*0.56,eZ<=64?h(0.95,dI*0.25):h(1.32,dI*0.34));W qW=(!aW&&(c5||(am&&eZ<=64)))||(aW&&c5&&am);A(qW c3 H cv=aO?ep:a,mg=0.02;S jT,E=0;
W kg=g;C qM=i(512,96000000/i(1,J*36));t hW=bE H gP,H ac,C qL,W gz,C rU,H rf,C qt,W ff,C*pD fS y fw q W D=g;H ns=0.0 x lF(gP,2.0e-6,ac,h(qL,qM),gz,a9,aT,l,&D,rf,qt,ff,&ns)q mg=i(0.008,ns)cs>a8&&am){k2(a9)dB;df(a9,hF;}gX,rU);kg=D;A(pD)cX(pD,a9);al};A(eZ<=64){
C gl=d0(450000/i(1,J*i(8,eZ)),220,900);H ml=(c5&&am)?0.5 bJ,mp=am?a3 bJ;C j6=c5?2:0;t kC=bE H F){T c5?F bJ;};W f8=hW(kC(cv),mp,gl,n,70,ml,c5?1:0,g,eT);H gp=mg eK)cv=ep;C fe=gl x kg c3 fe=d0((C)(gl*((hL)*0.45/gp)),gl+120,eZ<=40?18000:4000);
f8=hW(kC(cv),mp,fe,n,71,ml,j6,g,eT)||f8 eK)cv=ep m f8&&kg&&dT c3 H kD=dG(Y);W qC=(a8==eW);co<(c5?3:1)bH;++B y!hW(kC(kD),a3,i(3000,fe),qC,73+B,b9 0,g)||!kg||E>a8)aK x c5){i4=n;bY H cU=dG(Y);A(eQ(cU-kD)<=kD*1e-7){i4=n;bY kD=cU;
aI!i4 c3 C la=d0((C)(gl*((hL)*0.85/gp)),220,h(fe,2400));A(hW(kC(cv),mp,la,n,72,ml,j6,n)&&f8)i2(eT,a9,cv);A(am&&c5 c3 gd a3*3.0,h(1100,gl*2),n,76,cG 2,g)eK&&e1>=bh(0.96)bH)gd a3*10.0,h(900,gl*2),n,77,cG 2,g);}dC{H qc=l;l=f1(l,0.52);W p2=!aW&&hW(a,b9 1400,n,78,b9-1,g);
l=qc;C gw=aW?180:(cl?320:(eZ<=120?640:380));H rB=mV>bh(0.95)?5.0:(mV>bh(0.85)?2.0:1.0);H jo=am?(cl?a3*rB:a3)bJ,re=am?(cl?0.0:0.75)bJ;bk cZ=aO?cW:-1.0L;W f8=gd jo,gw,n,70,re,cl?0:1,g,eT);H gp=mg;S p0=E;
W rX=f8&&cZ>0.0L&&(aW?(E>a8||e6(aT)<cZ*0.992L):((!cl||p2)&&dT&&e6(aT)<cZ*0.975L))eK)cv=ep x rX c3 H f=hL;C nw=(C)(gw*(f*0.45/gp)),ie=(C)(gw*(f*0.80/gp)),fe=gw,j6=cl?0:2;H p7=cl?((!f8||p0>a8)?jo*1.8:i(a3,jo*(p0<bh(0.995)?0.65:0.80))):jo;H p6=am?(cl?0.0:1.0)bJ;
A(nw>=gw+60||(cl&&ie>=220)){fe=d0(nw,h(ie,cl?220:gw+60),h(ie,cl?1400:2200));f8=gd p7,fe,n,71,p6,j6,g,eT)||f8 eK)cv=ep;}H gG=hL;A(gG>=gp*0.40){C la=d0((C)(gw*(gG*0.85/gp)),180,h(fe,cl?1100:1600));
A(gd p7,la,n,72,p6,j6,n)&&f8)i2(eT,a9,cv)m am&&!cl&&aO&&e1>=bh(0.96)bH)gd a3*3.5,h(1000,fe),n,76,cG 2,g);A(dc&&aO&&am&&!p2){l=dR*0.64,1.05)dB=gd 2*a3,800,n,79,cG 2,n,eT);A(gd 2*a3,720,n,79,cG 2,g)&&a2)i2(eT,a9,cv b0 aI aE cF){gi K;K.X[0]=K.X[J+1]=J;at K.X[c1=ef[B];
df(K.X bD,l0,K.a2);aE.z(cn(K));}mZ(aE)x aO){oT(n,dR*0.52,0.15));ld();A(ck)nk(dR*0.56,0.12));H fp=dR*0.62,0.22)bZ b=0;b<3 dn<fp;++b){C Q=b==0?4:(b==1?2:5);A(j8(a9,b<2,nx,&Q,128,fp))gX,80+b);}mZ(aE)bZ f=0;!aO dn<dI*0.90;++f){C hu=h(f,o(aE)-1);
l3 aE[hu].X bD)x aE[hu].a2)oM(P,dR*0.94,0.6),aN);bm{rH(P,dR*0.90,0.45),aN);eD&&fE(P.X))aK;A(f>=2&&!aO)oM(P,dR*0.94,0.6),aN)m f>=6&&!aO dn<dI*0.88&&j8(a9,n,qb,&aN,32,dR*0.90,0.08))){gX,85+f);mZ(aE)fU aO&&am&&e1>=bh(0.988)){H aw=b9 ho=hp(fZ,lU,0);fz aa:aE)A(!aa.fJ&&aa.a2&&aa.E>e1){
H nl=(aa.E-e1)*a3,hn=hp(aa.Y,aa.j,0)-ho;A(nl>1e-4&&hn>0.0)aw=i(aw,hn/nl);}ea=d0(aw-cG b9 40.0);A(e1>=bh(0.995))ea=i(ea,3.0);}bi i2(bT h6,bT hz,H a){as g5 a6,lK[p][2],fB[p][2],a9 a6;ar S cB[p][2],dh[p][2],aY[p][2];ar int8_t pF[p][2],bA[p];C Q=0,k=0;g5[0]=0;
aQ pS=0,pT=0,hf=0,oo=0;d7{pS^=kl[h6[G]];pT^=kl[hz[G]];hf+=n4[h6[G]];oo+=n4[hz[G]];A(pS==pT&&hf==oo)g5[++Q]=G m Q<2 q S pP=i6;d(B,Q){C s=g5[B]+1,r=g5[c1;jO A(h6[G]!=hz[G]){++k;bY d(E,2){bT b=E?hz:h6;S Z=pP,aa=0,jT;jO aL b[G];aa+=au*Z+i7[D]*ad;Z+=ad;A(G<r){
Y+=be[D][b[dt];j+=bu[D][b[dt];}}cB[eG=Y;dh[eG=j;aY[eG=aa;lK[eG=b[s];fB[eG=b[r];}jO pP+=ao[h6[G]]m k<2 q kq;W fY=g;bk c9=aO?cW:-1.0L;t mI=bE H ac,S&c7,W&e9)->W{t iy=bs B,C E){T a*cB[eG hH dh[eG-ac*aY[eG;};H aq[2]={iy(0,0),iy(0,1)};bq(B,1,Q){H b4[2];d(E,2){
H iY=aq[0]+aS(fB[B-1][0],lK[eG,a),iZ=aq[1]+aS(fB[B-1][1],lK[eG,a);pF[eG=iZ>iY;b4[E]=i(iY,iZ)+iy(B,E);}aq[0]=b4[0];aq[1]=b4[1];}C E=aq[1]>aq[0],dy=0;eY(B,Q-1,0){bA[B]=(int8_t)E;dy|=1<<E;A(B)E=pF[eG m dy!=3){c7=0;e9=g;eE}
d(B,Q)hw(a9+g5[B]+1,(bA[B]?hz:h6)+g5[B]+1,g0(C)*(g5[c1-g5 aV);S Y,j dB;df(a9,Y,j,c7,a2);e9=a2&&c7<=a8;A(e9){jl(a9,Y,j,c7);bk M=e6(Y,j,c7);A(M>c9){c9=M;cp;}}T a2;};S c7=0;W e9=g;A(mI(a3,c7,e9)&&!e9&&c7>a8){H s=a3,r=a3*2.5 bZ K=0;K<10&&!e9;++K){mI(r,c7,e9)x e9){
s=r;r*=3.0;aI e9)d(K,6){H h2=iE;mI(h2,c7,e9);(e9?r:s)=h2;}}T fY;ak rG(C jv bt){gs of=lA,d4,s,r,oc;C ob=jv<2?13:22;W iq=jv&1;d7 aL of[G];oc[D]=iq?J+1-G:G;s[D]=aM;r[D]=aG;aM=i(aM,G-ob);aG=h(aG,G+ob);}S aT;H gP=ep;
H ac=iq&&e1>bh(0.99)?h(kO(),5*a3):a3 dB=lF(gP,2e-6,ac,jv<2?480:300,g,d4 bD,aT,l,nullptr,b9 0,iq,nullptr,oc bD,ha*(jv<2?0.12:0.23));bI{aM=s[D];aG=r[D]m a2)i2(d4 bD,of bD,gP);ak rA(fs,H a,W c5,dz&aN y c5)hb(aO?ep:a);C cz=(!aE cF&&aE[0].fJ)?aE[0].cg:0;br<gs>gL eK)gL.z(lA);
fz aa:aE y!aa.fJ&&aO)ey dB=n;fz K:gL){C k=0;d7 k+=(K[G]!=aa.bj);A(k<i(4,J/10)){a2=g;aK;aI a2){gL.z(aa.X);A(gL bC>=4)aK;aI gL cF)gL.z(aE[0].X);br<pair<bk,gs>>bp;t k4=bE v b7 y ap>a8)T;H F=dG(dU);fz j:bp)i2(P.X,j.dY bD,F);bk az=e6(gV);C h2=i(6,J/15),fH=-1,bv=J+1,fD=-1;
d(B,o(bp)){C k=0;d7 k+=(bp[dS[G]!=cq);A(k<bv){bv=k;fH=B m fD<0||bp[B].cY<bp[fD].cY)fD=B;}t dy=bE){gs Z;cX(Z bD,P.X);T make_pair(az,Z);};A(bv<h2 y fH>=0&&az>bp[fH].cY+1e-12L)bp[fH]=dy();bX o(bp)<6)bp.z(dy());bm A(fD>=0&&az>bp[fD].cY+1e-12L)bp[fD]=dy();};H l=dR*0.54,0.24);
co<o(gL)bH;++B){H K=f1(l,B?0.045:0.12);l3 gL[B]bD);eD){hc(P,g,b1()+(K-b1())*0.55,g);it(P,g,K,aN,g);k4(P);aI aO&&c5)hb(ep);W lP=((cz>=20&&cz<60)||(cz>=120&&cz<180))&&aW&&!am&&dl<=0.70;W mR=(eW>=bh(0.997))||(i5>J/2)eK&&((!lP&&!dc&&!mR)||dl>0.65)dn<dI*0.72){
W aC=(dl>0.65);H D=aC?h(0.56,(dI-b1())*0.34):h(0.85,(dI-b1())*0.37);A(D>0.04){l3 dF);mP(P,b1()+D,aN,aC?0.65:0.55,aC?0.15:0.30);A(ap>a8&&ap<=bh(1.04)){k2(P.X);P.mJ();}eD dn<dI-0.05){hc(P,g,dR-0.04,0.08),g);
k4(P)m c5)hb(ep b0 H os=(lP||mR)?0.06:(dc?0.16:0.22),cf=(lP||mR)?0.12:(dc?0.28:0.45);l=dI-0.01;iQ ag;hS aO?dF:aE[0].X bD);S fm=fZ;bk ka=cW;C a4=0,eA=0;H m8[]={0.30,0.70,1.35};C j2[]={0,3,7};bO(iO{++eA;A(c5&&aO&&J>=40 dn+0.14<l y!aW&&eZ>25&&eA%4==2&&eA<16)rG(eA/4,f1(l,0.26));
A(ei>=50&&eA%5==1&&eA<18&&(aW||eA>1)){hS dF);qp{ag,ep,f1(l,0.065)}.rJ(b0 H gA=hL;A(gA<0.012)aK;H K=h(0.24,gA),iv=b1()+K;A(a4>=2&&eA%3==2&&bp bC>=2){aF Y;d(B,o(bp))A(!aO||bp[B].cY>=cW*0.985L)Y.z(B);A(Y bC>=2)hS bp[Y[bG(o(Y))]].dY bD);bm A(aO)hS dF);bX aO)hS dF);
C G=(eA-1)%3,bQ=j2[G]+(a4>=3?h(10,a4):0);A(bQ>0&&eA>1)r4(ag,aN,h(bQ,i(4,h(20,J/8))));H gq=(a4>=3&&eA%3==0)?i(cf,0.42):cf;bk fp=cW;A(gq>0.04)mP(ag,b1()+K*gq,aN,m8[G],0.25);W oJ=aO&&cW>fp+1e-12L;fp=cW;A(ag.du>a8&&ag.du<=bh(1.04)){k2(ag.X);ag.mJ()m ag.du<=a8 dn<iv){
hc(ag,g,b1()+(iv-b1())*0.50,a4>=2||eA==1);it(ag,g,iv,aN,n);k4(ag);bX aO dn<iv){hS dF);it(ag,g,iv,aN,n);k4(ag);}W hC=aO&&cW>fp+1e-12L;A(oJ||(gq>=0.12&&hC&&bQ>0))cf=h(0.65,cf*1.25+0.06);bm A(gq>0.04)cf=i(os,cf*0.78);A(hC&&!oJ&&!bQ)cf=i(os,cf*0.88)eK&&cW>ka+1e-12L){
ka=cW;a4=0;A(c5&&llabs(fZ-fm)>i(2000LL,(f2+fm)/50)){fm=fZ;hb(ep);dC{++a4 eK c3 hS dF);hc(ag,g,f1(l,0.05),a4%2==0);it(ag,g,f1(l,0.06),aN,n);A(cW>ka+1e-12L){ka=cW;a4=0;aI a4>=8)a4=0;}}as a9 a6;A(aW&&aO){cX(a9,dF);lV(a9);fE(a9)m aO){S aT dB x df(dF,hF){aO=g;
fz aa:aE)A(fE(aa.X bD))bY}}}C main(){using namespace rP;o3=lo::now();ar qo eO;J=(C)er;A(J<=0)T 0;i6=er;a8=er;hT=(J+63)>>6;a3=1.0/a8;at{o5[B]=eO.mn();ao[B]=er;ax[B]=er;i7[B]=er;f2+=o5[B];ln+=ax[B]*i6+i7[B]*ao[B];jk+=ao[B];iz+=ax[B];}ls=f2+100000LL*(J-1);at d(V,J)be[es=eO.mn();
at d(V,J)bu[es=(f5)eO.mn();j3=(C)er;mA.gH(j3);d(B,j3)aL(C)er-1,O=(C)er-1;mA[B]={D,O};cH[jN;c8[O]fQ}at{mx[B]=aB[B]=(C)er;my[B]=a5[B]=(C)er m J==1){C M[3]={1,0,1};i3(M);T 0 m J==2){C eb[4]={2,0,1,2},by[4]={2,1,0,2};fE(eb);fE(by);i3(aO?dF:eb);T 0;}
dz aN(0x2291A20261217ULL^(aQ)(J*1000003+j3)^(aQ)a8);at{kl[B]=aN.kc();n4[B]=aN.kc();}iota(bg,bg+J,0);eC(bg,bg+J,iS);S mL=0;{S hj=i6,od=i6;iw=0;at aL bg[B],O=bg[J-1-B];gb=B;iw+=au*hj+i7[D]*ad;hj+=ad;mL+=gc*od+i7[O]*fy;od+=fy;}}am=((mL-iw)*a3>0.002)||(mL>a8);
oT(g,h(dI*0.08,0.25));ld();S oR=0;at oR+=a5[B]-aB[B]+1;ei=(C)(oR/J);mc=(ei<=i(12,J/5));eZ=0;d7{C E=0;at A(aB[B]<=G&&a5[B]>=G)++E;eZ=i(eZ,E);}gE=n;co<J&&gE;++B)A(mx[B]>1||my[B]<J)gE=g;aW=!ck&&gE;H ow=1.0/i(cG(H)(f2+50000LL*(J-1)));{H om=0,on=0,op=0,f7=1e30,bP eF;
C cM=0,jd=J>200?2:1;co<J;B+=jd)aA(C V=B+1;V<J;V+=jd){H F=aS(B,V,ow),N=aS(V,B,ow);om+=F+N;on+=F*F+N*N;op+=eQ(F-N);f7=h({f7,F,N});bP=i({bP,F,N});cM+=2 m cM){H Q=om/cM,k9=sqrt(i(b9 on/cM-Q*Q));kk=k9>1e-12?k9:(bP-f7);dl=k9>1e-12?d0(1.0-(op/(cM/2))/(1.5*k9),b9 1.0)bJ;
}}W fi=(kk>1e-12)x fi){co<J&&!fi;++B)d(V,J)A(B!=V&&(be[es||bu[es)){fi=n;aK;aI J<=18||eZ<=14){rQ(qi,h(dI*0.50,1.5))eK&&i4){i3(dF);T 0;aI ck)nk(dR*0.20,0.35));bm at gr[B]=hX[B];br<gi>aE;C a9 a6;H l=dR*0.22,0.30);hw(gj,ck?ef bD:bg,g0(C)*J);S aY=1LL<<62;
d(B,6)A((B<4||ck)&&(B<2||iO&&j8(a9,!(B&1),nx,&B,B<2?0:64,l)){gX,B+1)x aE cF&&aE.back().E<aY){aY=aE.back().E;hw(gj,a9+1,g0(C)*J);aI!aW&&am)nc();A(fi)qP();S gD=0;at{kX Q=0;d(V,J)A(!eg[es)Q=i(Q,be[es);gD+=Q;}H a=dG(gD);A(fi){hb(a);H qS[]={b9 0.25,cG 4.0,16.0}
;co<(am?5:2)dn<dI*0.22;++B){o1 E{a,qS[B]};A(j8(a9,n,qa,&E,32,dI*0.25))gX,10+B);aI!fi&&aO&&e1<=eW){i3(dF);T 0;}l=dR*0.30,0.50);A(fi bH)r5(aE,a,l);r6(aE,a,fi,aN)eK&&i4){i3(dF);T 0;}rA(aE,a,fi,aN);i3(aO?dF:aE[0].X bD);T 0;}
