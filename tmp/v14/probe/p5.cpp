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
#define TIME_LIMIT_SEC 0.8
#endif
#if defined(__GNUC__) && !defined(__clang__)
#define bX __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bX __attribute__((noinline))
#else
#define bX
#endif
#include <ctime>
#ifndef PRB_MODE
#define PRB_MODE 5
#endif
#if defined(_WIN32) && !defined(_WINDOWS_)
#define PRB_DECL extern "C" { __declspec(dllimport) void* __stdcall GetCurrentProcess(void); __declspec(dllimport) int __stdcall GetProcessTimes(void*, unsigned long long*, unsigned long long*, unsigned long long*, unsigned long long*); __declspec(dllimport) void* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); }
#define PRB_TM(u, k) { unsigned long long prbA, prbB, prbK, prbU; GetProcessTimes(GetCurrentProcess(), &prbA, &prbB, &prbK, &prbU); u = prbU / 1e4; k = prbK / 1e4; }
#define PRB_PF(r) { typedef int (*prbFn)(void*, size_t*, unsigned long); prbFn prbf = (prbFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "K32GetProcessMemoryInfo"); size_t prbm[9] = {72}; if (prbf && prbf(GetCurrentProcess(), prbm, 72)) r = prbm[7]; }
#else
#define PRB_DECL
#define PRB_TM(u, k) { u = clock() * 1000.0 / CLOCKS_PER_SEC; k = 0; }
#define PRB_PF(r) { r = 0; }
#endif
#define C if
#define A int
#define H double
#define T return
#define g false
#define X bool
#define n true
#define h min
#define j max
#define aA for
#define s const
#define q auto
#define bn else
#define bG void
#define a0 push_back
#define at static
#define aL break
#define z continue
#define d4 inline
#define pg data
#define nE clear
#define iQ long
#define be vector
#define bI while
#define pi size
#define bY swap
#define ba emplace_back
#define el second
#define fu sizeof
#define nG begin
#define ph empty
#define ep reserve
#define pk move
#define cq clamp
#define dT memset
#define dE struct
#define eK fabs
#define dO first
#define eR sort
#define f2 int16_t
#define jU sqrt
#define gL __builtin_popcountll
#define gB reverse
#define h8 resize
#define h9 size_t
#define i1 memcpy
#define il nth_element
#define ia uint8_t
#define k9 __builtin_ctz
#define kA __builtin_ctzll
#define kO constexpr
#define e(i,n) for(int i=0;i<(n);++i)
#define aF(i,v) for(int i:v)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define eJ(i,n) for(int i=1;i<=(n);++i)
#define bq(i,a,b) for(int i=(a);i<(b);++i)
#define d7(v) v.begin(),v.end()
#define fz(i,a,b) for(int i=(a);i>=(b);--i)
#define bT &&ad()<l
#define af bE,cJ,bF
#define df &&ad()
#define cF A F,A N
#define aW }bX bG
#define aw i,k,D
#define eb W,a1,bf
#define bV e(B,J)
#define aS as[E]
#define cb aA(A B=0;B
#define r )T g;
#define e5 T g;
#define dh a=d3(P.ej);
#define al b6[E]
#define ap P.dn
#define bC e(E,J)
#define b8 .pg()
#define fC ;W;W&=W-1)
#define di aE.nD(1,J
#define aI a5[E]
#define bD aE.nD(
#define bb V[G]
#define cc std::pk
#define ab .nE();
#define aO aB[E]
#define ec aA(A d=0;d<
#define aP [p+2]
#define fl e(b,hX)aA(aG
#define aQ {A E=
#define bA }bX X
#define kn s A*V=P.V,*bH=P.bH;X dM=g
#define aV V[F]
#define bU }bn C(
#define ct eJ(G,J)
#define e4 C(ap<=a2
#define cu ;}d4 bG
#define bM .b[b]
#define cv V[F-1]
#define hH P.ej,P.dN,ap)
#define ah [p+1]
#define gT S i,S k,S D
#define b3 aE.nF
#define fB aR(G,F,N)
#define ko D,eb);S af;jT(P,eb,af)
#define bv [&](A
#define m ;}C(
#define dF V[N+1]
#define fk be<gg>&aD
#define hI S bE,S cJ,S bF
#define aN }}C(
#define bB .pi()
#define iG {A M=bH
#define b4 V[N]
#define kp bj,ay))T n;C(ay
#define ea F,N,af)
#define eZ jS.pm()
#define mx E]bM;Q;Q&=Q-1){A O=gi(b,Q)
#define km aA(A F=1;F<J bT;++F)
#define my (f9&&b3(100)<72&&(cg[E]||bu
#define ag T n;
#define b2 at A
#define fj bR.nG()
#define fA .nG()
#define bL iR&P
#define dg .dp(E);
#define fF *(J+2))
#define ku aR(E,0,J)aR(O,0,J)
#define kv aS*b6[O]-as[O]*al
#define eB V[G+1]
#define n4 {C(D<1||D>J||(D>=F&&D<=N)
#define cx bH[b]
#define iI aF(O,ds[E])
#define bc iQ H
#define fG =nullptr
#define dH D<=a2
#define gU l7(aD,a7
#define ai [B]]
#define gV ,i,k);em
#define hJ A eb;pr(F,
#define hK S aw;X a6;
#define n5 S&i,S&k,S&G){s A*V=K.V
#define cH ,hX)
#define c9 .ph()
#define bO ;}d4
#define dI N-F+1
#define ef d3(fO)
#define kw a7[0]=a7[J+1]=J
#define dJ en(d6
#define n6 aF(O,(cT?cN[E]:cD[E]))
#define bw dM=n
#define fH .a0(E);
#define bN :0.0
#define e7 pl(P);
#define dj B][Y]
#define n1 ,H l,dr&aE,X cn){X dM=g;
#define n2 ((!b3(2)&&cg[E])||!bu
#define kq S&fx,S&jV,S&c2
#define fn .end())
#define kr ;C(nH(P,af,a)&&
#define cG G-1]
#define fo |=1ULL<<
#define ed F][N]
#define e8 =-1e30
#define fD B].el
#define ks aF(b,cN[V[G]])
#define e9 H a,H
#define kt pv(P,F,N,fP,a
#define cw Z[1]
#define ee ;using
#define eA B][D]
#define dG P.bb
#define fp ad()>=l
#define n3 V[D+1],V[D],V[D+1]
#define aX [B])
#define dk .pj();
#define fE .dm(E)
#define fq aA(s q&
#define mz =-b;fv=j(fv,eK(b))
#define pK ;bI(D>='0'&&D<='9'){
#define bk ;aA(A
#define n0 dT(fP+F,0,fu(char)*
#define e6 iS[G]
#define cd K.bz
#define fm aw,a6)
#define iH jU(y*t)
#define w ;C(!
#define ax 0.0,
#define eg E][O]
#define iN P.po(eb)
#define bQ [&](
#define by [Y]]
#define eD ,0,fu
#define n9 cM[E].eq(c8[O]cH)
#define cy }}bn
#define jO V+F,V+N+1
#define cz bT;++
#define bm aL;}
#define d0 F,N)
#define eE ;C(aM
#define jP aR(B,0,J)
#define kz K.i,K.k,K.D
#define l0 .fy(c8[E]cH;
#define ce ;C(D
#define cI ;}bn
#define pS (cL>y&&cL<t)?cL:((y>0.0&&t<1e8)
#define pT ){char D=eo();bI(D&&D<=' ')D=eo()
#define l1 c8[E].dm(O)
#define l2 aA(A Y=0;Y<h
#define dK B+1]
#define eF Z[0]
#define eG K.ch
#define dL P.ej
#define cf {A F
#define iK .dm(b)&&
#define kx P.l8(eb,af);
#define ga e(B,G)
#define pN (eG[D]-eG[N]);em(cv,dF,cv,aV gV
#define pO j(0LL,a3(E,v)-ar[E])+j(0LL,a3
#define pP eF>cw){bY(eF,cw);bY(aq[0],aq[1
#define jM ].eq(d5 cH
#define pQ aF(O,(cT?cN[b5]:cD[b5]))--bE[O
#define n8 S i=0,k=0,D=0;X
#define iL B]=0.5*(
#define dl y,t
#define fr as[O]
#define jN E].a0(O)
#define x ){C(
#define bP s A*
#define pR ;H ak;S dc;A c3;C(py(M,ak,dc,c3)
#define gb eI*0.5
#define ky aF(b,cN[E])
#define bx 1.0,
#define eC Z[2]
#define gc .ep(J)
#define iM e(B,aJ)
#define hL -2.0e-6*
#define bW h(J,
#define bl A M=
#define gd e(O,J)
#define gW j(1,J
#define n7 bM fC jW(gi(b,W))
#define pL A ha=-1,jX=-1,jY=-1;S c5=0,dU
#define pM aA(A k=K.bZ;k>=0;k=dV[k].aC)
#define gX hZ[E]
#define gY b6[O]
#define bd ,H l
#define jL e(Y,J)C(
#define gZ hY(ci,
#define iJ e(b,hX)
#define nA ;C(O>ak){ak=O;
#define pY C(a6(E,O)){H b=hb(E,O,fv);
#define pZ &&!a9;++D)a9=fU(F+1,M-1,D)
#define iO 1;b5=n
#define jR pw,pt,ps
#define eH cF,A D
#define d1 l6 b8
#define pa *expl(-(bc)D/(bc)a2)*expl(-2.0e-6L*(bc
#define pb d b8+d bB,iT);aF(E,d)gq[E]=cB++
#define l4 ;bV aQ gh[B];
#define l5 a7[Z++]=dG;
#define ei [F-1]
#define ft =0;bV
#define ge (ek+i
#define ac );}}
#define d2 ;C(M
#define fL aB[O]
#define pc ab bC cf=f?b:E,N=f?E:b w eT[ed
#define pd aR(G,N+1,D)C(G-iU<aB[bb]r fB
#define pe ,kp&&az>a8*1.15&&ap<bg(0.995)&&
#define pf {dq[c4[fD]=P;px[D++]=c4[fD;
#define nB fz(B,J-1,0)aQ
#define iP (s iR&K
#define nC aF(O,cN[E])C(
#define fM M+1)
#define hW l-ad()
#define cA bT){
#define eh ;++d)
#define fI a5[O]
#define jQ aK&&pu()
#define pU (gp>0&&f8>0)?j5[b3(f8)]:di
#define pV =0 pK O=O*10+(D-'0');D=eo()
#define pW ;C(Z>=M&&Z<F)a9=fU(M,Z,F)
#define hM b6[F]
#define hN pn[G]
#define hO [p];at
#define hP fw[d].
#define hQ cE[B].
#define hR (A E,A
#define hS iG[gf[
#define hT pq(aD,
#define l3 iR P;P.fN(
#define pX ,V,aw,l))aL;C(dH){ew(V);
#define hU pp[D]
#define hV aY.fN(
#define fJ A v=
#define fK ;}aN
#define fs ;X a6
PRB_DECL namespace oA{using namespace std ee S=iQ iQ ee aG=unsigned iQ iQ ee ke=uint32_t ee kX=int32_t ee lk=chrono::steady_clock ee aH=be<A>ee cK=be<H>ee dt=be<pair<A,A>>ee gK=be<pair<H,A>>ee co=be<be<A>>;kO A p=500,qh=8,ll=64 ee gr=array<A,p+2>;template<class ex>d4 A o(s ex&O){
T(A)O bB cu eu(gK&O,A G,X K=g){A aC=o(O);C(G<aC)il(O fA,O fA+G,O fn;C(K)eR(O fA,O fA+h(G,aC));}lk::time_point nv;kO H d6=(H)TIME_LIMIT_SEC;d4 H ad(){T chrono::duration<H>(lk::now()-nv).count()bO H en(H D,H f){T h(D,ad()+f);}dE qe{at kO h9 ny=1<<20;char N[ny];
h9 B=0,aC=0;d4 char eo(x B>=aC){aC=fread(N,1,ny,stdin);B=0 w aC)T 0;}T N[B++]bO S pm(pT;S O pV;}T O bO kX mf(pT;kX O=0,a3=0;A f pV m D=='.'){D=eo()pK C(f<3){a3=a3*10+(D-'0');++f;}D=eo(ac bI(f<3){a3*=10;++f;}T O*1000+a3;}};dE dr{aG K[4];explicit dr(aG rK=0x9e3779b97f4a7c15ULL){
q hA=[](aG&W){aG bf=(W+=0x9e3779b97f4a7c15ULL);bf=(bf^(bf>>30))*0xbf58476d1ce4e5b9ULL;bf=(bf^(bf>>27))*0x94d049bb133111ebULL;T bf^(bf>>31);};e(B,4)K[B]=hA(rK);}at d4 aG oZ(aG W,A G){T(W<<G)|(W>>(64-G))bO aG iC(){s aG c=oZ(K[1]*5,7)*9,d=K[1]<<17;K[2]^=K[0];
K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=d;K[3]=oZ(K[3],45);T c bO A nF(A aC){T(A)(((ke)iC()*(aG)aC)>>32)bO A nD(A y,A t){T y+nF(t-y+1)bO H k0(){T(iC()>>11)*(1.0/9007199254740992.0)bO H rF(){H E=k0();T log(E<1e-18?1e-18:E)bO A p8(A db){aG W=iC();ke c=(ke)(((W>>32)*100)>>32);
T(A)(((W&0xFFFFFFFFULL)*(ke)h(c<25?3:(c<60?12:(c<85?30:db)),db))>>32 ac;dE aZ{aG b[qh];d4 bG pj(){dT(b eD(b))cu dp(A B){b[B>>6]fo(B&63)cu gk(A B){b[B>>6]&=~(1ULL<<(B&63))bO X dm(A B)s{T(b[B>>6]>>(B&63))&1ULL cu fy(s aZ&bZ,A dD){e(B,dD)b[B]|=bZ.b[B]bO X eq(s aZ&bZ,A dD)s{
e(B,dD)C(b[B]&bZ.b aX ag e5}d4 X oE(s aZ&bZ,A dD)s{aG F=0;e(B,dD)F|=b[B]&~bZ.b[B];T F==0 bO A ry(A dD)s{A D=0;e(B,dD)D+=gL(b aX;T D;}};A J,gI,hX;S gs,a2,lj,lz,kc,fh=0,eX=0,ek=0,lo=0;H a8=ax f5=0.0;d4 H lb(){T(1.0+f5)*a8;}kX nx ah,bJ ah ah;f2 bh ah ah;S as ah,b6 ah,gt ah,lC[p];
A i3[p],i4[p],aB[p],a5[p];dt m2;aZ c8[p],cM[p];X eT[p][p],eL[p],jz aP;aH cN[p],cD[p],eS,j5;dt oH;A bS[p],hZ[p],gq[p],g1[p],gh[p];H jx[p];X cY=g;S jd ah,je ah;float h4[p][p];aG kl[p],mw[p];H de=ax kk=ax hD=0.0;X cX=g,mU=g,ae=g,g8=g,qY=g,dz=g,am=g,he=g;A fR=0,eM=0,gp=0;
A bu[p],cg[p];A gf[p][ll],dw[p][ll];X aM=g;gr l6;S fO=-1,kD=0,dY=numeric_limits<S>::j();bc cO=-1.0L;H o8 e8;A kL=0,kK=0,kJ=0;bX bc dy(gT x lo==0)T 100.0L pa)k);C ge<=0)T 0.0L;T 100.0L*((bc)ge)/(bc)lo)pa)k)bO H hu(gT){S oN=ek+i;T(oN>0?log((H)oN):-30.0)-a8*D hL k;
bA j9(S lE,S nl,S eV,S gy,S nk,S lY){bc eN=dy(lE,nl,eV),ff=dy(gy,nk,lY);C(eN>ff+1e-18L)ag C(eN+1e-18L<ff r C(lE!=gy)T lE>gy;C(eV!=lY)T eV<lY;T nl<nk;bA lT(gT){T dH&&(!aM||j9(aw,fO,kD,dY))bO S bg(H a3){T(S)((bc)a2*(bc)a3)bO X pu(){T kk>1e-12||hD>1e-9 bO H d3(S i){
T 1.0/j(bx(H)ge))bO H aa hR O,H gM){T gM*bJ[eg hL bh[eg bO X qi(gT,S c5,S dU,S aT,X aK){T aK?(D<aT):(dH&&(aT>a2||j9(aw,c5,dU,aT)))cu cP(A*f,bP K){f[0]=f[J+1]=J;i1(f+1,K+1,fu(A)*J)cu pr(eH,A&W,A&a1,A&bf){W=D>N?F:D;a1=D>N?N:F-1;bf=D>N?D:N bO A gi(A b,aG Q){
T(b<<6)|kA(Q)cu kS(bP V,kq){S W=gs,D=0,i=0,k=0;ct cf=bb;D+=hM*W+gt[F]*as[F];W+=as[F];C(G<J){i+=bJ[F][eB];k+=bh[F][eB];}}fx=i;jV=k;c2=D;bA dB(bP V,kq,X&in){b2 od[p],cQ[p],P=0;++P;in=n;ct cf=bb;C(F<0||F>=J||od[F]==P){in=g;e5}od[F]=P;cQ[F]=G;C(G<i3[F]||G>i4[F])in=g;
}aA(q[E,O]:m2)C(cQ[E]>=cQ[O])in=g;kS(V,fx,jV,c2);T in&&c2<=a2;aW oG(bP V,gT x!lT(aw))T;S jR fs w dB(V,jR,a6)||!lT(jR))T;aM=n;cP(d1,V);fO=pw;kD=pt;dY=ps;cO=dy(jR);o8=hu(jR)cu kd(bP V,gT x D>a2)T w aM||cO<=0.0L||hu(aw)>=o8-1e-6)oG(V,aw);bA ew(bP V){hK C(!dB(V,fm r X nR=lT(aw);
C(nR)oG(V,aw);T nR bO X iT(cF){S v=as[F]*b6[N],c=as[N]*hM;C(v!=c)T v<c;T hM!=b6[N]?hM>b6[N]:F<N;aW lW(s co&ds,X&a6){a6=n;aH mT(J,0);bC iI++mT[O];eS ab aH Z;Z gc;bC C(!mT[E])Z fH e(a9,o(Z))aQ Z[a9];eS fH iI C(!--mT[O])Z.a0(O)m o(eS)!=J){a6=g;T;}bC{c8[E]dk cM[E]dk}
aF(E,eS)iI{c8[O]dg c8[O]l0}nB eS[B];iI{cM[E].dp(O);cM[E].fy(cM[O]cH;}}aW rB(){bC{cN[E]ab cD[E]ab eL[E]=(aO==aI);}dT(jz eD(X)fF;cX=g;gp=0;bC{C(eL[E]){++gp;C(aO>=1&&aO<=J)jz[aO]=n;}fl Q=cM[mx w n9{cN[jN;cD[O]fH cX=n;}}}qY=(gp>0);dz=(gp>=j(8,J/20));j5 ab oH ab aA(A G=1;
G<=J;x jz[G]){++G;z;}A K=G;bI(G<=J&&!jz[G]){j5 .a0(G);++G;}oH.ba(K,G-1);}bC gd eT[eg=(E==O||l1||aO+1>fI||aI+1<fL||(cM[E].dm(O)&&n9);dT(g1 eD(A)*J);aF(E,eS)nC g1[O]<g1[E]+1)g1[O]=g1[E]+1;aW la(){eX=fh;bC{S li=0;fl Q=cM[mx;C(hZ[O]<gX)li+=kv;}lC[E]=li;eX+=li;
}aW p9(X qK bd){co ds(J);bC ds[E]=cN[E]bk h1=0;h1<16&&(h1==0||ad()<l);++h1){X a6=n;lW(ds,a6)w a6)aL;X b5=g;aF(E,eS)iI C(fL<aO+1){fL=aO+iO;}nB eS[B];iI C(aI>fI-1){aI=fI-iO;}}b2 pn aP;e(f,2)gd{fJ J+1,c=0;s aZ&K=f?cM[O]:c8[O];bP M=f?a5:aB;fl Q=K bM;Q;Q&=Q-1){
A G=M[gi(b,Q)];++hN;v=h(v,G);c=j(c,G)m c>=v x!f){A D=0;aR(G,v,c)C(hN){D=j(D,G-1)+hN;hN=0 m fL<D+1){fL=D+iO;cy{A D=J+1;fz(G,c,v)C(hN){D=h(D,G+1)-hN;hN=0 m fI>D-1){fI=D-iO;}}}}b2 bs aP aP;eJ(F,J+1)dT(bs[F]eD(A)fF;bV++bs[aB ai[a5 ai;
fz(F,J,1)eJ(N,J)bs[ed+=bs[F+1][N]+bs[F][N-1]-bs[F+1][N-1];eJ(F,J)aR(N,F,J){A D=bs[ed ce==dI&&D<J&&(bs[1][N]-bs[1]ei>D||bs[F][J]-bs[N+1][J]>D))jL aB[Y]<F||a5[Y]>N x aB[Y]>=F&&aB[Y]<=N){aB[Y]=N+iO m a5[Y]>=F&&a5[Y]<=N){a5[Y]=F-iO;}}}X dX=g;bC gd C(E!=O&&aI<=fL&&!c8[O]fE){
ds[jN;c8[O]dg c8[O]l0 dX=n m!dX){S on=lj;bC bq(O,E+1,J)on+=c8[O]fE?aS*gY:(l1?fr*al:h(aS*gY,fr*al));S dd=a2-on;C(dd>=0){bC bq(O,E+1,J)C(!c8[O]fE&&!l1){S f=kv;C(f>dd){ds[O]fH dX=n;bU-f>dd){ds[jN;dX=n;aN!dX&&(qK||dd<=a2/200)&&dd<a2/5+1){aA(A E=0;E<J cz E){aZ cU=c8[E];
cU dg gd C(E!=O&&!c8[O]fE&&!l1){aZ nq=cM[O];nq.dp(O);S k=0;X bo=g;cb<hX&&!bo;++B)aA(aG Q=cU.b[B];Q&&!bo;Q&=Q-1)cf=gi(B,Q);e(Y,hX)aA(aG W=nq.b[Y]&~cM[F].b[Y]&~c8[F].b[Y]fC{A N=gi(Y,W);S f=as[F]*b6[N]-as[N]*hM;C(f>0&&(k+=f)>dd){bo=n;bm aN bo){ds[O]fH dX=n;}
}}}aN dX){b5=n;lW(ds,a6)w a6)aL;bC ds[E]ab bC fl Q=cM[mx w n9 ds[jN;aN!b5)bm X a6=n;lW(ds,a6);rB();aW qC(){b2 bZ[p],c[p];bV{bZ[B]=ae?bS[B]:gh[B];c[bZ ai=B;}jd[0]=je[0]ft aQ bZ[B];jd[dK=jd[B]+aS;je[dK=je[B]+al;}q a3=bv E,A G)->S{T al*jd[G]+aS*(kc-je[G]);};
at S ar[p];bC ar[E]=a3(E,cq(c[E],aO-1,aI-1));bC{h4[E][E]=0.0f;gd C(E!=O)cf=j(aO,fL-1)-1,N=h(aI,fI-1)-1;S bo;C(ae){S W=aS+fr,a1=al+gY;fJ 0,a9=J;bI(v<a9){A Q=(v+a9)>>1;C(W*b6[bZ[Q]]<=a1*as[bZ[Q]])a9=Q;bn v=Q+1;}bo=pO(O,v)-ar[O])cI{A hn[5]={c[E],c[O],(c[E]+c[O])>>1,F,N}
;bo=1LL<<62;aF(v,hn){v=F<=N?cq(v,j(0,F),bW N)):cq(v,0,J);bo=h(bo,pO(O,v)-ar[O])ac h4[eg=(float)((bo+j(0LL,kv)/2)*a8 ac}dE nr{dE dN{A et,iv;S da;};be<be<dN>>i;aH f3,h1,Z;explicit nr(A aC):i(aC),f3(aC),h1(aC){Z.ep(aC);}bG lr hR O,S D){i[E].a0({O,o(i[O]),D});
i[O].a0({E,o(i[E])-1,0});bA qm(A K,A d){fill(d7(f3),-1);Z ab f3[K]=0;Z.a0(K);e(a9,o(Z))aQ Z[a9];aA(q&k:i[E])C(k.da>0&&f3[k.et]<0){f3[k.et]=f3[E]+1;Z.a0(k.et ac T f3[d]>=0;}bX S nd hR d,S a3 x E==d||!a3)T a3 bk&B=h1[E];B<o(i[E]);++B){q&k=i[E][B];
C(k.da>0&&f3[k.et]==f3[E]+1)C(S M=nd(k.et,d,h(a3,k.da))){k.da-=M;i[k.et][k.iv].da+=M;T M;}}T 0;}bX S qS(A K,A d){S a3=0;bI(qm(K,d)){fill(d7(h1),0);bI(S M=nd(K,d,1LL<<60))a3+=M;}T a3;}};bX bG mQ(s aH&b0,aH&g6,A&cB bd){A G=o(b0)w G)T;C(G==1||ad()>l){q d=b0;
eR(d b8,pb;T;}S jq=0,oK=0;ga{g6[b0 ai=B;jq+=as[b0 ai;oK+=b6[b0 ai;}aH g5,mG;{nr f(G+2);A gJ=G,ex=G+1;S bK=0;ga aQ b0[B];S F=al*jq-aS*oK;C(F>0){f.lr(gJ,B,F);bK+=F;bU F<0)f.lr(B,ex,-F);nC g6[O]>=0)f.lr(g6[O],B,10000000000000000LL);}S ik=f.qS(gJ,ex);
C(bK-ik>0)ga(f.f3[B]>=0?g5:mG).a0(b0 aX;}aF(E,b0)g6[E]=-1;C(g5 c9||mG c9){q d=b0;eR(d b8,pb;T;}mQ(g5,g6,cB,l);mQ(mG,g6,cB,l);aW na(H l){A cB=0;aH g6(J,-1),fQ(J);iota(d7(fQ),0);mQ(fQ,g6,cB,l);bA qM(A ie,X cT,s aZ&oI,bP qH){b2 lf[p],ey[p];A gu ft C(!oI.dm(B)){
lf[B]=qH[B]w lf aX ey[gu++]=B;}aA(A G=ie;cT?(G<=J):(G>=1);G+=cT?1:-1){A dc=-1,ak=cT?(J+1):0;e(B,gu)aQ ey[B];C(cT?(aO<=G&&aI<ak):(aI>=G&&aO>ak)){ak=cT?aI:aO;dc=B;aN dc<0||(cT?(ak<G):(ak>G))r A E=ey[dc];ey[dc]=ey[--gu];n6 C(!oI.dm(O)&&!--lf[O])ey[gu++]=O;}ag}
using qa=H(*)(A,A,A,bG*);bX X jA(A*V,X cT,qa qU,bG*ho,A dR=48 bd=1e9){aZ aj;aj dk b2 bE[p];bC bE[E]=(A)(cT?cD[E]bB:cN[E]bB);V[0]=V[J+1]=J;gK bt;bt gc;X jc=ae||g8;e(K,J){A G=cT?(K+1):(J-K),cW=-1,rE=cT?V[cG:eB;bt ab bC C(!aj fE&&!bE[E]&&(cT?aO<=G:aI>=G)){bt.ba(-qU(E,rE,G,ho),E);
C(cW<0||(cT?(aI<a5[cW]||(aI==a5[cW]&&iT(E,cW))):(aO>aB[cW]||(aO==aB[cW]&&iT(cW,E)))))cW=E m cW<0 r A b5=-1;C(dR>0&&o(bt)>1 x jc){b5=min_element(d7(bt))->el;aj.dp(b5);pQ]cI{eR(d7(bt));A nZ=0;aA(q[iV,E]:bt){(bG)iV;C(E==cW){b5=E;aL m(nZ&3)==0 df>l){dR=0;aL m nZ++>=dR)aL;
aj dg n6--bE[O];C(qM(G+(cT?1:-1),cT,aj,bE)){b5=E;bm n6++bE[O];aj.gk(E)fK b5<0||(b5==cW&&!jc)){b5=cW;aj.dp(b5);pQ];}bb=b5;}ag bA kW(A cB,A b7,s cK&dX,aH&k1 bd=1e9,cK*c6 fG,cK*cs fG x cB<=0||b7<cB r H f4=1e30,cZ e8;aA(H W:dX)C(W<1e16){f4=h(f4,W);
cZ=j(cZ,W)m f4>cZ r H b1=j(1e-12,cZ-f4);kO S lm=10000000000LL,qb=100000000000000LL,nw=1LL<<60;be<S>F(cB*b7),E(cB+1,0),O(b7+1,0),c0(b7+1);e(B,o(dX))F[B]=(dX[B]>=1e16)?qb:(S)llround((dX[B]-f4)/b1*lm);aH M(b7+1,0),pD(b7+1,0);be<char>aj(b7+1);eJ(B,cB){C((B&31)==0 df>l r M[0]=B;
A fb=0;fill(d7(c0),nw);fill(d7(aj),0);do{aj[fb]=1;A nQ=M[fb],i0=0;S jF=nw,qr=E[nQ];s S*jZ=&F[(nQ-1)*b7];eJ(Y,b7)C(!aj[Y]){S D=jZ[Y-1]-qr-O[Y]ce<c0[Y]){c0[Y]=D;pD[Y]=fb m c0[Y]<jF){jF=c0[Y];i0=Y;aN!i0 r aR(Y,0,b7){C(aj[Y]){E[M by+=jF;O[Y]-=jF cI c0[Y]-=jF;
}fb=i0;}bI(M[fb]);do{A i0=pD[fb];M[fb]=M[i0];fb=i0;}bI(fb);}k1 .assign(cB,-1);eJ(Y,b7)C(M[Y]>=1&&M[Y]<=cB)k1[M[Y]-1]=Y-1;e(B,cB)C(k1[B]<0||dX[B*b7+k1 ai>=1e16 r C(c6){c6->h8(cB);e(B,cB)(*c6)[B]=f4+(H)E[dK/lm*b1 m cs){cs->h8(b7);e(Y,b7)(*cs)[Y]=(H)O[Y+1]/lm*b1;
}ag aW hf(H a){H dx=j(eX,aM?dY:eX)*a8;H eW=(dx>0.65)?h(3.5,0.85*jU(1.0+j(f5,dx>0.85?6.0 bN))):((dx>0.10)?0.35:0.02);A q4=h(J-1,40),ol=h(J-1,24);gK c4;c4 gc;cK bR;bR gc;b2 dq[p],P=0;H a4=0;A gQ=0;e(f,2)bC{++P;A D=0;c4 ab bR ab gd cf=f?O:E,N=f?E:O;C(F==N||eT[ed)z;
H b=aa(F,N,a)-eW*h4[ed;c4 .ba(-b,O)w f)bR.a0(b)m!f&&!bR c9){A Q=o(bR)/2;il(fj,fj+Q,bR fn;a4+=*max_element(fj+Q,bR fn-bR[Q];++gQ;}A*px=f?dw[E]:gf[E];A hC=h(q4,o(c4));C(hC>0){eu(c4,hC,n);e(B,hC)pf aN ol>0&&o(c4)>hC&&eW>0.01){aA(q&om:c4){A O=om.el;om.dO=-aa(f?O:E,f?E:O,a);
}A ii=h(o(c4),hC+ol);eu(c4,ii,n);cb<ii&&D<ll;++B)C(dq[c4[fD]!=P)pf}}(f?cg[E]:bu[E])=D m gQ>0)hD=a4/gQ;}dE iR{A V aP,bH ah;S bz aP,ch aP,ip aP,io aP,i7 aP,i6 aP;S ej=0,dN=0,dn=0;X k6=g;bX bG fN(bP F){cP(V,F);mC();aW mC(){bz[0]=ch[0]=ip[0]=io[0]=i7[0]=i7[1]=i6[0]=i6[1]=0;
kS(V,ej,dN,dn);mD(1);aW mD(A y){aR(G,j(1,y),J)cf=bb;bH[F]=G;S mp=as[F],p5=hM;ip[G]=ip[cG+mp*ch[cG;io[G]=io[cG+mp*p5;bz[G]=bz[cG+mp;ch[G]=ch[cG+p5;C(G>1){bl V[cG;i7[G]=i7[cG+bJ[F][M]-bJ[M][F];i6[G]=i6[cG+bh[F][M]-bh[M][F];}}k6=g cu kR(x k6)mD(1);aW rA(A y,A t x de>0.35){
mD(y);T;}aA(A G=j(1,y),k=bW t);G<=k;++G)cf=bb;bH[F]=G;bz[G]=bz[cG+as[F];ch[G]=ch[cG+hM;}k6=n cu k7(cF,S&bE,S&cJ,S&bF)s{C(!k6){bE=i7[N]-i7[F];cJ=i6[N]-i6[F];bF=2*(ip[N]-ip ei)+(io[N]-io ei)-(ch ei+ch[N])*(bz[N]-bz ei);T;}bE=cJ=0;S c2=0,b7=0,oY=0,oX=0;fB aQ bb,O=V[F+N-G];
c2+=oY*al;oY+=aS;b7+=oX*gY;oX+=fr;C(G<N){A b=eB;bE+=bJ[b][E]-bJ[E][b];cJ+=bh[b][E]-bh[E][b];}}bF=b7-c2 bO X lZ(cF)s aQ aV,O=b4;C(N<aO||N>aI||F<fL||F>fI r ky C(cx<=N r aF(b,cD[O])C(cx>=F r ag bA po(eH)s{C(ae)ag A iU=dI,ra=D-N;fB C(G+ra>a5[bb]r pd ks{A oL=cx;
C(oL>N&&oL<=D r}ag bA kI(cF)s{C(ae)ag fB{A dC=F+N-G;C(dC<aB[bb]||dC>a5[bb]r}fB ks C(cx<=N r ag bA qB(eH)s{A iU=dI,p0=D>N?D-iU+1:D;e(d,iU)aQ V[N-d];C(p0+d<aO||p0+d>aI r}C(D>N){pd ks C(cx<=D r}bn{bq(G,D,F)C(G+iU>a5[bb]r fB{ks C(cx<=N r aF(b,cD[V[G]])C(cx>=D&&cx<F r}
}T n cu gS(hI,A y,A t){ej+=bE;dN+=cJ;dn+=bF;rA(dl);aW lN(cF,hI){bY(aV,b4);gS(af,d0;aW l8(eH,hI){rotate(jO,V+D+1);gS(af,F,D);aW o3(cF,hI){gB(jO);gS(af,d0;aW ql(eH,hI){gB(jO)ce>N)rotate(jO,V+D+1);bn rotate(V+D,jO);gS(af,h(F,D),j(N,D)ac;d4 bG em(eH,A f,S&i,S&k){
i+=bJ[ed-bJ[D][f];k+=bh[ed-bh[D][f]cu lh iP,cF,S&i,S&k,S&D){bP V=K.V;A E=aV,O=b4;D=(fr-aS)*(eG[N-1]-eG[F])+(al-gY)*(cd[N-1]-cd[F])+fr*al-aS*gY;i=k=0;em(cv,O,cv,E gV(E,dF,O,dF,i,k);C(F+1==N)em(O,E,E,O,i,k);bn{em(O,V[F+1],E,V[F+1]gV(V[N-1],E,V[N-1],O,i,k ac d4 bG jT iP,eH,n5;
i=k=0;G=(cd[D]-cd[N])*(eG[N]-eG ei)-(cd[N]-cd ei)*pN(V[D],aV,b4,dF gV(b4,n3,i,k)cu no iP,cF,n5;K.k7(F,N,i,k,G);em(cv,b4,cv,aV gV(aV,dF,b4,dF,i,k)cu qR iP,eH,n5;K.k7(F,N,i,k,G);S W=cd[N]-cd ei,a1=eG[N]-eG ei ce>N){G+=(cd[D]-cd[N])*a1-W*pN(V[D],b4,b4,dF gV(aV,n3,i,k)cI{
G+=W*(eG ei-eG[D-1])-(cd ei-cd[D-1])*a1;em(V[D-1],b4,V[D-1],V[D]gV(aV,V[D],cv,aV gV(cv,dF,b4,dF,i,k ac d4 bG pl iP x K.dn<=a2)kd(K.V,K.ej,K.dN,K.dn)bO X nH iP,gT,H gM){T K.dn+dH&&(ek+K.ej<=0||gM*i hL k-a8*D>1e-13)&&j9(K.ej+i,K.dN+k,K.dn+D,K.ej,K.dN,K.dn);
}at H mK ah ah,lL ah,lK ah;at float ng ah ah;at X lJ=g,o2=g;bX bG qn(e9 fS,H fv=ax A j6=0 bd=1e9,X fV=g){at H f7 ah,eV ah,eP ah,dv ah,k8 ah,kP ah;jP f7[B]=eV[B]=eP[B]=dv[B]=-1e18;q hb=bv E,A O,H Q){T(E==J||O==J)?0.0:(a*bJ[eg-fS*bh[eg-Q*h4[eg);};q a6=bv E,A O){
T E==J?(O<J&&fL<=1):(O==J?(E<J&&aI>=J):!eT[eg);};ku pY f7[E]=j(f7[E],b);dv[O]=j(dv[O],b);}jP{C(f7[B]<-1e17)f7[B]=0.0;C(dv[B]<-1e17)dv[B]=0.0;}ku pY eV[O]=j(eV[O],b-f7[E]);eP[E]=j(eP[E],b-dv[O]);}jP{k8[iL f7[B]+(eP[B]<-1e17?0.0:eP aX);
kP[iL(eV[B]<-1e17?0.0:eV aX+dv aX m j6==1&&J>=6 cA lJ=g;A K=J+1;cK e0(K*K,1e18),os(K*K,1e18),hq,hr,lc,ld;aH c;ku C(a6(E,O))e0[E*K+O]=os[O*K+E]=-hb(E,O,fv);C(kW(K,K,e0,c,l,&hq,&hr)&&kW(K,K,os,c,l,&lc,&ld)){X hk=n;e(B,K)C(j({eK(hq aX,eK(hr aX,eK(lc aX,eK(ld aX}
)>1e6){hk=g;aL m hk){lJ=n;o2=fV;jP{lL[B]=-0.5*(hq[B]+ld aX;lK[B]=-0.5*(hr[B]+lc aX;}}aN j6>0&&lJ){X d=(fV!=o2);jP{k8[iL k8[B]+(d?lK[B]:lL aX);kP[iL kP[B]+(d?lL[B]:lK aX ac ku{H b=hb(E,O,0.0)-k8[E]-kP[O];mK[eg=b;ng[O][E]=(float)b;}}
at aH hi[p],j2 hO aZ fg[p],gC hO float iA[p],j4[p];S mP=0;bX X qo(e9 fS){A bt=0;cK bR;aH aU;bR gc;aU gc;e(b,J){fg[b]dk gC[b]dk hi[b]ab j2[b]ab iA[b]=j4[b]=0.0f;}e(b,J){X b1=g;e(f,2){bR pc)bR.a0(a*bJ[ed-fS*bh[ed);}A aC=o(bR);C(aC<12)z;bl aC/2,Z=(4*aC)/5;il(fj,fj+Z,bR fn;
H m9=bR[Z],cZ=*max_element(fj+Z,bR fn;il(fj,fj+M,fj+Z);H oM=bR[M],es=cZ-m9;C(es<=1e-6||es<=2.1*j(1e-9,m9-oM))z;H rQ=m9+0.15*es;aU pc&&a*bJ[ed-fS*bh[ed>=rQ)aU.a0(E)m!aU c9&&o(aU)<=h(16,aC/5)){aZ&Q=f?gC[b]:fg[b];aF(E,aU){Q dg(f?j2[E]:hi[E]).a0(b);}
(f?j4[b]:iA[b])=(float)(0.95*(cZ-oM));b1=n;}}bt+=b1;}T bt>=j(8,J/4);aW nS(){S it=0,bt=lj l4 bt+=al*it;it+=aS;}mP=bt;b2 hl[p],du hO H d8[p],cV[p];A cC=0 l4 hl[cC]=du[cC]=B;d8[cC]=aS;cV[cC]=al;++cC;bI(cC>=2&&d8[cC-2]*cV[cC-1]>d8[cC-1]*cV[cC-2]){du[cC-2]=du[cC-1];
d8[cC-2]+=d8[cC-1];cV[cC-2]+=cV[cC-1];--cC;}}X ne=g;e(d,cC){H qx=cV[d]>0.0?d8[d]/cV[d]bN;aR(B,hl[d],du[d])aQ gh[B];jx[E]=cV[d]>0.0?qx*al:(H)aS;C(eK(jx[E]-aS)>1e-6*j(bx(H)aS))ne=n;}}cY=ne&&(bt>eX+j(1LL,a2/30));aW lA(){bV{A rm=J+1-a5[B],cB=J+1-aB[B];aB[B]=rm;
a5[B]=cB;bY(c8[B],cM aX;bY(cD[B],cN aX;bY(as[B],b6 aX;}bV bq(Y,B+1,J){bY(bJ[dj,bJ[Y]aX;bY(bh[dj,bh[Y]aX;bY(eT[dj,eT[Y]aX;bY(h4[dj,h4[Y]aX;}gB(bS,bS+J);bV hZ[bS ai=B;la();gB(gh,gh+J)w ae&&am)nS();}dE qg{A er=0,P=0,db=0;be<aG>jK;aH id,hx;d4 A nP(aG G)s{
T(A)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(er-1));}bG o1(A K){er=K;jK.assign(er,0);id.assign(er,0);hx.assign(er,0);P=1;}bG fN(A da){A K=1;bI(K<da)K<<=1;o1(K);db=0;}bG nE(){++P;db=0;}bG qX(){q a6=cc(jK);q h6=cc(id),jq=cc(hx);A rq=er,rp=P;o1(er<<1);e(B,rq)C(jq[B]==rp){
bl nP(a6 aX;bI(hx[M]==1)M=(fM&(er-1);hx[M]=1;jK[M]=a6[B];id[M]=h6[B];}}A qW(aG mW,A rn x db*2+4>=er)qX();bl nP(mW);bI(hx[M]==P x jK[M]==mW)T id[M];M=(fM&(er-1);}hx[M]=P;jK[M]=mW;id[M]=rn;++db;T-1;}};
bX X lD(e9 fS,H az,A gH,X h0,A*mq,kq bd,X*kh fG,H fv=ax A j6=0,X fV=g,H*o5 fG,bP kV fG,H ru=0.0 x kh)*kh=g;dE qc{X N;~qc(x N)lA(ac nK{fV};C(fV)lA();co iS(J+2),lP,gO;A mc=0;ct{bV aQ bS[B];C(aO<=G&&aI>=G)e6 fH}mc=j(mc,o(e6));}X b9=(mc>64),aj=h0&&qo(a,fS);X gD=j6<0,hF=am&&!gD;
A dO=-1;C(gD x!aj||!b9 r bC C(!iA[E]x dO>=0||aO>1 r dO=E;}}qn(a,fS,fv,aj?0:j6,l,fV);H es=ad();X cm=h0&&hF&&cY,f8=b9||aj||cm;X kf=h0&&hF&&a2>=eX&&(!cm||eX>=bg(0.90));S re=(a2-eX)+(cm?a2/30:0);at aZ dR aP,lq aP,ly[p],lR aP,lQ aP;at X me aP;b2 b1[p],dq[p],mh=0;
at S mR[p],lu[p],oi[p],mM[p],ja hO H mN hO aH et ah;aZ j7{},oO{};C(f8){dT(dR eD(aZ)fF;dT(lq eD(aZ)fF;dT(me eD(X)fF;dT(lR eD(aZ)fF;bC{j7 dg me[aI]=n;A c=gX;mR[c]=aS;lu[c]=al;oi[c]=lC[E];aR(G,a5[E],J)dR[G]dg aR(G,aB[E],a5[E]){lq[G]dg lR[G].dp(c)fK b9){gO.h8(J+2);
bC{ly[E]dk aF(b,cD[E])ly[E].dp(b);C(cD[E]c9)oO dg}ct{gO[G]=e6;eR(gO[G]fA,gO[G].end(),[](cF){T a5[F]<a5[N];});}gK c4;c4 gc;aR(E,0,J){c4 ab et[E]ab gd C(E==J?fL<=1:(E!=O&&!eT[eg))c4 .ba(-mK[eg,O);A d=h(32,o(c4));eu(c4,d,n);e(B,d)et[E].a0(c4[fD);aN cm){dT(lQ eD(aZ)fF;
C(b9)lP.h8(J+2)l4 b1[E]=B;mM[B]=aS;ja[B]=al;mN[B]=jx[E];aR(G,aB[E],a5[E]){lQ[G].dp(B);C(b9)lP[G]fH}}}dE qd{aG Q,a9;H ar;A bZ,D,M;f2 F;};dE nu{H K;S O;f2 v;A aC,M;};aZ pJ{};be<qd>gR={{0ULL,0ULL,ax 0,1,-1,(f2)-1}},cE;be<aZ>hp,mo,d9,mm,aU,mn,kN,ml,hn,mj;X ki=b9&&hF&&(!cm||kf);
C(f8)hp.a0(pJ);C(b9)d9 .a0(oO);C(aj)aU.a0(pJ);C(ki)kN.a0(j7);C(cm)hn.a0(j7);be<nu>bp={{ax 0,(f2)J,-1,-1}},dV;be<be<f2>>m4(J+2);co m6(J+2);qg e0;e0 .fN(j(512,gH*8));b2 m8[p],nW[p],o0 hO S iq ah,ir ah,d8[p],cV[p],le[p],nV[p],jt ah,is ah;at H ju ah,nc[p],nX[p],go[64];
A q5=b9?4:(gH>=2500?6:8),ou=b9?12:64;X da=b9;gK gP,fe,bi;gP gc;H ot=es;ct{C((G&7)==0){H d=ad();C(d>l r C((h0||kV)&&!(G&31)){H a3=28*(l-d)/((d-ot+1e-7)*(J-G+1));C(a3<0.96)gH=h(gH,j(16,A(gH*a3)));ot=d;}}
A gv=o(e6),gN=(A)iS[G+1]bB w gv r aG qT=(!b9&&gv==64)?~0ULL:(!b9?((1ULL<<gv)-1ULL):0ULL);aG jH=0,nI=0,nJ=0,nz=0,lt[64];A br[64]w b9 x kV)e(Y,gN)C(kV[iS[G+1]by>G)nz fo Y;aF(E,iS[G])m8[E]=-1;e(Y,gN)m8[iS[G+1]by=Y;e(B,gv)aQ e6[B];br[B]=m8[E];C(aI==G)jH fo B;
C(aI==G+1)nI fo B;C(aI<=G+2)nJ fo B;aG F=0;e(Y,gv)C(c8[E].dm(e6[Y]))F fo Y;lt[B]=F;cy e(B,gv)o0[e6 ai=B;C(hF){iq[0]=ir[0]ft aQ bS[B];X i=aO>G;iq[dK=iq[B]+(i?aS:0);ir[dK=ir[B]+(i?al:0)m!b9)e(B,gv){A c=hZ[e6 ai;d8[B]=iq[c];cV[B]=ir[c]m cm){jt[0]=is[0]=0;ju[0]=0.0 l4 X i=aO>G;
jt[dK=jt[B]+(i?aS:0);is[dK=is[B]+(i?al:0);ju[dK=ju[B]+(i?jx[E]bN ac}m4[cG.h8(bp bB);m6[cG.h8(bp bB);e(B,o(bp)){m4[cG[B]=bp[B].v;m6[cG[B]=bp[B].M;}cE ab dV ab e0 ab A qI=h(b9?12:3,J-G);e(fZ,o(gR)){s q&ay=gR[fZ];A fX=ay.D w fX)z;aZ d5,dx;C(f8)iJ d5 bM=j7 bM&~hp[fZ]bM;
aG Q=ay.Q,cl=0,jC=0,o9=0;X jD=g;A lI=0 w b9){cl=qT^Q;aG iF=jH&cl;C(iF&(iF-1))z;jC=iF?iF:cl w iF&&G<J){aG pF=nI&cl;A dv=gL(pF);C(dv>2)z;C(dv==2)jC&=pF m!iF&&G+1<J){aG pG=nJ&cl;A jB=gL(pG);C(jB>3)z;C(jB==3)jC&=pG m!jC)z;aA(aG W=Q fC{A B=kA(W);C(br[B]>=0)o9 fo br[B];
cy{iJ dx bM=lq[G]bM&d5 bM;aR(f,0,qI)C(f==0||((f<=3||!(f&1))&&me[G+f])){A D=0;iJ D+=gL(dR[G+f]bM&d5 bM)ce>f+1){jD=n;aL m D==f+1){iJ dx bM&=dR[G+f]bM;lI=f+1;aL;aN jD)z;A iu=0;iJ{dx bM&=d9[fZ]bM;iu+=gL(dx bM)m!iu)z m hF x!cm||kf){S kG=0,kH=0 w b9){aA(aG W=cl fC{
A B=kA(W),E=e6[B];le[B]=aS*(cV[B]+kH)-al*(d8[B]+kG)-lC[E];kG+=aS;kH+=al;cy{fl W=kN[fZ]bM&lR[G]bM fC{A c=gi(b,W);le[c]=mR[c]*(ir[c]+kH)-lu[c]*(iq[c]+kG)-oi[c];kG+=mR[c];kH+=lu[c]fK cm){S it=0,mA=0;H oP=0.0;fl W=hn[fZ]bM&lQ[G]bM fC{A c=gi(b,W);
nc[c]=0.55*(mM[c]*(is[c]+mA)-ja[c]*(jt[c]+it))+0.45*(mN[c]*(is[c]+mA)-ja[c]*(ju[c]+oP));it+=mM[c];mA+=ja[c];oP+=mN[c];}}}s nu*fw=&bp[ay.bZ];A lB[64];e(d,fX){H K=hP K;A a3=G==1?dO:-1;C(aj&&hP v<J)aF(b,hi[fw[d].v])C(aU[fZ]iK!fg[b jM x!gD)K-=iA[b];bn{C(a3>=0)K e8;
a3=b;}}lB[d]=a3;go[d]=K;}q py=bv M,H&ak,S&dc,A&c3)->X aQ e6[M];S c6=(hF&&(!cm||kf))?le[b9?gX:M]:0;H eW=hF?az*(cm?nc[b1[E]]:(H)c6)bN,jE=0.0;C(gD){aF(b,j2[E])C(d5 .dm(b)){H ma=0.30 w fg[b].oE(d5 cH)ma+=0.15;C(fg[b].eq(fg[E]cH||gC[b].eq(gC[E]cH)ma+=0.25;jE-=ma*hD;
C(a5[b]<J){d5 .gk(E);X qG=!gC[b jM;d5 dg C(qG r}}bU aj x aU[fZ]fE x iA[E]>0.0f&&!fg[E jM)jE+=iA[E];C(j4[E]>0.0f&&!gC[E jM)jE+=j4[E];}d5 .gk(E);aF(b,j2[E])C(d5 iK!gC[b jM)jE-=j4[b];d5 dg}H eY=(G==J?mK[E][J]bN)-eW+jE;s float*gm=ng[E];ak e8;dc=0;c3=-1;e(d,fX){
C(gD&&((lB[d]>=0&&lB[d]!=E)||(G>1&&!fg[E].dm(hP v))))z;C(kf&&hP O+c6>re)z;H O=go[d]+gm[hP v]+eY nA dc=hP O+c6;c3=ay.bZ+d;}}T c3>=0;};q pA=bv M,H ak,S dc,A c3)aQ e6[M];aG oz=!b9?(o9|(br[M]>=0?(1ULL<<br[M]):0ULL)):0ULL,oy=ay.a9^kl[E];A B=e0 .qW(!b9?oz:oy,o(cE));
C(B<0){B=o(cE);cE.a0({oz,oy,ak,-1,0,fZ,(f2)E});}A k=o(dV);dV.a0({ak,dc,(f2)E,hQ bZ,c3});hQ bZ=k;++hQ D;C(ak>hQ ar)hQ ar=ak;}w b9){aA(aG W=jC fC{bl kA(W);C((Q&lt[M])!=lt[M])z pR)pA(M,ak,dc,c3);cy{gP ab++mh;q jW=bv E)->X{C(!dx fE||dq[E]==mh r dq[E]=mh;bl o0[E]pR){
nX[M]=ak;nV[M]=dc;nW[M]=c3;gP.ba(-ak,M);ag}e5};C(gD&&G>1){e(d,fX)aF(E,hi[fw[d].v])jW(E);bU gD||(lI>0&&lI<=14)){fl W=dx n7 cI{A rt=aj?3:(fX<=2?14:9);q ls=bQ s aH&O,A v){A i=0;aF(E,O)C(jW(E)&&++i>=v)bm;e(d,fX){fJ hP v;C(aj&&v<J)aF(E,hi[v])jW(E);ls(et[v],rt)m aj)fl W=dx bM&aU[fZ]n7;
ls(gO[G],6);C(am)ls(cm?lP[G]:e6,8);C(o(gP)<(aj?3:ou))fl W=dx n7;}A fi=gD&&G==1?o(gP):h(ou,o(gP));eu(gP,fi);e(B,fi){bl gP[fD;pA(M,nX[M],nV[M],nW[M])fK cE c9 r X h6=(o(cE)>gH);C(h6)da=n;A mX=h6?gH:o(cE);fe ab C(h6){e(B,o(cE))fe.ba(-hQ ar+(kV?ru*gL(hQ Q&nz)bN),B);
eu(fe,gH);}gR ab bp ab gR.ep(mX);q iw=bQ X a3,be<aZ>&O x a3){O ab O.ep(mX ac;iw(f8,mo);iw(b9,mm);iw(aj,mn);iw(ki,ml);iw(cm,mj);e(d,mX){s q&K=cE[h6?fe[d].el:d];A im=o(bp)w h6&&!b9){pM bp.a0(dV[k])cI{bi ab pM bi.ba(-dV[k].K,k);A fi=h(o(bi),q5);eu(bi,fi);e(Y,fi)bp.a0(dV[bi[Y].el]);
}gR.a0({K.Q,K.a9,K.ar,im,o(bp)-im,-1,(f2)-1});C(f8){aZ F=hp[K.M];F.dp(K.F);mo.a0(F);C(b9){aZ c=d9[K.M];c.gk(K.F);aF(O,cN[K.F])C(ly[O].oE(F cH)c.dp(O);mm.a0(c)m aj){aZ N=aU[K.M],c;N.gk(K.F);iJ c bM=j7 bM&~F bM;aF(b,hi[K.F])C(c iK!N iK!fg[b].eq(c cH)N.dp(b);
aF(b,j2[K.F])C(c iK!N iK!gC[b].eq(c cH)N.dp(b);mn.a0(N)m ki){aZ c=kN[K.M];c.gk(hZ[K.F]);ml.a0(c)m cm){aZ c=hn[K.M];c.gk(b1[K.F]);mj.a0(c)fK f8)hp.bY(mo);C(b9)d9 .bY(mm);C(aj)aU.bY(mn);C(ki)kN.bY(ml);C(cm)hn.bY(mj)m o5)*o5=ad()-es;C(bp c9 r C(kh)*kh=!da;
fe ab e(B,o(bp))fe.ba(-bp[B].K,B);eR(d7(fe));C(nK.N){lA();nK.N=g;}X eY=!h0&&!da,kU=g;A b7=h(o(fe),eY?8:24);bc c3=-1.0L;S aT=1LL<<62;b2 cQ aP;e(d,b7){A B=fe[d].el,M=bp[B].M;cQ[0]=cQ[J+1]=J;cQ[J]=bp[B].v;fz(G,J-1,1){cQ[G]=m4[G][M];M=m6[G][M]m fV)gB(cQ+1,cQ+J+1);
hK dB(cQ,fm w a6)z;C(dH)kd(cQ,aw);C((eY&&!d)||(!eY&&(dH?(!kU||c3<0||dy(aw)>c3):(!kU&&D<aT)))x dH)c3=dy(aw);bn aT=D;kU=n;cP(mq,cQ);fx=i;jV=k;c2=D;}}T kU;bA qV(e9 fS,H az,A*mq,kq bd){X eY=g;T lD(a,fS,az,J<=18?30000:4096,g,mq,fx,jV,c2,l,&eY,ax 0,g)&&eY;}
using qZ=X(*)(H,H,H,A*,S&,S&,S&,H);bX X rL(qZ kQ bd){A V aP;n8 dM=g;C(kQ(ax ax a8,V,aw,l)){ew(V);bw;}H a=d3(aM?fO:50000LL*(J-1)),y=ax t=1e9;cb<9 cz B x!kQ(a,2.0e-6,a8,V,aw,l))aL;bw;C(dH){ew(V);C ge>0){H cL=d3(i);C(eK(cL-a)<=a*1e-9){he=n;bm(a*ge)<1.0?y:t)=a;
a=pS?iH:cL);C(y>0.0&&t<=y*(1.0+1e-6))aL;z;cy{H mb=a8,e0=a8*2.0 fs=g bk K=0;K<28 cz K x!kQ(a,2.0e-6,e0 pX a6=n;bm mb=e0;e0*=2.5 m a6)aA(A K=0;K<12 cz K){H Q=0.5*(mb+e0)w kQ(a,2.0e-6,Q pX e0=Q cI mb=Q;}}H cL=d3(aM?fO:i);C(eK(cL-a)<=a*1e-5)aL;a=pS?iH:cL);}T dM;
bA lV(s aH&b0,e9 fd,aH&ck bd,A cW=-1,A mt=-1,cK*c6 fG,cK*cs fG){A G=o(b0)w G){ck ab T n m G==1){ck=b0;ag}A K=G+1;H fv=1e-6;cK Q(K*K,0.0);C(cW>=0&&cW<J)ga{H b=aa(cW,b0[B],a);Q[G*K+B]mz m mt>=0&&mt<J)ga{H b=aa(b0[B],mt,a);Q[B*K+G]mz;}ga aQ b0[B];e(Y,G)C(B!=Y&&!eT[E][b0 by){
H b=aa(E,b0[Y],a)-fd*h4[E][b0 by;Q[B*K+Y]mz;}}H hv=fv*40.0;ga{Q[B*K+B]=1e18;e(Y,G)C(B!=Y&&eT[b0 ai[b0 by)Q[B*K+Y]=hv;}Q[G*K+G]=1e18;aH aq w kW(K,K,Q,aq,l,c6,cs)r aH ay(K,-1);co dA;e(B,K)C(ay[B]<0){aH D bk W=B;ay[W]<0;W=aq[W]){ay[W]=1;D.a0(W);}dA.a0(cc(D));
}aA(A F=o(dA);F>1 bT;--F){bl-1,Z=-1,W=-1,a1=-1;H ak=1e30;e(B,o(dA))C(!dA[B]c9&&(M<0||dA[B]bB<dA[M]bB))M=B;s q&aU=dA[M];A ij=o(aU);e(bZ,o(dA))C(bZ!=M&&!dA[bZ]c9){s q&gl=dA[bZ];A y=o(gl);e(B,ij)aQ aU[B],cl=aU[(B+1)%ij];H hp=Q[E*K+cl];e(Y,y){A O=gl[Y],oJ=gl[(Y+1)%y];
H f=Q[E*K+oJ]+Q[O*K+cl]-hp-Q[O*K+oJ];C(f<ak){ak=f;Z=bZ;W=B;a1=Y;}}aN Z<0)aL;s q&gl=dA[Z];A y=o(gl);aH g7;g7 .ep(y+ij);aR(d,0,a1)g7 .a0(gl[d]);eJ(d,ij)g7 .a0(aU[(W+d)%ij]);bq(d,a1+1,y)g7 .a0(gl[d]);dA[Z]=cc(g7);dA[M]ab}ck ab ck.ep(G);e(f,2)fq D:dA)C(!D c9){
bl-1;e(B,o(D))C(D[B]==G)M=B;C((M>=0)!=(f==0))z;bq(d,(M>=0?1:0),o(D)){A O=D[((M>=0?M:0)+d)%D bB];C(O<G)ck.a0(b0[O]ac T o(ck)==G;aW lS(A*V x!ae||J<=2)T;S aw;kS(V,aw);A du=0;X kF=(dH);bc ar=kF?dy(aw):-1.0L;S aT=D;bq(c,1,J){A a3=V[c],K=V[c+1],v=V[c==1?J:c-1];
i+=bJ[v][a3]-bJ[a3][K];k+=bh[v][a3]-bh[a3][K];D+=(lz-as[a3])*b6[a3]-as[a3]*(kc-b6[a3]);C(dH){bc M=dy(aw)w kF||M>ar){kF=n;ar=M;du=c;aT=D;}bU!kF&&D<aT){aT=D;du=c;aN du>0)rotate(V+1,V+1+du,V+J+1);aW k3(A*V){l3 V);e4||ap>bg(1.035))T;H dh ec 35&&ap>a2 eh{pL=0,aT=0;
H du e8;eJ(F,J)aQ P.aV,y=aO,t=aI;aF(b,cD[E])y=j(y,P.cx+1);ky t=h(t,P.cx-1);aR(D,y,t)C(D!=F){hJ F,D,eb);S i,k,G;jT(P,eb,i,k,G);C(G>=0)z;H c=(a*i hL k-a8*G)/(-G*a8);C(c>du&&iN){du=c;ha=W;jX=a1;jY=bf;c5=i;dU=k;aT=G fK ha<0)aL;P.l8(ha,jX,jY,c5,dU,aT);dh}e4){cP(V,P.V);
e7}bA jh(bL,s dt&a4,e9 az,X aK bd,X&bj,X&ay){bj=ay=g;A aJ=o(a4);C(aJ<2||aJ>13||fp r A F=a4 .front().dO,N=a4 .back().el,jj=P.cv,k2=P.dF;X q3=(dI==aJ);A cj[13],jG[13],eY[13],dd[13],c1[13];S hh[13],eQ[13];at aZ hk[13],hj[13];aG gN[13]={},nh[13]={};iM{A W=a4[B].dO,a1=a4[fD;
cj[B]=a1-W+1;jG[B]=P.V[W];eY[B]=P.V[a1];hh[B]=P.bz[a1]-P.bz[W-1];eQ[B]=P.ch[a1]-P.ch[W-1];fJ F,c=N-cj[B]+1;hk[B]dk hj[B]dk e(d,cj[B])aQ P.V[W+d];v=j(v,aO-d);c=h(c,aI-d);hk[B]dg hj[B]l0}dd[B]=v;c1[B]=c;}iM e(Y,B)C(hk[Y].eq(hj[B]cH){gN[B]fo Y;nh[Y]fo B m q3)iM{
dd[B]=j(dd[B],F+gL(gN aX);c1[B]=h(c1[B],N-gL(nh aX);C(dd[B]>c1[B]r}b2 an aP,eU aP;S c5=dL,dU=P.dN,aT=ap;X f1=g;q cS=bQ bP Z){X hA=n;e(d,aJ)C(Z[d]!=d){hA=g;aL m hA){ay=n;T;}cP(an,P.V);bl F;e(d,aJ)aR(G,a4[Z[d]].dO,a4[Z[d]].el)an[M++]=dG;hK dB(an,fm w a6)T ce>a2)bj=n;
C(qi(aw,c5,dU,aT,aK)){c5=i;dU=k;aT=D;f1=n;cP(eU,an ac;q lG=bv B,A Y)->H{T aK?0.0:aa(B==aJ?jj:eY[B],Y==aJ+1?k2:jG[Y],a);};{H hb[14][14],pC[14],ev[14];iM{pC[B]=lG(aJ,B);ev[B]=lG(B,aJ+1);e(Y,aJ)hb[dj=B==Y?-1e18:lG(B,Y);}A gJ=1<<aJ;s H eI e8;at H ao[(1<<13)*13];
at ia cR[(1<<13)*13];b2 jl[1<<13];at S jm[1<<13];fill(ao,ao+gJ*aJ,eI);jl[0]=0;jm[0]=0;bq(Q,1,gJ){fJ Q&-Q,B=k9(v);jl[Q]=jl[Q^v]+cj[B];jm[Q]=jm[Q^v]+hh[B];}iM C(!gN[B]&&F>=dd[B]&&F<=c1 aX ao[(1<<B)*aJ+B]=pC[B];bq(Q,1,gJ-1){bl F+jl[Q],d5=(gJ-1)^Q;X jD=g bk W=d5 fC C(M>c1[k9(W)]){
jD=n;aL m jD)z;s H*jZ=&ao[Q*aJ];A gu[14],D=0 bk W=Q fC{fJ k9(W);C(jZ[v]>gb)gu[D++]=v m!D)z;S rh=jm[Q]bk W=d5 fC aQ k9(W)d2<dd[E]||M>c1[E]||(Q&(A)gN[E])!=(A)gN[E])z;H eW=-az*rh*eQ[E],ak=eI;A hl=-1;e(d,D){fJ gu[d];H O=jZ[v]+hb[v][E]nA hl=v;aN hl>=0){A B=(Q|(1<<E))*aJ+E;
C(ak+eW>ao aX{ao[B]=ak+eW;cR[B]=(ia)hl;}}}}A a3=gJ-1,v=-1;H ak=eI;iM C(ao[a3*aJ+B]>gb&&ao[a3*aJ+B]+ev[B]>ak){ak=ao[a3*aJ+B]+ev[B];v=B m v<0 r A Z[14]bk d=aJ-1,D=a3;d>=0;--d){Z[d]=v;bl cR[D*aJ+v];D^=1<<v;v=M;}cS(Z)m!f1 r i1(P.V+F,eU+F,fu(A)*(dI));P.gS(c5-dL,dU-P.dN,aT-ap,d0;
e7 ag bA rO(bL,s dt&a4,H a,X aK bd){X bj=g,ay=g;C(aK)T jh(P,a4,ax a8,n,l,bj,ay);H az=ap>=bg(0.96)?lb():a8;C(jh(P,a4,a,az,g,l pe jh(P,a4,a,j(a8,az*0.35),g,l,kp||!bj r aA(H Q:{2.5,8.0,25.0,90.0}x fp)aL;C(jh(P,a4,a,az*Q,g,l,kp||!bj)bm e5}bX dt oB(cF,aH av){eR(d7(av));
av.erase(unique(d7(av)),av fn;dt mO;A D=F;aF(W,av)C(W>=D&&W<N){mO.ba(D,W);D=W+1;}mO.ba(D,N);T mO;}bX dt lw(s bL,cF,A aJ,H a,X aK,dr&aE,A mg){A g4=dI;aJ=h(aJ,g4);gK fW;fW.ep(g4-1);bq(G,F,N)aQ dG,O=P.eB;H K=aK?0.0:(aa(E,O,a));C(mg!=0&&aS*gY>fr*al)K-=(kv)*a8*20.0;
C(mg==2)K+=aE.k0()*j(1e-4,hD*0.6);fW.ba(K,G);}aH av;C(mg==3&&o(fW)>aJ-1){A m5=h(o(fW),3*(aJ-1));eu(fW,m5);e(B,m5)bY(fW[B],fW[bD B,m5-1)])cI eu(fW,aJ-1);e(B,aJ-1)av.a0(fW[fD);T oB(F,N,cc(av));}bX A rz(s bL,s dt&qy,dt&ck,X*dP){dT(dP eD(X)fF;ck ab aZ ms,cl;ms dk cl dk A mF=0;
aA(q[K,k]:qy x o(ck)>=130)aL;C(K<1||k>J||K>k||dP[K-1]||dP[k+1])z;A g4=k-K+1;C(o(ck)+1>J-(mF+g4)+1)z;X cp=g;aR(M,K,k)aQ P.V[M];C(dP[M]||eL[E]||ms fE){cp=n;aL;aN cp)z;aZ lU,bo;lU dk bo dk aR(M,K,k)aQ P.V[M];lU dg bo l0 bo.fy(cM[E]cH m bo.eq(cl cH)z;ck.ba(K,k);
cl.fy(lU cH;ms.fy(bo cH;mF+=g4;aR(M,K,k)dP[M]=n;}eR(d7(ck));T mF;}aH gz(s bL,H a,A mZ);bX X pv(bL,cF,s char*fP,e9 az,X&bj,X&ay){bj=ay=g;A cj=dI;C(cj<3 r b2 cU[p],dW[p],br[p],cL hO S jr ah,js ah;bl 0,Z=0;fB(fP[G]?cU[M++]:dW[Z++])=dG w M||!Z||(fM*(Z+1)>32768 r jr[0]=js[0]=0;
e(B,M){jr[dK=jr[B]+as[cU ai;br[B]=0;}e(Y,Z){js[Y+1]=js[Y]+as[dW by;cL[Y]=0 m cX)e(B,M)e(Y,Z){C(c8[cU ai.dm(dW[Y]))br[B]=Y+1;bn C(c8[dW by.dm(cU aX)cL[Y]=j(cL[Y],B+1);}A hB=Z+1,mr=(fM*hB*2;s H eI e8;at H ao[65536];at ia cR[65536];fill(ao,ao+mr,eI);
A jj=P.cv,k2=P.dF w br[0]&&aB[cU[0]]<=F&&F<=a5[cU[0]])ao[hB*2]=aa(jj,cU[0],a)w cL[0]&&aB[dW[0]]<=F&&F<=a5[dW[0]])ao[3]=aa(jj,dW[0],a);aR(B,0,M)aR(Y,0,Z){C((!B&&!Y)||(B==M&&Y==Z))z;A ar=(B*hB+Y)*2;H ib=B?ao[ar]:eI,ic=Y?ao[ar+1]:eI;X im=ib>gb,e1=ic>gb w im&&!e1)z;
A bK=F+B+Y,rT=B?cU[B-1]:J,qq=Y?dW[Y-1]:J;S bF=jr[B]+js[Y];q oW=bv b,A cE){H ak=im?ib+aa(rT,b,a):eI;ia dZ=0;C(e1){H O=ic+aa(qq,b,a)nA dZ=1;}}H p1=ak-az*(b6[b]*bF);C(p1>ao[cE]){ao[cE]=p1;cR[cE]=dZ;}};C(B<M&&Y>=br[B]&&aB[cU ai<=bK&&bK<=a5[cU ai)oW(cU[B],((B+1)*hB+Y)*2);
C(Y<Z&&B>=cL[Y]&&aB[dW by<=bK&&bK<=a5[dW by)oW(dW[Y],(B*hB+Y+1)*2+1);}A hv=(M*hB+Z)*2;H ht=ao[hv]>gb?ao[hv]+aa(cU[M-1],k2,a):eI;H jH=ao[hv+1]>gb?ao[hv+1]+aa(dW[Z-1],k2,a):eI;C(ht<gb&&jH<gb r A K=jH>ht,gR=M,nY=Z;b2 an aP;cP(an,P.V);X hA=n;fz(G,N,F){ia bK=cR[(gR*hB+nY)*2+K];
A O=K?dW[--nY]:cU[--gR];C(O!=dG)hA=g;an[G]=O;K=(A)bK m hA){ay=n;e5}hK dB(an,fm w a6 r C(D>a2){bj=n;e5}e4&&!j9(aw,hH r i1(P.V+F,an+F,fu(A)*cj);P.gS(i-dL,k-P.dN,D-ap,d0;e7 ag bA rd(bL,cF,s char*fP,e9 l){H az=ap>=bg(0.99)?lb():a8;X bj=g,ay=g;
C(kt,az pe kt,j(a8,az*0.35),kp||!bj r H y=az,t=az*2.5 bk K=0;K<5 cz K x kt,t,bj,ay))ag C(!bj)aL;y=t;t*=3.0 m!bj)aA(A K=0;K<4 cz K){H h3=iH;C(kt,h3,bj,ay))ag(bj?y:t)=h3;}e5 bA rU(bL,H&a bd,dr&aE,X cn x J<6||fp r kn;at char fP aP;q mI=bQ cF x!rd(P,F,N,fP,a,l)r bw;
dh ag};q m1=bQ cF,A W,A a1){F=j(1,F);N=bW N);fJ dI,M=a1-W+1,Z=v-M;C(v<4||M<1||Z<1||(fM*(Z+1)>32000 r n0 v);aR(G,W,a1)fP[G]=1;T mI(d0;};A aJ=(ae||fR>=80)?h(75,j(16,J/4)):h(48,j(12,fR/2));ec(cn?10:6)bT eh{q iE=gz(P,a,16)fs=g;cb<h(o(iE),d?4:(cn?8:5))&&!a6 cz B){
A Q=iE[B],F=j(1,Q-aJ+1),N=bW Q+aJ),E=V[Q],O=V[Q+1];e(Y,h(3,bu[E]))hS E]by d2>Q&&M-Q<=125)N=j(N,bW M+6));}e(Y,h(3,cg[O]))iG[dw[O]by d2<=Q&&Q-M<=125)F=h(F,j(1,M-6));}bI((Q-F+2)*(N-Q+1)>32000 x Q-F>N-Q)++F;bn--N m m1(F,N,F,Q)){a6=n;bm l2(2,bu[E])&&!a6 cz Y)hS E]by d2<Q&&Q-M<=85){
A Z=31000/(Q-fM-2,W=j(1,M-12);a6=m1(W,bW Q+h(aJ,j(8,Z-(M-W)))),M,Q-1 ac l2(2,cg[O])&&!a6 cz Y)iG[dw[O]by d2>Q+1&&M-Q-1<=85){A Z=31000/(M-Q)-2,a1=bW M+12);a6=m1(j(1,Q-h(aJ,j(8,Z-(a1-fM))+1),a1,Q+1,M-1)fK!a6)aL m cX&&!dz)ec(cn?4:2)bT eh aQ V[di)],D=E;aH b5={
E};bI(o(b5)<36&&!cD[D]c9){D=cD[D][b3(o(cD[D]))];b5 .a0(D);}D=E;bI(o(b5)<36&&!cN[D]c9){D=cN[D][b3(o(cN[D]))];b5 .a0(D);}bl o(b5)d2<3)z;A y=J,t=1;aF(W,b5){y=h(y,bH[W]);t=j(t,bH[W]);}A Q=bW M+30000/(fM),F=j(1,y-j(0,Q-(t-y+1))/2),N=bW F+Q-1);F=j(1,N-Q+1);n0(dI));
aF(W,b5)C(bH[W]>=F&&bH[W]<=N)fP[bH[W]]=1;mI(d0 m ad()<l){bl h(24,j(6,J/20)),Q=bW M+28000/(fM),F=Q>=J?1:di-Q+1),N=bW F+Q-1);gK O;O.ep(dI);fB O.ba(aa(V[cG,bb,a)+aa(bb,eB,a)+aE.k0()*j(1e-4,hD*0.5),G);A G=h(M,o(O)/2);C(G>=2){eu(O,G);n0(dI));ga fP[O[fD]=1;mI(d0;
}}T dM;bA o4(bL,cF,e9 ri bd){A Q=dI;C(Q<8||Q>180||fp r C(!ae){fB C(aB[dG]>F||a5[dG]<N r aZ f;f dk fB aQ dG;C(f fE r f.fy(cM[E]cH;}}aH b0(P.V+F,P.V+N+1),b1 w lV(b0,a,ri,b1,l,P.cv,P.dF)r b2 an aP;cP(an,P.V);e(B,Q)an[F+B]=b1[B];hK C(!dB(an,fm r e4&&!j9(aw,hH r P.fN(an);
e7 ag}bX aH gz(s bL,H a,A q7 x J<2)T{};gK O;O.ep(J-1);bq(G,1,J)C(!(eL[dG]&&eL[P.eB]))O.ba(aa(dG,P.eB,a),G);C(O c9)bq(G,1,J)O.ba(aa(dG,P.eB,a),G);A fi=h(q7,o(O));eu(O,fi,n);aH c;c.ep(fi);e(B,fi)c.a0(O[fD);T c;}dE qf{iR&K;H a,mZ;A cr[7]={},rN=0;X eq(A aC,H jI){
A hz=A(min_element(cr,cr+aC)-cr);A F=cr[hz];S of=cd[F],bF=0;A oC[7],oD[7];bq(B,1,aC){A W=cr[(hz+1)%aC],a1=J;e(Y,aC)C(cr[Y]>W&&cr[Y]<a1){a1=cr[Y];hz=Y m a1==J r oC[B]=W;oD[B]=a1;bF+=(of-cd[W])*(eG[a1]-eG[W]);of+=cd[a1]-cd[W]m jI<=a8*bF||K.dn+bF>a2 r gr Z;cP(Z b8,K.V);
bq(B,1,aC)aR(Y,oC[B]+1,oD[B])Z[++F]=K.V[Y]w ew(Z b8)r K.fN(Z b8);a=d3(K.ej);ag bA oT(A aC,H jI x(++rN&511)==0 df>=mZ)ag A G=cr[aC-1],E=K.bb;jI-=aa(E,K.eB,a);C(aC>=5&&(aC&1)){H f=jI+aa(E,K.V[cr[0]+1],a);C(f>0.0&&eq(aC,f))T n m aC>=7 r e(B,h(aC<3?12:5,bu[E])){
A O=gf[E][B],N=K.bH[O]-1 w N||find(cr,cr+aC,N)!=cr+aC)z;H dS=jI+aa(E,O,a);C(dS<0)z;cr[aC]=N;C(oT(aC+1,dS))ag}e5}bG rG(){aA(A G:gz(K,a,160)x ad()>=mZ)T;cr[0]=G;oT(1,0.0 ac};bX X rS(bL,H&a,X gm,eH)n4 r bP V=P.V;q l9=bQ){e7 dh ag};S af;hJ N,D,eb)ce>N?(D<=a5[b4]):(D>=aB[aV])){
jT(P,eb,af)kr iN){kx T l9();aN gm&&N>F&&(D>N?(D<=a5[aV]):(D>=aB[b4]))){qR(P,F,N,D,af)kr P.qB(F,N,D)){P.ql(F,N,D,af);T l9();aN gm&&D>N+1&&N>F){S i,k,G;P.k7(ea;P.k7(N+1,D,i,k,G);bE+=i;cJ+=k;bF+=G;em(cv,b4,cv,aV,bE,cJ);em(aV,V[D],b4,dF,bE,cJ);em(dF,n3,bE,cJ)kr P.kI(d0&&P.kI(N+1,D)){
gB(P.V+F,P.V+N+1);gB(P.V+N+1,P.V+D+1);P.gS(af,F,D);P.kR();T l9(ac e5 bA rH(bL bd,A au=18 x J<4 r kn,gm=(de>0.35);C(gm)P.kR();H dh q cp=gz(P,a,16);q fU=bQ eH){T rS(P,a,gm,F,N,D);};q cS=bv y,A t,X hE)aQ V[y],O=V[t];e(Y,h(au,cg[E])){A Z=bH[dw[E]by;C(fU(dl,Z>t?Z:Z+1))ag}
e(Y,h(au,bu[O])){A Z=bH[gf[O]by;C(fU(dl,Z<y?Z:Z-1))T n m hE){aF(D,cp)C(fU(dl,D>t?D:D+1))ag C(fU(dl,1)||fU(dl,J))ag}e5};km{A W=aV;e(B,h(au,bu[W]))hS W]ai;X a9=g d2>F+1)a9=cS(F+1,M-1,n);bn C(M<F&&B<h(au,8)){aF(D,cp)C(!a9&&D>=M&&D<F)a9=fU(M,D,F)w a9&&M>1)l2(au,bu[V[M-1]])&&!a9;
++Y){A Z=bH[gf[V[M-1]]by-1 pW m!a9&&F<J)l2(au,cg[V[F+1]])&&!a9;++Y){A Z=bH[dw[V[F+1]]by pW;aN a9){bw;bm}}ec h(o(cp),18)bT eh cf=cp[d];C(F<1||F>=J)z;A W=aV;e(B,h(8,bu[W]))hS W]ai;X a9=g d2>F+1){aA(A D=M;D<=J pZ bk D=1;D<=F pZ;bU M<F)aA(A Z=M;Z<F&&!a9;++Z)a9=fU(M,Z,F);
C(a9){bw;bm}}aA(A N=2;N<=J cz N){A O=b4;e(B,h(au,cg[O]))iG[dw[O]ai d2<N-1&&cS(M+1,N-1,g)){bw;bm}}T dM cu qQ(s bL,eH,A Z[3],A aq[3],S&bE,S&cJ,S&bF){eF=F;cw=N;eC=D;aq[0]=P.V[D];aq[1]=P.aV;aq[2]=P.b4;C(pP])m cw>eC){bY(cw,eC);bY(aq[1],aq[2])m pP]);}q kT=bv B){
T B==eF?aq[0]:(B==cw?aq[1]:(B==eC?aq[2]:P.V aX);};A ay[6]={eF-1,eF,cw-1,cw,eC-1,eC};A cl=(A)(unique(ay,ay+6)-ay);bE=cJ=0;e(d,cl){A G=ay[d];bE+=bJ[kT(G)][kT(G+1)]-bJ[dG][P.eB];cJ+=bh[kT(G)][kT(G+1)]-bh[dG][P.eB];}
S e1=P.bz[cw-1]-P.bz[eF],eN=P.ch[cw-1]-P.ch[eF],h5=P.bz[eC-1]-P.bz[cw],bs=P.ch[eC-1]-P.ch[cw];q nT=bv qt,A mu,A mv){T as[qt]*(eN+bs+b6[mu]+b6[mv])+as[mu]*(bs+b6[mv])+b6[mu]*e1+b6[mv]*(e1+h5);};
bF=nT(aq[0],aq[1],aq[2])-nT(P.V[eF],P.V[cw],P.V[eC])bO X qA(s bL,s A Z[3],s A aq[3]x!cX)ag q dC=bv b){T b==aq[0]?eF:(b==aq[1]?cw:(b==aq[2]?eC:P.cx));};e(d,3){aF(b,cN[aq[d]])C(dC(b)<=Z[d]r aF(b,cD[aq[d]])C(dC(b)>=Z[d]r}ag bA rI(bL bd,A au=14 x J<3 r kn;H dh aA(A F=1;
F<=J cz F){A iZ=aV;C(eL[iZ])z;e(q1,h(au,cg[iZ])){A N=bH[dw[iZ][q1]]+1;C(N<1||N>J||N==F||N<aB[iZ]||N>a5[iZ])z;A hE=b4;C(eL[hE])z;e(q2,h(au,cg[hE])){A D=bH[dw[hE][q2]]+1 ce<1||D>J||D==F||D==N||D<aB[hE]||D>a5[hE])z;A f9=V[D];C(F<aB[f9]||F>a5[f9]||eL[f9])z;A Z[3],aq[3];
S af;qQ(P,F,N,D,Z,aq,af)kr qA(P,Z,aq)){P.V[eF]=aq[0];P.V[cw]=aq[1];P.V[eC]=aq[2];P.gS(af,eF,eC);e7 dh bw;goto rl;}}}rl:;}T dM;bA hg(bL,X aK bd,X g2=g){kn;H dh q iD=bQ){e4){e7 dh}};q kE=bQ hI)->X{C(aK)T bF<0;C(ap+bF>a2 r T ap>a2||nH(P,af,a);}bk bK=0;bK<4 cz bK){
X f1=g;A rg=(aK||g2)?h(J-1,20):h(J-1,6)bk F=1;F<=J cz F)aQ aV w jQ){pL=0,aT=0;H ar e8;q iY=bv D x D<1||D>J||D==F||D<aO||D>aI)T;hJ F,ko w kE(af))T;H K=a*bE hL cJ-a8*bF;C(K>ar&&iN){ar=K;ha=W;jX=a1;jY=bf;c5=bE;dU=cJ;aT=bF;}};e(B,cg[E])iG[dw[E]ai;iY(M<F?M+1:M);
}e(B,bu[E])hS E]ai;iY(M>F?M-1:M)m ha>0){P.l8(ha,jX,jY,c5,dU,aT);iD();f1=bw;z;}}aA(A cj=(aK||g2?1:2);cj<=rg&&F+cj-1<=J;++cj){A N=F+cj-1,O=b4;X c0=g;q kY=bv D)->X n4||(D>N?D>fI:D<aO)r hJ N,ko w kE(af)||!iN r kx iD();ag};C(aK||g2){A b1=(J>250&&cj>5)?2:1,h2=bW fI),ih=j(1,aO);
bq(G,F,N)h2=h(h2,a5[bb]+N-G);aR(G,N+1,h2)C(G-cj<aB[bb]){h2=G-1;bm aA(A D=N+1;D<=h2&&!c0;D+=b1)c0=kY(D);aR(G,F+1,N)ih=j(ih,aB[bb]-(G-F));fz(G,F-1,ih)C(G+cj>a5[bb]){ih=G+1;bm aA(A D=F-1;D>=ih&&!c0;D-=b1)c0=kY(D)cI{cb<h(cg[E],24)&&!c0;++B)iG[dw[E]ai;c0=kY(M>N?M:fM;
}cb<h(bu[O],24)&&!c0;++B)hS O]ai;c0=kY(M<F?M:M-1);aN c0){f1=bw;bm}}km aQ aV,ii=bW aI);aR(N,F+1,ii)C(aB[b4]<=F){S af;lh(P,ea;C(kE(af)&&P.lZ(d0){P.lN(ea;iD();f1=bw;E=aV;ii=bW aI)fK!jQ&&(!dz||g2||kJ<=0)cA X a9=rH(P,l,dz?10:(g2?20:14));C(a9){f1=bw;iD();}kJ=a9?0:2;
bU kJ>0)--kJ;C((de>0.45||aK||g2||kL<=0)cA P.kR();X a9=g;q m0=bQ cF x N<=F+1||N>a5[aV]||F<aB[b4]r S af;no(P,ea;C(kE(af)&&P.kI(d0){P.o3(ea;P.kR();iD();a9=f1=bw;ag}e5}w aK&&de>0.45){km aQ aV;
e(B,h(24,bu[E]))hS E]ai d2>F+1&&m0(F+1,M))aL d2<F-1&&m0(M+1,F))bm aN!a9||g2||aK)km aR(N,F+2,J){C(N>a5[aV])aL;m0(d0;}kL=a9?0:5;bU kL>0)--kL w jQ&&(dz||mU||g2||kK<=0)cA X a9=rI(P,l,(dz||mU)?16:10);C(a9){f1=bw;iD();}kK=a9?0:5;bU kK>0)--kK w f1)bm T dM;bA q8(bL,H&a n1 C(ae){
at s A rJ[]={2,3,4,6,8};ec(cn?22:10)bT eh{A b1=bD bW 22),bW cn?160:95)),F;C(am&&d<6&&J>=30){A au=rJ[b3(5)],rf=bD 1,au-1)*J/au;F=cq(rf-b1/2+bD-8,8),1,J-b1+1)cI F=di-b1+1);H fd=(am&&(d&1))?(d%4==1?0.35:1.5)bN;C(o4(P,F,F+b1-1,a,fd,l)){bw;dh}cy{dt jg bk K=1;K<=J;
){aZ f{};A k=K;bI(k<=J&&!f.dm(P.V[k])&&!eL[P.V[k]]){f.fy(cM[P.V[k]]cH;++k m k-1>=K+1)jg.ba(K,k-1);K=(k==K)?K+1:k;}ec h(o(jg),cn?16:6)bT eh{q[F,N]=jg[b3(o(jg))];C(dI<8)z;C(dI>100){F=bD F,N-80);N=F+80;}H fd=am?(d%3==0?0.0:(d%3==1?0.35:1.2))bN;C(o4(P,F,N,a,fd,l)){
bw;dh}}}T dM;bA rV(bL,X aK,H&a n1 q cS=bQ s dt&a4 x ad()<l&&rO(P,a4,a,aK,l)){bw;dh}};C(J>=3 cA A aJ=bW cn?12:10),jf=j(2,aJ/2);dt a4 bk F=1;F<=J-aJ+1 bT;F+=jf){a4 ab bq(G,F,F+aJ)a4 .ba(G,G);cS(a4)m J>aJ){a4 ab aR(G,J-aJ+1,J)a4 .ba(G,G);cS(a4);
aN J>12 cA cS(lw(P,1,J,cn?13:12,a,aK,aE,0));cS(lw(P,1,J,12,a,aK,aE,1));q iE=gz(P,a,24);ec h(o(iE),cn?10:4)bT eh{aH av={iE[d]};A rM=ae?J:h(120,j(20,fR/2))bk Y=0;Y<o(av)&&o(av)<12;++Y){e(f,2)aQ P.V[av[Y]+f],count=f?cg[E]:bu[E];e(B,h(count,10)){
bl f?P.bH[dw[E]ai:P.bH[gf[E]ai-1 d2&&M<J&&abs(M-iE[d])<=rM&&find(d7(av),M)==av fn{av.a0(M);bm}aN o(av)<4)z;eR(d7(av));cS(oB(av.front()+1,av.back(),av));}ec(cn?16:8)bT eh{A b1=bD bW 18),J),F=di-b1+1);cS(lw(P,F,F+b1-1,cn?bD 11,13):11,a,aK,aE,d%4)ac T dM;
bA ix(bL,X aK n1 H dh C(!jQ&&J>=6 bT x rU(P,a,h(l,ad()+(hW)*0.55),aE,cn))bw;C((ae||fR>=60)bT&&q8(P,a,h(l,ad()+(hW)*0.45),aE,cn))bw m rV(P,aK,a,l,aE,cn))bw;T dM;aW oj(bL bd,dr&aE){b2 aY aP,eW[p];cP(aY,P.V);q np=bv&g3,A&eO,S&D){g3=eO=0;S i,k;ct cf=aY[G];eW[F]=G;
g3+=j(0,aB[F]-G)+j(0,G-a5[F]);}bC nC eW[E]>=eW[O])++eO;kS(aY,aw);};A g3,eO;S D;np(g3,eO,D);q jG=bv B,A M,S W){T(W>a2?(W-a2)*a8*100.0 bN)+B*5.0+M*20.0;};H bp=jG(g3,eO,D),cS=ad()bk B=0;!aM;++B x(B&255)==0 df>=l)aL;H ex=2.0*pow(2.5e-4,h(bx(ad()-cS)/j(1e-4,l-cS)));
A F=di),N=di);C((g3||eO)&&b3(4)){ec 8&&F>=aB[aY[F]]&&F<=a5[aY[F]]eh{A G=di);C(G<aB[aY[G]]||G>a5[aY[G]])F=G;}N=cq(bD aB[aY[F]],a5[aY[F]]),1,J)m F==N)z;bY(aY[F],aY[N]);A cE,dC;S b7;np(cE,dC,b7);H dV=jG(cE,dC,b7);C(dV<=bp||aE.rF()*ex<bp-dV){g3=cE;eO=dC;D=b7;
bp=dV w g3&&!eO&&dH&&ew(aY)){P.fN(aY);T;cy bY(aY[F],aY[N]);}aW mJ(bL bd,dr&aE,H ji=bx H hC=bx X aK=g){H cS=ad(),nj=l-cS;C(nj<=0.002||J<=2)T;bP V=P.V,*bH=P.bH;q jy=bv E){T bH[dw[E][aE.p8(cg[E])]];};q g9=bv E){T bH[gf[E][aE.p8(bu[E])]];};H i9,ln;C(aK){i9=j(bx 0.02*a2/gW));
ln=1e-4 cI{H dZ=j(hD*0.55,kk*0.7),ht=hu(hH;cK dS;ec 350&&dS bB<180 eh cf=di),E=aV,D;C(cg[E]&&(d&1)){D=jy(E)ce<F)++D;bU bu[E]){D=g9(E)ce>F)--D cI D=bD aO,aI)ce==F||D<aO||D>aI)z;hJ F,ko;H hs=hu(dL+bE,P.dN+cJ,ap+bF)-ht;C(hs<-1e-9&&hs>-0.2)dS.a0(-hs)m dS bB>=16){
A Z=o(dS)/2;il(dS fA,dS fA+Z,dS fn;dZ=dS[Z]*0.55;}dZ=cq(dZ,8e-5,0.04);i9=dZ*ji*0.68;ln=h(i9*0.4,j(1.5e-7,dZ*0.035*hC));}H hc=ap>a2?8.0+2.0*f5:1.0+f5,fc=ax mV=0.0;q oh=bQ){S Z=ek+dL;fc=Z>0?log((H)Z):-30.0;mV=Z>0?1.0/Z bN;};oh();q fw=bQ gT)->H{C(aK)T-(H)D;
H W=(i-dL)*mV,g5=(mV>0.0&&eK(W)<0.04)?(fc+W*(1.0-W*(0.5-W/3.0))):ge>0?log((H)ge)):-30.0);T g5-a8*D hL k-(D>a2?hc*(D-a2)*a8 bN);};H kM=fw(hH,ex=i9,h2=log(ln/i9),lF=0.0;A eo=0;S aT=ap;b2 ci aP;C(aK)cP(ci,V);at H ig[1025];C(ig[1]==0.0)eJ(Z,1024)ig[Z]=log(Z/1024.0);
q lp=bQ hI)->X{H f=fw(dL+bE,P.dN+cJ,ap+bF)-kM;C(f>=0.0)ag C(f<-12.0*ex r aG W=aE.iC();A Z=(A)(W>>54);H a3=(W&0xFFFFFFFFULL)*2.3283064365386963e-10;T(Z?ig[Z]+a3*(ig[Z+1]-ig[Z]):log((a3+1e-12)/1024.0))*ex<f;};q lg=bQ x aK){kM=-(H)ap;C(ap<aT){aT=ap;cP(ci,V);
cy{oh();kM=fw(hH;}e7};q iB=bQ eH)n4||(D>N?D>a5[b4]:D<aB[aV]))T;hJ N,ko;C(lp(af)&&iN){kx lg(ac;X f9=!jQ;A eV=350,dv=gp>=j(3,J/25)?600:900,jB=960,nU=jB+(de>0.65?240:(de>0.35?80:0));A qs=nU+(f9&&!dz?330:0);S fx=dL;A f8=o(j5);q m7=bQ){T pU);};q nf=bv E,A&y,A&t){
y=aO;t=aI;C(cX){aF(b,cD[E])y=j(y,cx+1);ky t=h(t,cx-1 ac;aH cp=f9?gz(P,d3(dL),44):aH{};aA(aG B=0;;++B x aK&&ap<=a2)aL w aK&&(B&63)==0){lF+=ap>a2;++eo m(B&4095)==0){H dD=ad();C(dD>=l)aL;H cR=(dD-cS)/nj;ex=i9*exp(h2*cR)w aK&&eo>0){H dP=lF/eo;lF=0.0;eo=0;
C(cR>0.88?(dP>0.0||ap>a2):dP>0.3)hc=h(1e6,hc*(cR>0.88?1.6:1.25));bn C(dP<0.08&&ap>=bg(0.97))hc=j(0.25,hc*0.85);kM=fw(hH m f9&&(B&16383)==0)cp=gz(P,d3(dL),44)w aK&&(B&65535)==0&&llabs(dL-fx)>j(5000LL,(ek+fx)/25)){fx=dL;hf(d3(dL)ac A Q=b3(qs);C(Q<eV)cf=m7(),E=aV,dl,D;
nf(E,dl);C(y>=t)z;C my[E])){C n2[E]){D=jy(E)ce<F)++D cI{D=g9(E)ce>F)--D m D<y||D>t)D=bD dl)cI{A f=b3(2)?J:bW j(8,fR/2));D=bD j(y,F-f),h(t,F+f));}iB(F,F,D);bU Q<dv)cf,N,D=-1,c=b3(100),K=o(cp)w ae&&!aK&&c>=48){A a9=bD 2,bW 4<<b3(4))),M=di-a9+1);iB(M,bD M,M+a9-2),M+a9-1);
z;bU f9&&K&&c<28){A G=cp[b3(h(K,18))],W=bb w bu[W])z;bl g9(W)d2>G+1){F=G+1;N=M-1;bU M<G){A Z=K>=2&&!b3(2)?cp[b3(K)]:bD M,G-1);F=M;N=(Z>=M&&Z<G)?Z:bD M,G-1);D=G cI z;bU K>=3&&c<60){fJ b3(100)<70?h(K,18):K,W=cp[b3(v)],a1=cp[b3(v)];C(W==a1)z;C(W>a1)bY(W,a1);
F=W+1;N=a1 cI{A W=b3(100),v=bD 2,j(2,h(J-1,W<45?5:(W<78?20:j(2,J/3)))));F=di-v+1);N=F+v-1;}A E=aV,O=b4 ce<1){C my[O])){C n2[O]){bl jy(E);D=M>N?M:M+1 cI{bl g9(O);D=M<F?M:M-1;cy D=(K&&!b3(2))?cp[b3(K)]:bD aO,fI);}iB(F,N,D);bU Q<jB)cf=m7(),E=aV,dl;nf(E,dl);C(y>=t)z;
A N=(!b3(5)&&F<t)?F+1:(my[E]))?(n2[E])?jy(E)+1:g9(E)-1):bD dl));C(N<y||N>t||N==F)z;C(F>N)bY(d0;C(N>a5[aV]||F<aB[b4])z;S af;lh(P,ea;C(lp(af)&&P.lZ(d0){P.lN(ea;lg();}bU Q<nU)cf=m7();C(F>=J)z;fJ bW a5[aV]);C(v<=F)z;
A N=(f9&&de>0.45&&b3(100)<70&&F>1&&bu[cv])?g9(cv):bD F+1,b3(2)?h(v,F+j(4,h(60,fR))):v);C(N<=F||N>v||F<aB[b4])z;S af;no(P,ea;C(lp(af)&&P.kI(d0){P.o3(ea;lg();cy{A W=di-1)w bu[V[W]])z;A a1=g9(V[W])-1;C(a1==W||!a1||!bu[V[a1]])z;A bf=g9(V[a1])-1;C(W<a1 x bf>a1)iB(W+1,a1,bf);
bn C(bf<W)iB(bf+1,W,a1);bU a1<bf&&bf<W)iB(a1+1,bf,W);aN aK x ap>aT)P.fN(ci);bU aM&&dY>=bg(0.94))f5=cq(0.5*f5+0.5*hc,ax 200.0);bn f5*=0.5;aW rD(bL bd,dr&aE){e4)T;hg(P,n,en(l,0.14),n);e4)T;ix(P,n,en(l,0.14),aE,n);e4)T;mJ(P,l,aE,bx bx n);e4){e7 T m ad()<l)hg(P,n,l,n);
aW rv(bL,dr&aE,A lx x J<8||lx<=0)T;C(ae&&de>0.5&&J>=16&&b3(3)!=0){A eN=bD 2,J/3),bs=bD eN+2,2*J/3),p4=bD bs+2,J-2);b2 a7 aP;kw;A Z=1;eJ(G,eN)l5 aR(G,p4+1,J)l5 aR(G,bs+1,p4)l5 aR(G,eN+1,bs)l5 S dS,dV,b7 fs;dB(a7,dS,dV,b7,a6);C(a6&&b7<=bg(1.04)){P.fN(a7);e7 T;
}}A lM=0,f8=o(j5);S op=bg(1.04);ec lx*14&&lM<lx eh{S af w dz&&!b3(2)){A g4=bD 1,h(gW/6),30)),F=di-g4+1),N=F+g4-1,D=bD aB[P.aV],a5[P.b4])ce>=F&&D<=N)z;hJ N,D,eb);C(iN){jT(P,eb,af);C(ap+bF<=op){kx e7++lM;}cy cf=pU-1);A E=P.aV,t=bW aI);C(cX)ky C(P.cx-1<t)t=P.cx-1;
C(F>=J||eL[E]||t<=F)z;A N=bD F+1,t);C(eL[P.b4])z;C(P.lZ(d0){lh(P,ea;C(ap+bF<=op){P.lN(ea;e7++lM;}}}}aW hd(bP V){at char bj[1<<16];char*M=bj;ct{C(G>1)*M++ =' ';A O=bb+1,iX=0;char d[8];bI(O){d[iX++]=(char)('0'+O%10);O/=10;}bI(iX)*M++ =d[--iX];}*M++ ='\n';
fwrite(bj,1,(h9)(M-bj),stdout);}dE gg{gr V;n8 a6=g,f0=g;bc av=-1;A ca=0;};dE nt{H ey,qE;};dE ns{H ey;bP rk;};H nn hR,A,bG*M){A Q=*(bP)M;T Q==0?-(H)aI*1e6-gX:Q==1?(H)aO*1e6+gX:Q==2?-(H)gX:Q==3?(H)gX:Q==4?-(H)gq[E]:(H)gq[E];}H qN hR cR,A G,bG*M){s q&D=*(s nt*)M;
T(cR<J?aa(cR,E,D.ey)bN)-D.qE*0.002*gq[E]/J+(aI-G<5?1e-4/j(1,aI-G+1)bN);}H qL hR cR,A,bG*M){s q&D=*(s ns*)M;T((cR<J&&D.rk[cR]==E)?10.0 bN)+(cR<J?aa(cR,E,D.ey)bN)-0.0004*(am?(H)gq[E]:0.5*(aO+aI))/J;}H qO hR,A,bG*M){T-gq[E]+((dr*)M)->k0()*100.0;aW l7(fk,bP F,A ca){
gg K;cP(K.V b8,F);K.ca=ca;dB(K.V b8,kz,K.a6)w K.a6)T;K.f0=K.dH;C(K.f0){K.av=dy(kz);kd(K.V b8,kz);}aD.a0(cc(K))bO X qD(s gg&F,s gg&N){T F.f0!=N.f0?F.f0>N.f0:(F.f0?F.av>N.av:F.D<N.D);aW lv(fk){bq(B,1,o(aD)){gg G=cc(aD aX;A Y=B;bI(Y>0&&qD(G,aD[Y-1])){aD[Y]=cc(aD[Y-1]);
--Y;}aD[Y]=cc(G);}aW oV(fk,bP a7,e9 l,A ca,A fX,X pz){hK dB(a7,fm;C(a6){gU,ca);T;}b2 an aP,bK[p],dC[p];C(cX){H az=am?(pz?a8*3.0:a8)bN;e(f,2){cP(an,a7);ct bK[an[G]]=G;A K=f?-1:1;bV aQ eS[f?J-1-B:B],Q=f?J+1:0,M=bK[E];aF(b,(f?cN[E]:cD[E]))Q=f?h(Q,bK[b]):j(Q,bK[b]);
C(f?(M>Q):(M<Q)){A N=Q,c=f?j(1,aO):bW aI);H ar e8;S hh=0,eQ=0 bk Z=M+K;f?(Z>=c):(Z<=c);Z+=K){A b=an[Z];hh+=as[b];eQ+=b6[b];C(f?(Z<=Q):(Z>=Q)){A W=f?an[Z-1]:b,a1=f?b:an[Z+1];S bF=f?(aS*eQ-al*hh):(al*hh-aS*eQ);H bt=aa(W,E,a)+aa(E,a1,a)-aa(W,a1,a)-az*bF;C(bt>ar){
ar=bt;N=Z;}}}aA(A G=M;G!=N;G+=K){an[G]=an[G+K];bK[an[G]]=G;}an[N]=E;bK[E]=N;}}dB(an,fm;C(a6 x D>a2&&am)k3(an);l7(aD,an,ca)fK fX>0){fill(dC,dC+J,-1);bq(G,1,J)C(!eT[a7[G]][a7[G+1]])dC[a7[G]]=a7[G+1];ns ho{a,dC};
C(jA(an,n,qL,&ho,fX,l))l7(aD,an,ca ac bX S mH(fk,s aH&fQ,H a,A ca bd,cK*rr fG,cK*rs fG x fp)T-1;aH jw w lV(fQ,a,ax jw,l,-1,-1,rr,rs))T-1;S i=0;cb+1<J;++B)i+=bJ[jw ai[jw[dK];b2 a7 aP;kw;bV a7[dK=jw[B];C(ae){lS(a7);gU,ca);C(de>0.7){gB(a7+1,a7+J+1);lS(a7);gU,ca+100);
cy oV(aD,a7,a,l,ca,40,g);T i;aW pq(fk,s co&hw,e9 l,A ca,H fd x fp)T;b2 a7 aP;kw;bl 1;fq i:hw){aH K;A k=M>1?a7[M-1]:-1;C(o(i)<=1||!lV(i,a,fd,K,l,k,-1))K=i;aF(E,K)a7[M++]=E m M==J+1)oV(aD,a7,a,l,ca,(!g8||!cX)?32:0,n);aW p7(fk,e9 l,s cK&c6,s cK&cs){X nN=(o(c6)>=J&&o(cs)>=J);
at X dP[p];A mk ft{dP[B]=((b6[B]*lz+as[B]*kc)*a8<0.02);mk+=dP[B];}cK o6=c6,o7=cs;q k4=bQ co gw,H az,A ca,H fd,X rR=g x!nN||gw bB<2||fp)T;b2 hm[p];S d8[32],cV[32],bz[32],eQ[32];H pp[32],hy[32],e1[32],h5[32]bk c7=0;c7<4 cz c7){A br=o(gw);C(br<2||br>32)aL;e(D,br){
d8[D]=cV[D]=0;aF(E,gw[D]){hm[E]=D;d8[D]+=aS;cV[D]+=al;}}bz[0]=eQ[br-1]=0;bq(D,1,br)bz[D]=bz[D-1]+d8[D-1];fz(D,br-2,0)eQ[D]=eQ[D+1]+cV[D+1];X jc=(c7==0&&mk>0&&mk<J/2);co ox(br);A c0=0;bC{e(D,br)hU=hy[D]=e1[D]=h5[D]e8;gd C(O!=E&&(!jc||!dP[O])){A D=hm[O];
H hG=aa(O,E,a)+o6[O],kj=aa(E,O,a)+o7[O];C(hG>hU){hy[D]=hU;hU=hG;bU hG>hy[D])hy[D]=hG;C(kj>e1[D]){h5[D]=e1[D];e1[D]=kj;bU kj>h5[D])h5[D]=kj;}A aT=hm[E];H ar e8;e(D,br)C(hU>-1e29){S ro=d8[D]-(hm[E]==D?aS:0),V=cV[D]-(hm[E]==D?al:0);
H qj=(rR&&hy[D]>-1e29)?(0.5*(hU+hy[D]+e1[D]+h5[D])):(hU+e1[D]);H bt=qj-az*a8*(al*(bz[D]+(ro>>1))+aS*(eQ[D]+(V>>1)));C(bt>ar){ar=bt;aT=D;}}c0+=(aT!=hm[E]);ox[aT]fH}gw ab aA(q&i:ox)C(!i c9)gw.a0(cc(i))w c0)aL m gw bB>=2)hT gw,a,l,ca,fd);};co a4;cb<J;){A Y=B+1;
bI(Y<J&&as[bS ai*b6[bS by==as[bS by*b6[bS ai)++Y;a4 .ba(bS+B,bS+Y);B=Y m a4 bB>=2&&a4 bB<=32){hT a4,a,l,31,0.0);C(a4 bB<=16 x nN cA A K=J+1;cK Q(K*K,0.0),hq,hr;aH c;bV{Q[B*K+B]=1e18;jL B!=Y)Q[Y*K+B]=-aa(B,Y,a);}Q[J*K+J]=1e18;C(kW(K,K,Q,c,l,&hq,&hr))bV{o6[iL c6[B]+hr aX;
o7[iL cs[B]+hq aX;}}k4(a4,bx 30,ax g);k4(a4,bx 130,ax n ac aA(A au:{2,3,4,6,8,12,16})C(au*3<=J cA co c5;e(B,au)c5 .ba(bS+B*J/au,bS+(B+1)*J/au);hT c5,a,l,32+au,0.25);C(au<=3 bT)hT c5,a,l,160+au,1.8);C((au==2&&fh<bg(0.75))||(au>=3&&au<=8)){k4(c5,bx 140+au,0.35,g);
C(au<=6)k4(c5,2.2,150+au,0.6,g)m au==8)aA(A a3=0;a3<3 cz a3){H da=(a3==0?0.005:(a3==1?0.02:0.06))*a2;co gQ;cb<J;){aH i;S nL=0,nM=0,iu=0;bI(B<J)aQ bS[B];S gO=aS*nM-al*nL w i c9&&iu+gO>da)aL;iu+=gO;nL+=aS;nM+=al;i fH++B;}
gQ.a0(cc(i))m gQ bB>=2&&gQ bB<=40)hT gQ,a,l,170+a3,0.4 ac aW rw(fk,H&a bd){aH fQ(J);iota(d7(fQ),0);cK c6,cs,kZ,ka;S gy=mH(aD,fQ,a,20,l,&c6,&cs);C(gy>=0&&a*(ek+gy)<0.94 cA H y=a,t=h(a*25.0,d3(gy));bc c3=aM?cO:-1.0L;cb<(ae?7:4)&&t>y*(ae?1.015:1.05)bT;++B){H Q=iH;
S i=mH(aD,fQ,Q,29,l,&kZ,&ka);C(i<0)aL;(Q*ge)<1.0?y:t)=Q eE&&cO>c3){c3=cO;c6=kZ;cs=ka;}}a=iH;C(ae bT&&mH(aD,fQ,a,29,l,&kZ,&ka)>=0){c6=cc(kZ);cs=cc(ka);aN ae&&am&&J>=20)p7(aD,a,l,c6,cs)w ae cA q iY=bQ s co&hw,A ji x hw bB<2||fp)T;bl 1,cZ=0;fq i:hw){A K=o(i),t=M+K-1;
cZ=j(cZ,K);aF(E,i)C(aO>t||aI<M)T;M=t+1 m M!=J+1||cZ<4)T;hT hw,a,l,ji,am?0.25 bN);C(am&&cZ>=24 cA co a4;X b1=g;fq i:hw){A K=o(i);X mS=(K>=24);C(mS&&cX){aZ f{};aF(E,i)f.fy(cM[E]cH;aF(E,i)C(f fE){mS=g;aL;aN!mS){a4 .a0(i);z;}b1=n;q F=i;eR(F b8,F b8+K,iT);a4 .ba(F fA,F fA+K/2);
a4 .ba(F fA+K/2,F fn m b1)hT a4,a,l,ji+2,0.35 ac;A nO=0 w g8){b2 ez aP,d9 aP;dT(ez eD(A)fF;dT(d9 eD(A)fF;bV{++ez[aB ai;++d9[a5 ai;}ct{ez[G]+=ez[cG;d9[G]+=d9[cG;}co jJ;A eO=0;ct C(ez[G]==G&&d9[G]==G){aH N;bV C(aB[B]>eO&&a5[B]<=G)N.a0(B);jJ.a0(cc(N));eO=G m jJ bB>=2&&jJ bB<=40){
nO=o(jJ);iY(jJ,50);aN cX cA A Q=*max_element(g1,g1+J);C(Q>=1&&Q<=30&&Q+1!=nO){co fc(Q+1);bV fc[g1 ai.a0(B);iY(fc,56);aN am&&J>=20&&gI<=J&&g8&&!cY bT)p7(aD,a,en(l,0.22),c6,cs ac X i8(bP h7,bP i5,H a);bX bG rx(fk,H a,X c7,dr&aE){b2 a7 aP,eU aP;
H l=dJ*0.56,eM<=64?h(0.95,d6*0.25):h(1.32,d6*0.34));X qJ=(!ae&&(c7||(am&&eM<=64)))||(ae&&c7&&am);C(qJ cA H ci=aM?ef:a,mY=0.02;n8 kg=g;A q9=j(512,96000000/gW*36));q hY=bQ H gM,H az,A qp,X h0,A kb,H rc,A qk,X fV,A*p3 fG x fp r X E=g;
H ni=0.0 w lD(gM,2.0e-6,az,h(qp,q9),h0,a7,aw,l,&E,rc,qk,fV,&ni)r mY=j(0.008,ni)ce>a2&&am){k3(a7)fs;dB(a7,fm;}gU,kb);kg=E;C(p3)cP(p3,a7);ag};C(eM<=64){A gj=cq(450000/gW*j(8,eM)),220,900);H md=(c7&&am)?0.5 bN,mi=am?a8 bN;A j8=c7?2:0;q kB=bQ H F){T c7?F bN;}
;X f6=hY(kB(ci),mi,gj,n,70,md,c7?1:0,g,eU);H gn=mY eE)ci=ef;A fT=gj w kg cA fT=cq((A)(gj*((hW)*0.45/gn)),gj+120,eM<=40?18000:4000);f6=hY(kB(ci),mi,fT,n,71,md,j8,g,eU)||f6 eE)ci=ef m f6&&kg&&dH cA H kC=d3(i);X q0=(a2==eX);cb<(c7?3:1)bT;
++B x!hY(kB(kC),a8,j(3000,fT),q0,73+B,ax 0,g)||!kg||D>a2)aL w c7){he=n;bm H cL=d3(i);C(eK(cL-kC)<=kC*1e-7){he=n;bm kC=cL;aN!he cA A lX=cq((A)(gj*((hW)*0.85/gn)),220,h(fT,2400));C(hY(kB(ci),mi,lX,n,72,md,j8,n)&&f6)i8(eU,a7,ci);
C(am&&c7 cA gZ a8*3.0,h(1100,gj*2),n,76,bx 2,g)eE&&dY>=bg(0.96)bT)gZ a8*10.0,h(900,gj*2),n,77,bx 2,g);}cy{H qP=l;l=en(l,0.52);X oq=!ae&&hY(a,ax 1400,n,78,ax-1,g);l=qP;A gx=ae?180:(cY?320:(eM<=120?640:380));H qv=mP>bg(0.95)?5.0:(mP>bg(0.85)?2.0:1.0);
H jp=am?(cY?a8*qv:a8)bN,rb=am?(cY?0.0:0.75)bN;bc cQ=aM?cO:-1.0L;X f6=gZ jp,gx,n,70,rb,cY?0:1,g,eU);H gn=mY;S oo=D;X q6=f6&&cQ>0.0L&&(ae?(D>a2||dy(aw)<cQ*0.992L):((!cY||oq)&&dH&&dy(aw)<cQ*0.975L))eE)ci=ef w q6 cA H c=hW;
A nm=(A)(gx*(c*0.45/gn)),ik=(A)(gx*(c*0.80/gn)),fT=gx,j8=cY?0:2;H ow=cY?((!f6||oo>a2)?jp*1.8:j(a8,jp*(oo<bg(0.995)?0.65:0.80))):jp;H ov=am?(cY?0.0:1.0)bN;C(nm>=gx+60||(cY&&ik>=220)){fT=cq(nm,h(ik,cY?220:gx+60),h(ik,cY?1400:2200));f6=gZ ow,fT,n,71,ov,j8,g,eU)||f6 eE)ci=ef;
}H eP=hW;C(eP>=gn*0.40){A lX=cq((A)(gx*(eP*0.85/gn)),180,h(fT,cY?1100:1600));C(gZ ow,lX,n,72,ov,j8,n)&&f6)i8(eU,a7,ci)m am&&!cY&&aM&&dY>=bg(0.96)bT)gZ a8*3.5,h(1000,fT),n,76,bx 2,g);C(dz&&aM&&am&&!oq){l=dJ*0.64,1.05)fs=gZ 2*a8,800,n,79,bx 2,n,eU);
C(gZ 2*a8,720,n,79,bx 2,g)&&a6)i8(eU,a7,ci ac aN aD c9){gg K;K.V[0]=K.V[J+1]=J;bV K.V[dK=eS[B];dB(K.V b8,kz,K.a6);aD.a0(cc(K));}lv(aD)w aM){p9(n,dJ*0.52,0.15));la();C(cX)na(dJ*0.56,0.12));H ff=dJ*0.62,0.22)bk Z=0;Z<3 df<ff;++Z){A Q=Z==0?4:(Z==1?2:5);
C(jA(a7,Z<2,nn,&Q,128,ff))gU,80+Z);}lv(aD)bk c=0;!aM df<d6*0.90;++c){A hz=h(c,o(aD)-1);l3 aD[hz].V b8)w aD[hz].a6)oj(P,dJ*0.94,0.6),aE);bn{rD(P,dJ*0.90,0.45),aE);e4&&ew(P.V))aL;C(c>=2&&!aM)oj(P,dJ*0.94,0.6),aE)m c>=6&&!aM df<d6*0.88&&jA(a7,n,qO,&aE,32,dJ*0.90,0.08))){
gU,85+c);lv(aD)fK aM&&am&&dY>=bg(0.988)){H ar=ax ht=hu(fO,kD,0);fq aU:aD)C(!aU.f0&&aU.a6&&aU.D>dY){H nb=(aU.D-dY)*a8,hs=hu(aU.i,aU.k,0)-ht;C(nb>1e-4&&hs>0.0)ar=j(ar,hs/nb);}f5=cq(ar-bx ax 40.0);C(dY>=bg(0.995))f5=j(f5,3.0);}bA i8(bP h7,bP i5,H a){b2 g0 aP,lH[p][2],es[p][2],a7 aP;
at S c5[p][2],dU[p][2],aT[p][2];at int8_t p6[p][2],b5[p];A Q=0,f=0;g0[0]=0;aG pH=0,pI=0,hj=0,ob=0;ct{pH^=kl[h7[G]];pI^=kl[i5[G]];hj+=mw[h7[G]];ob+=mw[i5[G]];C(pH==pI&&hj==ob)g0[++Q]=G m Q<2 r S pE=gs;e(B,Q){A y=g0[B]+1,t=g0[dK;aR(G,y,t)C(h7[G]!=i5[G]){++f;
bm e(D,2){bP Z=D?i5:h7;S W=pE,aU=0,i=0,k=0;aR(G,y,t)aQ Z[G];aU+=al*W+gt[E]*aS;W+=aS;C(G<t){i+=bJ[E][Z[G+1]];k+=bh[E][Z[G+1]];}}c5[eA=i;dU[eA=k;aT[eA=aU;lH[eA=Z[y];es[eA=Z[t];}aR(G,y,t)pE+=as[h7[G]]m f<2 r kw;X dM=g;bc c3=aM?cO:-1.0L;q mB=bQ H az,S&c2,X&e2)->X{
q iV=bv B,A D){T a*c5[eA hL dU[eA-az*aT[eA;};H ao[2]={iV(0,0),iV(0,1)};bq(B,1,Q){H b0[2];e(D,2){H ib=ao[0]+aa(es[B-1][0],lH[eA,a),ic=ao[1]+aa(es[B-1][1],lH[eA,a);p6[eA=ic>ib;b0[D]=j(ib,ic)+iV(B,D);}ao[0]=b0[0];ao[1]=b0[1];}A D=ao[1]>ao[0],dq=0;fz(B,Q-1,0){
b5[B]=(int8_t)D;dq|=1<<D;C(B)D=p6[eA m dq!=3){c2=0;e2=g;e5}e(B,Q)i1(a7+g0[B]+1,(b5[B]?i5:h7)+g0[B]+1,fu(A)*(g0[dK-g0 aX);S i,k fs;dB(a7,i,k,c2,a6);e2=a6&&c2<=a2;C(e2){kd(a7,i,k,c2);bc M=dy(i,k,c2)d2>c3){c3=M;bw;}}T a6;};S c2=0;X e2=g;C(mB(a8,c2,e2)&&!e2&&c2>a2){
H y=a8,t=a8*2.5 bk K=0;K<10&&!e2;++K){mB(t,c2,e2)w e2){y=t;t*=3.0;aN e2)e(K,6){H h3=iH;mB(h3,c2,e2);(e2?t:y)=h3;}}T dM;aW rC(A jv bd){gr oU=l6,ck,dl,oR;A oQ=jv<2?13:22;X iv=jv&1;ct aQ oU[G];oR[E]=iv?J+1-G:G;y[E]=aO;t[E]=aI;aO=j(aO,G-oQ);aI=h(aI,G+oQ);}S aw;
H gM=ef;H az=iv&&dY>bg(0.99)?h(lb(),5*a8):a8 fs=lD(gM,2e-6,az,jv<2?480:300,g,ck b8,aw,l,nullptr,ax 0,iv,nullptr,oR b8,hD*(jv<2?0.12:0.23));bC{aO=y[E];aI=t[E]m a6)i8(ck b8,oU b8,gM);aW qu(fk,H a,X c7,dr&aE x c7)hf(aM?ef:a);A dZ=(!aD c9&&aD[0].f0)?aD[0].ca:0;
be<gr>gE eE)gE.a0(l6);fq aU:aD x!aU.f0&&aM)z fs=n;fq K:gE){A f=0;ct f+=(K[G]!=aU.bb);C(f<j(4,J/10)){a6=g;aL;aN a6){gE.a0(aU.V);C(gE bB>=4)aL;aN gE c9)gE.a0(aD[0].V);be<pair<bc,gr>>bi;q k5=bQ s bL x ap>a2)T;H F=d3(dL);fq k:bi)i8(P.V,k.el b8,F);bc av=dy(hH;
A h3=j(6,J/15),ez=-1,bo=J+1,ev=-1;e(B,o(bi)){A f=0;ct f+=(bi[fD[G]!=dG);C(f<bo){bo=f;ez=B m ev<0||bi[B].dO<bi[ev].dO)ev=B;}q dq=bQ){gr W;cP(W b8,P.V);T make_pair(av,W);};C(bo<h3 x ez>=0&&av>bi[ez].dO+1e-12L)bi[ez]=dq();bU o(bi)<6)bi.a0(dq());
bn C(ev>=0&&av>bi[ev].dO+1e-12L)bi[ev]=dq();};H l=dJ*0.54,0.24);cb<o(gE)bT;++B){H K=en(l,B?0.045:0.12);l3 gE[B]b8);e4){hg(P,g,ad()+(K-ad())*0.55,g);ix(P,g,K,aE,g);k5(P);aN aM&&c7)hf(ef);X lO=((dZ>=20&&dZ<60)||(dZ>=120&&dZ<180))&&ae&&!am&&de<=0.70;
X mL=(eX>=bg(0.997))||(gp>J/2)eE&&((!lO&&!dz&&!mL)||de>0.65)df<d6*0.72){X a9=(de>0.65);H E=a9?h(1.57,(d6-ad())*0.75):h(2.38,(d6-ad())*0.81);C(E>0.04){l3 d1);mJ(P,ad()+E,aE,a9?0.65:0.55,a9?0.15:0.30);C(ap>a2&&ap<=bg(1.04)){k3(P.V);P.mC();}e4 df<d6-0.05){hg(P,g,dJ-0.04,0.08),g);
k5(P)m c7)hf(ef ac H oe=(lO||mL)?0.06:(dz?0.16:0.22),c1=(lO||mL)?0.12:(dz?0.28:0.45);l=d6-0.01;iR aY;hV aM?d1:aD[0].V b8);S fc=fO;bc jk=cO;A a4=0,e3=0;H mr[]={0.30,0.70,1.35};A iX[]={0,3,7};bI(ad()<l){++e3;C(c7&&aM&&J>=40 df+0.14<l x!ae&&eM>25&&e3%4==2&&e3<16)rC(e3/4,en(l,0.26));
C(fR>=50&&e3%5==1&&e3<18&&(ae||e3>1)){hV d1);qf{aY,ef,en(l,0.065)}.rG(ac H g5=hW;C(g5<0.012)aL;H K=h(0.24,g5),j3=ad()+K;C(a4>=2&&e3%3==2&&bi bB>=2){aH i;e(B,o(bi))C(!aM||bi[B].dO>=cO*0.985L)i.a0(B);C(i bB>=2)hV bi[i[b3(o(i))]].el b8);bn C(aM)hV d1);bU aM)hV d1);
A G=(e3-1)%3,bK=iX[G]+(a4>=3?h(10,a4):0);C(bK>0&&e3>1)rv(aY,aE,h(bK,j(4,h(20,J/8))));H go=(a4>=3&&e3%3==0)?j(c1,0.42):c1;bc ff=cO;C(go>0.04)mJ(aY,ad()+K*go,aE,mr[G],0.25);X og=aM&&cO>ff+1e-12L;ff=cO;C(aY.dn>a2&&aY.dn<=bg(1.04)){k3(aY.V);aY.mC()m aY.dn<=a2 df<j3){
hg(aY,g,ad()+(j3-ad())*0.50,a4>=2||e3==1);ix(aY,g,j3,aE,n);k5(aY);bU aM df<j3){hV d1);ix(aY,g,j3,aE,n);k5(aY);}X hG=aM&&cO>ff+1e-12L;C(og||(go>=0.12&&hG&&bK>0))c1=h(0.65,c1*1.25+0.06);bn C(go>0.04)c1=j(oe,c1*0.78);C(hG&&!og&&!bK)c1=j(oe,c1*0.88)eE&&cO>jk+1e-12L){
jk=cO;a4=0;C(c7&&llabs(fO-fc)>j(2000LL,(ek+fc)/50)){fc=fO;hf(ef);cy{++a4 eE cA hV d1);hg(aY,g,en(l,0.05),a4%2==0);ix(aY,g,en(l,0.06),aE,n);C(cO>jk+1e-12L){jk=cO;a4=0;aN a4>=8)a4=0;}}b2 a7 aP;C(ae&&aM){cP(a7,d1);lS(a7);ew(a7)m aM){hK C(!dB(d1,fm){aM=g;fq aU:aD)C(ew(aU.V b8))bm}
}d4 A gA(H W,A t){T(A)cq(floor(W*t+0.5),ax(H)t);aW qw(A gG,A gF){h9 m3=0,kb=(h9)((41.5+3*gF)*1048576);PRB_PF(m3);C(kb>m3){h9 aC=kb-m3;char*M=(char*)malloc(aC)d2){aA(h9 B=0;B<aC;B+=4096)M[B]=(char)B;M[aC-1]=1;volatile char K=M[aC/2];(bG)K;free(M ac H aj=0,ie=0;
PRB_TM(aj,ie);H rP=1327.0+70.0*gG-ie*0.5;volatile aG W=0;bI(aj<rP){e(B,200000)W=W+(aG)B;PRB_TM(aj,ie);}aW prb_run(){A gG=0,gF=0,rj=gW-1);C(PRB_MODE==1){gG=J<=50?(J+2)/5:h(35,10+(J-41)/18);H c=(H)gI/gW);A dR=gI==0?0:gI>=4900?9:1;aA(H d=0.25;dR>=1&&dR<8&&c>d;
d*=2)++dR;A aK=0;S iW=0;X dD=n;bV{aK+=i3[B]==i4[B];iW+=i4[B]-i3[B]+1;dD=dD&&i3[B]==1&&i4[B]==J;}H b=(H)iW/gW)/gW);gF=6*dR+(dD?0:aK>=j(3,J/25)?5:b>0.5?1:b>0.2?2:b>0.05?3:4)m PRB_MODE==2&&J>2){S d9=0,W=gs;nB bS[B];d9+=al*W+gt[E]*aS;W+=aS;}H d=d9>fh?(H)(a2-fh)/(H)(d9-fh):1e9;
gG=d<=0?0:gA((log10(d)+5.0)/8.75,35);gF=gA((H)fh/a2,59)m PRB_MODE==3&&aM){gG=gA(kD/1000.0/rj,35);gF=gA((H)dY/a2,59)m PRB_MODE>=4&&J>1){H D=0,iy=0,iz=0,oF=0,p2=0,f7=0,eP=0,oa=0,c1 ft jL B!=Y){H M=bJ[dj/1000.0,Z=bJ[Y][B]/1000.0,c=bh[dj/1000.0;D+=1;iy+=M;iz+=M*M;
oF+=M*Z;p2+=M>0;f7+=c;eP+=c*c;oa+=c>0;c1+=M*c;}H i2=iy/D,bR=iz/D-i2*i2,jo=f7/D,pB=eP/D-jo*jo;C(PRB_MODE==4){gG=gA(i2/100,35);gF=6*h(9,(A)(10*p2/D))+gA(bR>1e-9?j(ax(oF/D-i2*i2)/bR):bx 5)cI{gG=gA(jo,35);
gF=6*h(9,(A)(10*oa/D))+gA(bR>1e-9&&pB>1e-12?((c1/D-i2*jo)/jU(bR*pB)+1)/2:0.5,5 ac fflush(stdout);qw(gG,gF ac A qz(){using namespace oA;nv=lk::now();at qe jS;J=(A)eZ;C(J<=0)T 0;gs=eZ;a2=eZ;hX=(J+63)>>6;a8=1.0/a2;bV{nx[B]=jS.mf();as[B]=eZ;b6[B]=eZ;gt[B]=eZ;
ek+=nx[B];lj+=b6[B]*gs+gt[B]*as[B];lz+=as[B];kc+=b6[B];}lo=ek+100000LL*(J-1);bV e(Y,J)bJ[dj=jS.mf();bV e(Y,J)bh[dj=(f2)jS.mf();gI=(A)eZ;m2 .h8(gI);e(B,gI)aQ(A)eZ-1,O=(A)eZ-1;m2[B]={E,O};cN[jN;cD[O]fH}bV{i3[B]=aB[B]=(A)eZ;i4[B]=a5[B]=(A)eZ m J==1){A M[3]={
1,0,1};hd(M);T 0 m J==2){A eN[4]={2,0,1,2},bs[4]={2,1,0,2};ew(eN);ew(bs);hd(aM?d1:eN);T 0;}dr aE(0x2291A20261217ULL^(aG)(J*1000003+gI)^(aG)a2);bV{kl[B]=aE.iC();mw[B]=aE.iC();}iota(bS,bS+J,0);eR(bS,bS+J,iT);S mE=0;{S ho=gs,oS=gs;fh ft aQ bS[B],O=bS[J-1-B];
gX=B;fh+=al*ho+gt[E]*aS;ho+=aS;mE+=gY*oS+gt[O]*fr;oS+=fr;}}am=((mE-fh)*a8>0.002)||(mE>a2);p9(g,h(d6*0.08,0.25));la();S iW ft iW+=a5[B]-aB[B]+1;fR=(A)(iW/J);mU=(fR<=j(12,J/5));eM=0;ct{A D ft C(aB[B]<=G&&a5[B]>=G)++D;eM=j(eM,D);}g8=n;cb<J&&g8;++B)C(i3[B]>1||i4[B]<J)g8=g;
ae=!cX&&g8;H ok=1.0/j(bx(H)(ek+50000LL*(J-1)));{H iy=0,iz=0,oc=0,f4=1e30,cZ e8;A db=0,jf=J>200?2:1;cb<J;B+=jf)aA(A Y=B+1;Y<J;Y+=jf){H F=aa(B,Y,ok),N=aa(Y,B,ok);iy+=F+N;iz+=F*F+N*N;oc+=eK(F-N);f4=h({f4,F,N});cZ=j({cZ,F,N});db+=2 m db){H Q=iy/db,jb=jU(j(ax iz/db-Q*Q));
kk=jb>1e-12?jb:(cZ-f4);de=jb>1e-12?cq(1.0-(oc/(db/2))/(1.5*jb),ax 1.0)bN;}}X fY=(kk>1e-12)w fY){cb<J&&!fY;++B)jL B!=Y&&(bJ[dj||bh[dj)){fY=n;aL;aN J<=18||eM<=14){rL(qV,h(d6*0.50,1.5))eE&&he){hd(d1);T 0;aN cX)na(dJ*0.20,0.35));bn bV gq[B]=hZ[B];be<gg>aD;A a7 aP;
H l=dJ*0.22,0.30);i1(gh,cX?eS b8:bS,fu(A)*J);S aT=1LL<<62;e(B,6)C((B<4||cX)&&(B<2||ad()<l)&&jA(a7,!(B&1),nn,&B,B<2?0:64,l)){gU,B+1)w aD c9&&aD.back().D<aT){aT=aD.back().D;i1(gh,a7+1,fu(A)*J);aN!ae&&am)nS();C(fY)qC();S g7 ft{kX Q=0;jL!eT[dj)Q=j(Q,bJ[dj);g7+=Q;
}H a=d3(g7);C(fY){hf(a);H qF[]={ax 0.25,bx 4.0,16.0};cb<(am?5:2)df<d6*0.22;++B){nt D{a,qF[B]};C(jA(a7,n,qN,&D,32,d6*0.25))gU,10+B);aN!fY&&aM&&dY<=eX){hd(d1);T 0;}l=dJ*0.30,0.50);C(fY bT)rw(aD,a,l);rx(aD,a,fY,aE)eE&&he){hd(d1);T 0;}qu(aD,a,fY,aE);hd(aM?d1:aD[0].V b8);
T 0;}A main(){A c=qz();oA::prb_run();T c;}
