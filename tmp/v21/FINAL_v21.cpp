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
#define bD __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bD __attribute__((noinline))
#else
#define bD
#endif
#define A int
#define B if
#define H double
#define T return
#define j false
#define X bool
#define m true
#define s const
#define a4 for
#define n min
#define k max
#define aT void
#define y auto
#define aa static
#define a2 push_back
#define cO inline
#define aR break
#define b6 else
#define a9 continue
#define nD clear
#define pz size
#define py data
#define bs vector
#define bF while
#define iA long
#define gV sizeof
#define bi swap
#define bj emplace_back
#define nE begin
#define q0 empty
#define fi second
#define cs memset
#define eT reserve
#define q2 move
#define cg struct
#define hK sqrt
#define dA clamp
#define dL int16_t
#define fH fabs
#define ei sort
#define g8 __builtin_popcountll
#define fn first
#define fx reverse
#define gz resize
#define hh memcpy
#define iP nth_element
#define l0 rotate
#define iK uint8_t
#define k5 __builtin_ctz
#define k6 __builtin_ctzll
#define jd constexpr
#define c(i,n) for(int i=0;i<(n);++i)
#define aQ(i,a,b) for(int i=(a);i<=(b);++i)
#define a6(i,v) for(int i:v)
#define ey(i,n) for(int i=1;i<=(n);++i)
#define c6(i,a,b) for(int i=(a);i<(b);++i)
#define dT(v) v.begin(),v.end()
#define di(i,a,b) for(int i=(a);i>=(b);--i)
#define aG &&ad()<o
#define bO bV,cX,bh
#define cI A D,A N
#define ai i,l,F
#define bY c(C,J)
#define a3 [p+1]
#define t )T j;
#define am c(E,J)
#define ck a4(A C=0;C
#define dF a,a5,ag
#define dl T j;
#define dY f=cn(S.cW);
#define bt E][K]
#define aC [p+2]
#define eM B(S.bz<=aF
#define bN Q[G]
#define en ;a;a&=a-1)
#define ar ;}cO
#define dm aQ(G,D,N)
#define ch std::q2
#define ac aN[E]
#define aw .pz()
#define ax ;}bD aT
#define aL a8[E]
#define cy af.q1(
#define fV c(Y,hF)a4(aU
#define ah .nD();
#define aZ aH[E]
#define ki s A*Q=S.Q,*al=S.al;X dJ=j
#define ci Q[D-1]
#define dn [E][G]
#define as aD[E]
#define eo a4(A Z=0;Z<
#define bU .Y[Y]
#define be =-1e30;
#define cj Q[N+1]
#define bd [&](A
#define aY {A E=
#define aS T m;
#define dE ey(G,J)
#define hy W bV,W cX,W bh
#define q ;}B(
#define b2 Q[D]
#define fU bs<gX>&aJ
#define bM .py()
#define eL {A M=al
#define h8 W i,W l,W F
#define jD ac*aD[K]-aN[K]*as
#define ab }}B(
#define eO jM.q3()
#define my E]bU;P;P&=P-1){A K=ga(Y,P)
#define mz aQ(K,0,J)B(a1(E,K)){H Y=fG
#define kq a4(A D=1;D<J aG;++D)
#define bB :0.0
#define cm al[Y]
#define bZ [G+1]
#define bC ;a4(A
#define ba Q[N]
#define aj [C]]
#define bf [G-1]
#define bJ aa A
#define er =nullptr
#define aM =0.0
#define dt .db(E);
#define dG N-D+1
#define bg hG&S
#define bv b6 B(
#define i1 a6(K,dh[E])
#define d1 F<=aF
#define d2 hH(fj
#define gJ kz(aJ,aA
#define fZ c(K,J)B(
#define gI ,i,l);eS
#define h7 W ai;X a1;
#define bI }bD X
#define fW *(J+2))
#define fX cE.nE()
#define ms W&i,W&l,W&G){s A*Q=O.Q
#define mt aQ(G,N+1,F)B(G-gY<aH[bN
#define kl aQ(G,aH[E],a8[E])
#define mu a6(K,(cY?bE[E]:bQ[E]))
#define mv ,F,dF);W bO;l1(S,dF,bO)
#define ep .a2(E);
#define bu dJ=m
#define eN cy 1,J
#define mw ,H o,gW&af,X ct){X dJ=j
#define cJ .q0()
#define dr D][N]
#define eq ad()>=o
#define km W&fk,W&jP,W&bk
#define kn Q+D,Q+N+1
#define ko ;B(nH(S,bO,f)&&
#define kp ;B(aB)c9=cn(f0)
#define fY |=1ULL<<
#define cK ,hF)
#define ds C][V]
#define i0 hK(x*a0)
#define mx cC+=Y;cP+=Y*Y;++dK;}
#define jC {B(ad()>nG)T
#define kj a6(Y,bE[Q[G]])
#define dp H f,H
#define kk qB(S,D,N,f1,f
#define cz ,0,gV
#define d0 e[1]
#define dq C][F]
#define cl S.bz
#define mr Q[F+1],Q[F],Q[F+1]
#define hz aQ(E,0,J)
#define cL iA H
#define eP ;using
#define fe end())
#define n5 =-Y;ez=k(ez,fH(Y))
#define n6 ;bF(F>='0'&&F<='9'){
#define w ;B(!
#define dy iB[G]
#define ff C].fi
#define fg ai,a1)
#define i5 aK((H)bz
#define d3 C+1]
#define dz da[K]
#define h9 ,cF,b5)
#define kt B(F<1||F>J||
#define b3 [C])
#define d4 aG;++
#define bl aR;}
#define d5 s y&
#define ku O.i,O.l,O.F
#define jJ A dF;qA(D,
#define z ){B(
#define bw [V]]
#define e0 e[0]
#define es (A E,A
#define ph (cQ>x&&cQ<a0)?cQ:((x>0.0&&a0<1e8)
#define kv da[E].dZ(K)
#define jE ;aQ(G,h,d)
#define gN F=hL()
#define i3 .dZ(Y)&&
#define ks a4(A V=0;V<n(
#define n0 >1?1.0/hK((H
#define gO c(C,G)
#define i4 &&ad()<fj
#define n1 ;W i=0,l=0,F=0;X
#define n2 aA[0]=aA[J+1]=J;
#define bP s A*
#define pc hK(1.0+k(hr,dP>0.85?6.0 bB))):0.02;
#define n3 bU en jN(ga(Y,a));
#define jF ].d6(d7 cK
#define n4 {A D=bN;al[D]=G;
#define jG E].a2(K)
#define fb af.nF(
#define jH 1;b0=m;}
#define jI iD(x,a0,
#define dw [D-1]
#define fc .q5();
#define fd .dZ(E)
#define dx e[2]
#define pd ;H ao;W dX;A c1;B(qD(M,ao,dX,c1)
#define pe a6(K,(cY?bE[b0]:bQ[b0]))--bV[K
#define pf e0>d0){bi(e0,d0);bi(b1[0],b1[1
#define pg O.cZ[N]);eS(ci,cj,ci,b2 gI(Q[F
#define pa k(0LL,v(E,h)-ay[E])+k(0LL,v
#define pb (f2>0.0)||!fI(f2))T;H jS=1.0/f2;
#define kr aQ(G,x,a0)
#define du O.by
#define i2 c(C,aI)
#define dv S.bN
#define gK [p];aa
#define gL q4(S);
#define gM e5*0.5
#define fa eR[E]
#define gR eT(J)
#define gS hJ[E]
#define c8 [&](
#define cU 1.0,
#define eQ aH[K]
#define gT ,gW&af
#define gU hI(c9,
#define i8 c(Y,hF)
#define i9 ;++Z){A
#define nB ;B(K>ao){ao=K;
#define dH cI,A F
#define pr *expl(-(cL)F/(cL)aF)*expl(-2.0e-6L*(cL
#define ps h9)aS B(b5&&bK>a7*1.15&&cl<dD(0.995)&&
#define cV ar aT
#define pt B(b4)aS A gY=dG,l2=F-N;dm B(G+l2
#define pu Z bM+Z aw,iF);a6(E,Z)gk[E]=cD++
#define kx ;bY aY gZ[C];
#define fh =0;bY
#define bm n(J,
#define e3 D,N)
#define hE c(b,2)
#define e4 ;}b6
#define nC cs(f1+D cz(char)*
#define pv 1,jQ=-1,jR=-1;W c3=0,dO=0,aW
#define pw ]<P)P=gl[G]q!fI(P))T;H f2 aM
#define px bC G=0,aV=l3[b][E];G<aV;++G)
#define jK D,N,bO);
#define bx ,H o
#define cM A M=
#define e1 ;B(F
#define ev .nE()
#define ew M+1)
#define an );}}
#define cN 0.0,
#define e2 ag dn
#define pj am{A D=b?Y:E,N=b?E:Y w f3[dr
#define n7 ){jO(fF bM);T 0;
#define pk {g4[c2[ff]=S;qC[F++]=c2[ff;
#define jL q9,q8,q7
#define pl a4(A l=O.g;l>=0;l=e7[l].aV)
#define n8 b?de[E]:df[E]
#define pm &&!aK;++F)aK=iD(D+1,M-1,F)
#define i6 (s hG&O
#define n9 a6(K,bE[E])B(
#define nA l0(kn,Q+F+1);
#define i7 -2.0e-6*
#define pn ;H nJ=bQ[E]aw n0)bQ[E]aw):cU
#define po eL[dg[a]aj;X aK=j;B(M>D+1)
#define kw A x,A a0){
#define pp ;B(e>=M&&e<D)aK=iD(M,e,D)
#define pq )==0){H e6=ad();nI();B(e6>=
#define ex O.cZ
#define et a8[K]
#define hA ky[Z].
#define hB cG[C].
#define hC q6(aJ,
#define eu ;}ab
#define pi ]=O>1e-300?1.0/(O+1e-15)bB;}
#define gP f3[bt
#define gQ iC[bt
#define hD dK[G]
namespace qt{using namespace std eP W=iA iA eP aU=unsigned iA iA eP hO=uint32_t eP jo=int32_t eP ld=chrono::steady_clock eP aO=bs<A>eP ca=bs<H>eP eU=bs<pair<A,A>>eP g7=bs<pair<H,A>>eP cu=bs<bs<A>>;jd A p=500,qV=8,le=64 eP k3=array<A,p+2>;template<class d8>cO A r(s d8&K){
T(A)K aw cV el(g7&K,A G,X O=j){A aV=r(K);B(G<aV)iP(K ev,K ev+G,K.fe;B(O)ei(K ev,K ev+n(G,aV));}ld::time_point nx;jd H fj=(H)TIME_LIMIT_SEC;cO H ad(){T chrono::duration<H>(ld::now()-nx).count()ar H hH(H F,H b){T n(F,ad()+b);}cg qT{aa jd size_t o0=1<<20;char N[o0];
size_t C=0,aV=0;cO char hL(z C>=aV){aV=fread(N,1,o0,stdin);C=0 w aV)T 0;}T N[C++]ar W q3(){char gN;bF(F&&F<=' ')gN;W K=0 n6 K=K*10+(F-'0');gN;}T K ar jo mV(){char gN;bF(F&&F<=' ')gN;jo K=0,v=0;A b=0 n6 K=K*10+(F-'0');gN q F=='.'){gN n6 B(b<3){v=v*10+(F-'0');
++b;}gN;}}bF(b<3){v*=10;++b;}T K*1000+v;}};cg gW{aU O[4];explicit gW(aU qs=0x9e3779b97f4a7c15ULL){y h1=[](aU&a){aU ag=(a+=0x9e3779b97f4a7c15ULL);ag=(ag^(ag>>30))*0xbf58476d1ce4e5b9ULL;ag=(ag^(ag>>27))*0x94d049bb133111ebULL;T ag^(ag>>31);};c(C,4)O[C]=h1(qs);
}aa cO aU pA(aU a,A G){T(a<<G)|(a>>(64-G))ar aU hP(){s aU d=pA(O[1]*5,7)*9,Z=O[1]<<17;O[2]^=O[0];O[3]^=O[1];O[1]^=O[2];O[0]^=O[3];O[2]^=Z;O[3]=pA(O[3],45);T d ar A nF(A aV){T(A)(((hO)hP()*(aU)aV)>>32)ar A q1(kw T x+nF(a0-x+1)ar H jX(){
T(hP()>>11)*(1.0/9007199254740992.0)ar H qn(){H E=jX();T log(E<1e-18?1e-18:E)ar A oV(A cA){aU a=hP();hO d=(hO)(((a>>32)*100)>>32);T(A)(((a&0xFFFFFFFFULL)*(hO)n(d<30?1:(d<65?4:(d<90?12:cA)),cA))>>32 an;cg ap{aU Y[qV];cO aT q5(){cs(Y cz(Y))cV db(A C){Y[C>>6]fY(C&63)cV gf(A C){
Y[C>>6]&=~(1ULL<<(C&63))ar X dZ(A C)s{T(Y[C>>6]>>(C&63))&1ULL cV gw(s ap&g,A e6){c(C,e6)Y[C]|=g.Y[C]ar X d6(s ap&g,A e6)s{c(C,e6)B(Y[C]&g.Y b3 aS dl}cO X pM(s ap&g,A e6)s{aU D=0;c(C,e6)D|=Y[C]&~g.Y[C];T D==0 ar A rz(A e6)s{A F=0;c(C,e6)F+=g8(Y b3;T F;}};A J,in,hF;
W hs,aF,lc,mh,iG,ij=0,dd=0,dR=0,lF=0;H a7 aM,hr aM;cO H nj(){T(1.0+hr)*a7;}jo nz a3,bb a3 a3;dL bn a3 a3;W aN a3,aD a3,ht a3,l9[p];A ls[p],lt[p],aH[p],a8[p];eU lu;ap da[p],eR[p];X f3[p][p],fo[p],jU aC;aO bE[p],bQ[p],dN,pR;eU pS;A bc[p],hJ[p],gk[p],fl[p],gZ[p];
H k1[p];X ce=j;W ih a3,ii a3;float dM[p][p];X jV=j,oj=j;aU kh[p],mq[p];H il aM,j8 aM,hN aM;X cx=j,mK=j,b4=j,fN=j,rY=j,eC=j,at=j,hm=j;A hv=0,eE=0,k2=0;A df[p],de[p];A dg[p][le],dU[p][le];X aB=j;k3 fF;W f0=-1,lN=0,e9=numeric_limits<W>::k();cL gp=-1.0L;H nW be A kL=0,kK=0,kJ=0;
bD cL eB(h8 z lF==0)T 100.0L pr)l);B(dR+i<=0)T 0.0L;T 100.0L*((cL)(dR+i)/(cL)lF)pr)l)ar H hZ(h8){W od=dR+i;T(od>0?log((H)od):-30.0)-a7*F i7 l;bI iq(W lA,W nN,W f7,W gq,W nM,W lU){cL cp=eB(lA,nN,f7),iT=eB(gq,nM,lU);B(cp>iT+1e-18L)aS B(cp+1e-18L<iT t B(lA!=gq)T lA>gq;
B(f7!=lU)T f7<lU;T nN<nM;bI lP(h8){T d1&&(!aB||iq(ai,f0,lN,e9))ar W dD(H v){T(W)((cL)aF*(cL)v)ar X jm(){T j8>1e-12||hN>1e-9 ar H cn(W i){T 1.0/k(cU(H)(dR+i))ar H ae es K,H fD){T fD*bb[bt i7 bn[bt ar X qW(h8,W c3,W dO,W aW,X aX){
T aX?(F<aW):(d1&&(aW>aF||iq(ai,c3,dO,aW)))cV cc(A*b,bP O){b[0]=b[J+1]=J;hh(b+1,O+1,gV(A)*J)cV qA(dH,A&a,A&a5,A&ag){a=F>N?D:F;a5=F>N?N:D-1;ag=F>N?F:N ar A ga(A Y,aU P){T(Y<<6)|k6(P)cV fm(bP Q,km){W a=hs,F=0,i=0,l=0;dE{A D=bN;F+=aD[D]*a+ht[D]*aN[D];a+=aN[D];
B(G<J){i+=bb[D][Q bZ];l+=bn[D][Q bZ];}}fk=i;jP=l;bk=F;bI dW(bP Q,km,X&iS){bJ pI[p],cS[p],S=0;++S;iS=m;dE{A D=bN;B(D<0||D>=J||pI[D]==S){iS=j;dl}pI[D]=S;cS[D]=G;B(G<ls[D]||G>lt[D])iS=j;}a4(y[E,K]:lu)B(cS[E]>=cS[K])iS=j;fm(Q,fk,jP,bk);T iS&&bk<=aF ax pP(bP Q,h8 z!lP(ai))T;
W jL;X a1 w dW(Q,jL,a1)||!lP(jL))T;aB=m;cc(fF bM,Q);f0=q9;lN=q8;e9=q7;gp=eB(jL);nW=hZ(jL)cV iH(bP Q,h8 z F>aF)T w aB||gp<=0.0L||hZ(ai)>=nW-1e-6)pP(Q,ai);bI em(bP Q){h7 B(!dW(Q,fg t X ov=lP(ai);B(ov)pP(Q,ai);T ov ar X iF(cI){W h=aN[D]*aD[N],d=aN[N]*aD[D];B(h!=d)T h<d;
T aD[D]!=aD[N]?aD[D]>aD[N]:D<N ax lS(s cu&dh,X&a1){a1=m;aO mJ(J,0);am i1++mJ[K];dN ah aO e;e.gR;am B(!mJ[E])e ep c(aK,r(e))aY e[aK];dN ep i1 B(!--mJ[K])e.a2(K)q r(dN)!=J){a1=j;T;}am{da[E]fc fa fc}a6(E,dN)i1{dz dt dz.gw(da[E]cK;}di(C,J-1,0)aY dN[C];i1{fa.db(K);
fa.gw(eR[K]cK;}}}bD aT rK(){am{bE[E]ah bQ[E]ah fo[E]=(aZ==aL);}cs(jU cz(X)fW;cx=j;k2=0;am{B(fo[E]){++k2;B(aZ>=1&&aZ<=J)jU[aZ]=m;}fV P=eR[my w fa.d6(dz cK){bE[jG;bQ[K]ep cx=m;}}}rY=(k2>0);eC=(k2>=k(8,J/20));pR ah pS ah a4(A G=1;G<=J;z jU[G]){++G;a9;}A O=G;
bF(G<=J&&!jU[G]){pR.a2(G);++G;}pS.bj(O,G-1);}am c(K,J)gP=(E==K||kv||aZ+1>et||aL+1<eQ||(fa.dZ(K)&&fa.d6(dz cK));cs(fl cz(A)*J);a6(E,dN)n9 fl[K]<fl[E]+1)fl[K]=fl[E]+1 ax lW(){dd=ij;am{W l5=0;fV P=eR[my;B(hJ[K]<gS)l5+=jD;}l9[E]=l5;dd+=l5;}}bD aT oY(X lb bx){
cu dh(J);am dh[E]=bE[E]bC c7=0;c7<16&&(c7==0||ad()<o);++c7){X a1=m;lS(dh,a1)w a1)aR;X b0=j;a6(E,dN)i1 B(eQ<aZ+1){eQ=aZ+jH di(C,J-1,0)aY dN[C];i1 B(aL>et-1){aL=et-jH}bJ dK aC;hE c(K,J){A h=J+1,d=0;s ap&O=b?eR[K]:dz;bP M=b?a8:aH;fV P=O bU;P;P&=P-1){A G=M[ga(Y,P)];
++hD;h=n(h,G);d=k(d,G)q d>=h z!b){A F=0 jE B(hD){F=k(F,G-1)+hD;hD=0 q eQ<F+1){eQ=F+jH}b6{A F=J+1;di(G,d,h)B(hD){F=n(F,G+1)-hD;hD=0 q et>F-1){et=F-jH}}}bJ bR aC aC;ey(D,J+1)cs(bR[D]cz(A)fW;bY++bR[aH aj[a8 aj;di(D,J,1)ey(N,J)bR[dr+=bR[D+1][N]+bR[D][N-1]-bR[D+1][N-1];
ey(D,J)aQ(N,D,J){A F=bR[dr e1==dG&&F<J&&(bR[1][N]-bR[1]dw>F||bR[D][J]-bR[N+1][J]>F))c(V,J)B(aH[V]<D||a8[V]>N z aH[V]>=D&&aH[V]<=N){aH[V]=N+1;b0=m q a8[V]>=D&&a8[V]<=N){a8[V]=D-jH}}X dS=j;am fZ E!=K&&aL<=eQ&&!dz fd){dh[jG;dz dt dz.gw(da[E]cK;dS=m q!dS){W fq=lc;
am c6(K,E+1,J)fq+=dz fd?ac*aD[K]:(kv?aN[K]*as:n(ac*aD[K],aN[K]*as));W c0=aF-fq;B(c0>=0){am c6(K,E+1,J)B(!dz fd&&!kv){W b=jD;B(b>c0){dh[K]ep dS=m;}bv-b>c0){dh[jG;dS=m;ab!dS&&(lb||c0<=aF/200)&&c0<aF/5+1){a4(A E=0;E<J d4 E){ap c4=da[E];c4 dt fZ E!=K&&!dz fd&&!kv){
ap im=eR[K];im.db(K);W l=0;X eW=j;ck<hF&&!eW;++C)a4(aU P=c4 .Y[C];P&&!eW;P&=P-1){A D=ga(C,P);c(V,hF)a4(aU a=im.Y[V]&~eR[D].Y[V]&~da[D].Y[V]en{A N=ga(V,a);W b=aN[D]*aD[N]-aN[N]*aD[D];B(b>0&&(l+=b)>c0){eW=m;bl ab eW){dh[K]ep dS=m;}}}}ab dS){b0=m;lS(dh,a1)w a1)aR;
am dh[E]ah am fV P=eR[my w fa.d6(dz cK)dh[jG;ab lb&&b0)jV=m w b0)bl X a1=m;lS(dh,a1);B(lb&&!a1)jV=m;rK()ax qF(){bJ g[p],d[p];bY{g[C]=b4?bc[C]:gZ[C];d[g aj=C;}ih[0]=ii[0]fh aY g[C];ih[d3=ih[C]+ac;ii[d3=ii[C]+as;}y v=bd E,A G)->W{T as*ih[G]+ac*(iG-ii[G]);};
aa W ay[p];am ay[E]=v(E,dA(d[E],aZ-1,aL-1));am{dM[E][E]=0.0f;fZ E!=K){A D=k(aZ,eQ-1)-1,N=n(aL,et-1)-1;W eW;B(b4){W a=ac+aN[K],a5=as+aD[K];A h=0,aK=J;bF(h<aK){A P=(h+aK)>>1;B(a*aD[g[P]]<=a5*aN[g[P]])aK=P;b6 h=P+1;}eW=pa(K,h)-ay[K])e4{A hU[5]={d[E],d[K],(d[E]+d[K])>>1,D,N}
;eW=1LL<<62;a6(h,hU){h=D<=N?dA(h,k(0,D),bm N)):dA(h,0,J);eW=n(eW,pa(K,h)-ay[K])an dM[bt=(float)((eW+k(0LL,jD)/2)*a7 an}cg ns{cg c5{A ek,ql;W dV;};bs<bs<c5>>i;aO ee,c7,e;explicit ns(A aV):i(aV),ee(aV),c7(aV){e.eT(aV);}aT lH es K,W F){i[E].a2({K,r(i[K]),F});
i[K].a2({E,r(i[E])-1,0});bI qc(A O,A Z){fill(dT(ee),-1);e ah ee[O]=0;e.a2(O);c(aK,r(e))aY e[aK];a4(y&l:i[E])B(l.dV>0&&ee[l.ek]<0){ee[l.ek]=ee[E]+1;e.a2(l.ek an T ee[Z]>=0;}bD W no es Z,W v z E==Z||!v)T v bC&C=c7[E];C<r(i[E]);++C){y&l=i[E][C];
B(l.dV>0&&ee[l.ek]==ee[E]+1)B(W M=no(l.ek,Z,n(v,l.dV))){l.dV-=M;i[l.ek][l.ql].dV+=M;T M;}}T 0;}bD W rS(A O,A Z){W v=0;bF(qc(O,Z)){fill(dT(c7),0);bF(W M=no(O,Z,1LL<<60))v+=M;}T v;}};bD aT lj(s aO&b8,aO&fr,A&cD bx){A G=r(b8)w G)T;B(G==1||ad()>o){y Z=b8;ei(Z bM,pu;
T;}W ju=0,oa=0;gO{fr[b8 aj=C;ju+=aN[b8 aj;oa+=aD[b8 aj;}aO mO,m5;{ns b(G+2);A g6=G,d8=G+1;W bS=0;gO aY b8[C];W D=as*ju-ac*oa;B(D>0){b.lH(g6,C,D);bS+=D;}bv D<0)b.lH(C,d8,-D);n9 fr[K]>=0)b.lH(fr[K],C,10000000000000000LL);}W iO=b.rS(g6,d8);B(bS-iO>0)gO(b.ee[C]>=0?mO:m5).a2(b8 b3;
}a6(E,b8)fr[E]=-1;B(mO cJ||m5 cJ){y Z=b8;ei(Z bM,pu;T;}lj(mO,fr,cD,o);lj(m5,fr,cD,o)ax ni(H o){A cD=0;aO fr(J,-1),fE(J);iota(dT(fE),0);lj(fE,fr,cD,o);bI qN(A rf,X cY,s ap&pT,bP qK){bJ lZ[p],eV[p];A gm fh B(!pT.dZ(C)){lZ[C]=qK[C]w lZ b3 eV[gm++]=C;}a4(A G=rf;
cY?(G<=J):(G>=1);G+=cY?1:-1){A dX=-1,ao=cY?(J+1):0;c(C,gm)aY eV[C];B(cY?(aZ<=G&&aL<ao):(aL>=G&&aZ>ao)){ao=cY?aL:aZ;dX=C;ab dX<0||(cY?(ao<G):(ao>G))t A E=eV[dX];eV[dX]=eV[--gm];mu B(!pT.dZ(K)&&!--lZ[K])eV[gm++]=K;}aS}using qP=H(*)(A,A,A,aT*);
bD X ir(A*Q,X cY,qP rU,aT*hV,A eF=48 bx=1e9){ap bH;bH fc bJ bV[p];am bV[E]=(A)(cY?bQ[E]aw:bE[E]aw);Q[0]=Q[J+1]=J;g7 b9;b9 .gR;X kS=b4||fN;c(O,J){A G=cY?(O+1):(J-O),cd=-1,qm=cY?Q bf:Q bZ;b9 ah am B(!bH fd&&!bV[E]&&(cY?aZ<=G:aL>=G)){b9 .bj(-rU(E,qm,G,hV),E);
B(cd<0||(cY?(aL<a8[cd]||(aL==a8[cd]&&iF(E,cd))):(aZ>aH[cd]||(aZ==aH[cd]&&iF(cd,E)))))cd=E q cd<0 t A b0=-1;B(eF>0&&r(b9)>1 z kS){b0=min_element(dT(b9))->fi;bH.db(b0);pe]e4{ei(dT(b9));A nh=0;a4(y[aq,E]:b9){(aT)aq;B(E==cd){b0=E;aR q(nh&3)==0&&ad()>o){eF=0;aR q nh++>=eF)aR;
bH dt mu--bV[K];B(qN(G+(cY?1:-1),cY,bH,bV)){b0=E;bl mu++bV[K];bH.gf(E)eu b0<0||(b0==cd&&!kS)){b0=cd;bH.db(b0);pe];}bN=b0;}aS bI os(A cD,A bX,s ca&dS,aO&jY bx=1e9,ca*b7 er,ca*bW er z cD<=0||bX<cD t H ef=1e30,ak be a4(H a:dS)B(a<1e16){ef=n(ef,a);
ak=k(ak,a)q ef>ak t H bA=k(1e-12,ak-ef);jd W lg=10000000000LL,qQ=100000000000000LL,ny=1LL<<60;bs<W>D(cD*bX),E(cD+1,0),K(bX+1,0),bG(bX+1);c(C,r(dS))D[C]=(dS[C]>=1e16)?qQ:(W)llround((dS[C]-ef)/bA*lg);aO M(bX+1,0),pX(bX+1,0);bs<char>bH(bX+1);ey(C,cD){B((C&31)==0&&ad()>o t M[0]=C;
A fK=0;fill(dT(bG),ny);fill(dT(bH),0);do{bH[fK]=1;A ot=M[fK],hf=0;W iw=ny,rv=E[ot];s W*kP=&D[(ot-1)*bX];ey(V,bX)B(!bH[V]){W F=kP[V-1]-rv-K[V]e1<bG[V]){bG[V]=F;pX[V]=fK q bG[V]<iw){iw=bG[V];hf=V;ab!hf t aQ(V,0,bX){B(bH[V]){E[M bw+=iw;K[V]-=iw e4 bG[V]-=iw;
}fK=hf;}bF(M[fK]);do{A hf=pX[fK];M[fK]=M[hf];fK=hf;}bF(fK);}jY.assign(cD,-1);ey(V,bX)B(M[V]>=1&&M[V]<=cD)jY[M[V]-1]=V-1;c(C,cD)B(jY[C]<0||dS[C*bX+jY aj>=1e16 t B(b7){b7->gz(cD);c(C,cD)(*b7)[C]=ef+(H)E[d3/lg*bA q bW){bW->gz(bX);c(V,bX)(*bW)[V]=(H)K[V+1]/lg*bA;
}aS bI lk(A cB,H iC a3 a3,s H*fy,H cC,H cP,A dK,H*oP,H*oQ,X oR){H rw=dK>1?k(cN cP/dK-(cC/dK)*(cC/dK))bB;H kW=hK(rw)*0.10;B(kW<=1e-12 t aa H id a3,aE a3;H c7=1.0/kW;c(E,cB){H ak=fy[E];c(K,cB){H Y=gQ;gQ=(Y>-1e29&&(Y-ak)*c7>-650.0)?exp((Y-ak)*c7)bB;}id[E]=aE[E]=1.0;
}c(e,20){c(K,cB){H O aM;c(E,cB)O+=gQ*id[E];aE[K pi c(E,cB){H O aM;c(K,cB)O+=gQ*aE[K];id[E pi}c(C,cB){B(id[C]>1e-300)oP[C]=fy[C]-kW*log(id b3;bv!oR)oP[C]aM;B(aE[C]>1e-300)oQ[C]=-kW*log(aE b3;bv!oR)oQ[C]aM;}aS}aa float f4[p]gK float(*eY)[p]=dM;cO X fI(H a){
T fH(a)<1e300 ax oX(H nG){aa H ag[p]aC,gu[p]aC,gr[p]aC,h0[p],gl aC;eY=dM;H Z=k(1e-8,0.30*j8);B(J<4||!cx||fN||eC||!at||jV||Z<=1e-8||!fI(Z)||!(a7>0.0)||!fI(a7))T;am jC;A h=aZ,d=aL;B(h<1||h>d||d>J)T;c(G,h)e2 aM;aQ(G,d+1,J+1)e2 aM;y v=bd G)->W{T as*ih bf+ac*(iG-ii bf);
};W P=v(h);aQ(G,h+1,d)P=n(P,v(G))jE e2=(H)(v(G)-P)*a7;}a6(E,dN)jC;A h=aZ,d=aL pn P=1e300 jE{H e aM;a6(D,bQ[E])e+=gu[D]bf;gl[G]=e2+nJ*e;B(gl[G pw;c(G,h)gu dn aM jE{f2+=exp((P-gl[G])/Z);gu dn=f2;}aQ(G,d+1,J+1)gu dn=f2 w pb aQ(G,0,J+1)gu dn=-Z*log(k(1e-12,gu dn*jS));
}di(C,J-1,0)jC;A E=dN[C],h=aZ,d=aL;H la=bE[E]aw n0)bE[E]aw):cU P=1e300 jE{H e aM;a6(N,bE[E])e+=gr[N]bZ;gl[G]=e2+la*e;B(gl[G pw bC G=J+1;G>d;--G)gr dn aM;di(G,d,h){f2+=exp((P-gl[G])/Z);gr dn=f2;}di(G,h-1,0)gr dn=f2 w pb aQ(G,0,J+1)gr dn=-Z*log(k(1e-12,gr dn*jS));
}am jC pn la=bE[E]aw n0)bE[E]aw):1.0;H P=1e300,O aM;kl{H oe aM,o5 aM;a6(D,bQ[E])oe+=gu[D]bf;a6(N,bE[E])o5+=gr[N]bZ;e2+=nJ*oe+la*o5;B(e2<P)P=e2 q!fI(P))T;kl{e2=exp((P-e2)/Z);O+=e2*e2 q!(O>0.0)||!fI(O))T;h0[E]=1.0/hK(O)w fI(h0[E]))T;}am jC;f4[E][E]=dM[E][E];
fZ E!=K z gP){f4[bt=dM[bt;a9;}A D=k(aZ,eQ-1),N=n(aL,et-1);s H*jA=ag[E],*jB=ag[K]+1;H pD aM,cC aM,cP aM,pE aM;A G=D;a4(;G+3<=N;G+=4){pD+=jA[G]*jB[G];cC+=jA bZ*jB bZ;cP+=jA[G+2]*jB[G+2];pE+=jA[G+3]*jB[G+3];}H O=(pD+cC)+(cP+pE);a4(;G<=N;++G)O+=jA[G]*jB[G];
H eh=O*h0[E]*h0[K]w fI(eh))T;H F=-Z*log(dA(eh,1e-12,1.0));float bG=0.5f*(dM[bt+(float)(F+(k(0LL,jD)/2)*a7))w fI(bG))T;f4[bt=bG;ab ad()<=nG)eY=f4 ax jb(H f){s float(*eF)[p]=eY;H dP=k(dd,aB?e9:dd)*a7;H cv=(dP>0.10)?n(3.5,1.00*pc aa H iC a3 a3,fy a3,pG a3,pH a3;
X pU=j;B(J>=4){H cC aM,cP aM;A dK=0;am{H ak be fZ E!=K&&!gP){H Y=ae(E,K,f)-cv*eF[bt;gQ=Y;B(Y>ak)ak=Y;mx b6 gQ be fy[E]=ak;}pU=lk(J,iC,fy,cC,cP,dK,pG,pH,j);}A rd=n(J-1,40),ox=n(J-1,24);g7 c2;c2 .gR;ca cE;cE.gR;bJ g4[p],S=0;H aP=0;A gE=0;hE am{++S;A F=0;c2 ah cE ah c(K,J){
A D=b?K:E,N=b?E:K;B(D==N||f3[dr)a9;H Y=ae(D,N,f)-cv*eF[dr;c2 .bj(-(pU?(Y-(b?pG[D]:pH[N])):Y),K)w b)cE.a2(ae(D,N,f)-cv*dM[dr)q!b&&!cE cJ){A P=r(cE)/2;iP(fX,fX+P,cE.fe;aP+=*max_element(fX+P,cE.fe-cE[P];++gE;}A*qC=b?dU[E]:dg[E];A fS=n(rd,r(c2));B(fS>0){el(c2,fS,m);
c(C,fS)pk ab ox>0&&r(c2)>fS&&cv>0.01){a4(y&oy:c2){A K=oy.fi;oy.fn=-ae(b?K:E,b?E:K,f);}A j6=n(r(c2),fS+ox);el(c2,j6,m);ck<j6&&F<le;++C)B(g4[c2[ff]!=S)pk}}(n8)=F q gE>0)hN=aP/gE;}cg hG{A Q aC,al a3;W by aC,cZ aC,iV aC,iU aC,hl aC,hk aC;W cW=0,c5=0,bz=0;X jc=j;
bD aT fJ(bP D){cc(Q,D);rI()ax rI(){by[0]=cZ[0]=iV[0]=iU[0]=hl[0]=hl[1]=hk[0]=hk[1]=0;fm(Q,cW,c5,bz);oA(1)ax oA(A x){aQ(G,k(1,x),J)n4 W iR=aN[D],iZ=aD[D];iV[G]=iV bf+iR*cZ bf;iU[G]=iU bf+iR*iZ;by[G]=by bf+iR;cZ[G]=cZ bf+iZ;B(G>1){cM Q bf;hl[G]=hl bf+bb[D][M]-bb[M][D];
hk[G]=hk bf+bn[D][M]-bn[M][D];}}jc=j cV jg(z jc)oA(1)ax rJ(kw a4(A G=k(1,x),l=bm a0);G<=l;++G)n4 by[G]=by bf+aN[D];cZ[G]=cZ bf+aD[D];}jc=m cV kO(cI,W&bV,W&cX,W&bh)s{B(!jc){bV=hl[N]-hl[D];cX=hk[N]-hk[D];bh=2*(iV[N]-iV dw)+(iU[N]-iU dw)-(cZ dw+cZ[N])*(by[N]-by dw);
T;}bV=cX=0;W bk=0,bX=0,oE=0,h0=0;dm aY bN,K=Q[D+N-G];bk+=oE*as;oE+=ac;bX+=h0*aD[K];h0+=aN[K];B(G<N){A Y=Q bZ;bV+=bb[Y][E]-bb[E][Y];cX+=bn[Y][E]-bn[E][Y];}}bh=bX-bk ar X qE(cI)s aY b2,K=ba;B(N<aZ||N>aL||D<eQ||D>et t a6(Y,bE[E])B(cm<=N t a6(Y,bQ[K])B(cm>=D t aS bI kI(dH)s{
pt>a8[bN]t mt]t B(gY<=l2){dm kj{A ia=cm;B(ia>N&&ia<=F t}}b6{aQ(G,N+1,F)a6(Y,bQ[Q[G]]){A ia=cm;B(ia>=D&&ia<=N t}}aS bI lV(cI)s{B(b4)aS dm{A dC=D+N-G;B(dC<aH[bN]||dC>a8[bN]t}dm kj B(cm<=N t aS bI qj(dH)s{A gY=dG,oL=F>N?F-gY+1:F;c(Z,gY)aY Q[N-Z];B(oL+Z<aZ||oL+Z>aL t}
B(F>N){mt]t dm kj B(cm<=F t}b6{c6(G,F,D)B(G+gY>a8[bN]t dm{kj B(cm<=N t a6(Y,bQ[Q[G]])B(cm>=F&&cm<D t}}T m cV gG(hy,kw cW+=bV;c5+=cX;bz+=bh;rJ(x,a0)ax qb(cI,hy){bi(b2,ba);gG(bO,e3 ax k9(dH,hy){nA gG(bO,D,F)ax qZ(cI,hy){fx(kn);gG(bO,e3 ax qa(dH,hy){fx(kn)e1>N)nA b6 l0(Q+F,kn);
gG(bO,n(D,F),k(N,F)an;cO aT eS(dH,A b,W&i,W&l){i+=bb[dr-bb[F][b];l+=bn[dr-bn[F][b]cV rR i6,cI,W&i,W&l,W&F){bP Q=O.Q;A E=b2,K=ba;F=(aN[K]-ac)*(ex[N-1]-ex[D])+(as-aD[K])*(du[N-1]-du[D])+aN[K]*as-ac*aD[K];i=l=0;eS(ci,K,ci,E gI(E,cj,K,cj,i,l);B(D+1==N)eS(K,E,E,K,i,l);
b6{eS(K,Q[D+1],E,Q[D+1]gI(Q[N-1],E,Q[N-1],K,i,l an cO aT l1 i6,dH,ms;i=l=0;G=(du[F]-du[N])*(ex[N]-ex dw)-(du[N]-du dw)*(ex[F]-pg],b2,ba,cj gI(ba,mr,i,l)cV rP i6,cI,ms;O.kO(D,N,i,l,G);eS(ci,ba,ci,b2 gI(b2,cj,ba,cj,i,l)cV rQ i6,dH,ms;O.kO(D,N,i,l,G);
W a=du[N]-du dw,a5=ex[N]-ex dw e1>N){G+=(du[F]-du[N])*a5-a*(ex[F]-pg],ba,ba,cj gI(b2,mr,i,l)e4{G+=a*(ex dw-ex[F-1])-(du dw-du[F-1])*a5;eS(Q[F-1],ba,Q[F-1],Q[F]gI(b2,Q[F],ci,b2 gI(ci,cj,ba,cj,i,l an cO aT q4 i6 z O.bz<=aF)iH(O.Q,O.cW,O.c5,O.bz)ar X nH i6,h8,H fD){
T O.bz+d1&&(dR+O.cW<=0||fD*i i7 l-a7*F>1e-13)&&iq(O.cW+i,O.c5+l,O.bz+F,O.cW,O.c5,O.bz);}aa H mA a3 a3;aa float nr a3 a3;bD aT qd(dp f5,H ez aM,A k7=0 bx=1e9,X gC=j){(aT)o;(aT)gC;aa H gy a3,f7 a3,fw a3,eX a3,m6 a3,lX a3,lQ a3 a3,nY a3;aQ(C,0,J)gy[C]=f7[C]=fw[C]=eX[C]=-1e18;
y fG=bd E,A K,H P){T(E==J||K==J)?0.0:(f*bb[bt-f5*bn[bt-P*eY[bt);};y a1=bd E,A K){T E==J?(K<J&&eQ<=1):(K==J?(E<J&&aL>=J):!gP);};hz mz(E,K,ez);gy[E]=k(gy[E],Y);eX[K]=k(eX[K],Y);}aQ(C,0,J){B(gy[C]<-1e17)gy[C]aM;B(eX[C]<-1e17)eX[C]aM;}hz mz(E,K,ez);f7[K]=k(f7[K],Y-gy[E]);
fw[E]=k(fw[E],Y-eX[K]);}aQ(C,0,J){m6[C]=0.5*(gy[C]+(fw[C]<-1e17?0.0:fw b3);lX[C]=0.5*((f7[C]<-1e17?0.0:f7 b3+eX b3 q J>=6&&k7>=0){H cC aM,cP aM;A dK=0;hz{H ak be mz(E,K,ez);lQ[bt=Y;B(Y>ak)ak=Y;B(E<J&&K<J){mx}b6 lQ[bt be nY[E]=ak;}lk(J+1,lQ,nY,cC,cP,dK,m6,lX,m);
}hz aQ(K,0,J){H Y=fG(E,K,0.0)-m6[E]-lX[K];mA[bt=Y;nr[K][E]=(float)Y;}}aa aO ho[p],ig gK ap fR[p],fz gK float hM[p],ik[p];W li=0;bD X qe(dp f5){A b9=0;ca cE;aO aE;cE.gR;aE.gR;c(Y,J){fR[Y]fc fz[Y]fc ho[Y]ah ig[Y]ah hM[Y]=ik[Y]=0.0f;}c(Y,J){X bA=j;hE{
cE ah pj)cE.a2(f*bb[dr-f5*bn[dr);}A aV=r(cE);B(aV<12)a9;cM aV/2,e=(4*aV)/5;iP(fX,fX+e,cE.fe;H lz=cE[e],ak=*max_element(fX+e,cE.fe;iP(fX,fX+M,fX+e);H oc=cE[M],ej=ak-lz;B(ej<=1e-6||ej<=2.1*k(1e-9,lz-oc))a9;H g3=lz+0.15*ej;
aE ah pj&&f*bb[dr-f5*bn[dr>=g3)aE.a2(E)q!aE cJ&&r(aE)<=n(16,aV/5)){ap&P=b?fz[Y]:fR[Y];a6(E,aE){P dt(b?ig[E]:ho[E]).a2(Y);}(b?ik[Y]:hM[Y])=(float)(0.95*(ak-oc));bA=m;}}b9+=bA;}T b9>=k(8,J/4)ax nZ(){W ib=0,b9=lc kx b9+=as*ib;ib+=ac;}li=b9;bJ hx[p],dc gK H d9[p],cb[p];
A cH=0 kx hx[cH]=dc[cH]=C;d9[cH]=ac;cb[cH]=as;++cH;bF(cH>=2&&d9[cH-2]*cb[cH-1]>d9[cH-1]*cb[cH-2]){dc[cH-2]=dc[cH-1];d9[cH-2]+=d9[cH-1];cb[cH-2]+=cb[cH-1];--cH;}}X np=j;c(Z,cH){H rH=cb[Z]>0.0?d9[Z]/cb[Z]bB;aQ(C,hx[Z],dc[Z])aY gZ[C];k1[E]=cb[Z]>0.0?rH*as:(H)ac;
B(fH(k1[E]-ac)>1e-6*k(cU(H)ac))np=m;}}ce=np&&(b9>dd+k(1LL,aF/30))ax l7(){oj=!oj;bY{A r4=J+1-a8[C],cD=J+1-aH[C];aH[C]=r4;a8[C]=cD;bi(da[C],eR b3;bi(bQ[C],bE b3;bi(aN[C],aD b3;}bY c6(V,C+1,J){bi(bb[ds,bb[V]b3;bi(bn[ds,bn[V]b3;bi(f3[ds,f3[V]b3;bi(dM[ds,dM[V]b3;
B(eY==f4)bi(f4[ds,f4[V]b3;}fx(bc,bc+J);bY hJ[bc aj=C;lW();fx(gZ,gZ+J)w b4&&at)nZ();}cg qU{A cB=0,S=0,cA=0;bs<aU>j3;aO j4,hc;cO A oq(aU G)s{T(A)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(cB-1));}aT o4(A O){cB=O;j3 .assign(cB,0);j4 .assign(cB,0);hc.assign(cB,0);
S=1;}aT fJ(A dV){A O=1;bF(O<dV)O<<=1;o4(O);cA=0;}aT nD(){++S;cA=0;}aT rX(){y a1=ch(j3);y eh=ch(j4),ju=ch(hc);A r8=cB,r7=S;o4(cB<<1);c(C,r8)B(ju[C]==r7){cM oq(a1 b3;bF(hc[M]==1)M=(ew&(cB-1);hc[M]=1;j3[M]=a1[C];j4[M]=eh[C];}}A rW(aU mL,A r5 z cA*2+4>=cB)rX();
cM oq(mL);bF(hc[M]==S z j3[M]==mL)T j4[M];M=(ew&(cB-1);}hc[M]=S;j3[M]=mL;j4[M]=r5;++cA;T-1;}};bD X ok(dp f5,H bK,A g5,X gs,A*lr,km bx,X*kc er,H ez aM,A k7=0,X gC=j,H*nT er,bP jk er,H rD aM z kc)*kc=j;cg qR{X N;~qR(z N)l7(an oh{gC};B(gC)l7();cu iB(J+2),lK,gA;
A mS=0;dE{bY aY bc[C];B(aZ<=G&&aL>=G)dy ep}mS=k(mS,r(dy));}X bL=(mS>64),bH=gs&&qe(f,f5);X g0=k7<0,h6=at&&!g0;A fn=-1;B(g0 z!bH||!bL t am B(!hM[E]z fn>=0||aZ>1 t fn=E;}}qd(f,f5,ez,bH?0:k7,o,gC);H ej=ad();X cr=gs&&h6&&ce,hi=bL||bH||cr;X ka=gs&&h6&&aF>=dd&&(!cr||dd>=dD(0.90));
W qx=(aF-dd)+(cr?aF/30:0);aa ap eF aC,lG aC,mg[p],lM aC,lL aC;aa X mU aC;bJ bA[p],g4[p],mX=0;aa W ll[p],lm[p],pJ[p],mD[p],kQ gK H mE gK aO ek a3;ap io{},o6{};B(hi){cs(eF cz(ap)fW;cs(lG cz(ap)fW;cs(mU cz(X)fW;cs(lM cz(ap)fW;am{io dt mU[aL]=m;A d=gS;ll[d]=ac;
lm[d]=as;pJ[d]=l9[E];aQ(G,a8[E],J)eF[G]dt kl{lG[G]dt lM[G].db(d)eu bL){gA.gz(J+2);am{mg[E]fc a6(Y,bQ[E])mg[E].db(Y);B(bQ[E]cJ)o6 dt}dE{gA[G]=dy;ei(gA[G]ev,gA[G].end(),[](cI){T a8[D]<a8[N];});}g7 c2;c2 .gR;hz{c2 ah ek[E]ah fZ E==J?eQ<=1:(E!=K&&!gP))c2 .bj(-mA[bt,K);
A Z=n(32,r(c2));el(c2,Z,m);c(C,Z)ek[E].a2(c2[ff);ab cr){cs(lL cz(ap)fW;B(bL)lK.gz(J+2)kx bA[E]=C;mD[C]=ac;kQ[C]=as;mE[C]=k1[E];kl{lL[G].db(C);B(bL)lK[G]ep}}}cg qS{aU P,aK;H ay;A g,F,M;dL D;};cg nw{H O;W K;dL h;A aV,M;};ap p9{};bs<qS>gF={{0ULL,0ULL,cN 0,1,-1,(dL)-1}
},cG;bs<ap>hW,lq,eZ,md,aE,lp,kN,mc,hU,mb;X kd=bL&&h6&&(!cr||ka);B(hi)hW.a2(p9);B(bL)eZ.a2(o6);B(bH)aE.a2(p9);B(kd)kN.a2(io);B(cr)hU.a2(io);bs<nw>bp={{cN 0,(dL)J,-1,-1}},e7;bs<bs<dL>>lv(J+2);cu lx(J+2);qU fL;fL.fJ(k(512,g5*8));
bJ ly[p],nd[p],o3 gK W iW a3,iX a3,d9[p],cb[p],lY[p],nc[p],jx a3,iY a3;aa H jy a3,nn[p],ne[p],fA[64];A re=bL?4:(g5>=2500?6:8),oF=bL?12:64;X dV=bL;g7 gD,fP,ix;gD.gR;H p5=ej;dE{B((G&7)==0){H Z=ad();B(Z>o t B((gs||jk)&&!(G&31)){H v=28*(o-Z)/((Z-p5+1e-7)*(J-G+1));
B(v<0.96)g5=n(g5,k(16,A(g5*v)));p5=Z;}}A gn=r(dy),g9=(A)iB bZ aw w gn t aU rT=(!bL&&gn==64)?~0ULL:(!bL?((1ULL<<gn)-1ULL):0ULL);aU iz=0,of=0,og=0,o2=0,lJ[64];A bq[64]w bL z jk)c(V,g9)B(jk[iB bZ bw>G)o2 fY V;a6(E,iB[G])ly[E]=-1;c(V,g9)ly[iB bZ bw=V;c(C,gn)aY dy[C];
bq[C]=ly[E];B(aL==G)iz fY C;B(aL==G+1)of fY C;B(aL<=G+2)og fY C;aU D=0;c(V,gn)B(da[E].dZ(dy[V]))D fY V;lJ[C]=D;}}b6 c(C,gn)o3[dy aj=C;B(h6){iW[0]=iX[0]fh aY bc[C];X i=aZ>G;iW[d3=iW[C]+(i?ac:0);iX[d3=iX[C]+(i?as:0)q!bL)c(C,gn){A d=hJ[dy aj;d9[C]=iW[d];cb[C]=iX[d]q cr){
jx[0]=iY[0]=0;jy[0]aM kx X i=aZ>G;jx[d3=jx[C]+(i?ac:0);iY[d3=iY[C]+(i?as:0);jy[d3=jy[C]+(i?k1[E]bB an}lv bf.gz(bp aw);lx bf.gz(bp aw);c(C,r(bp)){lv bf[C]=bp[C].h;lx bf[C]=bp[C].M;}cG ah e7 ah fL ah A qL=n(bL?12:3,J-G);c(fC,r(gF)){d5 b5=gF[fC];A f9=b5 .F w f9)a9;
ap d7,dP;B(hi)i8 d7 bU=io bU&~hW[fC]bU;aU P=b5 .P,eK=0,it=0,nX=0;X iu=j;A mH=0 w bL){eK=rT^P;aU hS=iz&eK;B(hS&(hS-1))a9;it=hS?hS:eK w hS&&G<J){aU pZ=of&eK;A eX=g8(pZ);B(eX>2)a9;B(eX==2)it&=pZ q!hS&&G+1<J){aU p6=og&eK;A na=g8(p6);B(na>3)a9;B(na==3)it&=p6 q!it)a9;
a4(aU a=P en{A C=k6(a);B(bq[C]>=0)nX fY bq[C];}}b6{i8 dP bU=lG[G]bU&d7 bU;aQ(b,0,qL)B(b==0||((b<=3||!(b&1))&&mU[G+b])){A F=0;i8 F+=g8(eF[G+b]bU&d7 bU)e1>b+1){iu=m;aR q F==b+1){i8 dP bU&=eF[G+b]bU;mH=b+1;aR;ab iu)a9;A ic=0;i8{dP bU&=eZ[fC]bU;ic+=g8(dP bU)q!ic)a9 q h6 z!cr||ka){
W kF=0,kG=0 w bL){a4(aU a=eK en{A C=k6(a),E=dy[C];lY[C]=ac*(cb[C]+kG)-as*(d9[C]+kF)-l9[E];kF+=ac;kG+=as;}}b6{fV a=kN[fC]bU&lM[G]bU en{A d=ga(Y,a);lY[d]=ll[d]*(iX[d]+kG)-lm[d]*(iW[d]+kF)-pJ[d];kF+=ll[d];kG+=lm[d]eu cr){W ib=0,m1=0;H o7 aM;fV a=hU[fC]bU&lL[G]bU en{
A d=ga(Y,a);nn[d]=0.55*(mD[d]*(iY[d]+m1)-kQ[d]*(jx[d]+ib))+0.45*(mE[d]*(iY[d]+m1)-kQ[d]*(jy[d]+o7));ib+=mD[d];m1+=kQ[d];o7+=mE[d];}}}s nw*ky=&bp[b5 .g];A l8[64];c(Z,f9){H O=hA O;A v=G==1?fn:-1;B(bH&&hA h<J)a6(Y,ho[ky[Z].h])B(aE[fC]i3!fR[Y jF z!g0)O-=hM[Y];
b6{B(v>=0)O be v=Y;}}l8[Z]=v;fA[Z]=O;}y qD=bd M,H&ao,W&dX,A&c1)->X aY dy[M];W b7=(h6&&(!cr||ka))?lY[bL?gS:M]:0;H cv=h6?bK*(cr?nn[bA[E]]:(H)b7)bB,iv aM;B(g0){a6(Y,ig[E])B(d7 .dZ(Y)){H mQ=0.30 w fR[Y].pM(d7 cK)mQ+=0.15;B(fR[Y].d6(fR[E]cK||fz[Y].d6(fz[E]cK)mQ+=0.25;
iv-=mQ*hN;B(a8[Y]<J){d7 .gf(E);X qJ=!fz[Y jF;d7 dt B(qJ t}}}bv bH z aE[fC]fd z hM[E]>0.0f&&!fR[E jF)iv+=hM[E];B(ik[E]>0.0f&&!fz[E jF)iv+=ik[E];}d7 .gf(E);a6(Y,ig[E])B(d7 i3!fz[Y jF)iv-=ik[Y];d7 dt}H eD=(G==J?mA[E][J]bB)-cv+iv;s float*gh=nr[E];ao be dX=0;c1=-1;
c(Z,f9){B(g0&&((l8[Z]>=0&&l8[Z]!=E)||(G>1&&!fR[E].dZ(hA h))))a9;B(ka&&hA K+b7>qx)a9;H K=fA[Z]+gh[hA h]+eD nB dX=hA K+b7;c1=b5 .g+Z;}}T c1>=0;};y oZ=bd M,H ao,W dX,A c1)aY dy[M];aU oK=!bL?(nX|(bq[M]>=0?(1ULL<<bq[M]):0ULL)):0ULL,oJ=b5 .aK^kh[E];A C=fL.rW(!bL?oK:oJ,r(cG));
B(C<0){C=r(cG);cG.a2({oK,oJ,ao,-1,0,fC,(dL)E});}A l=r(e7);e7 .a2({ao,dX,(dL)E,hB g,c1});hB g=l;++hB F;B(ao>hB ay)hB ay=ao;}w bL){a4(aU a=it en{cM k6(a);B((P&lJ[M])!=lJ[M])a9 pd)oZ(M,ao,dX,c1 an b6{gD ah++mX;y jN=bd E)->X{B(!dP fd||g4[E]==mX t g4[E]=mX;cM o3[E]pd){
ne[M]=ao;nc[M]=dX;nd[M]=c1;gD.bj(-ao,M);aS}dl};B(g0&&G>1){c(Z,f9)a6(E,ho[ky[Z].h])jN(E);}bv g0||(mH>0&&mH<=14)){fV a=dP n3}b6{A rC=bH?3:(f9<=2?14:9);y lI=c8 s aO&K,A h){A i=0;a6(E,K)B(jN(E)&&++i>=h)bl;c(Z,f9){A h=hA h;B(bH&&h<J)a6(E,ho[h])jN(E);
lI(ek[h],rC)q bH)fV a=dP bU&aE[fC]n3 lI(gA[G],6);B(at)lI(cr?lK[G]:dy,8);B(r(gD)<(bH?3:oF))fV a=dP n3}A fT=g0&&G==1?r(gD):n(oF,r(gD));el(gD,fT);c(C,fT){cM gD[ff;oZ(M,ne[M],nc[M],nd[M])eu cG cJ t X eh=(r(cG)>g5);B(eh)dV=m;A mM=eh?g5:r(cG);fP ah B(eh){
c(C,r(cG))fP.bj(-hB ay+(jk?rD*g8(hB P&o2)bB),C);el(fP,g5);}gF ah bp ah gF.eT(mM);y ie=c8 X v,bs<ap>&K z v){K ah K.eT(mM an;ie(hi,lq);ie(bL,md);ie(bH,lp);ie(kd,mc);ie(cr,mb);c(Z,mM){d5 O=cG[eh?fP[Z].fi:Z];A iQ=r(bp)w eh&&!bL){pl bp.a2(e7[l])e4{ix ah pl ix.bj(-e7[l].O,l);
A fT=n(r(ix),re);el(ix,fT);c(V,fT)bp.a2(e7[ix[V].fi]);}gF.a2({O.P,O.aK,O.ay,iQ,r(bp)-iQ,-1,(dL)-1});B(hi){ap D=hW[O.M];D.db(O.D);lq.a2(D);B(bL){ap d=eZ[O.M];d.gf(O.D);a6(K,bE[O.D])B(mg[K].pM(D cK)d.db(K);md.a2(d)q bH){ap N=aE[O.M],d;N.gf(O.D);i8 d bU=io bU&~D bU;
a6(Y,ho[O.D])B(d i3!N i3!fR[Y].d6(d cK)N.db(Y);a6(Y,ig[O.D])B(d i3!N i3!fz[Y].d6(d cK)N.db(Y);lp.a2(N)q kd){ap d=kN[O.M];d.gf(hJ[O.D]);mc.a2(d)q cr){ap d=hU[O.M];d.gf(bA[O.D]);mb.a2(d)eu hi)hW.bi(lq);B(bL)eZ.bi(md);B(bH)aE.bi(lp);B(kd)kN.bi(mc);B(cr)hU.bi(mb)q nT)*nT=ad()-ej;
B(bp cJ t B(kc)*kc=!dV;fP ah c(C,r(bp))fP.bj(-bp[C].O,C);ei(dT(fP));B(oh.N){l7();oh.N=j;}X eD=!gs&&!dV,jj=j;A bX=n(r(fP),eD?8:24);cL c1=-1.0L;W aW=1LL<<62;bJ cS aC;c(Z,bX){A C=fP[Z].fi,M=bp[C].M;cS[0]=cS[J+1]=J;cS[J]=bp[C].h;di(G,J-1,1){cS[G]=lv[G][M];
M=lx[G][M]q gC)fx(cS+1,cS+J+1);h7 dW(cS,fg w a1)a9;B(d1)iH(cS,ai);B((eD&&!Z)||(!eD&&(d1?(!jj||c1<0||eB(ai)>c1):(!jj&&F<aW)))z d1)c1=eB(ai);b6 aW=F;jj=m;cc(lr,cS);fk=i;jP=l;bk=F;}}T jj;bI rV(dp f5,H bK,A*lr,km bx){X eD=j;
T ok(f,f5,bK,J<=18?30000:4096,j,lr,fk,jP,bk,o,&eD,cN 0,j)&&eD;}using qO=X(*)(H,H,H,A*,W&,W&,W&,H);bD X rl(qO jf bx){A Q aC n1 dJ=j;B(jf(cN cN a7,Q,ai,o)){em(Q);bu;}H f=cn(aB?f0:50000LL*(J-1)),x aM,a0=1e9;ck<9 d4 C z!jf(f,2.0e-6,a7,Q,ai,o))aR;bu;B(d1){em(Q);
B(dR+i>0){H cQ=cn(i);B(fH(cQ-f)<=f*1e-9){hm=m;bl(f*(dR+i)<1.0?x:a0)=f;f=ph?i0:cQ);B(x>0.0&&a0<=x*(1.0+1e-6))aR;a9;}}b6{H mR=a7,fL=a7*2.0;X a1=j bC O=0;O<28 d4 O z!jf(f,2.0e-6,fL,Q,ai,o))aR;B(d1){em(Q);a1=m;bl mR=fL;fL*=2.5 q a1)a4(A O=0;O<12 d4 O){
H P=0.5*(mR+fL)w jf(f,2.0e-6,P,Q,ai,o))aR;B(d1){em(Q);fL=P e4 mR=P;}}H cQ=cn(aB?f0:i);B(fH(cQ-f)<=f*1e-5)aR;f=ph?i0:cQ);}T dJ;bI lR(s aO&b8,dp fM,aO&fQ bx,A cd=-1,A mn=-1,ca*b7 er,ca*bW er){A G=r(b8)w G){fQ ah aS}B(G==1){fQ=b8;aS}A O=G+1;H ez=1e-6;ca P(O*O,0.0);
B(cd>=0&&cd<J)gO{H Y=ae(cd,b8[C],f);P[G*O+C]n5 q mn>=0&&mn<J)gO{H Y=ae(b8[C],mn,f);P[C*O+G]n5;}gO aY b8[C];c(V,G)B(C!=V&&!f3[E][b8 bw){H Y=ae(E,b8[V],f)-fM*dM[E][b8 bw;P[C*O+V]n5;}}H ha=ez*40.0;gO{P[C*O+C]=1e18;c(V,G)B(C!=V&&f3[b8 aj[b8 bw)P[C*O+V]=ha;}P[G*O+G]=1e18;
aO b1 w os(O,O,P,b1,o,b7,bW)t aO b5(O,-1);cu dB;c(C,O)B(b5[C]<0){aO F bC a=C;b5[a]<0;a=b1[a]){b5[a]=1;F.a2(a);}dB.a2(ch(F));}a4(A D=r(dB);D>1 aG;--D){cM-1,e=-1,a=-1,a5=-1;H ao=1e30;c(C,r(dB))B(!dB[C]cJ&&(M<0||dB[C]aw<dB[M]aw))M=C;d5 aE=dB[M];A fs=r(aE);
c(g,r(dB))B(g!=M&&!dB[g]cJ){d5 gg=dB[g];A x=r(gg);c(C,fs)aY aE[C],eK=aE[(C+1)%fs];H hW=P[E*O+eK];c(V,x){A K=gg[V],pV=gg[(V+1)%x];H b=P[E*O+pV]+P[K*O+eK]-hW-P[K*O+pV];B(b<ao){ao=b;e=g;a=C;a5=V;}}ab e<0)aR;d5 gg=dB[e];A x=r(gg);aO ft;ft.eT(x+fs);aQ(Z,0,a5)ft.a2(gg[Z]);
ey(Z,fs)ft.a2(aE[(a+Z)%fs]);c6(Z,a5+1,x)ft.a2(gg[Z]);dB[e]=ch(ft);dB[M]ah}fQ ah fQ.eT(G);hE a4(d5 F:dB)B(!F cJ){cM-1;c(C,r(F))B(F[C]==G)M=C;B((M>=0)!=(b==0))a9;c6(Z,(M>=0?1:0),r(F)){A K=F[((M>=0?M:0)+Z)%F aw];B(K<G)fQ.a2(b8[K]an T r(fQ)==G ax lO(A*Q z!b4||J<=2)T;
W ai;fm(Q,ai);A dc=0;X kE=(d1);cL ay=kE?eB(ai):-1.0L;W aW=F;c6(d,1,J){A v=Q[d],O=Q[d+1],h=Q[d==1?J:d-1];i+=bb[h][v]-bb[v][O];l+=bn[h][v]-bn[v][O];F+=(mh-aN[v])*aD[v]-aN[v]*(iG-aD[v]);B(d1){cL M=eB(ai)w kE||M>ay){kE=m;ay=M;dc=d;aW=F;}}bv!kE&&F<aW){aW=F;dc=d;
ab dc>0)l0(Q+1,Q+1+dc,Q+J+1)ax o8(A*Q){hG S;S.fJ(Q);eM||cl>dD(1.035))T;H dY eo 35&&cl>aF i9 gd=-pv=0;H dc be ey(D,J)aY S.b2,x=aZ,a0=aL;a6(Y,bQ[E])x=k(x,S.cm+1);a6(Y,bE[E])a0=n(a0,S.cm-1);aQ(F,x,a0)B(F!=D){jJ D,F,dF);W i,l,G;l1(S,dF,i,l,G);B(G>=0)a9;H d=(f*i i7 l-a7*G)/(-G*a7);
B(d>dc&&S.kI(dF)){dc=d;gd=a;jQ=a5;jR=ag;c3=i;dO=l;aW=G eu gd<0)aR;S.k9(gd,jQ,jR,c3,dO,aW);dY}eM){cc(Q,S.Q);gL}bI kV(bg,s eU&aP,dp bK,X aX bx,X&cF,X&b5){cF=b5=j;A aI=r(aP);B(aI<2||aI>13||eq t A D=aP.front().fn,N=aP.back().fi,jp=S.ci,jZ=S.cj;X rc=(dG==aI);
A co[13],iy[13],eD[13],c0[13],h4[13];W hn[13],eJ[13];aa ap h2[13],hp[13];aU g9[13]={},nK[13]={};i2{A a=aP[C].fn,a5=aP[ff;co[C]=a5-a+1;iy[C]=S.Q[a];eD[C]=S.Q[a5];hn[C]=S.by[a5]-S.by[a-1];eJ[C]=S.cZ[a5]-S.cZ[a-1];A h=D,d=N-co[C]+1;h2[C]fc hp[C]fc c(Z,co[C])aY S.Q[a+Z];
h=k(h,aZ-Z);d=n(d,aL-Z);h2[C]dt hp[C].gw(da[E]cK;}c0[C]=h;h4[C]=d;}i2 c(V,C)B(h2[V].d6(hp[C]cK){g9[C]fY V;nK[V]fY C q rc)i2{c0[C]=k(c0[C],D+g8(g9 b3);h4[C]=n(h4[C],N-g8(nK b3);B(c0[C]>h4[C]t}bJ au aC,eA aC;W c3=S.cW,dO=S.c5,aW=cl;X ec=j;y br=c8 bP e){X h1=m;
c(Z,aI)B(e[Z]!=Z){h1=j;aR q h1){b5=m;T;}cc(au,S.Q);cM D;c(Z,aI)aQ(G,aP[e[Z]].fn,aP[e[Z]].fi)au[M++]=dv;h7 dW(au,fg w a1)T e1>aF)cF=m;B(qW(ai,c3,dO,aW,aX)){c3=i;dO=l;aW=F;ec=m;cc(eA,au an;y mF=bd C,A V)->H{T aX?0.0:ae(C==aI?jp:eD[C],V==aI+1?jZ:iy[V],f);};{
H fG[14][14],pW[14],j9[14];i2{pW[C]=mF(aI,C);j9[C]=mF(C,aI+1);c(V,aI)fG[ds=C==V?-1e18:mF(C,V);}A g6=1<<aI;s H e5 be aa H av[(1<<13)*13];aa iK cT[(1<<13)*13];bJ jq[1<<13];aa W jr[1<<13];fill(av,av+g6*aI,e5);jq[0]=0;jr[0]=0;c6(P,1,g6){A h=P&-P,C=k5(h);jq[P]=jq[P^h]+co[C];
jr[P]=jr[P^h]+hn[C];}i2 B(!g9[C]&&D>=c0[C]&&D<=h4 b3 av[(1<<C)*aI+C]=pW[C];c6(P,1,g6-1){cM D+jq[P],d7=(g6-1)^P;X iu=j bC a=d7 en B(M>h4[k5(a)]){iu=m;aR q iu)a9;s H*kP=&av[P*aI];A gm[14],F=0 bC a=P en{A h=k5(a);B(kP[h]>gM)gm[F++]=h q!F)a9;W r0=jr[P]bC a=d7 en aY k5(a);
B(M<c0[E]||M>h4[E]||(P&(A)g9[E])!=(A)g9[E])a9;H cv=-bK*r0*eJ[E],ao=e5;A hx=-1;c(Z,F){A h=gm[Z];H K=kP[h]+fG[h][E]nB hx=h;ab hx>=0){A C=(P|(1<<E))*aI+E;B(ao+cv>av b3{av[C]=ao+cv;cT[C]=(iK)hx;}}}}A v=g6-1,h=-1;H ao=e5;i2 B(av[v*aI+C]>gM&&av[v*aI+C]+j9[C]>ao){
ao=av[v*aI+C]+j9[C];h=C q h<0 t A e[14]bC Z=aI-1,F=v;Z>=0;--Z){e[Z]=h;cM cT[F*aI+h];F^=1<<h;h=M;}br(e)q!ec t hh(S.Q+D,eA+D,gV(A)*(dG));S.gG(c3-S.cW,dO-S.c5,aW-cl,e3;gL aS bI rn(bg,s eU&aP,H f,X aX bx){X cF=j,b5=j;B(aX)T kV(S,aP,cN a7,m,o h9;H bK=cl>=dD(0.96)?nj():a7;
B(kV(S,aP,f,bK,j,o ps kV(S,aP,f,k(a7,bK*0.35),j,o h9)aS B(b5||!cF t a4(H P:{2.5,8.0,25.0,90.0}z eq)aR;B(kV(S,aP,f,bK*P,j,o h9)aS B(b5||!cF)bl dl}bD eU pL(cI,aO bT){ei(dT(bT));bT.erase(unique(dT(bT)),bT.fe;eU lh;A F=D;a6(a,bT)B(a>=F&&a<N){lh.bj(F,a);F=a+1;
}lh.bj(F,N);T lh;}bD eU me(s bg,cI,A aI,H f,X aX gT,A mW){A p0=dG;aI=n(aI,p0);g7 f8;f8 .eT(p0-1);c6(G,D,N)aY dv,K=S.Q bZ;H O=aX?0.0:(ae(E,K,f));B(mW!=0&&ac*aD[K]>aN[K]*as)O-=(jD)*a7*20.0;B(mW==2)O+=af.jX()*k(1e-4,hN*0.6);f8 .bj(O,G);}aO bT;B(mW==3&&r(f8)>aI-1){
A lw=n(r(f8),3*(aI-1));el(f8,lw);c(C,lw)bi(f8[C],f8[cy C,lw-1)])e4 el(f8,aI-1);c(C,aI-1)bT.a2(f8[ff);T pL(D,N,ch(bT));}aO jh(s bg,H f,A ry);bD X qB(bg,cI,s char*f1,dp bK,X&cF,X&b5){cF=b5=j;A co=dG;B(co<3 t bJ c4[p],dQ[p],bq[p],cQ gK W jv a3,jw a3;cM 0,e=0;
dm(f1[G]?c4[M++]:dQ[e++])=dv w M||!e||(ew*(e+1)>32768 t jv[0]=jw[0]=0;c(C,M){jv[d3=jv[C]+aN[c4 aj;bq[C]=0;}c(V,e){jw[V+1]=jw[V]+aN[dQ bw;cQ[V]=0 q cx)c(C,M)c(V,e){B(da[c4 aj.dZ(dQ[V]))bq[C]=V+1;bv da[dQ bw.dZ(c4 b3)cQ[V]=k(cQ[V],C+1);}A h3=e+1,rs=(ew*h3*2;
s H e5 be aa H av[65536];aa iK cT[65536];fill(av,av+rs,e5);A jp=S.ci,jZ=S.cj w bq[0]&&aH[c4[0]]<=D&&D<=a8[c4[0]])av[h3*2]=ae(jp,c4[0],f)w cQ[0]&&aH[dQ[0]]<=D&&D<=a8[dQ[0]])av[3]=ae(jp,dQ[0],f);aQ(C,0,M)aQ(V,0,e){B((!C&&!V)||(C==M&&V==e))a9;A ay=(C*h3+V)*2;
H iL=C?av[ay]:e5,iM=V?av[ay+1]:e5;X iQ=iL>gM,cf=iM>gM w iQ&&!cf)a9;A bS=D+C+V,rt=C?c4[C-1]:J,ru=V?dQ[V-1]:J;W bh=jv[C]+jw[V];y oD=bd Y,A cG){H ao=iQ?iL+ae(rt,Y,f):e5;iK gB=0;B(cf){H K=iM+ae(ru,Y,f)nB gB=1;}}H oM=ao-bK*(aD[Y]*bh);B(oM>av[cG]){av[cG]=oM;cT[cG]=gB;
}};B(C<M&&V>=bq[C]&&aH[c4 aj<=bS&&bS<=a8[c4 aj)oD(c4[C],((C+1)*h3+V)*2);B(V<e&&C>=cQ[V]&&aH[dQ bw<=bS&&bS<=a8[dQ bw)oD(dQ[V],(C*h3+V+1)*2+1);}A ha=(M*h3+e)*2;H hY=av[ha]>gM?av[ha]+ae(c4[M-1],jZ,f):e5;H iz=av[ha+1]>gM?av[ha+1]+ae(dQ[e-1],jZ,f):e5;
B(hY<gM&&iz<gM t A O=iz>hY,gF=M,ng=e;bJ au aC;cc(au,S.Q);X h1=m;di(G,N,D){iK bS=cT[(gF*h3+ng)*2+O];A K=O?dQ[--ng]:c4[--gF];B(K!=dv)h1=j;au[G]=K;O=(A)bS q h1){b5=m;dl}h7 dW(au,fg w a1 t B(F>aF){cF=m;dl}eM&&!iq(ai,S.cW,S.c5,cl)t hh(S.Q+D,au+D,gV(A)*co);S.gG(i-S.cW,l-S.c5,F-cl,e3;
gL aS bI qw(bg,cI,s char*f1,dp o){H bK=cl>=dD(0.99)?nj():a7;X cF=j,b5=j;B(kk,bK ps kk,k(a7,bK*0.35)h9)aS B(b5||!cF t H x=bK,a0=bK*2.5 bC O=0;O<5 d4 O z kk,a0 h9)aS B(!cF)aR;x=a0;a0*=3.0 q!cF)a4(A O=0;O<4 d4 O){H iN=i0;B(kk,iN h9)aS(cF?x:a0)=iN;}
dl bI rj(bg,H&f bx gT,X ct z J<6||eq t ki;aa char f1 aC;y m8=c8 cI z!qw(S,D,N,f1,f,o)t bu;dY aS};y mk=c8 cI,A a,A a5){D=k(1,D);N=bm N);A h=dG,M=a5-a+1,e=h-M;B(h<4||M<1||e<1||(ew*(e+1)>32000 t nC h);aQ(G,a,a5)f1[G]=1;T m8(e3;};A aI=(b4||hv>=80)?n(75,k(16,J/4)):n(48,k(12,hv/2));
eo(ct?10:6)aG;++Z){y hR=jh(S,f,16);X a1=j;ck<n(r(hR),Z?4:(ct?8:5))&&!a1 d4 C){A P=hR[C],D=k(1,P-aI+1),N=bm P+aI),E=Q[P],K=Q[P+1];c(V,n(3,df[E]))eL[dg[E]bw;B(M>P&&M-P<=125)N=k(N,bm M+6));}c(V,n(3,de[K]))eL[dU[K]bw;B(M<=P&&P-M<=125)D=n(D,k(1,M-6));}
bF((P-D+2)*(N-P+1)>32000 z P-D>N-P)++D;b6--N q mk(D,N,D,P)){a1=m;bl ks 2,df[E])&&!a1 d4 V)eL[dg[E]bw;B(M<P&&P-M<=85){A e=31000/(P-ew-2,a=k(1,M-12);a1=mk(a,bm P+n(aI,k(8,e-(M-a)))),M,P-1 an ks 2,de[K])&&!a1 d4 V)eL[dU[K]bw;B(M>P+1&&M-P-1<=85){A e=31000/(M-P)-2,a5=bm M+12);
a1=mk(k(1,P-n(aI,k(8,e-(a5-ew))+1),a5,P+1,M-1)eu!a1)aR q cx&&!eC)eo(ct?4:2)aG;++Z)aY Q[eN)],F=E;aO b0={E};bF(r(b0)<36&&!bQ[F]cJ){F=bQ[F][fb r(bQ[F]))];b0 .a2(F);}F=E;bF(r(b0)<36&&!bE[F]cJ){F=bE[F][fb r(bE[F]))];b0 .a2(F);}cM r(b0);B(M<3)a9;A x=J,a0=1;a6(a,b0){
x=n(x,al[a]);a0=k(a0,al[a]);}A P=bm M+30000/(ew),D=k(1,x-k(0,P-(a0-x+1))/2),N=bm D+P-1);D=k(1,N-P+1);nC(dG));a6(a,b0)B(al[a]>=D&&al[a]<=N)f1[al[a]]=1;m8(e3 q ad()<o){cM n(24,k(6,J/20)),P=bm M+28000/(ew),D=P>=J?1:eN-P+1),N=bm D+P-1);g7 K;K.eT(dG);
dm K.bj(ae(Q bf,bN,f)+ae(bN,Q bZ,f)+af.jX()*k(1e-4,hN*0.5),G);A G=n(M,r(K)/2);B(G>=2){el(K,G);nC(dG));gO f1[K[ff]=1;m8(e3;}}T dJ;bI nS(bg,cI,dp r1 bx){A P=dG;B(P<8||P>180||eq t B(!b4){dm B(aH[dv]>D||a8[dv]<N t ap b;b fc dm aY dv;B(b fd t b.gw(fa cK;}}
aO b8(S.Q+D,S.Q+N+1),bA w lR(b8,f,r1,bA,o,S.ci,S.cj)t bJ au aC;cc(au,S.Q);c(C,P)au[D+C]=bA[C];h7 B(!dW(au,fg t eM&&!iq(ai,S.cW,S.c5,cl)t S.fJ(au);gL aS}bD aO jh(s bg,H f,A rh z J<2)T{};g7 K;K.eT(J-1);c6(G,1,J)B(!(fo[dv]&&fo[S.Q bZ]))K.bj(ae(dv,S.Q bZ,f),G);
B(K cJ)c6(G,1,J)K.bj(ae(dv,S.Q bZ,f),G);A fT=n(rh,r(K));el(K,fT,m);aO d;d.eT(fT);c(C,fT)d.a2(K[ff);T d;bI rr(bg,H&f,X gh,dH){kt(F>=D&&F<=N)t bP Q=S.Q;y l6=c8){gL dY aS};W bO;jJ N,F,dF)e1>N?(F<=a8[ba]):(F>=aH[b2])){l1(S,dF,bO)ko S.kI(dF)){S.k9(dF,bO);T l6();
ab gh&&N>D&&(F>N?(F<=a8[b2]):(F>=aH[ba]))){rQ(S,D,N,F,bO)ko S.qj(D,N,F)){S.qa(D,N,F,bO);T l6();ab gh&&F>N+1&&N>D){W i,l,G;S.kO(jK S.kO(N+1,F,i,l,G);bV+=i;cX+=l;bh+=G;eS(ci,ba,ci,b2,bV,cX);eS(b2,Q[F],ba,cj,bV,cX);eS(cj,mr,bV,cX)ko S.lV(e3&&S.lV(N+1,F)){fx(S.Q+D,S.Q+N+1);
fx(S.Q+N+1,S.Q+F+1);S.gG(bO,D,F);S.jg();T l6(an dl bI qp(bg bx,A az=18 z J<4 t ki,gh=(il>0.35);B(gh)S.jg();H dY y kB=jh(S,f,16);y iD=c8 dH){T rr(S,f,gh,D,N,F);};y br=bd x,A a0,X h5)aY Q[x],K=Q[a0];c(V,n(az,de[E])){A e=al[dU[E]bw;B(jI e>a0?e:e+1))aS}c(V,n(az,df[K])){
A e=al[dg[K]bw;B(jI e<x?e:e-1))aS}B(h5){a6(F,kB)B(jI F>a0?F:F+1))aS B(jI 1)||jI J))aS}dl};kq{A a=b2;c(C,n(az,df[a]))po aK=br(D+1,M-1,m);bv M<D&&C<n(az,8)){a6(F,kB)B(!aK&&F>=M&&F<D)aK=iD(M,F,D)w aK&&M>1)ks az,df[Q[M-1]])&&!aK;++V){
A e=al[dg[Q[M-1]]bw-1 pp q!aK&&D<J)ks az,de[Q[D+1]])&&!aK;++V){A e=al[dU[Q[D+1]]bw pp;ab aK){bu;bl}}eo n(r(kB),18)aG i9 D=kB[Z];B(D<1||D>=J)a9;A a=b2;c(C,n(8,df[a]))po{a4(A F=M;F<=J pm bC F=1;F<=D pm;}bv M<D)a4(A e=M;e<D&&!aK;++e)aK=iD(M,e,D);B(aK){bu;bl}
}a4(A N=2;N<=J d4 N){A K=ba;c(C,n(az,de[K]))eL[dU[K]aj;B(M<N-1&&br(M+1,N-1,j)){bu;bl}}T dJ cV rO(s bg,dH,A e[3],A b1[3],W&bV,W&cX,W&bh){e0=D;d0=N;dx=F;b1[0]=S.Q[F];b1[1]=S.b2;b1[2]=S.ba;B(pf])q d0>dx){bi(d0,dx);bi(b1[1],b1[2])q pf]);}y ji=bd C){
T C==e0?b1[0]:(C==d0?b1[1]:(C==dx?b1[2]:S.Q b3);};A b5[6]={e0-1,e0,d0-1,d0,dx-1,dx};A eK=(A)(unique(b5,b5+6)-b5);bV=cX=0;c(Z,eK){A G=b5[Z];bV+=bb[ji(G)][ji(G+1)]-bb[dv][S.Q bZ];cX+=bn[ji(G)][ji(G+1)]-bn[dv][S.Q bZ];}
W cf=S.by[d0-1]-S.by[e0],cp=S.cZ[d0-1]-S.cZ[e0],fO=S.by[dx-1]-S.by[d0],bR=S.cZ[dx-1]-S.cZ[d0];y nb=bd rx,A mo,A mp){T aN[rx]*(cp+bR+aD[mo]+aD[mp])+aN[mo]*(bR+aD[mp])+aD[mo]*cf+aD[mp]*(cf+fO);};
bh=nb(b1[0],b1[1],b1[2])-nb(S.Q[e0],S.Q[d0],S.Q[dx])ar X qh(s bg,s A e[3],s A b1[3]z!cx)aS y dC=bd Y){T Y==b1[0]?e0:(Y==b1[1]?d0:(Y==b1[2]?dx:S.cm));};c(Z,3){a6(Y,bE[b1[Z]])B(dC(Y)<=e[Z]t a6(Y,bQ[b1[Z]])B(dC(Y)>=e[Z]t}aS bI qq(bg bx,A az=14 z J<3 t ki;H dY a4(A D=1;
D<=J d4 D){A iJ=b2;B(fo[iJ])a9;c(jS,n(az,de[iJ])){A N=al[dU[iJ][jS]]+1;B(N<1||N>J||N==D||N<aH[iJ]||N>a8[iJ])a9;A h5=ba;B(fo[h5])a9;c(rb,n(az,de[h5])){A F=al[dU[h5][rb]]+1;kt F==D||F==N||F<aH[h5]||F>a8[h5])a9;A ml=Q[F];B(D<aH[ml]||D>a8[ml]||fo[ml])a9;A e[3],b1[3];
W bO;rO(S,D,N,F,e,b1,bO)ko qh(S,e,b1)){S.Q[e0]=b1[0];S.Q[d0]=b1[1];S.Q[dx]=b1[2];S.gG(bO,e0,dx);gL dY bu;goto r3;}}}r3:;}T dJ;bI m9(bg,X aX bx,X eb=j){ki;H dY y hQ=c8){eM){gL dY}};y kD=c8 hy)->X{B(aX)T bh<0;B(cl+bh>aF t T cl>aF||nH(S,bO,f);}bC bS=0;bS<4 d4 bS){
X ec=j;A qz=(aX||eb)?n(J-1,20):n(J-1,6)bC D=1;D<=J d4 D)aY b2 w aX&&jm()){A gd=-pv=0;H ay be y iI=bd F){kt F==D||F<aZ||F>aL)T;jJ D mv w kD(bO))T;H O=f*bV i7 cX-a7*bh;B(O>ay&&S.kI(dF)){ay=O;gd=a;jQ=a5;jR=ag;c3=bV;dO=cX;aW=bh;}};c(C,de[E])eL[dU[E]aj;iI(M<D?M+1:M);
}c(C,df[E])eL[dg[E]aj;iI(M>D?M-1:M)q gd>0){S.k9(gd,jQ,jR,c3,dO,aW);hQ();ec=bu;a9;}}a4(A co=(aX||eb?1:2);co<=qz&&D+co-1<=J;++co){A N=D+co-1,K=ba;X bG=j;y kX=bd F)->X{kt(F>=D&&F<=N)||(F>N?F>et:F<aZ)t jJ N mv w kD(bO)||!S.kI(dF)t S.k9(dF,bO);hQ();aS};B(aX||eb){
A bA=(J>250&&co>5)?2:1,j7=bm et),j5=k(1,aZ);c6(G,D,N)j7=n(j7,a8[bN]+N-G);aQ(G,N+1,j7)B(G-co<aH[bN]){j7=G-1;bl a4(A F=N+1;F<=j7&&!bG;F+=bA)bG=kX(F);aQ(G,D+1,N)j5=k(j5,aH[bN]-(G-D));di(G,D-1,j5)B(G+co>a8[bN]){j5=G+1;bl a4(A F=D-1;F>=j5&&!bG;F-=bA)bG=kX(F)e4{
ck<n(de[E],24)&&!bG;++C)eL[dU[E]aj;bG=kX(M>N?M:ew;}ck<n(df[K],24)&&!bG;++C)eL[dg[K]aj;bG=kX(M<D?M:M-1);ab bG){ec=bu;bl}}kq aY b2,j6=bm aL);aQ(N,D+1,j6)B(aH[ba]<=D){W bO;rR(S,jK B(kD(bO)&&S.qE(e3){S.qb(jK hQ();ec=bu;E=b2;j6=bm aL)eu!aX&&jm()&&(!eC||eb||kJ<=0)aG){
X aK=qp(S,o,eC?10:(eb?20:14));B(aK){ec=bu;hQ();}kJ=aK?0:2;}bv kJ>0)--kJ;B((il>0.45||aX||eb||kL<=0)aG){S.jg();X aK=j;y mj=c8 cI z N<=D+1||N>a8[b2]||D<aH[ba]t W bO;rP(S,jK B(kD(bO)&&S.lV(e3){S.qZ(jK S.jg();hQ();aK=ec=bu;aS}dl}w aX&&il>0.45){kq aY b2;c(C,n(24,df[E]))eL[dg[E]aj;
B(M>D+1&&mj(D+1,M))aR;B(M<D-1&&mj(M+1,D))bl ab!aK||eb||aX)kq aQ(N,D+2,J){B(N>a8[b2])aR;mj(e3;}kL=aK?0:5;}bv kL>0)--kL w aX&&jm()&&(eC||mK||eb||kK<=0)aG){X aK=qq(S,o,(eC||mK)?16:10);B(aK){ec=bu;hQ();}kK=aK?0:5;}bv kK>0)--kK w ec)bl T dJ;bI ri(bg,H&f mw;B(b4){
aa s A qr[]={2,3,4,6,8};eo(ct?22:10)aG i9 bA=cy bm 22),bm ct?160:95)),D;B(at&&Z<6&&J>=30){A az=qr[fb 5)],qy=cy 1,az-1)*J/az;D=dA(qy-bA/2+cy-8,8),1,J-bA+1)e4 D=eN-bA+1);H fM=(at&&(Z&1))?(Z%4==1?0.35:1.5)bB;B(nS(S,D,D+bA-1,f,fM,o)){bu;dY}}}b6{eU kU bC O=1;O<=J;
){ap b{};A l=O;bF(l<=J&&!b.dZ(S.Q[l])&&!fo[S.Q[l]]){b.gw(eR[S.Q[l]]cK;++l q l-1>=O+1)kU.bj(O,l-1);O=(l==O)?O+1:l;}eo n(r(kU),ct?16:6)aG;++Z){y[D,N]=kU[fb r(kU))];B(dG<8)a9;B(dG>100){D=cy D,N-80);N=D+80;}H fM=at?(Z%3==0?0.0:(Z%3==1?0.35:1.2))bB;B(nS(S,D,N,f,fM,o)){
bu;dY}}}T dJ;bI rk(bg,X aX,H&f mw;y br=c8 s eU&aP z ad()<o&&rn(S,aP,f,aX,o)){bu;dY}};B(J>=3 aG){A aI=bm ct?12:10),kT=k(2,aI/2);eU aP bC D=1;D<=J-aI+1 aG;D+=kT){aP ah c6(G,D,D+aI)aP.bj(G,G);br(aP)q J>aI){aP ah aQ(G,J-aI+1,J)aP.bj(G,G);br(aP);ab J>12 aG){
br(me(S,1,J,ct?13:12,f,aX,af,0));br(me(S,1,J,12,f,aX,af,1));y hR=jh(S,f,24);eo n(r(hR),ct?10:4)aG;++Z){aO bT={hR[Z]};A rm=b4?J:n(120,k(20,hv/2))bC V=0;V<r(bT)&&r(bT)<12;++V){hE aY S.Q[bT[V]+b],count=n8;c(C,n(count,10)){cM b?S.al[dU[E]aj:S.al[dg[E]aj-1;
B(M&&M<J&&abs(M-hR[Z])<=rm&&find(dT(bT),M)==bT.fe{bT.a2(M);bl}ab r(bT)<4)a9;ei(dT(bT));br(pL(bT.front()+1,bT.back(),bT));}eo(ct?16:8)aG i9 bA=cy bm 18),J),D=eN-bA+1);br(me(S,D,D+bA-1,ct?cy 11,13):11,f,aX,af,Z%4)an T dJ;bI pC(bg,X aX mw;
H dY B(!aX&&jm()&&J>=6 aG z rj(S,f,n(o,ad()+(o-ad())*0.55),af,ct))bu;B((b4||hv>=60)aG&&ri(S,f,n(o,ad()+(o-ad())*0.45),af,ct))bu q rk(S,aX,f,o,af,ct))bu;T dJ ax pK(bg bx gT){bJ cw aC,cv[p];cc(cw,S.Q);y nR=bd&fp,A&eI,W&F){fp=eI=0;W i,l;dE{A D=cw[G];cv[D]=G;
fp+=k(0,aH[D]-G)+k(0,G-a8[D]);}am n9 cv[E]>=cv[K])++eI;fm(cw,ai);};A fp,eI;W F;nR(fp,eI,F);y iy=bd C,A M,W a){T(a>aF?(a-aF)*a7*100.0 bB)+C*5.0+M*20.0;};H bp=iy(fp,eI,F),br=ad()bC C=0;!aB;++C z(C&255)==0&&eq)aR;H d8=2.0*pow(2.5e-4,n(cU(ad()-br)/k(1e-4,o-br)));
A D=eN),N=eN);B((fp||eI)&&fb 4)){eo 8&&D>=aH[cw[D]]&&D<=a8[cw[D]]i9 G=eN);B(G<aH[cw[G]]||G>a8[cw[G]])D=G;}N=dA(cy aH[cw[D]],a8[cw[D]]),1,J)q D==N)a9;bi(cw[D],cw[N]);A cG,dC;W bX;nR(cG,dC,bX);H e7=iy(cG,dC,bX);B(e7<=bp||af.qn()*d8<bp-e7){fp=cG;eI=dC;F=bX;
bp=e7 w fp&&!eI&&d1&&em(cw)){S.fJ(cw);T;}}b6 bi(cw[D],cw[N]an cg iE{A Y,K;};aa dL bo a3[p+3];aa iE is[2]a3[8];bJ l3[2]a3;aa float p4[4096];cg nv{cg lf{H g,M;};A Q aC,al a3,aq a3;lf eH aC;W bz=0,fA=0;H fD=0,jl=0,fv=cU b9=0,g3=0;A eG[8],c0=0,cA=0,c9=0,hw=0,aW=0,jW=0,m0=0,ed=-1;
X kC=j,g2=j,aX=j,he a3;A e[2048],hg[3000];gW&af;explicit nv(gW&d):af(d){cs(he cz(he));cs(eG cz(eG));c(C,4096)p4[C]=(float)log((C+0.5)/4096)ar H mP(){T p4[af.hP()>>52]ar H aK(H F)s{F*=a7;T(F+k(cN F-1.0)*fv)*b9 ar H mm()s{T(H)fA-i5)ax kg(H D,X eb){aa H iC a3 a3,fy a3,b7 a3,bW a3;
fD=D;y fG=bd E,A K){T aX?0.0:ae(E,K,fD);};B(eb){H dP=k(dd,aB?e9:dd)*a7,cC=0,cP=0,P=1e-9;A dK=0;H cv=(dP>0.10)?n(3.5,pc am{H ak be fZ!gP){H Y=fG(E,K)-cv*eY[bt;gQ=Y;ak=k(ak,Y);mx b6 gQ be fy[E]=ak;}b7[J]=bW[J]=0;B(aX||!lk(J,iC,fy,cC,cP,dK,b7,bW,j))bY b7[C]=bW[C]fh{
b7[J]+=b7[C]/J;bW[J]+=bW[C]/J;}am fZ!gP)P=k(P,fH(fG(E,K)-b7[E]-bW[K]));b9=16000.0/P;}hz aQ(K,0,J)bo[bt=(dL)k(-32000.0,((E==J||K==J?0.0:(gP?-1.0:fG(E,K)))-b7[E]-bW[K])*b9);hE am{A G=0;iE*F=is[b][E]bC P=n(6,n8);G<P;++G){A K=(b?dU:dg)dn;F[G]={b?bo[K][E]:bo[bt,K}
;}F[G++]={b?bo[J][E]:bo[E][J],J};l3[b][E]=G;}oC();}aT oC(){fA=0;aQ(G,0,J)fA+=aq[bN]=bo[bN][Q bZ]ax p3(bP D){W i,l;cc(Q,D);fm(Q,i,l,bz);eH[0]={0,0};al[J]=0;oi(1,J);oC()cV oi(kw H a=eH[x-1].g,a5=eH[x-1].M;kr n4 a+=(H)aN[D];a5+=(H)aD[D];eH[G]={a,a5};}}cO aT ob(A E z E<J&&!he[E]){
he[E]=m;e[m0++&2047]=E;}}cO X d6(s aO*Z,dH,A b)s{dm a6(Y,Z[Q[G]])B(cm>=F&&cm<=b)aS dl}X kH(dH)s{pt>a8[bN]t mt]t T gY<=l2?!d6(bE,D,N,N+1,F):!d6(bQ,N+1,F,e3;}X qi(A D,A h,A F)s{
B(b4)aS c(G,h)B(F+G>a8[Q[D+G]]||D+G<aH[Q[F+G]]t T!d6(bE,D,D+h-1,D+h,F+h-1)&&!d6(bQ,F,F+h-1,D,F-1)ar H bh(A C,A V,A G)s{s lf&D=eH[C],&N=eH[V],&F=eH[G];T(F.g-N.g)*(N.M-D.M)-(N.g-D.g)*(F.M-N.M)ax hu(dH,X bS){A a=ci,a5=b2,ag=ba,Y=cj,M=Q[F],d=Q[F+1];bz+=(W)bh(D-1,N,F);
fA-=aq[a]+aq[M]+aq[ag];aq[a]=bo[a][Y];aq[M]=bo[M][a5];aq[ag]=bo[ag][d];fA+=aq[a]+aq[M]+aq[ag];nA oi(D,F);B(bS)a4(A K:{dF,Y,M,d})ob(K);B(ed>=0&&ed<2997){hg[ed++]=D;hg[ed++]=D+F-N-1;hg[ed++]=F;}}aT pQ(){A aV=ed;ed=-1;bF(aV>0){aV-=3;hu(hg[aV],hg[aV+1],hg[aV+2],j an aT on(X bS){
hu(c9,g2?c9+hw-1:hw,g2?aW+hw-1:aW,bS);B(g2)hu(c9,aW-1-hw,aW-1,bS)ar X pO(H v z!kC&&cA&&fb cA+1)t B(kC)g3=v;++cA;T m cV nQ(A i,A C,A V,A G,X a1){H v=i+jl-i5+bh(C,V,G));B((v>g3)&a1)B(kH(C+1,V,G)&&pO(v)){c9=C+1;hw=V;aW=G;g2=j;}}cO aT mB es b){
A cp=al[E]-b,D=Q[cp],ag=Q[cp+1],cf=aq[D]+c0,cC[8],mZ=0;s iE*F=is[b][E]px{cC[mZ]=G;mZ+=F[G].Y-eG[G]>cf;}c(a,mZ){A G=cC[a],a5=F[G].K,bR=b?al[a5]:(a5==J?J:al[a5]-1),Z=Q[bR+b];B(bR==cp||Z==J)a9;A lB=F[G].Y-eG[G]-aq[D]-aq[Q[bR]],fO=c0-lB,cP[8],ma=0,x=n(cp,bR),a0=k(cp,bR);
X fQ=(cp<bR)!=(b==1);s iE*l=is[b][Z]bC P=0,aV=l3[b][Z];P<aV;++P){cP[ma]=P;ma+=l[P].Y-eG[P]>fO;}c(d,ma){A P=cP[d],Y=l[P].K,dk=b?cm:(Y==J?J:cm-1),K=Q[dk],C=n(x,dk),V=k(a0,dk);X a1=fQ?(dk<x)|(dk>a0):(dk>x)&(dk<a0);
nQ(lB+l[P].Y-eG[P]-aq[K]+(b?bo[D][Q[dk+1]]:bo[K][ag]),C,cp+bR+dk-C-V,V,a1);}s dL*j9=bo[b?D:Z];A ge=b?Z:ag;y jt=bd dk,A C,A V,A h){A K=Q[dk];nQ(lB+j9[Q[dk+1]]+bo[K][ge]-aq[K],C,V,h,m);};B(fQ){a4(A h=a0+1,v=bm a0+3);h<=v;++h)jt(h,x,a0,h)bC h=x-1,v=k(0,x-3);
h>=v;--h)jt(h,h,x,a0)e4{A v=n(a0-1,x+3);aQ(h,x+1,v)jt(h,x,h,a0)bC h=a0-1,P=k(v+1,a0-3);h>=P;--h)jt(h,x,h,a0 an}aT mC es b){A a=b?al[E]-1:al[E]+1;B(a<1||a>J)T;s iE*l=is[b][E];A cf=aq[b?Q[a]:E]+c0 px B(l[G].Y-eG[G]>cf&&l[G].K!=J){A a5=al[l[G].K];c6(h,1,4){
A D=n(a,a5)-b*(h-1),F=k(a,a5)-b*(h-1),v=D+h-1,C=F+h-1 e1-D<=h||D<1||C>J)aR;A Y=bo[ci][Q[F]]+bo[Q aj[Q[v+1]]+bo[Q[F-1]][b2]+bo[Q[v]][Q[d3]-aq[ci]-aq[Q[v]]-aq[Q[F-1]]-aq[Q aj-eG[G];s lf&c4=eH dw,&c5=eH[v],&k4=eH[F-1],&im=eH[C];
H iR=c5 .g-c4 .g,iZ=c5 .M-c4 .M,oN=k4 .g-c5 .g,jT=k4 .M-c5 .M,bk=im.g-k4 .g,oT=im.M-k4 .M;H K=Y+jl-i5+bk*(jT+iZ)+oN*iZ-iR*(jT+oT)-oN*oT);B(K>g3&&qi(D,h,F)&&pO(K)){c9=D;hw=h;aW=F;g2=m;}}}}cO A m3 es b)s{T is[b][E][0].Y-aq[b?Q[al[E]-1]:E];}X qo(H Z){
A h=cy 2,bm 32)),M=eN-h+1),N=cy M,M+h-2),F=M+h-1,a=Q[M-1],ag=ba,a5=Q[F];H i=bo[a][cj]+bo[a5][Q[M]]+bo[ag][Q[F+1]]-aq[a]-aq[ag]-aq[a5]+i5)-i5+bh(M-1,N,F));B(i<=Z||!kH(M,N,F)t hu(M,N,F,j);aS}aT fs(){kC=m;c0=0;bF(jW!=m0)aY e[jW++&2047];he[E]=j;c(i,50){g3=1e-3;
c9=0;jl=i5);mB(E,0);mB(E,1);B(eC){mC(E,0);mC(E,1)q!c9)aR;on(m an kC=j;}};bD H ro(bg gT){bP Q=S.Q,*al=S.al;ca fu;H gB=k(hN*0.55,j8*0.7),hY=hZ(S.cW,S.c5,cl);eo 350&&fu aw<180 i9 D=eN),E=b2,F;B(de[E]&&(Z&1)){F=al[dU[E][af.oV(de[E])]]e1<D)++F;}bv df[E]){
F=al[dg[E][af.oV(df[E])]]e1>D)--F e4 F=cy aZ,aL)e1==D||F<aZ||F>aL)a9;jJ D mv;H hX=hZ(S.cW+bV,S.c5+cX,cl+bh)-hY;B(hX<-1e-9&&hX>-0.2)fu.a2(-hX)q fu aw>=16){A e=r(fu)/2;iP(fu ev,fu ev+e,fu.fe;gB=fu[e]*0.55;}T dA(gB,8e-5,0.04)ax pB(bg,H fS,H mf gT){
H br=ad(),l4=k(1e-3,fS-br),gB=ro(S,af),d8=0,fq be aa nv g(af);A lC=0,hL=0;W fk=S.cW,ai;k3 h2;X hq=j;g.aX=!aB&&cl>aF;g.fv=g.aX?0.0:(cl>aF?8.0:1.0+hr);H lD=gB*0.3,lE=gB*0.1;B(g.aX){lD=0.02/J;lE=1e-9;}cc(g.Q,S.Q);g.kg(cn(S.cW),m);g.p3(S.Q);y nI=c8 z hq){hq=j;
fm(h2 bM,ai);iH(h2 bM,ai an;y ln=c8 z g.bz<=aF){H v=(H)g.fA-a7*g.b9*g.bz;B(v>fq){fq=v;cc(h2 bM,g.Q);hq=m;}}};y nf=c8){nI();fm(g.Q,ai);H D=cn(i);B(llabs(i-fk)>k(5000LL,(dR+fk)/8)){fk=i;jb(D);g.kg(D,m);fq be}bv fH(D/g.fD-1)>0.02){g.kg(D,j);fq be}};a4(hO c7=0;
;++c7 z(c7&127 pq fS||(g.aX&&aB))aR;H cT=(e6-br)/l4;d8=lD*pow(lE/lD,cT)*g.b9;c(G,8)g.eG[G]=(A)(d8*log(1.0+G));B(hL>=64&&!g.aX){H gj=(H)lC/hL;lC=hL=0;B(cT>0.88?(gj>0.0||g.bz>aF):gj>0.3)g.fv=n(1e6,g.fv*(cT>0.88?1.6:1.25));
bv gj<0.08&&g.bz>=dD(0.97))g.fv=k(0.25,g.fv*0.85)q(c7&1023)==0&&!g.aX)nf();}++hL;lC+=g.bz>aF;g.g3=d8*g.mP();g.cA=g.c9=0;g.jl=g.aK((H)g.bz);g.c0=(A)(g.g3-0.25*d8);A E=fb J),b=c7&1;c(e,3){A K=fb J);B(g.m3(K,b)>g.m3(E,b))E=K q eC&&fb 5))g.mC(E,b);b6 g.mB(E,b);
X bG=g.c9>0;B(bG)g.on(j);bG|=g.qo(d8*g.mP());B(bG)ln()q!aB||mf<=fS){S.fJ(g.Q);T;}g.p3(fF bM);fm(g.Q,ai);g.kg(cn(i),j);cs(g.eG cz(g.eG));g.fv=k(g.fv,4.0);dE g.ob(g.bN);g.fs();fq be ln();br=ad();l4=k(1e-3,mf-br);H kM=g.mm();a4(hO c7=0;;++c7 z(c7&31 pq mf)aR;
B((c7&1023)==0){nf();kM=g.mm();}d8=lE*pow(0.3,(e6-br)/l4)*g.b9;}A a=cy 1,4),a5=cy 1,4),ag=cy 1,4),aV=a+a5+ag;B(aV>J)a9;A D=eN-aV+1),o1=eN-aV+1);y je=bd G){T(g.bN==J?0:g.m3(g.bN,0));};y oW=bd G){T je(G-1)+je(G+a-1)+je(G+a+a5-1)+je(G+aV-1);};B(oW(o1)>oW(D))D=o1;
A N=D+aV-1 w g.kH(D,D+a-1,N))a9;g.ed=0;g.hu(D,D+a-1,N,m)w g.kH(D,D+a5-1,D+a5+ag-1)){g.pQ();bF(g.jW!=g.m0)g.he[g.e[g.jW++&2047]]=j;a9;}g.hu(D,D+a5-1,D+a5+ag-1,m);g.fs();H gv=g.mm();B(g.ed>=2997||gv>=kM||gv-kM>d8*g.mP()){kM=gv;g.ed=-1;ln()e4 g.pQ(an bD aT qk(bg bx gT){
eM)T;m9(S,m,hH(o,0.14),m);eM)T;pC(S,m,hH(o,0.14),af,m);eM)T;pB(S,o,o,af);eM)gL bv!aB aG)m9(S,m,o,m)ax jO(bP Q){aa char cF[1<<16];char*M=cF;dE{B(G>1)*M++ =' ';A K=bN+1,mi=0;char Z[8];bF(K){Z[mi++]=(char)('0'+K%10);K/=10;}bF(mi)*M++ =Z[--mi];}*M++ ='\n';
fwrite(cF,1,(size_t)(M-cF),stdout);}cg gX{k3 Q n1 a1=j,fB=j;cL bT=-1;A cq=0;};cg nu{H eV,qH;};cg nt{H eV;bP r2;};H nP es,A,aT*M){A P=*(bP)M;T P==0?-(H)aL*1e6-gS:P==1?(H)aZ*1e6+gS:P==2?-(H)gS:P==3?(H)gS:P==4?-(H)gk[E]:(H)gk[E];}H rL es cT,A G,aT*M){d5 F=*(s nu*)M;
T(cT<J?ae(cT,E,F.eV)bB)-F.qH*0.002*gk[E]/J+(aL-G<5?1e-4/k(1,aL-G+1)bB);}H qM es cT,A,aT*M){d5 F=*(s nt*)M;T((cT<J&&F.r2[cT]==E)?10.0 bB)+(cT<J?ae(cT,E,F.eV)bB)-0.0004*(at?(H)gk[E]:0.5*(aZ+aL))/J;}H rM es,A,aT*M){T-gk[E]+((gW*)M)->jX()*100.0 ax kz(fU,bP D,A cq){
gX O;cc(O.Q bM,D);O.cq=cq;dW(O.Q bM,ku,O.a1)w O.a1)T;O.fB=O.d1;B(O.fB){O.bT=eB(ku);iH(O.Q bM,ku);}aJ.a2(ch(O))ar X qG(s gX&D,s gX&N){T D.fB!=N.fB?D.fB>N.fB:(D.fB?D.bT>N.bT:D.F<N.F)ax lo(fU){c6(C,1,r(aJ)){gX G=ch(aJ b3;A V=C;bF(V>0&&qG(G,aJ[V-1])){aJ[V]=ch(aJ[V-1]);
--V;}aJ[V]=ch(G an bD aT oB(fU,bP aA,dp o,A cq,A f9,X rZ){h7 dW(aA,fg;B(a1){gJ,cq);T;}bJ au aC,bS[p],dC[p];B(cx){H bK=at?(rZ?a7*3.0:a7)bB;hE{cc(au,aA);dE bS[au[G]]=G;A O=b?-1:1;bY aY dN[b?J-1-C:C],P=b?J+1:0,M=bS[E];a6(Y,(b?bE[E]:bQ[E]))P=b?n(P,bS[Y]):k(P,bS[Y]);
B(b?(M>P):(M<P)){A N=P,d=b?k(1,aZ):bm aL);H ay be W hn=0,eJ=0 bC e=M+O;b?(e>=d):(e<=d);e+=O){A Y=au[e];hn+=aN[Y];eJ+=aD[Y];B(b?(e<=P):(e>=P)){A a=b?au[e-1]:Y,a5=b?Y:au[e+1];W bh=b?(ac*eJ-as*hn):(as*hn-ac*eJ);H b9=ae(a,E,f)+ae(E,a5,f)-ae(a,a5,f)-bK*bh;B(b9>ay){
ay=b9;N=e;}}}a4(A G=M;G!=N;G+=O){au[G]=au[G+O];bS[au[G]]=G;}au[N]=E;bS[E]=N;}}dW(au,fg;B(a1 z F>aF&&at)o8(au);kz(aJ,au,cq)eu f9>0){fill(dC,dC+J,-1);c6(G,1,J)B(!f3[aA[G]][aA bZ])dC[aA[G]]=aA bZ;nt hV{f,dC};
B(ir(au,m,qM,&hV,f9,o))kz(aJ,au,cq an bD W m7(fU,s aO&fE,H f,A cq bx,ca*rA er,ca*rB er z eq)T-1;aO k0 w lR(fE,f,cN k0,o,-1,-1,rA,rB))T-1;W i=0;ck+1<J;++C)i+=bb[k0 aj[k0[d3];bJ aA aC;n2 bY aA[d3=k0[C];B(b4){lO(aA);gJ,cq);B(il>0.7){fx(aA+1,aA+J+1);lO(aA);
gJ,cq+100 an b6 oB(aJ,aA,f,o,cq,40,j);T i ax q6(fU,s cu&hb,dp o,A cq,H fM z eq)T;bJ aA aC;n2 cM 1;a4(d5 i:hb){aO O;A l=M>1?aA[M-1]:-1;B(r(i)<=1||!lR(i,f,fM,O,o,l,-1))O=i;a6(E,O)aA[M++]=E q M==J+1)oB(aJ,aA,f,o,cq,(!fN||!cx)?32:0,m)ax oU(fU,dp o,s ca&b7,s ca&bW){
X oo=(r(b7)>=J&&r(bW)>=J);aa X gj[p];A gv fh{gj[C]=((aD[C]*mh+aN[C]*iG)*a7<0.02);gv+=gj[C];}ca nU=b7,nV=bW;y ja=c8 cu go,H bK,A cq,H fM,X rq=j z!oo||go aw<2||eq)T;bJ hT[p];W d9[32],cb[32],by[32],eJ[32];H gt[32],hd[32],cf[32],fO[32]bC cR=0;cR<4 d4 cR){A bq=r(go);
B(bq<2||bq>32)aR;c(F,bq){d9[F]=cb[F]=0;a6(E,go[F]){hT[E]=F;d9[F]+=ac;cb[F]+=as;}}by[0]=eJ[bq-1]=0;c6(F,1,bq)by[F]=by[F-1]+d9[F-1];di(F,bq-2,0)eJ[F]=eJ[F+1]+cb[F+1];X kS=(cR==0&&gv>0&&gv<J/2);cu oI(bq);A bG=0;am{c(F,bq)gt[F]=hd[F]=cf[F]=fO[F]be fZ K!=E&&(!kS||!gj[K])){
A F=hT[K];H ke=ae(K,E,f)+nU[K],kf=ae(E,K,f)+nV[K];B(ke>gt[F]){hd[F]=gt[F];gt[F]=ke;}bv ke>hd[F])hd[F]=ke;B(kf>cf[F]){fO[F]=cf[F];cf[F]=kf;}bv kf>fO[F])fO[F]=kf;}A aW=hT[E];H ay be c(F,bq)B(gt[F]>-1e29){W r6=d9[F]-(hT[E]==F?ac:0),Q=cb[F]-(hT[E]==F?as:0);
H qX=(rq&&hd[F]>-1e29)?(0.5*(gt[F]+hd[F]+cf[F]+fO[F])):(gt[F]+cf[F]);H b9=qX-bK*a7*(as*(by[F]+(r6>>1))+ac*(eJ[F]+(Q>>1)));B(b9>ay){ay=b9;aW=F;}}bG+=(aW!=hT[E]);oI[aW]ep}go ah a4(y&i:oI)B(!i cJ)go.a2(ch(i))w bG)aR q go aw>=2)hC go,f,o,cq,fM);};cu aP;ck<J;){
A V=C+1;bF(V<J&&aN[bc aj*aD[bc bw==aN[bc bw*aD[bc aj)++V;aP.bj(bc+C,bc+V);C=V q aP aw>=2&&aP aw<=32){hC aP,f,o,31,0.0);B(aP aw<=16 z oo aG){A O=J+1;ca P(O*O,0.0),nk,nl;aO d;bY{P[C*O+C]=1e18;c(V,J)B(C!=V)P[V*O+C]=-ae(C,V,f);}P[J*O+J]=1e18;B(os(O,O,P,d,o,&nk,&nl))bY{
nU[C]=0.5*(b7[C]+nl b3;nV[C]=0.5*(bW[C]+nk b3;}}ja(aP,cU 30,cN j);ja(aP,cU 130,cN m an a4(A az:{2,3,4,6,8,12,16})B(az*3<=J aG){cu c3;c(C,az)c3 .bj(bc+C*J/az,bc+(C+1)*J/az);hC c3,f,o,32+az,0.25);B(az<=3 aG)hC c3,f,o,160+az,1.8);B((az==2&&ij<dD(0.75))||(az>=3&&az<=8)){
ja(c3,cU 140+az,0.35,j);B(az<=6)ja(c3,2.2,150+az,0.6,j)q az==8)a4(A v=0;v<3 d4 v){H dV=(v==0?0.005:(v==1?0.02:0.06))*aF;cu gE;ck<J;){aO i;W ol=0,om=0,ic=0;bF(C<J)aY bc[C];W gA=ac*om-as*ol w i cJ&&ic+gA>dV)aR;ic+=gA;ol+=ac;om+=as;i ep++C;}
gE.a2(ch(i))q gE aw>=2&&gE aw<=40)hC gE,f,o,170+v,0.4 an}bD aT rE(fU,H&f bx){aO fE(J);iota(dT(fE),0);ca b7,bW,kY,kZ;W gq=m7(aJ,fE,f,20,o,&b7,&bW);B(gq>=0&&f*(dR+gq)<0.94 aG){H x=f,a0=n(f*25.0,cn(gq));cL c1=aB?gp:-1.0L;ck<(b4?7:4)&&a0>x*(b4?1.015:1.05)aG;++C){
H P=i0;W i=m7(aJ,fE,P,29,o,&kY,&kZ);B(i<0)aR;(P*(dR+i)<1.0?x:a0)=P;B(aB&&gp>c1){c1=gp;b7=kY;bW=kZ;}}f=i0;B(b4 aG&&m7(aJ,fE,f,29,o,&kY,&kZ)>=0){b7=ch(kY);bW=ch(kZ);ab b4&&at&&J>=20)oU(aJ,f,o,b7,bW)w b4 aG){y iI=c8 s cu&hb,A pN z hb aw<2||eq)T;cM 1,ak=0;a4(d5 i:hb){
A O=r(i),a0=M+O-1;ak=k(ak,O);a6(E,i)B(aZ>a0||aL<M)T;M=a0+1 q M!=J+1||ak<4)T;hC hb,f,o,pN,at?0.25 bB);B(at&&ak>=24 aG){cu aP;X bA=j;a4(d5 i:hb){A O=r(i);X mI=(O>=24);B(mI&&cx){ap b{};a6(E,i)b.gw(fa cK;a6(E,i)B(b fd){mI=j;aR;ab!mI){aP.a2(i);a9;}bA=m;y D=i;ei(D bM,D bM+O,iF);
aP.bj(D ev,D ev+O/2);aP.bj(D ev+O/2,D.fe q bA)hC aP,f,o,pN+2,0.35 an;A op=0 w fN){bJ ge aC,eZ aC;cs(ge cz(A)fW;cs(eZ cz(A)fW;bY{++ge[aH aj;++eZ[a8 aj;}dE{ge[G]+=ge bf;eZ[G]+=eZ bf;}cu j2;A eI=0;dE B(ge[G]==G&&eZ[G]==G){aO N;bY B(aH[C]>eI&&a8[C]<=G)N.a2(C);
j2 .a2(ch(N));eI=G q j2 aw>=2&&j2 aw<=40){op=r(j2);iI(j2,50);ab cx aG){A P=*max_element(fl,fl+J);B(P>=1&&P<=30&&P+1!=op){cu p1(P+1);bY p1[fl aj.a2(C);iI(p1,56);ab at&&J>=20&&in<=J&&fN&&!ce aG)oU(aJ,f,hH(o,0.22),b7,bW an X jz(bP gx,bP hj,H f);bD aT rF(fU,H f,X cR gT){
bJ aA aC,eA aC;H o=d2*0.56,eE<=64?n(0.95,fj*0.25):n(1.32,fj*0.34));X nq=(!b4&&(cR||(at&&eE<=64)))||(b4&&cR&&at);B(aB&&!eC&&eE>64)nq=j;B(nq aG){H c9=aB?cn(f0):f,mN=0.02 n1 kb=j;A qg=k(512,96000000/k(1,J*36));y hI=c8 H fD,H bK,A qf,X gs,A rp,H qv,A qY,X gC,A*oO er z eq t X E=j;
H nL aM w ok(fD,2.0e-6,bK,n(qf,qg),gs,aA,ai,o,&E,qv,qY,gC,&nL)t mN=k(0.008,nL)e1>aF&&at){o8(aA);X a1;dW(aA,fg;}gJ,rp);kb=E;B(oO)cc(oO,aA);aS};B(eE<=64){A gc=dA(450000/k(1,J*k(8,eE)),220,900);H mT=(cR&&at)?0.5 bB,mY=at?a7 bB;A ip=cR?2:0;y k8=c8 H D){T cR?D bB;
};X eg=hI(k8(c9),mY,gc,m,70,mT,cR?1:0,j,eA);H gi=mN kp;A f6=gc w kb aG){f6=dA((A)(gc*((o-ad())*0.45/gi)),gc+120,eE<=40?18000:4000);eg=hI(k8(c9),mY,f6,m,71,mT,ip,j,eA)||eg kp q eg&&kb&&d1 aG){H kA=cn(i);X ra=(aF==dd);ck<(cR?3:1)aG;
++C z!hI(k8(kA),a7,k(3000,f6),ra,73+C,cN 0,j)||!kb||F>aF)aR w cR){hm=m;bl H cQ=cn(i);B(fH(cQ-kA)<=kA*1e-7){hm=m;bl kA=cQ;ab!hm aG){A lT=dA((A)(gc*((o-ad())*0.85/gi)),220,n(f6,2400));B(hI(k8(c9),mY,lT,m,72,mT,ip,m)&&eg)jz(eA,aA,c9);B(at&&cR aG){gU a7*3.0,n(1100,gc*2),m,76,cU 2,j);
B(aB&&e9>=dD(0.96)aG)gU a7*10.0,n(900,gc*2),m,77,cU 2,j an}b6{H rN=o;o=hH(o,0.52);X p2=!b4&&hI(f,cN 1400,m,78,cN-1,j);o=rN;A gb=b4?180:(ce?320:(eE<=120?640:380));H jT=li>dD(0.95)?5.0:(li>dD(0.85)?2.0:1.0);H js=at?(ce?a7*jT:a7)bB,qu=at?(ce?(eY==f4?0.50 bB):0.75)bB;
cL cS=aB?gp:-1.0L;X eg=gU js,gb,m,70,qu,ce?0:1,j,eA);H gi=mN;W oz=F;X rg=eg&&cS>0.0L&&(b4?(F>aF||eB(ai)<cS*0.992L):((!ce||p2)&&d1&&eB(ai)<cS*0.975L))kp w rg aG){H d=o-ad();A nO=(A)(gb*(d*0.45/gi)),iO=(A)(gb*(d*0.80/gi)),f6=gb,ip=ce?0:2;
H oH=ce?((!eg||oz>aF)?js*1.8:k(a7,js*(oz<dD(0.995)?0.65:0.80))):js;H oG=at?(ce?(eY==f4?0.75 bB):1.0)bB;B(nO>=gb+60||(ce&&iO>=220)){f6=dA(nO,n(iO,ce?220:gb+60),n(iO,ce?1400:2200));eg=gU oH,f6,m,71,oG,ip,j,eA)||eg kp;}H fw=o-ad();B(fw>=gi*0.40){
A lT=dA((A)(gb*(fw*0.85/gi)),180,n(f6,ce?1100:1600));B(gU oH,lT,m,72,oG,ip,m)&&eg)jz(eA,aA,c9)q at&&!ce&&aB&&e9>=dD(0.96)aG)gU a7*3.5,n(1000,f6),m,76,cU 2,j);B(eC&&aB&&at&&!p2){o=d2*0.64,1.05);X a1=gU 2*a7,800,m,79,cU 2,m,eA);
B(gU 2*a7,720,m,79,cU 2,j)&&a1)jz(eA,aA,c9 an ab aJ cJ){gX O;O.Q[0]=O.Q[J+1]=J;bY O.Q[d3=dN[C];dW(O.Q bM,ku,O.a1);aJ.a2(ch(O));}lo(aJ)w aB){oY(m,d2*0.52,0.15));lW();B(cx)ni(d2*0.56,0.12));H iT=d2*0.62,0.22)bC e=0;e<3&&ad()<iT;++e){A P=e==0?4:(e==1?2:5);
B(ir(aA,e<2,nP,&P,128,iT))gJ,80+e);}lo(aJ)bC d=0;!aB i4*0.90;++d){A ou=n(d,r(aJ)-1);hG S;S.fJ(aJ[ou].Q bM)w aJ[ou].a1)pK(S,d2*0.94,0.6),af);b6{qk(S,d2*0.90,0.45),af);eM&&em(S.Q))aR;B(d>=2&&!aB)pK(S,d2*0.94,0.6),af)q d>=6&&!aB i4*0.88&&ir(aA,m,rM,&af,32,d2*0.90,0.08))){
gJ,85+d);lo(aJ)eu aB&&at&&e9>=dD(0.988)){H ay aM,hY=hZ(f0,lN,0);a4(d5 aE:aJ)B(!aE.fB&&aE.a1&&aE.F>e9){H nm=(aE.F-e9)*a7,hX=hZ(aE.i,aE.l,0)-hY;B(nm>1e-4&&hX>0.0)ay=k(ay,hX/nm);}hr=dA(ay-cU cN 40.0);B(e9>=dD(0.995))hr=k(hr,3.0);}bI jz(bP gx,bP hj,H f){
bJ gH aC,mG[p][2],ej[p][2],aA aC;aa W c3[p][2],dO[p][2],aW[p][2];aa int8_t oS[p][2],b0[p];A P=0,b=0;gH[0]=0;aU p7=0,p8=0,hp=0,pF=0;dE{p7^=kh[gx[G]];p8^=kh[hj[G]];hp+=mq[gx[G]];pF+=mq[hj[G]];B(p7==p8&&hp==pF)gH[++P]=G q P<2 t W pY=hs;c(C,P){A x=gH[C]+1,a0=gH[d3;
kr B(gx[G]!=hj[G]){++b;bl c(F,2){bP e=F?hj:gx;W a=pY,aE=0,i=0,l=0;kr aY e[G];aE+=as*a+ht[E]*ac;a+=ac;B(G<a0){i+=bb[E][e bZ];l+=bn[E][e bZ];}}c3[dq=i;dO[dq=l;aW[dq=aE;mG[dq=e[x];ej[dq=e[a0];}kr pY+=aN[gx[G]]q b<2 t n2 X dJ=j;cL c1=aB?gp:-1.0L;y m2=c8 H bK,W&bk,X&dj)->X{
y aq=bd C,A F){T f*c3[dq i7 dO[dq-bK*aW[dq;};H av[2]={aq(0,0),aq(0,1)};c6(C,1,P){H b8[2];c(F,2){H iL=av[0]+ae(ej[C-1][0],mG[dq,f),iM=av[1]+ae(ej[C-1][1],mG[dq,f);oS[dq=iM>iL;b8[F]=k(iL,iM)+aq(C,F);}av[0]=b8[0];av[1]=b8[1];}A F=av[1]>av[0],g4=0;di(C,P-1,0){
b0[C]=(int8_t)F;g4|=1<<F;B(C)F=oS[dq q g4!=3){bk=0;dj=j;dl}c(C,P)hh(aA+gH[C]+1,(b0[C]?hj:gx)+gH[C]+1,gV(A)*(gH[d3-gH b3);W i,l;X a1;dW(aA,i,l,bk,a1);dj=a1&&bk<=aF;B(dj){iH(aA,i,l,bk);cL M=eB(i,l,bk);B(M>c1){c1=M;bu;}}T a1;};W bk=0;X dj=j;B(m2(a7,bk,dj)&&!dj&&bk>aF){
H x=a7,a0=a7*2.5 bC O=0;O<10&&!dj;++O){m2(a0,bk,dj)w dj){x=a0;a0*=3.0;ab dj)c(O,6){H iN=i0;m2(iN,bk,dj);(dj?a0:x)=iN;}}T dJ ax rG(fU,H f,X cR gT z jV)eY=dM;bv cR&&aB&&eY==dM i4*0.65)oX(d2*0.68,0.065));B(cR)jb(aB?cn(f0):f);bs<k3>g1;B(aB)g1 .a2(fF);a4(d5 aE:aJ z!aE.fB&&aB)a9;
X a1=m;a4(d5 O:g1){A b=0;dE b+=(O[G]!=aE.bN);B(b<k(4,J/10)){a1=j;aR;ab a1){g1 .a2(aE.Q);B(g1 aw>=4)aR;ab g1 cJ)g1 .a2(aJ[0].Q);H o=d2*0.54,0.24);ck<r(g1)aG;++C){H O=hH(o,C?0.045:0.12);hG S;S.fJ(g1[C]bM);eM){m9(S,j,ad()+(O-ad())*0.55,j);pC(S,j,O,af,j);ab aB&&cR)jb(cn(f0));
B(aB i4-0.02){hG S;S.fJ(fF bM);H Z=ad(),l=fj-0.005;pB(S,Z+(l-Z)*0.7,l,af);}bJ aA aC;B(b4&&aB){cc(aA,fF bM);lO(aA);em(aA)q aB){h7 B(!dW(fF bM,fg){aB=j;a4(d5 aE:aJ)B(em(aE.Q bM))bl}}}A main(){using namespace qt;nx=ld::now();aa qT jM;J=(A)eO;B(J<=0)T 0;hs=eO;
aF=eO;hF=(J+63)>>6;a7=1.0/aF;bY{nz[C]=jM.mV();aN[C]=eO;aD[C]=eO;ht[C]=eO;dR+=nz[C];lc+=aD[C]*hs+ht[C]*aN[C];mh+=aN[C];iG+=aD[C];}lF=dR+100000LL*(J-1);bY c(V,J)bb[ds=jM.mV();bY c(V,J)bn[ds=(dL)jM.mV();in=(A)eO;lu.gz(in);c(C,in)aY(A)eO-1,K=(A)eO-1;lu[C]={E,K}
;bE[jG;bQ[K]ep}bY{ls[C]=aH[C]=(A)eO;lt[C]=a8[C]=(A)eO q J==1){A M[3]={1,0,1};jO(M);T 0 q J==2){A cp[4]={2,0,1,2},bR[4]={2,1,0,2};em(cp);em(bR);jO(aB?fF bM:cp);T 0;}gW af(0x2291A20261217ULL^(aU)(J*1000003+in)^(aU)aF);bY{kh[C]=af.hP();mq[C]=af.hP();}iota(bc,bc+J,0);
ei(bc,bc+J,iF);W m4=0;{W hV=hs,o9=hs;ij fh aY bc[C],K=bc[J-1-C];gS=C;ij+=as*hV+ht[E]*ac;hV+=ac;m4+=aD[K]*o9+ht[K]*aN[K];o9+=aN[K];}}at=((m4-ij)*a7>0.002)||(m4>aF);oY(j,n(fj*0.08,0.25));lW();W g2 fh g2+=a8[C]-aH[C]+1;hv=(A)(g2/J);mK=(hv<=k(12,J/5));eE=0;dE{
A F fh B(aH[C]<=G&&a8[C]>=G)++F;eE=k(eE,F);}fN=m;ck<J&&fN;++C)B(ls[C]>1||lt[C]<J)fN=j;b4=!cx&&fN;H ow=1.0/k(cU(H)(dR+50000LL*(J-1)));{H cC=0,cP=0,hq=0,ef=1e30,ak be A cA=0,kT=J>200?2:1;ck<J;C+=kT)a4(A V=C+1;V<J;V+=kT){H D=ae(C,V,ow),N=ae(V,C,ow);cC+=D+N;cP+=D*D+N*N;
hq+=fH(D-N);ef=n({ef,D,N});ak=k({ak,D,N});cA+=2 q cA){H P=cC/cA,kR=hK(k(cN cP/cA-P*P));j8=kR>1e-12?kR:(ak-ef);il=kR>1e-12?dA(1.0-(hq/(cA/2))/(1.5*kR),cN 1.0)bB;}}X ea=(j8>1e-12)w ea){ck<J&&!ea;++C)c(V,J)B(C!=V&&(bb[ds||bn[ds)){ea=m;aR;ab J<=18||eE<=14){rl(rV,n(fj*0.50,1.5));
B(aB&&hm n7 ab cx)ni(d2*0.20,0.35));b6 bY gk[C]=hJ[C];bs<gX>aJ;A aA aC;H o=d2*0.22,0.30);hh(gZ,cx?dN bM:bc,gV(A)*J);W aW=1LL<<62;c(C,6)B((C<4||cx)&&(C<2||ad()<o)&&ir(aA,!(C&1),nP,&C,C<2?0:64,o)){gJ,C+1)w aJ cJ&&aJ.back().F<aW){aW=aJ.back().F;hh(gZ,aA+1,gV(A)*J);
ab!b4&&at)nZ();B(ea)qF();W ft fh{jo P=0;c(V,J)B(!f3[ds)P=k(P,bb[ds);ft+=P;}H f=cn(ft);B(ea){jb(f);H qI[]={cN 0.25,cU 4.0,16.0};ck<(at?5:2)i4*0.22;++C){nu F{f,qI[C]};B(ir(aA,m,rL,&F,32,fj*0.25))gJ,10+C);ab!ea&&aB&&e9<=dd n7}o=d2*0.30,0.50);B(ea aG)rE(aJ,f,o);
B(ea i4*0.40)oX(d2*0.45,0.065));rF(aJ,f,ea,af);B(aB&&hm n7}rG(aJ,f,ea,af);jO(aB?fF bM:aJ[0].Q bM);T 0;}
