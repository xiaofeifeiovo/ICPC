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
#define q0 size
#define q1 data
#define bt vector
#define bF while
#define iA long
#define gU sizeof
#define bi swap
#define bj emplace_back
#define nK begin
#define q2 empty
#define fj second
#define cr memset
#define eS reserve
#define q4 move
#define cf struct
#define hK sqrt
#define d8 clamp
#define dL int16_t
#define en fabs
#define ei sort
#define g9 __builtin_popcountll
#define fq first
#define fy reverse
#define gy resize
#define hh memcpy
#define iT nth_element
#define l6 rotate
#define iO uint8_t
#define k9 __builtin_ctz
#define kA __builtin_ctzll
#define jk constexpr
#define c(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define a6(i,v) for(int i:v)
#define f0(i,n) for(int i=1;i<=(n);++i)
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
#define eL C(Q.c0<=aE
#define bM S[G]
#define eo ;a;a&=a-1)
#define ar ;}cO
#define dm aR(G,D,N)
#define bS =-1e30;
#define cg std::q4
#define ac aN[E]
#define be .q0()
#define aw ;}bC aU
#define aL a8[E]
#define cx af.q3(
#define fU c(Y,hE)a4(aV
#define ah .nJ();
#define aZ aG[E]
#define km o A*S=Q.S,*al=Q.al;V dG=j
#define ch S[D-1]
#define dn [E][G]
#define as aC[E]
#define ep a4(A Z=0;Z<
#define bT .Y[Y]
#define ci S[N+1]
#define bd [&](A
#define aY {A E=
#define bX .q1()
#define aT T m;
#define dC f0(G,J)
#define hx X bU,X cW,X bh
#define r ;}C(
#define b1 S[D]
#define fT bt<gX>&aJ
#define eK {A M=al
#define h7 X i,X l,X F
#define jH ac*aC[K]-aN[K]*as
#define ab }}C(
#define eN jQ.q5()
#define n4 E]bT;P;P&=P-1){A K=ga(Y,P)
#define n5 aR(K,0,J)C(a1(E,K)){H Y=fE
#define ku a4(A D=1;D<J aF;++D)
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
#define i0 a6(K,df[E])
#define d0 F<=aE
#define d1 hG(fk
#define gH l4(aJ,aA
#define fY c(K,J)C(
#define fZ ,i,l);eQ
#define eq =nullptr
#define h6 X ai;V a1;
#define bI }bC V
#define fV *(J+2))
#define fW cE.nK()
#define my X&i,X&l,X&G){o A*S=O.S
#define mz aR(G,N+1,F)C(G-gY<aG[bM
#define kp aR(G,aG[E],a8[E])
#define n0 a6(K,(cY?bE[E]:bD[E]))
#define n1 ,F,dD);X bN;l7(Q,dD,bN)
#define er .a2(E);
#define bv dG=m
#define eM cx 1,J
#define n2 ,H p,gW&af,V cs){V dG=j
#define cK .q2()
#define dr D][N]
#define es ad()>=p
#define kq X&fl,X&jT,X&bk
#define kr S+D,S+N+1
#define ks ;C(nN(Q,bN,g)&&
#define kt ;C(aI)c9=cV(eR)
#define fX |=1ULL<<
#define cl ,hE)
#define ds B][W]
#define hz hK(x*a0)
#define n3 cC+=Y;cP+=Y*Y;++dH;}
#define jG {C(ad()>nM)T
#define kn a6(Y,bE[S[G]])
#define dp H g,H
#define ko qA(Q,D,N,f2,g
#define cy ,0,gU
#define cz f[1]
#define dq B][F]
#define ck Q.c0
#define mx S[F+1],S[F],S[F+1]
#define hy aR(E,0,J)
#define cL iA H
#define nA jS(o A*hL,o A*iG,H g)
#define eO ;using
#define fc end())
#define nB =-Y;f1=k(f1,en(Y))
#define nC ;bF(F>='0'&&F<='9'){
#define w ;C(!
#define dz iB[G]
#define fd B].fj
#define fe ai,a1)
#define i4 aK((H)c0
#define d2 B+1]
#define nD cX[E].dY(dI[K]cl)
#define ff dI[K]
#define h8 ,cF,b4)
#define kz C(F<1||F>J||
#define b2 [B])
#define d3 aF;++
#define bl aS;}
#define fg .dZ(E)
#define d4 o y&
#define l0 O.i,O.l,O.F
#define jN A dD;q9(D,
#define z ){C(
#define pk (cQ>x&&cQ<a0)?cQ:((x>0.0&&a0<1e8)
#define et A E,A
#define kw dI[E].dZ(K)
#define bx [W]]
#define dx f[0]
#define jI ;aR(G,h,e)
#define gL F=hH()
#define i2 .dZ(Y)&&
#define kx a4(A W=0;W<n(
#define ky >1?1.0/hK((H
#define gM c(B,G)
#define i3 &&ad()<fk
#define pf hK(1.0+k(hr,dP>0.85?6.0 bA))):0.02;
#define n6 bT eo jR(ga(Y,a));
#define jJ ].dY(d5 cl
#define n7 X i=0,l=0,F=0;V
#define n8 aA[0]=aA[J+1]=J;
#define n9 {A D=bM;al[D]=G;
#define jK E].a2(K)
#define fa af.nL(
#define jL 1;az=m;}
#define jM iD(x,a0,
#define dy [D-1]
#define fb .q7();
#define pg a6(K,(cY?bE[az]:bD[az]))--bU[K
#define ph dx>cz){bi(dx,cz);bi(b0[0],b0[1
#define pi k(0LL,v(E,h)-ax[E])+k(0LL,v
#define pj bO[F]-O.bO[N]);eQ(ch,ci,ch,b1
#define pd (f3>0.0)||!fF(f3))T;H jW=1.0/f3;
#define kv aR(G,x,a0)
#define du f[2]
#define dv O.bz
#define i1 c(B,aH)
#define dw Q.bM
#define gI [q];aa
#define gJ q6(Q);
#define pe ;H ap;X dW;A c2;C(qF(M,ap,dW,c2)
#define gK e4*0.5
#define fh o A*S
#define gP eS(J)
#define gQ hJ[E]
#define c8 [&](
#define cN 1.0,
#define eP aG[K]
#define gR ,gW&af
#define gS hI(c9,
#define i7 c(Y,hE)
#define i8 ;++Z){A
#define i9 ;C(aI&&
#define nH ;C(K>ap){ap=K;
#define dF cJ,A F
#define pv *expl(-(cL)F/(cL)aE)*expl(-2.0e-6L*(cL
#define pw h8)aT C(b4&&bK>a7*1.15&&ck<dB(0.995)&&
#define cT ar aU
#define px C(b3)aT A gY=dE,l5=F-N;dm C(G+l5
#define py Z bX+Z be,iE);a6(E,Z)gk[E]=cD++
#define gT gV bX);
#define l2 ;bY aY gZ[B];
#define fi =0;bY
#define bm n(J,
#define e3 D,N)
#define hD c(b,2)
#define nI cr(f2+D cy(char)*
#define pz 1,jU=-1,jV=-1;X c4=0,dO=0,aX
#define pn ]<P)P=gl[G]r!fF(P))T;H f3 aM
#define po bB G=0,aW=l8[b][E];G<aW;++G)
#define e0 ;}b5
#define jO D,N,bN);
#define by ,H p
#define cM A M=
#define e1 ;C(F
#define ev .nK()
#define ew M+1)
#define an );}}
#define e2 ag dn
#define pp am{A D=b?Y:E,N=b?E:Y w f4[dr
#define pq {g5[c3[fd]=Q;qE[F++]=c3[fd;
#define jP qD,qC,qB
#define pr a4(A l=O.d;l>=0;l=e7[l].aW)
#define ps &&!aK;++F)aK=iD(D+1,M-1,F)
#define i5 (o hF&O
#define nF a6(K,bE[E])C(
#define i6 -2.0e-6*
#define ex E]be
#define ey a8[K]
#define ez S[F]
#define pt eK[de[a]aj;V aK=j;C(M>D+1)
#define l1 A x,A a0){
#define nG b?dc[E]:dd[E]
#define pu ;C(f>=M&&f<D)aK=iD(M,f,D)
#define pl )==0){H e5=ad();nO();C(e5>=
#define nE l6(kr,S+F+1);
#define h9 l3[Z].
#define hA cG[B].
#define hB q8(aJ,
#define eu ;}ab
#define gN f4[bu
#define hC dH[G]
#define pm ]=O>1e-300?1.0/(O+1e-15)bA;}
#define gO iC[bu
namespace qu{using namespace std eO X=iA iA eO aV=unsigned iA iA eO iM=uint32_t eO jv=int32_t eO lj=chrono::steady_clock eO aO=bt<A>eO cZ=bt<H>eO eT=bt<pair<A,A>>eO g8=bt<pair<H,A>>eO ct=bt<bt<A>>;jk A q=500,qX=8,lI=64 eO k7=array<A,q+2>;template<class d6>cO A s(o d6&K){
T(A)K be cT el(g8&K,A G,V O=j){A aW=s(K);C(G<aW)iT(K ev,K ev+G,K.fc;C(O)ei(K ev,K ev+n(G,aW));}lj::time_point o3;jk H fk=(H)TIME_LIMIT_SEC;cO H ad(){T chrono::duration<H>(lj::now()-o3).count()ar H hG(H F,H b){T n(F,ad()+b);}cf qV{aa jk size_t o6=1<<20;char N[o6];
size_t B=0,aW=0;cO char hH(z B>=aW){aW=fread(N,1,o6,stdin);B=0 w aW)T 0;}T N[B++]ar X q5(){char gL;bF(F&&F<=' ')gL;X K=0 nC K=K*10+(F-'0');gL;}T K ar jv mb(){char gL;bF(F&&F<=' ')gL;jv K=0,v=0;A b=0 nC K=K*10+(F-'0');gL r F=='.'){gL nC C(b<3){v=v*10+(F-'0');
++b;}gL;}}bF(b<3){v*=10;++b;}T K*1000+v;}};cf gW{aV O[4];explicit gW(aV qt=0x9e3779b97f4a7c15ULL){y h0=[](aV&a){aV ag=(a+=0x9e3779b97f4a7c15ULL);ag=(ag^(ag>>30))*0xbf58476d1ce4e5b9ULL;ag=(ag^(ag>>27))*0x94d049bb133111ebULL;T ag^(ag>>31);};c(B,4)O[B]=h0(qt);
}aa cO aV pE(aV a,A G){T(a<<G)|(a>>(64-G))ar aV hO(){o aV e=pE(O[1]*5,7)*9,Z=O[1]<<17;O[2]^=O[0];O[3]^=O[1];O[1]^=O[2];O[0]^=O[3];O[2]^=Z;O[3]=pE(O[3],45);T e ar A nL(A aW){T(A)(((iM)hO()*(aV)aW)>>32)ar A q3(l1 T x+nL(a0-x+1)ar H je(){
T(hO()>>11)*(1.0/9007199254740992.0)ar H qo(){H E=je();T log(E<1e-18?1e-18:E)ar A oa(A cA){aV a=hO();iM e=(iM)(((a>>32)*100)>>32);T(A)(((a&0xFFFFFFFFULL)*(iM)n(e<30?1:(e<65?4:(e<90?12:cA)),cA))>>32 an;cf aq{aV Y[qX];cO aU q7(){cr(Y cy(Y))cT da(A B){Y[B>>6]fX(B&63)cT gg(A B){
Y[B>>6]&=~(1ULL<<(B&63))ar V dZ(A B)o{T(Y[B>>6]>>(B&63))&1ULL cT gw(o aq&d,A e5){c(B,e5)Y[B]|=d.Y[B]ar V dY(o aq&d,A e5)o{c(B,e5)C(Y[B]&d.Y b2 aT dl}cO V pQ(o aq&d,A e5)o{aV D=0;c(B,e5)D|=Y[B]&~d.Y[B];T D==0 ar A rz(A e5)o{A F=0;c(B,e5)F+=g9(Y b2;T F;}};A J,iq,hE;
X hs,aE,li,mn,iJ,io=0,dg=0,dR=0,lN=0;H a7 aM,hr aM;cO H ns(){T(1.0+hr)*a7;}jv o5 a3,bb a3 a3;dL bn a3 a3;X aN a3,aC a3,ht a3,lH[q];A ly[q],lz[q],aG[q],a8[q];eT m0;aq dI[q],cX[q];V f4[q][q],fr[q],jb aB;aO bE[q],bD[q],dN,pV;eT pW;A bc[q],hJ[q],gk[q],fo[q],gZ[q];
H jY[q];V cd=j;X im a3,in a3;float dM[q][q];V jc=j,oo=j;aV kl[q],mw[q];H iI aM,jC aM,hN aM;V cw=j,mQ=j,b3=j,fM=j,rZ=j,eC=j,at=j,hm=j;A hv=0,eE=0,jZ=0;A dd[q],dc[q];A de[q][lI],dU[q][lI];V aI=j;k7 gV;X eR=-1,lV=0,e8=numeric_limits<X>::k();cL gb=-1.0L;H nf bS A jh=0,kO=0,kN=0;
bC cL eB(h7 z lN==0)T 100.0L pv)l);C(dR+i<=0)T 0.0L;T 100.0L*((cL)(dR+i)/(cL)lN)pv)l)ar H hZ(h7){X o8=dR+i;T(o8>0?log((H)o8):-30.0)-a7*F i6 l;bI it(X mI,X nV,X fA,X gq,X nU,X lc){cL co=eB(mI,nV,fA),iX=eB(gq,nU,lc);C(co>iX+1e-18L)aT C(co+1e-18L<iX t C(mI!=gq)T mI>gq;
C(fA!=lc)T fA<lc;T nV<nU;bI lX(h7){T d0&&(!aI||it(ai,eR,lV,e8))ar X dB(H v){T(X)((cL)aE*(cL)v)ar V ju(){T jC>1e-12||hN>1e-9 ar H cV(X i){T 1.0/k(cN(H)(dR+i))ar H ae(et K,H f5){T f5*bb[bu i6 bn[bu ar V qY(h7,X c4,X dO,X aX,V aP){
T aP?(F<aX):(d0&&(aX>aE||it(ai,c4,dO,aX)))cT cb(A*b,o A*O){b[0]=b[J+1]=J;hh(b+1,O+1,gU(A)*J)cT q9(dF,A&a,A&a5,A&ag){a=F>N?D:F;a5=F>N?N:D-1;ag=F>N?F:N ar A ga(A Y,aV P){T(Y<<6)|kA(P)cT fp(fh,kq){X a=hs,F=0,i=0,l=0;dC{A D=bM;F+=aC[D]*a+ht[D]*aN[D];a+=aN[D];
C(G<J){i+=bb[D][S bZ];l+=bn[D][S bZ];}}fl=i;jT=l;bk=F;bI dK(fh,kq,V&iW){bJ pM[q],cS[q],Q=0;++Q;iW=m;dC{A D=bM;C(D<0||D>=J||pM[D]==Q){iW=j;dl}pM[D]=Q;cS[D]=G;C(G<ly[D]||G>lz[D])iW=j;}a4(y[E,K]:m0)C(cS[E]>=cS[K])iW=j;fp(S,fl,jT,bk);T iW&&bk<=aE aw pT(fh,h7 z!lX(ai))T;
X jP;V a1 w dK(S,jP,a1)||!lX(jP))T;aI=m;cb(gV bX,S);eR=qD;lV=qC;e8=qB;gb=eB(jP);nf=hZ(jP)cT iK(fh,h7 z F>aE)T w aI||gb<=0.0L||hZ(ai)>=nf-1e-6)pT(S,ai);bI em(fh){h6 C(!dK(S,fe t V p0=lX(ai);C(p0)pT(S,ai);T p0 ar V iE(cJ){X h=aN[D]*aC[N],e=aN[N]*aC[D];C(h!=e)T h<e;
T aC[D]!=aC[N]?aC[D]>aC[N]:D<N aw la(o ct&df,V&a1){a1=m;aO mP(J,0);am i0++mP[K];dN ah aO f;f.gP;am C(!mP[E])f er c(aK,s(f))aY f[aK];dN er i0 C(!--mP[K])f.a2(K)r s(dN)!=J){a1=j;T;}am{dI[E]fb cX[E]fb}a6(E,dN)i0{ff dt ff.gw(dI[E]cl;}dh(B,J-1,0)aY dN[B];i0{cX[E].da(K);
cX[E].gw(cX[K]cl;}}}bC aU rK(){am{bE[E]ah bD[E]ah fr[E]=(aZ==aL);}cr(jb cy(V)fV;cw=j;jZ=0;am{C(fr[E]){++jZ;C(aZ>=1&&aZ<=J)jb[aZ]=m;}fU P=cX[n4 w nD{bE[jK;bD[K]er cw=m;}}}rZ=(jZ>0);eC=(jZ>=k(8,J/20));pV ah pW ah a4(A G=1;G<=J;z jb[G]){++G;a9;}A O=G;bF(G<=J&&!jb[G]){
pV.a2(G);++G;}pW.bj(O,G-1);}am c(K,J)gN=(E==K||kw||aZ+1>ey||aL+1<eP||(cX[E].dZ(K)&&nD);cr(fo cy(A)*J);a6(E,dN)nF fo[K]<fo[E]+1)fo[K]=fo[E]+1 aw le(){dg=io;am{X lD=0;fU P=cX[n4;C(hJ[K]<gQ)lD+=jH;}lH[E]=lD;dg+=lD;}}bC aU od(V lB by){ct df(J);am df[E]=bE[E]bB bq=0;
bq<16&&(bq==0||ad()<p);++bq){V a1=m;la(df,a1)w a1)aS;V az=j;a6(E,dN)i0 C(eP<aZ+1){eP=aZ+jL dh(B,J-1,0)aY dN[B];i0 C(aL>ey-1){aL=ey-jL}bJ dH aB;hD c(K,J){A h=J+1,e=0;o aq&O=b?cX[K]:ff;o A*M=b?a8:aG;fU P=O bT;P;P&=P-1){A G=M[ga(Y,P)];++hC;h=n(h,G);e=k(e,G)r e>=h z!b){
A F=0 jI C(hC){F=k(F,G-1)+hC;hC=0 r eP<F+1){eP=F+jL}b5{A F=J+1;dh(G,e,h)C(hC){F=n(F,G+1)-hC;hC=0 r ey>F-1){ey=F-jL}}}bJ bP aB aB;f0(D,J+1)cr(bP[D]cy(A)fV;bY++bP[aG aj[a8 aj;dh(D,J,1)f0(N,J)bP[dr+=bP[D+1][N]+bP[D][N-1]-bP[D+1][N-1];f0(D,J)aR(N,D,J){
A F=bP[dr e1==dE&&F<J&&(bP[1][N]-bP[1]dy>F||bP[D][J]-bP[N+1][J]>F))c(W,J)C(aG[W]<D||a8[W]>N z aG[W]>=D&&aG[W]<=N){aG[W]=N+1;az=m r a8[W]>=D&&a8[W]<=N){a8[W]=D-jL}}V dS=j;am fY E!=K&&aL<=eP&&!ff fg){df[jK;ff dt ff.gw(dI[E]cl;dS=m r!dS){X ed=li;
am c7(K,E+1,J)ed+=ff fg?ac*aC[K]:(kw?aN[K]*as:n(ac*aC[K],aN[K]*as));X c1=aE-ed;C(c1>=0){am c7(K,E+1,J)C(!ff fg&&!kw){X b=jH;C(b>c1){df[K]er dS=m;}bw-b>c1){df[jK;dS=m;ab!dS&&(lB||c1<=aE/200)&&c1<aE/5+1){a4(A E=0;E<J d3 E){aq c5=dI[E];c5 dt fY E!=K&&!ff fg&&!kw){
aq ip=cX[K];ip.da(K);X l=0;V eV=j;cj<hE&&!eV;++B)a4(aV P=c5 .Y[B];P&&!eV;P&=P-1){A D=ga(B,P);c(W,hE)a4(aV a=ip.Y[W]&~cX[D].Y[W]&~dI[D].Y[W]eo{A N=ga(W,a);X b=aN[D]*aC[N]-aN[N]*aC[D];C(b>0&&(l+=b)>c1){eV=m;bl ab eV){df[K]er dS=m;}}}}ab dS){az=m;la(df,a1)w a1)aS;
am df[E]ah am fU P=cX[n4 w nD df[jK;ab lB&&az)jc=m w az)bl V a1=m;la(df,a1);C(lB&&!a1)jc=m;rK()aw qI(){bJ d[q],e[q];bY{d[B]=b3?bc[B]:gZ[B];e[d aj=B;}im[0]=in[0]fi aY d[B];im[d2=im[B]+ac;in[d2=in[B]+as;}y v=bd E,A G)->X{T as*im[G]+ac*(iJ-in[G]);};aa X ax[q];
am ax[E]=v(E,d8(e[E],aZ-1,aL-1));am{dM[E][E]=0.0f;fY E!=K){A D=k(aZ,eP-1)-1,N=n(aL,ey-1)-1;X eV;C(b3){X a=ac+aN[K],a5=as+aC[K];A h=0,aK=J;bF(h<aK){A P=(h+aK)>>1;C(a*aC[d[P]]<=a5*aN[d[P]])aK=P;b5 h=P+1;}eV=pi(K,h)-ax[K])e0{A hU[5]={e[E],e[K],(e[E]+e[K])>>1,D,N}
;eV=1LL<<62;a6(h,hU){h=D<=N?d8(h,k(0,D),bm N)):d8(h,0,J);eV=n(eV,pi(K,h)-ax[K])an dM[bu=(float)((eV+k(0LL,jH)/2)*a7 an}cf ny{cf c6{A ek,qm;X dV;};bt<bt<c6>>i;aO ee,bq,f;explicit ny(A aW):i(aW),ee(aW),bq(aW){f.eS(aW);}aU lP(et K,X F){i[E].a2({K,s(i[K]),F});
i[K].a2({E,s(i[E])-1,0});bI qe(A O,A Z){fill(dT(ee),-1);f ah ee[O]=0;f.a2(O);c(aK,s(f))aY f[aK];a4(y&l:i[E])C(l.dV>0&&ee[l.ek]<0){ee[l.ek]=ee[E]+1;f.a2(l.ek an T ee[Z]>=0;}bC X nx(et Z,X v z E==Z||!v)T v bB&B=bq[E];B<s(i[E]);++B){y&l=i[E][B];
C(l.dV>0&&ee[l.ek]==ee[E]+1)C(X M=nx(l.ek,Z,n(v,l.dV))){l.dV-=M;i[l.ek][l.qm].dV+=M;T M;}}T 0;}bC X rT(A O,A Z){X v=0;bF(qe(O,Z)){fill(dT(bq),0);bF(X M=nx(O,Z,1LL<<60))v+=M;}T v;}};bC aU lp(o aO&b7,aO&ft,A&cD by){A G=s(b7)w G)T;C(G==1||ad()>p){y Z=b7;ei(Z bX,py;
T;}X k2=0,of=0;gM{ft[b7 aj=B;k2+=aN[b7 aj;of+=aC[b7 aj;}aO mU,mB;{ny b(G+2);A g7=G,d6=G+1;X bQ=0;gM aY b7[B];X D=as*k2-ac*of;C(D>0){b.lP(g7,B,D);bQ+=D;}bw D<0)b.lP(B,d6,-D);nF ft[K]>=0)b.lP(ft[K],B,10000000000000000LL);}X iS=b.rT(g7,d6);C(bQ-iS>0)gM(b.ee[B]>=0?mU:mB).a2(b7 b2;
}a6(E,b7)ft[E]=-1;C(mU cK||mB cK){y Z=b7;ei(Z bX,py;T;}lp(mU,ft,cD,p);lp(mB,ft,cD,p)aw nr(H p){A cD=0;aO ft(J,-1),f6(J);iota(dT(f6),0);lp(f6,ft,cD,p);bI rL(A rf,V cY,o aq&pX,o A*qN){bJ lh[q],eU[q];A gm fi C(!pX.dZ(B)){lh[B]=qN[B]w lh b2 eU[gm++]=B;}a4(A G=rf;
cY?(G<=J):(G>=1);G+=cY?1:-1){A dW=-1,ap=cY?(J+1):0;c(B,gm)aY eU[B];C(cY?(aZ<=G&&aL<ap):(aL>=G&&aZ>ap)){ap=cY?aL:aZ;dW=B;ab dW<0||(cY?(ap<G):(ap>G))t A E=eU[dW];eU[dW]=eU[--gm];n0 C(!pX.dZ(K)&&!--lh[K])eU[gm++]=K;}aT}using qR=H(*)(A,A,A,aU*);
bC V iu(A*S,V cY,qR rV,aU*hV,A eF=48 by=1e9){aq bH;bH fb bJ bU[q];am bU[E]=(A)(cY?bD[ex:bE[ex);S[0]=S[J+1]=J;g8 b8;b8 .gP;V kW=b3||fM;c(O,J){A G=cY?(O+1):(J-O),cc=-1,qn=cY?S bf:S bZ;b8 ah am C(!bH fg&&!bU[E]&&(cY?aZ<=G:aL>=G)){b8 .bj(-rV(E,qn,G,hV),E);
C(cc<0||(cY?(aL<a8[cc]||(aL==a8[cc]&&iE(E,cc))):(aZ>aG[cc]||(aZ==aG[cc]&&iE(cc,E)))))cc=E r cc<0 t A az=-1;C(eF>0&&s(b8)>1 z kW){az=min_element(dT(b8))->fj;bH.da(az);pg]e0{ei(dT(b8));A nq=0;a4(y[ao,E]:b8){(aU)ao;C(E==cc){az=E;aS r(nq&3)==0&&ad()>p){eF=0;aS r nq++>=eF)aS;
bH dt n0--bU[K];C(rL(G+(cY?1:-1),cY,bH,bU)){az=E;bl n0++bU[K];bH.gg(E)eu az<0||(az==cc&&!kW)){az=cc;bH.da(az);pg];}bM=az;}aT bI ox(A cD,A bW,o cZ&dS,aO&jf by=1e9,cZ*b6 eq,cZ*bV eq z cD<=0||bW<cD t H ef=1e30,ak bS a4(H a:dS)C(a<1e16){ef=n(ef,a);
ak=k(ak,a)r ef>ak t H b9=k(1e-12,ak-ef);jk X lK=10000000000LL,qS=100000000000000LL,o4=1LL<<60;bt<X>D(cD*bW),E(cD+1,0),K(bW+1,0),bG(bW+1);c(B,s(dS))D[B]=(dS[B]>=1e16)?qS:(X)llround((dS[B]-ef)/b9*lK);aO M(bW+1,0),pb(bW+1,0);bt<char>bH(bW+1);f0(B,cD){C((B&31)==0&&ad()>p t M[0]=B;
A fJ=0;fill(dT(bG),o4);fill(dT(bH),0);do{bH[fJ]=1;A oy=M[fJ],hf=0;X iz=o4,rv=E[oy];o X*kT=&D[(oy-1)*bW];f0(W,bW)C(!bH[W]){X F=kT[W-1]-rv-K[W]e1<bG[W]){bG[W]=F;pb[W]=fJ r bG[W]<iz){iz=bG[W];hf=W;ab!hf t aR(W,0,bW){C(bH[W]){E[M bx+=iz;K[W]-=iz e0 bG[W]-=iz;
}fJ=hf;}bF(M[fJ]);do{A hf=pb[fJ];M[fJ]=M[hf];fJ=hf;}bF(fJ);}jf.assign(cD,-1);f0(W,bW)C(M[W]>=1&&M[W]<=cD)jf[M[W]-1]=W-1;c(B,cD)C(jf[B]<0||dS[B*bW+jf aj>=1e16 t C(b6){b6->gy(cD);c(B,cD)(*b6)[B]=ef+(H)E[d2/lK*b9 r bV){bV->gy(bW);c(W,bW)(*bV)[W]=(H)K[W+1]/lK*b9;
}aT bI lq(A cH,H iC a3 a3,o H*fz,H cC,H cP,A dH,H*oU,H*oV,V oW){H rw=dH>1?k(0.0,cP/dH-(cC/dH)*(cC/dH))bA;H ka=hK(rw)*0.10;C(ka<=1e-12 t aa H ij a3,aD a3;H bq=1.0/ka;c(E,cH){H ak=fz[E];c(K,cH){H Y=gO;gO=(Y>-1e29&&(Y-ak)*bq>-650.0)?exp((Y-ak)*bq)bA;}ij[E]=aD[E]=1.0;
}c(f,20){c(K,cH){H O aM;c(E,cH)O+=gO*ij[E];aD[K pm c(E,cH){H O aM;c(K,cH)O+=gO*aD[K];ij[E pm}c(B,cH){C(ij[B]>1e-300)oU[B]=fz[B]-ka*log(ij b2;bw!oW)oU[B]aM;C(aD[B]>1e-300)oV[B]=-ka*log(aD b2;bw!oW)oV[B]aM;}aT}aa float f7[q]gI float(*eX)[q]=dM;cO V fF(H a){
T en(a)<1e300 aw oc(H nM){aa H ag[q]aB,gu[q]aB,gr[q]aB,gz[q],gl aB;eX=dM;H Z=k(1e-8,0.30*jC);C(J<4||!cw||fM||eC||!at||jc||Z<=1e-8||!fF(Z)||!(a7>0.0)||!fF(a7))T;am jG;A h=aZ,e=aL;C(h<1||h>e||e>J)T;c(G,h)e2 aM;aR(G,e+1,J+1)e2 aM;y v=bd G)->X{T as*im bf+ac*(iJ-in bf);
};X P=v(h);aR(G,h+1,e)P=n(P,v(G))jI e2=(H)(v(G)-P)*a7;}a6(E,dN)jG;A h=aZ,e=aL;H l9=bD[ex ky)bD[ex):cN P=1e300 jI{H f aM;a6(D,bD[E])f+=gu[D]bf;gl[G]=e2+l9*f;C(gl[G pn;c(G,h)gu dn aM jI{f3+=exp((P-gl[G])/Z);gu dn=f3;}
aR(G,e+1,J+1)gu dn=f3 w pd aR(G,0,J+1)gu dn=-Z*log(k(1e-12,gu dn*jW));}dh(B,J-1,0)jG;A E=dN[B],h=aZ,e=aL;H lA=bE[ex ky)bE[ex):cN P=1e300 jI{H f aM;a6(N,bE[E])f+=gr[N]bZ;gl[G]=e2+lA*f;C(gl[G pn bB G=J+1;G>e;--G)gr dn aM;dh(G,e,h){f3+=exp((P-gl[G])/Z);gr dn=f3;
}dh(G,h-1,0)gr dn=f3 w pd aR(G,0,J+1)gr dn=-Z*log(k(1e-12,gr dn*jW));}am jG;H l9=bD[ex ky)bD[ex):cN lA=bE[ex ky)bE[ex):1.0;H P=1e300,O aM;kp{H o9 aM,oA aM;a6(D,bD[E])o9+=gu[D]bf;a6(N,bE[E])oA+=gr[N]bZ;e2+=l9*o9+lA*oA;C(e2<P)P=e2 r!fF(P))T;kp{e2=exp((P-e2)/Z);
O+=e2*e2 r!(O>0.0)||!fF(O))T;gz[E]=1.0/hK(O)w fF(gz[E]))T;}am jG;f7[E][E]=dM[E][E];fY E!=K z gN){f7[bu=dM[bu;a9;}A D=k(aZ,eP-1),N=n(aL,ey-1);o H*jE=ag[E],*jF=ag[K]+1;H pH aM,cC aM,cP aM,pI aM;A G=D;a4(;G+3<=N;G+=4){pH+=jE[G]*jF[G];cC+=jE bZ*jF bZ;cP+=jE[G+2]*jF[G+2];
pI+=jE[G+3]*jF[G+3];}H O=(pH+cC)+(cP+pI);a4(;G<=N;++G)O+=jE[G]*jF[G];H eh=O*gz[E]*gz[K]w fF(eh))T;H F=-Z*log(d8(eh,1e-12,1.0));float bG=0.5f*(dM[bu+(float)(F+(k(0LL,jH)/2)*a7))w fF(bG))T;f7[bu=bG;ab ad()<=nM)eX=f7 aw kQ(H g){o float(*eF)[q]=eX;H dP=k(dg,aI?e8:dg)*a7;
H cu=(dP>0.10)?n(3.5,1.00*pf aa H iC a3 a3,fz a3,pK a3,pL a3;V pY=j;C(J>=4){H cC aM,cP aM;A dH=0;am{H ak bS fY E!=K&&!gN){H Y=ae(E,K,g)-cu*eF[bu;gO=Y;C(Y>ak)ak=Y;n3 b5 gO bS fz[E]=ak;}pY=lq(J,iC,fz,cC,cP,dH,pK,pL,j);}A rd=n(J-1,40),p2=n(J-1,24);g8 c3;c3 .gP;
cZ cE;cE.gP;bJ g5[q],Q=0;H aQ=0;A gF=0;hD am{++Q;A F=0;c3 ah cE ah c(K,J){A D=b?K:E,N=b?E:K;C(D==N||f4[dr)a9;H Y=ae(D,N,g)-cu*eF[dr;c3 .bj(-(pY?(Y-(b?pK[D]:pL[N])):Y),K)w b)cE.a2(ae(D,N,g)-cu*dM[dr)r!b&&!cE cK){A P=s(cE)/2;iT(fW,fW+P,cE.fc;aQ+=*max_element(fW+P,cE.fc-cE[P];
++gF;}A*qE=b?dU[E]:de[E];A fR=n(rd,s(c3));C(fR>0){el(c3,fR,m);c(B,fR)pq ab p2>0&&s(c3)>fR&&cu>0.01){a4(y&p3:c3){A K=p3 .fj;p3 .fq=-ae(b?K:E,b?E:K,g);}A jA=n(s(c3),fR+p2);el(c3,jA,m);cj<jA&&F<lI;++B)C(g5[c3[fd]!=Q)pq}}(nG)=F r gF>0)hN=aQ/gF;}cf hF{A S aB,al a3;
X bz aB,bO aB,iZ aB,iY aB,hk aB,hj aB;X cU=0,c6=0,c0=0;V kR=j;bC aU fI(o A*D){cb(S,D);rI()aw rI(){bz[0]=bO[0]=iZ[0]=iY[0]=hk[0]=hk[1]=hj[0]=hj[1]=0;fp(S,cU,c6,c0);oF(1)aw oF(A x){aR(G,k(1,x),J)n9 X iV=aN[D],id=aC[D];iZ[G]=iZ bf+iV*bO bf;iY[G]=iY bf+iV*id;
bz[G]=bz bf+iV;bO[G]=bO bf+id;C(G>1){cM S bf;hk[G]=hk bf+bb[D][M]-bb[M][D];hj[G]=hj bf+bn[D][M]-bn[M][D];}}kR=j cT jo(z kR)oF(1)aw rJ(l1 a4(A G=k(1,x),l=bm a0);G<=l;++G)n9 bz[G]=bz bf+aN[D];bO[G]=bO bf+aC[D];}kR=m cT kS(cJ,X&bU,X&cW,X&bh)o{C(!kR){bU=hk[N]-hk[D];
cW=hj[N]-hj[D];bh=2*(iZ[N]-iZ dy)+(iY[N]-iY dy)-(bO dy+bO[N])*(bz[N]-bz dy);T;}bU=cW=0;X bk=0,bW=0,pD=0,gz=0;dm aY bM,K=S[D+N-G];bk+=pD*as;pD+=ac;bW+=gz*aC[K];gz+=aN[K];C(G<N){A Y=S bZ;bU+=bb[Y][E]-bb[E][Y];cW+=bn[Y][E]-bn[E][Y];}}bh=bW-bk ar V qH(cJ)o aY b1,K=ba;
C(N<aZ||N>aL||D<eP||D>ey t a6(Y,bE[E])C(cm<=N t a6(Y,bD[K])C(cm>=D t aT bI kM(dF)o{px>a8[bM]t mz]t C(gY<=l5){dm kn{A ie=cm;C(ie>N&&ie<=F t}}b5{aR(G,N+1,F)a6(Y,bD[S[G]]){A ie=cm;C(ie>=D&&ie<=N t}}aT bI ld(cJ)o{C(b3)aT dm{A dA=D+N-G;C(dA<aG[bM]||dA>a8[bM]t}
dm kn C(cm<=N t aT bI qG(dF)o{A gY=dE,oQ=F>N?F-gY+1:F;c(Z,gY)aY S[N-Z];C(oQ+Z<aZ||oQ+Z>aL t}C(F>N){mz]t dm kn C(cm<=F t}b5{c7(G,F,D)C(G+gY>a8[bM]t dm{kn C(cm<=N t a6(Y,bD[S[G]])C(cm>=F&&cm<D t}}T m cT fm(hx,l1 cU+=bU;c6+=cW;c0+=bh;rJ(x,a0)aw qd(cJ,hx){bi(b1,ba);
fm(bN,e3 aw kD(dF,hx){nE fm(bN,D,F)aw qb(cJ,hx){fy(kr);fm(bN,e3 aw qc(dF,hx){fy(kr)e1>N)nE b5 l6(S+F,kr);fm(bN,n(D,F),k(N,F)an;cO aU eQ(dF,A b,X&i,X&l){i+=bb[dr-bb[F][b];l+=bn[dr-bn[F][b]cT rS i5,cJ,X&i,X&l,X&F){fh=O.S;A E=b1,K=ba;
F=(aN[K]-ac)*(O.bO[N-1]-O.bO[D])+(as-aC[K])*(dv[N-1]-dv[D])+aN[K]*as-ac*aC[K];i=l=0;eQ(ch,K,ch,E fZ(E,ci,K,ci,i,l);C(D+1==N)eQ(K,E,E,K,i,l);b5{eQ(K,S[D+1],E,S[D+1]fZ(S[N-1],E,S[N-1],K,i,l an cO aU l7 i5,dF,my;i=l=0;
G=(dv[F]-dv[N])*(O.bO[N]-O.bO dy)-(dv[N]-dv dy)*(O.pj fZ(ez,b1,ba,ci fZ(ba,mx,i,l)cT rQ i5,cJ,my;O.kS(D,N,i,l,G);eQ(ch,ba,ch,b1 fZ(b1,ci,ba,ci,i,l)cT rR i5,dF,my;O.kS(D,N,i,l,G);X a=dv[N]-dv dy,a5=O.bO[N]-O.bO dy e1>N){G+=(dv[F]-dv[N])*a5-a*(O.pj fZ(ez,ba,ba,ci fZ(b1,mx,i,l)e0{
G+=a*(O.bO dy-O.bO[F-1])-(dv dy-dv[F-1])*a5;eQ(S[F-1],ba,S[F-1],ez fZ(b1,ez,ch,b1 fZ(ch,ci,ba,ci,i,l an cO aU q6 i5 z O.c0<=aE)iK(O.S,O.cU,O.c6,O.c0)ar V nN i5,h7,H f5){T O.c0+d0&&(dR+O.cU<=0||f5*i i6 l-a7*F>1e-13)&&it(O.cU+i,O.c6+l,O.c0+F,O.cU,O.c6,O.c0);
}aa H mG a3 a3;aa float nR a3 a3;bC aU qf(dp f8,H f1 aM,A kB=0 by=1e9,V gD=j){(aU)p;(aU)gD;aa H gx a3,fA a3,fx a3,eW a3,mC a3,lf a3,lY a3 a3,nh a3;aR(B,0,J)gx[B]=fA[B]=fx[B]=eW[B]=-1e18;y fE=bd E,A K,H P){T(E==J||K==J)?0.0:(g*bb[bu-f8*bn[bu-P*eX[bu);};y a1=bd E,A K){
T E==J?(K<J&&eP<=1):(K==J?(E<J&&aL>=J):!gN);};hy n5(E,K,f1);gx[E]=k(gx[E],Y);eW[K]=k(eW[K],Y);}aR(B,0,J){C(gx[B]<-1e17)gx[B]aM;C(eW[B]<-1e17)eW[B]aM;}hy n5(E,K,f1);fA[K]=k(fA[K],Y-gx[E]);fx[E]=k(fx[E],Y-eW[K]);}aR(B,0,J){mC[B]=0.5*(gx[B]+(fx[B]<-1e17?0.0:fx b2);
lf[B]=0.5*((fA[B]<-1e17?0.0:fA b2+eW b2 r J>=6&&kB>=0){H cC aM,cP aM;A dH=0;hy{H ak bS n5(E,K,f1);lY[bu=Y;C(Y>ak)ak=Y;C(E<J&&K<J){n3}b5 lY[bu bS nh[E]=ak;}lq(J+1,lY,nh,cC,cP,dH,mC,lf,m);}hy aR(K,0,J){H Y=fE(E,K,0.0)-mC[E]-lf[K];mG[bu=Y;nR[K][E]=(float)Y;}
}aa aO ho[q],il gI aq fQ[q],g0 gI float hM[q],iH[q];X lo=0;bC V qg(dp f8){A b8=0;cZ cE;aO aD;cE.gP;aD.gP;c(Y,J){fQ[Y]fb g0[Y]fb ho[Y]ah il[Y]ah hM[Y]=iH[Y]=0.0f;}c(Y,J){V b9=j;hD{cE ah pp)cE.a2(g*bb[dr-f8*bn[dr);}A aW=s(cE);C(aW<12)a9;cM aW/2,f=(4*aW)/5;iT(fW,fW+f,cE.fc;
H m5=cE[f],ak=*max_element(fW+f,cE.fc;iT(fW,fW+M,fW+f);H oh=cE[M],ej=ak-m5;C(ej<=1e-6||ej<=2.1*k(1e-9,m5-oh))a9;H g4=m5+0.15*ej;aD ah pp&&g*bb[dr-f8*bn[dr>=g4)aD.a2(E)r!aD cK&&s(aD)<=n(16,aW/5)){aq&P=b?g0[Y]:fQ[Y];a6(E,aD){P dt(b?il[E]:ho[E]).a2(Y);}
(b?iH[Y]:hM[Y])=(float)(0.95*(ak-oh));b9=m;}}b8+=b9;}T b8>=k(8,J/4)aw ni(){X ig=0,b8=li l2 b8+=as*ig;ig+=ac;}lo=b8;bJ hS[q],db gI H d7[q],ca[q];A cI=0 l2 hS[cI]=db[cI]=B;d7[cI]=ac;ca[cI]=as;++cI;bF(cI>=2&&d7[cI-2]*ca[cI-1]>d7[cI-1]*ca[cI-2]){db[cI-2]=db[cI-1];
d7[cI-2]+=d7[cI-1];ca[cI-2]+=ca[cI-1];--cI;}}V nP=j;c(Z,cI){H rH=ca[Z]>0.0?d7[Z]/ca[Z]bA;aR(B,hS[Z],db[Z])aY gZ[B];jY[E]=ca[Z]>0.0?rH*as:(H)ac;C(en(jY[E]-ac)>1e-6*k(cN(H)ac))nP=m;}}cd=nP&&(b8>dg+k(1LL,aE/30))aw lF(){oo=!oo;bY{A r5=J+1-a8[B],cD=J+1-aG[B];aG[B]=r5;
a8[B]=cD;bi(dI[B],cX b2;bi(bD[B],bE b2;bi(aN[B],aC b2;}bY c7(W,B+1,J){bi(bb[ds,bb[W]b2;bi(bn[ds,bn[W]b2;bi(f4[ds,f4[W]b2;bi(dM[ds,dM[W]b2;C(eX==f7)bi(f7[ds,f7[W]b2;}fy(bc,bc+J);bY hJ[bc aj=B;le();fy(gZ,gZ+J)w b3&&at)ni();}cf qW{A cH=0,Q=0,cA=0;bt<aV>j6;aO j7,hc;
cO A ow(aV G)o{T(A)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(cH-1));}aU na(A O){cH=O;j6 .assign(cH,0);j7 .assign(cH,0);hc.assign(cH,0);Q=1;}aU fI(A dV){A O=1;bF(O<dV)O<<=1;na(O);cA=0;}aU nJ(){++Q;cA=0;}aU rY(){y a1=cg(j6);y eh=cg(j7),k2=cg(hc);A r9=cH,r8=Q;na(cH<<1);
c(B,r9)C(k2[B]==r8){cM ow(a1 b2;bF(hc[M]==1)M=(ew&(cH-1);hc[M]=1;j6[M]=a1[B];j7[M]=eh[B];}}A rX(aV mR,A r6 z cA*2+4>=cH)rY();cM ow(mR);bF(hc[M]==Q z j6[M]==mR)T j7[M];M=(ew&(cH-1);}hc[M]=Q;j6[M]=mR;j7[M]=r6;++cA;T-1;}};
bC V op(dp f8,H bK,A g6,V gs,A*lx,kq by,V*kg eq,H f1 aM,A kB=0,V gD=j,H*nc eq,o A*js eq,H rD aM z kg)*kg=j;cf qT{V N;~qT(z N)lF(an om{gD};C(gD)lF();ct iB(J+2),lS,gB;A mY=0;dC{bY aY bc[B];C(aZ<=G&&aL>=G)dz er}mY=k(mY,s(dz));}V bL=(mY>64),bH=gs&&qg(g,f8);V g1=kB<0,h5=at&&!g1;
A fq=-1;C(g1 z!bH||!bL t am C(!hM[E]z fq>=0||aZ>1 t fq=E;}}qf(g,f8,f1,bH?0:kB,p,gD);H ej=ad();V cq=gs&&h5&&cd,hi=bL||bH||cq;V ke=gs&&h5&&aE>=dg&&(!cq||dg>=dB(0.90));X qy=(aE-dg)+(cq?aE/30:0);aa aq eF aB,lO aB,mm[q],lU aB,lT aB;aa V ma aB;bJ b9[q],g5[q],md=0;
aa X lr[q],mh[q],pN[q],ll[q],kU gI H lm gI aO ek a3;aq ir{},oB{};C(hi){cr(eF cy(aq)fV;cr(lO cy(aq)fV;cr(ma cy(V)fV;cr(lU cy(aq)fV;am{ir dt ma[aL]=m;A e=gQ;lr[e]=ac;mh[e]=as;pN[e]=lH[E];aR(G,a8[E],J)eF[G]dt kp{lO[G]dt lU[G].da(e)eu bL){gB.gy(J+2);am{mm[E]fb a6(Y,bD[E])mm[E].da(Y);
C(bD[E]cK)oB dt}dC{gB[G]=dz;ei(gB[G]ev,gB[G].end(),[](cJ){T a8[D]<a8[N];});}g8 c3;c3 .gP;hy{c3 ah ek[E]ah fY E==J?eP<=1:(E!=K&&!gN))c3 .bj(-mG[bu,K);A Z=n(32,s(c3));el(c3,Z,m);c(B,Z)ek[E].a2(c3[fd);ab cq){cr(lT cy(aq)fV;C(bL)lS.gy(J+2)l2 b9[E]=B;ll[B]=ac;
kU[B]=as;lm[B]=jY[E];kp{lT[G].da(B);C(bL)lS[G]er}}}cf qU{aV P,aK;H ax;A d,F,M;dL D;};cf o2{H O;X K;dL h;A aW,M;};aq pC{};bt<qU>gG={{0ULL,0ULL,0.0,0,1,-1,(dL)-1}},cG;bt<aq>hW,lw,eY,lu,aD,lv,jj,lt,hU,ls;V kh=bL&&h5&&(!cq||ke);C(hi)hW.a2(pC);C(bL)eY.a2(oB);C(bH)aD.a2(pC);
C(kh)jj.a2(ir);C(cq)hU.a2(ir);bt<o2>bp={{0.0,0,(dL)J,-1,-1}},e7;bt<bt<dL>>m1(J+2);ct m3(J+2);qW fK;fK.fI(k(512,g6*8));bJ m4[q],nm[q],nZ gI X ia a3,ib a3,d7[q],ca[q],lg[q],nl[q],k5 a3,ic a3;aa H k6 a3,nw[q],nn[q],fD[64];A re=bL?4:(g6>=2500?6:8),oK=bL?12:64;
V dV=bL;g8 gE,fO,j2;gE.gP;H oJ=ej;dC{C((G&7)==0){H Z=ad();C(Z>p t C((gs||js)&&!(G&31)){H v=28*(p-Z)/((Z-oJ+1e-7)*(J-G+1));C(v<0.96)g6=n(g6,k(16,A(g6*v)));oJ=Z;}}A gn=s(dz),gA=(A)iB bZ be w gn t aV rU=(!bL&&gn==64)?~0ULL:(!bL?((1ULL<<gn)-1ULL):0ULL);aV j4=0,ok=0,ol=0,nY=0,lR[64];
A br[64]w bL z js)c(W,gA)C(js[iB bZ bx>G)nY fX W;a6(E,iB[G])m4[E]=-1;c(W,gA)m4[iB bZ bx=W;c(B,gn)aY dz[B];br[B]=m4[E];C(aL==G)j4 fX B;C(aL==G+1)ok fX B;C(aL<=G+2)ol fX B;aV D=0;c(W,gn)C(dI[E].dZ(dz[W]))D fX W;lR[B]=D;}}b5 c(B,gn)nZ[dz aj=B;C(h5){ia[0]=ib[0]fi aY bc[B];
V i=aZ>G;ia[d2=ia[B]+(i?ac:0);ib[d2=ib[B]+(i?as:0)r!bL)c(B,gn){A e=hJ[dz aj;d7[B]=ia[e];ca[B]=ib[e]r cq){k5[0]=ic[0]=0;k6[0]aM l2 V i=aZ>G;k5[d2=k5[B]+(i?ac:0);ic[d2=ic[B]+(i?as:0);k6[d2=k6[B]+(i?jY[E]bA an}m1 bf.gy(bp be);m3 bf.gy(bp be);c(B,s(bp)){m1 bf[B]=bp[B].h;
m3 bf[B]=bp[B].M;}cG ah e7 ah fK ah A qO=n(bL?12:3,J-G);c(fH,s(gG)){d4 b4=gG[fH];A fC=b4 .F w fC)a9;aq d5,dP;C(hi)i7 d5 bT=ir bT&~hW[fH]bT;aV P=b4 .P,e6=0,iw=0,ng=0;V ix=j;A mN=0 w bL){e6=rU^P;aV hR=j4&e6;C(hR&(hR-1))a9;iw=hR?hR:e6 w hR&&G<J){aV p8=ok&e6;
A eW=g9(p8);C(eW>2)a9;C(eW==2)iw&=p8 r!hR&&G+1<J){aV p9=ol&e6;A nj=g9(p9);C(nj>3)a9;C(nj==3)iw&=p9 r!iw)a9;a4(aV a=P eo{A B=kA(a);C(br[B]>=0)ng fX br[B];}}b5{i7 dP bT=lO[G]bT&d5 bT;aR(b,0,qO)C(b==0||((b<=3||!(b&1))&&ma[G+b])){A F=0;i7 F+=g9(eF[G+b]bT&d5 bT)e1>b+1){
ix=m;aS r F==b+1){i7 dP bT&=eF[G+b]bT;mN=b+1;aS;ab ix)a9;A ih=0;i7{dP bT&=eY[fH]bT;ih+=g9(dP bT)r!ih)a9 r h5 z!cq||ke){X kJ=0,kK=0 w bL){a4(aV a=e6 eo{A B=kA(a),E=dz[B];lg[B]=ac*(ca[B]+kK)-as*(d7[B]+kJ)-lH[E];kJ+=ac;kK+=as;}}b5{fU a=jj[fH]bT&lU[G]bT eo{A e=ga(Y,a);
lg[e]=lr[e]*(ib[e]+kK)-mh[e]*(ia[e]+kJ)-pN[e];kJ+=lr[e];kK+=mh[e]eu cq){X ig=0,m7=0;H oC aM;fU a=hU[fH]bT&lT[G]bT eo{A e=ga(Y,a);nw[e]=0.55*(ll[e]*(ic[e]+m7)-kU[e]*(k5[e]+ig))+0.45*(lm[e]*(ic[e]+m7)-kU[e]*(k6[e]+oC));ig+=ll[e];m7+=kU[e];oC+=lm[e];}}}o o2*l3=&bp[b4 .d];
A lG[64];c(Z,fC){H O=h9 O;A v=G==1?fq:-1;C(bH&&h9 h<J)a6(Y,ho[l3[Z].h])C(aD[fH]i2!fQ[Y jJ z!g1)O-=hM[Y];b5{C(v>=0)O bS v=Y;}}lG[Z]=v;fD[Z]=O;}y qF=bd M,H&ap,X&dW,A&c2)->V aY dz[M];X b6=(h5&&(!cq||ke))?lg[bL?gQ:M]:0;H cu=h5?bK*(cq?nw[b9[E]]:(H)b6)bA,iy aM;
C(g1){a6(Y,il[E])C(d5 .dZ(Y)){H mW=0.30 w fQ[Y].pQ(d5 cl)mW+=0.15;C(fQ[Y].dY(fQ[E]cl||g0[Y].dY(g0[E]cl)mW+=0.25;iy-=mW*hN;C(a8[Y]<J){d5 .gg(E);V qM=!g0[Y jJ;d5 dt C(qM t}}}bw bH z aD[fH]fg z hM[E]>0.0f&&!fQ[E jJ)iy+=hM[E];C(iH[E]>0.0f&&!g0[E jJ)iy+=iH[E];
}d5 .gg(E);a6(Y,il[E])C(d5 i2!g0[Y jJ)iy-=iH[Y];d5 dt}H eD=(G==J?mG[E][J]bA)-cu+iy;o float*gi=nR[E];ap bS dW=0;c2=-1;c(Z,fC){C(g1&&((lG[Z]>=0&&lG[Z]!=E)||(G>1&&!fQ[E].dZ(h9 h))))a9;C(ke&&h9 K+b6>qy)a9;H K=fD[Z]+gi[h9 h]+eD nH dW=h9 K+b6;c2=b4 .d+Z;}}T c2>=0;
};y oe=bd M,H ap,X dW,A c2)aY dz[M];aV oP=!bL?(ng|(br[M]>=0?(1ULL<<br[M]):0ULL)):0ULL,oO=b4 .aK^kl[E];A B=fK.rX(!bL?oP:oO,s(cG));C(B<0){B=s(cG);cG.a2({oP,oO,ap,-1,0,fH,(dL)E});}A l=s(e7);e7 .a2({ap,dW,(dL)E,hA d,c2});hA d=l;++hA F;C(ap>hA ax)hA ax=ap;}w bL){
a4(aV a=iw eo{cM kA(a);C((P&lR[M])!=lR[M])a9 pe)oe(M,ap,dW,c2 an b5{gE ah++md;y jR=bd E)->V{C(!dP fg||g5[E]==md t g5[E]=md;cM nZ[E]pe){nn[M]=ap;nl[M]=dW;nm[M]=c2;gE.bj(-ap,M);aT}dl};C(g1&&G>1){c(Z,fC)a6(E,ho[l3[Z].h])jR(E);}bw g1||(mN>0&&mN<=14)){fU a=dP n6}
b5{A rC=bH?3:(fC<=2?14:9);y lQ=c8 o aO&K,A h){A i=0;a6(E,K)C(jR(E)&&++i>=h)bl;c(Z,fC){A h=h9 h;C(bH&&h<J)a6(E,ho[h])jR(E);lQ(ek[h],rC)r bH)fU a=dP bT&aD[fH]n6 lQ(gB[G],6);C(at)lQ(cq?lS[G]:dz,8);C(s(gE)<(bH?3:oK))fU a=dP n6}A fS=g1&&G==1?s(gE):n(oK,s(gE));
el(gE,fS);c(B,fS){cM gE[fd;oe(M,nn[M],nl[M],nm[M])eu cG cK t V eh=(s(cG)>g6);C(eh)dV=m;A mS=eh?g6:s(cG);fO ah C(eh){c(B,s(cG))fO.bj(-hA ax+(js?rD*g9(hA P&nY)bA),B);el(fO,g6);}gG ah bp ah gG.eS(mS);y ik=c8 V v,bt<aq>&K z v){K ah K.eS(mS an;ik(hi,lw);ik(bL,lu);
ik(bH,lv);ik(kh,lt);ik(cq,ls);c(Z,mS){d4 O=cG[eh?fO[Z].fj:Z];A iU=s(bp)w eh&&!bL){pr bp.a2(e7[l])e0{j2 ah pr j2 .bj(-e7[l].O,l);A fS=n(s(j2),re);el(j2,fS);c(W,fS)bp.a2(e7[j2[W].fj]);}gG.a2({O.P,O.aK,O.ax,iU,s(bp)-iU,-1,(dL)-1});C(hi){aq D=hW[O.M];D.da(O.D);
lw.a2(D);C(bL){aq e=eY[O.M];e.gg(O.D);a6(K,bE[O.D])C(mm[K].pQ(D cl)e.da(K);lu.a2(e)r bH){aq N=aD[O.M],e;N.gg(O.D);i7 e bT=ir bT&~D bT;a6(Y,ho[O.D])C(e i2!N i2!fQ[Y].dY(e cl)N.da(Y);a6(Y,il[O.D])C(e i2!N i2!g0[Y].dY(e cl)N.da(Y);lv.a2(N)r kh){aq e=jj[O.M];
e.gg(hJ[O.D]);lt.a2(e)r cq){aq e=hU[O.M];e.gg(b9[O.D]);ls.a2(e)eu hi)hW.bi(lw);C(bL)eY.bi(lu);C(bH)aD.bi(lv);C(kh)jj.bi(lt);C(cq)hU.bi(ls)r nc)*nc=ad()-ej;C(bp cK t C(kg)*kg=!dV;fO ah c(B,s(bp))fO.bj(-bp[B].O,B);ei(dT(fO));C(om.N){lF();om.N=j;}V eD=!gs&&!dV,jr=j;
A bW=n(s(fO),eD?8:24);cL c2=-1.0L;X aX=1LL<<62;bJ cS aB;c(Z,bW){A B=fO[Z].fj,M=bp[B].M;cS[0]=cS[J+1]=J;cS[J]=bp[B].h;dh(G,J-1,1){cS[G]=m1[G][M];M=m3[G][M]r gD)fy(cS+1,cS+J+1);h6 dK(cS,fe w a1)a9;C(d0)iK(cS,ai);
C((eD&&!Z)||(!eD&&(d0?(!jr||c2<0||eB(ai)>c2):(!jr&&F<aX)))z d0)c2=eB(ai);b5 aX=F;jr=m;cb(lx,cS);fl=i;jT=l;bk=F;}}T jr;bI rW(dp f8,H bK,A*lx,kq by){V eD=j;T op(g,f8,bK,J<=18?30000:4096,j,lx,fl,jT,bk,p,&eD,0.0,0,j)&&eD;}using qQ=V(*)(H,H,H,A*,X&,X&,X&,H);bC V rl(qQ jm by){
A S aB;n7 dG=j;C(jm(0.0,0.0,a7,S,ai,p)){em(S);bv;}H g=cV(aI?eR:50000LL*(J-1)),x aM,a0=1e9;cj<9 d3 B z!jm(g,2.0e-6,a7,S,ai,p))aS;bv;C(d0){em(S);C(dR+i>0){H cQ=cV(i);C(en(cQ-g)<=g*1e-9){hm=m;bl(g*(dR+i)<1.0?x:a0)=g;g=pk?hz:cQ);C(x>0.0&&a0<=x*(1.0+1e-6))aS;a9;
}}b5{H mX=a7,fK=a7*2.0;V a1=j bB O=0;O<28 d3 O z!jm(g,2.0e-6,fK,S,ai,p))aS;C(d0){em(S);a1=m;bl mX=fK;fK*=2.5 r a1)a4(A O=0;O<12 d3 O){H P=0.5*(mX+fK)w jm(g,2.0e-6,P,S,ai,p))aS;C(d0){em(S);fK=P e0 mX=P;}}H cQ=cV(aI?eR:i);C(en(cQ-g)<=g*1e-5)aS;g=pk?hz:cQ);}
T dG;bI lZ(o aO&b7,dp fL,aO&fP by,A cc=-1,A mt=-1,cZ*b6 eq,cZ*bV eq){A G=s(b7)w G){fP ah aT}C(G==1){fP=b7;aT}A O=G+1;H f1=1e-6;cZ P(O*O,0.0);C(cc>=0&&cc<J)gM{H Y=ae(cc,b7[B],g);P[G*O+B]nB r mt>=0&&mt<J)gM{H Y=ae(b7[B],mt,g);P[B*O+G]nB;}gM aY b7[B];c(W,G)C(B!=W&&!f4[E][b7 bx){
H Y=ae(E,b7[W],g)-fL*dM[E][b7 bx;P[B*O+W]nB;}}H ha=f1*40.0;gM{P[B*O+B]=1e18;c(W,G)C(B!=W&&f4[b7 aj[b7 bx)P[B*O+W]=ha;}P[G*O+G]=1e18;aO b0 w ox(O,O,P,b0,p,b6,bV)t aO b4(O,-1);ct d9;c(B,O)C(b4[B]<0){aO F bB a=B;b4[a]<0;a=b0[a]){b4[a]=1;F.a2(a);}d9 .a2(cg(F));
}a4(A D=s(d9);D>1 aF;--D){cM-1,f=-1,a=-1,a5=-1;H ap=1e30;c(B,s(d9))C(!d9[B]cK&&(M<0||d9[B]be<d9[M]be))M=B;d4 aD=d9[M];A di=s(aD);c(d,s(d9))C(d!=M&&!d9[d]cK){d4 gh=d9[d];A x=s(gh);c(B,di)aY aD[B],e6=aD[(B+1)%di];H hW=P[E*O+e6];c(W,x){A K=gh[W],pZ=gh[(W+1)%x];
H b=P[E*O+pZ]+P[K*O+e6]-hW-P[K*O+pZ];C(b<ap){ap=b;f=d;a=B;a5=W;}}ab f<0)aS;d4 gh=d9[f];A x=s(gh);aO fu;fu.eS(x+di);aR(Z,0,a5)fu.a2(gh[Z]);f0(Z,di)fu.a2(aD[(a+Z)%di]);c7(Z,a5+1,x)fu.a2(gh[Z]);d9[f]=cg(fu);d9[M]ah}fP ah fP.eS(G);hD a4(d4 F:d9)C(!F cK){cM-1;
c(B,s(F))C(F[B]==G)M=B;C((M>=0)!=(b==0))a9;c7(Z,(M>=0?1:0),s(F)){A K=F[((M>=0?M:0)+Z)%F be];C(K<G)fP.a2(b7[K]an T s(fP)==G aw lW(A*S z!b3||J<=2)T;X ai;fp(S,ai);A db=0;V kI=(d0);cL ax=kI?eB(ai):-1.0L;X aX=F;c7(e,1,J){A v=S[e],O=S[e+1],h=S[e==1?J:e-1];i+=bb[h][v]-bb[v][O];
l+=bn[h][v]-bn[v][O];F+=(mn-aN[v])*aC[v]-aN[v]*(iJ-aC[v]);C(d0){cL M=eB(ai)w kI||M>ax){kI=m;ax=M;db=e;aX=F;}}bw!kI&&F<aX){aX=F;db=e;ab db>0)l6(S+1,S+1+db,S+J+1)aw oD(A*S){hF Q;Q.fI(S);eL||ck>dB(1.035))T;H dX ep 35&&ck>aE i8 ge=-pz=0;H db bS f0(D,J)aY Q.b1,x=aZ,a0=aL;
a6(Y,bD[E])x=k(x,Q.cm+1);a6(Y,bE[E])a0=n(a0,Q.cm-1);aR(F,x,a0)C(F!=D){jN D,F,dD);X i,l,G;l7(Q,dD,i,l,G);C(G>=0)a9;H e=(g*i i6 l-a7*G)/(-G*a7);C(e>db&&Q.kM(dD)){db=e;ge=a;jU=a5;jV=ag;c4=i;dO=l;aX=G eu ge<0)aS;Q.kD(ge,jU,jV,c4,dO,aX);dX}eL){cb(S,Q.S);gJ}
bI kZ(bg,o eT&aQ,dp bK,V aP by,V&cF,V&b4){cF=b4=j;A aH=s(aQ);C(aH<2||aH>13||es t A D=aQ.front().fq,N=aQ.back().fj,jw=Q.ch,jg=Q.ci;V rc=(dE==aH);A cn[13],j3[13],eD[13],c1[13],h3[13];X hn[13],eJ[13];aa aq h1[13],hp[13];aV gA[13]={},nS[13]={};i1{A a=aQ[B].fq,a5=aQ[fd;
cn[B]=a5-a+1;j3[B]=Q.S[a];eD[B]=Q.S[a5];hn[B]=Q.bz[a5]-Q.bz[a-1];eJ[B]=Q.bO[a5]-Q.bO[a-1];A h=D,e=N-cn[B]+1;h1[B]fb hp[B]fb c(Z,cn[B])aY Q.S[a+Z];h=k(h,aZ-Z);e=n(e,aL-Z);h1[B]dt hp[B].gw(dI[E]cl;}c1[B]=h;h3[B]=e;}i1 c(W,B)C(h1[W].dY(hp[B]cl){gA[B]fX W;nS[W]fX B r rc)i1{
c1[B]=k(c1[B],D+g9(gA b2);h3[B]=n(h3[B],N-g9(nS b2);C(c1[B]>h3[B]t}bJ au aB,eA aB;X c4=Q.cU,dO=Q.c6,aX=ck;V eb=j;y bs=c8 o A*f){V h0=m;c(Z,aH)C(f[Z]!=Z){h0=j;aS r h0){b4=m;T;}cb(au,Q.S);cM D;c(Z,aH)aR(G,aQ[f[Z]].fq,aQ[f[Z]].fj)au[M++]=dw;h6 dK(au,fe w a1)T e1>aE)cF=m;
C(qY(ai,c4,dO,aX,aP)){c4=i;dO=l;aX=F;eb=m;cb(eA,au an;y mL=bd B,A W)->H{T aP?0.0:ae(B==aH?jw:eD[B],W==aH+1?jg:j3[W],g);};{H fE[14][14],pa[14],jD[14];i1{pa[B]=mL(aH,B);jD[B]=mL(B,aH+1);c(W,aH)fE[ds=B==W?-1e18:mL(B,W);}A g7=1<<aH;o H e4 bS aa H av[(1<<13)*13];
aa iO cB[(1<<13)*13];bJ jy[1<<13];aa X jz[1<<13];fill(av,av+g7*aH,e4);jy[0]=0;jz[0]=0;c7(P,1,g7){A h=P&-P,B=k9(h);jy[P]=jy[P^h]+cn[B];jz[P]=jz[P^h]+hn[B];}i1 C(!gA[B]&&D>=c1[B]&&D<=h3 b2 av[(1<<B)*aH+B]=pa[B];c7(P,1,g7-1){cM D+jy[P],d5=(g7-1)^P;V ix=j bB a=d5 eo C(M>h3[k9(a)]){
ix=m;aS r ix)a9;o H*kT=&av[P*aH];A gm[14],F=0 bB a=P eo{A h=k9(a);C(kT[h]>gK)gm[F++]=h r!F)a9;X r1=jz[P]bB a=d5 eo aY k9(a);C(M<c1[E]||M>h3[E]||(P&(A)gA[E])!=(A)gA[E])a9;H cu=-bK*r1*eJ[E],ap=e4;A hS=-1;c(Z,F){A h=gm[Z];H K=kT[h]+fE[h][E]nH hS=h;ab hS>=0){
A B=(P|(1<<E))*aH+E;C(ap+cu>av b2{av[B]=ap+cu;cB[B]=(iO)hS;}}}}A v=g7-1,h=-1;H ap=e4;i1 C(av[v*aH+B]>gK&&av[v*aH+B]+jD[B]>ap){ap=av[v*aH+B]+jD[B];h=B r h<0 t A f[14]bB Z=aH-1,F=v;Z>=0;--Z){f[Z]=h;cM cB[F*aH+h];F^=1<<h;h=M;}bs(f)r!eb t hh(Q.S+D,eA+D,gU(A)*(dE));
Q.fm(c4-Q.cU,dO-Q.c6,aX-ck,e3;gJ aT bI rn(bg,o eT&aQ,H g,V aP by){V cF=j,b4=j;C(aP)T kZ(Q,aQ,0.0,a7,m,p h8;H bK=ck>=dB(0.96)?ns():a7;C(kZ(Q,aQ,g,bK,j,p pw kZ(Q,aQ,g,k(a7,bK*0.35),j,p h8)aT C(b4||!cF t a4(H P:{2.5,8.0,25.0,90.0}z es)aS;C(kZ(Q,aQ,g,bK*P,j,p h8)aT C(b4||!cF)bl dl}
bC eT pP(cJ,aO bR){ei(dT(bR));bR.erase(unique(dT(bR)),bR.fc;eT ln;A F=D;a6(a,bR)C(a>=F&&a<N){ln.bj(F,a);F=a+1;}ln.bj(F,N);T ln;}bC eT mk(o bg,cJ,A aH,H g,V aP gR,A mc){A p5=dE;aH=n(aH,p5);g8 fB;fB.eS(p5-1);c7(G,D,N)aY dw,K=Q.S bZ;H O=aP?0.0:(ae(E,K,g));
C(mc!=0&&ac*aC[K]>aN[K]*as)O-=(jH)*a7*20.0;C(mc==2)O+=af.je()*k(1e-4,hN*0.6);fB.bj(O,G);}aO bR;C(mc==3&&s(fB)>aH-1){A m2=n(s(fB),3*(aH-1));el(fB,m2);c(B,m2)bi(fB[B],fB[cx B,m2-1)])e0 el(fB,aH-1);c(B,aH-1)bR.a2(fB[fd);T pP(D,N,cg(bR));}aO jp(o bg,H g,A ry);
bC V qA(bg,cJ,o char*f2,dp bK,V&cF,V&b4){cF=b4=j;A cn=dE;C(cn<3 t bJ c5[q],dQ[q],br[q],cQ gI X k3 a3,k4 a3;cM 0,f=0;dm(f2[G]?c5[M++]:dQ[f++])=dw w M||!f||(ew*(f+1)>32768 t k3[0]=k4[0]=0;c(B,M){k3[d2=k3[B]+aN[c5 aj;br[B]=0;}c(W,f){k4[W+1]=k4[W]+aN[dQ bx;cQ[W]=0 r cw)c(B,M)c(W,f){
C(dI[c5 aj.dZ(dQ[W]))br[B]=W+1;bw dI[dQ bx.dZ(c5 b2)cQ[W]=k(cQ[W],B+1);}A h2=f+1,rs=(ew*h2*2;o H e4 bS aa H av[65536];aa iO cB[65536];fill(av,av+rs,e4);
A jw=Q.ch,jg=Q.ci w br[0]&&aG[c5[0]]<=D&&D<=a8[c5[0]])av[h2*2]=ae(jw,c5[0],g)w cQ[0]&&aG[dQ[0]]<=D&&D<=a8[dQ[0]])av[3]=ae(jw,dQ[0],g);aR(B,0,M)aR(W,0,f){C((!B&&!W)||(B==M&&W==f))a9;A ax=(B*h2+W)*2;H iP=B?av[ax]:e4,iQ=W?av[ax+1]:e4;V iU=iP>gK,ce=iQ>gK w iU&&!ce)a9;
A bQ=D+B+W,rt=B?c5[B-1]:J,ru=W?dQ[W-1]:J;X bh=k3[B]+k4[W];y ii=bd Y,A cG){H ap=iU?iP+ae(rt,Y,g):e4;iO gC=0;C(ce){H K=iQ+ae(ru,Y,g)nH gC=1;}}H oR=ap-bK*(aC[Y]*bh);C(oR>av[cG]){av[cG]=oR;cB[cG]=gC;}};C(B<M&&W>=br[B]&&aG[c5 aj<=bQ&&bQ<=a8[c5 aj)ii(c5[B],((B+1)*h2+W)*2);
C(W<f&&B>=cQ[W]&&aG[dQ bx<=bQ&&bQ<=a8[dQ bx)ii(dQ[W],(B*h2+W+1)*2+1);}A ha=(M*h2+f)*2;H hY=av[ha]>gK?av[ha]+ae(c5[M-1],jg,g):e4;H j4=av[ha+1]>gK?av[ha+1]+ae(dQ[f-1],jg,g):e4;C(hY<gK&&j4<gK t A O=j4>hY,gG=M,np=f;bJ au aB;cb(au,Q.S);V h0=m;dh(G,N,D){iO bQ=cB[(gG*h2+np)*2+O];
A K=O?dQ[--np]:c5[--gG];C(K!=dw)h0=j;au[G]=K;O=(A)bQ r h0){b4=m;dl}h6 dK(au,fe w a1 t C(F>aE){cF=m;dl}eL&&!it(ai,Q.cU,Q.c6,ck)t hh(Q.S+D,au+D,gU(A)*cn);Q.fm(i-Q.cU,l-Q.c6,F-ck,e3;gJ aT bI qx(bg,cJ,o char*f2,dp p){H bK=ck>=dB(0.99)?ns():a7;V cF=j,b4=j;
C(ko,bK pw ko,k(a7,bK*0.35)h8)aT C(b4||!cF t H x=bK,a0=bK*2.5 bB O=0;O<5 d3 O z ko,a0 h8)aT C(!cF)aS;x=a0;a0*=3.0 r!cF)a4(A O=0;O<4 d3 O){H iR=hz;C(ko,iR h8)aT(cF?x:a0)=iR;}dl bI rj(bg,H&g by gR,V cs z J<6||es t km;aa char f2 aB;y mE=c8 cJ z!qx(Q,D,N,f2,g,p)t bv;
dX aT};y mq=c8 cJ,A a,A a5){D=k(1,D);N=bm N);A h=dE,M=a5-a+1,f=h-M;C(h<4||M<1||f<1||(ew*(f+1)>32000 t nI h);aR(G,a,a5)f2[G]=1;T mE(e3;};A aH=(b3||hv>=80)?n(75,k(16,J/4)):n(48,k(12,hv/2));ep(cs?10:6)aF;++Z){y hQ=jp(Q,g,16);V a1=j;cj<n(s(hQ),Z?4:(cs?8:5))&&!a1 d3 B){
A P=hQ[B],D=k(1,P-aH+1),N=bm P+aH),E=S[P],K=S[P+1];c(W,n(3,dd[E]))eK[de[E]bx;C(M>P&&M-P<=125)N=k(N,bm M+6));}c(W,n(3,dc[K]))eK[dU[K]bx;C(M<=P&&P-M<=125)D=n(D,k(1,M-6));}bF((P-D+2)*(N-P+1)>32000 z P-D>N-P)++D;b5--N r mq(D,N,D,P)){a1=m;bl kx 2,dd[E])&&!a1 d3 W)eK[de[E]bx;
C(M<P&&P-M<=85){A f=31000/(P-ew-2,a=k(1,M-12);a1=mq(a,bm P+n(aH,k(8,f-(M-a)))),M,P-1 an kx 2,dc[K])&&!a1 d3 W)eK[dU[K]bx;C(M>P+1&&M-P-1<=85){A f=31000/(M-P)-2,a5=bm M+12);a1=mq(k(1,P-n(aH,k(8,f-(a5-ew))+1),a5,P+1,M-1)eu!a1)aS r cw&&!eC)ep(cs?4:2)aF;++Z)aY S[eM)],F=E;
aO az={E};bF(s(az)<36&&!bD[F]cK){F=bD[F][fa s(bD[F]))];az.a2(F);}F=E;bF(s(az)<36&&!bE[F]cK){F=bE[F][fa s(bE[F]))];az.a2(F);}cM s(az);C(M<3)a9;A x=J,a0=1;a6(a,az){x=n(x,al[a]);a0=k(a0,al[a]);}A P=bm M+30000/(ew),D=k(1,x-k(0,P-(a0-x+1))/2),N=bm D+P-1);D=k(1,N-P+1);
nI(dE));a6(a,az)C(al[a]>=D&&al[a]<=N)f2[al[a]]=1;mE(e3 r ad()<p){cM n(24,k(6,J/20)),P=bm M+28000/(ew),D=P>=J?1:eM-P+1),N=bm D+P-1);g8 K;K.eS(dE);dm K.bj(ae(S bf,bM,g)+ae(bM,S bZ,g)+af.je()*k(1e-4,hN*0.5),G);A G=n(M,s(K)/2);C(G>=2){el(K,G);nI(dE));gM f2[K[fd]=1;
mE(e3;}}T dG;bI nb(bg,cJ,dp r2 by){A P=dE;C(P<8||P>180||es t C(!b3){dm C(aG[dw]>D||a8[dw]<N t aq b;b fb dm aY dw;C(b fg t b.gw(cX[E]cl;}}aO b7(Q.S+D,Q.S+N+1),b9 w lZ(b7,g,r2,b9,p,Q.ch,Q.ci)t bJ au aB;cb(au,Q.S);c(B,P)au[D+B]=b9[B];
h6 C(!dK(au,fe t eL&&!it(ai,Q.cU,Q.c6,ck)t Q.fI(au);gJ aT}bC aO jp(o bg,H g,A rh z J<2)T{};g8 K;K.eS(J-1);c7(G,1,J)C(!(fr[dw]&&fr[Q.S bZ]))K.bj(ae(dw,Q.S bZ,g),G);C(K cK)c7(G,1,J)K.bj(ae(dw,Q.S bZ,g),G);A fS=n(rh,s(K));el(K,fS,m);aO e;e.eS(fS);c(B,fS)e.a2(K[fd);
T e;bI rr(bg,H&g,V gi,dF){kz(F>=D&&F<=N)t fh=Q.S;y lE=c8){gJ dX aT};X bN;jN N,F,dD)e1>N?(F<=a8[ba]):(F>=aG[b1])){l7(Q,dD,bN)ks Q.kM(dD)){Q.kD(dD,bN);T lE();ab gi&&N>D&&(F>N?(F<=a8[b1]):(F>=aG[ba]))){rR(Q,D,N,F,bN)ks Q.qG(D,N,F)){Q.qc(D,N,F,bN);T lE();ab gi&&F>N+1&&N>D){
X i,l,G;Q.kS(jO Q.kS(N+1,F,i,l,G);bU+=i;cW+=l;bh+=G;eQ(ch,ba,ch,b1,bU,cW);eQ(b1,ez,ba,ci,bU,cW);eQ(ci,mx,bU,cW)ks Q.ld(e3&&Q.ld(N+1,F)){fy(Q.S+D,Q.S+N+1);fy(Q.S+N+1,Q.S+F+1);Q.fm(bN,D,F);Q.jo();T lE(an dl bI qq(bg by,A ay=18 z J<4 t km,gi=(iI>0.35);C(gi)Q.jo();
H dX y kF=jp(Q,g,16);y iD=c8 dF){T rr(Q,g,gi,D,N,F);};y bs=bd x,A a0,V h4)aY S[x],K=S[a0];c(W,n(ay,dc[E])){A f=al[dU[E]bx;C(jM f>a0?f:f+1))aT}c(W,n(ay,dd[K])){A f=al[de[K]bx;C(jM f<x?f:f-1))aT}C(h4){a6(F,kF)C(jM F>a0?F:F+1))aT C(jM 1)||jM J))aT}dl};ku{A a=b1;
c(B,n(ay,dd[a]))pt aK=bs(D+1,M-1,m);bw M<D&&B<n(ay,8)){a6(F,kF)C(!aK&&F>=M&&F<D)aK=iD(M,F,D)w aK&&M>1)kx ay,dd[S[M-1]])&&!aK;++W){A f=al[de[S[M-1]]bx-1 pu r!aK&&D<J)kx ay,dc[S[D+1]])&&!aK;++W){A f=al[dU[S[D+1]]bx pu;ab aK){bv;bl}}ep n(s(kF),18)aF i8 D=kF[Z];
C(D<1||D>=J)a9;A a=b1;c(B,n(8,dd[a]))pt{a4(A F=M;F<=J ps bB F=1;F<=D ps;}bw M<D)a4(A f=M;f<D&&!aK;++f)aK=iD(M,f,D);C(aK){bv;bl}}a4(A N=2;N<=J d3 N){A K=ba;c(B,n(ay,dc[K]))eK[dU[K]aj;C(M<N-1&&bs(M+1,N-1,j)){bv;bl}}T dG cT rP(o bg,dF,A f[3],A b0[3],X&bU,X&cW,X&bh){
dx=D;cz=N;du=F;b0[0]=Q.ez;b0[1]=Q.b1;b0[2]=Q.ba;C(ph])r cz>du){bi(cz,du);bi(b0[1],b0[2])r ph]);}y jq=bd B){T B==dx?b0[0]:(B==cz?b0[1]:(B==du?b0[2]:Q.S b2);};A b4[6]={dx-1,dx,cz-1,cz,du-1,du};A e6=(A)(unique(b4,b4+6)-b4);bU=cW=0;c(Z,e6){A G=b4[Z];
bU+=bb[jq(G)][jq(G+1)]-bb[dw][Q.S bZ];cW+=bn[jq(G)][jq(G+1)]-bn[dw][Q.S bZ];}X ce=Q.bz[cz-1]-Q.bz[dx],co=Q.bO[cz-1]-Q.bO[dx],fN=Q.bz[du-1]-Q.bz[cz],bP=Q.bO[du-1]-Q.bO[cz];y nk=bd rx,A mu,A mv){T aN[rx]*(co+bP+aC[mu]+aC[mv])+aN[mu]*(bP+aC[mv])+aC[mu]*ce+aC[mv]*(ce+fN);
};bh=nk(b0[0],b0[1],b0[2])-nk(Q.S[dx],Q.S[cz],Q.S[du])ar V qj(o bg,o A f[3],o A b0[3]z!cw)aT y dA=bd Y){T Y==b0[0]?dx:(Y==b0[1]?cz:(Y==b0[2]?du:Q.cm));};c(Z,3){a6(Y,bE[b0[Z]])C(dA(Y)<=f[Z]t a6(Y,bD[b0[Z]])C(dA(Y)>=f[Z]t}aT bI qr(bg by,A ay=14 z J<3 t km;H dX a4(A D=1;
D<=J d3 D){A iN=b1;C(fr[iN])a9;c(jW,n(ay,dc[iN])){A N=al[dU[iN][jW]]+1;C(N<1||N>J||N==D||N<aG[iN]||N>a8[iN])a9;A h4=ba;C(fr[h4])a9;c(j8,n(ay,dc[h4])){A F=al[dU[h4][j8]]+1;kz F==D||F==N||F<aG[h4]||F>a8[h4])a9;A mr=ez;C(D<aG[mr]||D>a8[mr]||fr[mr])a9;A f[3],b0[3];
X bN;rP(Q,D,N,F,f,b0,bN)ks qj(Q,f,b0)){Q.S[dx]=b0[0];Q.S[cz]=b0[1];Q.S[du]=b0[2];Q.fm(bN,dx,du);gJ dX bv;goto r4;}}}r4:;}T dG;bI mF(bg,V aP by,V ea=j){km;H dX y hP=c8){eL){gJ dX}};y kH=c8 hx)->V{C(aP)T bh<0;C(ck+bh>aE t T ck>aE||nN(Q,bN,g);}bB bQ=0;bQ<4 d3 bQ){
V eb=j;A r0=(aP||ea)?n(J-1,20):n(J-1,6)bB D=1;D<=J d3 D)aY b1 w aP&&ju()){A ge=-pz=0;H ax bS y iL=bd F){kz F==D||F<aZ||F>aL)T;jN D n1 w kH(bN))T;H O=g*bU i6 cW-a7*bh;C(O>ax&&Q.kM(dD)){ax=O;ge=a;jU=a5;jV=ag;c4=bU;dO=cW;aX=bh;}};c(B,dc[E])eK[dU[E]aj;iL(M<D?M+1:M);
}c(B,dd[E])eK[de[E]aj;iL(M>D?M-1:M)r ge>0){Q.kD(ge,jU,jV,c4,dO,aX);hP();eb=bv;a9;}}a4(A cn=(aP||ea?1:2);cn<=r0&&D+cn-1<=J;++cn){A N=D+cn-1,K=ba;V bG=j;y kb=bd F)->V{kz(F>=D&&F<=N)||(F>N?F>ey:F<aZ)t jN N n1 w kH(bN)||!Q.kM(dD)t Q.kD(dD,bN);hP();aT};C(aP||ea){
A b9=(J>250&&cn>5)?2:1,jB=bm ey),j9=k(1,aZ);c7(G,D,N)jB=n(jB,a8[bM]+N-G);aR(G,N+1,jB)C(G-cn<aG[bM]){jB=G-1;bl a4(A F=N+1;F<=jB&&!bG;F+=b9)bG=kb(F);aR(G,D+1,N)j9=k(j9,aG[bM]-(G-D));dh(G,D-1,j9)C(G+cn>a8[bM]){j9=G+1;bl a4(A F=D-1;F>=j9&&!bG;F-=b9)bG=kb(F)e0{
cj<n(dc[E],24)&&!bG;++B)eK[dU[E]aj;bG=kb(M>N?M:ew;}cj<n(dd[K],24)&&!bG;++B)eK[de[K]aj;bG=kb(M<D?M:M-1);ab bG){eb=bv;bl}}ku aY b1,jA=bm aL);aR(N,D+1,jA)C(aG[ba]<=D){X bN;rS(Q,jO C(kH(bN)&&Q.qH(e3){Q.qd(jO hP();eb=bv;E=b1;jA=bm aL)eu!aP&&ju()&&(!eC||ea||kN<=0)aF){
V aK=qq(Q,p,eC?10:(ea?20:14));C(aK){eb=bv;hP();}kN=aK?0:2;}bw kN>0)--kN;C((iI>0.45||aP||ea||jh<=0)aF){Q.jo();V aK=j;y mp=c8 cJ z N<=D+1||N>a8[b1]||D<aG[ba]t X bN;rQ(Q,jO C(kH(bN)&&Q.ld(e3){Q.qb(jO Q.jo();hP();aK=eb=bv;aT}dl}w aP&&iI>0.45){ku aY b1;c(B,n(24,dd[E]))eK[de[E]aj;
C(M>D+1&&mp(D+1,M))aS;C(M<D-1&&mp(M+1,D))bl ab!aK||ea||aP)ku aR(N,D+2,J){C(N>a8[b1])aS;mp(e3;}jh=aK?0:5;}bw jh>0)--jh w aP&&ju()&&(eC||mQ||ea||kO<=0)aF){V aK=qr(Q,p,(eC||mQ)?16:10);C(aK){eb=bv;hP();}kO=aK?0:5;}bw kO>0)--kO w eb)bl T dG;bI ri(bg,H&g n2;C(b3){
aa o A qs[]={2,3,4,6,8};ep(cs?22:10)aF i8 b9=cx bm 22),bm cs?160:95)),D;C(at&&Z<6&&J>=30){A ay=qs[fa 5)],qz=cx 1,ay-1)*J/ay;D=d8(qz-b9/2+cx-8,8),1,J-b9+1)e0 D=eM-b9+1);H fL=(at&&(Z&1))?(Z%4==1?0.35:1.5)bA;C(nb(Q,D,D+b9-1,g,fL,p)){bv;dX}}}b5{eT kY bB O=1;O<=J;
){aq b{};A l=O;bF(l<=J&&!b.dZ(Q.S[l])&&!fr[Q.S[l]]){b.gw(cX[Q.S[l]]cl;++l r l-1>=O+1)kY.bj(O,l-1);O=(l==O)?O+1:l;}ep n(s(kY),cs?16:6)aF;++Z){y[D,N]=kY[fa s(kY))];C(dE<8)a9;C(dE>100){D=cx D,N-80);N=D+80;}H fL=at?(Z%3==0?0.0:(Z%3==1?0.35:1.2))bA;C(nb(Q,D,N,g,fL,p)){
bv;dX}}}T dG;bI rk(bg,V aP,H&g n2;y bs=c8 o eT&aQ z ad()<p&&rn(Q,aQ,g,aP,p)){bv;dX}};C(J>=3 aF){A aH=bm cs?12:10),kX=k(2,aH/2);eT aQ bB D=1;D<=J-aH+1 aF;D+=kX){aQ ah c7(G,D,D+aH)aQ.bj(G,G);bs(aQ)r J>aH){aQ ah aR(G,J-aH+1,J)aQ.bj(G,G);bs(aQ);ab J>12 aF){
bs(mk(Q,1,J,cs?13:12,g,aP,af,0));bs(mk(Q,1,J,12,g,aP,af,1));y hQ=jp(Q,g,24);ep n(s(hQ),cs?10:4)aF;++Z){aO bR={hQ[Z]};A rm=b3?J:n(120,k(20,hv/2))bB W=0;W<s(bR)&&s(bR)<12;++W){hD aY Q.S[bR[W]+b],count=nG;c(B,n(count,10)){cM b?Q.al[dU[E]aj:Q.al[de[E]aj-1;
C(M&&M<J&&abs(M-hQ[Z])<=rm&&find(dT(bR),M)==bR.fc{bR.a2(M);bl}ab s(bR)<4)a9;ei(dT(bR));bs(pP(bR.front()+1,bR.back(),bR));}ep(cs?16:8)aF i8 b9=cx bm 18),J),D=eM-b9+1);bs(mk(Q,D,D+b9-1,cs?cx 11,13):11,g,aP,af,Z%4)an T dG;bI pG(bg,V aP n2;
H dX C(!aP&&ju()&&J>=6 aF z rj(Q,g,n(p,ad()+(p-ad())*0.55),af,cs))bv;C((b3||hv>=60)aF&&ri(Q,g,n(p,ad()+(p-ad())*0.45),af,cs))bv r rk(Q,aP,g,p,af,cs))bv;T dG aw pO(bg by gR){bJ cv aB,cu[q];cb(cv,Q.S);y oj=bd&fs,A&eI,X&F){fs=eI=0;X i,l;dC{A D=cv[G];cu[D]=G;
fs+=k(0,aG[D]-G)+k(0,G-a8[D]);}am nF cu[E]>=cu[K])++eI;fp(cv,ai);};A fs,eI;X F;oj(fs,eI,F);y j3=bd B,A M,X a){T(a>aE?(a-aE)*a7*100.0 bA)+B*5.0+M*20.0;};H bp=j3(fs,eI,F),bs=ad()bB B=0;!aI;++B z(B&255)==0&&es)aS;H d6=2.0*pow(2.5e-4,n(cN(ad()-bs)/k(1e-4,p-bs)));
A D=eM),N=eM);C((fs||eI)&&fa 4)){ep 8&&D>=aG[cv[D]]&&D<=a8[cv[D]]i8 G=eM);C(G<aG[cv[G]]||G>a8[cv[G]])D=G;}N=d8(cx aG[cv[D]],a8[cv[D]]),1,J)r D==N)a9;bi(cv[D],cv[N]);A cG,dA;X bW;oj(cG,dA,bW);H e7=j3(cG,dA,bW);C(e7<=bp||af.qo()*d6<bp-e7){fs=cG;eI=dA;F=bW;
bp=e7 w fs&&!eI&&d0&&em(cv)){Q.fI(cv);T;}}b5 bi(cv[D],cv[N]an V nA;cf iF{A Y,K;};aa dL bo a3[q+3];aa iF iv[2]a3[8];bJ l8[2]a3;aa float oI[4096];cf o1{cf lJ{H d,M;};A S aB,al a3,ao a3;lJ eH aB;X c0=0,fD=0;H f5=0,jt=0,fw=cN b8=0,j8=0,g4=0;
A eG[8],c1=0,cA=0,c9=0,hw=0,aX=0,jd=0,m6=0,ec=-1;V kG=j,g3=j,aP=j,he a3;A f[2048],hg[3000];gW&af;explicit o1(gW&e):af(e){cr(he cy(he));cr(eG cy(eG));c(B,4096)oI[B]=(float)log((B+0.5)/4096)ar H mV(){T oI[af.hO()>>52]ar H aK(H F)o{F*=j8;H a=F-b8;T F+(a+en(a))*0.5*fw ar H ms()o{
T(H)fD-i4)aw kk(H D,V ea){aa H iC a3 a3,fz a3,b6 a3,bV a3;f5=D;y fE=bd E,A K){T aP?0.0:ae(E,K,f5);};C(ea){H dP=k(dg,aI?e8:dg)*a7,cC=0,cP=0,P=1e-9;A dH=0;H cu=(dP>0.10)?n(3.5,pf am{H ak bS fY!gN){H Y=fE(E,K)-cu*eX[bu;gO=Y;ak=k(ak,Y);n3 b5 gO bS fz[E]=ak;}b6[J]=bV[J]=0;
C(aP||!lq(J,iC,fz,cC,cP,dH,b6,bV,j))bY b6[B]=bV[B]fi{b6[J]+=b6[B]/J;bV[J]+=bV[B]/J;}am fY!gN)P=k(P,en(fE(E,K)-b6[E]-bV[K]));b8=16000.0/P;j8=a7*b8;}hy aR(K,0,J)bo[bu=(dL)k(-32000.0,((E==J||K==J?0.0:(gN?-1.0:fE(E,K)))-b6[E]-bV[K])*b8);hD am{A G=0;iF*F=iv[b][E]bB P=n(6,nG);
G<P;++G){A K=(b?dU:de)dn;F[G]={b?bo[K][E]:bo[bu,K};}F[G++]={b?bo[J][E]:bo[E][J],J};l8[b][E]=G;}oH();}aU oH(){fD=0;aR(G,0,J)fD+=ao[bM]=bo[bM][S bZ]aw jx(o A*D){X i,l;cb(S,D);fp(S,i,l,c0);eH[0]={0,0};al[J]=0;on(1,J);oH()cT on(l1 H a=eH[x-1].d,a5=eH[x-1].M;kv n9 a+=(H)aN[D];
a5+=(H)aC[D];eH[G]={a,a5};}}cO aU og(A E z E<J&&!he[E]){he[E]=m;f[m6++&2047]=E;}}cO V dY(o aO*Z,dF,A b)o{dm a6(Y,Z[S[G]])C(cm>=F&&cm<=b)aT dl}V kL(dF)o{px>a8[bM]t mz]t T gY<=l5?!dY(bE,D,N,N+1,F):!dY(bD,N+1,F,e3;}V qk(A D,A h,A F)o{
C(b3)aT c(G,h)C(F+G>a8[S[D+G]]||D+G<aG[S[F+G]]t T!dY(bE,D,D+h-1,D+h,F+h-1)&&!dY(bD,F,F+h-1,D,F-1)ar H bh(A B,A W,A G)o{o lJ&D=eH[B],&N=eH[W],&F=eH[G];T(F.d-N.d)*(N.M-D.M)-(N.d-D.d)*(F.M-N.M)aw hu(dF,V bQ){A a=ch,a5=b1,ag=ba,Y=ci,M=ez,e=S[F+1];c0+=(X)bh(D-1,N,F);
fD-=ao[a]+ao[M]+ao[ag];ao[a]=bo[a][Y];ao[M]=bo[M][a5];ao[ag]=bo[ag][e];fD+=ao[a]+ao[M]+ao[ag];nE on(D,F);C(bQ)a4(A K:{dD,Y,M,e})og(K);C(ec>=0&&ec<2997){hg[ec++]=D;hg[ec++]=D+F-N-1;hg[ec++]=F;}}aU pU(){A aW=ec;ec=-1;bF(aW>0){aW-=3;hu(hg[aW],hg[aW+1],hg[aW+2],j an aU ot(V bQ){
hu(c9,g3?c9+hw-1:hw,g3?aX+hw-1:aX,bQ);C(g3)hu(c9,aX-1-hw,aX-1,bQ)ar V pS(H v z!kG&&cA&&fa cA+1)t C(kG)g4=v;++cA;T m cT oi(A i,A B,A W,A G,V a1){H v=i+jt-i4+bh(B,W,G));C((v>g4)&a1)C(kL(B+1,W,G)&&pS(v)){c9=B+1;hw=W;aX=G;g3=j;}}cO aU mH(et b){
A co=al[E]-b,D=S[co],ag=S[co+1],ce=ao[D]+c1,cC[8],mf=0;o iF*F=iv[b][E]po{cC[mf]=G;mf+=F[G].Y-eG[G]>ce;}c(a,mf){A G=cC[a],a5=F[G].K,bP=b?al[a5]:(a5==J?J:al[a5]-1),Z=S[bP+b];C(bP==co||Z==J)a9;A mJ=F[G].Y-eG[G]-ao[D]-ao[S[bP]],fN=c1-mJ,cP[8],mg=0,x=n(co,bP),a0=k(co,bP);
V fP=(co<bP)!=(b==1);o iF*l=iv[b][Z]bB P=0,aW=l8[b][Z];P<aW;++P){cP[mg]=P;mg+=l[P].Y-eG[P]>fN;}c(e,mg){A P=cP[e],Y=l[P].K,dk=b?cm:(Y==J?J:cm-1),K=S[dk],B=n(x,dk),W=k(a0,dk);V a1=fP?(dk<x)|(dk>a0):(dk>x)&(dk<a0);
oi(mJ+l[P].Y-eG[P]-ao[K]+(b?bo[D][S[dk+1]]:bo[K][ag]),B,co+bP+dk-B-W,W,a1);}o dL*jD=bo[b?D:Z];A gf=b?Z:ag;y k1=bd dk,A B,A W,A h){A K=S[dk];oi(mJ+jD[S[dk+1]]+bo[K][gf]-ao[K],B,W,h,m);};C(fP){a4(A h=a0+1,v=bm a0+3);h<=v;++h)k1(h,x,a0,h)bB h=x-1,v=k(0,x-3);
h>=v;--h)k1(h,h,x,a0)e0{A v=n(a0-1,x+3);aR(h,x+1,v)k1(h,x,h,a0)bB h=a0-1,P=k(v+1,a0-3);h>=P;--h)k1(h,x,h,a0 an}aU lk(et b){A a=b?al[E]-1:al[E]+1;C(a<1||a>J)T;o iF*l=iv[b][E];A ce=ao[b?S[a]:E]+c1 po C(l[G].Y-eG[G]>ce&&l[G].K!=J){A a5=al[l[G].K];c7(h,1,4){
A D=n(a,a5)-b*(h-1),F=k(a,a5)-b*(h-1),v=D+h-1,B=F+h-1 e1-D<=h||D<1||B>J)aS;A Y=bo[ch][ez]+bo[S aj[S[v+1]]+bo[S[F-1]][b1]+bo[S[v]][S[d2]-ao[ch]-ao[S[v]]-ao[S[F-1]]-ao[S aj-eG[G];o lJ&c5=eH dy,&c6=eH[v],&k8=eH[F-1],&ip=eH[B];
H iV=c6 .d-c5 .d,id=c6 .M-c5 .M,oS=k8 .d-c6 .d,ja=k8 .M-c6 .M,bk=ip.d-k8 .d,oY=ip.M-k8 .M;H K=Y+jt-i4+bk*(ja+id)+oS*id-iV*(ja+oY)-oS*oY);C(K>g4&&qk(D,h,F)&&pS(K)){c9=D;hw=h;aX=F;g3=m;}}}}cO A m9(et b)o{T iv[b][E][0].Y-ao[b?S[al[E]-1]:E];}V qp(H Z){
A h=cx 2,bm 32)),M=eM-h+1),N=cx M,M+h-2),F=M+h-1,a=S[M-1],ag=ba,a5=ez;H i=bo[a][ci]+bo[a5][S[M]]+bo[ag][S[F+1]]-ao[a]-ao[ag]-ao[a5]+i4)-i4+bh(M-1,N,F));C(i<=Z||!kL(M,N,F)t hu(M,N,F,j);aT}aU di(){kG=m;c1=0;bF(jd!=m6)aY f[jd++&2047];he[E]=j;c(i,50){g4=1e-3;
c9=0;jt=i4);mH(E,0);mH(E,1);C(eC){lk(E,0);lk(E,1)r!c9)aS;ot(m an kG=j;}};bC H ro(bg gR){fh=Q.S,*al=Q.al;cZ fv;H gC=k(hN*0.55,jC*0.7),hY=hZ(Q.cU,Q.c6,ck);ep 350&&fv be<180 i8 D=eM),E=b1,F;C(dc[E]&&(Z&1)){F=al[dU[E][af.oa(dc[E])]]e1<D)++F;}bw dd[E]){
F=al[de[E][af.oa(dd[E])]]e1>D)--F e0 F=cx aZ,aL)e1==D||F<aZ||F>aL)a9;jN D n1;H hX=hZ(Q.cU+bU,Q.c6+cW,ck+bh)-hY;C(hX<-1e-9&&hX>-0.2)fv.a2(-hX)r fv be>=16){A f=s(fv)/2;iT(fv ev,fv ev+f,fv.fc;gC=fv[f]*0.55;}T d8(gC,8e-5,0.04)aw pF(bg,H fR,H ml gR){
H bs=ad(),lC=k(1e-3,fR-bs),gC=ro(Q,af),d6=0,ed bS aa o1 d(af);A mK=0,hH=0;X fl=Q.cU,ai;k7 h1;V hq=j;d.aP=!aI&&ck>aE;d.fw=d.aP?0.0:(ck>aE?8.0:1.0+hr);H lL=gC*0.3,lM=gC*0.13;C(d.aP){lL=0.02/J;lM=1e-9;}cb(d.S,Q.S);d.kk(cV(Q.cU),m);d.jx(Q.S);y nO=c8 z hq){hq=j;
fp(h1 bX,ai);iK(h1 bX,ai an;y mi=c8 z d.c0<=aE){H v=(H)d.fD-d.j8*d.c0;C(v>ed){ed=v;cb(h1 bX,d.S);hq=m;}}};V di=j;iM bq=0;H ii=0.2;y no=c8){nO()i9(di||(bq&8191)==0)&&jS(d.S,gV bX,cV(eR))&&di){d.jx(gT ed bS}fp(d.S,ai);H D=cV(i);C(llabs(i-fl)>k(5000LL,(dR+fl)/8)){
fl=i;kQ(D);d.kk(D,m);ed bS}bw en(D/d.f5-1)>0.02){d.kk(D,j);ed bS}};a4(;;++bq z(bq&127 pl fR||(d.aP&&aI))aS;H cB=(e5-bs)/lC;d6=lL*pow(lM/lL,cB)*d.b8;c(G,8)d.eG[G]=(A)(d6*log(1.0+G));C(hH>=64&&!d.aP){H gp=(H)mK/hH;mK=hH=0;
C(cB>0.88?(gp>0.0||d.c0>aE):gp>0.3)d.fw=n(1e6,d.fw*(cB>0.88?1.6:1.25));bw gp<0.08&&d.c0>=dB(0.97))d.fw=k(0.25,d.fw*0.85)r cB>ii&&aI&&!d.aP){ii+=0.05;d.jx(gT ed bS}C((bq&1023)==0&&!d.aP)no();}++hH;mK+=d.c0>aE;d.g4=d6*d.mV();d.cA=d.c9=0;d.jt=d.aK((H)d.c0);d.c1=(A)(d.g4-0.25*d6);
A E=fa J),b=bq&1;c(f,3){A K=fa J);C(d.m9(K,b)>d.m9(E,b))E=K r eC&&fa 5))d.lk(E,b);b5 d.mH(E,b);V bG=d.c9>0;C(bG)d.ot(j);bG|=d.qp(d6*d.mV());C(bG)mi()r!aI||ml<=fR){Q.fI(d.S);T;}d.jx(gT fp(d.S,ai);d.kk(cV(i),j);cr(d.eG cy(d.eG));d.fw=k(d.fw,4.0);dC d.og(d.bM);
d.di();ed bS mi();bs=ad();lC=k(1e-3,ml-bs);H ji=d.ms();di=m;a4(bq=0;;++bq z(bq&31 pl ml)aS;C((bq&1023)==0){no();ji=d.ms();}d6=lM*pow(0.3,(e5-bs)/lC)*d.b8;}A a=cx 1,4),a5=cx 1,4),ag=cx 1,4),aW=a+a5+ag;C(aW>J)a9;A D=eM-aW+1),o7=eM-aW+1);y jl=bd G){T(d.bM==J?0:d.m9(d.bM,0));
};y ob=bd G){T jl(G-1)+jl(G+a-1)+jl(G+a+a5-1)+jl(G+aW-1);};C(ob(o7)>ob(D))D=o7;A N=D+aW-1 w d.kL(D,D+a-1,N))a9;d.ec=0;d.hu(D,D+a-1,N,m)w d.kL(D,D+a5-1,D+a5+ag-1)){d.pU();bF(d.jd!=d.m6)d.he[d.f[d.jd++&2047]]=j;a9;}d.hu(D,D+a5-1,D+a5+ag-1,m);d.di();H gv=d.ms();
C(d.ec>=2997||gv>=ji||gv-ji>d6*d.mV()){ji=gv;d.ec=-1;mi()e0 d.pU(an bC aU ql(bg by gR){eL)T;mF(Q,m,hG(p,0.14),m);eL)T;pG(Q,m,hG(p,0.14),af,m);eL)T;pF(Q,p,p,af);eL)gJ bw!aI aF)mF(Q,m,p,m)aw hl(fh){aa char cF[1<<16];char*M=cF;dC{C(G>1)*M++ =' ';A K=bM+1,mo=0;
char Z[8];bF(K){Z[mo++]=(char)('0'+K%10);K/=10;}bF(mo)*M++ =Z[--mo];}*M++ ='\n';fwrite(cF,1,(size_t)(M-cF),stdout);}cf gX{k7 S;n7 a1=j,fG=j;cL bR=-1;A cp=0;};cf o0{H eU,qK;};cf nz{H eU;o A*r3;};H nX(et,A,aU*M){A P=*(o A*)M;
T P==0?-(H)aL*1e6-gQ:P==1?(H)aZ*1e6+gQ:P==2?-(H)gQ:P==3?(H)gQ:P==4?-(H)gk[E]:(H)gk[E];}H rM(et cB,A G,aU*M){d4 F=*(o o0*)M;T(cB<J?ae(cB,E,F.eU)bA)-F.qK*0.002*gk[E]/J+(aL-G<5?1e-4/k(1,aL-G+1)bA);}H qP(et cB,A,aU*M){d4 F=*(o nz*)M;
T((cB<J&&F.r3[cB]==E)?10.0 bA)+(cB<J?ae(cB,E,F.eU)bA)-0.0004*(at?(H)gk[E]:0.5*(aZ+aL))/J;}H rN(et,A,aU*M){T-gk[E]+((gW*)M)->je()*100.0 aw l4(fT,o A*D,A cp){gX O;cb(O.S bX,D);O.cp=cp;dK(O.S bX,l0,O.a1)w O.a1)T;O.fG=O.d0;C(O.fG){O.bR=eB(l0);iK(O.S bX,l0);}
aJ.a2(cg(O))ar V qJ(o gX&D,o gX&N){T D.fG!=N.fG?D.fG>N.fG:(D.fG?D.bR>N.bR:D.F<N.F)aw mj(fT){c7(B,1,s(aJ)){gX G=cg(aJ b2;A W=B;bF(W>0&&qJ(G,aJ[W-1])){aJ[W]=cg(aJ[W-1]);--W;}aJ[W]=cg(G an bC aU oG(fT,o A*aA,dp p,A cp,A fC,V ra){h6 dK(aA,fe;C(a1){gH,cp);T;}bJ au aB,bQ[q],dA[q];
C(cw){H bK=at?(ra?a7*3.0:a7)bA;hD{cb(au,aA);dC bQ[au[G]]=G;A O=b?-1:1;bY aY dN[b?J-1-B:B],P=b?J+1:0,M=bQ[E];a6(Y,(b?bE[E]:bD[E]))P=b?n(P,bQ[Y]):k(P,bQ[Y]);C(b?(M>P):(M<P)){A N=P,e=b?k(1,aZ):bm aL);H ax bS X hn=0,eJ=0 bB f=M+O;b?(f>=e):(f<=e);f+=O){A Y=au[f];
hn+=aN[Y];eJ+=aC[Y];C(b?(f<=P):(f>=P)){A a=b?au[f-1]:Y,a5=b?Y:au[f+1];X bh=b?(ac*eJ-as*hn):(as*hn-ac*eJ);H b8=ae(a,E,g)+ae(E,a5,g)-ae(a,a5,g)-bK*bh;C(b8>ax){ax=b8;N=f;}}}a4(A G=M;G!=N;G+=O){au[G]=au[G+O];bQ[au[G]]=G;}au[N]=E;bQ[E]=N;}}dK(au,fe;C(a1 z F>aE&&at)oD(au);
l4(aJ,au,cp)eu fC>0){fill(dA,dA+J,-1);c7(G,1,J)C(!f4[aA[G]][aA bZ])dA[aA[G]]=aA bZ;nz hV{g,dA};C(iu(au,m,qP,&hV,fC,p))l4(aJ,au,cp an bC X mD(fT,o aO&f6,H g,A cp by,cZ*rA eq,cZ*rB eq z es)T-1;aO jX w lZ(f6,g,0.0,jX,p,-1,-1,rA,rB))T-1;X i=0;cj+1<J;++B)i+=bb[jX aj[jX[d2];
bJ aA aB;n8 bY aA[d2=jX[B];C(b3){lW(aA);gH,cp);C(iI>0.7){fy(aA+1,aA+J+1);lW(aA);gH,cp+100 an b5 oG(aJ,aA,g,p,cp,40,j);T i aw q8(fT,o ct&hb,dp p,A cp,H fL z es)T;bJ aA aB;n8 cM 1;a4(d4 i:hb){aO O;A l=M>1?aA[M-1]:-1;C(s(i)<=1||!lZ(i,g,fL,O,p,l,-1))O=i;
a6(E,O)aA[M++]=E r M==J+1)oG(aJ,aA,g,p,cp,(!fM||!cw)?32:0,m)aw oZ(fT,dp p,o cZ&b6,o cZ&bV){V ou=(s(b6)>=J&&s(bV)>=J);aa V gp[q];A gv fi{gp[B]=((aC[B]*mn+aN[B]*iJ)*a7<0.02);gv+=gp[B];}cZ nd=b6,ne=bV;y kP=c8 ct go,H bK,A cp,H fL,V rq=j z!ou||go be<2||es)T;bJ hT[q];
X d7[32],ca[32],bz[32],eJ[32];H gt[32],hd[32],ce[32],fN[32]bB cR=0;cR<4 d3 cR){A br=s(go);C(br<2||br>32)aS;c(F,br){d7[F]=ca[F]=0;a6(E,go[F]){hT[E]=F;d7[F]+=ac;ca[F]+=as;}}bz[0]=eJ[br-1]=0;c7(F,1,br)bz[F]=bz[F-1]+d7[F-1];dh(F,br-2,0)eJ[F]=eJ[F+1]+ca[F+1];
V kW=(cR==0&&gv>0&&gv<J/2);ct oN(br);A bG=0;am{c(F,br)gt[F]=hd[F]=ce[F]=fN[F]bS fY K!=E&&(!kW||!gp[K])){A F=hT[K];H ki=ae(K,E,g)+nd[K],kj=ae(E,K,g)+ne[K];C(ki>gt[F]){hd[F]=gt[F];gt[F]=ki;}bw ki>hd[F])hd[F]=ki;C(kj>ce[F]){fN[F]=ce[F];ce[F]=kj;}bw kj>fN[F])fN[F]=kj;
}A aX=hT[E];H ax bS c(F,br)C(gt[F]>-1e29){X r7=d7[F]-(hT[E]==F?ac:0),S=ca[F]-(hT[E]==F?as:0);H qZ=(rq&&hd[F]>-1e29)?(0.5*(gt[F]+hd[F]+ce[F]+fN[F])):(gt[F]+ce[F]);H b8=qZ-bK*a7*(as*(bz[F]+(r7>>1))+ac*(eJ[F]+(S>>1)));C(b8>ax){ax=b8;aX=F;}}bG+=(aX!=hT[E]);oN[aX]er}
go ah a4(y&i:oN)C(!i cK)go.a2(cg(i))w bG)aS r go be>=2)hB go,g,p,cp,fL);};ct aQ;cj<J;){A W=B+1;bF(W<J&&aN[bc aj*aC[bc bx==aN[bc bx*aC[bc aj)++W;aQ.bj(bc+B,bc+W);B=W r aQ be>=2&&aQ be<=32){hB aQ,g,p,31,0.0);C(aQ be<=16 z ou aF){A O=J+1;cZ P(O*O,0.0),nt,nu;
aO e;bY{P[B*O+B]=1e18;c(W,J)C(B!=W)P[W*O+B]=-ae(B,W,g);}P[J*O+J]=1e18;C(ox(O,O,P,e,p,&nt,&nu))bY{nd[B]=0.5*(b6[B]+nu b2;ne[B]=0.5*(bV[B]+nt b2;}}kP(aQ,cN 30,0.0,j);kP(aQ,cN 130,0.0,m an a4(A ay:{2,3,4,6,8,12,16})C(ay*3<=J aF){ct c4;c(B,ay)c4 .bj(bc+B*J/ay,bc+(B+1)*J/ay);
hB c4,g,p,32+ay,0.25);C(ay<=3 aF)hB c4,g,p,160+ay,1.8);C((ay==2&&io<dB(0.75))||(ay>=3&&ay<=8)){kP(c4,cN 140+ay,0.35,j);C(ay<=6)kP(c4,2.2,150+ay,0.6,j)r ay==8)a4(A v=0;v<3 d3 v){H dV=(v==0?0.005:(v==1?0.02:0.06))*aE;ct gF;cj<J;){aO i;X oq=0,os=0,ih=0;bF(B<J)aY bc[B];
X gB=ac*os-as*oq w i cK&&ih+gB>dV)aS;ih+=gB;oq+=ac;os+=as;i er++B;}gF.a2(cg(i))r gF be>=2&&gF be<=40)hB gF,g,p,170+v,0.4 an}bC aU rE(fT,H&g by){aO f6(J);iota(dT(f6),0);cZ b6,bV,kc,kd;X gq=mD(aJ,f6,g,20,p,&b6,&bV);C(gq>=0&&g*(dR+gq)<0.94 aF){H x=g,a0=n(g*25.0,cV(gq));
cL c2=aI?gb:-1.0L;cj<(b3?7:4)&&a0>x*(b3?1.015:1.05)aF;++B){H P=hz;X i=mD(aJ,f6,P,29,p,&kc,&kd);C(i<0)aS;(P*(dR+i)<1.0?x:a0)=P i9 gb>c2){c2=gb;b6=kc;bV=kd;}}g=hz;C(b3 aF&&mD(aJ,f6,g,29,p,&kc,&kd)>=0){b6=cg(kc);bV=cg(kd);ab b3&&at&&J>=20)oZ(aJ,g,p,b6,bV)w b3 aF){
y iL=c8 o ct&hb,A pR z hb be<2||es)T;cM 1,ak=0;a4(d4 i:hb){A O=s(i),a0=M+O-1;ak=k(ak,O);a6(E,i)C(aZ>a0||aL<M)T;M=a0+1 r M!=J+1||ak<4)T;hB hb,g,p,pR,at?0.25 bA);C(at&&ak>=24 aF){ct aQ;V b9=j;a4(d4 i:hb){A O=s(i);V mO=(O>=24);C(mO&&cw){aq b{};a6(E,i)b.gw(cX[E]cl;
a6(E,i)C(b fg){mO=j;aS;ab!mO){aQ.a2(i);a9;}b9=m;y D=i;ei(D bX,D bX+O,iE);aQ.bj(D ev,D ev+O/2);aQ.bj(D ev+O/2,D.fc r b9)hB aQ,g,p,pR+2,0.35 an;A ov=0 w fM){bJ gf aB,eY aB;cr(gf cy(A)fV;cr(eY cy(A)fV;bY{++gf[aG aj;++eY[a8 aj;}dC{gf[G]+=gf bf;eY[G]+=eY bf;}ct j5;
A eI=0;dC C(gf[G]==G&&eY[G]==G){aO N;bY C(aG[B]>eI&&a8[B]<=G)N.a2(B);j5 .a2(cg(N));eI=G r j5 be>=2&&j5 be<=40){ov=s(j5);iL(j5,50);ab cw aF){A P=*max_element(fo,fo+J);C(P>=1&&P<=30&&P+1!=ov){ct p6(P+1);bY p6[fo aj.a2(B);iL(p6,56);
ab at&&J>=20&&iq<=J&&fM&&!cd aF)oZ(aJ,g,hG(p,0.22),b6,bV an V nA;bC aU rF(fT,H g,V cR gR){bJ aA aB,eA aB;H p=d1*0.56,eE<=64?n(0.95,fk*0.25):n(1.32,fk*0.34));V nQ=(!b3&&(cR||(at&&eE<=64)))||(b3&&cR&&at)i9!eC&&eE>64)nQ=j;C(nQ aF){H c9=aI?cV(eR):g,mT=0.02;n7 kf=j;
A qi=k(512,96000000/k(1,J*36));y hI=c8 H f5,H bK,A qh,V gs,A rp,H qw,A qa,V gD,A*oT eq z es t V E=j;H nT aM w op(f5,2.0e-6,bK,n(qh,qi),gs,aA,ai,p,&E,qw,qa,gD,&nT)t mT=k(0.008,nT)e1>aE&&at){oD(aA);V a1;dK(aA,fe;}gH,rp);kf=E;C(oT)cb(oT,aA);aT};C(eE<=64){
A gd=d8(450000/k(1,J*k(8,eE)),220,900);H mZ=(cR&&at)?0.5 bA,me=at?a7 bA;A is=cR?2:0;y kC=c8 H D){T cR?D bA;};V eg=hI(kC(c9),me,gd,m,70,mZ,cR?1:0,j,eA);H gj=mT kt;A f9=gd w kf aF){f9=d8((A)(gd*((p-ad())*0.45/gj)),gd+120,eE<=40?18000:4000);
eg=hI(kC(c9),me,f9,m,71,mZ,is,j,eA)||eg kt r eg&&kf&&d0 aF){H kE=cV(i);V rb=(aE==dg);cj<(cR?3:1)aF;++B z!hI(kC(kE),a7,k(3000,f9),rb,73+B,0.0,0,j)||!kf||F>aE)aS w cR){hm=m;bl H cQ=cV(i);C(en(cQ-kE)<=kE*1e-7){hm=m;bl kE=cQ;ab!hm aF){
A lb=d8((A)(gd*((p-ad())*0.85/gj)),220,n(f9,2400));C(hI(kC(c9),me,lb,m,72,mZ,is,m)&&eg)jS(eA,aA,c9);C(at&&cR aF){gS a7*3.0,n(1100,gd*2),m,76,cN 2,j)i9 e8>=dB(0.96)aF)gS a7*10.0,n(900,gd*2),m,77,cN 2,j an}b5{H rO=p;p=hG(p,0.52);V p7=!b3&&hI(g,0.0,1400,m,78,0.0,-1,j);
p=rO;A gc=b3?180:(cd?320:(eE<=120?640:380));H ja=lo>dB(0.95)?5.0:(lo>dB(0.85)?2.0:1.0);H k0=at?(cd?a7*ja:a7)bA,qv=at?(cd?(eX==f7?0.50 bA):0.75)bA;cL cS=aI?gb:-1.0L;V eg=gS k0,gc,m,70,qv,cd?0:1,j,eA);H gj=mT;X p4=F;
V rg=eg&&cS>0.0L&&(b3?(F>aE||eB(ai)<cS*0.992L):((!cd||p7)&&d0&&eB(ai)<cS*0.975L))kt w rg aF){H e=p-ad();A nW=(A)(gc*(e*0.45/gj)),iS=(A)(gc*(e*0.80/gj)),f9=gc,is=cd?0:2;H oM=cd?((!eg||p4>aE)?k0*1.8:k(a7,k0*(p4<dB(0.995)?0.65:0.80))):k0;H oL=at?(cd?(eX==f7?0.75 bA):1.0)bA;
C(nW>=gc+60||(cd&&iS>=220)){f9=d8(nW,n(iS,cd?220:gc+60),n(iS,cd?1400:2200));eg=gS oM,f9,m,71,oL,is,j,eA)||eg kt;}H fx=p-ad();C(fx>=gj*0.40){A lb=d8((A)(gc*(fx*0.85/gj)),180,n(f9,cd?1100:1600));
C(gS oM,lb,m,72,oL,is,m)&&eg)jS(eA,aA,c9)r at&&!cd&&aI&&e8>=dB(0.96)aF)gS a7*3.5,n(1000,f9),m,76,cN 2,j);C(eC&&aI&&at&&!p7){p=d1*0.64,1.05);V a1=gS 2*a7,800,m,79,cN 2,m,eA);C(gS 2*a7,720,m,79,cN 2,j)&&a1)jS(eA,aA,c9 an ab aJ cK){gX O;O.S[0]=O.S[J+1]=J;bY O.S[d2=dN[B];
dK(O.S bX,l0,O.a1);aJ.a2(cg(O));}mj(aJ)w aI){od(m,d1*0.52,0.15));le();C(cw)nr(d1*0.56,0.12));H iX=d1*0.62,0.22)bB f=0;f<3&&ad()<iX;++f){A P=f==0?4:(f==1?2:5);C(iu(aA,f<2,nX,&P,128,iX))gH,80+f);}mj(aJ)bB e=0;!aI i3*0.90;++e){A oz=n(e,s(aJ)-1);hF Q;
Q.fI(aJ[oz].S bX)w aJ[oz].a1)pO(Q,d1*0.94,0.6),af);b5{ql(Q,d1*0.90,0.45),af);eL&&em(Q.S))aS;C(e>=2&&!aI)pO(Q,d1*0.94,0.6),af)r e>=6&&!aI i3*0.88&&iu(aA,m,rN,&af,32,d1*0.90,0.08))){gH,85+e);mj(aJ)eu aI&&at&&e8>=dB(0.988)){H ax aM,hY=hZ(eR,lV,0);
a4(d4 aD:aJ)C(!aD.fG&&aD.a1&&aD.F>e8){H nv=(aD.F-e8)*a7,hX=hZ(aD.i,aD.l,0)-hY;C(nv>1e-4&&hX>0.0)ax=k(ax,hX/nv);}hr=d8(ax-cN 0.0,40.0);C(e8>=dB(0.995))hr=k(hr,3.0);}bI nA{bJ fn aB,mM[q][2],ej[q][2],aA aB;aa X c4[q][2],dO[q][2],aX[q][2];aa int8_t oX[q][2],az[q];
A P=0,b=0;fn[0]=0;aV pA=0,pB=0,hp=0,pJ=0;dC{pA^=kl[hL[G]];pB^=kl[iG[G]];hp+=mw[hL[G]];pJ+=mw[iG[G]];C(pA==pB&&hp==pJ)fn[++P]=G r P<2 t X pc=hs;c(B,P){A x=fn[B]+1,a0=fn[d2;kv C(hL[G]!=iG[G]){++b;bl c(F,2){o A*f=F?iG:hL;X a=pc,aD=0,i=0,l=0;kv aY f[G];aD+=as*a+ht[E]*ac;
a+=ac;C(G<a0){i+=bb[E][f bZ];l+=bn[E][f bZ];}}c4[dq=i;dO[dq=l;aX[dq=aD;mM[dq=f[x];ej[dq=f[a0];}kv pc+=aN[hL[G]]r b<2 t n8 V dG=j;cL c2=aI?gb:-1.0L;y m8=c8 H bK,X&bk,V&dj)->V{y ao=bd B,A F){T g*c4[dq i6 dO[dq-bK*aX[dq;};H av[2]={ao(0,0),ao(0,1)};c7(B,1,P){
H b7[2];c(F,2){H iP=av[0]+ae(ej[B-1][0],mM[dq,g),iQ=av[1]+ae(ej[B-1][1],mM[dq,g);oX[dq=iQ>iP;b7[F]=k(iP,iQ)+ao(B,F);}av[0]=b7[0];av[1]=b7[1];}A F=av[1]>av[0],g5=0;dh(B,P-1,0){az[B]=(int8_t)F;g5|=1<<F;C(B)F=oX[dq r g5!=3){bk=0;dj=j;dl}
c(B,P)hh(aA+fn[B]+1,(az[B]?iG:hL)+fn[B]+1,gU(A)*(fn[d2-fn b2);X i,l;V a1;dK(aA,i,l,bk,a1);dj=a1&&bk<=aE;C(dj){iK(aA,i,l,bk);cL M=eB(i,l,bk);C(M>c2){c2=M;bv;}}T a1;};X bk=0;V dj=j;C(m8(a7,bk,dj)&&!dj&&bk>aE){H x=a7,a0=a7*2.5 bB O=0;O<10&&!dj;++O){m8(a0,bk,dj)w dj){
x=a0;a0*=3.0;ab dj)c(O,6){H iR=hz;m8(iR,bk,dj);(dj?a0:x)=iR;}}T dG aw rG(fT,H g,V cR gR z jc)eX=dM;bw cR&&aI&&eX==dM i3*0.65)oc(d1*0.68,0.065));C(cR)kQ(aI?cV(eR):g);bt<k7>g2;C(aI)g2 .a2(gV);a4(d4 aD:aJ z!aD.fG&&aI)a9;V a1=m;a4(d4 O:g2){A b=0;dC b+=(O[G]!=aD.bM);
C(b<k(4,J/10)){a1=j;aS;ab a1){g2 .a2(aD.S);C(g2 be>=4)aS;ab g2 cK)g2 .a2(aJ[0].S);H p=d1*0.54,0.24);cj<s(g2)aF;++B){H O=hG(p,B?0.045:0.12);hF Q;Q.fI(g2[B]bX);eL){mF(Q,j,ad()+(O-ad())*0.55,j);pG(Q,j,O,af,j);ab aI&&cR)kQ(cV(eR));C(aI i3-0.02){hF Q;Q.fI(gT H Z=ad(),l=fk-0.005;
pF(Q,Z+(l-Z)*0.7,l,af);}bJ aA aB;C(b3&&aI){cb(aA,gT lW(aA);em(aA)r aI){h6 C(!dK(gV bX,fe){aI=j;a4(d4 aD:aJ)C(em(aD.S bX))bl}}}A main(){using namespace qu;o3=lj::now();aa qV jQ;J=(A)eN;C(J<=0)T 0;hs=eN;aE=eN;hE=(J+63)>>6;a7=1.0/aE;bY{o5[B]=jQ.mb();aN[B]=eN;
aC[B]=eN;ht[B]=eN;dR+=o5[B];li+=aC[B]*hs+ht[B]*aN[B];mn+=aN[B];iJ+=aC[B];}lN=dR+100000LL*(J-1);bY c(W,J)bb[ds=jQ.mb();bY c(W,J)bn[ds=(dL)jQ.mb();iq=(A)eN;m0 .gy(iq);c(B,iq)aY(A)eN-1,K=(A)eN-1;m0[B]={E,K};bE[jK;bD[K]er}bY{ly[B]=aG[B]=(A)eN;lz[B]=a8[B]=(A)eN r J==1){
A M[3]={1,0,1};hl(M);T 0 r J==2){A co[4]={2,0,1,2},bP[4]={2,1,0,2};em(co);em(bP);hl(aI?gV bX:co);T 0;}gW af(0x2291A20261217ULL^(aV)(J*1000003+iq)^(aV)aE);bY{kl[B]=af.hO();mw[B]=af.hO();}iota(bc,bc+J,0);ei(bc,bc+J,iE);X mA=0;{X hV=hs,oE=hs;io fi aY bc[B],K=bc[J-1-B];
gQ=B;io+=as*hV+ht[E]*ac;hV+=ac;mA+=aC[K]*oE+ht[K]*aN[K];oE+=aN[K];}}at=((mA-io)*a7>0.002)||(mA>aE);od(j,n(fk*0.08,0.25));le();X g3 fi g3+=a8[B]-aG[B]+1;hv=(A)(g3/J);mQ=(hv<=k(12,J/5));eE=0;dC{A F fi C(aG[B]<=G&&a8[B]>=G)++F;eE=k(eE,F);}fM=m;cj<J&&fM;++B)C(ly[B]>1||lz[B]<J)fM=j;
b3=!cw&&fM;H p1=1.0/k(cN(H)(dR+50000LL*(J-1)));{H cC=0,cP=0,hq=0,ef=1e30,ak bS A cA=0,kX=J>200?2:1;cj<J;B+=kX)a4(A W=B+1;W<J;W+=kX){H D=ae(B,W,p1),N=ae(W,B,p1);cC+=D+N;cP+=D*D+N*N;hq+=en(D-N);ef=n({ef,D,N});ak=k({ak,D,N});cA+=2 r cA){H P=cC/cA,kV=hK(k(0.0,cP/cA-P*P));
jC=kV>1e-12?kV:(ak-ef);iI=kV>1e-12?d8(1.0-(hq/(cA/2))/(1.5*kV),0.0,1.0)bA;}}V eZ=(jC>1e-12)w eZ){cj<J&&!eZ;++B)c(W,J)C(B!=W&&(bb[ds||bn[ds)){eZ=m;aS;ab J<=18||eE<=14){rl(rW,n(fk*0.50,1.5))i9 hm){hl(gT T 0;ab cw)nr(d1*0.20,0.35));b5 bY gk[B]=hJ[B];bt<gX>aJ;
A aA aB;H p=d1*0.22,0.30);hh(gZ,cw?dN bX:bc,gU(A)*J);X aX=1LL<<62;c(B,6)C((B<4||cw)&&(B<2||ad()<p)&&iu(aA,!(B&1),nX,&B,B<2?0:64,p)){gH,B+1)w aJ cK&&aJ.back().F<aX){aX=aJ.back().F;hh(gZ,aA+1,gU(A)*J);ab!b3&&at)ni();C(eZ)qI();X fu fi{jv P=0;c(W,J)C(!f4[ds)P=k(P,bb[ds);
fu+=P;}H g=cV(fu);C(eZ){kQ(g);H qL[]={0.0,0.25,cN 4.0,16.0};cj<(at?5:2)i3*0.22;++B){o0 F{g,qL[B]};C(iu(aA,m,rM,&F,32,fk*0.25))gH,10+B);ab!eZ&&aI&&e8<=dg){hl(gT T 0;}p=d1*0.30,0.50);C(eZ aF)rE(aJ,g,p);C(eZ i3*0.40)oc(d1*0.45,0.065));rF(aJ,g,eZ,af)i9 hm){hl(gT T 0;
}rG(aJ,g,eZ,af);hl(aI?gV bX:aJ[0].S bX);T 0;}
