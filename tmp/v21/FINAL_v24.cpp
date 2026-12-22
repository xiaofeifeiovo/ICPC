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
#define bC __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bC __attribute__((noinline))
#else
#define bC
#endif
#define A int
#define C if
#define H double
#define T return
#define j false
#define V bool
#define m true
#define o const
#define a4 for
#define n min
#define k max
#define aU void
#define y auto
#define aa static
#define a2 push_back
#define cO inline
#define aS break
#define b5 else
#define a9 continue
#define nJ clear
#define q1 size
#define q2 data
#define bt vector
#define bF while
#define iA long
#define gU sizeof
#define bi swap
#define bj emplace_back
#define nK begin
#define q3 empty
#define fj second
#define cr memset
#define eS reserve
#define q5 move
#define cf struct
#define hK sqrt
#define d8 clamp
#define dL int16_t
#define eo fabs
#define ek sort
#define g9 __builtin_popcountll
#define fq first
#define fy reverse
#define gy resize
#define hh memcpy
#define iT nth_element
#define l8 rotate
#define iO uint8_t
#define k9 __builtin_ctz
#define kA __builtin_ctzll
#define jk constexpr
#define c(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define a6(i,v) for(int i:v)
#define f2(i,n) for(int i=1;i<=(n);++i)
#define c7(i,a,b) for(int i=(a);i<(b);++i)
#define dT(v) v.begin(),v.end()
#define dh(i,a,b) for(int i=(a);i>=(b);--i)
#define aF &&ad()<p
#define bN bU,cW,bh
#define cJ A D,A N
#define ai i,l,F
#define bY c(B,J)
#define a3 [q+1]
#define t )T j;
#define am c(E,J)
#define cj a4(A B=0;B
#define dD a,a5,ag
#define dl T j;
#define dX g=cV(Q.cU);
#define bu E][K]
#define aB [q+2]
#define eK C(Q.c0<=aE
#define bM S[G]
#define ep ;a;a&=a-1)
#define ar ;}cO
#define dm aR(G,D,N)
#define bS =-1e30;
#define ch std::q5
#define ac aN[E]
#define be .q1()
#define aw ;}bC aU
#define aL a8[E]
#define cx af.q4(
#define fV c(Y,hE)a4(aV
#define ah .nJ();
#define aZ aG[E]
#define ko o A*S=Q.S,*al=Q.al;V dG=j
#define ci S[D-1]
#define dn [E][G]
#define as aC[E]
#define eq a4(A Z=0;Z<
#define bT .Y[Y]
#define cg S[N+1]
#define bd [&](A
#define aY {A E=
#define bX .q2()
#define aT T m;
#define dC f2(G,J)
#define hx X bU,X cW,X bh
#define r ;}C(
#define b1 S[D]
#define fU bt<gX>&aJ
#define eM {A M=al
#define h7 X i,X l,X F
#define jH ac*aC[K]-aN[K]*as
#define ab }}C(
#define eN jQ.q6()
#define n4 E]bT;P;P&=P-1){A K=ga(Y,P)
#define n5 aR(K,0,J)C(a1(E,K)){H Y=fF
#define kw a4(A D=1;D<J aF;++D)
#define bA :0.0
#define cm al[Y]
#define bZ [G+1]
#define bB ;a4(A
#define ba S[N]
#define aj [B]]
#define bf [G-1]
#define bJ aa A
#define aM =0.0
#define dt .da(E);
#define dE N-D+1
#define bg hF&Q
#define bw b5 C(
#define hz a6(K,df[E])
#define d0 F<=aE
#define d1 hG(fk
#define gH l6(aJ,aA
#define fa c(K,J)C(
#define fW ,i,l);eQ
#define er =nullptr
#define h6 X ai;V a1;
#define bI }bC V
#define fX *(J+2))
#define fY cE.nK()
#define mz X&i,X&l,X&G){o A*S=O.S
#define n0 aR(G,N+1,F)C(G-gY<aG[bM
#define kr aR(G,aG[E],a8[E])
#define n1 a6(K,(cY?bE[E]:bD[E]))
#define n2 ,F,dD);X bN;l9(Q,dD,bN)
#define es .a2(E);
#define bv dG=m
#define eL cx 1,J
#define n3 ,H p,gW&af,V cs){V dG=j
#define cK .q3()
#define dr D][N]
#define et ad()>=p
#define ks X&fl,X&jT,X&bk
#define kt S+D,S+N+1
#define ku ;C(nN(Q,bN,g)&&
#define kv ;C(aI)c9=cV(eR)
#define fZ |=1ULL<<
#define cl ,hE)
#define ds B][W]
#define hy hK(x*a0)
#define mx cC+=Y;cP+=Y*Y;++dH;}
#define jG {C(ad()>nM)T
#define kp a6(Y,bE[S[G]])
#define dp H g,H
#define kq qB(Q,D,N,f4,g
#define cy ,0,gU
#define cz f[1]
#define dq B][F]
#define ck Q.c0
#define my S[F+1],S[F],S[F+1]
#define i3 aR(E,0,J)
#define cL iA H
#define nA jS(o A*hL,o A*iG,H g)
#define eO ;using
#define fd end())
#define nB =-Y;f3=k(f3,eo(Y))
#define nC ;bF(F>='0'&&F<='9'){
#define w ;C(!
#define dz iB[G]
#define fe B].fj
#define ff ai,a1)
#define i4 aK((H)c0
#define d2 B+1]
#define nD cX[E].dY(dI[K]cl)
#define fg dI[K]
#define h8 ,cF,b4)
#define l1 C(F<1||F>J||
#define b2 [B])
#define d3 aF;++
#define bl aS;}
#define fh .dZ(E)
#define d4 o y&
#define l2 O.i,O.l,O.F
#define jN A dD;qA(D,
#define z ){C(
#define pl (cQ>x&&cQ<a0)?cQ:((x>0.0&&a0<1e8)
#define eu A E,A
#define ky dI[E].dZ(K)
#define bx [W]]
#define dw f[0]
#define jJ ;aR(G,h,e)
#define gK F=hH()
#define i1 .dZ(Y)&&
#define kz a4(A W=0;W<n(
#define l0 >1?1.0/hK((H
#define gL c(B,G)
#define i2 &&ad()<fk
#define ph hK(1.0+k(hr,dP>0.85?6.0 bA))):0.02;
#define n6 bT ep jR(ga(Y,a));
#define jK ].dY(d5 cl
#define n7 X i=0,l=0,F=0;V
#define n8 aA[0]=aA[J+1]=J;
#define n9 {A D=bM;al[D]=G;
#define jL E].a2(K)
#define fb af.nL(
#define jM 1;az=m;}
#define dx [D-1]
#define fc .q8();
#define dy f[2]
#define pi a6(K,(cY?bE[az]:bD[az]))--bU[K
#define pj dw>cz){bi(dw,cz);bi(b0[0],b0[1
#define pk k(0LL,v(E,h)-ax[E])+k(0LL,v
#define pe bO[F]-O.bO[N]);eQ(ci,cg,ci,b1
#define pf (f5>0.0)||!fG(f5))T;H jW=1.0/f5;
#define jI iD(x,a0,
#define kx aR(G,x,a0)
#define du O.bz
#define i0 c(B,aH)
#define dv Q.bM
#define gI [q];aa
#define gJ q7(Q);
#define pg ;H ap;X dW;A c2;C(qG(M,ap,dW,c2)
#define gN e4*0.5
#define fi o A*S
#define gO eS(J)
#define gP hJ[E]
#define c8 [&](
#define cN 1.0,
#define eP aG[K]
#define gQ ,gW&af
#define gR hI(c9,
#define i8 c(Y,hE)
#define i9 ;++Z){A
#define nH ;C(K>ap){ap=K;
#define dF cJ,A F
#define pw *expl(-(cL)F/(cL)aE)*expl(-2.0e-6L*(cL
#define px h8)aT C(b4&&bK>a7*1.15&&ck<dB(0.995)&&
#define cT ar aU
#define py C(b3)aT A gY=dE,l7=F-N;dm C(G+l7
#define pz Z bX+Z be,iE);a6(E,Z)gk[E]=cD++
#define gS gV bX);
#define l4 ;bY aY gZ[B];
#define f1 =0;bY
#define bm n(J,
#define e3 D,N)
#define hD c(b,2)
#define nI cr(f4+D cy(char)*
#define q0 1,jU=-1,jV=-1;X c4=0,dO=0,aX
#define pp ]<P)P=gl[G]r!fG(P))T;H f5 aM
#define e0 ;}b5
#define jO D,N,bN);
#define i5 ;C(aI&&
#define by ,H p
#define cM A M=
#define e1 ;C(F
#define ew .nK()
#define ex M+1)
#define an );}}
#define pq am{A D=b?Y:E,N=b?E:Y w f6[dr
#define pr bB G=0,aW=lA[b][E];G<aW;++G)
#define ps {g5[c3[fe]=Q;qF[F++]=c3[fe;
#define jP qE,qD,qC
#define pt a4(A l=O.d;l>=0;l=e7[l].aW)
#define pu &&!aK;++F)aK=iD(D+1,M-1,F)
#define i6 (o hF&O
#define nF a6(K,bE[E])C(
#define i7 -2.0e-6*
#define ey E]be
#define ez a8[K]
#define f0 S[F]
#define e2 ag dn
#define pv eM[de[a]aj;V aK=j;C(M>D+1)
#define l3 A x,A a0){
#define nG b?dc[E]:dd[E]
#define pm ;C(f>=M&&f<D)aK=iD(M,f,D)
#define pn )==0){H e5=ad();nO();C(e5>=
#define nE l8(kt,S+F+1);
#define h9 l5[Z].
#define hA cG[B].
#define hB q9(aJ,
#define ev ;}ab
#define gM f6[bu
#define hC dH[G]
#define po ]=O>1e-300?1.0/(O+1e-15)bA;}
#define gT iC[bu
namespace rl{using namespace std eO X=iA iA eO aV=unsigned iA iA eO iM=uint32_t eO jv=int32_t eO lL=chrono::steady_clock eO aO=bt<A>eO cZ=bt<H>eO eU=bt<pair<A,A>>eO g8=bt<pair<H,A>>eO ct=bt<bt<A>>;jk A q=500,qY=8,lM=64 eO k7=array<A,q+2>;template<class d6>cO A s(o d6&K){
T(A)K be cT en(g8&K,A G,V O=j){A aW=s(K);C(G<aW)iT(K ew,K ew+G,K.fd;C(O)ek(K ew,K ew+n(G,aW));}lL::time_point o3;jk H fk=(H)TIME_LIMIT_SEC;cO H ad(){T chrono::duration<H>(lL::now()-o3).count()ar H hG(H F,H b){T n(F,ad()+b);}cf qW{aa jk size_t o6=1<<20;char N[o6];
size_t B=0,aW=0;cO char hH(z B>=aW){aW=fread(N,1,o6,stdin);B=0 w aW)T 0;}T N[B++]ar X q6(){char gK;bF(F&&F<=' ')gK;X K=0 nC K=K*10+(F-'0');gK;}T K ar jv md(){char gK;bF(F&&F<=' ')gK;jv K=0,v=0;A b=0 nC K=K*10+(F-'0');gK r F=='.'){gK nC C(b<3){v=v*10+(F-'0');
++b;}gK;}}bF(b<3){v*=10;++b;}T K*1000+v;}};cf gW{aV O[4];explicit gW(aV qu=0x9e3779b97f4a7c15ULL){y h0=[](aV&a){aV ag=(a+=0x9e3779b97f4a7c15ULL);ag=(ag^(ag>>30))*0xbf58476d1ce4e5b9ULL;ag=(ag^(ag>>27))*0x94d049bb133111ebULL;T ag^(ag>>31);};c(B,4)O[B]=h0(qu);
}aa cO aV pF(aV a,A G){T(a<<G)|(a>>(64-G))ar aV hO(){o aV e=pF(O[1]*5,7)*9,Z=O[1]<<17;O[2]^=O[0];O[3]^=O[1];O[1]^=O[2];O[0]^=O[3];O[2]^=Z;O[3]=pF(O[3],45);T e ar A nL(A aW){T(A)(((iM)hO()*(aV)aW)>>32)ar A q4(l3 T x+nL(a0-x+1)ar H jg(){
T(hO()>>11)*(1.0/9007199254740992.0)ar H qp(){H E=jg();T log(E<1e-18?1e-18:E)ar A oa(A cA){aV a=hO();iM e=(iM)(((a>>32)*100)>>32);T(A)(((a&0xFFFFFFFFULL)*(iM)n(e<30?1:(e<65?4:(e<90?12:cA)),cA))>>32 an;cf aq{aV Y[qY];cO aU q8(){cr(Y cy(Y))cT da(A B){Y[B>>6]fZ(B&63)cT gg(A B){
Y[B>>6]&=~(1ULL<<(B&63))ar V dZ(A B)o{T(Y[B>>6]>>(B&63))&1ULL cT gw(o aq&d,A e5){c(B,e5)Y[B]|=d.Y[B]ar V dY(o aq&d,A e5)o{c(B,e5)C(Y[B]&d.Y b2 aT dl}cO V pR(o aq&d,A e5)o{aV D=0;c(B,e5)D|=Y[B]&~d.Y[B];T D==0 ar A sa(A e5)o{A F=0;c(B,e5)F+=g9(Y b2;T F;}};A J,iq,hE;
X hs,aE,lK,mn,iJ,io=0,dg=0,dR=0,lR=0;H a7 aM,hr aM;cO H ns(){T(1.0+hr)*a7;}jv o5 a3,bb a3 a3;dL bn a3 a3;X aN a3,aC a3,ht a3,mJ[q];A k2[q],k3[q],aG[q],a8[q];eU m0;aq dI[q],cX[q];V f6[q][q],fr[q],jd aB;aO bE[q],bD[q],dN,pW;eU pX;A bc[q],hJ[q],gk[q],fo[q],gZ[q];
H ja[q];V cd=j;X im a3,in a3;float dM[q][q];V je=j,oo=j;aV kn[q],mw[q];H iI aM,jC aM,hN aM;V cw=j,mS=j,b3=j,eh=j,ra=j,eC=j,at=j,hm=j;A hv=0,eE=0,jb=0;A dd[q],dc[q];A de[q][lM],dU[q][lM];V aI=j;k7 gV;X eR=-1,lZ=0,e8=numeric_limits<X>::k();cL gb=-1.0L;H nf bS A jh=0,kO=0,kN=0;
bC cL eB(h7 z lR==0)T 100.0L pw)l);C(dR+i<=0)T 0.0L;T 100.0L*((cL)(dR+i)/(cL)lR)pw)l)ar H hZ(h7){X o8=dR+i;T(o8>0?log((H)o8):-30.0)-a7*F i7 l;bI it(X mK,X nV,X fC,X gq,X nU,X lg){cL co=eB(mK,nV,fC),iX=eB(gq,nU,lg);C(co>iX+1e-18L)aT C(co+1e-18L<iX t C(mK!=gq)T mK>gq;
C(fC!=lg)T fC<lg;T nV<nU;bI lb(h7){T d0&&(!aI||it(ai,eR,lZ,e8))ar X dB(H v){T(X)((cL)aE*(cL)v)ar V ju(){T jC>1e-12||hN>1e-9 ar H cV(X i){T 1.0/k(cN(H)(dR+i))ar H ae(eu K,H f7){T f7*bb[bu i7 bn[bu ar V qZ(h7,X c4,X dO,X aX,V aP){
T aP?(F<aX):(d0&&(aX>aE||it(ai,c4,dO,aX)))cT cb(A*b,o A*O){b[0]=b[J+1]=J;hh(b+1,O+1,gU(A)*J)cT qA(dF,A&a,A&a5,A&ag){a=F>N?D:F;a5=F>N?N:D-1;ag=F>N?F:N ar A ga(A Y,aV P){T(Y<<6)|kA(P)cT fp(fi,ks){X a=hs,F=0,i=0,l=0;dC{A D=bM;F+=aC[D]*a+ht[D]*aN[D];a+=aN[D];
C(G<J){i+=bb[D][S bZ];l+=bn[D][S bZ];}}fl=i;jT=l;bk=F;bI dK(fi,ks,V&iW){bJ pN[q],cS[q],Q=0;++Q;iW=m;dC{A D=bM;C(D<0||D>=J||pN[D]==Q){iW=j;dl}pN[D]=Q;cS[D]=G;C(G<k2[D]||G>k3[D])iW=j;}a4(y[E,K]:m0)C(cS[E]>=cS[K])iW=j;fp(S,fl,jT,bk);T iW&&bk<=aE aw pU(fi,h7 z!lb(ai))T;
X jP;V a1 w dK(S,jP,a1)||!lb(jP))T;aI=m;cb(gV bX,S);eR=qE;lZ=qD;e8=qC;gb=eB(jP);nf=hZ(jP)cT iK(fi,h7 z F>aE)T w aI||gb<=0.0L||hZ(ai)>=nf-1e-6)pU(S,ai);bI eT(fi){h6 C(!dK(S,ff t V p0=lb(ai);C(p0)pU(S,ai);T p0 ar V iE(cJ){X h=aN[D]*aC[N],e=aN[N]*aC[D];C(h!=e)T h<e;
T aC[D]!=aC[N]?aC[D]>aC[N]:D<N aw le(o ct&df,V&a1){a1=m;aO mR(J,0);am hz++mR[K];dN ah aO f;f.gO;am C(!mR[E])f es c(aK,s(f))aY f[aK];dN es hz C(!--mR[K])f.a2(K)r s(dN)!=J){a1=j;T;}am{dI[E]fc cX[E]fc}a6(E,dN)hz{fg dt fg.gw(dI[E]cl;}dh(B,J-1,0)aY dN[B];hz{cX[E].da(K);
cX[E].gw(cX[K]cl;}}}bC aU ql(){am{bE[E]ah bD[E]ah fr[E]=(aZ==aL);}cr(jd cy(V)fX;cw=j;jb=0;am{C(fr[E]){++jb;C(aZ>=1&&aZ<=J)jd[aZ]=m;}fV P=cX[n4 w nD{bE[jL;bD[K]es cw=m;}}}ra=(jb>0);eC=(jb>=k(8,J/20));pW ah pX ah a4(A G=1;G<=J;z jd[G]){++G;a9;}A O=G;bF(G<=J&&!jd[G]){
pW.a2(G);++G;}pX.bj(O,G-1);}am c(K,J)gM=(E==K||ky||aZ+1>ez||aL+1<eP||(cX[E].dZ(K)&&nD);cr(fo cy(A)*J);a6(E,dN)nF fo[K]<fo[E]+1)fo[K]=fo[E]+1 aw li(){dg=io;am{X lH=0;fV P=cX[n4;C(hJ[K]<gP)lH+=jH;}mJ[E]=lH;dg+=lH;}}bC aU od(V lF by){ct df(J);am df[E]=bE[E]bB bq=0;
bq<16&&(bq==0||ad()<p);++bq){V a1=m;le(df,a1)w a1)aS;V az=j;a6(E,dN)hz C(eP<aZ+1){eP=aZ+jM dh(B,J-1,0)aY dN[B];hz C(aL>ez-1){aL=ez-jM}bJ dH aB;hD c(K,J){A h=J+1,e=0;o aq&O=b?cX[K]:fg;o A*M=b?a8:aG;fV P=O bT;P;P&=P-1){A G=M[ga(Y,P)];++hC;h=n(h,G);e=k(e,G)r e>=h z!b){
A F=0 jJ C(hC){F=k(F,G-1)+hC;hC=0 r eP<F+1){eP=F+jM}b5{A F=J+1;dh(G,e,h)C(hC){F=n(F,G+1)-hC;hC=0 r ez>F-1){ez=F-jM}}}bJ bP aB aB;f2(D,J+1)cr(bP[D]cy(A)fX;bY++bP[aG aj[a8 aj;dh(D,J,1)f2(N,J)bP[dr+=bP[D+1][N]+bP[D][N-1]-bP[D+1][N-1];f2(D,J)aR(N,D,J){
A F=bP[dr e1==dE&&F<J&&(bP[1][N]-bP[1]dx>F||bP[D][J]-bP[N+1][J]>F))c(W,J)C(aG[W]<D||a8[W]>N z aG[W]>=D&&aG[W]<=N){aG[W]=N+1;az=m r a8[W]>=D&&a8[W]<=N){a8[W]=D-jM}}V dS=j;am fa E!=K&&aL<=eP&&!fg fh){df[jL;fg dt fg.gw(dI[E]cl;dS=m r!dS){X ee=lK;
am c7(K,E+1,J)ee+=fg fh?ac*aC[K]:(ky?aN[K]*as:n(ac*aC[K],aN[K]*as));X c1=aE-ee;C(c1>=0){am c7(K,E+1,J)C(!fg fh&&!ky){X b=jH;C(b>c1){df[K]es dS=m;}bw-b>c1){df[jL;dS=m;ab!dS&&(lF||c1<=aE/200)&&c1<aE/5+1){a4(A E=0;E<J d3 E){aq c5=dI[E];c5 dt fa E!=K&&!fg fh&&!ky){
aq ip=cX[K];ip.da(K);X l=0;V eW=j;cj<hE&&!eW;++B)a4(aV P=c5 .Y[B];P&&!eW;P&=P-1){A D=ga(B,P);c(W,hE)a4(aV a=ip.Y[W]&~cX[D].Y[W]&~dI[D].Y[W]ep{A N=ga(W,a);X b=aN[D]*aC[N]-aN[N]*aC[D];C(b>0&&(l+=b)>c1){eW=m;bl ab eW){df[K]es dS=m;}}}}ab dS){az=m;le(df,a1)w a1)aS;
am df[E]ah am fV P=cX[n4 w nD df[jL;ab lF&&az)je=m w az)bl V a1=m;le(df,a1);C(lF&&!a1)je=m;ql()aw qK(){bJ d[q],e[q];bY{d[B]=b3?bc[B]:gZ[B];e[d aj=B;}im[0]=in[0]f1 aY d[B];im[d2=im[B]+ac;in[d2=in[B]+as;}y v=bd E,A G)->X{T as*im[G]+ac*(iJ-in[G]);};aa X ax[q];
am ax[E]=v(E,d8(e[E],aZ-1,aL-1));am{dM[E][E]=0.0f;fa E!=K){A D=k(aZ,eP-1)-1,N=n(aL,ez-1)-1;X eW;C(b3){X a=ac+aN[K],a5=as+aC[K];A h=0,aK=J;bF(h<aK){A P=(h+aK)>>1;C(a*aC[d[P]]<=a5*aN[d[P]])aK=P;b5 h=P+1;}eW=pk(K,h)-ax[K])e0{A hU[5]={e[E],e[K],(e[E]+e[K])>>1,D,N}
;eW=1LL<<62;a6(h,hU){h=D<=N?d8(h,k(0,D),bm N)):d8(h,0,J);eW=n(eW,pk(K,h)-ax[K])an dM[bu=(float)((eW+k(0LL,jH)/2)*a7 an}cf ny{cf c6{A em,qn;X dV;};bt<bt<c6>>i;aO ef,bq,f;explicit ny(A aW):i(aW),ef(aW),bq(aW){f.eS(aW);}aU lT(eu K,X F){i[E].a2({K,s(i[K]),F});
i[K].a2({E,s(i[E])-1,0});bI qf(A O,A Z){fill(dT(ef),-1);f ah ef[O]=0;f.a2(O);c(aK,s(f))aY f[aK];a4(y&l:i[E])C(l.dV>0&&ef[l.em]<0){ef[l.em]=ef[E]+1;f.a2(l.em an T ef[Z]>=0;}bC X nx(eu Z,X v z E==Z||!v)T v bB&B=bq[E];B<s(i[E]);++B){y&l=i[E][B];
C(l.dV>0&&ef[l.em]==ef[E]+1)C(X M=nx(l.em,Z,n(v,l.dV))){l.dV-=M;i[l.em][l.qn].dV+=M;T M;}}T 0;}bC X rU(A O,A Z){X v=0;bF(qf(O,Z)){fill(dT(bq),0);bF(X M=nx(O,Z,1LL<<60))v+=M;}T v;}};bC aU lp(o aO&b7,aO&ft,A&cD by){A G=s(b7)w G)T;C(G==1||ad()>p){y Z=b7;ek(Z bX,pz;
T;}X k4=0,of=0;gL{ft[b7 aj=B;k4+=aN[b7 aj;of+=aC[b7 aj;}aO mW,mB;{ny b(G+2);A g7=G,d6=G+1;X bQ=0;gL aY b7[B];X D=as*k4-ac*of;C(D>0){b.lT(g7,B,D);bQ+=D;}bw D<0)b.lT(B,d6,-D);nF ft[K]>=0)b.lT(ft[K],B,10000000000000000LL);}X iS=b.rU(g7,d6);C(bQ-iS>0)gL(b.ef[B]>=0?mW:mB).a2(b7 b2;
}a6(E,b7)ft[E]=-1;C(mW cK||mB cK){y Z=b7;ek(Z bX,pz;T;}lp(mW,ft,cD,p);lp(mB,ft,cD,p)aw nr(H p){A cD=0;aO ft(J,-1),f8(J);iota(dT(f8),0);lp(f8,ft,cD,p);bI rM(A rg,V cY,o aq&pY,o A*qP){bJ lC[q],eV[q];A gm f1 C(!pY.dZ(B)){lC[B]=qP[B]w lC b2 eV[gm++]=B;}a4(A G=rg;
cY?(G<=J):(G>=1);G+=cY?1:-1){A dW=-1,ap=cY?(J+1):0;c(B,gm)aY eV[B];C(cY?(aZ<=G&&aL<ap):(aL>=G&&aZ>ap)){ap=cY?aL:aZ;dW=B;ab dW<0||(cY?(ap<G):(ap>G))t A E=eV[dW];eV[dW]=eV[--gm];n1 C(!pY.dZ(K)&&!--lC[K])eV[gm++]=K;}aT}using qS=H(*)(A,A,A,aU*);
bC V iu(A*S,V cY,qS rW,aU*hV,A eF=48 by=1e9){aq bH;bH fc bJ bU[q];am bU[E]=(A)(cY?bD[ey:bE[ey);S[0]=S[J+1]=J;g8 b8;b8 .gO;V kY=b3||eh;c(O,J){A G=cY?(O+1):(J-O),cc=-1,qo=cY?S bf:S bZ;b8 ah am C(!bH fh&&!bU[E]&&(cY?aZ<=G:aL>=G)){b8 .bj(-rW(E,qo,G,hV),E);
C(cc<0||(cY?(aL<a8[cc]||(aL==a8[cc]&&iE(E,cc))):(aZ>aG[cc]||(aZ==aG[cc]&&iE(cc,E)))))cc=E r cc<0 t A az=-1;C(eF>0&&s(b8)>1 z kY){az=min_element(dT(b8))->fj;bH.da(az);pi]e0{ek(dT(b8));A nq=0;a4(y[ao,E]:b8){(aU)ao;C(E==cc){az=E;aS r(nq&3)==0&&ad()>p){eF=0;aS r nq++>=eF)aS;
bH dt n1--bU[K];C(rM(G+(cY?1:-1),cY,bH,bU)){az=E;bl n1++bU[K];bH.gg(E)ev az<0||(az==cc&&!kY)){az=cc;bH.da(az);pi];}bM=az;}aT bI ox(A cD,A bW,o cZ&dS,aO&kP by=1e9,cZ*b6 er,cZ*bV er z cD<=0||bW<cD t H eg=1e30,ak bS a4(H a:dS)C(a<1e16){eg=n(eg,a);
ak=k(ak,a)r eg>ak t H b9=k(1e-12,ak-eg);jk X lO=10000000000LL,qT=100000000000000LL,o4=1LL<<60;bt<X>D(cD*bW),E(cD+1,0),K(bW+1,0),bG(bW+1);c(B,s(dS))D[B]=(dS[B]>=1e16)?qT:(X)llround((dS[B]-eg)/b9*lO);aO M(bW+1,0),pd(bW+1,0);bt<char>bH(bW+1);f2(B,cD){C((B&31)==0&&ad()>p t M[0]=B;
A fL=0;fill(dT(bG),o4);fill(dT(bH),0);do{bH[fL]=1;A oy=M[fL],hf=0;X iz=o4,rw=E[oy];o X*kV=&D[(oy-1)*bW];f2(W,bW)C(!bH[W]){X F=kV[W-1]-rw-K[W]e1<bG[W]){bG[W]=F;pd[W]=fL r bG[W]<iz){iz=bG[W];hf=W;ab!hf t aR(W,0,bW){C(bH[W]){E[M bx+=iz;K[W]-=iz e0 bG[W]-=iz;
}fL=hf;}bF(M[fL]);do{A hf=pd[fL];M[fL]=M[hf];fL=hf;}bF(fL);}kP.assign(cD,-1);f2(W,bW)C(M[W]>=1&&M[W]<=cD)kP[M[W]-1]=W-1;c(B,cD)C(kP[B]<0||dS[B*bW+kP aj>=1e16 t C(b6){b6->gy(cD);c(B,cD)(*b6)[B]=eg+(H)E[d2/lO*b9 r bV){bV->gy(bW);c(W,bW)(*bV)[W]=(H)K[W+1]/lO*b9;
}aT bI lq(A cH,H iC a3 a3,o H*fz,H cC,H cP,A dH,H*oU,H*oV,V oW){H rx=dH>1?k(0.0,cP/dH-(cC/dH)*(cC/dH))bA;H kc=hK(rx)*0.10;C(kc<=1e-12 t aa H ij a3,aD a3;H bq=1.0/kc;c(E,cH){H ak=fz[E];c(K,cH){H Y=gT;gT=(Y>-1e29&&(Y-ak)*bq>-650.0)?exp((Y-ak)*bq)bA;}ij[E]=aD[E]=1.0;
}c(f,20){c(K,cH){H O aM;c(E,cH)O+=gT*ij[E];aD[K po c(E,cH){H O aM;c(K,cH)O+=gT*aD[K];ij[E po}c(B,cH){C(ij[B]>1e-300)oU[B]=fz[B]-kc*log(ij b2;bw!oW)oU[B]aM;C(aD[B]>1e-300)oV[B]=-kc*log(aD b2;bw!oW)oV[B]aM;}aT}aa float f9[q]gI float(*eY)[q]=dM;cO V fG(H a){
T eo(a)<1e300 aw oc(H nM){aa H ag[q]aB,gu[q]aB,gr[q]aB,gz[q],gl aB;eY=dM;H Z=k(1e-8,0.30*jC);C(J<4||!cw||eh||eC||!at||je||Z<=1e-8||!fG(Z)||!(a7>0.0)||!fG(a7))T;am jG;A h=aZ,e=aL;C(h<1||h>e||e>J)T;c(G,h)e2 aM;aR(G,e+1,J+1)e2 aM;y v=bd G)->X{T as*im bf+ac*(iJ-in bf);
};X P=v(h);aR(G,h+1,e)P=n(P,v(G))jJ e2=(H)(v(G)-P)*a7;}a6(E,dN)jG;A h=aZ,e=aL;H lD=bD[ey l0)bD[ey):cN P=1e300 jJ{H f aM;a6(D,bD[E])f+=gu[D]bf;gl[G]=e2+lD*f;C(gl[G pp;c(G,h)gu dn aM jJ{f5+=exp((P-gl[G])/Z);gu dn=f5;}
aR(G,e+1,J+1)gu dn=f5 w pf aR(G,0,J+1)gu dn=-Z*log(k(1e-12,gu dn*jW));}dh(B,J-1,0)jG;A E=dN[B],h=aZ,e=aL;H lE=bE[ey l0)bE[ey):cN P=1e300 jJ{H f aM;a6(N,bE[E])f+=gr[N]bZ;gl[G]=e2+lE*f;C(gl[G pp bB G=J+1;G>e;--G)gr dn aM;dh(G,e,h){f5+=exp((P-gl[G])/Z);gr dn=f5;
}dh(G,h-1,0)gr dn=f5 w pf aR(G,0,J+1)gr dn=-Z*log(k(1e-12,gr dn*jW));}am jG;H lD=bD[ey l0)bD[ey):cN lE=bE[ey l0)bE[ey):1.0;H P=1e300,O aM;kr{H o9 aM,oA aM;a6(D,bD[E])o9+=gu[D]bf;a6(N,bE[E])oA+=gr[N]bZ;e2+=lD*o9+lE*oA;C(e2<P)P=e2 r!fG(P))T;kr{e2=exp((P-e2)/Z);
O+=e2*e2 r!(O>0.0)||!fG(O))T;gz[E]=1.0/hK(O)w fG(gz[E]))T;}am jG;f9[E][E]=dM[E][E];fa E!=K z gM){f9[bu=dM[bu;a9;}A D=k(aZ,eP-1),N=n(aL,ez-1);o H*jE=ag[E],*jF=ag[K]+1;H pI aM,cC aM,cP aM,pJ aM;A G=D;a4(;G+3<=N;G+=4){pI+=jE[G]*jF[G];cC+=jE bZ*jF bZ;cP+=jE[G+2]*jF[G+2];
pJ+=jE[G+3]*jF[G+3];}H O=(pI+cC)+(cP+pJ);a4(;G<=N;++G)O+=jE[G]*jF[G];H ej=O*gz[E]*gz[K]w fG(ej))T;H F=-Z*log(d8(ej,1e-12,1.0));float bG=0.5f*(dM[bu+(float)(F+(k(0LL,jH)/2)*a7))w fG(bG))T;f9[bu=bG;ab ad()<=nM)eY=f9 aw kS(H g){o float(*eF)[q]=eY;H dP=k(dg,aI?e8:dg)*a7;
H cu=(dP>0.10)?n(3.5,1.00*ph aa H iC a3 a3,fz a3,pL a3,pM a3;V pZ=j;C(J>=4){H cC aM,cP aM;A dH=0;am{H ak bS fa E!=K&&!gM){H Y=ae(E,K,g)-cu*eF[bu;gT=Y;C(Y>ak)ak=Y;mx b5 gT bS fz[E]=ak;}pZ=lq(J,iC,fz,cC,cP,dH,pL,pM,j);}A re=n(J-1,40),p2=n(J-1,24);g8 c3;c3 .gO;
cZ cE;cE.gO;bJ g5[q],Q=0;H aQ=0;A gF=0;hD am{++Q;A F=0;c3 ah cE ah c(K,J){A D=b?K:E,N=b?E:K;C(D==N||f6[dr)a9;H Y=ae(D,N,g)-cu*eF[dr;c3 .bj(-(pZ?(Y-(b?pL[D]:pM[N])):Y),K)w b)cE.a2(ae(D,N,g)-cu*dM[dr)r!b&&!cE cK){A P=s(cE)/2;iT(fY,fY+P,cE.fd;aQ+=*max_element(fY+P,cE.fd-cE[P];
++gF;}A*qF=b?dU[E]:de[E];A fS=n(re,s(c3));C(fS>0){en(c3,fS,m);c(B,fS)ps ab p2>0&&s(c3)>fS&&cu>0.01){a4(y&p3:c3){A K=p3 .fj;p3 .fq=-ae(b?K:E,b?E:K,g);}A jA=n(s(c3),fS+p2);en(c3,jA,m);cj<jA&&F<lM;++B)C(g5[c3[fe]!=Q)ps}}(nG)=F r gF>0)hN=aQ/gF;}cf hF{A S aB,al a3;
X bz aB,bO aB,iZ aB,iY aB,hk aB,hj aB;X cU=0,c6=0,c0=0;V kT=j;bC aU fK(o A*D){cb(S,D);rJ()aw rJ(){bz[0]=bO[0]=iZ[0]=iY[0]=hk[0]=hk[1]=hj[0]=hj[1]=0;fp(S,cU,c6,c0);oF(1)aw oF(A x){aR(G,k(1,x),J)n9 X iV=aN[D],id=aC[D];iZ[G]=iZ bf+iV*bO bf;iY[G]=iY bf+iV*id;
bz[G]=bz bf+iV;bO[G]=bO bf+id;C(G>1){cM S bf;hk[G]=hk bf+bb[D][M]-bb[M][D];hj[G]=hj bf+bn[D][M]-bn[M][D];}}kT=j cT jo(z kT)oF(1)aw rK(l3 a4(A G=k(1,x),l=bm a0);G<=l;++G)n9 bz[G]=bz bf+aN[D];bO[G]=bO bf+aC[D];}kT=m cT kU(cJ,X&bU,X&cW,X&bh)o{C(!kT){bU=hk[N]-hk[D];
cW=hj[N]-hj[D];bh=2*(iZ[N]-iZ dx)+(iY[N]-iY dx)-(bO dx+bO[N])*(bz[N]-bz dx);T;}bU=cW=0;X bk=0,bW=0,pE=0,gz=0;dm aY bM,K=S[D+N-G];bk+=pE*as;pE+=ac;bW+=gz*aC[K];gz+=aN[K];C(G<N){A Y=S bZ;bU+=bb[Y][E]-bb[E][Y];cW+=bn[Y][E]-bn[E][Y];}}bh=bW-bk ar V qJ(cJ)o aY b1,K=ba;
C(N<aZ||N>aL||D<eP||D>ez t a6(Y,bE[E])C(cm<=N t a6(Y,bD[K])C(cm>=D t aT bI kM(dF)o{py>a8[bM]t n0]t C(gY<=l7){dm kp{A ie=cm;C(ie>N&&ie<=F t}}b5{aR(G,N+1,F)a6(Y,bD[S[G]]){A ie=cm;C(ie>=D&&ie<=N t}}aT bI lh(cJ)o{C(b3)aT dm{A dA=D+N-G;C(dA<aG[bM]||dA>a8[bM]t}
dm kp C(cm<=N t aT bI qI(dF)o{A gY=dE,oQ=F>N?F-gY+1:F;c(Z,gY)aY S[N-Z];C(oQ+Z<aZ||oQ+Z>aL t}C(F>N){n0]t dm kp C(cm<=F t}b5{c7(G,F,D)C(G+gY>a8[bM]t dm{kp C(cm<=N t a6(Y,bD[S[G]])C(cm>=F&&cm<D t}}T m cT fm(hx,l3 cU+=bU;c6+=cW;c0+=bh;rK(x,a0)aw qe(cJ,hx){bi(b1,ba);
fm(bN,e3 aw kD(dF,hx){nE fm(bN,D,F)aw qc(cJ,hx){fy(kt);fm(bN,e3 aw qd(dF,hx){fy(kt)e1>N)nE b5 l8(S+F,kt);fm(bN,n(D,F),k(N,F)an;cO aU eQ(dF,A b,X&i,X&l){i+=bb[dr-bb[F][b];l+=bn[dr-bn[F][b]cT rT i6,cJ,X&i,X&l,X&F){fi=O.S;A E=b1,K=ba;
F=(aN[K]-ac)*(O.bO[N-1]-O.bO[D])+(as-aC[K])*(du[N-1]-du[D])+aN[K]*as-ac*aC[K];i=l=0;eQ(ci,K,ci,E fW(E,cg,K,cg,i,l);C(D+1==N)eQ(K,E,E,K,i,l);b5{eQ(K,S[D+1],E,S[D+1]fW(S[N-1],E,S[N-1],K,i,l an cO aU l9 i6,dF,mz;i=l=0;
G=(du[F]-du[N])*(O.bO[N]-O.bO dx)-(du[N]-du dx)*(O.pe fW(f0,b1,ba,cg fW(ba,my,i,l)cT rR i6,cJ,mz;O.kU(D,N,i,l,G);eQ(ci,ba,ci,b1 fW(b1,cg,ba,cg,i,l)cT rS i6,dF,mz;O.kU(D,N,i,l,G);X a=du[N]-du dx,a5=O.bO[N]-O.bO dx e1>N){G+=(du[F]-du[N])*a5-a*(O.pe fW(f0,ba,ba,cg fW(b1,my,i,l)e0{
G+=a*(O.bO dx-O.bO[F-1])-(du dx-du[F-1])*a5;eQ(S[F-1],ba,S[F-1],f0 fW(b1,f0,ci,b1 fW(ci,cg,ba,cg,i,l an cO aU q7 i6 z O.c0<=aE)iK(O.S,O.cU,O.c6,O.c0)ar V nN i6,h7,H f7){T O.c0+d0&&(dR+O.cU<=0||f7*i i7 l-a7*F>1e-13)&&it(O.cU+i,O.c6+l,O.c0+F,O.cU,O.c6,O.c0);
}aa H mG a3 a3;aa float nR a3 a3;bC aU qg(dp fA,H f3 aM,A kB=0 by=1e9,V gD=j){(aU)p;(aU)gD;aa H gx a3,fC a3,fx a3,eX a3,mC a3,lj a3,lc a3 a3,nh a3;aR(B,0,J)gx[B]=fC[B]=fx[B]=eX[B]=-1e18;y fF=bd E,A K,H P){T(E==J||K==J)?0.0:(g*bb[bu-fA*bn[bu-P*eY[bu);};y a1=bd E,A K){
T E==J?(K<J&&eP<=1):(K==J?(E<J&&aL>=J):!gM);};i3 n5(E,K,f3);gx[E]=k(gx[E],Y);eX[K]=k(eX[K],Y);}aR(B,0,J){C(gx[B]<-1e17)gx[B]aM;C(eX[B]<-1e17)eX[B]aM;}i3 n5(E,K,f3);fC[K]=k(fC[K],Y-gx[E]);fx[E]=k(fx[E],Y-eX[K]);}aR(B,0,J){mC[B]=0.5*(gx[B]+(fx[B]<-1e17?0.0:fx b2);
lj[B]=0.5*((fC[B]<-1e17?0.0:fC b2+eX b2 r J>=6&&kB>=0){H cC aM,cP aM;A dH=0;i3{H ak bS n5(E,K,f3);lc[bu=Y;C(Y>ak)ak=Y;C(E<J&&K<J){mx}b5 lc[bu bS nh[E]=ak;}lq(J+1,lc,nh,cC,cP,dH,mC,lj,m);}i3 aR(K,0,J){H Y=fF(E,K,0.0)-mC[E]-lj[K];mG[bu=Y;nR[K][E]=(float)Y;}
}aa aO ho[q],il gI aq fR[q],g0 gI float hM[q],iH[q];X lo=0;bC V qh(dp fA){A b8=0;cZ cE;aO aD;cE.gO;aD.gO;c(Y,J){fR[Y]fc g0[Y]fc ho[Y]ah il[Y]ah hM[Y]=iH[Y]=0.0f;}c(Y,J){V b9=j;hD{cE ah pq)cE.a2(g*bb[dr-fA*bn[dr);}A aW=s(cE);C(aW<12)a9;cM aW/2,f=(4*aW)/5;iT(fY,fY+f,cE.fd;
H m5=cE[f],ak=*max_element(fY+f,cE.fd;iT(fY,fY+M,fY+f);H oh=cE[M],el=ak-m5;C(el<=1e-6||el<=2.1*k(1e-9,m5-oh))a9;H g4=m5+0.15*el;aD ah pq&&g*bb[dr-fA*bn[dr>=g4)aD.a2(E)r!aD cK&&s(aD)<=n(16,aW/5)){aq&P=b?g0[Y]:fR[Y];a6(E,aD){P dt(b?il[E]:ho[E]).a2(Y);}
(b?iH[Y]:hM[Y])=(float)(0.95*(ak-oh));b9=m;}}b8+=b9;}T b8>=k(8,J/4)aw ni(){X ig=0,b8=lK l4 b8+=as*ig;ig+=ac;}lo=b8;bJ hS[q],db gI H d7[q],ca[q];A cI=0 l4 hS[cI]=db[cI]=B;d7[cI]=ac;ca[cI]=as;++cI;bF(cI>=2&&d7[cI-2]*ca[cI-1]>d7[cI-1]*ca[cI-2]){db[cI-2]=db[cI-1];
d7[cI-2]+=d7[cI-1];ca[cI-2]+=ca[cI-1];--cI;}}V nP=j;c(Z,cI){H rI=ca[Z]>0.0?d7[Z]/ca[Z]bA;aR(B,hS[Z],db[Z])aY gZ[B];ja[E]=ca[Z]>0.0?rI*as:(H)ac;C(eo(ja[E]-ac)>1e-6*k(cN(H)ac))nP=m;}}cd=nP&&(b8>dg+k(1LL,aE/30))aw lJ(){oo=!oo;bY{A r6=J+1-a8[B],cD=J+1-aG[B];aG[B]=r6;
a8[B]=cD;bi(dI[B],cX b2;bi(bD[B],bE b2;bi(aN[B],aC b2;}bY c7(W,B+1,J){bi(bb[ds,bb[W]b2;bi(bn[ds,bn[W]b2;bi(f6[ds,f6[W]b2;bi(dM[ds,dM[W]b2;C(eY==f9)bi(f9[ds,f9[W]b2;}fy(bc,bc+J);bY hJ[bc aj=B;li();fy(gZ,gZ+J)w b3&&at)ni();}cf qX{A cH=0,Q=0,cA=0;bt<aV>j6;aO j7,hc;
cO A ow(aV G)o{T(A)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(cH-1));}aU na(A O){cH=O;j6 .assign(cH,0);j7 .assign(cH,0);hc.assign(cH,0);Q=1;}aU fK(A dV){A O=1;bF(O<dV)O<<=1;na(O);cA=0;}aU nJ(){++Q;cA=0;}aU rZ(){y a1=ch(j6);y ej=ch(j7),k4=ch(hc);A rA=cH,r9=Q;na(cH<<1);
c(B,rA)C(k4[B]==r9){cM ow(a1 b2;bF(hc[M]==1)M=(ex&(cH-1);hc[M]=1;j6[M]=a1[B];j7[M]=ej[B];}}A rY(aV mT,A r7 z cA*2+4>=cH)rZ();cM ow(mT);bF(hc[M]==Q z j6[M]==mT)T j7[M];M=(ex&(cH-1);}hc[M]=Q;j6[M]=mT;j7[M]=r7;++cA;T-1;}};
bC V op(dp fA,H bK,A g6,V gs,A*lz,ks by,V*ki er,H f3 aM,A kB=0,V gD=j,H*nc er,o A*js er,H rE aM z ki)*ki=j;cf qU{V N;~qU(z N)lJ(an om{gD};C(gD)lJ();ct iB(J+2),lW,gB;A ma=0;dC{bY aY bc[B];C(aZ<=G&&aL>=G)dz es}ma=k(ma,s(dz));}V bL=(ma>64),bH=gs&&qh(g,fA);V g1=kB<0,h5=at&&!g1;
A fq=-1;C(g1 z!bH||!bL t am C(!hM[E]z fq>=0||aZ>1 t fq=E;}}qg(g,fA,f3,bH?0:kB,p,gD);H el=ad();V cq=gs&&h5&&cd,hi=bL||bH||cq;V kg=gs&&h5&&aE>=dg&&(!cq||dg>=dB(0.90));X qz=(aE-dg)+(cq?aE/30:0);aa aq eF aB,lS aB,mm[q],lY aB,lX aB;aa V mc aB;bJ b9[q],g5[q],mf=0;
aa X lr[q],mh[q],pO[q],ll[q],kW gI H lm gI aO em a3;aq ir{},oB{};C(hi){cr(eF cy(aq)fX;cr(lS cy(aq)fX;cr(mc cy(V)fX;cr(lY cy(aq)fX;am{ir dt mc[aL]=m;A e=gP;lr[e]=ac;mh[e]=as;pO[e]=mJ[E];aR(G,a8[E],J)eF[G]dt kr{lS[G]dt lY[G].da(e)ev bL){gB.gy(J+2);am{mm[E]fc a6(Y,bD[E])mm[E].da(Y);
C(bD[E]cK)oB dt}dC{gB[G]=dz;ek(gB[G]ew,gB[G].end(),[](cJ){T a8[D]<a8[N];});}g8 c3;c3 .gO;i3{c3 ah em[E]ah fa E==J?eP<=1:(E!=K&&!gM))c3 .bj(-mG[bu,K);A Z=n(32,s(c3));en(c3,Z,m);c(B,Z)em[E].a2(c3[fe);ab cq){cr(lX cy(aq)fX;C(bL)lW.gy(J+2)l4 b9[E]=B;ll[B]=ac;
kW[B]=as;lm[B]=ja[E];kr{lX[G].da(B);C(bL)lW[G]es}}}cf qV{aV P,aK;H ax;A d,F,M;dL D;};cf o2{H O;X K;dL h;A aW,M;};aq pD{};bt<qV>gG={{0ULL,0ULL,0.0,0,1,-1,(dL)-1}},cG;bt<aq>hW,ly,eZ,lw,aD,lx,jj,lv,hU,lu;V kj=bL&&h5&&(!cq||kg);C(hi)hW.a2(pD);C(bL)eZ.a2(oB);C(bH)aD.a2(pD);
C(kj)jj.a2(ir);C(cq)hU.a2(ir);bt<o2>bp={{0.0,0,(dL)J,-1,-1}},e7;bt<bt<dL>>m1(J+2);ct m3(J+2);qX fM;fM.fK(k(512,g6*8));bJ m4[q],nm[q],nZ gI X ia a3,ib a3,d7[q],ca[q],lB[q],nl[q],jX a3,ic a3;aa H jY a3,nw[q],nn[q],fH[64];A rf=bL?4:(g6>=2500?6:8),oK=bL?12:64;
V dV=bL;g8 gE,fP,j2;gE.gO;H oJ=el;dC{C((G&7)==0){H Z=ad();C(Z>p t C((gs||js)&&!(G&31)){H v=28*(p-Z)/((Z-oJ+1e-7)*(J-G+1));C(v<0.96)g6=n(g6,k(16,A(g6*v)));oJ=Z;}}A gn=s(dz),gA=(A)iB bZ be w gn t aV rV=(!bL&&gn==64)?~0ULL:(!bL?((1ULL<<gn)-1ULL):0ULL);aV j4=0,ok=0,ol=0,nY=0,lV[64];
A br[64]w bL z js)c(W,gA)C(js[iB bZ bx>G)nY fZ W;a6(E,iB[G])m4[E]=-1;c(W,gA)m4[iB bZ bx=W;c(B,gn)aY dz[B];br[B]=m4[E];C(aL==G)j4 fZ B;C(aL==G+1)ok fZ B;C(aL<=G+2)ol fZ B;aV D=0;c(W,gn)C(dI[E].dZ(dz[W]))D fZ W;lV[B]=D;}}b5 c(B,gn)nZ[dz aj=B;C(h5){ia[0]=ib[0]f1 aY bc[B];
V i=aZ>G;ia[d2=ia[B]+(i?ac:0);ib[d2=ib[B]+(i?as:0)r!bL)c(B,gn){A e=hJ[dz aj;d7[B]=ia[e];ca[B]=ib[e]r cq){jX[0]=ic[0]=0;jY[0]aM l4 V i=aZ>G;jX[d2=jX[B]+(i?ac:0);ic[d2=ic[B]+(i?as:0);jY[d2=jY[B]+(i?ja[E]bA an}m1 bf.gy(bp be);m3 bf.gy(bp be);c(B,s(bp)){m1 bf[B]=bp[B].h;
m3 bf[B]=bp[B].M;}cG ah e7 ah fM ah A qQ=n(bL?12:3,J-G);c(fJ,s(gG)){d4 b4=gG[fJ];A fE=b4 .F w fE)a9;aq d5,dP;C(hi)i8 d5 bT=ir bT&~hW[fJ]bT;aV P=b4 .P,e6=0,iw=0,ng=0;V ix=j;A mP=0 w bL){e6=rV^P;aV hR=j4&e6;C(hR&(hR-1))a9;iw=hR?hR:e6 w hR&&G<J){aV p9=ok&e6;
A eX=g9(p9);C(eX>2)a9;C(eX==2)iw&=p9 r!hR&&G+1<J){aV pA=ol&e6;A nj=g9(pA);C(nj>3)a9;C(nj==3)iw&=pA r!iw)a9;a4(aV a=P ep{A B=kA(a);C(br[B]>=0)ng fZ br[B];}}b5{i8 dP bT=lS[G]bT&d5 bT;aR(b,0,qQ)C(b==0||((b<=3||!(b&1))&&mc[G+b])){A F=0;i8 F+=g9(eF[G+b]bT&d5 bT)e1>b+1){
ix=m;aS r F==b+1){i8 dP bT&=eF[G+b]bT;mP=b+1;aS;ab ix)a9;A ih=0;i8{dP bT&=eZ[fJ]bT;ih+=g9(dP bT)r!ih)a9 r h5 z!cq||kg){X kJ=0,kK=0 w bL){a4(aV a=e6 ep{A B=kA(a),E=dz[B];lB[B]=ac*(ca[B]+kK)-as*(d7[B]+kJ)-mJ[E];kJ+=ac;kK+=as;}}b5{fV a=jj[fJ]bT&lY[G]bT ep{A e=ga(Y,a);
lB[e]=lr[e]*(ib[e]+kK)-mh[e]*(ia[e]+kJ)-pO[e];kJ+=lr[e];kK+=mh[e]ev cq){X ig=0,m7=0;H oC aM;fV a=hU[fJ]bT&lX[G]bT ep{A e=ga(Y,a);nw[e]=0.55*(ll[e]*(ic[e]+m7)-kW[e]*(jX[e]+ig))+0.45*(lm[e]*(ic[e]+m7)-kW[e]*(jY[e]+oC));ig+=ll[e];m7+=kW[e];oC+=lm[e];}}}o o2*l5=&bp[b4 .d];
A mI[64];c(Z,fE){H O=h9 O;A v=G==1?fq:-1;C(bH&&h9 h<J)a6(Y,ho[l5[Z].h])C(aD[fJ]i1!fR[Y jK z!g1)O-=hM[Y];b5{C(v>=0)O bS v=Y;}}mI[Z]=v;fH[Z]=O;}y qG=bd M,H&ap,X&dW,A&c2)->V aY dz[M];X b6=(h5&&(!cq||kg))?lB[bL?gP:M]:0;H cu=h5?bK*(cq?nw[b9[E]]:(H)b6)bA,iy aM;
C(g1){a6(Y,il[E])C(d5 .dZ(Y)){H mY=0.30 w fR[Y].pR(d5 cl)mY+=0.15;C(fR[Y].dY(fR[E]cl||g0[Y].dY(g0[E]cl)mY+=0.25;iy-=mY*hN;C(a8[Y]<J){d5 .gg(E);V qO=!g0[Y jK;d5 dt C(qO t}}}bw bH z aD[fJ]fh z hM[E]>0.0f&&!fR[E jK)iy+=hM[E];C(iH[E]>0.0f&&!g0[E jK)iy+=iH[E];
}d5 .gg(E);a6(Y,il[E])C(d5 i1!g0[Y jK)iy-=iH[Y];d5 dt}H eD=(G==J?mG[E][J]bA)-cu+iy;o float*gi=nR[E];ap bS dW=0;c2=-1;c(Z,fE){C(g1&&((mI[Z]>=0&&mI[Z]!=E)||(G>1&&!fR[E].dZ(h9 h))))a9;C(kg&&h9 K+b6>qz)a9;H K=fH[Z]+gi[h9 h]+eD nH dW=h9 K+b6;c2=b4 .d+Z;}}T c2>=0;
};y oe=bd M,H ap,X dW,A c2)aY dz[M];aV oP=!bL?(ng|(br[M]>=0?(1ULL<<br[M]):0ULL)):0ULL,oO=b4 .aK^kn[E];A B=fM.rY(!bL?oP:oO,s(cG));C(B<0){B=s(cG);cG.a2({oP,oO,ap,-1,0,fJ,(dL)E});}A l=s(e7);e7 .a2({ap,dW,(dL)E,hA d,c2});hA d=l;++hA F;C(ap>hA ax)hA ax=ap;}w bL){
a4(aV a=iw ep{cM kA(a);C((P&lV[M])!=lV[M])a9 pg)oe(M,ap,dW,c2 an b5{gE ah++mf;y jR=bd E)->V{C(!dP fh||g5[E]==mf t g5[E]=mf;cM nZ[E]pg){nn[M]=ap;nl[M]=dW;nm[M]=c2;gE.bj(-ap,M);aT}dl};C(g1&&G>1){c(Z,fE)a6(E,ho[l5[Z].h])jR(E);}bw g1||(mP>0&&mP<=14)){fV a=dP n6}
b5{A rD=bH?3:(fE<=2?14:9);y lU=c8 o aO&K,A h){A i=0;a6(E,K)C(jR(E)&&++i>=h)bl;c(Z,fE){A h=h9 h;C(bH&&h<J)a6(E,ho[h])jR(E);lU(em[h],rD)r bH)fV a=dP bT&aD[fJ]n6 lU(gB[G],6);C(at)lU(cq?lW[G]:dz,8);C(s(gE)<(bH?3:oK))fV a=dP n6}A fT=g1&&G==1?s(gE):n(oK,s(gE));
en(gE,fT);c(B,fT){cM gE[fe;oe(M,nn[M],nl[M],nm[M])ev cG cK t V ej=(s(cG)>g6);C(ej)dV=m;A mU=ej?g6:s(cG);fP ah C(ej){c(B,s(cG))fP.bj(-hA ax+(js?rE*g9(hA P&nY)bA),B);en(fP,g6);}gG ah bp ah gG.eS(mU);y ik=c8 V v,bt<aq>&K z v){K ah K.eS(mU an;ik(hi,ly);ik(bL,lw);
ik(bH,lx);ik(kj,lv);ik(cq,lu);c(Z,mU){d4 O=cG[ej?fP[Z].fj:Z];A iU=s(bp)w ej&&!bL){pt bp.a2(e7[l])e0{j2 ah pt j2 .bj(-e7[l].O,l);A fT=n(s(j2),rf);en(j2,fT);c(W,fT)bp.a2(e7[j2[W].fj]);}gG.a2({O.P,O.aK,O.ax,iU,s(bp)-iU,-1,(dL)-1});C(hi){aq D=hW[O.M];D.da(O.D);
ly.a2(D);C(bL){aq e=eZ[O.M];e.gg(O.D);a6(K,bE[O.D])C(mm[K].pR(D cl)e.da(K);lw.a2(e)r bH){aq N=aD[O.M],e;N.gg(O.D);i8 e bT=ir bT&~D bT;a6(Y,ho[O.D])C(e i1!N i1!fR[Y].dY(e cl)N.da(Y);a6(Y,il[O.D])C(e i1!N i1!g0[Y].dY(e cl)N.da(Y);lx.a2(N)r kj){aq e=jj[O.M];
e.gg(hJ[O.D]);lv.a2(e)r cq){aq e=hU[O.M];e.gg(b9[O.D]);lu.a2(e)ev hi)hW.bi(ly);C(bL)eZ.bi(lw);C(bH)aD.bi(lx);C(kj)jj.bi(lv);C(cq)hU.bi(lu)r nc)*nc=ad()-el;C(bp cK t C(ki)*ki=!dV;fP ah c(B,s(bp))fP.bj(-bp[B].O,B);ek(dT(fP));C(om.N){lJ();om.N=j;}V eD=!gs&&!dV,jr=j;
A bW=n(s(fP),eD?8:24);cL c2=-1.0L;X aX=1LL<<62;bJ cS aB;c(Z,bW){A B=fP[Z].fj,M=bp[B].M;cS[0]=cS[J+1]=J;cS[J]=bp[B].h;dh(G,J-1,1){cS[G]=m1[G][M];M=m3[G][M]r gD)fy(cS+1,cS+J+1);h6 dK(cS,ff w a1)a9;C(d0)iK(cS,ai);
C((eD&&!Z)||(!eD&&(d0?(!jr||c2<0||eB(ai)>c2):(!jr&&F<aX)))z d0)c2=eB(ai);b5 aX=F;jr=m;cb(lz,cS);fl=i;jT=l;bk=F;}}T jr;bI rX(dp fA,H bK,A*lz,ks by){V eD=j;T op(g,fA,bK,J<=18?30000:4096,j,lz,fl,jT,bk,p,&eD,0.0,0,j)&&eD;}using qR=V(*)(H,H,H,A*,X&,X&,X&,H);bC V rm(qR jm by){
A S aB;n7 dG=j;C(jm(0.0,0.0,a7,S,ai,p)){eT(S);bv;}H g=cV(aI?eR:50000LL*(J-1)),x aM,a0=1e9;cj<9 d3 B z!jm(g,2.0e-6,a7,S,ai,p))aS;bv;C(d0){eT(S);C(dR+i>0){H cQ=cV(i);C(eo(cQ-g)<=g*1e-9){hm=m;bl(g*(dR+i)<1.0?x:a0)=g;g=pl?hy:cQ);C(x>0.0&&a0<=x*(1.0+1e-6))aS;a9;
}}b5{H mZ=a7,fM=a7*2.0;V a1=j bB O=0;O<28 d3 O z!jm(g,2.0e-6,fM,S,ai,p))aS;C(d0){eT(S);a1=m;bl mZ=fM;fM*=2.5 r a1)a4(A O=0;O<12 d3 O){H P=0.5*(mZ+fM)w jm(g,2.0e-6,P,S,ai,p))aS;C(d0){eT(S);fM=P e0 mZ=P;}}H cQ=cV(aI?eR:i);C(eo(cQ-g)<=g*1e-5)aS;g=pl?hy:cQ);}
T dG;bI ld(o aO&b7,dp fN,aO&fQ by,A cc=-1,A mt=-1,cZ*b6 er,cZ*bV er){A G=s(b7)w G){fQ ah aT}C(G==1){fQ=b7;aT}A O=G+1;H f3=1e-6;cZ P(O*O,0.0);C(cc>=0&&cc<J)gL{H Y=ae(cc,b7[B],g);P[G*O+B]nB r mt>=0&&mt<J)gL{H Y=ae(b7[B],mt,g);P[B*O+G]nB;}gL aY b7[B];c(W,G)C(B!=W&&!f6[E][b7 bx){
H Y=ae(E,b7[W],g)-fN*dM[E][b7 bx;P[B*O+W]nB;}}H ha=f3*40.0;gL{P[B*O+B]=1e18;c(W,G)C(B!=W&&f6[b7 aj[b7 bx)P[B*O+W]=ha;}P[G*O+G]=1e18;aO b0 w ox(O,O,P,b0,p,b6,bV)t aO b4(O,-1);ct d9;c(B,O)C(b4[B]<0){aO F bB a=B;b4[a]<0;a=b0[a]){b4[a]=1;F.a2(a);}d9 .a2(ch(F));
}a4(A D=s(d9);D>1 aF;--D){cM-1,f=-1,a=-1,a5=-1;H ap=1e30;c(B,s(d9))C(!d9[B]cK&&(M<0||d9[B]be<d9[M]be))M=B;d4 aD=d9[M];A di=s(aD);c(d,s(d9))C(d!=M&&!d9[d]cK){d4 gh=d9[d];A x=s(gh);c(B,di)aY aD[B],e6=aD[(B+1)%di];H hW=P[E*O+e6];c(W,x){A K=gh[W],pa=gh[(W+1)%x];
H b=P[E*O+pa]+P[K*O+e6]-hW-P[K*O+pa];C(b<ap){ap=b;f=d;a=B;a5=W;}}ab f<0)aS;d4 gh=d9[f];A x=s(gh);aO fu;fu.eS(x+di);aR(Z,0,a5)fu.a2(gh[Z]);f2(Z,di)fu.a2(aD[(a+Z)%di]);c7(Z,a5+1,x)fu.a2(gh[Z]);d9[f]=ch(fu);d9[M]ah}fQ ah fQ.eS(G);hD a4(d4 F:d9)C(!F cK){cM-1;
c(B,s(F))C(F[B]==G)M=B;C((M>=0)!=(b==0))a9;c7(Z,(M>=0?1:0),s(F)){A K=F[((M>=0?M:0)+Z)%F be];C(K<G)fQ.a2(b7[K]an T s(fQ)==G aw la(A*S z!b3||J<=2)T;X ai;fp(S,ai);A db=0;V kI=(d0);cL ax=kI?eB(ai):-1.0L;X aX=F;c7(e,1,J){A v=S[e],O=S[e+1],h=S[e==1?J:e-1];i+=bb[h][v]-bb[v][O];
l+=bn[h][v]-bn[v][O];F+=(mn-aN[v])*aC[v]-aN[v]*(iJ-aC[v]);C(d0){cL M=eB(ai)w kI||M>ax){kI=m;ax=M;db=e;aX=F;}}bw!kI&&F<aX){aX=F;db=e;ab db>0)l8(S+1,S+1+db,S+J+1)aw oD(A*S){hF Q;Q.fK(S);eK||ck>dB(1.035))T;H dX eq 35&&ck>aE i9 ge=-q0=0;H db bS f2(D,J)aY Q.b1,x=aZ,a0=aL;
a6(Y,bD[E])x=k(x,Q.cm+1);a6(Y,bE[E])a0=n(a0,Q.cm-1);aR(F,x,a0)C(F!=D){jN D,F,dD);X i,l,G;l9(Q,dD,i,l,G);C(G>=0)a9;H e=(g*i i7 l-a7*G)/(-G*a7);C(e>db&&Q.kM(dD)){db=e;ge=a;jU=a5;jV=ag;c4=i;dO=l;aX=G ev ge<0)aS;Q.kD(ge,jU,jV,c4,dO,aX);dX}eK){cb(S,Q.S);gJ}
bI kb(bg,o eU&aQ,dp bK,V aP by,V&cF,V&b4){cF=b4=j;A aH=s(aQ);C(aH<2||aH>13||et t A D=aQ.front().fq,N=aQ.back().fj,jw=Q.ci,kQ=Q.cg;V rd=(dE==aH);A cn[13],j3[13],eD[13],c1[13],h3[13];X hn[13],eJ[13];aa aq h1[13],hp[13];aV gA[13]={},nS[13]={};i0{A a=aQ[B].fq,a5=aQ[fe;
cn[B]=a5-a+1;j3[B]=Q.S[a];eD[B]=Q.S[a5];hn[B]=Q.bz[a5]-Q.bz[a-1];eJ[B]=Q.bO[a5]-Q.bO[a-1];A h=D,e=N-cn[B]+1;h1[B]fc hp[B]fc c(Z,cn[B])aY Q.S[a+Z];h=k(h,aZ-Z);e=n(e,aL-Z);h1[B]dt hp[B].gw(dI[E]cl;}c1[B]=h;h3[B]=e;}i0 c(W,B)C(h1[W].dY(hp[B]cl){gA[B]fZ W;nS[W]fZ B r rd)i0{
c1[B]=k(c1[B],D+g9(gA b2);h3[B]=n(h3[B],N-g9(nS b2);C(c1[B]>h3[B]t}bJ au aB,eA aB;X c4=Q.cU,dO=Q.c6,aX=ck;V ec=j;y bs=c8 o A*f){V h0=m;c(Z,aH)C(f[Z]!=Z){h0=j;aS r h0){b4=m;T;}cb(au,Q.S);cM D;c(Z,aH)aR(G,aQ[f[Z]].fq,aQ[f[Z]].fj)au[M++]=dv;h6 dK(au,ff w a1)T e1>aE)cF=m;
C(qZ(ai,c4,dO,aX,aP)){c4=i;dO=l;aX=F;ec=m;cb(eA,au an;y mN=bd B,A W)->H{T aP?0.0:ae(B==aH?jw:eD[B],W==aH+1?kQ:j3[W],g);};{H fF[14][14],pb[14],jD[14];i0{pb[B]=mN(aH,B);jD[B]=mN(B,aH+1);c(W,aH)fF[ds=B==W?-1e18:mN(B,W);}A g7=1<<aH;o H e4 bS aa H av[(1<<13)*13];
aa iO cB[(1<<13)*13];bJ jy[1<<13];aa X jz[1<<13];fill(av,av+g7*aH,e4);jy[0]=0;jz[0]=0;c7(P,1,g7){A h=P&-P,B=k9(h);jy[P]=jy[P^h]+cn[B];jz[P]=jz[P^h]+hn[B];}i0 C(!gA[B]&&D>=c1[B]&&D<=h3 b2 av[(1<<B)*aH+B]=pb[B];c7(P,1,g7-1){cM D+jy[P],d5=(g7-1)^P;V ix=j bB a=d5 ep C(M>h3[k9(a)]){
ix=m;aS r ix)a9;o H*kV=&av[P*aH];A gm[14],F=0 bB a=P ep{A h=k9(a);C(kV[h]>gN)gm[F++]=h r!F)a9;X r2=jz[P]bB a=d5 ep aY k9(a);C(M<c1[E]||M>h3[E]||(P&(A)gA[E])!=(A)gA[E])a9;H cu=-bK*r2*eJ[E],ap=e4;A hS=-1;c(Z,F){A h=gm[Z];H K=kV[h]+fF[h][E]nH hS=h;ab hS>=0){
A B=(P|(1<<E))*aH+E;C(ap+cu>av b2{av[B]=ap+cu;cB[B]=(iO)hS;}}}}A v=g7-1,h=-1;H ap=e4;i0 C(av[v*aH+B]>gN&&av[v*aH+B]+jD[B]>ap){ap=av[v*aH+B]+jD[B];h=B r h<0 t A f[14]bB Z=aH-1,F=v;Z>=0;--Z){f[Z]=h;cM cB[F*aH+h];F^=1<<h;h=M;}bs(f)r!ec t hh(Q.S+D,eA+D,gU(A)*(dE));
Q.fm(c4-Q.cU,dO-Q.c6,aX-ck,e3;gJ aT bI ro(bg,o eU&aQ,H g,V aP by){V cF=j,b4=j;C(aP)T kb(Q,aQ,0.0,a7,m,p h8;H bK=ck>=dB(0.96)?ns():a7;C(kb(Q,aQ,g,bK,j,p px kb(Q,aQ,g,k(a7,bK*0.35),j,p h8)aT C(b4||!cF t a4(H P:{2.5,8.0,25.0,90.0}z et)aS;C(kb(Q,aQ,g,bK*P,j,p h8)aT C(b4||!cF)bl dl}
bC eU pQ(cJ,aO bR){ek(dT(bR));bR.erase(unique(dT(bR)),bR.fd;eU ln;A F=D;a6(a,bR)C(a>=F&&a<N){ln.bj(F,a);F=a+1;}ln.bj(F,N);T ln;}bC eU mk(o bg,cJ,A aH,H g,V aP gQ,A me){A p5=dE;aH=n(aH,p5);g8 fD;fD.eS(p5-1);c7(G,D,N)aY dv,K=Q.S bZ;H O=aP?0.0:(ae(E,K,g));
C(me!=0&&ac*aC[K]>aN[K]*as)O-=(jH)*a7*20.0;C(me==2)O+=af.jg()*k(1e-4,hN*0.6);fD.bj(O,G);}aO bR;C(me==3&&s(fD)>aH-1){A m2=n(s(fD),3*(aH-1));en(fD,m2);c(B,m2)bi(fD[B],fD[cx B,m2-1)])e0 en(fD,aH-1);c(B,aH-1)bR.a2(fD[fe);T pQ(D,N,ch(bR));}aO jp(o bg,H g,A rz);
bC V qB(bg,cJ,o char*f4,dp bK,V&cF,V&b4){cF=b4=j;A cn=dE;C(cn<3 t bJ c5[q],dQ[q],br[q],cQ gI X k5 a3,k6 a3;cM 0,f=0;dm(f4[G]?c5[M++]:dQ[f++])=dv w M||!f||(ex*(f+1)>32768 t k5[0]=k6[0]=0;c(B,M){k5[d2=k5[B]+aN[c5 aj;br[B]=0;}c(W,f){k6[W+1]=k6[W]+aN[dQ bx;cQ[W]=0 r cw)c(B,M)c(W,f){
C(dI[c5 aj.dZ(dQ[W]))br[B]=W+1;bw dI[dQ bx.dZ(c5 b2)cQ[W]=k(cQ[W],B+1);}A h2=f+1,rt=(ex*h2*2;o H e4 bS aa H av[65536];aa iO cB[65536];fill(av,av+rt,e4);
A jw=Q.ci,kQ=Q.cg w br[0]&&aG[c5[0]]<=D&&D<=a8[c5[0]])av[h2*2]=ae(jw,c5[0],g)w cQ[0]&&aG[dQ[0]]<=D&&D<=a8[dQ[0]])av[3]=ae(jw,dQ[0],g);aR(B,0,M)aR(W,0,f){C((!B&&!W)||(B==M&&W==f))a9;A ax=(B*h2+W)*2;H iP=B?av[ax]:e4,iQ=W?av[ax+1]:e4;V iU=iP>gN,ce=iQ>gN w iU&&!ce)a9;
A bQ=D+B+W,ru=B?c5[B-1]:J,rv=W?dQ[W-1]:J;X bh=k5[B]+k6[W];y ii=bd Y,A cG){H ap=iU?iP+ae(ru,Y,g):e4;iO gC=0;C(ce){H K=iQ+ae(rv,Y,g)nH gC=1;}}H oR=ap-bK*(aC[Y]*bh);C(oR>av[cG]){av[cG]=oR;cB[cG]=gC;}};C(B<M&&W>=br[B]&&aG[c5 aj<=bQ&&bQ<=a8[c5 aj)ii(c5[B],((B+1)*h2+W)*2);
C(W<f&&B>=cQ[W]&&aG[dQ bx<=bQ&&bQ<=a8[dQ bx)ii(dQ[W],(B*h2+W+1)*2+1);}A ha=(M*h2+f)*2;H hY=av[ha]>gN?av[ha]+ae(c5[M-1],kQ,g):e4;H j4=av[ha+1]>gN?av[ha+1]+ae(dQ[f-1],kQ,g):e4;C(hY<gN&&j4<gN t A O=j4>hY,gG=M,np=f;bJ au aB;cb(au,Q.S);V h0=m;dh(G,N,D){iO bQ=cB[(gG*h2+np)*2+O];
A K=O?dQ[--np]:c5[--gG];C(K!=dv)h0=j;au[G]=K;O=(A)bQ r h0){b4=m;dl}h6 dK(au,ff w a1 t C(F>aE){cF=m;dl}eK&&!it(ai,Q.cU,Q.c6,ck)t hh(Q.S+D,au+D,gU(A)*cn);Q.fm(i-Q.cU,l-Q.c6,F-ck,e3;gJ aT bI qy(bg,cJ,o char*f4,dp p){H bK=ck>=dB(0.99)?ns():a7;V cF=j,b4=j;
C(kq,bK px kq,k(a7,bK*0.35)h8)aT C(b4||!cF t H x=bK,a0=bK*2.5 bB O=0;O<5 d3 O z kq,a0 h8)aT C(!cF)aS;x=a0;a0*=3.0 r!cF)a4(A O=0;O<4 d3 O){H iR=hy;C(kq,iR h8)aT(cF?x:a0)=iR;}dl bI rk(bg,H&g by gQ,V cs z J<6||et t ko;aa char f4 aB;y mE=c8 cJ z!qy(Q,D,N,f4,g,p)t bv;
dX aT};y mq=c8 cJ,A a,A a5){D=k(1,D);N=bm N);A h=dE,M=a5-a+1,f=h-M;C(h<4||M<1||f<1||(ex*(f+1)>32000 t nI h);aR(G,a,a5)f4[G]=1;T mE(e3;};A aH=(b3||hv>=80)?n(75,k(16,J/4)):n(48,k(12,hv/2));eq(cs?10:6)aF;++Z){y hQ=jp(Q,g,16);V a1=j;cj<n(s(hQ),Z?4:(cs?8:5))&&!a1 d3 B){
A P=hQ[B],D=k(1,P-aH+1),N=bm P+aH),E=S[P],K=S[P+1];c(W,n(3,dd[E]))eM[de[E]bx;C(M>P&&M-P<=125)N=k(N,bm M+6));}c(W,n(3,dc[K]))eM[dU[K]bx;C(M<=P&&P-M<=125)D=n(D,k(1,M-6));}bF((P-D+2)*(N-P+1)>32000 z P-D>N-P)++D;b5--N r mq(D,N,D,P)){a1=m;bl kz 2,dd[E])&&!a1 d3 W)eM[de[E]bx;
C(M<P&&P-M<=85){A f=31000/(P-ex-2,a=k(1,M-12);a1=mq(a,bm P+n(aH,k(8,f-(M-a)))),M,P-1 an kz 2,dc[K])&&!a1 d3 W)eM[dU[K]bx;C(M>P+1&&M-P-1<=85){A f=31000/(M-P)-2,a5=bm M+12);a1=mq(k(1,P-n(aH,k(8,f-(a5-ex))+1),a5,P+1,M-1)ev!a1)aS r cw&&!eC)eq(cs?4:2)aF;++Z)aY S[eL)],F=E;
aO az={E};bF(s(az)<36&&!bD[F]cK){F=bD[F][fb s(bD[F]))];az.a2(F);}F=E;bF(s(az)<36&&!bE[F]cK){F=bE[F][fb s(bE[F]))];az.a2(F);}cM s(az);C(M<3)a9;A x=J,a0=1;a6(a,az){x=n(x,al[a]);a0=k(a0,al[a]);}A P=bm M+30000/(ex),D=k(1,x-k(0,P-(a0-x+1))/2),N=bm D+P-1);D=k(1,N-P+1);
nI(dE));a6(a,az)C(al[a]>=D&&al[a]<=N)f4[al[a]]=1;mE(e3 r ad()<p){cM n(24,k(6,J/20)),P=bm M+28000/(ex),D=P>=J?1:eL-P+1),N=bm D+P-1);g8 K;K.eS(dE);dm K.bj(ae(S bf,bM,g)+ae(bM,S bZ,g)+af.jg()*k(1e-4,hN*0.5),G);A G=n(M,s(K)/2);C(G>=2){en(K,G);nI(dE));gL f4[K[fe]=1;
mE(e3;}}T dG;bI nb(bg,cJ,dp r3 by){A P=dE;C(P<8||P>180||et t C(!b3){dm C(aG[dv]>D||a8[dv]<N t aq b;b fc dm aY dv;C(b fh t b.gw(cX[E]cl;}}aO b7(Q.S+D,Q.S+N+1),b9 w ld(b7,g,r3,b9,p,Q.ci,Q.cg)t bJ au aB;cb(au,Q.S);c(B,P)au[D+B]=b9[B];
h6 C(!dK(au,ff t eK&&!it(ai,Q.cU,Q.c6,ck)t Q.fK(au);gJ aT}bC aO jp(o bg,H g,A ri z J<2)T{};g8 K;K.eS(J-1);c7(G,1,J)C(!(fr[dv]&&fr[Q.S bZ]))K.bj(ae(dv,Q.S bZ,g),G);C(K cK)c7(G,1,J)K.bj(ae(dv,Q.S bZ,g),G);A fT=n(ri,s(K));en(K,fT,m);aO e;e.eS(fT);c(B,fT)e.a2(K[fe);
T e;bI rs(bg,H&g,V gi,dF){l1(F>=D&&F<=N)t fi=Q.S;y lI=c8){gJ dX aT};X bN;jN N,F,dD)e1>N?(F<=a8[ba]):(F>=aG[b1])){l9(Q,dD,bN)ku Q.kM(dD)){Q.kD(dD,bN);T lI();ab gi&&N>D&&(F>N?(F<=a8[b1]):(F>=aG[ba]))){rS(Q,D,N,F,bN)ku Q.qI(D,N,F)){Q.qd(D,N,F,bN);T lI();ab gi&&F>N+1&&N>D){
X i,l,G;Q.kU(jO Q.kU(N+1,F,i,l,G);bU+=i;cW+=l;bh+=G;eQ(ci,ba,ci,b1,bU,cW);eQ(b1,f0,ba,cg,bU,cW);eQ(cg,my,bU,cW)ku Q.lh(e3&&Q.lh(N+1,F)){fy(Q.S+D,Q.S+N+1);fy(Q.S+N+1,Q.S+F+1);Q.fm(bN,D,F);Q.jo();T lI(an dl bI qr(bg by,A ay=18 z J<4 t ko,gi=(iI>0.35);C(gi)Q.jo();
H dX y kF=jp(Q,g,16);y iD=c8 dF){T rs(Q,g,gi,D,N,F);};y bs=bd x,A a0,V h4)aY S[x],K=S[a0];c(W,n(ay,dc[E])){A f=al[dU[E]bx;C(jI f>a0?f:f+1))aT}c(W,n(ay,dd[K])){A f=al[de[K]bx;C(jI f<x?f:f-1))aT}C(h4){a6(F,kF)C(jI F>a0?F:F+1))aT C(jI 1)||jI J))aT}dl};kw{A a=b1;
c(B,n(ay,dd[a]))pv aK=bs(D+1,M-1,m);bw M<D&&B<n(ay,8)){a6(F,kF)C(!aK&&F>=M&&F<D)aK=iD(M,F,D)w aK&&M>1)kz ay,dd[S[M-1]])&&!aK;++W){A f=al[de[S[M-1]]bx-1 pm r!aK&&D<J)kz ay,dc[S[D+1]])&&!aK;++W){A f=al[dU[S[D+1]]bx pm;ab aK){bv;bl}}eq n(s(kF),18)aF i9 D=kF[Z];
C(D<1||D>=J)a9;A a=b1;c(B,n(8,dd[a]))pv{a4(A F=M;F<=J pu bB F=1;F<=D pu;}bw M<D)a4(A f=M;f<D&&!aK;++f)aK=iD(M,f,D);C(aK){bv;bl}}a4(A N=2;N<=J d3 N){A K=ba;c(B,n(ay,dc[K]))eM[dU[K]aj;C(M<N-1&&bs(M+1,N-1,j)){bv;bl}}T dG cT rQ(o bg,dF,A f[3],A b0[3],X&bU,X&cW,X&bh){
dw=D;cz=N;dy=F;b0[0]=Q.f0;b0[1]=Q.b1;b0[2]=Q.ba;C(pj])r cz>dy){bi(cz,dy);bi(b0[1],b0[2])r pj]);}y jq=bd B){T B==dw?b0[0]:(B==cz?b0[1]:(B==dy?b0[2]:Q.S b2);};A b4[6]={dw-1,dw,cz-1,cz,dy-1,dy};A e6=(A)(unique(b4,b4+6)-b4);bU=cW=0;c(Z,e6){A G=b4[Z];
bU+=bb[jq(G)][jq(G+1)]-bb[dv][Q.S bZ];cW+=bn[jq(G)][jq(G+1)]-bn[dv][Q.S bZ];}X ce=Q.bz[cz-1]-Q.bz[dw],co=Q.bO[cz-1]-Q.bO[dw],fO=Q.bz[dy-1]-Q.bz[cz],bP=Q.bO[dy-1]-Q.bO[cz];y nk=bd ry,A mu,A mv){T aN[ry]*(co+bP+aC[mu]+aC[mv])+aN[mu]*(bP+aC[mv])+aC[mu]*ce+aC[mv]*(ce+fO);
};bh=nk(b0[0],b0[1],b0[2])-nk(Q.S[dw],Q.S[cz],Q.S[dy])ar V qk(o bg,o A f[3],o A b0[3]z!cw)aT y dA=bd Y){T Y==b0[0]?dw:(Y==b0[1]?cz:(Y==b0[2]?dy:Q.cm));};c(Z,3){a6(Y,bE[b0[Z]])C(dA(Y)<=f[Z]t a6(Y,bD[b0[Z]])C(dA(Y)>=f[Z]t}aT bI qs(bg by,A ay=14 z J<3 t ko;H dX a4(A D=1;
D<=J d3 D){A iN=b1;C(fr[iN])a9;c(jW,n(ay,dc[iN])){A N=al[dU[iN][jW]]+1;C(N<1||N>J||N==D||N<aG[iN]||N>a8[iN])a9;A h4=ba;C(fr[h4])a9;c(j8,n(ay,dc[h4])){A F=al[dU[h4][j8]]+1;l1 F==D||F==N||F<aG[h4]||F>a8[h4])a9;A mr=f0;C(D<aG[mr]||D>a8[mr]||fr[mr])a9;A f[3],b0[3];
X bN;rQ(Q,D,N,F,f,b0,bN)ku qk(Q,f,b0)){Q.S[dw]=b0[0];Q.S[cz]=b0[1];Q.S[dy]=b0[2];Q.fm(bN,dw,dy);gJ dX bv;goto r5;}}}r5:;}T dG;bI mF(bg,V aP by,V eb=j){ko;H dX y hP=c8){eK){gJ dX}};y kH=c8 hx)->V{C(aP)T bh<0;C(ck+bh>aE t T ck>aE||nN(Q,bN,g);}bB bQ=0;bQ<4 d3 bQ){
V ec=j;A r1=(aP||eb)?n(J-1,20):n(J-1,6)bB D=1;D<=J d3 D)aY b1 w aP&&ju()){A ge=-q0=0;H ax bS y iL=bd F){l1 F==D||F<aZ||F>aL)T;jN D n2 w kH(bN))T;H O=g*bU i7 cW-a7*bh;C(O>ax&&Q.kM(dD)){ax=O;ge=a;jU=a5;jV=ag;c4=bU;dO=cW;aX=bh;}};c(B,dc[E])eM[dU[E]aj;iL(M<D?M+1:M);
}c(B,dd[E])eM[de[E]aj;iL(M>D?M-1:M)r ge>0){Q.kD(ge,jU,jV,c4,dO,aX);hP();ec=bv;a9;}}a4(A cn=(aP||eb?1:2);cn<=r1&&D+cn-1<=J;++cn){A N=D+cn-1,K=ba;V bG=j;y kd=bd F)->V{l1(F>=D&&F<=N)||(F>N?F>ez:F<aZ)t jN N n2 w kH(bN)||!Q.kM(dD)t Q.kD(dD,bN);hP();aT};C(aP||eb){
A b9=(J>250&&cn>5)?2:1,jB=bm ez),j9=k(1,aZ);c7(G,D,N)jB=n(jB,a8[bM]+N-G);aR(G,N+1,jB)C(G-cn<aG[bM]){jB=G-1;bl a4(A F=N+1;F<=jB&&!bG;F+=b9)bG=kd(F);aR(G,D+1,N)j9=k(j9,aG[bM]-(G-D));dh(G,D-1,j9)C(G+cn>a8[bM]){j9=G+1;bl a4(A F=D-1;F>=j9&&!bG;F-=b9)bG=kd(F)e0{
cj<n(dc[E],24)&&!bG;++B)eM[dU[E]aj;bG=kd(M>N?M:ex;}cj<n(dd[K],24)&&!bG;++B)eM[de[K]aj;bG=kd(M<D?M:M-1);ab bG){ec=bv;bl}}kw aY b1,jA=bm aL);aR(N,D+1,jA)C(aG[ba]<=D){X bN;rT(Q,jO C(kH(bN)&&Q.qJ(e3){Q.qe(jO hP();ec=bv;E=b1;jA=bm aL)ev!aP&&ju()&&(!eC||eb||kN<=0)aF){
V aK=qr(Q,p,eC?10:(eb?20:14));C(aK){ec=bv;hP();}kN=aK?0:2;}bw kN>0)--kN;C((iI>0.45||aP||eb||jh<=0)aF){Q.jo();V aK=j;y mp=c8 cJ z N<=D+1||N>a8[b1]||D<aG[ba]t X bN;rR(Q,jO C(kH(bN)&&Q.lh(e3){Q.qc(jO Q.jo();hP();aK=ec=bv;aT}dl}w aP&&iI>0.45){kw aY b1;c(B,n(24,dd[E]))eM[de[E]aj;
C(M>D+1&&mp(D+1,M))aS;C(M<D-1&&mp(M+1,D))bl ab!aK||eb||aP)kw aR(N,D+2,J){C(N>a8[b1])aS;mp(e3;}jh=aK?0:5;}bw jh>0)--jh w aP&&ju()&&(eC||mS||eb||kO<=0)aF){V aK=qs(Q,p,(eC||mS)?16:10);C(aK){ec=bv;hP();}kO=aK?0:5;}bw kO>0)--kO w ec)bl T dG;bI rj(bg,H&g n3;C(b3){
aa o A qt[]={2,3,4,6,8};eq(cs?22:10)aF i9 b9=cx bm 22),bm cs?160:95)),D;C(at&&Z<6&&J>=30){A ay=qt[fb 5)],r0=cx 1,ay-1)*J/ay;D=d8(r0-b9/2+cx-8,8),1,J-b9+1)e0 D=eL-b9+1);H fN=(at&&(Z&1))?(Z%4==1?0.35:1.5)bA;C(nb(Q,D,D+b9-1,g,fN,p)){bv;dX}}}b5{eU ka bB O=1;O<=J;
){aq b{};A l=O;bF(l<=J&&!b.dZ(Q.S[l])&&!fr[Q.S[l]]){b.gw(cX[Q.S[l]]cl;++l r l-1>=O+1)ka.bj(O,l-1);O=(l==O)?O+1:l;}eq n(s(ka),cs?16:6)aF;++Z){y[D,N]=ka[fb s(ka))];C(dE<8)a9;C(dE>100){D=cx D,N-80);N=D+80;}H fN=at?(Z%3==0?0.0:(Z%3==1?0.35:1.2))bA;C(nb(Q,D,N,g,fN,p)){
bv;dX}}}T dG;bI qv(bg,V aP,H&g n3;y bs=c8 o eU&aQ z ad()<p&&ro(Q,aQ,g,aP,p)){bv;dX}};C(J>=3 aF){A aH=bm cs?12:10),kZ=k(2,aH/2);eU aQ bB D=1;D<=J-aH+1 aF;D+=kZ){aQ ah c7(G,D,D+aH)aQ.bj(G,G);bs(aQ)r J>aH){aQ ah aR(G,J-aH+1,J)aQ.bj(G,G);bs(aQ);ab J>12 aF){
bs(mk(Q,1,J,cs?13:12,g,aP,af,0));bs(mk(Q,1,J,12,g,aP,af,1));y hQ=jp(Q,g,24);eq n(s(hQ),cs?10:4)aF;++Z){aO bR={hQ[Z]};A rn=b3?J:n(120,k(20,hv/2))bB W=0;W<s(bR)&&s(bR)<12;++W){hD aY Q.S[bR[W]+b],count=nG;c(B,n(count,10)){cM b?Q.al[dU[E]aj:Q.al[de[E]aj-1;
C(M&&M<J&&abs(M-hQ[Z])<=rn&&find(dT(bR),M)==bR.fd{bR.a2(M);bl}ab s(bR)<4)a9;ek(dT(bR));bs(pQ(bR.front()+1,bR.back(),bR));}eq(cs?16:8)aF i9 b9=cx bm 18),J),D=eL-b9+1);bs(mk(Q,D,D+b9-1,cs?cx 11,13):11,g,aP,af,Z%4)an T dG;bI pH(bg,V aP n3;
H dX C(!aP&&ju()&&J>=6 aF z rk(Q,g,n(p,ad()+(p-ad())*0.55),af,cs))bv;C((b3||hv>=60)aF&&rj(Q,g,n(p,ad()+(p-ad())*0.45),af,cs))bv r qv(Q,aP,g,p,af,cs))bv;T dG aw pP(bg by gQ){bJ cv aB,cu[q];cb(cv,Q.S);y oj=bd&fs,A&eI,X&F){fs=eI=0;X i,l;dC{A D=cv[G];cu[D]=G;
fs+=k(0,aG[D]-G)+k(0,G-a8[D]);}am nF cu[E]>=cu[K])++eI;fp(cv,ai);};A fs,eI;X F;oj(fs,eI,F);y j3=bd B,A M,X a){T(a>aE?(a-aE)*a7*100.0 bA)+B*5.0+M*20.0;};H bp=j3(fs,eI,F),bs=ad()bB B=0;!aI;++B z(B&255)==0&&et)aS;H d6=2.0*pow(2.5e-4,n(cN(ad()-bs)/k(1e-4,p-bs)));
A D=eL),N=eL);C((fs||eI)&&fb 4)){eq 8&&D>=aG[cv[D]]&&D<=a8[cv[D]]i9 G=eL);C(G<aG[cv[G]]||G>a8[cv[G]])D=G;}N=d8(cx aG[cv[D]],a8[cv[D]]),1,J)r D==N)a9;bi(cv[D],cv[N]);A cG,dA;X bW;oj(cG,dA,bW);H e7=j3(cG,dA,bW);C(e7<=bp||af.qp()*d6<bp-e7){fs=cG;eI=dA;F=bW;
bp=e7 w fs&&!eI&&d0&&eT(cv)){Q.fK(cv);T;}}b5 bi(cv[D],cv[N]an V nA;cf iF{A Y,K;};aa dL bo a3[q+3];aa iF iv[2]a3[16];bJ lA[2]a3;aa float oI[4096];cf o1{cf lN{H d,M;};A S aB,al a3,ao a3;lN eH aB;X c0=0,fH=0;H f7=0,jt=0,fw=cN b8=0,j8=0,g4=0;
A eG[16],c1=0,cA=0,c9=0,hw=0,aX=0,jf=0,m6=0,ed=-1;V kG=j,g3=j,aP=j,he a3;A f[2048],hg[3000];gW&af;explicit o1(gW&e):af(e){cr(he cy(he));cr(eG cy(eG));c(B,4096)oI[B]=(float)log((B+0.5)/4096)ar H mX(){T oI[af.hO()>>52]ar H aK(H F)o{F*=j8;H a=F-b8;T F+(a+eo(a))*0.5*fw ar H ms()o{
T(H)fH-i4)aw km(H D,V eb){aa H iC a3 a3,fz a3,b6 a3,bV a3;f7=D;y fF=bd E,A K){T aP?0.0:ae(E,K,f7);};C(eb){H dP=k(dg,aI?e8:dg)*a7,cC=0,cP=0,P=1e-9;A dH=0;H cu=(dP>0.10)?n(3.5,ph am{H ak bS fa!gM){H Y=fF(E,K)-cu*eY[bu;gT=Y;ak=k(ak,Y);mx b5 gT bS fz[E]=ak;}b6[J]=bV[J]=0;
C(aP||!lq(J,iC,fz,cC,cP,dH,b6,bV,j))bY b6[B]=bV[B]f1{b6[J]+=b6[B]/J;bV[J]+=bV[B]/J;}am fa!gM)P=k(P,eo(fF(E,K)-b6[E]-bV[K]));b8=16000.0/P;j8=a7*b8;}i3 aR(K,0,J)bo[bu=(dL)k(-32000.0,((E==J||K==J?0.0:(gM?-1.0:fF(E,K)))-b6[E]-bV[K])*b8);hD am{A G=0;iF*F=iv[b][E]bB P=n(9,nG);
G<P;++G){A K=(b?dU:de)dn;F[G]={b?bo[K][E]:bo[bu,K};}F[G++]={b?bo[J][E]:bo[E][J],J};lA[b][E]=G;}oH();}aU oH(){fH=0;aR(G,0,J)fH+=ao[bM]=bo[bM][S bZ]aw jx(o A*D){X i,l;cb(S,D);fp(S,i,l,c0);eH[0]={0,0};al[J]=0;on(1,J);oH()cT on(l3 H a=eH[x-1].d,a5=eH[x-1].M;kx n9 a+=(H)aN[D];
a5+=(H)aC[D];eH[G]={a,a5};}}cO aU og(A E z E<J&&!he[E]){he[E]=m;f[m6++&2047]=E;}}cO V dY(o aO*Z,dF,A b)o{dm a6(Y,Z[S[G]])C(cm>=F&&cm<=b)aT dl}V kL(dF)o{py>a8[bM]t n0]t T gY<=l7?!dY(bE,D,N,N+1,F):!dY(bD,N+1,F,e3;}V qH(A D,A h,A F)o{
C(b3)aT c(G,h)C(F+G>a8[S[D+G]]||D+G<aG[S[F+G]]t T!dY(bE,D,D+h-1,D+h,F+h-1)&&!dY(bD,F,F+h-1,D,F-1)ar H bh(A B,A W,A G)o{o lN&D=eH[B],&N=eH[W],&F=eH[G];T(F.d-N.d)*(N.M-D.M)-(N.d-D.d)*(F.M-N.M)aw hu(dF,V bQ){A a=ci,a5=b1,ag=ba,Y=cg,M=f0,e=S[F+1];c0+=(X)bh(D-1,N,F);
fH-=ao[a]+ao[M]+ao[ag];ao[a]=bo[a][Y];ao[M]=bo[M][a5];ao[ag]=bo[ag][e];fH+=ao[a]+ao[M]+ao[ag];nE on(D,F);C(bQ)a4(A K:{dD,Y,M,e})og(K);C(ed>=0&&ed<2997){hg[ed++]=D;hg[ed++]=D+F-N-1;hg[ed++]=F;}}aU pV(){A aW=ed;ed=-1;bF(aW>0){aW-=3;hu(hg[aW],hg[aW+1],hg[aW+2],j an aU ot(V bQ){
hu(c9,g3?c9+hw-1:hw,g3?aX+hw-1:aX,bQ);C(g3)hu(c9,aX-1-hw,aX-1,bQ)ar V pT(H v z!kG&&cA&&fb cA+1)t C(kG)g4=v;++cA;T m cT oi(A i,A B,A W,A G,V a1){H v=i+jt-i4+bh(B,W,G));C((v>g4)&a1)C(kL(B+1,W,G)&&pT(v)){c9=B+1;hw=W;aX=G;g3=j;}}cO aU mH(eu b){
A co=al[E]-b,D=S[co],ag=S[co+1],ce=ao[D]+c1,cC[16],ls=0;o iF*F=iv[b][E]pr{cC[ls]=G;ls+=F[G].Y-eG[G]>ce;}c(a,ls){A G=cC[a],a5=F[G].K,bP=b?al[a5]:(a5==J?J:al[a5]-1),Z=S[bP+b];C(bP==co||Z==J)a9;A mL=F[G].Y-eG[G]-ao[D]-ao[S[bP]],fO=c1-mL,cP[16],lt=0,x=n(co,bP),a0=k(co,bP);
V fQ=(co<bP)!=(b==1);o iF*l=iv[b][Z]bB P=0,aW=lA[b][Z];P<aW;++P){cP[lt]=P;lt+=l[P].Y-eG[P]>fO;}c(e,lt){A P=cP[e],Y=l[P].K,dk=b?cm:(Y==J?J:cm-1),K=S[dk],B=n(x,dk),W=k(a0,dk);V a1=fQ?(dk<x)|(dk>a0):(dk>x)&(dk<a0);
oi(mL+l[P].Y-eG[P]-ao[K]+(b?bo[D][S[dk+1]]:bo[K][ag]),B,co+bP+dk-B-W,W,a1);}o dL*jD=bo[b?D:Z];A gf=b?Z:ag;y k1=bd dk,A B,A W,A h){A K=S[dk];oi(mL+jD[S[dk+1]]+bo[K][gf]-ao[K],B,W,h,m);};C(fQ){a4(A h=a0+1,v=bm a0+6);h<=v;++h)k1(h,x,a0,h)bB h=x-1,v=k(0,x-6);
h>=v;--h)k1(h,h,x,a0)e0{A v=n(a0-1,x+6);aR(h,x+1,v)k1(h,x,h,a0)bB h=a0-1,P=k(v+1,a0-6);h>=P;--h)k1(h,x,h,a0 an}aU lk(eu b){A a=b?al[E]-1:al[E]+1;C(a<1||a>J)T;o iF*l=iv[b][E];A ce=ao[b?S[a]:E]+c1 pr C(l[G].Y-eG[G]>ce&&l[G].K!=J){A a5=al[l[G].K];c7(h,1,4){
A D=n(a,a5)-b*(h-1),F=k(a,a5)-b*(h-1),v=D+h-1,B=F+h-1 e1-D<=h||D<1||B>J)aS;A Y=bo[ci][f0]+bo[S aj[S[v+1]]+bo[S[F-1]][b1]+bo[S[v]][S[d2]-ao[ci]-ao[S[v]]-ao[S[F-1]]-ao[S aj-eG[G];o lN&c5=eH dx,&c6=eH[v],&k8=eH[F-1],&ip=eH[B];
H iV=c6 .d-c5 .d,id=c6 .M-c5 .M,oS=k8 .d-c6 .d,jc=k8 .M-c6 .M,bk=ip.d-k8 .d,oY=ip.M-k8 .M;H K=Y+jt-i4+bk*(jc+id)+oS*id-iV*(jc+oY)-oS*oY);C(K>g4&&qH(D,h,F)&&pT(K)){c9=D;hw=h;aX=F;g3=m;}}}}cO A m9(eu b)o{T iv[b][E][0].Y-ao[b?S[al[E]-1]:E];}V qq(H Z){
A h=cx 2,bm 32)),M=eL-h+1),N=cx M,M+h-2),F=M+h-1,a=S[M-1],ag=ba,a5=f0;H i=bo[a][cg]+bo[a5][S[M]]+bo[ag][S[F+1]]-ao[a]-ao[ag]-ao[a5]+i4)-i4+bh(M-1,N,F));C(i<=Z||!kL(M,N,F)t hu(M,N,F,j);aT}aU di(){kG=m;c1=0;bF(jf!=m6)aY f[jf++&2047];he[E]=j;c(i,50){g4=1e-3;
c9=0;jt=i4);mH(E,0);mH(E,1);C(eC){lk(E,0);lk(E,1)r!c9)aS;ot(m an kG=j;}};bC H rp(bg gQ){fi=Q.S,*al=Q.al;cZ fv;H gC=k(hN*0.55,jC*0.7),hY=hZ(Q.cU,Q.c6,ck);eq 350&&fv be<180 i9 D=eL),E=b1,F;C(dc[E]&&(Z&1)){F=al[dU[E][af.oa(dc[E])]]e1<D)++F;}bw dd[E]){
F=al[de[E][af.oa(dd[E])]]e1>D)--F e0 F=cx aZ,aL)e1==D||F<aZ||F>aL)a9;jN D n2;H hX=hZ(Q.cU+bU,Q.c6+cW,ck+bh)-hY;C(hX<-1e-9&&hX>-0.2)fv.a2(-hX)r fv be>=16){A f=s(fv)/2;iT(fv ew,fv ew+f,fv.fd;gC=fv[f]*0.55;}T d8(gC,8e-5,0.04)aw pG(bg,H fS,H ml gQ){
H bs=ad(),lG=k(1e-3,fS-bs),gC=rp(Q,af),d6=0,ee bS aa o1 d(af);A mM=0,hH=0;X fl=Q.cU,ai;k7 h1;V hq=j;d.aP=!aI&&ck>aE;d.fw=d.aP?0.0:(ck>aE?8.0:1.0+hr);H lP=gC*0.5,lQ=gC*0.15;C(d.aP){lP=0.02/J;lQ=1e-9;}cb(d.S,Q.S);d.km(cV(Q.cU),m);d.jx(Q.S);y nO=c8 z hq){hq=j;
fp(h1 bX,ai);iK(h1 bX,ai an;y mi=c8 z d.c0<=aE){H v=(H)d.fH-d.j8*d.c0;C(v>ee){ee=v;cb(h1 bX,d.S);hq=m;}}};V di=j;iM bq=0;H ii=0.2;y no=c8){nO()i5(di||(bq&8191)==0)&&jS(d.S,gV bX,cV(eR))&&di){d.jx(gS ee bS}fp(d.S,ai);H D=cV(i);C(llabs(i-fl)>k(5000LL,(dR+fl)/8)){
fl=i;kS(D);d.km(D,m);ee bS}bw eo(D/d.f7-1)>0.02){d.km(D,j);ee bS}};a4(;;++bq z(bq&127 pn fS||(d.aP&&aI))aS;H cB=(e5-bs)/lG;d6=lP*pow(lQ/lP,cB)*d.b8;c(G,10)d.eG[G]=(A)(d6*log(1.0+G));C(hH>=64&&!d.aP){H gp=(H)mM/hH;mM=hH=0;
C(cB>0.88?(gp>0.0||d.c0>aE):gp>0.3)d.fw=n(1e6,d.fw*(cB>0.88?1.6:1.25));bw gp<0.08&&d.c0>=dB(0.97))d.fw=k(0.25,d.fw*0.85)r cB>ii&&aI&&!d.aP){ii+=0.1;d.jx(gS ee bS}C((bq&1023)==0&&!d.aP)no();}++hH;mM+=d.c0>aE;d.g4=d6*d.mX();d.cA=d.c9=0;d.jt=d.aK((H)d.c0);d.c1=(A)(d.g4-0.25*d6);
A E=fb J),b=bq&1;c(f,3){A K=fb J);C(d.m9(K,b)>d.m9(E,b))E=K r eC&&fb 5))d.lk(E,b);b5 d.mH(E,b);V bG=d.c9>0;C(bG)d.ot(j);bG|=d.qq(d6*d.mX());C(bG)mi()r!aI||ml<=fS){Q.fK(d.S);T;}d.jx(gS fp(d.S,ai);d.km(cV(i),j);cr(d.eG cy(d.eG));d.fw=k(d.fw,4.0);dC d.og(d.bM);
d.di();ee bS mi();bs=ad();lG=k(1e-3,ml-bs);H ji=d.ms();di=m;a4(bq=0;;++bq z(bq&31 pn ml)aS;C((bq&1023)==0){no();ji=d.ms();}d6=lQ*pow(0.3,(e5-bs)/lG)*d.b8;}A a=cx 1,4),a5=cx 1,4),ag=cx 1,4),aW=a+a5+ag;C(aW>J)a9;A D=eL-aW+1),o7=eL-aW+1);y jl=bd G){T(d.bM==J?0:d.m9(d.bM,0));
};y ob=bd G){T jl(G-1)+jl(G+a-1)+jl(G+a+a5-1)+jl(G+aW-1);};C(ob(o7)>ob(D))D=o7;A N=D+aW-1 w d.kL(D,D+a-1,N))a9;d.ed=0;d.hu(D,D+a-1,N,m)w d.kL(D,D+a5-1,D+a5+ag-1)){d.pV();bF(d.jf!=d.m6)d.he[d.f[d.jf++&2047]]=j;a9;}d.hu(D,D+a5-1,D+a5+ag-1,m);d.di();H gv=d.ms();
C(d.ed>=2997||gv>=ji||gv-ji>d6*d.mX()){ji=gv;d.ed=-1;mi()e0 d.pV(an bC aU qm(bg by gQ){eK)T;mF(Q,m,hG(p,0.14),m);eK)T;pH(Q,m,hG(p,0.14),af,m);eK)T;pG(Q,p,p,af);eK)gJ bw!aI aF)mF(Q,m,p,m)aw hl(fi){aa char cF[1<<16];char*M=cF;dC{C(G>1)*M++ =' ';A K=bM+1,mo=0;
char Z[8];bF(K){Z[mo++]=(char)('0'+K%10);K/=10;}bF(mo)*M++ =Z[--mo];}*M++ ='\n';fwrite(cF,1,(size_t)(M-cF),stdout);}cf gX{k7 S;n7 a1=j,fI=j;cL bR=-1;A cp=0;};cf o0{H eV,qM;};cf nz{H eV;o A*r4;};H nX(eu,A,aU*M){A P=*(o A*)M;
T P==0?-(H)aL*1e6-gP:P==1?(H)aZ*1e6+gP:P==2?-(H)gP:P==3?(H)gP:P==4?-(H)gk[E]:(H)gk[E];}H rN(eu cB,A G,aU*M){d4 F=*(o o0*)M;T(cB<J?ae(cB,E,F.eV)bA)-F.qM*0.002*gk[E]/J+(aL-G<5?1e-4/k(1,aL-G+1)bA);}H rL(eu cB,A,aU*M){d4 F=*(o nz*)M;
T((cB<J&&F.r4[cB]==E)?10.0 bA)+(cB<J?ae(cB,E,F.eV)bA)-0.0004*(at?(H)gk[E]:0.5*(aZ+aL))/J;}H rO(eu,A,aU*M){T-gk[E]+((gW*)M)->jg()*100.0 aw l6(fU,o A*D,A cp){gX O;cb(O.S bX,D);O.cp=cp;dK(O.S bX,l2,O.a1)w O.a1)T;O.fI=O.d0;C(O.fI){O.bR=eB(l2);iK(O.S bX,l2);}
aJ.a2(ch(O))ar V qL(o gX&D,o gX&N){T D.fI!=N.fI?D.fI>N.fI:(D.fI?D.bR>N.bR:D.F<N.F)aw mj(fU){c7(B,1,s(aJ)){gX G=ch(aJ b2;A W=B;bF(W>0&&qL(G,aJ[W-1])){aJ[W]=ch(aJ[W-1]);--W;}aJ[W]=ch(G an bC aU oG(fU,o A*aA,dp p,A cp,A fE,V rb){h6 dK(aA,ff;C(a1){gH,cp);T;}bJ au aB,bQ[q],dA[q];
C(cw){H bK=at?(rb?a7*3.0:a7)bA;hD{cb(au,aA);dC bQ[au[G]]=G;A O=b?-1:1;bY aY dN[b?J-1-B:B],P=b?J+1:0,M=bQ[E];a6(Y,(b?bE[E]:bD[E]))P=b?n(P,bQ[Y]):k(P,bQ[Y]);C(b?(M>P):(M<P)){A N=P,e=b?k(1,aZ):bm aL);H ax bS X hn=0,eJ=0 bB f=M+O;b?(f>=e):(f<=e);f+=O){A Y=au[f];
hn+=aN[Y];eJ+=aC[Y];C(b?(f<=P):(f>=P)){A a=b?au[f-1]:Y,a5=b?Y:au[f+1];X bh=b?(ac*eJ-as*hn):(as*hn-ac*eJ);H b8=ae(a,E,g)+ae(E,a5,g)-ae(a,a5,g)-bK*bh;C(b8>ax){ax=b8;N=f;}}}a4(A G=M;G!=N;G+=O){au[G]=au[G+O];bQ[au[G]]=G;}au[N]=E;bQ[E]=N;}}dK(au,ff;C(a1 z F>aE&&at)oD(au);
l6(aJ,au,cp)ev fE>0){fill(dA,dA+J,-1);c7(G,1,J)C(!f6[aA[G]][aA bZ])dA[aA[G]]=aA bZ;nz hV{g,dA};C(iu(au,m,rL,&hV,fE,p))l6(aJ,au,cp an bC X mD(fU,o aO&f8,H g,A cp by,cZ*rB er,cZ*rC er z et)T-1;aO jZ w ld(f8,g,0.0,jZ,p,-1,-1,rB,rC))T-1;X i=0;cj+1<J;++B)i+=bb[jZ aj[jZ[d2];
bJ aA aB;n8 bY aA[d2=jZ[B];C(b3){la(aA);gH,cp);C(iI>0.7){fy(aA+1,aA+J+1);la(aA);gH,cp+100 an b5 oG(aJ,aA,g,p,cp,40,j);T i aw q9(fU,o ct&hb,dp p,A cp,H fN z et)T;bJ aA aB;n8 cM 1;a4(d4 i:hb){aO O;A l=M>1?aA[M-1]:-1;C(s(i)<=1||!ld(i,g,fN,O,p,l,-1))O=i;
a6(E,O)aA[M++]=E r M==J+1)oG(aJ,aA,g,p,cp,(!eh||!cw)?32:0,m)aw oZ(fU,dp p,o cZ&b6,o cZ&bV){V ou=(s(b6)>=J&&s(bV)>=J);aa V gp[q];A gv f1{gp[B]=((aC[B]*mn+aN[B]*iJ)*a7<0.02);gv+=gp[B];}cZ nd=b6,ne=bV;y kR=c8 ct go,H bK,A cp,H fN,V rr=j z!ou||go be<2||et)T;bJ hT[q];
X d7[32],ca[32],bz[32],eJ[32];H gt[32],hd[32],ce[32],fO[32]bB cR=0;cR<4 d3 cR){A br=s(go);C(br<2||br>32)aS;c(F,br){d7[F]=ca[F]=0;a6(E,go[F]){hT[E]=F;d7[F]+=ac;ca[F]+=as;}}bz[0]=eJ[br-1]=0;c7(F,1,br)bz[F]=bz[F-1]+d7[F-1];dh(F,br-2,0)eJ[F]=eJ[F+1]+ca[F+1];
V kY=(cR==0&&gv>0&&gv<J/2);ct oN(br);A bG=0;am{c(F,br)gt[F]=hd[F]=ce[F]=fO[F]bS fa K!=E&&(!kY||!gp[K])){A F=hT[K];H kk=ae(K,E,g)+nd[K],kl=ae(E,K,g)+ne[K];C(kk>gt[F]){hd[F]=gt[F];gt[F]=kk;}bw kk>hd[F])hd[F]=kk;C(kl>ce[F]){fO[F]=ce[F];ce[F]=kl;}bw kl>fO[F])fO[F]=kl;
}A aX=hT[E];H ax bS c(F,br)C(gt[F]>-1e29){X r8=d7[F]-(hT[E]==F?ac:0),S=ca[F]-(hT[E]==F?as:0);H qa=(rr&&hd[F]>-1e29)?(0.5*(gt[F]+hd[F]+ce[F]+fO[F])):(gt[F]+ce[F]);H b8=qa-bK*a7*(as*(bz[F]+(r8>>1))+ac*(eJ[F]+(S>>1)));C(b8>ax){ax=b8;aX=F;}}bG+=(aX!=hT[E]);oN[aX]es}
go ah a4(y&i:oN)C(!i cK)go.a2(ch(i))w bG)aS r go be>=2)hB go,g,p,cp,fN);};ct aQ;cj<J;){A W=B+1;bF(W<J&&aN[bc aj*aC[bc bx==aN[bc bx*aC[bc aj)++W;aQ.bj(bc+B,bc+W);B=W r aQ be>=2&&aQ be<=32){hB aQ,g,p,31,0.0);C(aQ be<=16 z ou aF){A O=J+1;cZ P(O*O,0.0),nt,nu;
aO e;bY{P[B*O+B]=1e18;c(W,J)C(B!=W)P[W*O+B]=-ae(B,W,g);}P[J*O+J]=1e18;C(ox(O,O,P,e,p,&nt,&nu))bY{nd[B]=0.5*(b6[B]+nu b2;ne[B]=0.5*(bV[B]+nt b2;}}kR(aQ,cN 30,0.0,j);kR(aQ,cN 130,0.0,m an a4(A ay:{2,3,4,6,8,12,16})C(ay*3<=J aF){ct c4;c(B,ay)c4 .bj(bc+B*J/ay,bc+(B+1)*J/ay);
hB c4,g,p,32+ay,0.25);C(ay<=3 aF)hB c4,g,p,160+ay,1.8);C((ay==2&&io<dB(0.75))||(ay>=3&&ay<=8)){kR(c4,cN 140+ay,0.35,j);C(ay<=6)kR(c4,2.2,150+ay,0.6,j)r ay==8)a4(A v=0;v<3 d3 v){H dV=(v==0?0.005:(v==1?0.02:0.06))*aE;ct gF;cj<J;){aO i;X oq=0,os=0,ih=0;bF(B<J)aY bc[B];
X gB=ac*os-as*oq w i cK&&ih+gB>dV)aS;ih+=gB;oq+=ac;os+=as;i es++B;}gF.a2(ch(i))r gF be>=2&&gF be<=40)hB gF,g,p,170+v,0.4 an}bC aU rF(fU,H&g by){aO f8(J);iota(dT(f8),0);cZ b6,bV,ke,kf;X gq=mD(aJ,f8,g,20,p,&b6,&bV);C(gq>=0&&g*(dR+gq)<0.94 aF){H x=g,a0=n(g*25.0,cV(gq));
cL c2=aI?gb:-1.0L;cj<(b3?7:4)&&a0>x*(b3?1.015:1.05)aF;++B){H P=hy;X i=mD(aJ,f8,P,29,p,&ke,&kf);C(i<0)aS;(P*(dR+i)<1.0?x:a0)=P i5 gb>c2){c2=gb;b6=ke;bV=kf;}}g=hy;C(b3 aF&&mD(aJ,f8,g,29,p,&ke,&kf)>=0){b6=ch(ke);bV=ch(kf);ab b3&&at&&J>=20)oZ(aJ,g,p,b6,bV)w b3 aF){
y iL=c8 o ct&hb,A pS z hb be<2||et)T;cM 1,ak=0;a4(d4 i:hb){A O=s(i),a0=M+O-1;ak=k(ak,O);a6(E,i)C(aZ>a0||aL<M)T;M=a0+1 r M!=J+1||ak<4)T;hB hb,g,p,pS,at?0.25 bA);C(at&&ak>=24 aF){ct aQ;V b9=j;a4(d4 i:hb){A O=s(i);V mQ=(O>=24);C(mQ&&cw){aq b{};a6(E,i)b.gw(cX[E]cl;
a6(E,i)C(b fh){mQ=j;aS;ab!mQ){aQ.a2(i);a9;}b9=m;y D=i;ek(D bX,D bX+O,iE);aQ.bj(D ew,D ew+O/2);aQ.bj(D ew+O/2,D.fd r b9)hB aQ,g,p,pS+2,0.35 an;A ov=0 w eh){bJ gf aB,eZ aB;cr(gf cy(A)fX;cr(eZ cy(A)fX;bY{++gf[aG aj;++eZ[a8 aj;}dC{gf[G]+=gf bf;eZ[G]+=eZ bf;}ct j5;
A eI=0;dC C(gf[G]==G&&eZ[G]==G){aO N;bY C(aG[B]>eI&&a8[B]<=G)N.a2(B);j5 .a2(ch(N));eI=G r j5 be>=2&&j5 be<=40){ov=s(j5);iL(j5,50);ab cw aF){A P=*max_element(fo,fo+J);C(P>=1&&P<=30&&P+1!=ov){ct p6(P+1);bY p6[fo aj.a2(B);iL(p6,56);
ab at&&J>=20&&iq<=J&&eh&&!cd aF)oZ(aJ,g,hG(p,0.22),b6,bV an V nA;bC aU rG(fU,H g,V cR gQ){bJ aA aB,eA aB;H p=d1*0.56,eE<=64?n(0.95,fk*0.25):n(1.32,fk*0.34));V nQ=(!b3&&(cR||(at&&eE<=64)))||(b3&&cR&&at);H pc f1 pc+=k3[B]-k2[B]+1 i5!eC&&eE>64&&!eh&&pc>0.6*J*J)nQ=j;
C(nQ aF){H c9=aI?cV(eR):g,mV=0.02;n7 kh=j;A qj=k(512,96000000/k(1,J*36));y hI=c8 H f7,H bK,A qi,V gs,A rq,H qx,A qb,V gD,A*oT er z et t V E=j;H nT aM w op(f7,2.0e-6,bK,n(qi,qj),gs,aA,ai,p,&E,qx,qb,gD,&nT)t mV=k(0.008,nT)e1>aE&&at){oD(aA);V a1;dK(aA,ff;}gH,rq);
kh=E;C(oT)cb(oT,aA);aT};C(eE<=64){A gd=d8(450000/k(1,J*k(8,eE)),220,900);H mb=(cR&&at)?0.5 bA,mg=at?a7 bA;A is=cR?2:0;y kC=c8 H D){T cR?D bA;};V ei=hI(kC(c9),mg,gd,m,70,mb,cR?1:0,j,eA);H gj=mV kv;A fB=gd w kh aF){fB=d8((A)(gd*((p-ad())*0.45/gj)),gd+120,eE<=40?18000:4000);
ei=hI(kC(c9),mg,fB,m,71,mb,is,j,eA)||ei kv r ei&&kh&&d0 aF){H kE=cV(i);V rc=(aE==dg);cj<(cR?3:1)aF;++B z!hI(kC(kE),a7,k(3000,fB),rc,73+B,0.0,0,j)||!kh||F>aE)aS w cR){hm=m;bl H cQ=cV(i);C(eo(cQ-kE)<=kE*1e-7){hm=m;bl kE=cQ;ab!hm aF){
A lf=d8((A)(gd*((p-ad())*0.85/gj)),220,n(fB,2400));C(hI(kC(c9),mg,lf,m,72,mb,is,m)&&ei)jS(eA,aA,c9);C(at&&cR aF){gR a7*3.0,n(1100,gd*2),m,76,cN 2,j)i5 e8>=dB(0.96)aF)gR a7*10.0,n(900,gd*2),m,77,cN 2,j an}b5{H rP=p;p=hG(p,0.52);V p7=!b3&&hI(g,0.0,1400,m,78,0.0,-1,j);
p=rP;A gc=b3?180:(cd?320:(eE<=120?640:380));H jc=lo>dB(0.95)?5.0:(lo>dB(0.85)?2.0:1.0);H k0=at?(cd?a7*jc:a7)bA,qw=at?(cd?(eY==f9?0.50 bA):0.75)bA;cL cS=aI?gb:-1.0L;V ei=gR k0,gc,m,70,qw,cd?0:1,j,eA);H gj=mV;X p4=F;
V rh=ei&&cS>0.0L&&(b3?(F>aE||eB(ai)<cS*0.992L):((!cd||p7)&&d0&&eB(ai)<cS*0.975L))kv w rh aF){H e=p-ad();A nW=(A)(gc*(e*0.45/gj)),iS=(A)(gc*(e*0.80/gj)),fB=gc,is=cd?0:2;H oM=cd?((!ei||p4>aE)?k0*1.8:k(a7,k0*(p4<dB(0.995)?0.65:0.80))):k0;H oL=at?(cd?(eY==f9?0.75 bA):1.0)bA;
C(nW>=gc+60||(cd&&iS>=220)){fB=d8(nW,n(iS,cd?220:gc+60),n(iS,cd?1400:2200));ei=gR oM,fB,m,71,oL,is,j,eA)||ei kv;}H fx=p-ad();C(fx>=gj*0.40){A lf=d8((A)(gc*(fx*0.85/gj)),180,n(fB,cd?1100:1600));
C(gR oM,lf,m,72,oL,is,m)&&ei)jS(eA,aA,c9)r at&&!cd&&aI&&e8>=dB(0.96)aF)gR a7*3.5,n(1000,fB),m,76,cN 2,j);C(eC&&aI&&at&&!p7){p=d1*0.64,1.05);V a1=gR 2*a7,800,m,79,cN 2,m,eA);C(gR 2*a7,720,m,79,cN 2,j)&&a1)jS(eA,aA,c9 an ab aJ cK){gX O;O.S[0]=O.S[J+1]=J;bY O.S[d2=dN[B];
dK(O.S bX,l2,O.a1);aJ.a2(ch(O));}mj(aJ)w aI){od(m,d1*0.52,0.15));li();C(cw)nr(d1*0.56,0.12));H iX=d1*0.62,0.22)bB f=0;f<3&&ad()<iX;++f){A P=f==0?4:(f==1?2:5);C(iu(aA,f<2,nX,&P,128,iX))gH,80+f);}mj(aJ)bB e=0;!aI i2*0.90;++e){A oz=n(e,s(aJ)-1);hF Q;
Q.fK(aJ[oz].S bX)w aJ[oz].a1)pP(Q,d1*0.94,0.6),af);b5{qm(Q,d1*0.90,0.45),af);eK&&eT(Q.S))aS;C(e>=2&&!aI)pP(Q,d1*0.94,0.6),af)r e>=6&&!aI i2*0.88&&iu(aA,m,rO,&af,32,d1*0.90,0.08))){gH,85+e);mj(aJ)ev aI&&at&&e8>=dB(0.988)){H ax aM,hY=hZ(eR,lZ,0);
a4(d4 aD:aJ)C(!aD.fI&&aD.a1&&aD.F>e8){H nv=(aD.F-e8)*a7,hX=hZ(aD.i,aD.l,0)-hY;C(nv>1e-4&&hX>0.0)ax=k(ax,hX/nv);}hr=d8(ax-cN 0.0,40.0);C(e8>=dB(0.995))hr=k(hr,3.0);}bI nA{bJ fn aB,mO[q][2],el[q][2],aA aB;aa X c4[q][2],dO[q][2],aX[q][2];aa int8_t oX[q][2],az[q];
A P=0,b=0;fn[0]=0;aV pB=0,pC=0,hp=0,pK=0;dC{pB^=kn[hL[G]];pC^=kn[iG[G]];hp+=mw[hL[G]];pK+=mw[iG[G]];C(pB==pC&&hp==pK)fn[++P]=G r P<2 t X p8=hs;c(B,P){A x=fn[B]+1,a0=fn[d2;kx C(hL[G]!=iG[G]){++b;bl c(F,2){o A*f=F?iG:hL;X a=p8,aD=0,i=0,l=0;kx aY f[G];aD+=as*a+ht[E]*ac;
a+=ac;C(G<a0){i+=bb[E][f bZ];l+=bn[E][f bZ];}}c4[dq=i;dO[dq=l;aX[dq=aD;mO[dq=f[x];el[dq=f[a0];}kx p8+=aN[hL[G]]r b<2 t n8 V dG=j;cL c2=aI?gb:-1.0L;y m8=c8 H bK,X&bk,V&dj)->V{y ao=bd B,A F){T g*c4[dq i7 dO[dq-bK*aX[dq;};H av[2]={ao(0,0),ao(0,1)};c7(B,1,P){
H b7[2];c(F,2){H iP=av[0]+ae(el[B-1][0],mO[dq,g),iQ=av[1]+ae(el[B-1][1],mO[dq,g);oX[dq=iQ>iP;b7[F]=k(iP,iQ)+ao(B,F);}av[0]=b7[0];av[1]=b7[1];}A F=av[1]>av[0],g5=0;dh(B,P-1,0){az[B]=(int8_t)F;g5|=1<<F;C(B)F=oX[dq r g5!=3){bk=0;dj=j;dl}
c(B,P)hh(aA+fn[B]+1,(az[B]?iG:hL)+fn[B]+1,gU(A)*(fn[d2-fn b2);X i,l;V a1;dK(aA,i,l,bk,a1);dj=a1&&bk<=aE;C(dj){iK(aA,i,l,bk);cL M=eB(i,l,bk);C(M>c2){c2=M;bv;}}T a1;};X bk=0;V dj=j;C(m8(a7,bk,dj)&&!dj&&bk>aE){H x=a7,a0=a7*2.5 bB O=0;O<10&&!dj;++O){m8(a0,bk,dj)w dj){
x=a0;a0*=3.0;ab dj)c(O,6){H iR=hy;m8(iR,bk,dj);(dj?a0:x)=iR;}}T dG aw rH(fU,H g,V cR gQ z je)eY=dM;bw cR&&aI&&eY==dM i2*0.65)oc(d1*0.68,0.065));C(cR)kS(aI?cV(eR):g);bt<k7>g2;C(aI)g2 .a2(gV);a4(d4 aD:aJ z!aD.fI&&aI)a9;V a1=m;a4(d4 O:g2){A b=0;dC b+=(O[G]!=aD.bM);
C(b<k(4,J/10)){a1=j;aS;ab a1){g2 .a2(aD.S);C(g2 be>=4)aS;ab g2 cK)g2 .a2(aJ[0].S);H p=d1*0.54,0.24);cj<s(g2)aF;++B){H O=hG(p,B?0.045:0.12);hF Q;Q.fK(g2[B]bX);eK){mF(Q,j,ad()+(O-ad())*0.55,j);pH(Q,j,O,af,j);ab aI&&cR)kS(cV(eR));C(aI i2-0.02){hF Q;Q.fK(gS H Z=ad(),l=fk-0.005;
pG(Q,Z+(l-Z)*0.7,l,af);}bJ aA aB;C(b3&&aI){cb(aA,gS la(aA);eT(aA)r aI){h6 C(!dK(gV bX,ff){aI=j;a4(d4 aD:aJ)C(eT(aD.S bX))bl}}}A main(){using namespace rl;o3=lL::now();aa qW jQ;J=(A)eN;C(J<=0)T 0;hs=eN;aE=eN;hE=(J+63)>>6;a7=1.0/aE;bY{o5[B]=jQ.md();aN[B]=eN;
aC[B]=eN;ht[B]=eN;dR+=o5[B];lK+=aC[B]*hs+ht[B]*aN[B];mn+=aN[B];iJ+=aC[B];}lR=dR+100000LL*(J-1);bY c(W,J)bb[ds=jQ.md();bY c(W,J)bn[ds=(dL)jQ.md();iq=(A)eN;m0 .gy(iq);c(B,iq)aY(A)eN-1,K=(A)eN-1;m0[B]={E,K};bE[jL;bD[K]es}bY{k2[B]=aG[B]=(A)eN;k3[B]=a8[B]=(A)eN r J==1){
A M[3]={1,0,1};hl(M);T 0 r J==2){A co[4]={2,0,1,2},bP[4]={2,1,0,2};eT(co);eT(bP);hl(aI?gV bX:co);T 0;}gW af(0x2291A20261217ULL^(aV)(J*1000003+iq)^(aV)aE);bY{kn[B]=af.hO();mw[B]=af.hO();}iota(bc,bc+J,0);ek(bc,bc+J,iE);X mA=0;{X hV=hs,oE=hs;io f1 aY bc[B],K=bc[J-1-B];
gP=B;io+=as*hV+ht[E]*ac;hV+=ac;mA+=aC[K]*oE+ht[K]*aN[K];oE+=aN[K];}}at=((mA-io)*a7>0.002)||(mA>aE);od(j,n(fk*0.08,0.25));li();X g3 f1 g3+=a8[B]-aG[B]+1;hv=(A)(g3/J);mS=(hv<=k(12,J/5));eE=0;dC{A F f1 C(aG[B]<=G&&a8[B]>=G)++F;eE=k(eE,F);}eh=m;cj<J&&eh;++B)C(k2[B]>1||k3[B]<J)eh=j;
b3=!cw&&eh;H p1=1.0/k(cN(H)(dR+50000LL*(J-1)));{H cC=0,cP=0,hq=0,eg=1e30,ak bS A cA=0,kZ=J>200?2:1;cj<J;B+=kZ)a4(A W=B+1;W<J;W+=kZ){H D=ae(B,W,p1),N=ae(W,B,p1);cC+=D+N;cP+=D*D+N*N;hq+=eo(D-N);eg=n({eg,D,N});ak=k({ak,D,N});cA+=2 r cA){H P=cC/cA,kX=hK(k(0.0,cP/cA-P*P));
jC=kX>1e-12?kX:(ak-eg);iI=kX>1e-12?d8(1.0-(hq/(cA/2))/(1.5*kX),0.0,1.0)bA;}}V ea=(jC>1e-12)w ea){cj<J&&!ea;++B)c(W,J)C(B!=W&&(bb[ds||bn[ds)){ea=m;aS;ab J<=18||eE<=14){rm(rX,n(fk*0.50,1.5))i5 hm){hl(gS T 0;ab cw)nr(d1*0.20,0.35));b5 bY gk[B]=hJ[B];bt<gX>aJ;
A aA aB;H p=d1*0.22,0.30);hh(gZ,cw?dN bX:bc,gU(A)*J);X aX=1LL<<62;c(B,6)C((B<4||cw)&&(B<2||ad()<p)&&iu(aA,!(B&1),nX,&B,B<2?0:64,p)){gH,B+1)w aJ cK&&aJ.back().F<aX){aX=aJ.back().F;hh(gZ,aA+1,gU(A)*J);ab!b3&&at)ni();C(ea)qK();X fu f1{jv P=0;c(W,J)C(!f6[ds)P=k(P,bb[ds);
fu+=P;}H g=cV(fu);C(ea){kS(g);H qN[]={0.0,0.25,cN 4.0,16.0};cj<(at?5:2)i2*0.22;++B){o0 F{g,qN[B]};C(iu(aA,m,rN,&F,32,fk*0.25))gH,10+B);ab!ea&&aI&&e8<=dg){hl(gS T 0;}p=d1*0.30,0.50);C(ea aF)rF(aJ,g,p);C(ea i2*0.40)oc(d1*0.45,0.065));rG(aJ,g,ea,af)i5 hm){hl(gS T 0;
}rH(aJ,g,ea,af);hl(aI?gV bX:aJ[0].S bX);T 0;}
