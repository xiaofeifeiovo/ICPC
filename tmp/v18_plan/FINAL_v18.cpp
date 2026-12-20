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
#define bd __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bd __attribute__((noinline))
#else
#define bd
#endif
#define A if
#define B int
#define H double
#define W return
#define j false
#define X bool
#define o true
#define i min
#define aG for
#define g max
#define v const
#define cx else
#define r auto
#define b9 void
#define a0 push_back
#define al static
#define aU break
#define z continue
#define dG inline
#define pb data
#define n2 clear
#define iH long
#define bc vector
#define pd size
#define bQ while
#define bW swap
#define bg emplace_back
#define ed second
#define hU sizeof
#define n4 begin
#define pc empty
#define ej reserve
#define pe move
#define d2 clamp
#define dl memset
#define d6 struct
#define dV first
#define ev int16_t
#define f4 sort
#define gf fabs
#define jM sqrt
#define gJ __builtin_popcountll
#define gB reverse
#define h5 resize
#define hq memcpy
#define jC nth_element
#define im uint8_t
#define jQ __builtin_ctz
#define jR __builtin_ctzll
#define kI constexpr
#define b(i,n) for(int i=0;i<(n);++i)
#define aC(i,v) for(int i:v)
#define aS(i,a,b) for(int i=(a);i<=(b);++i)
#define eE(i,n) for(int i=1;i<=(n);++i)
#define bo(i,a,b) for(int i=(a);i<(b);++i)
#define dR(v) v.begin(),v.end()
#define gF(i,a,b) for(int i=(a);i>=(b);--i)
#define aI &&ab()<k
#define ad bJ,cH,bK
#define dY &&ab()
#define cF B F,B M
#define au h,l,D
#define aa }bd b9
#define eQ Y,a1,be
#define am b(C,J)
#define q )W j;
#define aY as[E]
#define ca aG(B C=0;C
#define dz W j;
#define dX c=cw(P.ec);
#define an b8[E]
#define ao P.db
#define bC b(E,J)
#define aE [p+1]
#define bD .pb()
#define fA ;Y;Y&=Y-1)
#define dZ aD.n1(1,J
#define aJ a4[E]
#define bI aD.n1(
#define ba T[G]
#define cd std::pe
#define aN a9[E]
#define eV aG(B f=0;f<
#define bE }bd X
#define aQ [p+2]
#define fj b(Z,hT)aG(aM
#define ae .n2();
#define kg v B*T=P.T,*bL=P.bL;X dF=j
#define aX T[F]
#define bT }cx A(
#define cq eE(G,J)
#define e1 A(ao<=a5
#define aF W o;
#define bN .Z[Z]
#define cr T[F-1]
#define eR aS(G,F,M)
#define hD P.ec,P.dH,ao)
#define aV {B E=
#define bG ;}dG
#define gT S h,S l,S D
#define bS aD.n3
#define bi E][O]
#define ke D,eQ);S ad;jL(P,eQ,ad)
#define hE S bJ,S cH,S bK
#define bs [&](B
#define d8 T[M+1]
#define fi bc<ge>&aB
#define bH .pd()
#define eS {B N=bL
#define aT }}A(
#define b3 T[M]
#define n ;}A(
#define eT F,M,ad)
#define eU jK.pg()
#define mn E]bN;Q;Q&=Q-1){B O=gh(Z,Q)
#define mo aS(O,0,J)A(a6(E,O)){H Z=iK
#define kf aG(B F=1;F<J aI;++F)
#define b4 al B
#define b5 :0.0
#define cb =-1e30
#define cc bL[Z]
#define kd aY*b8[O]-as[O]*an
#define e0 T[G+1]
#define bR iI&P
#define mm {A(D<1||D>J||(D>=F&&D<=M)
#define jD aC(O,dq[E])
#define d7 D<=a5
#define gS ky(aB,a7
#define ah [C]]
#define bZ iH H
#define f9 =nullptr
#define hF B eQ;pl(F
#define e6 .de(E);
#define gV ,h,l);ee
#define hG S au;X a6;
#define iA *(J+2))
#define fp cC.n4()
#define mt S&h,S&l,S&G){v B*T=K.T
#define dA M-F+1
#define eY cw(fL)
#define kk a7[0]=a7[J+1]=J
#define dB eg(cz
#define mu aC(O,(cR?cJ[E]:by[E]))
#define c5 .pc()
#define bu dF=o
#define fB .a0(E);
#define e8 pf(P);
#define mv ,H k,dk&aD,X cl){X dF=j;
#define mw ((!bS(2)&&ef[E])||!cK
#define kl S&fx,S&jO,S&bx
#define km ;A(n5(P,ad,c)&&
#define cG G-1]
#define fq |=1ULL<<
#define cf ,hT)
#define eZ F][M]
#define fC C].ed
#define kn aC(Z,cJ[T[G]])
#define e3 H c,H
#define ki pq(P,F,M,fN,c
#define cu a[1]
#define e4 C][D]
#define d9 P.ba
#define fl ab()>=k
#define mp T[D+1],T[D],T[D+1]
#define av =0.0
#define eW ;using
#define fm .end())
#define cP }}cx
#define fn aG(v r&
#define mq =-Z;fM=g(fM,gf(Z))
#define pD ;bQ(D>='0'&&D<='9'){
#define bk ;aG(B
#define eX C][V]
#define e5 iJ[G]
#define ce K.bv
#define fo au,a6)
#define kj b(O,J)A(E!=O
#define mr dl(fN+F,0,hU(char)*
#define i8 jM(y*x)
#define i9 P.pi(eQ)
#define ms cQ[E].fO(dI[O]cf)
#define bO [&](
#define bt [V]]
#define fk dI[O]
#define gU ,cD,ay)
#define jE T+F,T+M+1
#define w ){A(
#define cs aI;++
#define bj aU;}
#define c4 ;}cx
#define ct F,M)
#define e2 ;A(aP
#define kh K.h,K.l,K.D
#define kr dI[E].dd(O)
#define s ;A(!
#define cg ;A(D
#define dD C+1]
#define eB a[0]
#define fu .dd(E)
#define eC K.ci
#define dE P.ec
#define pI (cI>y&&cI<x)?cI:((y>0.0&&x<1e8)
#define pJ ){char D=eh();bQ(D&&D<=' ')D=eh()
#define hI bS(100)
#define ks aG(B V=0;V<i
#define jH ].fO(cy cf
#define kt P.kz(eQ,ad)
#define ch {B F
#define iF .dd(Z)&&
#define mz S h=0,l=0,D=0;X
#define b6 [C])
#define gc b(C,G)
#define jI aS(E,0,J)
#define pK (eC[D]-eC[M]);ee(cr,d8,cr,aX gV
#define pL ;H af;S dW;B bz;A(ps(N,af,dW,bz)
#define pM g(0LL,a2(E,t)-aq[E])+g(0LL,a2
#define pN eB>cu){bW(eB,cu);bW(ap[0],ap[1
#define pO aC(O,(cR?cJ[b7]:by[b7]))--bJ[O
#define fE hU(B)
#define da y,x
#define fr as[O]
#define jG E].a0(O)
#define bP v B*
#define kp aC(Z,cJ[E])
#define kq ,0,hU(az)iA
#define my bN fA jN(gh(Z,Y))
#define gW eD*0.5
#define fs .ph();
#define eA a[2]
#define ft ;cx A(
#define iE b(C,aK)
#define hH -2.0e-6*
#define bU i(J,
#define bl B N=
#define c6 1.0,
#define gX ej(J)
#define gY hW[E]
#define pF A(ay&&ax>a8*1.15&&ao<bh(0.995)&&
#define pG B hX=-1,jW=-1,jX=-1;S c1=0,dM
#define pH aG(B l=K.bX;l>=0;l=dN[l].aO)
#define gZ b8[O]
#define ga ef[E]
#define bb ,H k
#define fD .n4()
#define gb hV(cj,
#define iB b(Z,hT)
#define mx ;A(O>af){af=O;
#define iC 1;b7=o
#define jF po,pn,pm
#define ko ag(E,O,c)
#define pE &&!aA;++D)aA=fW(F+1,N-1,D)
#define iD cK[E])
#define e9 cF,B D
#define cv kx bD
#define dC bG b9
#define pR *expl(-(bZ)D/(bZ)a5)*expl(-2.0e-6L*(bZ
#define pS f bD+f bH,iL);aC(E,f)gq[E]=c8++
#define kv ;am aV gg[C];
#define kw a7[a++]=d9;
#define ea [F-1]
#define gd (ei+h
#define aw );}}
#define c7 0.0,
#define fH a9[O]
#define pT ae bC ch=d?Z:E,M=d?E:Z s dn[eZ
#define pU {dp[c0[fC]=P;pr[D++]=c0[fC;
#define pV aS(G,M+1,D)A(G-i3<a9[ba]q
#define pW eS[dm[Y]ah;X aA=j;A(N>F+1)
#define iG (v iI&K
#define n0 aC(O,cJ[E])A(
#define fI N+1)
#define hQ k-ab()
#define eb ;++f)
#define fJ a4[O]
#define hR [p];al
#define hS fw[f].
#define jJ aR&&pp()
#define pX (gp>0&&f7>0)?iM[bS(f7)]:dZ
#define pY ]=K>1e-300?1.0/(K+1e-15)b5;}
#define pZ =0 pD O=O*10+(D-'0');D=eh()
#define pa ;A(a>=N&&a<F)aA=fW(N,a,F)
#define hJ b8[F]
#define hK dc[G]
#define hL cE[C].
#define hM (B E,B
#define hN pk(aB,
#define hO aZ.fK(
#define fF B t=
#define ku iI P;P.fK(
#define pP ,T,au,k))aU;A(d7){em(T);
#define hP pj[D]
#define fG ;}aT
#define pQ ;}gF(C,J-1,0)aV f8[C];jD
#define fv ;X a6
namespace qx{using namespace std eW S=iH iH eW aM=unsigned iH iH eW jf=uint32_t eW kP=int32_t eW lb=chrono::steady_clock eW aL=bc<B>eW cT=bc<H>eW ep=bc<pair<B,B>>eW gI=bc<pair<H,B>>eW cm=bc<bc<B>>;kI B p=500,qb=8,lc=64 eW gr=array<B,p+2>;template<class en>dG B m(v en&O){
W(B)O bH dC ek(gI&O,B G,X K=j){B aO=m(O);A(G<aO)jC(O fD,O fD+G,O fm;A(K)f4(O fD,O fD+i(G,aO));}lb::time_point nj;kI H cz=(H)TIME_LIMIT_SEC;dG H ab(){W chrono::duration<H>(lb::now()-nj).count()bG H eg(H D,H d){W i(D,ab()+d);}d6 qY{al kI size_t nm=1<<20;char M[nm];
size_t C=0,aO=0;dG char eh(w C>=aO){aO=fread(M,1,nm,stdin);C=0 s aO)W 0;}W M[C++]bG S pg(pJ;S O pZ;}W O bG kP mO(pJ;kP O=0,a2=0;B d pZ n D=='.'){D=eh()pD A(d<3){a2=a2*10+(D-'0');++d;}D=eh(aw bQ(d<3){a2*=10;++d;}W O*1000+a2;}};d6 dk{aM K[4];
explicit dk(aM qw=0x9e3779b97f4a7c15ULL){r h6=[](aM&Y){aM be=(Y+=0x9e3779b97f4a7c15ULL);be=(be^(be>>30))*0xbf58476d1ce4e5b9ULL;be=(be^(be>>27))*0x94d049bb133111ebULL;W be^(be>>31);};b(C,4)K[C]=h6(qw);}al dG aM oR(aM Y,B G){W(Y<<G)|(Y>>(64-G))bG aM ha(){
v aM e=oR(K[1]*5,7)*9,f=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=f;K[3]=oR(K[3],45);W e bG B n3(B aO){W(B)(((jf)ha()*(aM)aO)>>32)bG B n1(B y,B x){W y+n3(x-y+1)bG H jq(){W(ha()>>11)*(1.0/9007199254740992.0)bG H qr(){H E=jq();W log(E<1e-18?1e-18:E)bG B p0(B dU){
aM Y=ha();jf e=(jf)(((Y>>32)*100)>>32);W(B)(((Y&0xFFFFFFFFULL)*(jf)i(e<30?1:(e<65?4:(e<90?12:dU)),dU))>>32 aw;d6 az{aM Z[qb];dG b9 ph(){dl(Z,0,hU(Z))dC de(B C){Z[C>>6]fq(C&63)dC gi(B C){Z[C>>6]&=~(1ULL<<(C&63))bG X dd(B C)v{W(Z[C>>6]>>(C&63))&1ULL dC h1(v az&bX,B f1){
b(C,f1)Z[C]|=bX.Z[C]bG X fO(v az&bX,B f1)v{b(C,f1)A(Z[C]&bX.Z b6 aF dz}dG X oh(v az&bX,B f1)v{aM F=0;b(C,f1)F|=Z[C]&~bX.Z[C];W F==0 bG B rz(B f1)v{B D=0;b(C,f1)D+=gJ(Z b6;W D;}};B J,iN,hT;S i4,a5,la,mI,jd,ig=0,eJ=0,ei=0,le=0;H a8 av,f0 av;dG H lG(){W(1.0+f0)*a8;
}kP nl aE,bY aE aE;ev bm aE aE;S as aE,b8 aE,i5 aE,lR[p];B ma[p],mb[p],a9[p],a4[p];ep mc;az dI[p],cQ[p];X dn[p][p],ew[p],jp aQ;aL cJ[p],by[p],f8,iM;ep oA;B bV[p],hW[p],gq[p],fz[p],gg[p];H jm[p];X cX=j;S k2 aE,k3 aE;float g7[p][p];aM kc[p],lw[p];H dx av,kb av,h9 av;
X cW=j,l0=j,ac=j,fc=j,qM=j,dt=j,ai=j,hx=j;B fQ=0,eL=0,gp=0;B cK[p],ef[p];B dm[p][lc],dj[p][lc];X aP=j;gr kx;S fL=-1,lq=0,dg=numeric_limits<S>::g();bZ cL=-1.0L;H nv cb;B kF=0,kE=0,kD=0;bd bZ dr(gT w le==0)W 100.0L pR)l);A gd<=0)W 0.0L;W 100.0L*((bZ)gd)/(bZ)le)pR)l)bG H hj(gT){
S p5=ei+h;W(p5>0?log((H)p5):-30.0)-a8*D hH l;bE ir(S lT,S nU,S eH,S go,S nT,S lD){bZ eM=dr(lT,nU,eH),ff=dr(go,nT,lD);A(eM>ff+1e-18L)aF A(eM+1e-18L<ff q A(lT!=go)W lT>go;A(eH!=lD)W eH<lD;W nU<nT;bE ls(gT){W d7&&(!aP||ir(au,fL,lq,dg))bG S bh(H a2){W(S)((bZ)a5*(bZ)a2)bG X pp(){
W kb>1e-12||h9>1e-9 bG H cw(S h){W 1.0/g(c6(H)gd))bG H ag hM O,H gK){W gK*bY[bi hH bm[bi bG X qc(gT,S c1,S dM,S aW,X aR){W aR?(D<aW):(d7&&(aW>a5||ir(au,c1,dM,aW)))dC cM(B*d,bP K){d[0]=d[J+1]=J;hq(d+1,K+1,fE*J)dC pl(e9,B&Y,B&a1,B&be){Y=D>M?F:D;a1=D>M?M:F-1;
be=D>M?D:M bG B gh(B Z,aM Q){W(Z<<6)|jR(Q)dC kL(bP T,kl){S Y=i4,D=0,h=0,l=0;cq ch=ba;D+=hJ*Y+i5[F]*as[F];Y+=as[F];A(G<J){h+=bY[F][e0];l+=bm[F][e0];}}fx=h;jO=l;bx=D;bE d4(bP T,kl,X&iP){b4 oW[p],cN[p],P=0;++P;iP=o;cq ch=ba;A(F<0||F>=J||oW[F]==P){iP=j;dz}oW[F]=P;
cN[F]=G;A(G<ma[F]||G>mb[F])iP=j;}aG(r[E,O]:mc)A(cN[E]>=cN[O])iP=j;kL(T,fx,jO,bx);W iP&&bx<=a5;aa o9(bP T,gT w!ls(au))W;S jF fv s d4(T,jF,a6)||!ls(jF))W;aP=o;cM(cv,T);fL=po;lq=pn;dg=pm;cL=dr(jF);nv=hj(jF)dC je(bP T,gT w D>a5)W s aP||cL<=0.0L||hj(au)>=nv-1e-6)o9(T,au);
bE em(bP T){hG A(!d4(T,fo q X nB=ls(au);A(nB)o9(T,au);W nB bG X iL(cF){S t=as[F]*b8[M],e=as[M]*hJ;A(t!=e)W t<e;W hJ!=b8[M]?hJ>b8[M]:F<M;aa lB(v cm&dq,X&a6){a6=o;aL lZ(J,0);bC jD++lZ[O];f8 ae aL a;a.gX;bC A(!lZ[E])a fB b(aA,m(a))aV a[aA];f8 fB jD A(!--lZ[O])a.a0(O)n m(f8)!=J){
a6=j;W;}bC{dI[E]fs cQ[E]fs}aC(E,f8)jD{fk e6 fk.h1(dI[E]cf pQ{cQ[E].de(O);cQ[E].h1(cQ[O]cf;}}aa rw(){bC{cJ[E]ae by[E]ae ew[E]=(aN==aJ);}dl(jp,0,hU(X)iA;cW=j;gp=0;bC{A(ew[E]){++gp;A(aN>=1&&aN<=J)jp[aN]=o;}fj Q=cQ[mn s ms{cJ[jG;by[O]fB cW=o;}}}qM=(gp>0);dt=(gp>=g(8,J/20));
iM ae oA ae aG(B G=1;G<=J;w jp[G]){++G;z;}B K=G;bQ(G<=J&&!jp[G]){iM.a0(G);++G;}oA.bg(K,G-1);}bC b(O,J)dn[bi=(E==O||kr||aN+1>fJ||aJ+1<fH||(cQ[E].dd(O)&&ms);dl(fz,0,fE*J);aC(E,f8)n0 fz[O]<fz[E]+1)fz[O]=fz[E]+1;aa lF(){eJ=ig;bC{S lN=0;fj Q=cQ[mn;A(hW[O]<gY)lN+=kd;
}lR[E]=lN;eJ+=lN;}aa p1(X q8 bb){cm dq(J);bC dq[E]=cJ[E]bk ex=0;ex<16&&(ex==0||ab()<k);++ex){X a6=o;lB(dq,a6)s a6)aU;X b7=j;aC(E,f8)jD A(fH<aN+1){fH=aN+iC pQ A(aJ>fJ-1){aJ=fJ-iC;}}b4 dc aQ;b(d,2)b(O,J){fF J+1,e=0;v az&K=d?cQ[O]:fk;bP N=d?a4:a9;fj Q=K bN;Q;
Q&=Q-1){B G=N[gh(Z,Q)];++hK;t=i(t,G);e=g(e,G)n e>=t w!d){B D=0;aS(G,t,e)A(hK){D=g(D,G-1)+hK;hK=0 n fH<D+1){fH=D+iC;cP{B D=J+1;gF(G,e,t)A(hK){D=i(D,G+1)-hK;hK=0 n fJ>D-1){fJ=D-iC;}}}}b4 bq aQ aQ;eE(F,J+1)dl(bq[F],0,fE iA;am++bq[a9 ah[a4 ah;
gF(F,J,1)eE(M,J)bq[eZ+=bq[F+1][M]+bq[F][M-1]-bq[F+1][M-1];eE(F,J)aS(M,F,J){B D=bq[eZ cg==dA&&D<J&&(bq[1][M]-bq[1]ea>D||bq[F][J]-bq[M+1][J]>D))b(V,J)A(a9[V]<F||a4[V]>M w a9[V]>=F&&a9[V]<=M){a9[V]=M+iC n a4[V]>=F&&a4[V]<=M){a4[V]=F-iC;}}}X dQ=j;bC kj&&aJ<=fH&&!fk fu){
dq[jG;fk e6 fk.h1(dI[E]cf;dQ=o n!dQ){S nF=la;bC bo(O,E+1,J)nF+=fk fu?aY*gZ:(kr?fr*an:i(aY*gZ,fr*an));S dL=a5-nF;A(dL>=0){bC bo(O,E+1,J)A(!fk fu&&!kr){S d=kd;A(d>dL){dq[O]fB dQ=o;bT-d>dL){dq[jG;dQ=o;aT!dQ&&(q8||dL<=a5/200)&&dL<a5/5+1){aG(B E=0;E<J cs E){az cS=dI[E];
cS e6 kj&&!fk fu&&!kr){az n6=cQ[O];n6 .de(O);S l=0;X d1=j;ca<hT&&!d1;++C)aG(aM Q=cS.Z[C];Q&&!d1;Q&=Q-1)ch=gh(C,Q);b(V,hT)aG(aM Y=n6 .Z[V]&~cQ[F].Z[V]&~dI[F].Z[V]fA{B M=gh(V,Y);S d=as[F]*b8[M]-as[M]*hJ;A(d>0&&(l+=d)>dL){d1=o;bj aT d1){dq[O]fB dQ=o;}}}}aT dQ){
b7=o;lB(dq,a6)s a6)aU;bC dq[E]ae bC fj Q=cQ[mn s ms dq[jG;aT!b7)bj X a6=o;lB(dq,a6);rw();aa qn(){b4 bX[p],e[p];am{bX[C]=ac?bV[C]:gg[C];e[bX ah=C;}k2[0]=k3[0]=0;am aV bX[C];k2[dD=k2[C]+aY;k3[dD=k3[C]+an;}r a2=bs E,B G)->S{W an*k2[G]+aY*(jd-k3[G]);};al S aq[p];
bC aq[E]=a2(E,d2(e[E],aN-1,aJ-1));bC{g7[E][E]=0.0f;kj)ch=g(aN,fH-1)-1,M=i(aJ,fJ-1)-1;S d1;A(ac){S Y=aY+fr,a1=an+gZ;fF 0,aA=J;bQ(t<aA){B Q=(t+aA)>>1;A(Y*b8[bX[Q]]<=a1*as[bX[Q]])aA=Q;cx t=Q+1;}d1=pM(O,t)-aq[O])c4{B he[5]={e[E],e[O],(e[E]+e[O])>>1,F,M};d1=1LL<<62;
aC(t,he){t=F<=M?d2(t,g(0,F),bU M)):d2(t,0,J);d1=i(d1,pM(O,t)-aq[O])aw g7[bi=(float)((d1+g(0LL,kd)/2)*a8 aw}d6 n7{d6 dH{B f6,iY;S dT;};bc<bc<dH>>h;aL ey,ex,a;explicit n7(B aO):h(aO),ey(aO),ex(aO){a.ej(aO);}b9 lh hM O,S D){h[E].a0({O,m(h[O]),D});h[O].a0({E,m(h[E])-1,0}
);bE qg(B K,B f){fill(dR(ey),-1);a ae ey[K]=0;a.a0(K);b(aA,m(a))aV a[aA];aG(r&l:h[E])A(l.dT>0&&ey[l.f6]<0){ey[l.f6]=ey[E]+1;a.a0(l.f6 aw W ey[f]>=0;}bd S nN hM f,S a2 w E==f||!a2)W a2 bk&C=ex[E];C<m(h[E]);++C){r&l=h[E][C];A(l.dT>0&&ey[l.f6]==ey[E]+1)A(S N=nN(l.f6,f,i(a2,l.dT))){
l.dT-=N;h[l.f6][l.iY].dT+=N;W N;}}W 0;}bd S qG(B K,B f){S a2=0;bQ(qg(K,f)){fill(dR(ex),0);bQ(S N=nN(K,f,1LL<<60))a2+=N;}W a2;}};bd b9 m9(v aL&b1,aL&g4,B&c8 bb){B G=m(b1)s G)W;A(G==1||ab()>k){r f=b1;f4(f bD,pS;W;}S kV=0,p3=0;gc{g4[b1 ah=C;kV+=as[b1 ah;p3+=b8[b1 ah;
}aL g3,ly;{n7 d(G+2);B gH=G,en=G+1;S bM=0;gc aV b1[C];S F=an*kV-aY*p3;A(F>0){d.lh(gH,C,F);bM+=F;bT F<0)d.lh(C,en,-F);n0 g4[O]>=0)d.lh(g4[O],C,10000000000000000LL);}S jB=d.qG(gH,en);A(bM-jB>0)gc(d.ey[C]>=0?g3:ly).a0(b1 b6;}aC(E,b1)g4[E]=-1;A(g3 c5||ly c5){
r f=b1;f4(f bD,pS;W;}m9(g3,g4,c8,k);m9(ly,g4,c8,k);aa o6(H k){B c8=0;aL g4(J,-1),fP(J);iota(dR(fP),0);m9(fP,g4,c8,k);bE qA(B pu,X cR,v az&oB,bP q5){b4 lJ[p],eq[p];B gs=0;am A(!oB.dd(C)){lJ[C]=q5[C]s lJ b6 eq[gs++]=C;}aG(B G=pu;cR?(G<=J):(G>=1);G+=cR?1:-1){
B dW=-1,af=cR?(J+1):0;b(C,gs)aV eq[C];A(cR?(aN<=G&&aJ<af):(aJ>=G&&aN>af)){af=cR?aJ:aN;dW=C;aT dW<0||(cR?(af<G):(af>G))q B E=eq[dW];eq[dW]=eq[--gs];mu A(!oB.dd(O)&&!--lJ[O])eq[gs++]=O;}aF}using qU=H(*)(B,B,B,b9*);bd X is(B*T,X cR,qU qI,b9*hf,B g6=48 bb=1e9){
az bB;bB fs b4 bJ[p];bC bJ[E]=(B)(cR?by[E]bH:cJ[E]bH);T[0]=T[J+1]=J;gI br;br.gX;X k1=ac||fc;b(K,J){B G=cR?(K+1):(J-K),cV=-1,qq=cR?T[cG:e0;br ae bC A(!bB fu&&!bJ[E]&&(cR?aN<=G:aJ>=G)){br.bg(-qI(E,qq,G,hf),E);
A(cV<0||(cR?(aJ<a4[cV]||(aJ==a4[cV]&&iL(E,cV))):(aN>a9[cV]||(aN==a9[cV]&&iL(cV,E)))))cV=E n cV<0 q B b7=-1;A(g6>0&&m(br)>1 w k1){b7=min_element(dR(br))->ed;bB.de(b7);pO]c4{f4(dR(br));B o5=0;aG(r[ii,E]:br){(b9)ii;A(E==cV){b7=E;aU n(o5&3)==0 dY>k){g6=0;aU n o5++>=g6)aU;
bB e6 mu--bJ[O];A(qA(G+(cR?1:-1),cR,bB,bJ)){b7=E;bj mu++bJ[O];bB.gi(E)fG b7<0||(b7==cV&&!k1)){b7=cV;bB.de(b7);pO];}ba=b7;}aF bE nh(B c8,B bA,v cT&dQ,aL&jr bb=1e9,cT*c2 f9,cT*co f9 w c8<=0||bA<c8 q H ez=1e30,b0 cb;aG(H Y:dQ)A(Y<1e16){ez=i(ez,Y);
b0=g(b0,Y)n ez>b0 q H b2=g(1e-12,b0-ez);kI S ld=10000000000LL,qV=100000000000000LL,nk=1LL<<60;bc<S>F(c8*bA),E(c8+1,0),O(bA+1,0),bw(bA+1);b(C,m(dQ))F[C]=(dQ[C]>=1e16)?qV:(S)llround((dQ[C]-ez)/b2*ld);aL N(bA+1,0),oF(bA+1,0);bc<char>bB(bA+1);eE(C,c8){A((C&31)==0 dY>k q N[0]=C;
B fY=0;fill(dR(bw),nk);fill(dR(bB),0);do{bB[fY]=1;B ni=N[fY],hp=0;S ix=nk,rI=E[ni];v S*jy=&F[(ni-1)*bA];eE(V,bA)A(!bB[V]){S D=jy[V-1]-rI-O[V]cg<bw[V]){bw[V]=D;oF[V]=fY n bw[V]<ix){ix=bw[V];hp=V;aT!hp q aS(V,0,bA){A(bB[V]){E[N bt+=ix;O[V]-=ix c4 bw[V]-=ix;
}fY=hp;}bQ(N[fY]);do{B hp=oF[fY];N[fY]=N[hp];fY=hp;}bQ(fY);}jr.assign(c8,-1);eE(V,bA)A(N[V]>=1&&N[V]<=c8)jr[N[V]-1]=V-1;b(C,c8)A(jr[C]<0||dQ[C*bA+jr ah>=1e16 q A(c2){c2->h5(c8);b(C,c8)(*c2)[C]=ez+(H)E[dD/ld*b2 n co){co->h5(bA);b(V,bA)(*co)[V]=(H)O[V+1]/ld*b2;
}aF bE oa(B cA,H g2 aE aE,v H*iZ,H eO,H f3,B dc,H*ot,H*ou,X ov){H rJ=dc>1?g(c7 f3/dc-(eO/dc)*(eO/dc))b5;H k8=jM(rJ)*0.10;A(k8<=1e-12 q al H ia aE,aH aE;H ex=1.0/k8;b(E,cA){H b0=iZ[E];b(O,cA){H Z=g2[bi;g2[bi=(Z>-1e29&&(Z-b0)*ex>-650.0)?exp((Z-b0)*ex)b5;}ia[E]=aH[E]=1.0;
}b(a,20){b(O,cA){H K av;b(E,cA)K+=g2[bi*ia[E];aH[O pY b(E,cA){H K av;b(O,cA)K+=g2[bi*aH[O];ia[E pY}b(C,cA){A(ia[C]>1e-300)ot[C]=iZ[C]-k8*log(ia b6 ft!ov)ot[C]av;A(aH[C]>1e-300)ou[C]=-k8*log(aH b6 ft!ov)ou[C]av;}aF aa hy(H c){H eI=g(eJ,aP?dg:eJ)*a8;
H ds=(eI>0.10)?i(3.5,1.00*jM(1.0+g(f0,eI>0.85?6.0 b5))):0.02;al H g2 aE aE,iZ aE,oU aE,oV aE;X oC=j;A(J>=4){H eO av,f3 av;B dc=0;bC{H b0 cb;kj&&!dn[bi){H Z=ko-ds*g7[bi;g2[bi=Z;A(Z>b0)b0=Z;eO+=Z;f3+=Z*Z;++dc c4 g2[bi cb;iZ[E]=b0;}oC=oa(J,g2,iZ,eO,f3,dc,oU,oV,j);
}B qS=i(J-1,40),nD=i(J-1,24);gI c0;c0 .gX;cT cC;cC.gX;b4 dp[p],P=0;H a3=0;B gP=0;b(d,2)bC{++P;B D=0;c0 ae cC ae b(O,J)ch=d?O:E,M=d?E:O;A(F==M||dn[eZ)z;H Z=ag(F,M,c)-ds*g7[eZ;c0 .bg(-(oC?(Z-(d?oU[F]:oV[M])):Z),O)s d)cC.a0(Z)n!d&&!cC c5){B Q=m(cC)/2;jC(fp,fp+Q,cC fm;
a3+=*max_element(fp+Q,cC fm-cC[Q];++gP;}B*pr=d?dj[E]:dm[E];B h8=i(qS,m(c0));A(h8>0){ek(c0,h8,o);b(C,h8)pU aT nD>0&&m(c0)>h8&&ds>0.01){aG(r&nE:c0){B O=nE.ed;nE.dV=-ag(d?O:E,d?E:O,c);}B j9=i(m(c0),h8+nD);ek(c0,j9,o);ca<j9&&D<lc;++C)A(dp[c0[fC]!=P)pU}}(d?ga:iD=D n gP>0)h9=a3/gP;
}d6 iI{B T aQ,bL aE;S bv aQ,ci aQ,iR aQ,iQ aQ,ht aQ,hs aQ;S ec=0,dH=0,db=0;X jw=j;bd b9 fK(bP F){cM(T,F);ml();aa ml(){bv[0]=ci[0]=iR[0]=iQ[0]=ht[0]=ht[1]=hs[0]=hs[1]=0;kL(T,ec,dH,db);oK(1);aa oK(B y){aS(G,g(1,y),J)ch=ba;bL[F]=G;S mY=as[F],ox=hJ;iR[G]=iR[cG+mY*ci[cG;
iQ[G]=iQ[cG+mY*ox;bv[G]=bv[cG+mY;ci[G]=ci[cG+ox;A(G>1){bl T[cG;ht[G]=ht[cG+bY[F][N]-bY[N][F];hs[G]=hs[cG+bm[F][N]-bm[N][F];}}jw=j dC kK(w jw)oK(1);aa rv(B y,B x){aG(B G=g(1,y),l=bU x);G<=l;++G)ch=ba;bL[F]=G;bv[G]=bv[cG+as[F];ci[G]=ci[cG+hJ;}jw=o dC jx(cF,S&bJ,S&cH,S&bK)v{
A(!jw){bJ=ht[M]-ht[F];cH=hs[M]-hs[F];bK=2*(iR[M]-iR ea)+(iQ[M]-iQ ea)-(ci ea+ci[M])*(bv[M]-bv ea);W;}bJ=cH=0;S bx=0,bA=0,oQ=0,oP=0;eR aV ba,O=T[F+M-G];bx+=oQ*an;oQ+=aY;bA+=oP*gZ;oP+=fr;A(G<M){B Z=e0;bJ+=bY[Z][E]-bY[E][Z];cH+=bm[Z][E]-bm[E][Z];}}bK=bA-bx bG X lE(cF)v aV aX,O=b3;
A(M<aN||M>aJ||F<fH||F>fJ q kp A(cc<=M q aC(Z,by[O])A(cc>=F q aF bE pi(e9)v{A(ac)aF B i3=dA,nJ=D-M;eR A(G+nJ>a4[ba]q pV A(i3<=nJ){eR kn{B iV=cc;A(iV>M&&iV<=D q cP{aS(G,M+1,D)aC(Z,by[T[G]]){B iV=cc;A(iV>=F&&iV<=M q}}aF bE kC(cF)v{A(ac)aF eR{B d5=F+M-G;A(d5<a9[ba]||d5>a4[ba]q}
eR kn A(cc<=M q aF bE qm(e9)v{B i3=dA,op=D>M?D-i3+1:D;b(f,i3)aV T[M-f];A(op+f<aN||op+f>aJ q}A(D>M){pV eR kn A(cc<=D q}cx{bo(G,D,F)A(G+i3>a4[ba]q eR{kn A(cc<=M q aC(Z,by[T[G]])A(cc>=D&&cc<F q}}aF}dG b9 gR(hE,B y,B x){ec+=bJ;dH+=cH;db+=bK;rv(da);aa ll(cF,hE){
bW(aX,b3);gR(ad,ct;aa kz(e9,hE){rotate(jE,T+D+1);gR(ad,F,D);aa nq(cF,hE){gB(jE);gR(ad,ct;aa qf(e9,hE){gB(jE)cg>M)rotate(jE,T+D+1);cx rotate(T+D,jE);gR(ad,i(F,D),g(M,D)aw;dG b9 ee(e9,B d,S&h,S&l){h+=bY[eZ-bY[D][d];l+=bm[eZ-bm[D][d]dC lM iG,cF,S&h,S&l,S&D){
bP T=K.T;B E=aX,O=b3;D=(fr-aY)*(eC[M-1]-eC[F])+(an-gZ)*(ce[M-1]-ce[F])+fr*an-aY*gZ;h=l=0;ee(cr,O,cr,E gV(E,d8,O,d8,h,l);A(F+1==M)ee(O,E,E,O,h,l);cx{ee(O,T[F+1],E,T[F+1]gV(T[M-1],E,T[M-1],O,h,l aw dG b9 jL iG,e9,mt;h=l=0;
G=(ce[D]-ce[M])*(eC[M]-eC ea)-(ce[M]-ce ea)*pK(T[D],aX,b3,d8 gV(b3,mp,h,l)dC nX iG,cF,mt;K.jx(F,M,h,l,G);ee(cr,b3,cr,aX gV(aX,d8,b3,d8,h,l)dC qF iG,e9,mt;K.jx(F,M,h,l,G);S Y=ce[M]-ce ea,a1=eC[M]-eC ea cg>M){G+=(ce[D]-ce[M])*a1-Y*pK(T[D],b3,b3,d8 gV(aX,mp,h,l)c4{
G+=Y*(eC ea-eC[D-1])-(ce ea-ce[D-1])*a1;ee(T[D-1],b3,T[D-1],T[D]gV(aX,T[D],cr,aX gV(cr,d8,b3,d8,h,l aw dG b9 pf iG w K.db<=a5)je(K.T,K.ec,K.dH,K.db)bG X n5 iG,gT,H gK){W K.db+d7&&(ei+K.ec<=0||gK*h hH l-a8*D>1e-13)&&ir(K.ec+h,K.dH+l,K.db+D,K.ec,K.dH,K.db);
}al H m3 aE aE;al float nQ aE aE;bd b9 qh(e3 fR,H fM av,B jS=0 bb=1e9,X gN=j){(b9)k;(b9)gN;al H h4 aE,eH aE,gA aE,di aE,lz aE,lH aE,lt aE aE,nx aE;aS(C,0,J)h4[C]=eH[C]=gA[C]=di[C]=-1e18;r iK=bs E,B O,H Q){W(E==J||O==J)?0.0:(c*bY[bi-fR*bm[bi-Q*g7[bi);};r a6=bs E,B O){
W E==J?(O<J&&fH<=1):(O==J?(E<J&&aJ>=J):!dn[bi);};jI mo(E,O,fM);h4[E]=g(h4[E],Z);di[O]=g(di[O],Z);}aS(C,0,J){A(h4[C]<-1e17)h4[C]av;A(di[C]<-1e17)di[C]av;}jI mo(E,O,fM);eH[O]=g(eH[O],Z-h4[E]);gA[E]=g(gA[E],Z-di[O]);}aS(C,0,J){lz[C]=0.5*(h4[C]+(gA[C]<-1e17?0.0:gA b6);
lH[C]=0.5*((eH[C]<-1e17?0.0:eH b6+di b6 n J>=6&&jS>=0){H eO av,f3 av;B dc=0;jI{H b0 cb;mo(E,O,fM);lt[bi=Z;A(Z>b0)b0=Z;A(E<J&&O<J){eO+=Z;f3+=Z*Z;++dc;cP lt[bi cb;nx[E]=b0;}oa(J+1,lt,nx,eO,f3,dc,lz,lH,o);}jI aS(O,0,J){H Z=iK(E,O,0.0)-lz[E]-lH[O];m3[bi=Z;nQ[O][E]=(float)Z;
}}al aL i1[p],id hR az fg[p],gC hR float hY[p],ih[p];S m8=0;bd X qi(e3 fR){B br=0;cT cC;aL aH;cC.gX;aH.gX;b(Z,J){fg[Z]fs gC[Z]fs i1[Z]ae id[Z]ae hY[Z]=ih[Z]=0.0f;}b(Z,J){X b2=j;b(d,2){cC pT)cC.a0(c*bY[eZ-fR*bm[eZ);}B aO=m(cC);A(aO<12)z;bl aO/2,a=(4*aO)/5;
jC(fp,fp+a,cC fm;H mi=cC[a],b0=*max_element(fp+a,cC fm;jC(fp,fp+N,fp+a);H p4=cC[N],f5=b0-mi;A(f5<=1e-6||f5<=2.1*g(1e-9,mi-p4))z;H rD=mi+0.15*f5;aH pT&&c*bY[eZ-fR*bm[eZ>=rD)aH.a0(E)n!aH c5&&m(aH)<=i(16,aO/5)){az&Q=d?gC[Z]:fg[Z];aC(E,aH){Q e6(d?id[E]:i1[E]).a0(Z);
}(d?ih[Z]:hY[Z])=(float)(0.95*(b0-p4));b2=o;}}br+=b2;}W br>=g(8,J/4);aa ny(){S iW=0,br=la kv br+=an*iW;iW+=aY;}m8=br;b4 i6[p],dh hR H d0[p],cU[p];B cB=0 kv i6[cB]=dh[cB]=C;d0[cB]=aY;cU[cB]=an;++cB;bQ(cB>=2&&d0[cB-2]*cU[cB-1]>d0[cB-1]*cU[cB-2]){dh[cB-2]=dh[cB-1];
d0[cB-2]+=d0[cB-1];cU[cB-2]+=cU[cB-1];--cB;}}X nO=j;b(f,cB){H ru=cU[f]>0.0?d0[f]/cU[f]b5;aS(C,i6[f],dh[f])aV gg[C];jm[E]=cU[f]>0.0?ru*an:(H)aY;A(gf(jm[E]-aY)>1e-6*g(c6(H)aY))nO=o;}}cX=nO&&(br>eJ+g(1LL,a5/30));aa lP(){am{B rg=J+1-a4[C],c8=J+1-a9[C];a9[C]=rg;
a4[C]=c8;bW(dI[C],cQ b6;bW(by[C],cJ b6;bW(as[C],b8 b6;}am bo(V,C+1,J){bW(bY[eX,bY[V]b6;bW(bm[eX,bm[V]b6;bW(dn[eX,dn[V]b6;bW(g7[eX,g7[V]b6;}gB(bV,bV+J);am hW[bV ah=C;lF();gB(gg,gg+J)s ac&&ai)ny();}d6 qa{B cA=0,P=0,dU=0;bc<aM>j4;aL j5,hm;dG B ng(aM G)v{
W(B)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(cA-1));}b9 np(B K){cA=K;j4 .assign(cA,0);j5 .assign(cA,0);hm.assign(cA,0);P=1;}b9 fK(B dT){B K=1;bQ(K<dT)K<<=1;np(K);dU=0;}b9 n2(){++P;dU=0;}b9 qL(){r a6=cd(j4);r h2=cd(j5),kV=cd(hm);B rk=cA,rj=P;np(cA<<1);b(C,rk)A(kV[C]==rj){
bl ng(a6 b6;bQ(hm[N]==1)N=(fI&(cA-1);hm[N]=1;j4[N]=a6[C];j5[N]=h2[C];}}B qK(aM l2,B rh w dU*2+4>=cA)qL();bl ng(l2);bQ(hm[N]==P w j4[N]==l2)W j5[N];N=(fI&(cA-1);}hm[N]=P;j4[N]=l2;j5[N]=rh;++dU;W-1;}};
bd X lS(e3 fR,H ax,B gG,X gy,B*mZ,kl bb,X*kY f9,H fM av,B jS=0,X gN=j,H*ns f9,bP kO f9,H ro av w kY)*kY=j;d6 qW{X M;~qW(w M)lP(aw nb{gN};A(gN)lP();cm iJ(J+2),ln,gM;B l8=0;cq{am aV bV[C];A(aN<=G&&aJ>=G)e5 fB}l8=g(l8,m(e5));}X bF=(l8>64),bB=gy&&qi(c,fR);X gD=jS<0,hB=ai&&!gD;
B dV=-1;A(gD w!bB||!bF q bC A(!hY[E]w dV>=0||aN>1 q dV=E;}}qh(c,fR,fM,bB?0:jS,k,gN);H f5=ab();X ck=gy&&hB&&cX,f7=bF||bB||ck;X jg=gy&&hB&&a5>=eJ&&(!ck||eJ>=bh(0.90));S rM=(a5-eJ)+(ck?a5/30:0);al az g6 aQ,lg aQ,mH[p],lp aQ,lo aQ;al X mN aQ;b4 b2[p],dp[p],mQ=0;
al S mA[p],mB[p],oc[p],m5[p],jz hR H m6 hR aL f6 aE;az ip{},p6{};A(f7){dl(g6 kq;dl(lg kq;dl(mN,0,hU(X)iA;dl(lp kq;bC{ip e6 mN[aJ]=o;B e=gY;mA[e]=aY;mB[e]=an;oc[e]=lR[E];aS(G,a4[E],J)g6[G]e6 aS(G,a9[E],a4[E]){lg[G]e6 lp[G].de(e)fG bF){gM.h5(J+2);bC{mH[E]fs aC(Z,by[E])mH[E].de(Z);
A(by[E]c5)p6 e6}cq{gM[G]=e5;f4(gM[G]fD,gM[G].end(),[](cF){W a4[F]<a4[M];});}gI c0;c0 .gX;jI{c0 ae f6[E]ae b(O,J)A(E==J?fH<=1:(E!=O&&!dn[bi))c0 .bg(-m3[bi,O);B f=i(32,m(c0));ek(c0,f,o);b(C,f)f6[E].a0(c0[fC);aT ck){dl(lo kq;A(bF)ln.h5(J+2)kv b2[E]=C;m5[C]=aY;
jz[C]=an;m6[C]=jm[E];aS(G,a9[E],a4[E]){lo[G].de(C);A(bF)ln[G]fB}}}d6 qX{aM Q,aA;H aq;B bX,D,N;ev F;};d6 nA{H K;S O;ev t;B aO,N;};az pC{};bc<qX>gQ={{0ULL,0ULL,c7 0,1,-1,(ev)-1}},cE;bc<az>hg,mX,es,mV,aH,mW,kH,mU,he,mS;X kZ=bF&&hB&&(!ck||jg);A(f7)hg.a0(pC);A(bF)es.a0(p6);
A(bB)aH.a0(pC);A(kZ)kH.a0(ip);A(ck)he.a0(ip);bc<nA>bn={{c7 0,(ev)J,-1,-1}},dN;bc<bc<ev>>md(J+2);cm mf(J+2);qa fa;fa.fK(g(512,gG*8));b4 mh[p],o2[p],no hR S iS aE,iT aE,d0[p],cU[p],lI[p],o1[p],ji aE,iU aE;al H jj aE,nM[p],o3[p],gm[64];B pt=bF?4:(gG>=2500?6:8),oj=bF?12:64;
X dT=bF;gI gO,fd,bf;gO.gX;H nK=f5;cq{A((G&7)==0){H f=ab();A(f>k q A((gy||kO)&&!(G&31)){H a2=28*(k-f)/((f-nK+1e-7)*(J-G+1));A(a2<0.96)gG=i(gG,g(16,B(gG*a2)));nK=f;}}B gt=m(e5),gL=(B)iJ[G+1]bH s gt q aM qH=(!bF&&gt==64)?~0ULL:(!bF?((1ULL<<gt)-1ULL):0ULL);
aM iz=0,nZ=0,na=0,nn=0,lj[64];B bp[64]s bF w kO)b(V,gL)A(kO[iJ[G+1]bt>G)nn fq V;aC(E,iJ[G])mh[E]=-1;b(V,gL)mh[iJ[G+1]bt=V;b(C,gt)aV e5[C];bp[C]=mh[E];A(aJ==G)iz fq C;A(aJ==G+1)nZ fq C;A(aJ<=G+2)na fq C;aM F=0;b(V,gt)A(dI[E].dd(e5[V]))F fq V;lj[C]=F;cP b(C,gt)no[e5 ah=C;
A(hB){iS[0]=iT[0]=0;am aV bV[C];X h=aN>G;iS[dD=iS[C]+(h?aY:0);iT[dD=iT[C]+(h?an:0)n!bF)b(C,gt){B e=hW[e5 ah;d0[C]=iS[e];cU[C]=iT[e]n ck){ji[0]=iU[0]=0;jj[0]av kv X h=aN>G;ji[dD=ji[C]+(h?aY:0);iU[dD=iU[C]+(h?an:0);jj[dD=jj[C]+(h?jm[E]b5 aw}md[cG.h5(bn bH);
mf[cG.h5(bn bH);b(C,m(bn)){md[cG[C]=bn[C].t;mf[cG[C]=bn[C].N;}cE ae dN ae fa ae B q6=i(bF?12:3,J-G);b(fX,m(gQ)){v r&ay=gQ[fX];B fU=ay.D s fU)z;az cy,eI;A(f7)iB cy bN=ip bN&~hg[fX]bN;aM Q=ay.Q,eF=0,iu=0,nw=0;X iv=j;B lX=0 s bF){eF=qH^Q;aM hd=iz&eF;A(hd&(hd-1))z;
iu=hd?hd:eF s hd&&G<J){aM oH=nZ&eF;B di=gJ(oH);A(di>2)z;A(di==2)iu&=oH n!hd&&G+1<J){aM oI=na&eF;B it=gJ(oI);A(it>3)z;A(it==3)iu&=oI n!iu)z;aG(aM Y=Q fA{B C=jR(Y);A(bp[C]>=0)nw fq bp[C];cP{iB eI bN=lg[G]bN&cy bN;aS(d,0,q6)A(d==0||((d<=3||!(d&1))&&mN[G+d])){
B D=0;iB D+=gJ(g6[G+d]bN&cy bN)cg>d+1){iv=o;aU n D==d+1){iB eI bN&=g6[G+d]bN;lX=d+1;aU;aT iv)z;B iX=0;iB{eI bN&=es[fX]bN;iX+=gJ(eI bN)n!iX)z n hB w!ck||jg){S kA=0,kB=0 s bF){aG(aM Y=eF fA{B C=jR(Y),E=e5[C];lI[C]=aY*(cU[C]+kB)-an*(d0[C]+kA)-lR[E];kA+=aY;kB+=an;
cP{fj Y=kH[fX]bN&lp[G]bN fA{B e=gh(Z,Y);lI[e]=mA[e]*(iT[e]+kB)-mB[e]*(iS[e]+kA)-oc[e];kA+=mA[e];kB+=mB[e]fG ck){S iW=0,mj=0;H p7 av;fj Y=he[fX]bN&lo[G]bN fA{B e=gh(Z,Y);nM[e]=0.55*(m5[e]*(iU[e]+mj)-jz[e]*(ji[e]+iW))+0.45*(m6[e]*(iU[e]+mj)-jz[e]*(jj[e]+p7));
iW+=m5[e];mj+=jz[e];p7+=m6[e];}}}v nA*fw=&bn[ay.bX];B lQ[64];b(f,fU){H K=hS K;B a2=G==1?dV:-1;A(bB&&hS t<J)aC(Z,i1[fw[f].t])A(aH[fX]iF!fg[Z jH w!gD)K-=hY[Z];cx{A(a2>=0)K cb;a2=Z;}}lQ[f]=a2;gm[f]=K;}r ps=bs N,H&af,S&dW,B&bz)->X aV e5[N];S c2=(hB&&(!ck||jg))?lI[bF?gY:N]:0;
H ds=hB?ax*(ck?nM[b2[E]]:(H)c2)b5,iw av;A(gD){aC(Z,id[E])A(cy.dd(Z)){H l6=0.30 s fg[Z].oh(cy cf)l6+=0.15;A(fg[Z].fO(fg[E]cf||gC[Z].fO(gC[E]cf)l6+=0.25;iw-=l6*h9;A(a4[Z]<J){cy.gi(E);X q4=!gC[Z jH;cy e6 A(q4 q}}bT bB w aH[fX]fu w hY[E]>0.0f&&!fg[E jH)iw+=hY[E];
A(ih[E]>0.0f&&!gC[E jH)iw+=ih[E];}cy.gi(E);aC(Z,id[E])A(cy iF!gC[Z jH)iw-=ih[Z];cy e6}H eK=(G==J?m3[E][J]b5)-ds+iw;v float*gk=nQ[E];af cb;dW=0;bz=-1;b(f,fU){A(gD&&((lQ[f]>=0&&lQ[f]!=E)||(G>1&&!fg[E].dd(hS t))))z;A(jg&&hS O+c2>rM)z;H O=gm[f]+gk[hS t]+eK mx dW=hS O+c2;
bz=ay.bX+f;}}W bz>=0;};r p2=bs N,H af,S dW,B bz)aV e5[N];aM oo=!bF?(nw|(bp[N]>=0?(1ULL<<bp[N]):0ULL)):0ULL,on=ay.aA^kc[E];B C=fa.qK(!bF?oo:on,m(cE));A(C<0){C=m(cE);cE.a0({oo,on,af,-1,0,fX,(ev)E});}B l=m(dN);dN.a0({af,dW,(ev)E,hL bX,bz});hL bX=l;++hL D;A(af>hL aq)hL aq=af;
}s bF){aG(aM Y=iu fA{bl jR(Y);A((Q&lj[N])!=lj[N])z pL)p2(N,af,dW,bz);cP{gO ae++mQ;r jN=bs E)->X{A(!eI fu||dp[E]==mQ q dp[E]=mQ;bl no[E]pL){o3[N]=af;o1[N]=dW;o2[N]=bz;gO.bg(-af,N);aF}dz};A(gD&&G>1){b(f,fU)aC(E,i1[fw[f].t])jN(E);bT gD||(lX>0&&lX<=14)){fj Y=eI my c4{
B rn=bB?3:(fU<=2?14:9);r li=bO v aL&O,B t){B h=0;aC(E,O)A(jN(E)&&++h>=t)bj;b(f,fU){fF hS t;A(bB&&t<J)aC(E,i1[t])jN(E);li(f6[t],rn)n bB)fj Y=eI bN&aH[fX]my;li(gM[G],6);A(ai)li(ck?ln[G]:e5,8);A(m(gO)<(bB?3:oj))fj Y=eI my;}B fh=gD&&G==1?m(gO):i(oj,m(gO));ek(gO,fh);
b(C,fh){bl gO[fC;p2(N,o3[N],o1[N],o2[N])fG cE c5 q X h2=(m(cE)>gG);A(h2)dT=o;B l3=h2?gG:m(cE);fd ae A(h2){b(C,m(cE))fd.bg(-hL aq+(kO?ro*gJ(hL Q&nn)b5),C);ek(fd,gG);}gQ ae bn ae gQ.ej(l3);r ib=bO X a2,bc<az>&O w a2){O ae O.ej(l3 aw;ib(f7,mX);ib(bF,mV);ib(bB,mW);
ib(kZ,mU);ib(ck,mS);b(f,l3){v r&K=cE[h2?fd[f].ed:f];B iO=m(bn)s h2&&!bF){pH bn.a0(dN[l])c4{bf ae pH bf.bg(-dN[l].K,l);B fh=i(m(bf),pt);ek(bf,fh);b(V,fh)bn.a0(dN[bf[V].ed]);}gQ.a0({K.Q,K.aA,K.aq,iO,m(bn)-iO,-1,(ev)-1});A(f7){az F=hg[K.N];F.de(K.F);mX.a0(F);
A(bF){az e=es[K.N];e.gi(K.F);aC(O,cJ[K.F])A(mH[O].oh(F cf)e.de(O);mV.a0(e)n bB){az M=aH[K.N],e;M.gi(K.F);iB e bN=ip bN&~F bN;aC(Z,i1[K.F])A(e iF!M iF!fg[Z].fO(e cf)M.de(Z);aC(Z,id[K.F])A(e iF!M iF!gC[Z].fO(e cf)M.de(Z);mW.a0(M)n kZ){az e=kH[K.N];e.gi(hW[K.F]);
mU.a0(e)n ck){az e=he[K.N];e.gi(b2[K.F]);mS.a0(e)fG f7)hg.bW(mX);A(bF)es.bW(mV);A(bB)aH.bW(mW);A(kZ)kH.bW(mU);A(ck)he.bW(mS)n ns)*ns=ab()-f5;A(bn c5 q A(kY)*kY=!dT;fd ae b(C,m(bn))fd.bg(-bn[C].K,C);f4(dR(fd));A(nb.M){lP();nb.M=j;}X eK=!gy&&!dT,kN=j;B bA=i(m(fd),eK?8:24);
bZ bz=-1.0L;S aW=1LL<<62;b4 cN aQ;b(f,bA){B C=fd[f].ed,N=bn[C].N;cN[0]=cN[J+1]=J;cN[J]=bn[C].t;gF(G,J-1,1){cN[G]=md[G][N];N=mf[G][N]n gN)gB(cN+1,cN+J+1);hG d4(cN,fo s a6)z;A(d7)je(cN,au);A((eK&&!f)||(!eK&&(d7?(!kN||bz<0||dr(au)>bz):(!kN&&D<aW)))w d7)bz=dr(au);
cx aW=D;kN=o;cM(mZ,cN);fx=h;jO=l;bx=D;}}W kN;bE qJ(e3 fR,H ax,B*mZ,kl bb){X eK=j;W lS(c,fR,ax,J<=18?30000:4096,j,mZ,fx,jO,bx,k,&eK,c7 0,j)&&eK;}using qT=X(*)(H,H,H,B*,S&,S&,S&,H);bd X qy(qT kJ bb){B T aQ;mz dF=j;A(kJ(c7 c7 a8,T,au,k)){em(T);bu;}
H c=cw(aP?fL:50000LL*(J-1)),y av,x=1e9;ca<9 cs C w!kJ(c,2.0e-6,a8,T,au,k))aU;bu;A(d7){em(T);A gd>0){H cI=cw(h);A(gf(cI-c)<=c*1e-9){hx=o;bj(c*gd)<1.0?y:x)=c;c=pI?i8:cI);A(y>0.0&&x<=y*(1.0+1e-6))aU;z;cP{H l7=a8,fa=a8*2.0 fv=j bk K=0;K<28 cs K w!kJ(c,2.0e-6,fa pP a6=o;
bj l7=fa;fa*=2.5 n a6)aG(B K=0;K<12 cs K){H Q=0.5*(l7+fa)s kJ(c,2.0e-6,Q pP fa=Q c4 l7=Q;}}H cI=cw(aP?fL:h);A(gf(cI-c)<=c*1e-5)aU;c=pI?i8:cI);}W dF;bE lA(v aL&b1,e3 fb,aL&fe bb,B cV=-1,B mM=-1,cT*c2 f9,cT*co f9){B G=m(b1)s G){fe ae aF}A(G==1){fe=b1;aF}B K=G+1;
H fM=1e-6;cT Q(K*K,0.0);A(cV>=0&&cV<J)gc{H Z=ag(cV,b1[C],c);Q[G*K+C]mq n mM>=0&&mM<J)gc{H Z=ag(b1[C],mM,c);Q[C*K+G]mq;}gc aV b1[C];b(V,G)A(C!=V&&!dn[E][b1 bt){H Z=ag(E,b1[V],c)-fb*g7[E][b1 bt;Q[C*K+V]mq;}}H hk=fM*40.0;gc{Q[C*K+C]=1e18;b(V,G)A(C!=V&&dn[b1 ah[b1 bt)Q[C*K+V]=hk;
}Q[G*K+G]=1e18;aL ap s nh(K,K,Q,ap,k,c2,co)q aL ay(K,-1);cm d3;b(C,K)A(ay[C]<0){aL D bk Y=C;ay[Y]<0;Y=ap[Y]){ay[Y]=1;D.a0(Y);}d3 .a0(cd(D));}aG(B F=m(d3);F>1 aI;--F){bl-1,a=-1,Y=-1,a1=-1;H af=1e30;b(C,m(d3))A(!d3[C]c5&&(N<0||d3[C]bH<d3[N]bH))N=C;v r&aH=d3[N];
B jA=m(aH);b(bX,m(d3))A(bX!=N&&!d3[bX]c5){v r&gj=d3[bX];B y=m(gj);b(C,jA)aV aH[C],eF=aH[(C+1)%jA];H hg=Q[E*K+eF];b(V,y){B O=gj[V],oD=gj[(V+1)%y];H d=Q[E*K+oD]+Q[O*K+eF]-hg-Q[O*K+oD];A(d<af){af=d;a=bX;Y=C;a1=V;}}aT a<0)aU;v r&gj=d3[a];B y=m(gj);aL g8;g8 .ej(y+jA);
aS(f,0,a1)g8 .a0(gj[f]);eE(f,jA)g8 .a0(aH[(Y+f)%jA]);bo(f,a1+1,y)g8 .a0(gj[f]);d3[a]=cd(g8);d3[N]ae}fe ae fe.ej(G);b(d,2)fn D:d3)A(!D c5){bl-1;b(C,m(D))A(D[C]==G)N=C;A((N>=0)!=(d==0))z;bo(f,(N>=0?1:0),m(D)){B O=D[((N>=0?N:0)+f)%D bH];A(O<G)fe.a0(b1[O]aw W m(fe)==G;
aa lr(B*T w!ac||J<=2)W;S au;kL(T,au);B dh=0;X k9=(d7);bZ aq=k9?dr(au):-1.0L;S aW=D;bo(e,1,J){B a2=T[e],K=T[e+1],t=T[e==1?J:e-1];h+=bY[t][a2]-bY[a2][K];l+=bm[t][a2]-bm[a2][K];D+=(mI-as[a2])*b8[a2]-as[a2]*(jd-b8[a2]);A(d7){bZ N=dr(au)s k9||N>aq){k9=o;aq=N;dh=e;
aW=D;}bT!k9&&D<aW){aW=D;dh=e;aT dh>0)rotate(T+1,T+1+dh,T+J+1);aa jt(B*T){ku T);e1||ao>bh(1.035))W;H dX eV 35&&ao>a5 eb{pG=0,aW=0;H dh cb;eE(F,J)aV P.aX,y=aN,x=aJ;aC(Z,by[E])y=g(y,P.cc+1);kp x=i(x,P.cc-1);aS(D,y,x)A(D!=F){hF,F,D,eQ);S h,l,G;jL(P,eQ,h,l,G);
A(G>=0)z;H e=(c*h hH l-a8*G)/(-G*a8);A(e>dh&&i9){dh=e;hX=Y;jW=a1;jX=be;c1=h;dM=l;aW=G fG hX<0)aU;P.kz(hX,jW,jX,c1,dM,aW);dX}e1){cM(T,P.T);e8}bE k6(bR,v ep&a3,e3 ax,X aR bb,X&cD,X&ay){cD=ay=j;B aK=m(a3);A(aK<2||aK>13||fl q B F=a3 .front().dV,M=a3 .back().ed,kQ=P.cr,js=P.d8;
X qR=(dA==aK);B cp[13],iy[13],eK[13],dL[13],cY[13];S i0[13],eP[13];al az mC[13],i2[13];aM gL[13]={},nR[13]={};iE{B Y=a3[C].dV,a1=a3[fC;cp[C]=a1-Y+1;iy[C]=P.T[Y];eK[C]=P.T[a1];i0[C]=P.bv[a1]-P.bv[Y-1];eP[C]=P.ci[a1]-P.ci[Y-1];fF F,e=M-cp[C]+1;mC[C]fs i2[C]fs b(f,cp[C])aV P.T[Y+f];
t=g(t,aN-f);e=i(e,aJ-f);mC[C]e6 i2[C].h1(dI[E]cf;}dL[C]=t;cY[C]=e;}iE b(V,C)A(mC[V].fO(i2[C]cf){gL[C]fq V;nR[V]fq C n qR)iE{dL[C]=g(dL[C],F+gJ(gL b6);cY[C]=i(cY[C],M-gJ(nR b6);A(dL[C]>cY[C]q}b4 aj aQ,eG aQ;S c1=dE,dM=P.dH,aW=ao;X eu=j;r cO=bO bP a){X h6=o;
b(f,aK)A(a[f]!=f){h6=j;aU n h6){ay=o;W;}cM(aj,P.T);bl F;b(f,aK)aS(G,a3[a[f]].dV,a3[a[f]].ed)aj[N++]=d9;hG d4(aj,fo s a6)W cg>a5)cD=o;A(qc(au,c1,dM,aW,aR)){c1=h;dM=l;aW=D;eu=o;cM(eG,aj aw;r lV=bs C,B V)->H{W aR?0.0:ag(C==aK?kQ:eK[C],V==aK+1?js:iy[V],c);};{
H iK[14][14],oE[14],el[14];iE{oE[C]=lV(aK,C);el[C]=lV(C,aK+1);b(V,aK)iK[eX=C==V?-1e18:lV(C,V);}B gH=1<<aK;v H eD cb;al H ak[(1<<13)*13];al im c9[(1<<13)*13];b4 kS[1<<13];al S kT[1<<13];fill(ak,ak+gH*aK,eD);kS[0]=0;kT[0]=0;bo(Q,1,gH){fF Q&-Q,C=jQ(t);kS[Q]=kS[Q^t]+cp[C];
kT[Q]=kT[Q^t]+i0[C];}iE A(!gL[C]&&F>=dL[C]&&F<=cY b6 ak[(1<<C)*aK+C]=oE[C];bo(Q,1,gH-1){bl F+kS[Q],cy=(gH-1)^Q;X iv=j bk Y=cy fA A(N>cY[jQ(Y)]){iv=o;aU n iv)z;v H*jy=&ak[Q*aK];B gs[14],D=0 bk Y=Q fA{fF jQ(Y);A(jy[t]>gW)gs[D++]=t n!D)z;S rc=kT[Q]bk Y=cy fA aV jQ(Y);
A(N<dL[E]||N>cY[E]||(Q&(B)gL[E])!=(B)gL[E])z;H ds=-ax*rc*eP[E],af=eD;B i6=-1;b(f,D){fF gs[f];H O=jy[t]+iK[t][E]mx i6=t;aT i6>=0){B C=(Q|(1<<E))*aK+E;A(af+ds>ak b6{ak[C]=af+ds;c9[C]=(im)i6;}}}}B a2=gH-1,t=-1;H af=eD;iE A(ak[a2*aK+C]>gW&&ak[a2*aK+C]+el[C]>af){
af=ak[a2*aK+C]+el[C];t=C n t<0 q B a[14]bk f=aK-1,D=a2;f>=0;--f){a[f]=t;bl c9[D*aK+t];D^=1<<t;t=N;}cO(a)n!eu q hq(P.T+F,eG+F,fE*(dA));P.gR(c1-dE,dM-P.dH,aW-ao,ct;e8 aF bE rB(bR,v ep&a3,H c,X aR bb){X cD=j,ay=j;A(aR)W k6(P,a3,c7 a8,o,k gU;H ax=ao>=bh(0.96)?lG():a8;
A(k6(P,a3,c,ax,j,k gU)aF pF k6(P,a3,c,g(a8,ax*0.35),j,k gU)aF A(ay||!cD q aG(H Q:{2.5,8.0,25.0,90.0}w fl)aU;A(k6(P,a3,c,ax*Q,j,k gU)aF A(ay||!cD)bj dz}bd ep oe(cF,aL at){f4(dR(at));at.erase(unique(dR(at)),at fm;ep m7;B D=F;aC(Y,at)A(Y>=D&&Y<M){m7 .bg(D,Y);
D=Y+1;}m7 .bg(D,M);W m7;}bd ep mE(v bR,cF,B aK,H c,X aR,dk&aD,B mP){B j6=dA;aK=i(aK,j6);gI fT;fT.ej(j6-1);bo(G,F,M)aV d9,O=P.e0;H K=aR?0.0:(ko);A(mP!=0&&aY*gZ>fr*an)K-=(kd)*a8*20.0;A(mP==2)K+=aD.jq()*g(1e-4,h9*0.6);fT.bg(K,G);}aL at;A(mP==3&&m(fT)>aK-1){B me=i(m(fT),3*(aK-1));
ek(fT,me);b(C,me)bW(fT[C],fT[bI C,me-1)])c4 ek(fT,aK-1);b(C,aK-1)at.a0(fT[fC);W oe(F,M,cd(at));}aL gx(v bR,H c,B l5);bd X pq(bR,cF,v char*fN,e3 ax,X&cD,X&ay){cD=ay=j;B cp=dA;A(cp<3 q b4 cS[p],dO[p],bp[p],cI hR S kW aE,kX aE;bl 0,a=0;
eR(fN[G]?cS[N++]:dO[a++])=d9 s N||!a||(fI*(a+1)>32768 q kW[0]=kX[0]=0;b(C,N){kW[dD=kW[C]+as[cS ah;bp[C]=0;}b(V,a){kX[V+1]=kX[V]+as[dO bt;cI[V]=0 n cW)b(C,N)b(V,a){A(dI[cS ah.dd(dO[V]))bp[C]=V+1 ft dI[dO bt.dd(cS b6)cI[V]=g(cI[V],C+1);}B h7=a+1,mL=(fI*h7*2;
v H eD cb;al H ak[65536];al im c9[65536];fill(ak,ak+mL,eD);B kQ=P.cr,js=P.d8 s bp[0]&&a9[cS[0]]<=F&&F<=a4[cS[0]])ak[h7*2]=ag(kQ,cS[0],c)s cI[0]&&a9[dO[0]]<=F&&F<=a4[dO[0]])ak[3]=ag(kQ,dO[0],c);aS(C,0,N)aS(V,0,a){A((!C&&!V)||(C==N&&V==a))z;B aq=(C*h7+V)*2;
H in=C?ak[aq]:eD,io=V?ak[aq+1]:eD;X iO=in>gW,du=io>gW s iO&&!du)z;B bM=F+C+V,rG=C?cS[C-1]:J,rH=V?dO[V-1]:J;S bK=kW[C]+kX[V];r oO=bs Z,B cE){H af=iO?in+ag(rG,Z,c):eD;im dS=0;A(du){H O=io+ag(rH,Z,c)mx dS=1;}}H oq=af-ax*(b8[Z]*bK);A(oq>ak[cE]){ak[cE]=oq;c9[cE]=dS;
}};A(C<N&&V>=bp[C]&&a9[cS ah<=bM&&bM<=a4[cS ah)oO(cS[C],((C+1)*h7+V)*2);A(V<a&&C>=cI[V]&&a9[dO bt<=bM&&bM<=a4[dO bt)oO(dO[V],(C*h7+V+1)*2+1);}B hk=(N*h7+a)*2;H hi=ak[hk]>gW?ak[hk]+ag(cS[N-1],js,c):eD;H iz=ak[hk+1]>gW?ak[hk+1]+ag(dO[a-1],js,c):eD;
A(hi<gW&&iz<gW q B K=iz>hi,gQ=N,o4=a;b4 aj aQ;cM(aj,P.T);X h6=o;gF(G,M,F){im bM=c9[(gQ*h7+o4)*2+K];B O=K?dO[--o4]:cS[--gQ];A(O!=d9)h6=j;aj[G]=O;K=(B)bM n h6){ay=o;dz}hG d4(aj,fo s a6 q A(D>a5){cD=o;dz}e1&&!ir(au,hD q hq(P.T+F,aj+F,fE*cp);P.gR(h-dE,l-P.dH,D-ao,ct;
e8 aF bE q2(bR,cF,v char*fN,e3 k){H ax=ao>=bh(0.99)?lG():a8;X cD=j,ay=j;A(ki,ax gU)aF pF ki,g(a8,ax*0.35)gU)aF A(ay||!cD q H y=ax,x=ax*2.5 bk K=0;K<5 cs K w ki,x gU)aF A(!cD)aU;y=x;x*=3.0 n!cD)aG(B K=0;K<4 cs K){H gz=i8;A(ki,gz gU)aF(cD?y:x)=gz;}
dz bE py(bR,H&c bb,dk&aD,X cl w J<6||fl q kg;al char fN aQ;r m1=bO cF w!q2(P,F,M,fN,c,k)q bu;dX aF};r mK=bO cF,B Y,B a1){F=g(1,F);M=bU M);fF dA,N=a1-Y+1,a=t-N;A(t<4||N<1||a<1||(fI*(a+1)>32000 q mr t);aS(G,Y,a1)fN[G]=1;W m1(ct;};B aK=(ac||fQ>=80)?i(75,g(16,J/4)):i(48,g(12,fQ/2));
eV(cl?10:6)aI eb{r hc=gx(P,c,16)fv=j;ca<i(m(hc),f?4:(cl?8:5))&&!a6 cs C){B Q=hc[C],F=g(1,Q-aK+1),M=bU Q+aK),E=T[Q],O=T[Q+1];b(V,i(3,cK[E]))eS[dm[E]bt;A(N>Q&&N-Q<=125)M=g(M,bU N+6));}b(V,i(3,ef[O]))eS[dj[O]bt;A(N<=Q&&Q-N<=125)F=i(F,g(1,N-6));}
bQ((Q-F+2)*(M-Q+1)>32000 w Q-F>M-Q)++F;cx--M n mK(F,M,F,Q)){a6=o;bj ks(2,iD&&!a6 cs V)eS[dm[E]bt;A(N<Q&&Q-N<=85){B a=31000/(Q-fI-2,Y=g(1,N-12);a6=mK(Y,bU Q+i(aK,g(8,a-(N-Y)))),N,Q-1 aw ks(2,ef[O])&&!a6 cs V)eS[dj[O]bt;A(N>Q+1&&N-Q-1<=85){B a=31000/(N-Q)-2,a1=bU N+12);
a6=mK(g(1,Q-i(aK,g(8,a-(a1-fI))+1),a1,Q+1,N-1)fG!a6)aU n cW&&!dt)eV(cl?4:2)aI eb aV T[dZ)],D=E;aL b7={E};bQ(m(b7)<36&&!by[D]c5){D=by[D][bS(m(by[D]))];b7 .a0(D);}D=E;bQ(m(b7)<36&&!cJ[D]c5){D=cJ[D][bS(m(cJ[D]))];b7 .a0(D);}bl m(b7);A(N<3)z;B y=J,x=1;aC(Y,b7){
y=i(y,bL[Y]);x=g(x,bL[Y]);}B Q=bU N+30000/(fI),F=g(1,y-g(0,Q-(x-y+1))/2),M=bU F+Q-1);F=g(1,M-Q+1);mr(dA));aC(Y,b7)A(bL[Y]>=F&&bL[Y]<=M)fN[bL[Y]]=1;m1(ct n ab()<k){bl i(24,g(6,J/20)),Q=bU N+28000/(fI),F=Q>=J?1:dZ-Q+1),M=bU F+Q-1);gI O;O.ej(dA);
eR O.bg(ag(T[cG,ba,c)+ag(ba,e0,c)+aD.jq()*g(1e-4,h9*0.5),G);B G=i(N,m(O)/2);A(G>=2){ek(O,G);mr(dA));gc fN[O[fC]=1;m1(ct;}}W dF;bE nr(bR,cF,e3 rd bb){B Q=dA;A(Q<8||Q>180||fl q A(!ac){eR A(a9[d9]>F||a4[d9]<M q az d;d fs eR aV d9;A(d fu q d.h1(cQ[E]cf;}}
aL b1(P.T+F,P.T+M+1),b2 s lA(b1,c,rd,b2,k,P.cr,P.d8)q b4 aj aQ;cM(aj,P.T);b(C,Q)aj[F+C]=b2[C];hG A(!d4(aj,fo q e1&&!ir(au,hD q P.fK(aj);e8 aF}bd aL gx(v bR,H c,B pw w J<2)W{};gI O;O.ej(J-1);bo(G,1,J)A(!(ew[d9]&&ew[P.e0]))O.bg(ag(d9,P.e0,c),G);
A(O c5)bo(G,1,J)O.bg(ag(d9,P.e0,c),G);B fh=i(pw,m(O));ek(O,fh,o);aL e;e.ej(fh);b(C,fh)e.a0(O[fC);W e;}d6 qZ{iI&K;H c,l5;B cn[7]={},rA=0;X fO(B aO,H j2){B ho=B(min_element(cn,cn+aO)-cn);B F=cn[ho];S oY=ce[F],bK=0;B of[7],og[7];bo(C,1,aO){B Y=cn[(ho+1)%aO],a1=J;
b(V,aO)A(cn[V]>Y&&cn[V]<a1){a1=cn[V];ho=V n a1==J q of[C]=Y;og[C]=a1;bK+=(oY-ce[Y])*(eC[a1]-eC[Y]);oY+=ce[a1]-ce[Y]n j2<=a8*bK||K.db+bK>a5 q gr a;cM(a bD,K.T);bo(C,1,aO)aS(V,of[C]+1,og[C])a[++F]=K.T[V]s em(a bD)q K.fK(a bD);c=cw(K.ec);
aF bE oL(B aO,H j2 w(++rA&511)==0 dY>=l5)aF B G=cn[aO-1],E=K.ba;j2-=ag(E,K.e0,c);A(aO>=5&&(aO&1)){H d=j2+ag(E,K.T[cn[0]+1],c);A(d>0.0&&fO(aO,d))aF}A(aO>=7 q b(C,i(aO<3?12:5,cK[E])){B O=dm[E][C],M=K.bL[O]-1 s M||find(cn,cn+aO,M)!=cn+aO)z;H dK=j2+ko;A(dK<0)z;
cn[aO]=M;A(oL(aO+1,dK))aF}dz}b9 qs(){aG(B G:gx(K,c,160)w ab()>=l5)W;cn[0]=G;oL(1,0.0 aw};bd X rF(bR,H&c,X gk,e9)mm q bP T=P.T;r lO=bO){e8 dX aF};S ad;hF,M,D,eQ)cg>M?(D<=a4[b3]):(D>=a9[aX])){jL(P,eQ,ad)km i9){kt;W lO();aT gk&&M>F&&(D>M?(D<=a4[aX]):(D>=a9[b3]))){
qF(P,F,M,D,ad)km P.qm(F,M,D)){P.qf(F,M,D,ad);W lO();aT gk&&D>M+1&&M>F){S h,l,G;P.jx(eT;P.jx(M+1,D,h,l,G);bJ+=h;cH+=l;bK+=G;ee(cr,b3,cr,aX,bJ,cH);ee(aX,T[D],b3,d8,bJ,cH);ee(d8,mp,bJ,cH)km P.kC(ct&&P.kC(M+1,D)){gB(P.T+F,P.T+M+1);gB(P.T+M+1,P.T+D+1);P.gR(ad,F,D);
P.kK();W lO(aw dz bE qt(bR bb,B ar=18 w J<4 q kg,gk=(dx>0.35);A(gk)P.kK();H dX r df=gx(P,c,16);r fW=bO e9){W rF(P,c,gk,F,M,D);};r cO=bs y,B x,X hA)aV T[y],O=T[x];b(V,i(ar,ef[E])){B a=bL[dj[E]bt;A(fW(da,a>x?a:a+1))aF}b(V,i(ar,cK[O])){B a=bL[dm[O]bt;A(fW(da,a<y?a:a-1))aF}
A(hA){aC(D,df)A(fW(da,D>x?D:D+1))aF A(fW(da,1)||fW(da,J))aF}dz};kf{B Y=aX;b(C,i(ar,cK[Y]))pW aA=cO(F+1,N-1,o)ft N<F&&C<i(ar,8)){aC(D,df)A(!aA&&D>=N&&D<F)aA=fW(N,D,F)s aA&&N>1)ks(ar,cK[T[N-1]])&&!aA;++V){B a=bL[dm[T[N-1]]bt-1 pa n!aA&&F<J)ks(ar,ef[T[F+1]])&&!aA;
++V){B a=bL[dj[T[F+1]]bt pa;aT aA){bu;bj}}eV i(m(df),18)aI eb ch=df[f];A(F<1||F>=J)z;B Y=aX;b(C,i(8,cK[Y]))pW{aG(B D=N;D<=J pE bk D=1;D<=F pE;bT N<F)aG(B a=N;a<F&&!aA;++a)aA=fW(N,a,F);A(aA){bu;bj}}aG(B M=2;M<=J cs M){B O=b3;b(C,i(ar,ef[O]))eS[dj[O]ah;A(N<M-1&&cO(N+1,M-1,j)){
bu;bj}}W dF dC qE(v bR,e9,B a[3],B ap[3],S&bJ,S&cH,S&bK){eB=F;cu=M;eA=D;ap[0]=P.T[D];ap[1]=P.aX;ap[2]=P.b3;A(pN])n cu>eA){bW(cu,eA);bW(ap[1],ap[2])n pN]);}r kM=bs C){W C==eB?ap[0]:(C==cu?ap[1]:(C==eA?ap[2]:P.T b6);};B ay[6]={eB-1,eB,cu-1,cu,eA-1,eA};B eF=(B)(unique(ay,ay+6)-ay);
bJ=cH=0;b(f,eF){B G=ay[f];bJ+=bY[kM(G)][kM(G+1)]-bY[d9][P.e0];cH+=bm[kM(G)][kM(G+1)]-bm[d9][P.e0];}S du=P.bv[cu-1]-P.bv[eB],eM=P.ci[cu-1]-P.ci[eB],h0=P.bv[eA-1]-P.bv[cu],bq=P.ci[eA-1]-P.ci[cu];r nz=bs rL,B lu,B lv){
W as[rL]*(eM+bq+b8[lu]+b8[lv])+as[lu]*(bq+b8[lv])+b8[lu]*du+b8[lv]*(du+h0);};bK=nz(ap[0],ap[1],ap[2])-nz(P.T[eB],P.T[cu],P.T[eA])bG X ql(v bR,v B a[3],v B ap[3]w!cW)aF r d5=bs Z){W Z==ap[0]?eB:(Z==ap[1]?cu:(Z==ap[2]?eA:P.cc));};b(f,3){
aC(Z,cJ[ap[f]])A(d5(Z)<=a[f]q aC(Z,by[ap[f]])A(d5(Z)>=a[f]q}aF bE qu(bR bb,B ar=14 w J<3 q kg;H dX aG(B F=1;F<=J cs F){B il=aX;A(ew[il])z;b(qP,i(ar,ef[il])){B M=bL[dj[il][qP]]+1;A(M<1||M>J||M==F||M<a9[il]||M>a4[il])z;B hA=b3;A(ew[hA])z;b(qQ,i(ar,ef[hA])){
B D=bL[dj[hA][qQ]]+1 cg<1||D>J||D==F||D==M||D<a9[hA]||D>a4[hA])z;B dy=T[D];A(F<a9[dy]||F>a4[dy]||ew[dy])z;B a[3],ap[3];S ad;qE(P,F,M,D,a,ap,ad)km ql(P,a,ap)){P.T[eB]=ap[0];P.T[cu]=ap[1];P.T[eA]=ap[2];P.gR(ad,eB,eA);e8 dX bu;goto rf;}}}rf:;}W dF;bE hz(bR,X aR bb,X g0=j){
kg;H dX r hb=bO){e1){e8 dX}};r jV=bO hE)->X{A(aR)W bK<0;A(ao+bK>a5 q W ao>a5||n5(P,ad,c);}bk bM=0;bM<4 cs bM){X eu=j;B rb=(aR||g0)?i(J-1,20):i(J-1,6)bk F=1;F<=J cs F)aV aX s jJ){pG=0,aW=0;H aq cb;r ik=bs D w D<1||D>J||D==F||D<aN||D>aJ)W;hF,F,ke s jV(ad))W;
H K=c*bJ hH cH-a8*bK;A(K>aq&&i9){aq=K;hX=Y;jW=a1;jX=be;c1=bJ;dM=cH;aW=bK;}};b(C,ef[E])eS[dj[E]ah;ik(N<F?N+1:N);}b(C,cK[E])eS[dm[E]ah;ik(N>F?N-1:N)n hX>0){P.kz(hX,jW,jX,c1,dM,aW);hb();eu=bu;z;}}aG(B cp=(aR||g0?1:2);cp<=rb&&F+cp-1<=J;++cp){B M=F+cp-1,O=b3;X bw=j;
r jY=bs D)->X mm||(D>M?D>fJ:D<aN)q hF,M,ke s jV(ad)||!i9 q kt;hb();aF};A(aR||g0){B b2=(J>250&&cp>5)?2:1,g5=bU fJ),j8=g(1,aN);bo(G,F,M)g5=i(g5,a4[ba]+M-G);aS(G,M+1,g5)A(G-cp<a9[ba]){g5=G-1;bj aG(B D=M+1;D<=g5&&!bw;D+=b2)bw=jY(D);aS(G,F+1,M)j8=g(j8,a9[ba]-(G-F));
gF(G,F-1,j8)A(G+cp>a4[ba]){j8=G+1;bj aG(B D=F-1;D>=j8&&!bw;D-=b2)bw=jY(D)c4{ca<i(ga,24)&&!bw;++C)eS[dj[E]ah;bw=jY(N>M?N:fI;}ca<i(cK[O],24)&&!bw;++C)eS[dm[O]ah;bw=jY(N<F?N:N-1);aT bw){eu=bu;bj}}kf aV aX,j9=bU aJ);aS(M,F+1,j9)A(a9[b3]<=F){S ad;lM(P,eT;A(jV(ad)&&P.lE(ct){
P.ll(eT;hb();eu=bu;E=aX;j9=bU aJ)fG!jJ&&(!dt||g0||kD<=0)aI){X aA=qt(P,k,dt?10:(g0?20:14));A(aA){eu=bu;hb();}kD=aA?0:2;bT kD>0)--kD;A((dx>0.45||aR||g0||kF<=0)aI){P.kK();X aA=j;r mJ=bO cF w M<=F+1||M>a4[aX]||F<a9[b3]q S ad;nX(P,eT;A(jV(ad)&&P.kC(ct){P.nq(eT;
P.kK();hb();aA=eu=bu;aF}dz}s aR&&dx>0.45){kf aV aX;b(C,i(24,cK[E]))eS[dm[E]ah;A(N>F+1&&mJ(F+1,N))aU;A(N<F-1&&mJ(N+1,F))bj aT!aA||g0||aR)kf aS(M,F+2,J){A(M>a4[aX])aU;mJ(ct;}kF=aA?0:5;bT kF>0)--kF s jJ&&(dt||l0||g0||kE<=0)aI){X aA=qu(P,k,(dt||l0)?16:10);A(aA){
eu=bu;hb();}kE=aA?0:5;bT kE>0)--kE s eu)bj W dF;bE px(bR,H&c mv A(ac){al v B qv[]={2,3,4,6,8};eV(cl?22:10)aI eb{B b2=bI bU 22),bU cl?160:95)),F;A(ai&&f<6&&J>=30){B ar=qv[bS(5)],ra=bI 1,ar-1)*J/ar;F=d2(ra-b2/2+bI-8,8),1,J-b2+1)c4 F=dZ-b2+1);H fb=(ai&&(f&1))?(f%4==1?0.35:1.5)b5;
A(nr(P,F,F+b2-1,c,fb,k)){bu;dX}cP{ep k5 bk K=1;K<=J;){az d{};B l=K;bQ(l<=J&&!d.dd(P.T[l])&&!ew[P.T[l]]){d.h1(cQ[P.T[l]]cf;++l n l-1>=K+1)k5 .bg(K,l-1);K=(l==K)?K+1:l;}eV i(m(k5),cl?16:6)aI eb{r[F,M]=k5[bS(m(k5))];A(dA<8)z;A(dA>100){F=bI F,M-80);M=F+80;}
H fb=ai?(f%3==0?0.0:(f%3==1?0.35:1.2))b5;A(nr(P,F,M,c,fb,k)){bu;dX}}}W dF;bE pz(bR,X aR,H&c mv r cO=bO v ep&a3 w ab()<k&&rB(P,a3,c,aR,k)){bu;dX}};A(J>=3 aI){B aK=bU cl?12:10),k4=g(2,aK/2);ep a3 bk F=1;F<=J-aK+1 aI;F+=k4){a3 ae bo(G,F,F+aK)a3 .bg(G,G);cO(a3)n J>aK){
a3 ae aS(G,J-aK+1,J)a3 .bg(G,G);cO(a3);aT J>12 aI){cO(mE(P,1,J,cl?13:12,c,aR,aD,0));cO(mE(P,1,J,12,c,aR,aD,1));r hc=gx(P,c,24);eV i(m(hc),cl?10:4)aI eb{aL at={hc[f]};B qz=ac?J:i(120,g(20,fQ/2))bk V=0;V<m(at)&&m(at)<12;++V){b(d,2)aV P.T[at[V]+d],count=d?ga:cK[E];
b(C,i(count,10)){bl d?P.bL[dj[E]ah:P.bL[dm[E]ah-1;A(N&&N<J&&abs(N-hc[f])<=qz&&find(dR(at),N)==at fm{at.a0(N);bj}aT m(at)<4)z;f4(dR(at));cO(oe(at.front()+1,at.back(),at));}eV(cl?16:8)aI eb{B b2=bI bU 18),J),F=dZ-b2+1);cO(mE(P,F,F+b2-1,cl?bI 11,13):11,c,aR,aD,f%4)aw W dF;
bE ic(bR,X aR mv H dX A(!jJ&&J>=6 aI w py(P,c,i(k,ab()+(hQ)*0.55),aD,cl))bu;A((ac||fQ>=60)aI&&px(P,c,i(k,ab()+(hQ)*0.45),aD,cl))bu n pz(P,aR,c,k,aD,cl))bu;W dF;aa od(bR bb,dk&aD){b4 aZ aQ,ds[p];cM(aZ,P.T);r nY=bs&g1,B&eN,S&D){g1=eN=0;S h,l;cq ch=aZ[G];ds[F]=G;
g1+=g(0,a9[F]-G)+g(0,G-a4[F]);}bC n0 ds[E]>=ds[O])++eN;kL(aZ,au);};B g1,eN;S D;nY(g1,eN,D);r iy=bs C,B N,S Y){W(Y>a5?(Y-a5)*a8*100.0 b5)+C*5.0+N*20.0;};H bn=iy(g1,eN,D),cO=ab()bk C=0;!aP;++C w(C&255)==0 dY>=k)aU;H en=2.0*pow(2.5e-4,i(c6(ab()-cO)/g(1e-4,k-cO)));
B F=dZ),M=dZ);A((g1||eN)&&bS(4)){eV 8&&F>=a9[aZ[F]]&&F<=a4[aZ[F]]eb{B G=dZ);A(G<a9[aZ[G]]||G>a4[aZ[G]])F=G;}M=d2(bI a9[aZ[F]],a4[aZ[F]]),1,J)n F==M)z;bW(aZ[F],aZ[M]);B cE,d5;S bA;nY(cE,d5,bA);H dN=iy(cE,d5,bA);A(dN<=bn||aD.qr()*en<bn-dN){g1=cE;eN=d5;D=bA;
bn=dN s g1&&!eN&&d7&&em(aZ)){P.fK(aZ);W;cP bW(aZ[F],aZ[M]);}aa m2(bR bb,dk&aD,H k7=c6 H h8=c6 X aR=j){H cO=ab(),lL=k-cO;A(lL<=0.002||J<=2)W;bP T=P.T,*bL=P.bL;r jo=bs E){W bL[dj[E][aD.p0(ga)]];};r g9=bs E){W bL[dm[E][aD.p0(iD]];};H eo,jP;A(aR){eo=g(c6 0.02*a5/g(1,J));
jP=1e-4 c4{H dS=g(h9*0.55,kb*0.7),hi=hj(hD;cT dK;eV 350&&dK bH<180 eb ch=dZ),E=aX,D;A(ga&&(f&1)){D=jo(E)cg<F)++D;bT iD{D=g9(E)cg>F)--D c4 D=bI aN,aJ)cg==F||D<aN||D>aJ)z;hF,F,ke;H hh=hj(dE+bJ,P.dH+cH,ao+bK)-hi;A(hh<-1e-9&&hh>-0.2)dK.a0(-hh)n dK bH>=16){B a=m(dK)/2;
jC(dK fD,dK fD+a,dK fm;dS=dK[a]*0.55;}dS=d2(dS,8e-5,0.04);eo=dS*k7*0.68;jP=i(eo*0.4,g(1.5e-7,dS*0.035*h8));}H hv=ao>a5?8.0+2.0*f0:1.0+f0,fZ av,l1 av;r ob=bO){S a=ei+dE;fZ=a>0?log((H)a):-30.0;l1=a>0?1.0/a b5;};ob();r fw=bO gT)->H{A(aR)W-(H)D;
H Y=(h-dE)*l1,g3=(l1>0.0&&gf(Y)<0.04)?(fZ+Y*(1.0-Y*(0.5-Y/3.0))):gd>0?log((H)gd)):-30.0);W g3-a8*D hH l-(D>a5?hv*(D-a5)*a8 b5);};H kG=fw(hD,en=eo,g5=log(jP/eo),lU av;B eh=0,jc=0,mG=0;X jZ=aR||lL<=1.0;S aW=ao;b4 cj aQ;A(aR)cM(cj,T);al H j7[1025];
A(j7[1]==0.0)eE(a,1024)j7[a]=log(a/1024.0);r lf=bO hE)->X{H d=fw(dE+bJ,P.dH+cH,ao+bK)-kG;A(d>=0.0)aF A(d<-12.0*en q aM Y=aD.ha();B a=(B)(Y>>54);H a2=(Y&0xFFFFFFFFULL)*2.3283064365386963e-10;W(a?j7[a]+a2*(j7[a+1]-j7[a]):log((a2+1e-12)/1024.0))*en<d;};r lK=bO w!jZ)++mG;
A(aR){kG=-(H)ao;A(ao<aW){aW=ao;cM(cj,T);cP{ob();kG=fw(hD;}e8};r hZ=bO e9)mm||(D>M?D>a4[b3]:D<a9[aX]))W;hF,M,ke;A(lf(ad)&&i9){kt;lK(aw;X dy=!jJ;B eH=350,di=gp>=g(3,J/25)?600:900,it=960,o0=it+(dx>0.65?240:(dx>0.35?80:0));B rK=o0+(dy&&!dt?330:0);S fx=dE;B f7=m(iM);
r mg=bO){W pX);};r nP=bs E,B&y,B&x){y=aN;x=aJ;A(cW&&fc){aC(Z,by[E])y=g(y,cc+1);kp x=i(x,cc-1 aw;aL df=dy?gx(P,cw(dE),44):aL{};aG(aM C=0;;++C w!jZ)++jc;A(aR&&ao<=a5)aU s aR&&(C&63)==0){lU+=ao>a5;++eh n(C&4095)==0){H f1=ab();A(f1>=k)aU;
H c9=(f1-cO)/lL s jZ&&jc>=16384 w c9<0.08&&mG<jc*0.06&&eo<0.04){eo=i(0.04,eo*1.65);g5=log(jP/eo)c4 jZ=o;jc=mG=0;}en=eo*exp(g5*c9)s aR&&eh>0){H gn=lU/eh;lU av;eh=0;A(c9>0.88?(gn>0.0||ao>a5):gn>0.3)hv=i(1e6,hv*(c9>0.88?1.6:1.25))ft gn<0.08&&ao>=bh(0.97))hv=g(0.25,hv*0.85);
kG=fw(hD n dy&&(C&16383)==0)df=gx(P,cw(dE),44)s aR&&(C&65535)==0&&llabs(dE-fx)>g(5000LL,(ei+fx)/25)){fx=dE;hy(cw(dE)aw B Q=bS(rK);A(Q<eH)ch=mg(),E=aX,da,D;nP(E,da);A(y>=x)z;A(dy&&hI<88&&(ga||iD){A mw[E]){D=jo(E)cg<F)++D c4{D=g9(E)cg>F)--D n D<y||D>x)D=bI da)c4{
B d=bS(2)?J:bU g(8,fQ/2));D=bI g(y,F-d),i(x,F+d));}hZ(F,F,D);bT Q<di)ch,M,D=-1,e=hI,K=m(df)s ac&&!aR&&e>=48){B aA=bI 2,bU 4<<bS(4))),N=dZ-aA+1);hZ(N,bI N,N+aA-2),N+aA-1);z;bT dy&&K&&e<28){B G=df[bS(i(K,18))],Y=ba s cK[Y])z;bl g9(Y);A(N>G+1){F=G+1;M=N-1;bT N<G){
B a=K>=2&&!bS(2)?df[bS(K)]:bI N,G-1);F=N;M=(a>=N&&a<G)?a:bI N,G-1);D=G c4 z;bT K>=3&&e<60){fF hI<70?i(K,18):K,Y=df[bS(t)],a1=df[bS(t)];A(Y==a1)z;A(Y>a1)bW(Y,a1);F=Y+1;M=a1 c4{B Y=hI,t=bI 2,g(2,i(J-1,Y<45?5:(Y<78?20:g(2,J/3)))));F=dZ-t+1);M=F+t-1;}
B E=aX,O=b3 cg<1 w dy&&hI<88&&(ga||cK[O])){A mw[O]){bl jo(E);D=N>M?N:N+1 c4{bl g9(O);D=N<F?N:N-1;cP D=(K&&!bS(2))?df[bS(K)]:bI aN,fJ);}hZ(F,M,D);bT Q<it)ch=mg(),E=aX,da;nP(E,da);A(y>=x)z;B M=(!bS(5)&&F<x)?F+1:((dy&&hI<72&&(ga||iD)?(mw[E])?jo(E)+1:g9(E)-1):bI da));
A(M<y||M>x||M==F)z;A(F>M)bW(ct;A(M>a4[aX]||F<a9[b3])z;S ad;lM(P,eT;A(lf(ad)&&P.lE(ct){P.ll(eT;lK();}bT Q<o0)ch=mg();A(F>=J)z;fF bU a4[aX]);A(t<=F)z;B M=(dy&&dx>0.45&&hI<70&&F>1&&cK[cr])?g9(cr):bI F+1,bS(2)?i(t,F+g(4,i(60,fQ))):t);A(M<=F||M>t||F<a9[b3])z;S ad;
nX(P,eT;A(lf(ad)&&P.kC(ct){P.nq(eT;lK();cP{B Y=dZ-1)s cK[T[Y]])z;B a1=g9(T[Y])-1;A(a1==Y||!a1||!cK[T[a1]])z;B be=g9(T[a1])-1;A(Y<a1 w be>a1)hZ(Y+1,a1,be)ft be<Y)hZ(be+1,Y,a1);bT a1<be&&be<Y)hZ(a1+1,be,Y);aT aR w ao>aW)P.fK(cj);bT aP&&dg>=bh(0.94))f0=d2(0.5*f0+0.5*hv,c7 200.0);
cx f0*=0.5;aa ry(bR bb,dk&aD){e1)W;hz(P,o,eg(k,0.14),o);e1)W;ic(P,o,eg(k,0.14),aD,o);e1)W;m2(P,k,aD,c6 c6 o);e1){e8 W n ab()<k)hz(P,o,k,o);aa rp(bR,dk&aD,B mF w J<8||mF<=0)W;A(ac&&dx>0.5&&J>=16&&bS(3)!=0){B eM=bI 2,J/3),bq=bI eM+2,2*J/3),ow=bI bq+2,J-2);b4 a7 aQ;
kk;B a=1;eE(G,eM)kw aS(G,ow+1,J)kw aS(G,bq+1,ow)kw aS(G,eM+1,bq)kw S dK,dN,bA fv;d4(a7,dK,dN,bA,a6);A(a6&&bA<=bh(1.04)){P.fK(a7);e8 W;}}B lk=0,f7=m(iM);S nH=bh(1.04);eV mF*14&&lk<mF eb{S ad s dt&&!bS(2)){
B j6=bI 1,i(g(1,J/6),30)),F=dZ-j6+1),M=F+j6-1,D=bI a9[P.aX],a4[P.b3])cg>=F&&D<=M)z;hF,M,D,eQ);A(i9){jL(P,eQ,ad);A(ao+bK<=nH){kt;e8++lk;}cP ch=pX-1);B E=P.aX,x=bU aJ);A(cW)kp A(P.cc-1<x)x=P.cc-1;A(F>=J||ew[E]||x<=F)z;B M=bI F+1,x);A(ew[P.b3])z;A(P.lE(ct){lM(P,eT;
A(ao+bK<=nH){P.ll(eT;e8++lk;}}}}aa hw(bP T){al char cD[1<<16];char*N=cD;cq{A(G>1)*N++ =' ';B O=ba+1,ij=0;char f[8];bQ(O){f[ij++]=(char)('0'+O%10);O/=10;}bQ(ij)*N++ =f[--ij];}*N++ ='\n';fwrite(cD,1,(size_t)(N-cD),stdout);}d6 ge{gr T;mz a6=j,et=j;bZ at=-1;B cZ=0;
};d6 n9{H eq,qp;};d6 n8{H eq;bP re;};H nW hM,B,b9*N){B Q=*(bP)N;W Q==0?-(H)aJ*1e6-gY:Q==1?(H)aN*1e6+gY:Q==2?-(H)gY:Q==3?(H)gY:Q==4?-(H)gq[E]:(H)gq[E];}H qB hM c9,B G,b9*N){v r&D=*(v n9*)N;W(c9<J?ag(c9,E,D.eq)b5)-D.qp*0.002*gq[E]/J+(aJ-G<5?1e-4/g(1,aJ-G+1)b5);
}H q9 hM c9,B,b9*N){v r&D=*(v n8*)N;W((c9<J&&D.re[c9]==E)?10.0 b5)+(c9<J?ag(c9,E,D.eq)b5)-0.0004*(ai?(H)gq[E]:0.5*(aN+aJ))/J;}H qC hM,B,b9*N){W-gq[E]+((dk*)N)->jq()*100.0;aa ky(fi,bP F,B cZ){ge K;cM(K.T bD,F);K.cZ=cZ;d4(K.T bD,kh,K.a6)s K.a6)W;K.et=K.d7;A(K.et){
K.at=dr(kh);je(K.T bD,kh);}aB.a0(cd(K))bG X qo(v ge&F,v ge&M){W F.et!=M.et?F.et>M.et:(F.et?F.at>M.at:F.D<M.D);aa mD(fi){bo(C,1,m(aB)){ge G=cd(aB b6;B V=C;bQ(V>0&&qo(G,aB[V-1])){aB[V]=cd(aB[V-1]);--V;}aB[V]=cd(G);}aa oN(fi,bP a7,e3 k,B cZ,B fU,X qN){hG d4(a7,fo;
A(a6){gS,cZ);W;}b4 aj aQ,bM[p],d5[p];A(cW){H ax=ai?(qN?a8*3.0:a8)b5;b(d,2){cM(aj,a7);cq bM[aj[G]]=G;B K=d?-1:1;am aV f8[d?J-1-C:C],Q=d?J+1:0,N=bM[E];aC(Z,(d?cJ[E]:by[E]))Q=d?i(Q,bM[Z]):g(Q,bM[Z]);A(d?(N>Q):(N<Q)){B M=Q,e=d?g(1,aN):bU aJ);H aq cb;S i0=0,eP=0 bk a=N+K;
d?(a>=e):(a<=e);a+=K){B Z=aj[a];i0+=as[Z];eP+=b8[Z];A(d?(a<=Q):(a>=Q)){B Y=d?aj[a-1]:Z,a1=d?Z:aj[a+1];S bK=d?(aY*eP-an*i0):(an*i0-aY*eP);H br=ag(Y,E,c)+ag(E,a1,c)-ag(Y,a1,c)-ax*bK;A(br>aq){aq=br;M=a;}}}aG(B G=N;G!=M;G+=K){aj[G]=aj[G+K];bM[aj[G]]=G;}aj[M]=E;
bM[E]=M;}}d4(aj,fo;A(a6 w D>a5&&ai)jt(aj);ky(aB,aj,cZ)fG fU>0){fill(d5,d5+J,-1);bo(G,1,J)A(!dn[a7[G]][a7[G+1]])d5[a7[G]]=a7[G+1];n8 hf{c,d5};A(is(aj,o,q9,&hf,fU,k))ky(aB,aj,cZ aw bd S m0(fi,v aL&fP,H c,B cZ bb,cT*rl f9,cT*rm f9 w fl)W-1;aL jl s lA(fP,c,c7 jl,k,-1,-1,rl,rm))W-1;
S h=0;ca+1<J;++C)h+=bY[jl ah[jl[dD];b4 a7 aQ;kk;am a7[dD=jl[C];A(ac){lr(a7);gS,cZ);A(dx>0.7){gB(a7+1,a7+J+1);lr(a7);gS,cZ+100);cP oN(aB,a7,c,k,cZ,40,j);W h;aa pk(fi,v cm&hl,e3 k,B cZ,H fb w fl)W;b4 a7 aQ;kk;bl 1;fn h:hl){aL K;B l=N>1?a7[N-1]:-1;
A(m(h)<=1||!lA(h,c,fb,K,k,l,-1))K=h;aC(E,K)a7[N++]=E n N==J+1)oN(aB,a7,c,k,cZ,(!fc||!cW)?32:0,o);aa oz(fi,e3 k,v cT&c2,v cT&co){X ne=(m(c2)>=J&&m(co)>=J);al X gn[p];B mT=0;am{gn[C]=((b8[C]*mI+as[C]*jd)*a8<0.02);mT+=gn[C];}cT nt=c2,nu=co;
r ju=bO cm gu,H ax,B cZ,H fb,X rE=j w!ne||gu bH<2||fl)W;b4 i7[p];S d0[32],cU[32],bv[32],eP[32];H pj[32],hn[32],du[32],h0[32]bk c3=0;c3<4 cs c3){B bp=m(gu);A(bp<2||bp>32)aU;b(D,bp){d0[D]=cU[D]=0;aC(E,gu[D]){i7[E]=D;d0[D]+=aY;cU[D]+=an;}}bv[0]=eP[bp-1]=0;
bo(D,1,bp)bv[D]=bv[D-1]+d0[D-1];gF(D,bp-2,0)eP[D]=eP[D+1]+cU[D+1];X k1=(c3==0&&mT>0&&mT<J/2);cm om(bp);B bw=0;bC{b(D,bp)hP=hn[D]=du[D]=h0[D]cb;b(O,J)A(O!=E&&(!k1||!gn[O])){B D=i7[O];H hC=ag(O,E,c)+nt[O],ka=ko+nu[O];A(hC>hP){hn[D]=hP;hP=hC;bT hC>hn[D])hn[D]=hC;
A(ka>du[D]){h0[D]=du[D];du[D]=ka;bT ka>h0[D])h0[D]=ka;}B aW=i7[E];H aq cb;b(D,bp)A(hP>-1e29){S ri=d0[D]-(i7[E]==D?aY:0),T=cU[D]-(i7[E]==D?an:0);H qd=(rE&&hn[D]>-1e29)?(0.5*(hP+hn[D]+du[D]+h0[D])):(hP+du[D]);H br=qd-ax*a8*(an*(bv[D]+(ri>>1))+aY*(eP[D]+(T>>1)));
A(br>aq){aq=br;aW=D;}}bw+=(aW!=i7[E]);om[aW]fB}gu ae aG(r&h:om)A(!h c5)gu.a0(cd(h))s bw)aU n gu bH>=2)hN gu,c,k,cZ,fb);};cm a3;ca<J;){B V=C+1;bQ(V<J&&as[bV ah*b8[bV bt==as[bV bt*b8[bV ah)++V;a3 .bg(bV+C,bV+V);C=V n a3 bH>=2&&a3 bH<=32){hN a3,c,k,31,0.0);A(a3 bH<=16 w ne aI){
B K=J+1;cT Q(K*K,0.0),o7,o8;aL e;am{Q[C*K+C]=1e18;b(V,J)A(C!=V)Q[V*K+C]=-ag(C,V,c);}Q[J*K+J]=1e18;A(nh(K,K,Q,e,k,&o7,&o8))am{nt[C]=0.5*(c2[C]+o8 b6;nu[C]=0.5*(co[C]+o7 b6;}}ju(a3,c6 30,c7 j);ju(a3,c6 130,c7 o aw aG(B ar:{2,3,4,6,8,12,16})A(ar*3<=J aI){cm c1;
b(C,ar)c1 .bg(bV+C*J/ar,bV+(C+1)*J/ar);hN c1,c,k,32+ar,0.25);A(ar<=3 aI)hN c1,c,k,160+ar,1.8);A((ar==2&&ig<bh(0.75))||(ar>=3&&ar<=8)){ju(c1,c6 140+ar,0.35,j);A(ar<=6)ju(c1,2.2,150+ar,0.6,j)n ar==8)aG(B a2=0;a2<3 cs a2){H dT=(a2==0?0.005:(a2==1?0.02:0.06))*a5;
cm gP;ca<J;){aL h;S nc=0,nd=0,iX=0;bQ(C<J)aV bV[C];S gM=aY*nd-an*nc s h c5&&iX+gM>dT)aU;iX+=gM;nc+=aY;nd+=an;h fB++C;}gP.a0(cd(h))n gP bH>=2&&gP bH<=40)hN gP,c,k,170+a2,0.4 aw aa rq(fi,H&c bb){aL fP(J);iota(dR(fP),0);cT c2,co,ja,jb;S go=m0(aB,fP,c,20,k,&c2,&co);
A(go>=0&&c*(ei+go)<0.94 aI){H y=c,x=i(c*25.0,cw(go));bZ bz=aP?cL:-1.0L;ca<(ac?7:4)&&x>y*(ac?1.015:1.05)aI;++C){H Q=i8;S h=m0(aB,fP,Q,29,k,&ja,&jb);A(h<0)aU;(Q*gd)<1.0?y:x)=Q e2&&cL>bz){bz=cL;c2=ja;co=jb;}}c=i8;A(ac aI&&m0(aB,fP,c,29,k,&ja,&jb)>=0){c2=cd(ja);
co=cd(jb);aT ac&&ai&&J>=20)oz(aB,c,k,c2,co)s ac aI){r ik=bO v cm&hl,B k7 w hl bH<2||fl)W;bl 1,b0=0;fn h:hl){B K=m(h),x=N+K-1;b0=g(b0,K);aC(E,h)A(aN>x||aJ<N)W;N=x+1 n N!=J+1||b0<4)W;hN hl,c,k,k7,ai?0.25 b5);A(ai&&b0>=24 aI){cm a3;X b2=j;fn h:hl){B K=m(h);X lY=(K>=24);
A(lY&&cW){az d{};aC(E,h)d.h1(cQ[E]cf;aC(E,h)A(d fu){lY=j;aU;aT!lY){a3 .a0(h);z;}b2=o;r F=h;f4(F bD,F bD+K,iL);a3 .bg(F fD,F fD+K/2);a3 .bg(F fD+K/2,F fm n b2)hN a3,c,k,k7+2,0.35 aw;B nf=0 s fc){b4 er aQ,es aQ;dl(er,0,fE iA;dl(es,0,fE iA;am{++er[a9 ah;++es[a4 ah;
}cq{er[G]+=er[cG;es[G]+=es[cG;}cm j3;B eN=0;cq A(er[G]==G&&es[G]==G){aL M;am A(a9[C]>eN&&a4[C]<=G)M.a0(C);j3 .a0(cd(M));eN=G n j3 bH>=2&&j3 bH<=40){nf=m(j3);ik(j3,50);aT cW aI){B Q=*max_element(fz,fz+J);A(Q>=1&&Q<=30&&Q+1!=nf){cm fZ(Q+1);am fZ[fz ah.a0(C);
ik(fZ,56);aT ai&&J>=20&&iN<=J&&fc&&!cX aI)oz(aB,c,eg(k,0.22),c2,co aw X hu(bP h3,bP hr,H c);bd b9 rr(fi,H c,X c3,dk&aD){b4 a7 aQ,eG aQ;H k=dB*0.56,eL<=64?i(0.95,cz*0.25):i(1.32,cz*0.34));X q7=(!ac&&(c3||(ai&&eL<=64)))||(ac&&c3&&ai);A(q7 aI){H cj=aP?eY:c,l4=0.02;
mz jh=j;B qk=g(512,96000000/g(1,J*36));r hV=bO H gK,H ax,B qj,X gy,B rC,H q1,B qe,X gN,B*os f9 w fl q X E=j;H nS av s lS(gK,2.0e-6,ax,i(qj,qk),gy,a7,au,k,&E,q1,qe,gN,&nS)q l4=g(0.008,nS)cg>a5&&ai){jt(a7)fv;d4(a7,fo;}gS,rC);jh=E;A(os)cM(os,a7);aF};A(eL<=64){
B gw=d2(450000/g(1,J*g(8,eL)),220,900);H l9=(c3&&ai)?0.5 b5,mR=ai?a8 b5;B iq=c3?2:0;r jT=bO H F){W c3?F b5;};X f2=hV(jT(cj),mR,gw,o,70,l9,c3?1:0,j,eG);H gl=l4 e2)cj=eY;B fS=gw s jh aI){fS=d2((B)(gw*((hQ)*0.45/gl)),gw+120,eL<=40?18000:4000);
f2=hV(jT(cj),mR,fS,o,71,l9,iq,j,eG)||f2 e2)cj=eY n f2&&jh&&d7 aI){H jU=cw(h);X qO=(a5==eJ);ca<(c3?3:1)aI;++C w!hV(jT(jU),a8,g(3000,fS),qO,73+C,c7 0,j)||!jh||D>a5)aU s c3){hx=o;bj H cI=cw(h);A(gf(cI-jU)<=jU*1e-7){hx=o;bj jU=cI;aT!hx aI){
B lC=d2((B)(gw*((hQ)*0.85/gl)),220,i(fS,2400));A(hV(jT(cj),mR,lC,o,72,l9,iq,o)&&f2)hu(eG,a7,cj);A(ai&&c3 aI){gb a8*3.0,i(1100,gw*2),o,76,c6 2,j)e2&&dg>=bh(0.96)aI)gb a8*10.0,i(900,gw*2),o,77,c6 2,j);}cP{H qD=k;k=eg(k,0.52);X nI=!ac&&hV(c,c7 1400,o,78,c7-1,j);
k=qD;B gv=ac?180:(cX?320:(eL<=120?640:380));H rt=m8>bh(0.95)?5.0:(m8>bh(0.85)?2.0:1.0);H kU=ai?(cX?a8*rt:a8)b5,q0=ai?(cX?0.0:0.75)b5;bZ cN=aP?cL:-1.0L;X f2=gb kU,gv,o,70,q0,cX?0:1,j,eG);H gl=l4;S nG=D;
X pv=f2&&cN>0.0L&&(ac?(D>a5||dr(au)<cN*0.992L):((!cX||nI)&&d7&&dr(au)<cN*0.975L))e2)cj=eY s pv aI){H e=hQ;B nV=(B)(gv*(e*0.45/gl)),jB=(B)(gv*(e*0.80/gl)),fS=gv,iq=cX?0:2;H ol=cX?((!f2||nG>a5)?kU*1.8:g(a8,kU*(nG<bh(0.995)?0.65:0.80))):kU;H ok=ai?(cX?0.0:1.0)b5;
A(nV>=gv+60||(cX&&jB>=220)){fS=d2(nV,i(jB,cX?220:gv+60),i(jB,cX?1400:2200));f2=gb ol,fS,o,71,ok,iq,j,eG)||f2 e2)cj=eY;}H gA=hQ;A(gA>=gl*0.40){B lC=d2((B)(gv*(gA*0.85/gl)),180,i(fS,cX?1100:1600));
A(gb ol,lC,o,72,ok,iq,o)&&f2)hu(eG,a7,cj)n ai&&!cX&&aP&&dg>=bh(0.96)aI)gb a8*3.5,i(1000,fS),o,76,c6 2,j);A(dt&&aP&&ai&&!nI){k=dB*0.64,1.05)fv=gb 2*a8,800,o,79,c6 2,o,eG);A(gb 2*a8,720,o,79,c6 2,j)&&a6)hu(eG,a7,cj aw aT aB c5){ge K;K.T[0]=K.T[J+1]=J;am K.T[dD=f8[C];
d4(K.T bD,kh,K.a6);aB.a0(cd(K));}mD(aB)s aP){p1(o,dB*0.52,0.15));lF();A(cW)o6(dB*0.56,0.12));H ff=dB*0.62,0.22)bk a=0;a<3 dY<ff;++a){B Q=a==0?4:(a==1?2:5);A(is(a7,a<2,nW,&Q,128,ff))gS,80+a);}mD(aB)bk e=0;!aP dY<cz*0.90;++e){B ho=i(e,m(aB)-1);
ku aB[ho].T bD)s aB[ho].a6)od(P,dB*0.94,0.6),aD);cx{ry(P,dB*0.90,0.45),aD);e1&&em(P.T))aU;A(e>=2&&!aP)od(P,dB*0.94,0.6),aD)n e>=6&&!aP dY<cz*0.88&&is(a7,o,qC,&aD,32,dB*0.90,0.08))){gS,85+e);mD(aB)fG aP&&ai&&dg>=bh(0.988)){H aq av,hi=hj(fL,lq,0);fn aH:aB)A(!aH.et&&aH.a6&&aH.D>dg){
H nL=(aH.D-dg)*a8,hh=hj(aH.h,aH.l,0)-hi;A(nL>1e-4&&hh>0.0)aq=g(aq,hh/nL);}f0=d2(aq-c6 c7 40.0);A(dg>=bh(0.995))f0=g(f0,3.0);}bE hu(bP h3,bP hr,H c){b4 fy aQ,lW[p][2],f5[p][2],a7 aQ;al S c1[p][2],dM[p][2],aW[p][2];al int8_t oy[p][2],b7[p];B Q=0,d=0;fy[0]=0;
aM pA=0,pB=0,i2=0,oS=0;cq{pA^=kc[h3[G]];pB^=kc[hr[G]];i2+=lw[h3[G]];oS+=lw[hr[G]];A(pA==pB&&i2==oS)fy[++Q]=G n Q<2 q S oG=i4;b(C,Q){B y=fy[C]+1,x=fy[dD;aS(G,y,x)A(h3[G]!=hr[G]){++d;bj b(D,2){bP a=D?hr:h3;S Y=oG,aH=0,h=0,l=0;aS(G,y,x)aV a[G];aH+=an*Y+i5[E]*aY;
Y+=aY;A(G<x){h+=bY[E][a[G+1]];l+=bm[E][a[G+1]];}}c1[e4=h;dM[e4=l;aW[e4=aH;lW[e4=a[y];f5[e4=a[x];}aS(G,y,x)oG+=as[h3[G]]n d<2 q kk;X dF=j;bZ bz=aP?cL:-1.0L;r mk=bO H ax,S&bx,X&dv)->X{r ii=bs C,B D){W c*c1[e4 hH dM[e4-ax*aW[e4;};H ak[2]={ii(0,0),ii(0,1)};bo(C,1,Q){
H b1[2];b(D,2){H in=ak[0]+ag(f5[C-1][0],lW[e4,c),io=ak[1]+ag(f5[C-1][1],lW[e4,c);oy[e4=io>in;b1[D]=g(in,io)+ii(C,D);}ak[0]=b1[0];ak[1]=b1[1];}B D=ak[1]>ak[0],dp=0;gF(C,Q-1,0){b7[C]=(int8_t)D;dp|=1<<D;A(C)D=oy[e4 n dp!=3){bx=0;dv=j;dz}
b(C,Q)hq(a7+fy[C]+1,(b7[C]?hr:h3)+fy[C]+1,fE*(fy[dD-fy b6);S h,l fv;d4(a7,h,l,bx,a6);dv=a6&&bx<=a5;A(dv){je(a7,h,l,bx);bZ N=dr(h,l,bx);A(N>bz){bz=N;bu;}}W a6;};S bx=0;X dv=j;A(mk(a8,bx,dv)&&!dv&&bx>a5){H y=a8,x=a8*2.5 bk K=0;K<10&&!dv;++K){mk(x,bx,dv)s dv){
y=x;x*=3.0;aT dv)b(K,6){H gz=i8;mk(gz,bx,dv);(dv?x:y)=gz;}}W dF;aa rx(B jk bb){gr oM=kx,fe,da,p9;B p8=jk<2?13:22;X iY=jk&1;cq aV oM[G];p9[E]=iY?J+1-G:G;y[E]=aN;x[E]=aJ;aN=g(aN,G-p8);aJ=i(aJ,G+p8);}S au;H gK=eY;
H ax=iY&&dg>bh(0.99)?i(lG(),5*a8):a8 fv=lS(gK,2e-6,ax,jk<2?480:300,j,fe bD,au,k,nullptr,c7 0,iY,nullptr,p9 bD,h9*(jk<2?0.12:0.23));bC{aN=y[E];aJ=x[E]n a6)hu(fe bD,oM bD,gK);aa rs(fi,H c,X c3,dk&aD w c3)hy(aP?eY:c);B dS=(!aB c5&&aB[0].et)?aB[0].cZ:0;bc<gr>gE e2)gE.a0(kx);
fn aH:aB w!aH.et&&aP)z fv=o;fn K:gE){B d=0;cq d+=(K[G]!=aH.ba);A(d<g(4,J/10)){a6=j;aU;aT a6){gE.a0(aH.T);A(gE bH>=4)aU;aT gE c5)gE.a0(aB[0].T);bc<pair<bZ,gr>>bf;r jv=bO v bR w ao>a5)W;H F=cw(dE);fn l:bf)hu(P.T,l.ed bD,F);bZ at=dr(hD;B gz=g(6,J/15),er=-1,d1=J+1,el=-1;
b(C,m(bf)){B d=0;cq d+=(bf[fC[G]!=d9);A(d<d1){d1=d;er=C n el<0||bf[C].dV<bf[el].dV)el=C;}r dp=bO){gr Y;cM(Y bD,P.T);W make_pair(at,Y);};A(d1<gz w er>=0&&at>bf[er].dV+1e-12L)bf[er]=dp();bT m(bf)<6)bf.a0(dp())ft el>=0&&at>bf[el].dV+1e-12L)bf[el]=dp();};H k=dB*0.54,0.24);
ca<m(gE)aI;++C){H K=eg(k,C?0.045:0.12);ku gE[C]bD);e1){hz(P,j,ab()+(K-ab())*0.55,j);ic(P,j,K,aD,j);jv(P);aT aP&&c3)hy(eY);X lm=((dS>=20&&dS<60)||(dS>=120&&dS<180))&&ac&&!ai&&dx<=0.70;X m4=(eJ>=bh(0.997))||(gp>J/2)e2&&((!lm&&!dt&&!m4)||dx>0.65)dY<cz*0.72){
X aA=(dx>0.65);H E=aA?i(1.57,(cz-ab())*0.75):i(2.38,(cz-ab())*0.81);A(E>0.04){ku cv);m2(P,ab()+E,aD,aA?0.65:0.55,aA?0.15:1.5);A(ao>a5&&ao<=bh(1.04)){jt(P.T);P.ml();}e1 dY<cz-0.05){hz(P,j,dB-0.04,0.08),j);
jv(P)n c3)hy(eY aw H oX=(lm||m4)?0.06:(dt?0.16:0.22),cY=(lm||m4)?0.12:(dt?0.28:0.45);k=cz-0.01;iI aZ;hO aP?cv:aB[0].T bD);S fZ=fL;bZ kR=cL;B a3=0,dw=0;H mL[]={0.25,0.25,0.25};B ij[]={0,0,0};bQ(ab()<k){++dw;A(c3&&aP&&J>=40 dY+0.14<k w!ac&&eL>25&&dw%4==2&&dw<16)rx(dw/4,eg(k,0.26));
A(fQ>=50&&dw%5==1&&dw<18&&(ac||dw>1)){hO cv);qZ{aZ,eY,eg(k,0.065)}.qs(aw H g3=hQ;A(g3<0.012)aU;H K=i(0.24,g3),ie=ab()+K;A(a3>=2&&dw%3==2&&bf bH>=2){aL h;b(C,m(bf))A(!aP||bf[C].dV>=cL*0.985L)h.a0(C);A(h bH>=2)hO bf[h[bS(m(h))]].ed bD)ft aP)hO cv);bT aP)hO cv);
B G=(dw-1)%3,bM=ij[G]+(a3>=3?i(10,a3):0);A(bM>0&&dw>1)rp(aZ,aD,i(bM,g(4,i(20,J/8))));H gm=(a3>=3&&dw%3==0)?g(cY,0.42):cY;bZ ff=cL;A(gm>0.04)m2(aZ,ab()+K*gm,aD,mL[G],0.25);X oZ=aP&&cL>ff+1e-12L;ff=cL;A(aZ.db>a5&&aZ.db<=bh(1.04)){jt(aZ.T);aZ.ml()n aZ.db<=a5 dY<ie){
hz(aZ,j,ab()+(ie-ab())*0.50,a3>=2||dw==1);ic(aZ,j,ie,aD,o);jv(aZ);bT aP dY<ie){hO cv);ic(aZ,j,ie,aD,o);jv(aZ);}X hC=aP&&cL>ff+1e-12L;A(oZ||(gm>=0.12&&hC&&bM>0))cY=i(0.65,cY*1.25+0.06)ft gm>0.04)cY=g(oX,cY*0.78);A(hC&&!oZ&&!bM)cY=g(oX,cY*0.88)e2&&cL>kR+1e-12L){
kR=cL;a3=0;A(c3&&llabs(fL-fZ)>g(2000LL,(ei+fZ)/50)){fZ=fL;hy(eY);cP{++a3 e2 aI){hO cv);hz(aZ,j,eg(k,0.05),a3%2==0);ic(aZ,j,eg(k,0.06),aD,o);A(cL>kR+1e-12L){kR=cL;a3=0;aT a3>=8)a3=0;}}b4 a7 aQ;A(ac&&aP){cM(a7,cv);lr(a7);em(a7)n aP){hG A(!d4(cv,fo){aP=j;fn aH:aB)A(em(aH.T bD))bj}
}}B main(){using namespace qx;nj=lb::now();al qY jK;J=(B)eU;A(J<=0)W 0;i4=eU;a5=eU;hT=(J+63)>>6;a8=1.0/a5;am{nl[C]=jK.mO();as[C]=eU;b8[C]=eU;i5[C]=eU;ei+=nl[C];la+=b8[C]*i4+i5[C]*as[C];mI+=as[C];jd+=b8[C];}le=ei+100000LL*(J-1);am b(V,J)bY[eX=jK.mO();am b(V,J)bm[eX=(ev)jK.mO();
iN=(B)eU;mc.h5(iN);b(C,iN)aV(B)eU-1,O=(B)eU-1;mc[C]={E,O};cJ[jG;by[O]fB}am{ma[C]=a9[C]=(B)eU;mb[C]=a4[C]=(B)eU n J==1){B N[3]={1,0,1};hw(N);W 0 n J==2){B eM[4]={2,0,1,2},bq[4]={2,1,0,2};em(eM);em(bq);hw(aP?cv:eM);W 0;}dk aD(0x2291A20261217ULL^(aM)(J*1000003+iN)^(aM)a5);
am{kc[C]=aD.ha();lw[C]=aD.ha();}iota(bV,bV+J,0);f4(bV,bV+J,iL);S lx=0;{S hf=i4,oJ=i4;ig=0;am aV bV[C],O=bV[J-1-C];gY=C;ig+=an*hf+i5[E]*aY;hf+=aY;lx+=gZ*oJ+i5[O]*fr;oJ+=fr;}}ai=((lx-ig)*a8>0.002)||(lx>a5);p1(j,i(cz*0.08,0.25));lF();S oi=0;am oi+=a4[C]-a9[C]+1;
fQ=(B)(oi/J);l0=(fQ<=g(12,J/5));eL=0;cq{B D=0;am A(a9[C]<=G&&a4[C]>=G)++D;eL=g(eL,D);}fc=o;ca<J&&fc;++C)A(ma[C]>1||mb[C]<J)fc=j;ac=!cW&&fc;H nC=1.0/g(c6(H)(ei+50000LL*(J-1)));{H eO=0,f3=0,oT=0,ez=1e30,b0 cb;B dU=0,k4=J>200?2:1;ca<J;C+=k4)aG(B V=C+1;V<J;V+=k4){
H F=ag(C,V,nC),M=ag(V,C,nC);eO+=F+M;f3+=F*F+M*M;oT+=gf(F-M);ez=i({ez,F,M});b0=g({b0,F,M});dU+=2 n dU){H Q=eO/dU,k0=jM(g(c7 f3/dU-Q*Q));kb=k0>1e-12?k0:(b0-ez);dx=k0>1e-12?d2(1.0-(oT/(dU/2))/(1.5*k0),c7 1.0)b5;}}X fV=(kb>1e-12)s fV){ca<J&&!fV;++C)b(V,J)A(C!=V&&(bY[eX||bm[eX)){
fV=o;aU;aT J<=18||eL<=14){qy(qJ,i(cz*0.50,1.5))e2&&hx){hw(cv);W 0;aT cW)o6(dB*0.20,0.35));cx am gq[C]=hW[C];bc<ge>aB;B a7 aQ;H k=dB*0.22,0.30);hq(gg,cW?f8 bD:bV,fE*J);S aW=1LL<<62;b(C,6)A((C<4||cW)&&(C<2||ab()<k)&&is(a7,!(C&1),nW,&C,C<2?0:64,k)){gS,C+1)s aB c5&&aB.back().D<aW){
aW=aB.back().D;hq(gg,a7+1,fE*J);aT!ac&&ai)ny();A(fV)qn();S g8=0;am{kP Q=0;b(V,J)A(!dn[eX)Q=g(Q,bY[eX);g8+=Q;}H c=cw(g8);A(fV){hy(c);H q3[]={c7 0.25,c6 4.0,16.0};ca<(ai?5:2)dY<cz*0.22;++C){n9 D{c,q3[C]};A(is(a7,o,qB,&D,32,cz*0.25))gS,10+C);aT!fV&&aP&&dg<=eJ){
hw(cv);W 0;}k=dB*0.30,0.50);A(fV aI)rq(aB,c,k);rr(aB,c,fV,aD)e2&&hx){hw(cv);W 0;}rs(aB,c,fV,aD);hw(aP?cv:aB[0].T bD);W 0;}
