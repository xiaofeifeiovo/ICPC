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
#define TIME_LIMIT_SEC (PRB_MODE == 7 ? 2.0 : 3.9)
#endif
#if defined(__GNUC__) && !defined(__clang__)
#define bH __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bH __attribute__((noinline))
#else
#define bH
#endif
#ifndef PRB_MODE
#define PRB_MODE 5
#endif
#define B if
#define A int
#define H double
#define S return
#define V bool
#define h false
#define m true
#define i min
#define a8 for
#define n const
#define e max
#define r auto
#define be else
#define bI void
#define a1 push_back
#define ah static
#define y continue
#define aL break
#define dj inline
#define pb data
#define n8 clear
#define iS long
#define bd vector
#define bK while
#define pd size
#define bY swap
#define dm second
#define bW emplace_back
#define fy sizeof
#define nA begin
#define pc empty
#define es reserve
#define pf move
#define cm first
#define dO memset
#define d8 clamp
#define dB struct
#define eN fabs
#define e5 sort
#define f7 int16_t
#define iU sqrt
#define gQ __builtin_popcountll
#define gH reverse
#define hE resize
#define i5 memcpy
#define iC size_t
#define ip nth_element
#define id uint8_t
#define k9 __builtin_ctz
#define kA __builtin_ctzll
#define kO constexpr
#define g(i,n) for(int i=0;i<(n);++i)
#define aU(i,a,b) for(int i=(a);i<=(b);++i)
#define aG(i,v) for(int i:v)
#define eM(i,n) for(int i=1;i<=(n);++i)
#define bo(i,a,b) for(int i=(a);i<(b);++i)
#define d6(v) v.begin(),v.end()
#define fe(i,a,b) for(int i=(a);i>=(b);--i)
#define bU &&af()<l
#define aj bA,cL,bG
#define da &&af()
#define cH A F,A N
#define aX }bH bI
#define bO g(C,J)
#define ar k,j,D
#define eh Y,a2,bf
#define aZ am[E]
#define ce a8(A C=0;C
#define s )S h;
#define e7 S h;
#define db c=d4(P.eo);
#define as aY[E]
#define at P.di
#define bE g(E,J)
#define b8 .pb()
#define fF ;Y;Y&=Y-1)
#define dc aE.n7(1,J
#define aI a6[E]
#define bF aE.n7(
#define ba W[G]
#define cf std::pf
#define aS [q+2]
#define ae .n8();
#define aP aA[E]
#define eg a8(A d=0;d<
#define fn g(a,hZ)a8(aO
#define bD }bH V
#define kn n A*W=P.W,*bJ=P.bJ;V dJ=h
#define aQ {A E=
#define aW W[F]
#define bT }be B(
#define b7 ;}dj
#define cv eM(G,J)
#define e6 B(at<=a3
#define cw W[F-1]
#define hL P.eo,P.dK,at)
#define ai [q+1]
#define gV T k,T j,T D
#define b4 aE.n9
#define fE aU(G,F,N)
#define bN .a[a]
#define ko D,eh);T aj;jT(P,eh,aj)
#define bu [&](A
#define dC W[N+1]
#define fo bd<gi>&aD
#define aR }}B(
#define gW B(PRB_MODE
#define hM T bA,T cL,T bG
#define bC .pd()
#define ed {A M=bJ
#define aN S m;
#define p ;}B(
#define b3 W[N]
#define ee F,N,aj)
#define ef jS.pg()
#define mr E]bN;Q;Q&=Q-1){A O=gk(a,Q)
#define km a8(A F=1;F<J bU;++F)
#define ms (fD&&b4(100)<72&&(ci[E]||bs
#define ay ah A
#define ft bS.nA()
#define fJ .nA()
#define bQ fx&P
#define fK *(J+2))
#define mz aU(E,0,J)aU(O,0,J)
#define kt aZ*aY[O]-am[O]*as
#define eD W[G+1]
#define n0 {B(D<1||D>J||(D>=F&&D<=N)
#define ak [C]]
#define df .dl(E);
#define cy bJ[a]
#define bb iS H
#define fL =nullptr
#define iJ aG(O,dr[E])
#define cz D<=a3
#define gX l5(aD,a7
#define hN A eh;pl(F
#define gY ,k,j);ep
#define hO T ar;V a0;
#define n1 T&k,T&j,T&G){n A*W=K.W
#define cJ ,hZ)
#define c7 .pc()
#define dF N-F+1
#define ek d4(fS)
#define ku a7[0]=a7[J+1]=J
#define dD eq(d5
#define mv aG(O,(cV?cO[E]:cD[E]))
#define bv dJ=m
#define fH .a1(E);
#define bP :0.0
#define e9 ph(P);
#define de C][X]
#define mw ,H l,dp&aE,V cr){V dJ=h;
#define mx ((!b4(2)&&ci[E])||!bs
#define kp T&g1,T&jU,T&c0
#define fq .end())
#define kq ;B(nB(P,aj,c)&&
#define cI G-1]
#define fr |=1ULL<<
#define ei F][N]
#define eA =-1e30
#define fI C].dm
#define kr aG(a,cO[W[G]])
#define eB H c,H
#define ks pn(P,F,N,fT,c
#define cx Z[1]
#define eC C][D]
#define ej ;using
#define dE P.ba
#define fs af()>=l
#define my W[D+1],W[D],W[D+1]
#define aa [C])
#define fp a8(n r&
#define mt =-a;fz=e(fz,eN(a))
#define pD ;bK(D>='0'&&D<='9'){
#define t ;B(!
#define bj ;a8(A
#define dd .pe();
#define fG .dh(E)
#define mu dO(fT+F,0,fy(char)*
#define e8 iT[G]
#define cg K.bx
#define iN iU(z*x)
#define el E][O]
#define iO 1;aq=m;}
#define iP P.pj(eh)
#define bR [&](
#define bw [X]]
#define eH ,0,fy
#define dI }}be
#define ge ,cE,az)
#define n4 cN[E].et(c6[O]cJ)
#define jO W+F,W+N+1
#define d0 bU;++
#define bl aL;}
#define d1 F,N)
#define eI ;B(aM
#define cU {A F
#define fw ar,a0)
#define jP aU(C,0,J)
#define kx K.k,K.j,K.D
#define ky .g2(c6[E]cJ;
#define ch ;B(D
#define pL (cM>z&&cM<x)?cM:((z>0.0&&x<1e8)
#define pM ){char D=er();bK(D&&D<=' ')D=er()
#define kz c6[E].dh(O)
#define l0 a8(A X=0;X<i
#define cK ;}be
#define dG C+1]
#define eE Z[0]
#define eF K.cj
#define dH P.eo
#define kv P.l6(eh,aj);
#define w ){B(
#define b9 0.0,
#define pG (eF[D]-eF[N]);ep(cw,dC,cw,aW gY
#define pH e(0LL,a4(E,v)-av[E])+e(0LL,a4
#define pI eE>cx){bY(eE,cx);bY(au[0],au[1
#define jM ].et(bt cJ
#define n3 T k=0,j=0,D=0;V
#define pJ aq);aG(O,(cV?cO[aq]:cD[aq]))--
#define gb g(C,G)
#define iL C]=0.5*(
#define iM .dh(a)&&
#define dg z,x
#define fu am[O]
#define jN E].a1(O)
#define pK ;H al;T dY;A c1;B(ps(M,al,dY,c1)
#define gc eK*0.5
#define fv n A*W
#define kw aG(a,cO[E])
#define eG Z[2]
#define gd .es(J)
#define iK g(C,aJ)
#define hP -2.0e-6*
#define pE +=aY[F]*Y+gy[F]*am[F];Y+=am[
#define bV i(J,
#define bk A M=
#define c8 1.0,
#define n2 bN fF jV(gk(a,Y))
#define pF A hc=-1,jW=-1,jX=-1;T c3=0,dP
#define gZ g(O,J)
#define ga hb[E]
#define gf aY[O]
#define bc ,H l
#define gg ha(ck,
#define iQ g(a,hZ)
#define n6 ;B(O>al){al=O;
#define pS B(az&&b0>a9*1.15&&at<bg(0.995)&&
#define pT a8(A j=K.bZ;j>=0;j=dQ[j].aC)
#define eJ cH,A D
#define d2 b7 bI
#define d3 l4 b8
#define pU *expl(-(bb)D/(bb)a3)*expl(-2.0e-6L*(bb
#define pV d b8+d bC,iA);aG(E,d)gs[E]=cA++
#define l2 ;bO aQ gj[C];
#define l3 a7[Z++]=dE;
#define fQ =0;bO
#define en [F-1]
#define gh (eL+k
#define an );}}
#define hY g(X,J)
#define pW (){gW!=0&&PRB_MODE!=6&&PRB_MODE!=8
#define pX ae bE cU=f?a:E,N=f?E:a t eX[ei
#define pY aU(G,N+1,D)B(G-iV<aA[ba]s fE
#define pZ mz B(a0(E,O)){H a=hd(E,O,fz)
#define pa {dn[c2[fI]=P;pr[D++]=c2[fI;
#define iR (n fx&K
#define fR aA[O]
#define fM M+1)
#define hQ l-af()
#define c9 bU){
#define em ;++d)
#define fN a6[O]
#define jQ pq,pp,po
#define jR aK&&pm()
#define pN ed[dq[Y]ak;V aB=h;B(M>F+1)
#define pO (gr>0&&fC>0)?j7[b4(fC)]:dc
#define pP =0 pD O=O*10+(D-'0');D=er()
#define pQ &&!aB;++D)aB=fV(F+1,M-1,D)
#define pR ;B(Z>=M&&Z<F)aB=fV(M,Z,F)
#define n5 aG(O,cO[E])B(
#define hR [q];ah
#define hS g0[d].
#define hT cF[C].
#define hU (A E,A
#define hV pi[G]
#define hW pk(aD,
#define hX ab.dk(
#define fO A v=
#define fP ;}aR
#define l1 *max_element(
namespace oc{using namespace std ej T=iS iS ej aO=unsigned iS iS ej ke=uint32_t ej jj=int32_t ej li=chrono::steady_clock ej aH=bd<A>ej cP=bd<H>ej ds=bd<pair<A,A>>ej gP=bd<pair<H,A>>ej cs=bd<bd<A>>;kO A q=500,qb=8,lj=64 ej gt=array<A,q+2>;template<class f1>dj A o(n f1&O){
S(A)O bC d2 ez(gP&O,A G,V K=h){A aC=o(O);B(G<aC)ip(O fJ,O fJ+G,O fq;B(K)e5(O fJ,O fJ+i(G,aC));}li::time_point np;kO H d5=(H)TIME_LIMIT_SEC;dj H af(){S chrono::duration<H>(li::now()-np).count()b7 H eq(H D,H f){S i(D,af()+f);}dB qY{ah kO iC ns=1<<20;char N[ns];
iC C=0,aC=0;dj char er(w C>=aC){aC=fread(N,1,ns,stdin);C=0 t aC)S 0;}S N[C++]b7 T pg(pM;T O pP;}S O b7 jj mb(pM;jj O=0,a4=0;A f pP p D=='.'){D=er()pD B(f<3){a4=a4*10+(D-'0');++f;}D=er(an bK(f<3){a4*=10;++f;}S O*1000+a4;}};dB dp{aO K[4];explicit dp(aO rQ=0x9e3779b97f4a7c15ULL){
r hF=[](aO&Y){aO bf=(Y+=0x9e3779b97f4a7c15ULL);bf=(bf^(bf>>30))*0xbf58476d1ce4e5b9ULL;bf=(bf^(bf>>27))*0x94d049bb133111ebULL;S bf^(bf>>31);};g(C,4)K[C]=hF(rQ);}ah dj aO oS(aO Y,A G){S(Y<<G)|(Y>>(64-G))b7 aO iG(){n aO b=oS(K[1]*5,7)*9,d=K[1]<<17;K[2]^=K[0];
K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=d;K[3]=oS(K[3],45);S b b7 A n9(A aC){S(A)(((ke)iG()*(aO)aC)>>32)b7 A n7(A z,A x){S z+n9(x-z+1)b7 H k1(){S(iG()>>11)*(1.0/9007199254740992.0)b7 H rL(){H E=k1();S log(E<1e-18?1e-18:E)b7 A p1(A dX){aO Y=iG();ke b=(ke)(((Y>>32)*100)>>32);
S(A)(((Y&0xFFFFFFFFULL)*(ke)i(b<25?3:(b<60?12:(b<85?30:dX)),dX))>>32 an;dB ac{aO a[qb];dj bI pe(){dO(a eH(a))d2 dl(A C){a[C>>6]fr(C&63)d2 gm(A C){a[C>>6]&=~(1ULL<<(C&63))b7 V dh(A C)n{S(a[C>>6]>>(C&63))&1ULL d2 g2(n ac&bZ,A eu){g(C,eu)a[C]|=bZ.a[C]b7 V et(n ac&bZ,A eu)n{
g(C,eu)B(a[C]&bZ.a aa aN e7}dj V o6(n ac&bZ,A eu)n{aO F=0;g(C,eu)F|=a[C]&~bZ.a[C];S F==0 b7 A ry(A eu)n{A D=0;g(C,eu)D+=gQ(a aa;S D;}};A J,gu,hZ;T gN,a3,lh,lu,kc,iW=0,eb=0,eL=0,j8=0;H a9=b9 fB=0.0;dj H la(){S(1.0+fB)*a9;}jj nr ai,bL ai ai;f7 bh ai ai;T am ai,aY ai,gy ai,lC[q];
A h9[q],hA[q],aA[q],a6[q];ds jq;ac c6[q],cN[q];V eX[q][q],eO[q],k0 aS;aH cO[q],cD[q],eV,j7;ds oA;A bX[q],hb[q],gs[q],g7[q],gj[q];H jy[q];V cb=h;T je ai,jf ai;float h6[q][q];aO kl[q],mq[q];H dZ=b9 kk=b9 hI=0.0;V ca=h,mR=h,ag=h,gF=h,qR=h,dz=h,ao=h,hi=h;A fW=0,eP=0,gr=0;
A bs[q],ci[q];A dq[q][lj],dw[q][lj];V aM=h;gt l4;T fS=-1,kD=0,dU=numeric_limits<T>::e();bb cQ=-1.0L;H o2 eA;A kL=0,kK=0,kJ=0;bH bb dy(gV w j8==0)S 100.0L pU)j);B gh<=0)S 0.0L;S 100.0L*((bb)gh)/(bb)j8)pU)j)b7 H hx(gV){T oH=eL+k;S(oH>0?log((H)oH):-30.0)-a9*D hP j;
bD jC(T lE,T nd,T eZ,T h0,T nc,T lX){bb eQ=dy(lE,nd,eZ),fk=dy(h0,nc,lX);B(eQ>fk+1e-18L)aN B(eQ+1e-18L<fk s B(lE!=h0)S lE>h0;B(eZ!=lX)S eZ<lX;S nd<nc;bD lS(gV){S cz&&(!aM||jC(ar,fS,kD,dU))b7 T bg(H a4){S(T)((bb)a3*(bb)a4)b7 V pm(){S kk>1e-12||hI>1e-9 b7 H d4(T k){
S 1.0/e(c8(H)gh))b7 H ad hU O,H gR){S gR*bL[el hP bh[el b7 V qc(gV,T c3,T dP,T aV,V aK){S aK?(D<aV):(cz&&(aV>a3||jC(ar,c3,dP,aV)))d2 cR(A*f,n A*K){f[0]=f[J+1]=J;i5(f+1,K+1,fy(A)*J)d2 pl(eJ,A&Y,A&a2,A&bf){Y=D>N?F:D;a2=D>N?N:F-1;bf=D>N?D:N b7 A gk(A a,aO Q){
S(a<<6)|kA(Q)d2 kS(fv,kp){T Y=gN,D=0,k=0,j=0;cv cU=ba;D pE F];B(G<J){k+=bL[F][eD];j+=bh[F][eD];}}g1=k;jU=j;c0=D;bD d9(fv,kp,V&ir){ay oV[q],cS[q],P=0;++P;ir=m;cv cU=ba;B(F<0||F>=J||oV[F]==P){ir=h;e7}oV[F]=P;cS[F]=G;B(G<h9[F]||G>hA[F])ir=h;}a8(r[E,O]:jq)B(cS[E]>=cS[O])ir=h;
kS(W,g1,jU,c0);S ir&&c0<=a3;aX o9(fv,gV w!lS(ar))S;T jQ;V a0 t d9(W,jQ,a0)||!lS(jQ))S;aM=m;cR(d3,W);fS=pq;kD=pp;dU=po;cQ=dy(jQ);o2=hx(jQ)d2 kd(fv,gV w D>a3)S t aM||cQ<=0.0L||hx(ar)>=o2-1e-6)o9(W,ar);bD eW(fv){hO B(!d9(W,fw s V nK=lS(ar);B(nK)o9(W,ar);S nK b7 V iA(cH){
T v=am[F]*aY[N],b=am[N]*aY[F];B(v!=b)S v<b;S aY[F]!=aY[N]?aY[F]>aY[N]:F<N;aX lV(n cs&dr,V&a0){a0=m;aH mQ(J,0);bE iJ++mQ[O];eV ae aH Z;Z gd;bE B(!mQ[E])Z fH g(aB,o(Z))aQ Z[aB];eV fH iJ B(!--mQ[O])Z.a1(O)p o(eV)!=J){a0=h;S;}bE{c6[E]dd cN[E]dd}aG(E,eV)iJ{c6[O]df c6[O]ky}
fe(C,J-1,0)aQ eV[C];iJ{cN[E].dl(O);cN[E].g2(cN[O]cJ;}}aX rG(){bE{cO[E]ae cD[E]ae eO[E]=(aP==aI);}dO(k0 eH(V)fK;ca=h;gr=0;bE{B(eO[E]){++gr;B(aP>=1&&aP<=J)k0[aP]=m;}fn Q=cN[mr t n4{cO[jN;cD[O]fH ca=m;}}}qR=(gr>0);dz=(gr>=e(8,J/20));j7 ae oA ae a8(A G=1;G<=J;
w k0[G]){++G;y;}A K=G;bK(G<=J&&!k0[G]){j7 .a1(G);++G;}oA.bW(K,G-1);}bE gZ eX[el=(E==O||kz||aP+1>fN||aI+1<fR||(cN[E].dh(O)&&n4);dO(g7 eH(A)*J);aG(E,eV)n5 g7[O]<g7[E]+1)g7[O]=g7[E]+1;aX lZ(){eb=iW;bE{T l8=0;fn Q=cN[mr;B(hb[O]<ga)l8+=kt;}lC[E]=l8;eb+=l8;}aX p3(V qD bc){
cs dr(J);bE dr[E]=cO[E]bj h4=0;h4<16&&(h4==0||af()<l);++h4){V a0=m;lV(dr,a0)t a0)aL;V aq=h;aG(E,eV)iJ B(fR<aP+1){fR=aP+iO fe(C,J-1,0)aQ eV[C];iJ B(aI>fN-1){aI=fN-iO}ay pi aS;g(f,2)gZ{fO J+1,b=0;n ac&K=f?cN[O]:c6[O];n A*M=f?a6:aA;fn Q=K bN;Q;Q&=Q-1){A G=M[gk(a,Q)];
++hV;v=i(v,G);b=e(b,G)p b>=v w!f){A D=0;aU(G,v,b)B(hV){D=e(D,G-1)+hV;hV=0 p fR<D+1){fR=D+iO}be{A D=J+1;fe(G,b,v)B(hV){D=i(D,G+1)-hV;hV=0 p fN>D-1){fN=D-iO}}}ay bq aS aS;eM(F,J+1)dO(bq[F]eH(A)fK;bO++bq[aA ak[a6 ak;fe(F,J,1)eM(N,J)bq[ei+=bq[F+1][N]+bq[F][N-1]-bq[F+1][N-1];
eM(F,J)aU(N,F,J){A D=bq[ei ch==dF&&D<J&&(bq[1][N]-bq[1]en>D||bq[F][J]-bq[N+1][J]>D))hY B(aA[X]<F||a6[X]>N w aA[X]>=F&&aA[X]<=N){aA[X]=N+1;aq=m p a6[X]>=F&&a6[X]<=N){a6[X]=F-iO}}V dT=h;bE gZ B(E!=O&&aI<=fR&&!c6[O]fG){dr[jN;c6[O]df c6[O]ky dT=m p!dT){T oh=lh;
bE bo(O,E+1,J)oh+=c6[O]fG?aZ*gf:(kz?fu*as:i(aZ*gf,fu*as));T dN=a3-oh;B(dN>=0){bE bo(O,E+1,J)B(!c6[O]fG&&!kz){T f=kt;B(f>dN){dr[O]fH dT=m;bT-f>dN){dr[jN;dT=m;aR!dT&&(qD||dN<=a3/200)&&dN<a3/5+1){a8(A E=0;E<J d0 E){ac cW=c6[E];cW df gZ B(E!=O&&!c6[O]fG&&!kz){
ac nk=cN[O];nk.dl(O);T j=0;V bm=h;ce<hZ&&!bm;++C)a8(aO Q=cW.a[C];Q&&!bm;Q&=Q-1)cU=gk(C,Q);g(X,hZ)a8(aO Y=nk.a[X]&~cN[F].a[X]&~c6[F].a[X]fF{A N=gk(X,Y);T f=am[F]*aY[N]-am[N]*aY[F];B(f>0&&(j+=f)>dN){bm=m;bl aR bm){dr[O]fH dT=m;}}}}aR dT){aq=m;lV(dr,a0)t a0)aL;
bE dr[E]ae bE fn Q=cN[mr t n4 dr[jN;aR!aq)bl V a0=m;lV(dr,a0);rG();aX q4(){ay bZ[q],b[q];bO{bZ[C]=ag?bX[C]:gj[C];b[bZ ak=C;}je[0]=jf[0]fQ aQ bZ[C];je[dG=je[C]+aZ;jf[dG=jf[C]+as;}r a4=bu E,A G)->T{S as*je[G]+aZ*(kc-jf[G]);};ah T av[q];bE av[E]=a4(E,d8(b[E],aP-1,aI-1));
bE{h6[E][E]=0.0f;gZ B(E!=O)cU=e(aP,fR-1)-1,N=i(aI,fN-1)-1;T bm;B(ag){T Y=aZ+fu,a2=as+gf;fO 0,aB=J;bK(v<aB){A Q=(v+aB)>>1;B(Y*aY[bZ[Q]]<=a2*am[bZ[Q]])aB=Q;be v=Q+1;}bm=pH(O,v)-av[O])cK{A hq[5]={b[E],b[O],(b[E]+b[O])>>1,F,N};bm=1LL<<62;aG(v,hq){v=F<=N?d8(v,e(0,F),bV N)):d8(v,0,J);
bm=i(bm,pH(O,v)-av[O])an h6[el=(float)((bm+e(0LL,kt)/2)*a9 an}dB nl{dB dK{A ey,iy;T dW;};bd<bd<dK>>k;aH f8,h4,Z;explicit nl(A aC):k(aC),f8(aC),h4(aC){Z.es(aC);}bI ln hU O,T D){k[E].a1({O,o(k[O]),D});k[O].a1({E,o(k[E])-1,0});bD qg(A K,A d){fill(d6(f8),-1);
Z ae f8[K]=0;Z.a1(K);g(aB,o(Z))aQ Z[aB];a8(r&j:k[E])B(j.dW>0&&f8[j.ey]<0){f8[j.ey]=f8[E]+1;Z.a1(j.ey an S f8[d]>=0;}bH T nW hU d,T a4 w E==d||!a4)S a4 bj&C=h4[E];C<o(k[E]);++C){r&j=k[E][C];B(j.dW>0&&f8[j.ey]==f8[E]+1)B(T M=nW(j.ey,d,i(a4,j.dW))){j.dW-=M;k[j.ey][j.iy].dW+=M;
S M;}}S 0;}bH T qL(A K,A d){T a4=0;bK(qg(K,d)){fill(d6(h4),0);bK(T M=nW(K,d,1LL<<60))a4+=M;}S a4;}};bH bI mK(n aH&b1,aH&gB,A&cA bc){A G=o(b1)t G)S;B(G==1||af()>l){r d=b1;e5(d b8,pV;S;}T jr=0,p5=0;gb{gB[b1 ak=C;jr+=am[b1 ak;p5+=aY[b1 ak;}aH gA,mA;{nl f(G+2);
A gO=G,f1=G+1;T bM=0;gb aQ b1[C];T F=as*jr-aZ*p5;B(F>0){f.ln(gO,C,F);bM+=F;bT F<0)f.ln(C,f1,-F);n5 gB[O]>=0)f.ln(gB[O],C,10000000000000000LL);}T io=f.qL(gO,f1);B(bM-io>0)gb(f.f8[C]>=0?gA:mA).a1(b1 aa;}aG(E,b1)gB[E]=-1;B(gA c7||mA c7){r d=b1;e5(d b8,pV;S;}
mK(gA,gB,cA,l);mK(mA,gB,cA,l);aX nT(H l){A cA=0;aH gB(J,-1),fU(J);iota(d6(fU),0);mK(fU,gB,cA,l);bD qF(A pz,V cV,n ac&oB,n A*qA){ay le[q],f3[q];A dt fQ B(!oB.dh(C)){le[C]=qA[C]t le aa f3[dt++]=C;}a8(A G=pz;cV?(G<=J):(G>=1);G+=cV?1:-1){A dY=-1,al=cV?(J+1):0;
g(C,dt)aQ f3[C];B(cV?(aP<=G&&aI<al):(aI>=G&&aP>al)){al=cV?aI:aP;dY=C;aR dY<0||(cV?(al<G):(al>G))s A E=f3[dY];f3[dY]=f3[--dt];mv B(!oB.dh(O)&&!--le[O])f3[dt++]=O;}aN}using qU=H(*)(A,A,A,bI*);bH V jD(A*W,V cV,qU qN,bI*hr,A f9=48 bc=1e9){ac b6;b6 dd ay bA[q];
bE bA[E]=(A)(cV?cD[E]bC:cO[E]bC);W[0]=W[J+1]=J;gP br;br gd;V jd=ag||gF;g(K,J){A G=cV?(K+1):(J-K),cZ=-1,rK=cV?W[cI:eD;br ae bE B(!b6 fG&&!bA[E]&&(cV?aP<=G:aI>=G)){br.bW(-qN(E,rK,G,hr),E);
B(cZ<0||(cV?(aI<a6[cZ]||(aI==a6[cZ]&&iA(E,cZ))):(aP>aA[cZ]||(aP==aA[cZ]&&iA(cZ,E)))))cZ=E p cZ<0 s A aq=-1;B(f9>0&&o(br)>1 w jd){aq=min_element(d6(br))->dm;b6 .dl(pJ bA[O]cK{e5(d6(br));A nS=0;a8(r[iY,E]:br){(bI)iY;B(E==cZ){aq=E;aL p(nS&3)==0 da>l){f9=0;aL p nS++>=f9)aL;
b6 df mv--bA[O];B(qF(G+(cV?1:-1),cV,b6,bA)){aq=E;bl mv++bA[O];b6 .gm(E)fP aq<0||(aq==cZ&&!jd)){aq=cZ;b6 .dl(pJ bA[O];}ba=aq;}aN bD ji(A cA,A b5,n cP&dT,aH&k2 bc=1e9,cP*c4 fL,cP*cl fL w cA<=0||b5<cA s H fA=1e30,cc eA;a8(H Y:dT)B(Y<1e16){fA=i(fA,Y);
cc=e(cc,Y)p fA>cc s H b2=e(1e-12,cc-fA);kO T lk=10000000000LL,qV=100000000000000LL,nq=1LL<<60;bd<T>F(cA*b5),E(cA+1,0),O(b5+1,0),by(b5+1);g(C,o(dT))F[C]=(dT[C]>=1e16)?qV:(T)llround((dT[C]-fA)/b2*lk);aH M(b5+1,0),p6(b5+1,0);bd<char>b6(b5+1);eM(C,cA){B((C&31)==0 da>l s M[0]=C;
A fg=0;fill(d6(by),nq);fill(d6(b6),0);do{b6[fg]=1;A nJ=M[fg],i4=0;T jI=nq,qs=E[nJ];n T*ja=&F[(nJ-1)*b5];eM(X,b5)B(!b6[X]){T D=ja[X-1]-qs-O[X]ch<by[X]){by[X]=D;p6[X]=fg p by[X]<jI){jI=by[X];i4=X;aR!i4 s aU(X,0,b5){B(b6[X]){E[M bw+=jI;O[X]-=jI cK by[X]-=jI;
}fg=i4;}bK(M[fg]);do{A i4=p6[fg];M[fg]=M[i4];fg=i4;}bK(fg);}k2 .assign(cA,-1);eM(X,b5)B(M[X]>=1&&M[X]<=cA)k2[M[X]-1]=X-1;g(C,cA)B(k2[C]<0||dT[C*b5+k2 ak>=1e16 s B(c4){c4->hE(cA);g(C,cA)(*c4)[C]=fA+(H)E[dG/lk*b2 p cl){cl->hE(b5);g(X,b5)(*cl)[X]=(H)O[X+1]/lk*b2;
}aN aX hj(H c){H dx=e(eb,aM?dU:eb)*a9;H ea=(dx>0.65)?i(3.5,0.85*iU(1.0+e(fB,dx>0.85?6.0 bP))):((dx>0.10)?0.35:0.02);A px=i(J-1,40),of=i(J-1,24);gP c2;c2 gd;cP bS;bS gd;ay dn[q],P=0;H a5=0;A g3=0;g(f,2)bE{++P;A D=0;c2 ae bS ae gZ cU=f?O:E,N=f?E:O;B(F==N||eX[ei)y;
H a=ad(F,N,c)-ea*h6[ei;c2 .bW(-a,O)t f)bS.a1(a)p!f&&!bS c7){A Q=o(bS)/2;ip(ft,ft+Q,bS fq;a5+=l1 ft+Q,bS fq-bS[Q];++g3;}A*pr=f?dw[E]:dq[E];A hH=i(px,o(c2));B(hH>0){ez(c2,hH,m);g(C,hH)pa aR of>0&&o(c2)>hH&&ea>0.01){a8(r&og:c2){A O=og.dm;og.cm=-ad(f?O:E,f?E:O,c);
}A im=i(o(c2),hH+of);ez(c2,im,m);ce<im&&D<lj;++C)B(dn[c2[fI]!=P)pa}}(f?ci[E]:bs[E])=D p g3>0)hI=a5/g3;}dB fx{A W aS,bJ ai;T bx aS,cj aS,it aS,is aS,i9 aS,i8 aS;T eo=0,dK=0,di=0;V k7=h;bH bI dk(n A*F){cR(W,F);m6();aX m6(){bx[0]=cj[0]=it[0]=is[0]=i9[0]=i9[1]=i8[0]=i8[1]=0;
kS(W,eo,dK,di);m7(1);aX m7(A z){aU(G,e(1,z),J)cU=ba;bJ[F]=G;T ml=am[F],oy=aY[F];it[G]=it[cI+ml*cj[cI;is[G]=is[cI+ml*oy;bx[G]=bx[cI+ml;cj[G]=cj[cI+oy;B(G>1){bk W[cI;i9[G]=i9[cI+bL[F][M]-bL[M][F];i8[G]=i8[cI+bh[F][M]-bh[M][F];}}k7=h d2 kR(w k7)m7(1);aX rF(A z,A x w dZ>0.35){
m7(z);S;}a8(A G=e(1,z),j=bV x);G<=j;++G)cU=ba;bJ[F]=G;bx[G]=bx[cI+am[F];cj[G]=cj[cI+aY[F];}k7=m d2 jY(cH,T&bA,T&cL,T&bG)n{B(!k7){bA=i9[N]-i9[F];cL=i8[N]-i8[F];bG=2*(it[N]-it en)+(is[N]-is en)-(cj en+cj[N])*(bx[N]-bx en);S;}bA=cL=0;T c0=0,b5=0,oR=0,iz=0;fE aQ ba,O=W[F+N-G];
c0+=oR*as;oR+=aZ;b5+=iz*gf;iz+=fu;B(G<N){A a=eD;bA+=bL[a][E]-bL[E][a];cL+=bh[a][E]-bh[E][a];}}bG=b5-c0 b7 V lY(cH)n aQ aW,O=b3;B(N<aP||N>aI||F<fR||F>fN s kw B(cy<=N s aG(a,cD[O])B(cy>=F s aN bD pj(eJ)n{B(ag)aN A iV=dF,rb=D-N;fE B(G+rb>a6[ba]s pY kr{A oF=cy;
B(oF>N&&oF<=D s}aN bD kI(cH)n{B(ag)aN fE{A dA=F+N-G;B(dA<aA[ba]||dA>a6[ba]s}fE kr B(cy<=N s aN bD q3(eJ)n{A iV=dF,ou=D>N?D-iV+1:D;g(d,iV)aQ W[N-d];B(ou+d<aP||ou+d>aI s}B(D>N){pY kr B(cy<=D s}be{bo(G,D,F)B(G+iV>a6[ba]s fE{kr B(cy<=N s aG(a,cD[W[G]])B(cy>=D&&cy<F s}
}S m d2 g5(hM,A z,A x){eo+=bA;dK+=cL;di+=bG;rF(dg);aX lM(cH,hM){bY(aW,b3);g5(aj,d1;aX l6(eJ,hM){rotate(jO,W+D+1);g5(aj,F,D);aX nx(cH,hM){gH(jO);g5(aj,d1;aX qf(eJ,hM){gH(jO)ch>N)rotate(jO,W+D+1);be rotate(W+D,jO);g5(aj,i(F,D),e(N,D)an;dj bI ep(eJ,A f,T&k,T&j){
k+=bL[ei-bL[D][f];j+=bh[ei-bh[D][f]d2 l7 iR,cH,T&k,T&j,T&D){fv=K.W;A E=aW,O=b3;D=(fu-aZ)*(eF[N-1]-eF[F])+(as-gf)*(cg[N-1]-cg[F])+fu*as-aZ*gf;k=j=0;ep(cw,O,cw,E gY(E,dC,O,dC,k,j);B(F+1==N)ep(O,E,E,O,k,j);be{ep(O,W[F+1],E,W[F+1]gY(W[N-1],E,W[N-1],O,k,j an dj bI jT iR,eJ,n1;
k=j=0;G=(cg[D]-cg[N])*(eF[N]-eF en)-(cg[N]-cg en)*pG(W[D],aW,b3,dC gY(b3,my,k,j)d2 ng iR,cH,n1;K.jY(F,N,k,j,G);ep(cw,b3,cw,aW gY(aW,dC,b3,dC,k,j)d2 qK iR,eJ,n1;K.jY(F,N,k,j,G);T Y=cg[N]-cg en,a2=eF[N]-eF en ch>N){G+=(cg[D]-cg[N])*a2-Y*pG(W[D],b3,b3,dC gY(aW,my,k,j)cK{
G+=Y*(eF en-eF[D-1])-(cg en-cg[D-1])*a2;ep(W[D-1],b3,W[D-1],W[D]gY(aW,W[D],cw,aW gY(cw,dC,b3,dC,k,j an dj bI ph iR w K.di<=a3)kd(K.W,K.eo,K.dK,K.di)b7 V nB iR,gV,H gR){S K.di+cz&&(eL+K.eo<=0||gR*k hP j-a9*D>1e-13)&&jC(K.eo+k,K.dK+j,K.di+D,K.eo,K.dK,K.di);
}ah H mE ai ai,lK ai,lJ ai;ah float nZ ai ai;ah V lI=h,nw=h;bH bI qh(eB fX,H fz=b9 A j9=0 bc=1e9,V fZ=h){ah H eS ai,eZ ai,eT ai,dv ai,jZ ai,kP ai;jP eS[C]=eZ[C]=eT[C]=dv[C]=-1e18;r hd=bu E,A O,H Q){S(E==J||O==J)?0.0:(c*bL[el-fX*bh[el-Q*h6[el);};r a0=bu E,A O){
S E==J?(O<J&&fR<=1):(O==J?(E<J&&aI>=J):!eX[el);};pZ;eS[E]=e(eS[E],a);dv[O]=e(dv[O],a);}jP{B(eS[C]<-1e17)eS[C]=0.0;B(dv[C]<-1e17)dv[C]=0.0;}pZ;eZ[O]=e(eZ[O],a-eS[E]);eT[E]=e(eT[E],a-dv[O]);}jP{jZ[iL eS[C]+(eT[C]<-1e17?0.0:eT aa);
kP[iL(eZ[C]<-1e17?0.0:eZ aa+dv aa p j9==1&&J>=6 c9 lI=h;A K=J+1;cP e1(K*K,1e18),ol(K*K,1e18),ht,hu,lb,lc;aH b;mz B(a0(E,O))e1[E*K+O]=ol[O*K+E]=-hd(E,O,fz);B(ji(K,K,e1,b,l,&ht,&hu)&&ji(K,K,ol,b,l,&lb,&lc)){V iD=m;g(C,K)B(e({eN(ht aa,eN(hu aa,eN(lb aa,eN(lc aa}
)>1e6){iD=h;aL p iD){lI=m;nw=fZ;jP{lK[C]=-0.5*(ht[C]+lc aa;lJ[C]=-0.5*(hu[C]+lb aa;}}aR j9>0&&lI){V d=(fZ!=nw);jP{jZ[iL jZ[C]+(d?lJ[C]:lK aa);kP[iL kP[C]+(d?lK[C]:lJ aa an mz{H a=hd(E,O,0.0)-jZ[E]-kP[O];mE[el=a;nZ[O][E]=(float)a;}}
ah aH hn[q],j5 hR ac fl[q],gI hR float iE[q],iX[q];T mJ=0;bH V qi(eB fX){A br=0;cP bS;aH aF;bS gd;aF gd;g(a,J){fl[a]dd gI[a]dd hn[a]ae j5[a]ae iE[a]=iX[a]=0.0f;}g(a,J){V b2=h;g(f,2){bS pX)bS.a1(c*bL[ei-fX*bh[ei);}A aC=o(bS);B(aC<12)y;bk aC/2,Z=(4*aC)/5;ip(ft,ft+Z,bS fq;
H m3=bS[Z],cc=l1 ft+Z,bS fq;ip(ft,ft+M,ft+Z);H oG=bS[M],ex=cc-m3;B(ex<=1e-6||ex<=2.1*e(1e-9,m3-oG))y;H qn=m3+0.15*ex;aF pX&&c*bL[ei-fX*bh[ei>=qn)aF.a1(E)p!aF c7&&o(aF)<=i(16,aC/5)){ac&Q=f?gI[a]:fl[a];aG(E,aF){Q df(f?j5[E]:hn[E]).a1(a);}(f?iX[a]:iE[a])=(float)(0.95*(cc-oG));
b2=m;}}br+=b2;}S br>=e(8,J/4);aX o4(){T ix=0,br=lh l2 br+=as*ix;ix+=aZ;}mJ=br;ay ho[q],du hR H d7[q],cX[q];A cG=0 l2 ho[cG]=du[cG]=C;d7[cG]=aZ;cX[cG]=as;++cG;bK(cG>=2&&d7[cG-2]*cX[cG-1]>d7[cG-1]*cX[cG-2]){du[cG-2]=du[cG-1];d7[cG-2]+=d7[cG-1];cX[cG-2]+=cX[cG-1];
--cG;}}V nX=h;g(d,cG){H rC=cX[d]>0.0?d7[d]/cX[d]bP;aU(C,ho[d],du[d])aQ gj[C];jy[E]=cX[d]>0.0?rC*as:(H)aZ;B(eN(jy[E]-aZ)>1e-6*e(c8(H)aZ))nX=m;}}cb=nX&&(br>eb+e(1LL,a3/30));aX lA(){bO{A rm=J+1-a6[C],cA=J+1-aA[C];aA[C]=rm;a6[C]=cA;bY(c6[C],cN aa;bY(cD[C],cO aa;
bY(am[C],aY aa;}bO bo(X,C+1,J){bY(bL[de,bL[X]aa;bY(bh[de,bh[X]aa;bY(eX[de,eX[X]aa;bY(h6[de,h6[X]aa;}gH(bX,bX+J);bO hb[bX ak=C;lZ();gH(gj,gj+J)t ag&&ao)o4();}dB qa{A ew=0,P=0,dX=0;bd<aO>ii;aH ij,i1;dj A nI(aO G)n{S(A)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(ew-1));
}bI nv(A K){ew=K;ii.assign(ew,0);ij.assign(ew,0);i1 .assign(ew,0);P=1;}bI dk(A dW){A K=1;bK(K<dW)K<<=1;nv(K);dX=0;}bI n8(){++P;dX=0;}bI qQ(){r a0=cf(ii);r hB=cf(ij),jr=cf(i1);A rq=ew,rp=P;nv(ew<<1);g(C,rq)B(jr[C]==rp){bk nI(a0 aa;bK(i1[M]==1)M=(fM&(ew-1);
i1[M]=1;ii[M]=a0[C];ij[M]=hB[C];}}A qP(aO mT,A rn w dX*2+4>=ew)qQ();bk nI(mT);bK(i1[M]==P w ii[M]==mT)S ij[M];M=(fM&(ew-1);}i1[M]=P;ii[M]=mT;ij[M]=rn;++dX;S-1;}};bH V lD(eB fX,H b0,A gM,V h2,A*lx,kp bc,V*kh fL,H fz=b9 A j9=0,V fZ=h,H*nz fL,n A*kU fL,H ru=0.0 w kh)*kh=h;
dB qW{V N;~qW(w N)lA(an nC{fZ};B(fZ)lA();cs iT(J+2),lO,gT;A gD=0;cv{bO aQ bX[C];B(aP<=G&&aI>=G)e8 fH}gD=e(gD,o(e8));}V bB=(gD>64),b6=h2&&qi(c,fX);V gJ=j9<0,hK=ao&&!gJ;A cm=-1;B(gJ w!b6||!bB s bE B(!iE[E]w cm>=0||aP>1 s cm=E;}}qh(c,fX,fz,b6?0:j9,l,fZ);H ex=af();
V cq=h2&&hK&&cb,fC=bB||b6||cq;V kf=h2&&hK&&a3>=eb&&(!cq||eb>=bg(0.90));T rf=(a3-eb)+(cq?a3/30:0);ah ac f9 aS,lm aS,lt[q],lQ aS,lP aS;ah V ma aS;ay b2[q],dn[q],md=0;ah T mL[q],mM[q],oa[q],mG[q],jb hR H mH hR aH ey ai;ac jA{},oI{};B(fC){dO(f9 eH(ac)fK;dO(lm eH(ac)fK;
dO(ma eH(V)fK;dO(lQ eH(ac)fK;bE{jA df ma[aI]=m;A b=ga;mL[b]=aZ;mM[b]=as;oa[b]=lC[E];aU(G,a6[E],J)f9[G]df aU(G,aA[E],a6[E]){lm[G]df lQ[G].dl(b)fP bB){gT.hE(J+2);bE{lt[E]dd aG(a,cD[E])lt[E].dl(a);B(cD[E]c7)oI df}cv{gT[G]=e8;e5(gT[G]fJ,gT[G].end(),[](cH){S a6[F]<a6[N];
});}gP c2;c2 gd;aU(E,0,J){c2 ae ey[E]ae gZ B(E==J?fR<=1:(E!=O&&!eX[el))c2 .bW(-mE[el,O);A d=i(32,o(c2));ez(c2,d,m);g(C,d)ey[E].a1(c2[fI);aR cq){dO(lP eH(ac)fK;B(bB)lO.hE(J+2)l2 b2[E]=C;mG[C]=aZ;jb[C]=as;mH[C]=jy[E];aU(G,aA[E],a6[E]){lP[G].dl(C);B(bB)lO[G]fH}
}}dB qX{aO Q,aB;H av;A bZ,D,M;f7 F;};dB no{H K;T O;f7 v;A aC,M;};ac pC{};bd<qX>g4={{0ULL,0ULL,b9 0,1,-1,(f7)-1}},cF;bd<ac>hs,mk,cB,mi,aF,mj,kN,mh,hq,mf;V ki=bB&&hK&&(!cq||kf);B(fC)hs.a1(pC);B(bB)cB.a1(oI);B(b6)aF.a1(pC);B(ki)kN.a1(jA);B(cq)hq.a1(jA);bd<no>bn={
{b9 0,(f7)J,-1,-1}},dQ;bd<bd<f7>>ly(J+2);cs m0(J+2);qa e1;e1 .dk(e(512,gM*8));ay m2[q],nP[q],nu hR T iu ai,iv ai,d7[q],cX[q],ld[q],nO[q],ju ai,iw ai;ah H jv ai,nV[q],nQ[q],gq[64];A py=bB?4:(gM>=2500?6:8),on=bB?12:64;V dW=bB;gP gU,fj,bi;gU gd;H om=ex;cv{B((G&7)==0){
H d=af();B(d>l s B((h2||kU)&&!(G&31)){H a4=28*(l-d)/((d-om+1e-7)*(J-G+1));B(a4<0.96)gM=i(gM,e(16,A(gM*a4)));om=d;}}A gv=o(e8),gS=(A)iT[G+1]bC t gv s aO qM=(!bB&&gv==64)?~0ULL:(!bB?((1ULL<<gv)-1ULL):0ULL);aO jK=0,ni=0,nj=0,nt=0,lH[64];
A bp[64]t bB w kU)g(X,gS)B(kU[iT[G+1]bw>G)nt fr X;aG(E,iT[G])m2[E]=-1;g(X,gS)m2[iT[G+1]bw=X;g(C,gv)aQ e8[C];bp[C]=m2[E];B(aI==G)jK fr C;B(aI==G+1)ni fr C;B(aI<=G+2)nj fr C;aO F=0;g(X,gv)B(c6[E].dh(e8[X]))F fr X;lH[C]=F;dI g(C,gv)nu[e8 ak=C;B(hK){iu[0]=iv[0]fQ aQ bX[C];
V k=aP>G;iu[dG=iu[C]+(k?aZ:0);iv[dG=iv[C]+(k?as:0)p!bB)g(C,gv){A b=hb[e8 ak;d7[C]=iu[b];cX[C]=iv[b]p cq){ju[0]=iw[0]=0;jv[0]=0.0 l2 V k=aP>G;ju[dG=ju[C]+(k?aZ:0);iw[dG=iw[C]+(k?as:0);jv[dG=jv[C]+(k?jy[E]bP an}ly[cI.hE(bn bC);m0[cI.hE(bn bC);g(C,o(bn)){ly[cI[C]=bn[C].v;
m0[cI[C]=bn[C].M;}cF ae dQ ae e1 ae A qB=i(bB?12:3,J-G);g(ff,o(g4)){n r&az=g4[ff];A fc=az.D t fc)y;ac bt,dx;B(fC)iQ bt bN=jA bN&~hs[ff]bN;aO Q=az.Q,cp=0,jF=0,o3=0;V jG=h;A mO=0 t bB){cp=qM^Q;aO iI=jK&cp;B(iI&(iI-1))y;jF=iI?iI:cp t iI&&G<J){aO p8=ni&cp;A dv=gQ(p8);
B(dv>2)y;B(dv==2)jF&=p8 p!iI&&G+1<J){aO p9=nj&cp;A jE=gQ(p9);B(jE>3)y;B(jE==3)jF&=p9 p!jF)y;a8(aO Y=Q fF{A C=kA(Y);B(bp[C]>=0)o3 fr bp[C];dI{iQ dx bN=lm[G]bN&bt bN;aU(f,0,qB)B(f==0||((f<=3||!(f&1))&&ma[G+f])){A D=0;iQ D+=gQ(f9[G+f]bN&bt bN)ch>f+1){jG=m;aL p D==f+1){
iQ dx bN&=f9[G+f]bN;mO=f+1;aL;aR jG)y;A hD=0;iQ{dx bN&=cB[ff]bN;hD+=gQ(dx bN)p!hD)y p hK w!cq||kf){T kG=0,kH=0 t bB){a8(aO Y=cp fF{A C=kA(Y),E=e8[C];ld[C]=aZ*(cX[C]+kH)-as*(d7[C]+kG)-lC[E];kG+=aZ;kH+=as;dI{fn Y=kN[ff]bN&lQ[G]bN fF{A b=gk(a,Y);
ld[b]=mL[b]*(iv[b]+kH)-mM[b]*(iu[b]+kG)-oa[b];kG+=mL[b];kH+=mM[b]fP cq){T ix=0,m4=0;H oJ=0.0;fn Y=hq[ff]bN&lP[G]bN fF{A b=gk(a,Y);nV[b]=0.55*(mG[b]*(iw[b]+m4)-jb[b]*(ju[b]+ix))+0.45*(mH[b]*(iw[b]+m4)-jb[b]*(jv[b]+oJ));ix+=mG[b];m4+=jb[b];oJ+=mH[b];}}}n no*g0=&bn[az.bZ];
A lB[64];g(d,fc){H K=hS K;A a4=G==1?cm:-1;B(b6&&hS v<J)aG(a,hn[g0[d].v])B(aF[ff]iM!fl[a jM w!gJ)K-=iE[a];be{B(a4>=0)K eA;a4=a;}}lB[d]=a4;gq[d]=K;}r ps=bu M,H&al,T&dY,A&c1)->V aQ e8[M];T c4=(hK&&(!cq||kf))?ld[bB?ga:M]:0;H ea=hK?b0*(cq?nV[b2[E]]:(H)c4)bP,jH=0.0;
B(gJ){aG(a,j5[E])B(bt.dh(a)){H mX=0.30 t fl[a].o6(bt cJ)mX+=0.15;B(fl[a].et(fl[E]cJ||gI[a].et(gI[E]cJ)mX+=0.25;jH-=mX*hI;B(a6[a]<J){bt.gm(E);V q9=!gI[a jM;bt df B(q9 s}}bT b6 w aF[ff]fG w iE[E]>0.0f&&!fl[E jM)jH+=iE[E];B(iX[E]>0.0f&&!gI[E jM)jH+=iX[E];}bt.gm(E);
aG(a,j5[E])B(bt iM!gI[a jM)jH-=iX[a];bt df}H ec=(G==J?mE[E][J]bP)-ea+jH;n float*go=nZ[E];al eA;dY=0;c1=-1;g(d,fc){B(gJ&&((lB[d]>=0&&lB[d]!=E)||(G>1&&!fl[E].dh(hS v))))y;B(kf&&hS O+c4>rf)y;H O=gq[d]+go[hS v]+ec n6 dY=hS O+c4;c1=az.bZ+d;}}S c1>=0;};
r p4=bu M,H al,T dY,A c1)aQ e8[M];aO ot=!bB?(o3|(bp[M]>=0?(1ULL<<bp[M]):0ULL)):0ULL,os=az.aB^kl[E];A C=e1 .qP(!bB?ot:os,o(cF));B(C<0){C=o(cF);cF.a1({ot,os,al,-1,0,ff,(f7)E});}A j=o(dQ);dQ.a1({al,dY,(f7)E,hT bZ,c1});hT bZ=j;++hT D;B(al>hT av)hT av=al;}t bB){
a8(aO Y=jF fF{bk kA(Y);B((Q&lH[M])!=lH[M])y pK)p4(M,al,dY,c1);dI{gU ae++md;r jV=bu E)->V{B(!dx fG||dn[E]==md s dn[E]=md;bk nu[E]pK){nQ[M]=al;nO[M]=dY;nP[M]=c1;gU.bW(-al,M);aN}e7};B(gJ&&G>1){g(d,fc)aG(E,hn[g0[d].v])jV(E);bT gJ||(mO>0&&mO<=14)){fn Y=dx n2 cK{
A rt=b6?3:(fc<=2?14:9);r lo=bR n aH&O,A v){A k=0;aG(E,O)B(jV(E)&&++k>=v)bl;g(d,fc){fO hS v;B(b6&&v<J)aG(E,hn[v])jV(E);lo(ey[v],rt)p b6)fn Y=dx bN&aF[ff]n2;lo(gT[G],6);B(ao)lo(cq?lO[G]:e8,8);B(o(gU)<(b6?3:on))fn Y=dx n2;}A fm=gJ&&G==1?o(gU):i(on,o(gU));ez(gU,fm);
g(C,fm){bk gU[fI;p4(M,nQ[M],nO[M],nP[M])fP cF c7 s V hB=(o(cF)>gM);B(hB)dW=m;A mU=hB?gM:o(cF);fj ae B(hB){g(C,o(cF))fj.bW(-hT av+(kU?ru*gQ(hT Q&nt)bP),C);ez(fj,gM);}g4 ae bn ae g4 .es(mU);r j2=bR V a4,bd<ac>&O w a4){O ae O.es(mU an;j2(fC,mk);j2(bB,mi);j2(b6,mj);
j2(ki,mh);j2(cq,mf);g(d,mU){n r&K=cF[hB?fj[d].dm:d];A iq=o(bn)t hB&&!bB){pT bn.a1(dQ[j])cK{bi ae pT bi.bW(-dQ[j].K,j);A fm=i(o(bi),py);ez(bi,fm);g(X,fm)bn.a1(dQ[bi[X].dm]);}g4 .a1({K.Q,K.aB,K.av,iq,o(bn)-iq,-1,(f7)-1});B(fC){ac F=hs[K.M];F.dl(K.F);mk.a1(F);
B(bB){ac b=cB[K.M];b.gm(K.F);aG(O,cO[K.F])B(lt[O].o6(F cJ)b.dl(O);mi.a1(b)p b6){ac N=aF[K.M],b;N.gm(K.F);iQ b bN=jA bN&~F bN;aG(a,hn[K.F])B(b iM!N iM!fl[a].et(b cJ)N.dl(a);aG(a,j5[K.F])B(b iM!N iM!gI[a].et(b cJ)N.dl(a);mj.a1(N)p ki){ac b=kN[K.M];b.gm(hb[K.F]);
mh.a1(b)p cq){ac b=hq[K.M];b.gm(b2[K.F]);mf.a1(b)fP fC)hs.bY(mk);B(bB)cB.bY(mi);B(b6)aF.bY(mj);B(ki)kN.bY(mh);B(cq)hq.bY(mf)p nz)*nz=af()-ex;B(bn c7 s B(kh)*kh=!dW;fj ae g(C,o(bn))fj.bW(-bn[C].K,C);e5(d6(fj));B(nC.N){lA();nC.N=h;}V ec=!h2&&!dW,i0=h;A b5=i(o(fj),ec?8:24);
bb c1=-1.0L;T aV=1LL<<62;ay cS aS;g(d,b5){A C=fj[d].dm,M=bn[C].M;cS[0]=cS[J+1]=J;cS[J]=bn[C].v;fe(G,J-1,1){cS[G]=ly[G][M];M=m0[G][M]p fZ)gH(cS+1,cS+J+1);hO d9(cS,fw t a0)y;B(cz)kd(cS,ar);B((ec&&!d)||(!ec&&(cz?(!i0||c1<0||dy(ar)>c1):(!i0&&D<aV)))w cz)c1=dy(ar);
be aV=D;i0=m;cR(lx,cS);g1=k;jU=j;c0=D;}}S i0;bD qO(eB fX,H b0,A*lx,kp bc){V ec=h;S lD(c,fX,b0,J<=18?30000:4096,h,lx,g1,jU,c0,l,&ec,b9 0,h)&&ec;}using qT=V(*)(H,H,H,A*,T&,T&,T&,H);bH V rR(qT kQ bc){A W aS;n3 dJ=h;B(kQ(b9 b9 a9,W,ar,l)){eW(W);bv;}
H c=d4(aM?fS:50000LL*(J-1)),z=b9 x=1e9;ce<9 d0 C w!kQ(c,2.0e-6,a9,W,ar,l))aL;bv;B(cz){eW(W);B gh>0){H cM=d4(k);B(eN(cM-c)<=c*1e-9){hi=m;bl(c*gh)<1.0?z:x)=c;c=pL?iN:cM);B(z>0.0&&x<=z*(1.0+1e-6))aL;y;dI{H mY=a9,e1=a9*2.0;V a0=h bj K=0;K<28 d0 K w!kQ(c,2.0e-6,e1,W,ar,l))aL;
B(cz){eW(W);a0=m;bl mY=e1;e1*=2.5 p a0)a8(A K=0;K<12 d0 K){H Q=0.5*(mY+e1)t kQ(c,2.0e-6,Q,W,ar,l))aL;B(cz){eW(W);e1=Q cK mY=Q;}}H cM=d4(aM?fS:k);B(eN(cM-c)<=c*1e-5)aL;c=pL?iN:cM);}S dJ;bD lU(n aH&b1,eB fi,aH&co bc,A cZ=-1,A mn=-1,cP*c4 fL,cP*cl fL){A G=o(b1)t G){
co ae aN}B(G==1){co=b1;aN}A K=G+1;H fz=1e-6;cP Q(K*K,0.0);B(cZ>=0&&cZ<J)gb{H a=ad(cZ,b1[C],c);Q[G*K+C]mt p mn>=0&&mn<J)gb{H a=ad(b1[C],mn,c);Q[C*K+G]mt;}gb aQ b1[C];g(X,G)B(C!=X&&!eX[E][b1 bw){H a=ad(E,b1[X],c)-fi*h6[E][b1 bw;Q[C*K+X]mt;}}H hy=fz*40.0;gb{
Q[C*K+C]=1e18;g(X,G)B(C!=X&&eX[b1 ak[b1 bw)Q[C*K+X]=hy;}Q[G*K+G]=1e18;aH au t ji(K,K,Q,au,l,c4,cl)s aH az(K,-1);cs cY;g(C,K)B(az[C]<0){aH D bj Y=C;az[Y]<0;Y=au[Y]){az[Y]=1;D.a1(Y);}cY.a1(cf(D));}a8(A F=o(cY);F>1 bU;--F){bk-1,Z=-1,Y=-1,a2=-1;H al=1e30;
g(C,o(cY))B(!cY[C]c7&&(M<0||cY[C]bC<cY[M]bC))M=C;n r&aF=cY[M];A in=o(aF);g(bZ,o(cY))B(bZ!=M&&!cY[bZ]c7){n r&gn=cY[bZ];A z=o(gn);g(C,in)aQ aF[C],cp=aF[(C+1)%in];H hs=Q[E*K+cp];g(X,z){A O=gn[X],oC=gn[(X+1)%z];H f=Q[E*K+oC]+Q[O*K+cp]-hs-Q[O*K+oC];B(f<al){al=f;
Z=bZ;Y=C;a2=X;}}aR Z<0)aL;n r&gn=cY[Z];A z=o(gn);aH gE;gE.es(z+in);aU(d,0,a2)gE.a1(gn[d]);eM(d,in)gE.a1(aF[(Y+d)%in]);bo(d,a2+1,z)gE.a1(gn[d]);cY[Z]=cf(gE);cY[M]ae}co ae co.es(G);g(f,2)fp D:cY)B(!D c7){bk-1;g(C,o(D))B(D[C]==G)M=C;B((M>=0)!=(f==0))y;bo(d,(M>=0?1:0),o(D)){
A O=D[((M>=0?M:0)+d)%D bC];B(O<G)co.a1(b1[O]an S o(co)==G;aX lR(A*W w!ag||J<=2)S;T ar;kS(W,ar);A du=0;V kF=(cz);bb av=kF?dy(ar):-1.0L;T aV=D;bo(b,1,J){A a4=W[b],K=W[b+1],v=W[b==1?J:b-1];k+=bL[v][a4]-bL[a4][K];j+=bh[v][a4]-bh[a4][K];D+=(lu-am[a4])*aY[a4]-am[a4]*(kc-aY[a4]);
B(cz){bb M=dy(ar)t kF||M>av){kF=m;av=M;du=b;aV=D;}bT!kF&&D<aV){aV=D;du=b;aR du>0)rotate(W+1,W+1+du,W+J+1);aX k4(A*W){fx P;P.dk(W);e6||at>bg(1.035))S;H db eg 35&&at>a3 em{pF=0,aV=0;H du eA;eM(F,J)aQ P.aW,z=aP,x=aI;aG(a,cD[E])z=e(z,P.cy+1);kw x=i(x,P.cy-1);
aU(D,z,x)B(D!=F){hN,F,D,eh);T k,j,G;jT(P,eh,k,j,G);B(G>=0)y;H b=(c*k hP j-a9*G)/(-G*a9);B(b>du&&iP){du=b;hc=Y;jW=a2;jX=bf;c3=k;dP=j;aV=G fP hc<0)aL;P.l6(hc,jW,jX,c3,dP,aV);db}e6){cR(W,P.W);e9}bD kV(bQ,n ds&a5,eB b0,V aK bc,V&cE,V&az){cE=az=h;A aJ=o(a5);
B(aJ<2||aJ>13||fs s A F=a5 .front().cm,N=a5 .back().dm,jk=P.cw,k3=P.dC;V pw=(dF==aJ);A cn[13],jJ[13],ec[13],dN[13],bz[13];T hm[13],eU[13];ah ac iD[13],iB[13];aO gS[13]={},na[13]={};iK{A Y=a5[C].cm,a2=a5[fI;cn[C]=a2-Y+1;jJ[C]=P.W[Y];ec[C]=P.W[a2];hm[C]=P.bx[a2]-P.bx[Y-1];
eU[C]=P.cj[a2]-P.cj[Y-1];fO F,b=N-cn[C]+1;iD[C]dd iB[C]dd g(d,cn[C])aQ P.W[Y+d];v=e(v,aP-d);b=i(b,aI-d);iD[C]df iB[C]ky}dN[C]=v;bz[C]=b;}iK g(X,C)B(iD[X].et(iB[C]cJ){gS[C]fr X;na[X]fr C p pw)iK{dN[C]=e(dN[C],F+gQ(gS aa);bz[C]=i(bz[C],N-gQ(na aa);B(dN[C]>bz[C]s}
ay ap aS,eY aS;T c3=dH,dP=P.dK,aV=at;V f6=h;r cT=bR n A*Z){V hF=m;g(d,aJ)B(Z[d]!=d){hF=h;aL p hF){az=m;S;}cR(ap,P.W);bk F;g(d,aJ)aU(G,a5[Z[d]].cm,a5[Z[d]].dm)ap[M++]=dE;hO d9(ap,fw t a0)S ch>a3)cE=m;B(qc(ar,c3,dP,aV,aK)){c3=k;dP=j;aV=D;f6=m;cR(eY,ap an;r lG=bu C,A X)->H{
S aK?0.0:ad(C==aJ?jk:ec[C],X==aJ+1?k3:jJ[X],c);};{H hd[14][14],oE[14],f0[14];iK{oE[C]=lG(aJ,C);f0[C]=lG(C,aJ+1);g(X,aJ)hd[de=C==X?-1e18:lG(C,X);}A gO=1<<aJ;n H eK eA;ah H aT[(1<<13)*13];ah id cC[(1<<13)*13];ay jm[1<<13];ah T jo[1<<13];fill(aT,aT+gO*aJ,eK);
jm[0]=0;jo[0]=0;bo(Q,1,gO){fO Q&-Q,C=k9(v);jm[Q]=jm[Q^v]+cn[C];jo[Q]=jo[Q^v]+hm[C];}iK B(!gS[C]&&F>=dN[C]&&F<=bz aa aT[(1<<C)*aJ+C]=oE[C];bo(Q,1,gO-1){bk F+jm[Q],bt=(gO-1)^Q;V jG=h bj Y=bt fF B(M>bz[k9(Y)]){jG=m;aL p jG)y;n H*ja=&aT[Q*aJ];A dt[14],D=0 bj Y=Q fF{
fO k9(Y);B(ja[v]>gc)dt[D++]=v p!D)y;T ri=jo[Q]bj Y=bt fF aQ k9(Y);B(M<dN[E]||M>bz[E]||(Q&(A)gS[E])!=(A)gS[E])y;H ea=-b0*ri*eU[E],al=eK;A ho=-1;g(d,D){fO dt[d];H O=ja[v]+hd[v][E]n6 ho=v;aR ho>=0){A C=(Q|(1<<E))*aJ+E;B(al+ea>aT aa{aT[C]=al+ea;cC[C]=(id)ho;}
}}}A a4=gO-1,v=-1;H al=eK;iK B(aT[a4*aJ+C]>gc&&aT[a4*aJ+C]+f0[C]>al){al=aT[a4*aJ+C]+f0[C];v=C p v<0 s A Z[14]bj d=aJ-1,D=a4;d>=0;--d){Z[d]=v;bk cC[D*aJ+v];D^=1<<v;v=M;}cT(Z)p!f6 s i5(P.W+F,eY+F,fy(A)*(dF));P.g5(c3-dH,dP-P.dK,aV-at,d1;e9 aN bD rU(bQ,n ds&a5,H c,V aK bc){
V cE=h,az=h;B(aK)S kV(P,a5,b9 a9,m,l ge;H b0=at>=bg(0.96)?la():a9;B(kV(P,a5,c,b0,h,l ge)aN pS kV(P,a5,c,e(a9,b0*0.35),h,l ge)aN B(az||!cE s a8(H Q:{2.5,8.0,25.0,90.0}w fs)aL;B(kV(P,a5,c,b0*Q,h,l ge)aN B(az||!cE)bl e7}bH ds od(cH,aH ax){e5(d6(ax));ax.erase(unique(d6(ax)),ax fq;
ds mI;A D=F;aG(Y,ax)B(Y>=D&&Y<N){mI.bW(D,Y);D=Y+1;}mI.bW(D,N);S mI;}bH ds lq(n bQ,cH,A aJ,H c,V aK,dp&aE,A mc){A g9=dF;aJ=i(aJ,g9);gP fb;fb.es(g9-1);bo(G,F,N)aQ dE,O=P.eD;H K=aK?0.0:(ad(E,O,c));B(mc!=0&&aZ*gf>fu*as)K-=(kt)*a9*20.0;B(mc==2)K+=aE.k1()*e(1e-4,hI*0.6);
fb.bW(K,G);}aH ax;B(mc==3&&o(fb)>aJ-1){A lz=i(o(fb),3*(aJ-1));ez(fb,lz);g(C,lz)bY(fb[C],fb[bF C,lz-1)])cK ez(fb,aJ-1);g(C,aJ-1)ax.a1(fb[fI);S od(F,N,cf(ax));}bH A rz(n bQ,n ds&rD,ds&co,V*dL){dO(dL eH(V)fK;co ae ac mm,cp;mm dd cp dd A m9=0;a8(r[K,j]:rD w o(co)>=130)aL;
B(K<1||j>J||K>j||dL[K-1]||dL[j+1])y;A g9=j-K+1;B(o(co)+1>J-(m9+g9)+1)y;V ct=h;aU(M,K,j)aQ P.W[M];B(dL[M]||eO[E]||mm fG){ct=m;aL;aR ct)y;ac lT,bm;lT dd bm dd aU(M,K,j)aQ P.W[M];lT df bm ky bm.g2(cN[E]cJ p bm.et(cp cJ)y;co.bW(K,j);cp.g2(lT cJ;mm.g2(bm cJ;m9+=g9;
aU(M,K,j)dL[M]=m;}e5(d6(co));S m9;}aH h1(n bQ,H c,A mW);bH V pn(bQ,cH,n char*fT,eB b0,V&cE,V&az){cE=az=h;A cn=dF;B(cn<3 s ay cW[q],dR[q],bp[q],cM hR T js ai,jt ai;bk 0,Z=0;fE(fT[G]?cW[M++]:dR[Z++])=dE t M||!Z||(fM*(Z+1)>32768 s js[0]=jt[0]=0;g(C,M){js[dG=js[C]+am[cW ak;
bp[C]=0;}g(X,Z){jt[X+1]=jt[X]+am[dR bw;cM[X]=0 p ca)g(C,M)g(X,Z){B(c6[cW ak.dh(dR[X]))bp[C]=X+1;be B(c6[dR bw.dh(cW aa)cM[X]=e(cM[X],C+1);}A hG=Z+1,ib=(fM*hG*2;n H eK eA;ah H aT[65536];ah id cC[65536];fill(aT,aT+ib,eK);
A jk=P.cw,k3=P.dC t bp[0]&&aA[cW[0]]<=F&&F<=a6[cW[0]])aT[hG*2]=ad(jk,cW[0],c)t cM[0]&&aA[dR[0]]<=F&&F<=a6[dR[0]])aT[3]=ad(jk,dR[0],c);aU(C,0,M)aU(X,0,Z){B((!C&&!X)||(C==M&&X==Z))y;A av=(C*hG+X)*2;H ie=C?aT[av]:eK,ig=X?aT[av+1]:eK;V iq=ie>gc,e2=ig>gc t iq&&!e2)y;
A bM=F+C+X,qq=C?cW[C-1]:J,qr=X?dR[X-1]:J;T bG=js[C]+jt[X];r oQ=bu a,A cF){H al=iq?ie+ad(qq,a,c):eK;id dV=0;B(e2){H O=ig+ad(qr,a,c)n6 dV=1;}}H ov=al-b0*(aY[a]*bG);B(ov>aT[cF]){aT[cF]=ov;cC[cF]=dV;}};B(C<M&&X>=bp[C]&&aA[cW ak<=bM&&bM<=a6[cW ak)oQ(cW[C],((C+1)*hG+X)*2);
B(X<Z&&C>=cM[X]&&aA[dR bw<=bM&&bM<=a6[dR bw)oQ(dR[X],(C*hG+X+1)*2+1);}A hy=(M*hG+Z)*2;H hw=aT[hy]>gc?aT[hy]+ad(cW[M-1],k3,c):eK;H jK=aT[hy+1]>gc?aT[hy+1]+ad(dR[Z-1],k3,c):eK;B(hw<gc&&jK<gc s A K=jK>hw,g4=M,nR=Z;ay ap aS;cR(ap,P.W);V hF=m;fe(G,N,F){id bM=cC[(g4*hG+nR)*2+K];
A O=K?dR[--nR]:cW[--g4];B(O!=dE)hF=h;ap[G]=O;K=(A)bM p hF){az=m;e7}hO d9(ap,fw t a0 s B(D>a3){cE=m;e7}e6&&!jC(ar,hL s i5(P.W+F,ap+F,fy(A)*cn);P.g5(k-dH,j-P.dK,D-at,d1;e9 aN bD re(bQ,cH,n char*fT,eB l){H b0=at>=bg(0.99)?la():a9;V cE=h,az=h;
B(ks,b0 ge)aN pS ks,e(a9,b0*0.35)ge)aN B(az||!cE s H z=b0,x=b0*2.5 bj K=0;K<5 d0 K w ks,x ge)aN B(!cE)aL;z=x;x*=3.0 p!cE)a8(A K=0;K<4 d0 K){H h5=iN;B(ks,h5 ge)aN(cE?z:x)=h5;}e7 bD rV(bQ,H&c bc,dp&aE,V cr w J<6||fs s kn;ah char fT aS;r mC=bR cH w!re(P,F,N,fT,c,l)s bv;
db aN};r lw=bR cH,A Y,A a2){F=e(1,F);N=bV N);fO dF,M=a2-Y+1,Z=v-M;B(v<4||M<1||Z<1||(fM*(Z+1)>32000 s mu v);aU(G,Y,a2)fT[G]=1;S mC(d1;};A aJ=(ag||fW>=80)?i(75,e(16,J/4)):i(48,e(12,fW/2));eg(cr?10:6)bU em{r gL=h1(P,c,16);V a0=h;ce<i(o(gL),d?4:(cr?8:5))&&!a0 d0 C){
A Q=gL[C],F=e(1,Q-aJ+1),N=bV Q+aJ),E=W[Q],O=W[Q+1];g(X,i(3,bs[E]))ed[dq[E]bw;B(M>Q&&M-Q<=125)N=e(N,bV M+6));}g(X,i(3,ci[O]))ed[dw[O]bw;B(M<=Q&&Q-M<=125)F=i(F,e(1,M-6));}bK((Q-F+2)*(N-Q+1)>32000 w Q-F>N-Q)++F;be--N p lw(F,N,F,Q)){a0=m;bl l0(2,bs[E])&&!a0 d0 X)ed[dq[E]bw;
B(M<Q&&Q-M<=85){A Z=31000/(Q-fM-2,Y=e(1,M-12);a0=lw(Y,bV Q+i(aJ,e(8,Z-(M-Y)))),M,Q-1 an l0(2,ci[O])&&!a0 d0 X)ed[dw[O]bw;B(M>Q+1&&M-Q-1<=85){A Z=31000/(M-Q)-2,a2=bV M+12);a0=lw(e(1,Q-i(aJ,e(8,Z-(a2-fM))+1),a2,Q+1,M-1)fP!a0)aL p ca&&!dz)eg(cr?4:2)bU em aQ W[dc)],D=E;
aH aq={E};bK(o(aq)<36&&!cD[D]c7){D=cD[D][b4(o(cD[D]))];aq.a1(D);}D=E;bK(o(aq)<36&&!cO[D]c7){D=cO[D][b4(o(cO[D]))];aq.a1(D);}bk o(aq);B(M<3)y;A z=J,x=1;aG(Y,aq){z=i(z,bJ[Y]);x=e(x,bJ[Y]);}A Q=bV M+30000/(fM),F=e(1,z-e(0,Q-(x-z+1))/2),N=bV F+Q-1);F=e(1,N-Q+1);
mu(dF));aG(Y,aq)B(bJ[Y]>=F&&bJ[Y]<=N)fT[bJ[Y]]=1;mC(d1 p af()<l){bk i(24,e(6,J/20)),Q=bV M+28000/(fM),F=Q>=J?1:dc-Q+1),N=bV F+Q-1);gP O;O.es(dF);fE O.bW(ad(W[cI,ba,c)+ad(ba,eD,c)+aE.k1()*e(1e-4,hI*0.5),G);A G=i(M,o(O)/2);B(G>=2){ez(O,G);mu(dF));gb fT[O[fI]=1;
mC(d1;}}S dJ;bD ny(bQ,cH,eB rj bc){A Q=dF;B(Q<8||Q>180||fs s B(!ag){fE B(aA[dE]>F||a6[dE]<N s ac f;f dd fE aQ dE;B(f fG s f.g2(cN[E]cJ;}}aH b1(P.W+F,P.W+N+1),b2 t lU(b1,c,rj,b2,l,P.cw,P.dC)s ay ap aS;cR(ap,P.W);g(C,Q)ap[F+C]=b2[C];hO B(!d9(ap,fw s e6&&!jC(ar,hL s P.dk(ap);
e9 aN}bH aH h1(n bQ,H c,A q1 w J<2)S{};gP O;O.es(J-1);bo(G,1,J)B(!(eO[dE]&&eO[P.eD]))O.bW(ad(dE,P.eD,c),G);B(O c7)bo(G,1,J)O.bW(ad(dE,P.eD,c),G);A fm=i(q1,o(O));ez(O,fm,m);aH b;b.es(fm);g(C,fm)b.a1(O[fI);S b;}dB qZ{fx&K;H c,mW;A cu[7]={},rT=0;V et(A aC,H jL){
A i3=A(min_element(cu,cu+aC)-cu);A F=cu[i3];T oX=cg[F],bG=0;A oe[7],o5[7];bo(C,1,aC){A Y=cu[(i3+1)%aC],a2=J;g(X,aC)B(cu[X]>Y&&cu[X]<a2){a2=cu[X];i3=X p a2==J s oe[C]=Y;o5[C]=a2;bG+=(oX-cg[Y])*(eF[a2]-eF[Y]);oX+=cg[a2]-cg[Y]p jL<=a9*bG||K.di+bG>a3 s gt Z;cR(Z b8,K.W);
bo(C,1,aC)aU(X,oe[C]+1,o5[C])Z[++F]=K.W[X]t eW(Z b8)s K.dk(Z b8);c=d4(K.eo);aN bD oN(A aC,H jL w(++rT&511)==0 da>=mW)aN A G=cu[aC-1],E=K.ba;jL-=ad(E,K.eD,c);B(aC>=5&&(aC&1)){H f=jL+ad(E,K.W[cu[0]+1],c);B(f>0.0&&et(aC,f))aN}B(aC>=7 s g(C,i(aC<3?12:5,bs[E])){
A O=dq[E][C],N=K.bJ[O]-1 t N||find(cu,cu+aC,N)!=cu+aC)y;H dM=jL+ad(E,O,c);B(dM<0)y;cu[aC]=N;B(oN(aC+1,dM))aN}e7}bI rM(){a8(A G:h1(K,c,160)w af()>=mW)S;cu[0]=G;oN(1,0.0 an};bH V qp(bQ,H&c,V go,eJ)n0 s fv=P.W;r l9=bR){e9 db aN};T aj;hN,N,D,eh)ch>N?(D<=a6[b3]):(D>=aA[aW])){
jT(P,eh,aj)kq iP){kv S l9();aR go&&N>F&&(D>N?(D<=a6[aW]):(D>=aA[b3]))){qK(P,F,N,D,aj)kq P.q3(F,N,D)){P.qf(F,N,D,aj);S l9();aR go&&D>N+1&&N>F){T k,j,G;P.jY(ee;P.jY(N+1,D,k,j,G);bA+=k;cL+=j;bG+=G;ep(cw,b3,cw,aW,bA,cL);ep(aW,W[D],b3,dC,bA,cL);ep(dC,my,bA,cL)kq P.kI(d1&&P.kI(N+1,D)){
gH(P.W+F,P.W+N+1);gH(P.W+N+1,P.W+D+1);P.g5(aj,F,D);P.kR();S l9(an e7 bD rN(bQ bc,A aw=18 w J<4 s kn,go=(dZ>0.35);B(go)P.kR();H db r ct=h1(P,c,16);r fV=bR eJ){S qp(P,c,go,F,N,D);};r cT=bu z,A x,V hJ)aQ W[z],O=W[x];g(X,i(aw,ci[E])){A Z=bJ[dw[E]bw;B(fV(dg,Z>x?Z:Z+1))aN}
g(X,i(aw,bs[O])){A Z=bJ[dq[O]bw;B(fV(dg,Z<z?Z:Z-1))aN}B(hJ){aG(D,ct)B(fV(dg,D>x?D:D+1))aN B(fV(dg,1)||fV(dg,J))aN}e7};km{A Y=aW;g(C,i(aw,bs[Y]))pN aB=cT(F+1,M-1,m);be B(M<F&&C<i(aw,8)){aG(D,ct)B(!aB&&D>=M&&D<F)aB=fV(M,D,F)t aB&&M>1)l0(aw,bs[W[M-1]])&&!aB;
++X){A Z=bJ[dq[W[M-1]]bw-1 pR p!aB&&F<J)l0(aw,ci[W[F+1]])&&!aB;++X){A Z=bJ[dw[W[F+1]]bw pR;aR aB){bv;bl}}eg i(o(ct),18)bU em cU=ct[d];B(F<1||F>=J)y;A Y=aW;g(C,i(8,bs[Y]))pN{a8(A D=M;D<=J pQ bj D=1;D<=F pQ;bT M<F)a8(A Z=M;Z<F&&!aB;++Z)aB=fV(M,Z,F);B(aB){bv;
bl}}a8(A N=2;N<=J d0 N){A O=b3;g(C,i(aw,ci[O]))ed[dw[O]ak;B(M<N-1&&cT(M+1,N-1,h)){bv;bl}}S dJ d2 qJ(n bQ,eJ,A Z[3],A au[3],T&bA,T&cL,T&bG){eE=F;cx=N;eG=D;au[0]=P.W[D];au[1]=P.aW;au[2]=P.b3;B(pI])p cx>eG){bY(cx,eG);bY(au[1],au[2])p pI]);}r kT=bu C){
S C==eE?au[0]:(C==cx?au[1]:(C==eG?au[2]:P.W aa);};A az[6]={eE-1,eE,cx-1,cx,eG-1,eG};A cp=(A)(unique(az,az+6)-az);bA=cL=0;g(d,cp){A G=az[d];bA+=bL[kT(G)][kT(G+1)]-bL[dE][P.eD];cL+=bh[kT(G)][kT(G+1)]-bh[dE][P.eD];}
T e2=P.bx[cx-1]-P.bx[eE],eQ=P.cj[cx-1]-P.cj[eE],h8=P.bx[eG-1]-P.bx[cx],bq=P.cj[eG-1]-P.cj[cx];r nM=bu qu,A mo,A mp){S am[qu]*(eQ+bq+aY[mo]+aY[mp])+am[mo]*(bq+aY[mp])+aY[mo]*e2+aY[mp]*(e2+h8);};
bG=nM(au[0],au[1],au[2])-nM(P.W[eE],P.W[cx],P.W[eG])b7 V ql(n bQ,n A Z[3],n A au[3]w!ca)aN r dA=bu a){S a==au[0]?eE:(a==au[1]?cx:(a==au[2]?eG:P.cy));};g(d,3){aG(a,cO[au[d]])B(dA(a)<=Z[d]s aG(a,cD[au[d]])B(dA(a)>=Z[d]s}aN bD rO(bQ bc,A aw=14 w J<3 s kn;H db a8(A F=1;
F<=J d0 F){A ic=aW;B(eO[ic])y;g(pu,i(aw,ci[ic])){A N=bJ[dw[ic][pu]]+1;B(N<1||N>J||N==F||N<aA[ic]||N>a6[ic])y;A hJ=b3;B(eO[hJ])y;g(pv,i(aw,ci[hJ])){A D=bJ[dw[hJ][pv]]+1 ch<1||D>J||D==F||D==N||D<aA[hJ]||D>a6[hJ])y;A fD=W[D];B(F<aA[fD]||F>a6[fD]||eO[fD])y;A Z[3],au[3];
T aj;qJ(P,F,N,D,Z,au,aj)kq ql(P,Z,au)){P.W[eE]=au[0];P.W[cx]=au[1];P.W[eG]=au[2];P.g5(aj,eE,eG);e9 db bv;goto rl;}}}rl:;}S dJ;bD hk(bQ,V aK bc,V e0=h){kn;H db r iH=bR){e6){e9 db}};r kE=bR hM)->V{B(aK)S bG<0;B(at+bG>a3 s S at>a3||nB(P,aj,c);}bj bM=0;bM<4 d0 bM){
V f6=h;A rh=(aK||e0)?i(J-1,20):i(J-1,6)bj F=1;F<=J d0 F)aQ aW t jR){pF=0,aV=0;H av eA;r ia=bu D w D<1||D>J||D==F||D<aP||D>aI)S;hN,F,ko t kE(aj))S;H K=c*bA hP cL-a9*bG;B(K>av&&iP){av=K;hc=Y;jW=a2;jX=bf;c3=bA;dP=cL;aV=bG;}};g(C,ci[E])ed[dw[E]ak;ia(M<F?M+1:M);
}g(C,bs[E])ed[dq[E]ak;ia(M>F?M-1:M)p hc>0){P.l6(hc,jW,jX,c3,dP,aV);iH();f6=bv;y;}}a8(A cn=(aK||e0?1:2);cn<=rh&&F+cn-1<=J;++cn){A N=F+cn-1,O=b3;V by=h;r kX=bu D)->V n0||(D>N?D>fN:D<aP)s hN,N,ko t kE(aj)||!iP s kv iH();aN};B(aK||e0){A b2=(J>250&&cn>5)?2:1,gC=bV fN),il=e(1,aP);
bo(G,F,N)gC=i(gC,a6[ba]+N-G);aU(G,N+1,gC)B(G-cn<aA[ba]){gC=G-1;bl a8(A D=N+1;D<=gC&&!by;D+=b2)by=kX(D);aU(G,F+1,N)il=e(il,aA[ba]-(G-F));fe(G,F-1,il)B(G+cn>a6[ba]){il=G+1;bl a8(A D=F-1;D>=il&&!by;D-=b2)by=kX(D)cK{ce<i(ci[E],24)&&!by;++C)ed[dw[E]ak;by=kX(M>N?M:fM;
}ce<i(bs[O],24)&&!by;++C)ed[dq[O]ak;by=kX(M<F?M:M-1);aR by){f6=bv;bl}}km aQ aW,im=bV aI);aU(N,F+1,im)B(aA[b3]<=F){T aj;l7(P,ee;B(kE(aj)&&P.lY(d1){P.lM(ee;iH();f6=bv;E=aW;im=bV aI)fP!jR&&(!dz||e0||kJ<=0)c9 V aB=rN(P,l,dz?10:(e0?20:14));B(aB){f6=bv;iH();}kJ=aB?0:2;
bT kJ>0)--kJ;B((dZ>0.45||aK||e0||kL<=0)c9 P.kR();V aB=h;r lv=bR cH w N<=F+1||N>a6[aW]||F<aA[b3]s T aj;ng(P,ee;B(kE(aj)&&P.kI(d1){P.nx(ee;P.kR();iH();aB=f6=bv;aN}e7}t aK&&dZ>0.45){km aQ aW;g(C,i(24,bs[E]))ed[dq[E]ak;B(M>F+1&&lv(F+1,M))aL;
B(M<F-1&&lv(M+1,F))bl aR!aB||e0||aK)km aU(N,F+2,J){B(N>a6[aW])aL;lv(d1;}kL=aB?0:5;bT kL>0)--kL t jR&&(dz||mR||e0||kK<=0)c9 V aB=rO(P,l,(dz||mR)?16:10);B(aB){f6=bv;iH();}kK=aB?0:5;bT kK>0)--kK t f6)bl S dJ;bD q2(bQ,H&c mw B(ag){ah n A rP[]={2,3,4,6,8};eg(cr?22:10)bU em{
A b2=bF bV 22),bV cr?160:95)),F;B(ao&&d<6&&J>=30){A aw=rP[b4(5)],rg=bF 1,aw-1)*J/aw;F=d8(rg-b2/2+bF-8,8),1,J-b2+1)cK F=dc-b2+1);H fi=(ao&&(d&1))?(d%4==1?0.35:1.5)bP;B(ny(P,F,F+b2-1,c,fi,l)){bv;db}dI{ds jh bj K=1;K<=J;){ac f{};A j=K;bK(j<=J&&!f.dh(P.W[j])&&!eO[P.W[j]]){
f.g2(cN[P.W[j]]cJ;++j p j-1>=K+1)jh.bW(K,j-1);K=(j==K)?K+1:j;}eg i(o(jh),cr?16:6)bU em{r[F,N]=jh[b4(o(jh))];B(dF<8)y;B(dF>100){F=bF F,N-80);N=F+80;}H fi=ao?(d%3==0?0.0:(d%3==1?0.35:1.2))bP;B(ny(P,F,N,c,fi,l)){bv;db}}}S dJ;
bD rW(bQ,V aK,H&c mw r cT=bR n ds&a5 w af()<l&&rU(P,a5,c,aK,l)){bv;db}};B(J>=3 c9 A aJ=bV cr?12:10),jg=e(2,aJ/2);ds a5 bj F=1;F<=J-aJ+1 bU;F+=jg){a5 ae bo(G,F,F+aJ)a5 .bW(G,G);cT(a5)p J>aJ){a5 ae aU(G,J-aJ+1,J)a5 .bW(G,G);cT(a5);aR J>12 c9 cT(lq(P,1,J,cr?13:12,c,aK,aE,0));
cT(lq(P,1,J,12,c,aK,aE,1));r gL=h1(P,c,24);eg i(o(gL),cr?10:4)bU em{aH ax={gL[d]};A rS=ag?J:i(120,e(20,fW/2))bj X=0;X<o(ax)&&o(ax)<12;++X){g(f,2)aQ P.W[ax[X]+f],count=f?ci[E]:bs[E];g(C,i(count,10)){bk f?P.bJ[dw[E]ak:P.bJ[dq[E]ak-1;
B(M&&M<J&&abs(M-gL[d])<=rS&&find(d6(ax),M)==ax fq{ax.a1(M);bl}aR o(ax)<4)y;e5(d6(ax));cT(od(ax.front()+1,ax.back(),ax));}eg(cr?16:8)bU em{A b2=bF bV 18),J),F=dc-b2+1);cT(lq(P,F,F+b2-1,cr?bF 11,13):11,c,aK,aE,d%4)an S dJ;
bD j3(bQ,V aK mw H db B(!jR&&J>=6 bU w rV(P,c,i(l,af()+(hQ)*0.55),aE,cr))bv;B((ag||fW>=60)bU&&q2(P,c,i(l,af()+(hQ)*0.45),aE,cr))bv p rW(P,aK,c,l,aE,cr))bv;S dJ;aX ob(bQ bc,dp&aE){ay ab aS,ea[q];cR(ab,P.W);r nh=bu&g8,A&eR,T&D){g8=eR=0;T k,j;cv cU=ab[G];ea[F]=G;
g8+=e(0,aA[F]-G)+e(0,G-a6[F]);}bE n5 ea[E]>=ea[O])++eR;kS(ab,ar);};A g8,eR;T D;nh(g8,eR,D);r jJ=bu C,A M,T Y){S(Y>a3?(Y-a3)*a9*100.0 bP)+C*5.0+M*20.0;};H bn=jJ(g8,eR,D),cT=af()bj C=0;!aM;++C w(C&255)==0 da>=l)aL;H f1=2.0*pow(2.5e-4,i(c8(af()-cT)/e(1e-4,l-cT)));
A F=dc),N=dc);B((g8||eR)&&b4(4)){eg 8&&F>=aA[ab[F]]&&F<=a6[ab[F]]em{A G=dc);B(G<aA[ab[G]]||G>a6[ab[G]])F=G;}N=d8(bF aA[ab[F]],a6[ab[F]]),1,J)p F==N)y;bY(ab[F],ab[N]);A cF,dA;T b5;nh(cF,dA,b5);H dQ=jJ(cF,dA,b5);B(dQ<=bn||aE.rL()*f1<bn-dQ){g8=cF;eR=dA;D=b5;
bn=dQ t g8&&!eR&&cz&&eW(ab)){P.dk(ab);S;dI bY(ab[F],ab[N]);}aX mD(bQ bc,dp&aE,H kW=c8 H hH=c8 V aK=h){H cT=af(),lg=l-cT;B(lg<=0.002||J<=2)S;fv=P.W,*bJ=P.bJ;r jz=bu E){S bJ[dw[E][aE.p1(ci[E])]];};r gG=bu E){S bJ[dq[E][aE.p1(bs[E])]];};H f2,k8;B(aK){f2=e(c8 0.02*a3/e(1,J));
k8=1e-4 cK{H dV=e(hI*0.55,kk*0.7),hw=hx(hL;cP dM;eg 350&&dM bC<180 em cU=dc),E=aW,D;B(ci[E]&&(d&1)){D=jz(E)ch<F)++D;bT bs[E]){D=gG(E)ch>F)--D cK D=bF aP,aI)ch==F||D<aP||D>aI)y;hN,F,ko;H hv=hx(dH+bA,P.dK+cL,at+bG)-hw;B(hv<-1e-9&&hv>-0.2)dM.a1(-hv)p dM bC>=16){
A Z=o(dM)/2;ip(dM fJ,dM fJ+Z,dM fq;dV=dM[Z]*0.55;}dV=d8(dV,8e-5,0.04);f2=dV*kW*0.68;k8=i(f2*0.4,e(1.5e-7,dV*0.035*hH));}H hf=at>a3?8.0+2.0*fB:1.0+fB,fh=b9 mS=0.0;r oZ=bR){T Z=eL+dH;fh=Z>0?log((H)Z):-30.0;mS=Z>0?1.0/Z bP;};oZ();r g0=bR gV)->H{B(aK)S-(H)D;
H Y=(k-dH)*mS,gA=(mS>0.0&&eN(Y)<0.04)?(fh+Y*(1.0-Y*(0.5-Y/3.0))):gh>0?log((H)gh)):-30.0);S gA-a9*D hP j-(D>a3?hf*(D-a3)*a9 bP);};H kM=g0(hL,f1=f2,gC=log(k8/f2),lF=0.0;A er=0,kb=0,ls=0;V kY=aK||lg<=1.0;T aV=at;ay ck aS;B(aK)cR(ck,W);ah H ik[1025];
B(ik[1]==0.0)eM(Z,1024)ik[Z]=log(Z/1024.0);r ll=bR hM)->V{H f=g0(dH+bA,P.dK+cL,at+bG)-kM;B(f>=0.0)aN B(f<-12.0*f1 s aO Y=aE.iG();A Z=(A)(Y>>54);H a4=(Y&0xFFFFFFFFULL)*2.3283064365386963e-10;S(Z?ik[Z]+a4*(ik[Z+1]-ik[Z]):log((a4+1e-12)/1024.0))*f1<f;};r lf=bR w!kY)++ls;
B(aK){kM=-(H)at;B(at<aV){aV=at;cR(ck,W);dI{oZ();kM=g0(hL;}e9};r iF=bR eJ)n0||(D>N?D>a6[b3]:D<aA[aW]))S;hN,N,ko;B(ll(aj)&&iP){kv lf(an;V fD=!jR;A eZ=350,dv=gr>=e(3,J/25)?600:900,jE=960,nN=jE+(dZ>0.65?240:(dZ>0.35?80:0));A qt=nN+(fD&&!dz?330:0);T g1=dH;A fC=o(j7);
r m1=bR){S pO);};r nY=bu E,A&z,A&x){z=aP;x=aI;B(ca){aG(a,cD[E])z=e(z,cy+1);kw x=i(x,cy-1 an;aH ct=fD?h1(P,d4(dH),44):aH{};a8(aO C=0;;++C w!kY)++kb;B(aK&&at<=a3)aL t aK&&(C&63)==0){lF+=at>a3;++er p(C&4095)==0){H eu=af();B(eu>=l)aL;
H cC=(eu-cT)/lg t kY&&kb>=16384 w cC<0.08&&ls<kb*0.06&&f2<0.04){f2=i(0.04,f2*1.65);gC=log(k8/f2)cK kY=m;kb=ls=0;}f1=f2*exp(gC*cC)t aK&&er>0){H dL=lF/er;lF=0.0;er=0;B(cC>0.88?(dL>0.0||at>a3):dL>0.3)hf=i(1e6,hf*(cC>0.88?1.6:1.25));be B(dL<0.08&&at>=bg(0.97))hf=e(0.25,hf*0.85);
kM=g0(hL p fD&&(C&16383)==0)ct=h1(P,d4(dH),44)t aK&&(C&65535)==0&&llabs(dH-g1)>e(5000LL,(eL+g1)/25)){g1=dH;hj(d4(dH)an A Q=b4(qt);B(Q<eZ)cU=m1(),E=aW,dg,D;nY(E,dg);B(z>=x)y;B ms[E])){B mx[E]){D=jz(E)ch<F)++D cK{D=gG(E)ch>F)--D p D<z||D>x)D=bF dg)cK{A f=b4(2)?J:bV e(8,fW/2));
D=bF e(z,F-f),i(x,F+f));}iF(F,F,D);bT Q<dv)cU,N,D=-1,b=b4(100),K=o(ct)t ag&&!aK&&b>=48){A aB=bF 2,bV 4<<b4(4))),M=dc-aB+1);iF(M,bF M,M+aB-2),M+aB-1);y;bT fD&&K&&b<28){A G=ct[b4(i(K,18))],Y=ba t bs[Y])y;bk gG(Y);B(M>G+1){F=G+1;N=M-1;bT M<G){A Z=K>=2&&!b4(2)?ct[b4(K)]:bF M,G-1);
F=M;N=(Z>=M&&Z<G)?Z:bF M,G-1);D=G cK y;bT K>=3&&b<60){fO b4(100)<70?i(K,18):K,Y=ct[b4(v)],a2=ct[b4(v)];B(Y==a2)y;B(Y>a2)bY(Y,a2);F=Y+1;N=a2 cK{A Y=b4(100),v=bF 2,e(2,i(J-1,Y<45?5:(Y<78?20:e(2,J/3)))));F=dc-v+1);N=F+v-1;}A E=aW,O=b3 ch<1){B ms[O])){B mx[O]){
bk jz(E);D=M>N?M:M+1 cK{bk gG(O);D=M<F?M:M-1;dI D=(K&&!b4(2))?ct[b4(K)]:bF aP,fN);}iF(F,N,D);bT Q<jE)cU=m1(),E=aW,dg;nY(E,dg);B(z>=x)y;A N=(!b4(5)&&F<x)?F+1:(ms[E]))?(mx[E])?jz(E)+1:gG(E)-1):bF dg));B(N<z||N>x||N==F)y;B(F>N)bY(d1;B(N>a6[aW]||F<aA[b3])y;T aj;
l7(P,ee;B(ll(aj)&&P.lY(d1){P.lM(ee;lf();}bT Q<nN)cU=m1();B(F>=J)y;fO bV a6[aW]);B(v<=F)y;A N=(fD&&dZ>0.45&&b4(100)<70&&F>1&&bs[cw])?gG(cw):bF F+1,b4(2)?i(v,F+e(4,i(60,fW))):v);B(N<=F||N>v||F<aA[b3])y;T aj;ng(P,ee;B(ll(aj)&&P.kI(d1){P.nx(ee;lf();dI{A Y=dc-1)t bs[W[Y]])y;
A a2=gG(W[Y])-1;B(a2==Y||!a2||!bs[W[a2]])y;A bf=gG(W[a2])-1;B(Y<a2 w bf>a2)iF(Y+1,a2,bf);be B(bf<Y)iF(bf+1,Y,a2);bT a2<bf&&bf<Y)iF(a2+1,bf,Y);aR aK w at>aV)P.dk(ck);bT aM&&dU>=bg(0.94))fB=d8(0.5*fB+0.5*hf,b9 200.0);be fB*=0.5;aX rJ(bQ bc,dp&aE){e6)S;hk(P,m,eq(l,0.14),m);
e6)S;j3(P,m,eq(l,0.14),aE,m);e6)S;mD(P,l,aE,c8 c8 m);e6){e9 S p af()<l)hk(P,m,l,m);aX rv(bQ,dp&aE,A lr w J<8||lr<=0)S;B(ag&&dZ>0.5&&J>=16&&b4(3)!=0){A eQ=bF 2,J/3),bq=bF eQ+2,2*J/3),ox=bF bq+2,J-2);ay a7 aS;ku;A Z=1;
eM(G,eQ)l3 aU(G,ox+1,J)l3 aU(G,bq+1,ox)l3 aU(G,eQ+1,bq)l3 T dM,dQ,b5;V a0;d9(a7,dM,dQ,b5,a0);B(a0&&b5<=bg(1.04)){P.dk(a7);e9 S;}}A lL=0,fC=o(j7);T oj=bg(1.04);eg lr*14&&lL<lr em{T aj t dz&&!b4(2)){A g9=bF 1,i(e(1,J/6),30)),F=dc-g9+1),N=F+g9-1,D=bF aA[P.aW],a6[P.b3])ch>=F&&D<=N)y;
hN,N,D,eh);B(iP){jT(P,eh,aj);B(at+bG<=oj){kv e9++lL;}dI cU=pO-1);A E=P.aW,x=bV aI);B(ca)kw B(P.cy-1<x)x=P.cy-1;B(F>=J||eO[E]||x<=F)y;A N=bF F+1,x);B(eO[P.b3])y;B(P.lY(d1){l7(P,ee;B(at+bG<=oj){P.lM(ee;e9++lL;}}}}aX hh(fv){ah char cE[1<<16];char*M=cE;cv{B(G>1)*M++ =' ';
A O=ba+1,iZ=0;char d[8];bK(O){d[iZ++]=(char)('0'+O%10);O/=10;}bK(iZ)*M++ =d[--iZ];}*M++ ='\n';fwrite(cE,1,(iC)(M-cE),stdout);}dB gi{gt W;n3 a0=h,f5=h;bb ax=-1;A cd=0;};dB nn{H f3,q7;};dB nm{H f3;n A*rk;};H nf hU,A,bI*M){A Q=*(n A*)M;
S Q==0?-(H)aI*1e6-ga:Q==1?(H)aP*1e6+ga:Q==2?-(H)ga:Q==3?(H)ga:Q==4?-(H)gs[E]:(H)gs[E];}H qG hU cC,A G,bI*M){n r&D=*(n nn*)M;S(cC<J?ad(cC,E,D.f3)bP)-D.q7*0.002*gs[E]/J+(aI-G<5?1e-4/e(1,aI-G+1)bP);}H qE hU cC,A,bI*M){n r&D=*(n nm*)M;
S((cC<J&&D.rk[cC]==E)?10.0 bP)+(cC<J?ad(cC,E,D.f3)bP)-0.0004*(ao?(H)gs[E]:0.5*(aP+aI))/J;}H qH hU,A,bI*M){S-gs[E]+((dp*)M)->k1()*100.0;aX l5(fo,n A*F,A cd){gi K;cR(K.W b8,F);K.cd=cd;d9(K.W b8,kx,K.a0)t K.a0)S;K.f5=K.cz;B(K.f5){K.ax=dy(kx);kd(K.W b8,kx);}
aD.a1(cf(K))b7 V q5(n gi&F,n gi&N){S F.f5!=N.f5?F.f5>N.f5:(F.f5?F.ax>N.ax:F.D<N.D);aX lp(fo){bo(C,1,o(aD)){gi G=cf(aD aa;A X=C;bK(X>0&&q5(G,aD[X-1])){aD[X]=cf(aD[X-1]);--X;}aD[X]=cf(G);}aX oP(fo,n A*a7,eB l,A cd,A fc,V qS){hO d9(a7,fw;B(a0){gX,cd);S;}ay ap aS,bM[q],dA[q];
B(ca){H b0=ao?(qS?a9*3.0:a9)bP;g(f,2){cR(ap,a7);cv bM[ap[G]]=G;A K=f?-1:1;bO aQ eV[f?J-1-C:C],Q=f?J+1:0,M=bM[E];aG(a,(f?cO[E]:cD[E]))Q=f?i(Q,bM[a]):e(Q,bM[a]);B(f?(M>Q):(M<Q)){A N=Q,b=f?e(1,aP):bV aI);H av eA;T hm=0,eU=0 bj Z=M+K;f?(Z>=b):(Z<=b);Z+=K){A a=ap[Z];
hm+=am[a];eU+=aY[a];B(f?(Z<=Q):(Z>=Q)){A Y=f?ap[Z-1]:a,a2=f?a:ap[Z+1];T bG=f?(aZ*eU-as*hm):(as*hm-aZ*eU);H br=ad(Y,E,c)+ad(E,a2,c)-ad(Y,a2,c)-b0*bG;B(br>av){av=br;N=Z;}}}a8(A G=M;G!=N;G+=K){ap[G]=ap[G+K];bM[ap[G]]=G;}ap[N]=E;bM[E]=N;}}d9(ap,fw;B(a0 w D>a3&&ao)k4(ap);
l5(aD,ap,cd)fP fc>0){fill(dA,dA+J,-1);bo(G,1,J)B(!eX[a7[G]][a7[G+1]])dA[a7[G]]=a7[G+1];nm hr{c,dA};B(jD(ap,m,qE,&hr,fc,l))l5(aD,ap,cd an bH T mB(fo,n aH&fU,H c,A cd bc,cP*rr fL,cP*rs fL w fs)S-1;aH jx t lU(fU,c,b9 jx,l,-1,-1,rr,rs))S-1;T k=0;ce+1<J;++C)k+=bL[jx ak[jx[dG];
ay a7 aS;ku;bO a7[dG=jx[C];B(ag){lR(a7);gX,cd);B(dZ>0.7){gH(a7+1,a7+J+1);lR(a7);gX,cd+100);dI oP(aD,a7,c,l,cd,40,h);S k;aX pk(fo,n cs&hz,eB l,A cd,H fi w fs)S;ay a7 aS;ku;bk 1;fp k:hz){aH K;A j=M>1?a7[M-1]:-1;B(o(k)<=1||!lU(k,c,fi,K,l,j,-1))K=k;
aG(E,K)a7[M++]=E p M==J+1)oP(aD,a7,c,l,cd,(!gF||!ca)?32:0,m);aX p0(fo,eB l,n cP&c4,n cP&cl){V nG=(o(c4)>=J&&o(cl)>=J);ah V dL[q];A mg fQ{dL[C]=((aY[C]*lu+am[C]*kc)*a9<0.02);mg+=dL[C];}cP o0=c4,o1=cl;r k5=bR cs gw,H b0,A cd,H fi,V qo=h w!nG||gw bC<2||fs)S;
ay hp[q];T d7[32],cX[32],bx[32],eU[32];H h3[32],i2[32],e2[32],h8[32]bj c5=0;c5<4 d0 c5){A bp=o(gw);B(bp<2||bp>32)aL;g(D,bp){d7[D]=cX[D]=0;aG(E,gw[D]){hp[E]=D;d7[D]+=aZ;cX[D]+=as;}}bx[0]=eU[bp-1]=0;bo(D,1,bp)bx[D]=bx[D-1]+d7[D-1];fe(D,bp-2,0)eU[D]=eU[D+1]+cX[D+1];
V jd=(c5==0&&mg>0&&mg<J/2);cs oq(bp);A by=0;bE{g(D,bp)h3[D]=i2[D]=e2[D]=h8[D]eA;gZ B(O!=E&&(!jd||!dL[O])){A D=hp[O];H gz=ad(O,E,c)+o0[O],kj=ad(E,O,c)+o1[O];B(gz>h3[D]){i2[D]=h3[D];h3[D]=gz;bT gz>i2[D])i2[D]=gz;B(kj>e2[D]){h8[D]=e2[D];e2[D]=kj;bT kj>h8[D])h8[D]=kj;
}A aV=hp[E];H av eA;g(D,bp)B(h3[D]>-1e29){T ro=d7[D]-(hp[E]==D?aZ:0),W=cX[D]-(hp[E]==D?as:0);H qd=(qo&&i2[D]>-1e29)?(0.5*(h3[D]+i2[D]+e2[D]+h8[D])):(h3[D]+e2[D]);H br=qd-b0*a9*(as*(bx[D]+(ro>>1))+aZ*(eU[D]+(W>>1)));B(br>av){av=br;aV=D;}}by+=(aV!=hp[E]);oq[aV]fH}
gw ae a8(r&k:oq)B(!k c7)gw.a1(cf(k))t by)aL p gw bC>=2)hW gw,c,l,cd,fi);};cs a5;ce<J;){A X=C+1;bK(X<J&&am[bX ak*aY[bX bw==am[bX bw*aY[bX ak)++X;a5 .bW(bX+C,bX+X);C=X p a5 bC>=2&&a5 bC<=32){hW a5,c,l,31,0.0);B(a5 bC<=16 w nG c9 A K=J+1;cP Q(K*K,0.0),ht,hu;
aH b;bO{Q[C*K+C]=1e18;hY B(C!=X)Q[X*K+C]=-ad(C,X,c);}Q[J*K+J]=1e18;B(ji(K,K,Q,b,l,&ht,&hu))bO{o0[iL c4[C]+hu aa;o1[iL cl[C]+ht aa;}}k5(a5,c8 30,b9 h);k5(a5,c8 130,b9 m an a8(A aw:{2,3,4,6,8,12,16})B(aw*3<=J c9 cs c3;g(C,aw)c3 .bW(bX+C*J/aw,bX+(C+1)*J/aw);
hW c3,c,l,32+aw,0.25);B(aw<=3 bU)hW c3,c,l,160+aw,1.8);B((aw==2&&iW<bg(0.75))||(aw>=3&&aw<=8)){k5(c3,c8 140+aw,0.35,h);B(aw<=6)k5(c3,2.2,150+aw,0.6,h)p aw==8)a8(A a4=0;a4<3 d0 a4){H dW=(a4==0?0.005:(a4==1?0.02:0.06))*a3;cs g3;ce<J;){aH k;T nD=0,nE=0,hD=0;
bK(C<J)aQ bX[C];T gT=aZ*nE-as*nD t k c7&&hD+gT>dW)aL;hD+=gT;nD+=aZ;nE+=as;k fH++C;}g3 .a1(cf(k))p g3 bC>=2&&g3 bC<=40)hW g3,c,l,170+a4,0.4 an aX rw(fo,H&c bc){aH fU(J);iota(d6(fU),0);cP c4,cl,kZ,ka;T h0=mB(aD,fU,c,20,l,&c4,&cl);B(h0>=0&&c*(eL+h0)<0.94 c9 H z=c,x=i(c*25.0,d4(h0));
bb c1=aM?cQ:-1.0L;ce<(ag?7:4)&&x>z*(ag?1.015:1.05)bU;++C){H Q=iN;T k=mB(aD,fU,Q,29,l,&kZ,&ka);B(k<0)aL;(Q*gh)<1.0?z:x)=Q eI&&cQ>c1){c1=cQ;c4=kZ;cl=ka;}}c=iN;B(ag bU&&mB(aD,fU,c,29,l,&kZ,&ka)>=0){c4=cf(kZ);cl=cf(ka);
aR ag&&ao&&J>=20)p0(aD,c,l,c4,cl)t ag c9 r ia=bR n cs&hz,A kW w hz bC<2||fs)S;bk 1,cc=0;fp k:hz){A K=o(k),x=M+K-1;cc=e(cc,K);aG(E,k)B(aP>x||aI<M)S;M=x+1 p M!=J+1||cc<4)S;hW hz,c,l,kW,ao?0.25 bP);B(ao&&cc>=24 c9 cs a5;V b2=h;fp k:hz){A K=o(k);V mP=(K>=24);
B(mP&&ca){ac f{};aG(E,k)f.g2(cN[E]cJ;aG(E,k)B(f fG){mP=h;aL;aR!mP){a5 .a1(k);y;}b2=m;r F=k;e5(F b8,F b8+K,iA);a5 .bW(F fJ,F fJ+K/2);a5 .bW(F fJ+K/2,F fq p b2)hW a5,c,l,kW+2,0.35 an;A nH=0 t gF){ay f4 aS,cB aS;dO(f4 eH(A)fK;dO(cB eH(A)fK;bO{++f4[aA ak;++cB[a6 ak;
}cv{f4[G]+=f4[cI;cB[G]+=cB[cI;}cs ih;A eR=0;cv B(f4[G]==G&&cB[G]==G){aH N;bO B(aA[C]>eR&&a6[C]<=G)N.a1(C);ih.a1(cf(N));eR=G p ih bC>=2&&ih bC<=40){nH=o(ih);ia(ih,50);aR ca c9 A Q=l1 g7,g7+J);B(Q>=1&&Q<=30&&Q+1!=nH){cs fh(Q+1);bO fh[g7 ak.a1(C);ia(fh,56);
aR ao&&J>=20&&gu<=J&&gF&&!cb bU)p0(aD,c,eq(l,0.22),c4,cl an V he(n A*hC,n A*i7,H c);bH bI rx(fo,H c,V c5,dp&aE){ay a7 aS,eY aS;H l=dD*0.56,eP<=64?i(0.95,d5*0.25):i(1.32,d5*0.34));V qC=(!ag&&(c5||(ao&&eP<=64)))||(ag&&c5&&ao);B(qC c9 H ck=aM?ek:c,mV=0.02;n3 kg=h;
A qk=e(512,24000000/e(1,J*36));r ha=bR H gR,H b0,A qj,V h2,A qm,H rd,A qe,V fZ,A*ow fL w fs s V E=h;H nb=0.0 t lD(gR,2.0e-6,b0,i(qj,qk),h2,a7,ar,l,&E,rd,qe,fZ,&nb)s mV=e(0.008,nb)ch>a3&&ao){k4(a7);V a0;d9(a7,fw;}gX,qm);kg=E;B(ow)cR(ow,a7);aN};B(eP<=64){
A gl=d8(450000/e(1,J*e(8,eP)),220,900);H mZ=(c5&&ao)?0.5 bP,me=ao?a9 bP;A jB=c5?2:0;r kB=bR H F){S c5?F bP;};V ev=ha(kB(ck),me,gl,m,70,mZ,c5?1:0,h,eY);H gp=mV eI)ck=ek;A fY=gl t kg c9 fY=d8((A)(gl*((hQ)*0.45/gp)),gl+120,eP<=40?18000:4000);
ev=ha(kB(ck),me,fY,m,71,mZ,jB,h,eY)||ev eI)ck=ek p ev&&kg&&cz c9 H kC=d4(k);V pt=(a3==eb);ce<(c5?3:1)bU;++C w!ha(kB(kC),a9,e(3000,fY),pt,73+C,b9 0,h)||!kg||D>a3)aL t c5){hi=m;bl H cM=d4(k);B(eN(cM-kC)<=kC*1e-7){hi=m;bl kC=cM;
aR!hi c9 A lW=d8((A)(gl*((hQ)*0.85/gp)),220,i(fY,2400));B(ha(kB(ck),me,lW,m,72,mZ,jB,m)&&ev)he(eY,a7,ck);B(ao&&c5 c9 gg a9*3.0,i(1100,gl*2),m,76,c8 2,h)eI&&dU>=bg(0.96)bU)gg a9*10.0,i(900,gl*2),m,77,c8 2,h);}dI{H qI=l;l=eq(l,0.52);V ok=!ag&&ha(c,b9 1400,m,78,b9-1,h);
l=qI;A gx=ag?180:(cb?320:(eP<=120?640:380));H qw=mJ>bg(0.95)?5.0:(mJ>bg(0.85)?2.0:1.0);H jp=ao?(cb?a9*qw:a9)bP,rc=ao?(cb?0.0:0.75)bP;bb cS=aM?cQ:-1.0L;V ev=gg jp,gx,m,70,rc,cb?0:1,h,eY);H gp=mV;T oi=D;
V q0=ev&&cS>0.0L&&(ag?(D>a3||dy(ar)<cS*0.992L):((!cb||ok)&&cz&&dy(ar)<cS*0.975L))eI)ck=ek t q0 c9 H b=hQ;A ne=(A)(gx*(b*0.45/gp)),io=(A)(gx*(b*0.80/gp)),fY=gx,jB=cb?0:2;H op=cb?((!ev||oi>a3)?jp*1.8:e(a9,jp*(oi<bg(0.995)?0.65:0.80))):jp;H oo=ao?(cb?0.0:1.0)bP;
B(ne>=gx+60||(cb&&io>=220)){fY=d8(ne,i(io,cb?220:gx+60),i(io,cb?1400:2200));ev=gg op,fY,m,71,oo,jB,h,eY)||ev eI)ck=ek;}H eT=hQ;B(eT>=gp*0.40){A lW=d8((A)(gx*(eT*0.85/gp)),180,i(fY,cb?1100:1600));
B(gg op,lW,m,72,oo,jB,m)&&ev)he(eY,a7,ck)p ao&&!cb&&aM&&dU>=bg(0.96)bU)gg a9*3.5,i(1000,fY),m,76,c8 2,h);B(dz&&aM&&ao&&!ok){l=dD*0.64,1.05);V a0=gg 2*a9,800,m,79,c8 2,m,eY);B(gg 2*a9,720,m,79,c8 2,h)&&a0)he(eY,a7,ck an aR aD c7){gi K;K.W[0]=K.W[J+1]=J;bO K.W[dG=eV[C];
d9(K.W b8,kx,K.a0);aD.a1(cf(K));}lp(aD)t aM){p3(m,dD*0.52,0.15));lZ();B(ca)nT(dD*0.56,0.12));H fk=dD*0.62,0.22)bj Z=0;Z<3 da<fk;++Z){A Q=Z==0?4:(Z==1?2:5);B(jD(a7,Z<2,nf,&Q,128,fk))gX,80+Z);}lp(aD)bj b=0;!aM da<d5*0.90;++b){A i3=i(b,o(aD)-1);fx P;
P.dk(aD[i3].W b8)t aD[i3].a0)ob(P,dD*0.94,0.6),aE);be{rJ(P,dD*0.90,0.45),aE);e6&&eW(P.W))aL;B(b>=2&&!aM)ob(P,dD*0.94,0.6),aE)p b>=6&&!aM da<d5*0.88&&jD(a7,m,qH,&aE,32,dD*0.90,0.08))){gX,85+b);lp(aD)fP aM&&ao&&dU>=bg(0.988)){H av=b9 hw=hx(fS,kD,0);
fp aF:aD)B(!aF.f5&&aF.a0&&aF.D>dU){H nU=(aF.D-dU)*a9,hv=hx(aF.k,aF.j,0)-hw;B(nU>1e-4&&hv>0.0)av=e(av,hv/nU);}fB=d8(av-c8 b9 40.0);B(dU>=bg(0.995))fB=e(fB,3.0);}bD he(n A*hC,n A*i7,H c){ay g6 aS,mN[q][2],ex[q][2],a7 aS;ah T c3[q][2],dP[q][2],aV[q][2];ah int8_t oz[q][2],aq[q];
A Q=0,f=0;g6[0]=0;aO pA=0,pB=0,iB=0,oT=0;cv{pA^=kl[hC[G]];pB^=kl[i7[G]];iB+=mq[hC[G]];oT+=mq[i7[G]];B(pA==pB&&iB==oT)g6[++Q]=G p Q<2 s T p7=gN;g(C,Q){A z=g6[C]+1,x=g6[dG;aU(G,z,x)B(hC[G]!=i7[G]){++f;bl g(D,2){n A*Z=D?i7:hC;T Y=p7,aF=0,k=0,j=0;aU(G,z,x)aQ Z[G];
aF+=as*Y+gy[E]*aZ;Y+=aZ;B(G<x){k+=bL[E][Z[G+1]];j+=bh[E][Z[G+1]];}}c3[eC=k;dP[eC=j;aV[eC=aF;mN[eC=Z[z];ex[eC=Z[x];}aU(G,z,x)p7+=am[hC[G]]p f<2 s ku;V dJ=h;bb c1=aM?cQ:-1.0L;r m5=bR H b0,T&c0,V&e3)->V{r iY=bu C,A D){S c*c3[eC hP dP[eC-b0*aV[eC;};H aT[2]={iY(0,0),iY(0,1)}
;bo(C,1,Q){H b1[2];g(D,2){H ie=aT[0]+ad(ex[C-1][0],mN[eC,c),ig=aT[1]+ad(ex[C-1][1],mN[eC,c);oz[eC=ig>ie;b1[D]=e(ie,ig)+iY(C,D);}aT[0]=b1[0];aT[1]=b1[1];}A D=aT[1]>aT[0],dn=0;fe(C,Q-1,0){aq[C]=(int8_t)D;dn|=1<<D;B(C)D=oz[eC p dn!=3){c0=0;e3=h;e7}
g(C,Q)i5(a7+g6[C]+1,(aq[C]?i7:hC)+g6[C]+1,fy(A)*(g6[dG-g6 aa);T k,j;V a0;d9(a7,k,j,c0,a0);e3=a0&&c0<=a3;B(e3){kd(a7,k,j,c0);bb M=dy(k,j,c0);B(M>c1){c1=M;bv;}}S a0;};T c0=0;V e3=h;B(m5(a9,c0,e3)&&!e3&&c0>a3){H z=a9,x=a9*2.5 bj K=0;K<10&&!e3;++K){m5(x,c0,e3)t e3){
z=x;x*=3.0;aR e3)g(K,6){H h5=iN;m5(h5,c0,e3);(e3?x:z)=h5;}}S dJ;aX rH(A jw bc){gt oO=l4,co,dg,oL;A oK=jw<2?13:22;V iy=jw&1;cv aQ oO[G];oL[E]=iy?J+1-G:G;z[E]=aP;x[E]=aI;aP=e(aP,G-oK);aI=i(aI,G+oK);}T ar;H gR=ek;H b0=iy&&dU>bg(0.99)?i(la(),5*a9):a9;
V a0=lD(gR,2e-6,b0,jw<2?480:300,h,co b8,ar,l,nullptr,b9 0,iy,nullptr,oL b8,hI*(jw<2?0.12:0.23));bE{aP=z[E];aI=x[E]p a0)he(co b8,oO b8,gR);aX qv(fo,H c,V c5,dp&aE w c5)hj(aM?ek:c);A dV=(!aD c7&&aD[0].f5)?aD[0].cd:0;bd<gt>gK eI)gK.a1(l4);fp aF:aD w!aF.f5&&aM)y;
V a0=m;fp K:gK){A f=0;cv f+=(K[G]!=aF.ba);B(f<e(4,J/10)){a0=h;aL;aR a0){gK.a1(aF.W);B(gK bC>=4)aL;aR gK c7)gK.a1(aD[0].W);bd<pair<bb,gt>>bi;r k6=bR n bQ w at>a3)S;H F=d4(dH);fp j:bi)he(P.W,j.dm b8,F);bb ax=dy(hL;A h5=e(6,J/15),f4=-1,bm=J+1,f0=-1;g(C,o(bi)){
A f=0;cv f+=(bi[fI[G]!=dE);B(f<bm){bm=f;f4=C p f0<0||bi[C].cm<bi[f0].cm)f0=C;}r dn=bR){gt Y;cR(Y b8,P.W);S make_pair(ax,Y);};B(bm<h5 w f4>=0&&ax>bi[f4].cm+1e-12L)bi[f4]=dn();bT o(bi)<6)bi.a1(dn());be B(f0>=0&&ax>bi[f0].cm+1e-12L)bi[f0]=dn();};H l=dD*0.54,0.24);
ce<o(gK)bU;++C){H K=eq(l,C?0.045:0.12);fx P;P.dk(gK[C]b8);e6){hk(P,h,af()+(K-af())*0.55,h);j3(P,h,K,aE,h);k6(P);aR aM&&c5)hj(ek);V lN=((dV>=20&&dV<60)||(dV>=120&&dV<180))&&ag&&!ao&&dZ<=0.70;V mF=(eb>=bg(0.997))||(gr>J/2)eI&&((!lN&&!dz&&!mF)||dZ>0.65)da<d5*0.72){
V aB=(dZ>0.65);H E=aB?i(1.57,(d5-af())*0.75):i(2.38,(d5-af())*0.81);B(E>0.04){fx P;P.dk(d3);mD(P,af()+E,aE,aB?0.65:0.55,aB?0.15:0.30);B(at>a3&&at<=bg(1.04)){k4(P.W);P.m6();}e6 da<d5-0.05){hk(P,h,dD-0.04,0.08),h);
k6(P)p c5)hj(ek an H oW=(lN||mF)?0.06:(dz?0.16:0.22),bz=(lN||mF)?0.12:(dz?0.28:0.45);l=d5-0.01;fx ab;hX aM?d3:aD[0].W b8);T fh=fS;bb jl=cQ;A a5=0,e4=0;H ib[]={0.30,0.70,1.35};A iZ[]={0,3,7};bK(af()<l){++e4;B(c5&&aM&&J>=40 da+0.14<l w!ag&&eP>25&&e4%4==2&&e4<16)rH(e4/4,eq(l,0.26));
B(fW>=50&&e4%5==1&&e4<18&&(ag||e4>1)){hX d3);qZ{ab,ek,eq(l,0.065)}.rM(an H gA=hQ;B(gA<0.012)aL;H K=i(0.24,gA),j6=af()+K;B(a5>=2&&e4%3==2&&bi bC>=2){aH k;g(C,o(bi))B(!aM||bi[C].cm>=cQ*0.985L)k.a1(C);B(k bC>=2)hX bi[k[b4(o(k))]].dm b8);be B(aM)hX d3);bT aM)hX d3);
A G=(e4-1)%3,bM=iZ[G]+(a5>=3?i(10,a5):0);B(bM>0&&e4>1)rv(ab,aE,i(bM,e(4,i(20,J/8))));H gq=(a5>=3&&e4%3==0)?e(bz,0.42):bz;bb fk=cQ;B(gq>0.04)mD(ab,af()+K*gq,aE,ib[G],0.25);V oY=aM&&cQ>fk+1e-12L;fk=cQ;B(ab.di>a3&&ab.di<=bg(1.04)){k4(ab.W);ab.m6()p ab.di<=a3 da<j6){
hk(ab,h,af()+(j6-af())*0.50,a5>=2||e4==1);j3(ab,h,j6,aE,m);k6(ab);bT aM da<j6){hX d3);j3(ab,h,j6,aE,m);k6(ab);}V gz=aM&&cQ>fk+1e-12L;B(oY||(gq>=0.12&&gz&&bM>0))bz=i(0.65,bz*1.25+0.06);be B(gq>0.04)bz=e(oW,bz*0.78);B(gz&&!oY&&!bM)bz=e(oW,bz*0.88)eI&&cQ>jl+1e-12L){
jl=cQ;a5=0;B(c5&&llabs(fS-fh)>e(2000LL,(eL+fh)/50)){fh=fS;hj(ek);dI{++a5 eI c9 hX d3);hk(ab,h,eq(l,0.05),a5%2==0);j3(ab,h,eq(l,0.06),aE,m);B(cQ>jl+1e-12L){jl=cQ;a5=0;aR a5>=8)a5=0;}}ay a7 aS;B(ag&&aM){cR(a7,d3);lR(a7);eW(a7)p aM){hO B(!d9(d3,fw){aM=h;fp aF:aD)B(eW(aF.W b8))bl}
}char*volatile qy;bH bI p2(A O,V rI){O=e(0,i(47,O));iC aC=(iC)(38+4*O)<<20;char*M=(char*)malloc(aC)t M)S;a8(iC C=0;C<aC;C+=4096)M[C]=1;M[aC-1]=1;qy=M;__asm__ __volatile__("": :"r"(M):"memory");B(rI)free(M)b7 A hg(H Y,n H*d,A aC){A D=0;bK(D<aC&&Y>=d[D])++D;
S D;}bH A qx(){gW==1)S J==500?47:(J-1)*47/499;ay aT[q],i6[q],dt aS;gW==2){H b=(H)gu/J,a=0;A f9=gu==0?0:b<=0.5?1:b<=1.5?2:b<=4?3:b<=8?4:5,aK=0,gD=0;V e0=m;aU(C,0,J+1)dt[C]fQ{aK+=h9[C]==hA[C];e0=e0&&h9[C]==1&&hA[C]==J;a+=hA[C]-h9[C]+1;++dt[h9 ak;--dt[hA[C]+1];
}a8(A G=1,K=0;G<=J;++G){K+=dt[G];gD=e(gD,K);}a/=(H)J*J;A gL=e0?0:aK>=e(3,J/25)?1:gD<=14?2:gD<=64&&a<=0.1?3:a<=0.1?4:a<=0.3?5:a<=0.6?6:7;S f9*8+gL;}gW==3||PRB_MODE==7){iota(i6,i6+J,0);e5(i6,i6+J,iA);T aF=0,cB=0,Y=gN,a2=gN;bO cU=i6[C],N=i6[J-1-C];aF pE F];cB+=aY[N]*a2+gy[N]*am[N];
a2+=am[N];}gW==3){ah n H ib[]={-3,-2,-1.3,-0.7,0,1,3},q6[]={0.15,0.5,0.75,0.88,0.96};H d=cB>aF?(H)(a3-aF)/(H)(cB-aF):1e9;S hg(d>0?log10(d):-99,ib,7)*6+hg((H)aF/a3,q6,5);}bO aT[C]=1;a8(V aq=m;aq;){aq=h;a8(r&j:jq)B(aT[j.dm]<aT[j.cm]+1){aT[j.dm]=aT[j.cm]+iO}
ah n H ra[]={2,6,16,36,81,181,321},P[]={0.01,0.3,1,2.5,8};S hg(l1 aT,aT+J),ra,7)*6+hg((H)(cB-aF)/a3,P,5);}H D=0,hl=0,j4=0,o8=0,eS=0,eT=0,bz=0,nF=0,iz fQ{H F=0,N=1e18;hY{B(C==X)y;H M=bL[de/1e3,Z=bL[X][C]/1e3,b=bh[de/1e3;D+=1;hl+=M;j4+=M*M;o8+=M*Z;eS+=b;eT+=b*b;
bz+=M*b;F=e(F,M);N=i(N,b);}nF+=F;iz+=J>1?N:0 p D<1)S 0;H h7=hl/D,bS=j4/D-h7*h7,bt=eS/D,oD=eT/D-bt*bt;gW==4){ah n H rA[]={0.02,0.16,0.32},i0[]={10,45,65};H rB=j8>0?(H)eL/j8:1;S(hg(rB,rA,3)*3+(hl==0?0:h7<=35?1:2))*4+hg(nF/J-h7,i0,3);}
H cB=bS>1e-12&&oD>1e-12?(bz/D-h7*bt)/iU(bS*oD):0;H cY=bS>1e-12?(o8/D-h7*h7)/bS:1;A hD=eS==0?0:bt<=0.35?1:bt<=0.7?2:3;S((hD*2+(iz/J>=0.02))*3+(cB<-0.15?0:cB>0.15?2:1))*2+(cY>0.35);aX qz pW&&J>=1)p2(qx(),m);aX prb_post pW)S;A O=0;gW==6)O=aM?(A)(48.0*dU/a3):47;
gW==8)O=aM&&J>1?(A)(48.0*iU(kD/1000.0/(J-1))):47;p2(O,h an A rE(){using namespace oc;np=li::now();ah qY jS;J=(A)ef;B(J<=0)S 0;gN=ef;a3=ef;hZ=(J+63)>>6;a9=1.0/a3;bO{nr[C]=jS.mb();am[C]=ef;aY[C]=ef;gy[C]=ef;eL+=nr[C];lh+=aY[C]*gN+gy[C]*am[C];lu+=am[C];kc+=aY[C];
}j8=eL+100000LL*(J-1);bO hY bL[de=jS.mb();bO hY bh[de=(f7)jS.mb();gu=(A)ef;jq.hE(gu);g(C,gu)aQ(A)ef-1,O=(A)ef-1;jq[C]={E,O};cO[jN;cD[O]fH}bO{h9[C]=aA[C]=(A)ef;hA[C]=a6[C]=(A)ef;}qz();B(J==1){A M[3]={1,0,1};hh(M);S 0 p J==2){A eQ[4]={2,0,1,2},bq[4]={2,1,0,2}
;eW(eQ);eW(bq);hh(aM?d3:eQ);S 0;}dp aE(0x2291A20261217ULL^(aO)(J*1000003+gu)^(aO)a3);bO{kl[C]=aE.iG();mq[C]=aE.iG();}iota(bX,bX+J,0);e5(bX,bX+J,iA);T m8=0;{T hr=gN,oM=gN;iW fQ aQ bX[C],O=bX[J-1-C];ga=C;iW+=as*hr+gy[E]*aZ;hr+=aZ;m8+=gf*oM+gy[O]*fu;oM+=fu;}
}ao=((m8-iW)*a9>0.002)||(m8>a3);p3(h,i(d5*0.08,0.25));lZ();T o7 fQ o7+=a6[C]-aA[C]+1;fW=(A)(o7/J);mR=(fW<=e(12,J/5));eP=0;cv{A D fQ B(aA[C]<=G&&a6[C]>=G)++D;eP=e(eP,D);}gF=m;ce<J&&gF;++C)B(h9[C]>1||hA[C]<J)gF=h;ag=!ca&&gF;H nL=1.0/e(c8(H)(eL+50000LL*(J-1)));
{H hl=0,j4=0,oU=0,fA=1e30,cc eA;A dX=0,jg=J>200?2:1;ce<J;C+=jg)a8(A X=C+1;X<J;X+=jg){H F=ad(C,X,nL),N=ad(X,C,nL);hl+=F+N;j4+=F*F+N*N;oU+=eN(F-N);fA=i({fA,F,N});cc=e({cc,F,N});dX+=2 p dX){H Q=hl/dX,jc=iU(e(b9 j4/dX-Q*Q));kk=jc>1e-12?jc:(cc-fA);
dZ=jc>1e-12?d8(1.0-(oU/(dX/2))/(1.5*jc),b9 1.0)bP;}}V fd=(kk>1e-12)t fd){ce<J&&!fd;++C)hY B(C!=X&&(bL[de||bh[de)){fd=m;aL;aR J<=18||eP<=14){rR(qO,i(d5*0.50,1.5))eI&&hi){hh(d3);S 0;aR ca)nT(dD*0.20,0.35));be bO gs[C]=hb[C];bd<gi>aD;A a7 aS;H l=dD*0.22,0.30);
i5(gj,ca?eV b8:bX,fy(A)*J);T aV=1LL<<62;g(C,6)B((C<4||ca)&&(C<2||af()<l)&&jD(a7,!(C&1),nf,&C,C<2?0:64,l)){gX,C+1)t aD c7&&aD.back().D<aV){aV=aD.back().D;i5(gj,a7+1,fy(A)*J);aR!ag&&ao)o4();B(fd)q4();T gE fQ{jj Q=0;hY B(!eX[de)Q=e(Q,bL[de);gE+=Q;}H c=d4(gE);
B(fd){hj(c);H q8[]={b9 0.25,c8 4.0,16.0};ce<(ao?5:2)da<d5*0.22;++C){nn D{c,q8[C]};B(jD(a7,m,qG,&D,32,d5*0.25))gX,10+C);aR!fd&&aM&&dU<=eb){hh(d3);S 0;}l=dD*0.30,0.50);B(fd bU)rw(aD,c,l);rx(aD,c,fd,aE)eI&&hi){hh(d3);S 0;}qv(aD,c,fd,aE);hh(aM?d3:aD[0].W b8);
S 0;}A main(){A b=rE();std::fflush(stdout);oc::prb_post();S b;}
