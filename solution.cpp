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
#define bk __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bk __attribute__((noinline))
#else
#define bk
#endif
#define A if
#define B int
#define H double
#define V return
#define i false
#define X bool
#define p true
#define h min
#define aB for
#define f max
#define v const
#define dK else
#define t auto
#define bT void
#define a0 push_back
#define ag static
#define aV break
#define z continue
#define dk inline
#define q6 data
#define q7 size
#define nS clear
#define iX long
#define bj vector
#define bU while
#define bV swap
#define bn emplace_back
#define eo second
#define he sizeof
#define nU begin
#define q8 empty
#define et reserve
#define q9 move
#define cs clamp
#define ds memset
#define hh sqrt
#define dA struct
#define dO first
#define g9 fabs
#define fE int16_t
#define f0 sort
#define gZ __builtin_popcountll
#define gS reverse
#define hH resize
#define iA memcpy
#define iu nth_element
#define jT uint8_t
#define kT __builtin_ctz
#define kU __builtin_ctzll
#define ki constexpr
#define b(i,n) for(int i=0;i<(n);++i)
#define aP(i,a,b) for(int i=(a);i<=(b);++i)
#define a8(i,v) for(int i:v)
#define eN(i,n) for(int i=1;i<=(n);++i)
#define bv(i,a,b) for(int i=(a);i<(b);++i)
#define dX(v) v.begin(),v.end()
#define fI(i,a,b) for(int i=(a);i>=(b);--i)
#define aL &&ad()<k
#define ai bI,cK,bJ
#define cx &&ad()
#define ed Y,a2,bD
#define cI B F,B M
#define aa }bk bT
#define aw j,l,E
#define bO b(C,J)
#define aZ at[D]
#define r )V i;
#define ce aB(B C=0;C
#define e8 V i;
#define ap b(D,J)
#define dg c=d2(P.em);
#define al b7[D]
#define aq P.dj
#define aI [o+1]
#define aA a6[D]
#define aJ [o+2]
#define aF aD[D]
#define bM .q7()
#define bA .q6()
#define fM ;Y;Y&=Y-1)
#define df aG.nR(1,J
#define be S[G]
#define bB D][O]
#define cd std::q9
#define eb aB(B e=0;e<
#define bC }bk X
#define fv b(a,hd)aB(aQ
#define ah .nS();
#define l2 v B*S=P.S,*bK=P.bK;X dJ=i
#define aY S[F]
#define dD dK A(
#define aH V p;
#define cv eN(G,J)
#define e6 bD[D][G]
#define e7 A(aq<=a7
#define bN .a[a]
#define cw S[F-1]
#define ec aP(G,F,M)
#define hO P.em,P.dL,aq)
#define aW {B D=
#define fN D][G]
#define gb T j,T l,T E
#define cS }dk bT
#define bW aG.nT
#define n ;}A(
#define bo [&](B
#define jZ aZ*b7[O]-at[O]*al
#define l1 E,ed);T ai;jm(P,ed,ai)
#define hN T bI,T cK,T bJ
#define dC S[M+1]
#define fu bj<go>&aE
#define ea {B N=bK
#define aT }}A(
#define b5 S[M]
#define ef F,M,ai)
#define bQ [&](
#define eg jl.qB()
#define b6 ag B
#define bG aG.nR(
#define aM 0.0;
#define nF D]bN;Q;Q&=Q-1){B O=gp(a,Q)
#define nG aP(O,0,J)A(a5(D,O)){H a=ib
#define l9 aB(B F=1;F<J aL;++F)
#define cf :0.0
#define dh 0.0)
#define cg =-1e30
#define ch bK[a]
#define ci er(cU
#define bX [G+1]
#define bY iY&P
#define nH {A(E<1||E>J||(E>=F&&E<=M)
#define bg [G-1]
#define iM a8(O,du[D])
#define dG E<=a7
#define gc lL(aE,a9
#define am [C]]
#define eE .dp(D);
#define gd ,j,l);ep
#define hR B ed;qH(F,
#define iL *(J+2))
#define ja b(O,J)A(D!=O
#define bf iX H
#define fP =nullptr
#define hP T aw;X a5;
#define fw cF.nU()
#define nB T&j,T&l,T&G){v B*S=K.S
#define dF M-F+1
#define l5 aP(G,aD[D],a6[D])
#define ee d2(fX)
#define l6 a9[0]=a9[J+1]=J
#define nC a8(O,(cV?bS[D]:bE[D]))
#define fQ .nU()
#define c9 .q8()
#define bP ;}dk
#define bz dJ=p
#define hQ {A(ad()
#define fR .a0(D);
#define eC qA(P);
#define eD F][M]
#define nD ,H k,dr&aG,X cq){X dJ=i;
#define nE ((!bW(2)&&eq[D])||!cM
#define l7 T&g8,T&jo,T&c3
#define l8 ;A(nV(P,ai,c)&&
#define s ;A(!
#define fx |=1ULL<<
#define cJ ,hd)
#define e9 C][W]
#define fO C].eo
#define l3 a8(a,bS[S[G]])
#define eA H c,H
#define l4 qJ(P,F,M,fZ,c
#define ab 0.0,
#define cy Z[1]
#define eB C][E]
#define dE P.be
#define nJ S[E+1],S[E],S[E+1]
#define g1 .end())
#define eh ;using
#define nK ds(fZ+F,0,he(char)*
#define cT }}dK
#define g2 aB(v t&
#define nL =-a;fY=f(fY,g9(a))
#define nM ;bU(E>='0'&&E<='9'){
#define bp ;aB(B
#define eI iZ[G]
#define ck K.c2
#define iP hh(x*w)
#define iQ P.qE(ed)
#define eJ dn[O]
#define gg ,cG,az)
#define jf S+F,S+M+1
#define ax [C])
#define cz aL;++
#define bq aV;}
#define cA ;}dK
#define d0 F,M)
#define eK ;A(aR
#define g3 aw,a5)
#define lG K.j,K.l,K.E
#define c0 [W]]
#define cl ;A(E
#define hS bW(100)
#define lC dn[D].dm(O)
#define lD aB(B W=0;W<h
#define dH C+1]
#define eG Z[0]
#define eH K.cm
#define dI P.em
#define cj {B F
#define iN E=hf()
#define jb aP(G,m,d)
#define iO .dm(a)&&
#define lE >1?1.0/hh((H
#define pm (cL>x&&cL<w)?cL:((x>0.0&&w<1e8)
#define jc ].eO(d3 cJ
#define lF P.lM(ed,ai)
#define nI T j=0,l=0,E=0;X
#define gf b(C,G)
#define jd aP(D,0,J)
#define y ){A(
#define bh 1.0,
#define fS he(B)
#define di x,w
#define g0 at[O]
#define je D].a0(O)
#define pn (eH[E]-eH[M]);ep(cw,dC,cw,aY gd
#define po ;H ak;T db;B c5;A(qN(N,ak,db,c5)
#define pj eG>cy){bV(eG,cy);bV(ar[0],ar[1
#define ge eM*0.5
#define pk f(0LL,a1(D,m)-as[D])+f(0LL,a1
#define pl a8(O,(cV?bS[b0]:bE[b0]))--bI[O
#define bR v B*
#define lA a8(a,bS[D])
#define lB ,0,he(ay)iL
#define fy .qD();
#define fz .dm(D)
#define eF Z[2]
#define nO bN fM jq(gp(a,Y))
#define pz dB))V;H jp=1.0/dB;aP(G,0,J+1)
#define iT b(C,aN)
#define hb -2.0e-6*
#define bZ h(J,
#define br B N=
#define gi [o];ag
#define g5 en[D]
#define gj et(J)
#define gk hj[D]
#define gl b7[O]
#define gm eq[D]
#define q0 A(az&&b1>a4*1.15&&aq<bl(0.995)&&
#define q1 B hk=-1,jr=-1,js=-1;T c7=0,dR
#define q2 aB(B l=K.bc;l>=0;l=dU[l].aS)
#define bi ,H k
#define el aD[O]
#define gn hg(cn,
#define iU b(a,hd)
#define nP ;A(O>ak){ak=O;
#define lI af(D,O,c)
#define q3 &&!aC;++E)aC=fa(F+1,N-1,E)
#define iV 1;b0=p
#define iW cM[D])
#define jk qM,qL,qK
#define eL cI,B E
#define d1 lK bA
#define ps *expl(-(bf)E/(bf)a7)*expl(-2.0e-6L*(bf
#define pt e bA+e bM,ia);a8(D,e)h0[D]=cB++
#define c1 ;}dD
#define lH a9[Z++]=dE;
#define jg aW hi[C];
#define ei [F-1]
#define ej a6[O]
#define gh (es+j
#define iR qC[G]
#define jh hQ>nW)V;
#define pu ah ap cj=g?a:D,M=g?D:a s dT[eD
#define pv A(iR<Q)Q=iR n!f3(Q))V;H dB=aM
#define pw {dq[c6[fO]=P;qO[E++]=c6[fO;
#define ji ||ad()>=k
#define iS (v iY&K
#define fT N+1)
#define hZ k-ad()
#define fU D]bM
#define bH );}}
#define ek ;++e)
#define g4 =0;bO
#define ha g7[e].
#define jj aU&&qI()
#define px aP(G,M+1,E)A(G-iF<aD[be]r
#define py ea[dt[Y]am;X aC=i;A(N>F+1)
#define pp (gz>0&&fJ>0)?jD[bW(fJ)]:df
#define pq ;A(Z>=N&&Z<F)aC=fa(N,Z,F)
#define nN a8(O,bS[D])A(
#define hT b7[F]
#define hU dl[G]
#define hV cH[C].
#define hW (B D,B
#define hX qG(aE,
#define hY ac.fW(
#define pr ]=K>1e-300?1.0/(K+1e-15):aM}
#define lJ iY P;P.fW(
#define q4 ,S,aw,k))aV;A(dG){f4(S);
#define hc qF[E]
#define nQ ;}fI(C,J-1,0)
#define fV ;}aT
#define q5 (){char iN;bU(E&&E<=' ')iN;
#define g6 ;X a5
namespace rb{using namespace std eh T=iX iX eh aQ=unsigned iX iX eh ku=uint32_t eh k9=int32_t eh ly=chrono::steady_clock eh aO=bj<B>eh cX=bj<H>eh f7=bj<pair<B,B>>eh gY=bj<pair<H,B>>eh cr=bj<bj<B>>;ki B o=500,qe=8,lz=64 eh h1=array<B,o+2>;template<class f5>dk B q(v f5&O){
V(B)O bM;cS fK(gY&O,B G,X K=i){B aS=q(O);A(G<aS)iu(O fQ,O fQ+G,O g1;A(K)f0(O fQ,O fQ+h(G,aS));}ly::time_point oA;ki H cU=(H)TIME_LIMIT_SEC;dk H ad(){V chrono::duration<H>(ly::now()-oA).count()bP H er(H E,H g){V h(E,ad()+g);}dA qb{ag ki size_t oD=1<<20;char M[oD];
size_t C=0,aS=0;dk char hf(y C>=aS){aS=fread(M,1,oD,stdin);C=0 s aS)V 0;}V M[C++]bP T qB q5 T O=0 nM O=O*10+(E-'0');iN;}V O bP k9 ms q5 k9 O=0,a1=0;B g=0 nM O=O*10+(E-'0');iN n E=='.'){iN nM A(g<3){a1=a1*10+(E-'0');++g;}iN;}}bU(g<3){a1*=10;++g;}V O*1000+a1;
}};dA dr{aQ K[4];explicit dr(aQ ra=0x9e3779b97f4a7c15ULL){t hJ=[](aQ&Y){aQ bD=(Y+=0x9e3779b97f4a7c15ULL);bD=(bD^(bD>>30))*0xbf58476d1ce4e5b9ULL;bD=(bD^(bD>>27))*0x94d049bb133111ebULL;V bD^(bD>>31);};b(C,4)K[C]=hJ(ra);}ag dk aQ oL(aQ Y,B G){V(Y<<G)|(Y>>(64-G))bP aQ iH(){
v aQ d=oL(K[1]*5,7)*9,e=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=e;K[3]=oL(K[3],45);V d bP B nT(B aS){V(B)(((ku)iH()*(aQ)aS)>>32)bP B nR(B x,B w){V x+nT(w-x+1)bP H kQ(){V(iH()>>11)*(1.0/9007199254740992.0)bP H rV(){H D=kQ();V log(D<1e-18?1e-18:D)bP B ob(B da){
aQ Y=iH();ku d=(ku)(((Y>>32)*100)>>32);V(B)(((Y&0xFFFFFFFFULL)*(ku)h(d<30?1:(d<65?4:(d<90?12:da)),da))>>32 bH;dA ay{aQ a[qe];dk bT qD(){ds(a,0,he(a));cS dp(B C){a[C>>6]fx(C&63);cS gv(B C){a[C>>6]&=~(1ULL<<(C&63))bP X dm(B C)v{V(a[C>>6]>>(C&63))&1ULL;cS hE(v ay&bc,B ex){
b(C,ex)a[C]|=bc.a[C]bP X eO(v ay&bc,B ex)v{b(C,ex)A(a[C]&bc.a ax aH e8}dk X pU(v ay&bc,B ex)v{aQ F=0;b(C,ex)F|=a[C]&~bc.a[C];V F==0 bP B sg(B ex)v{B E=0;b(C,ex)E+=gZ(a ax;V E;}};B J,jE,hd;T hu,a7,lx,n3,ij,ig=0,eY=0,es=0,m1=0;H a4=ab ev=aM dk H lp(){V(1.0+ev)*a4;
}k9 oC aI,bd aI aI;fE bs aI aI;T at aI,b7 aI,hv aI,lT[o];B mF[o],mG[o],aD[o],a6[o];f7 mH;ay dn[o],en[o];X dT[o][o],fF[o],kO aJ;aO bS[o],bE[o],de,jD;f7 pX;B bb[o],hj[o],h0[o],gI[o],hi[o];H kM[o];X ca=i;T id aI,ie aI;float dP[o][o];X kP=i,ne=i;aQ l0[o],nA[o];
H e4=ab jW=ab hM=aM X cP=i,mh=i,ae=i,ew=i,re=i,dN=i,aj=i,hn=i;B fe=0,eP=0,gz=0;B cM[o],eq[o];B dt[o][lz],dz[o][lz];X aR=i;h1 lK;T fX=-1,lf=0,dw=numeric_limits<T>::f();bf cN=-1.0L;H nh cg;B kf=0,ke=0,kd=0;bk bf e0(gb y m1==0)V 100.0L ps)l);A gh<=0)V 0.0L;
V 100.0L*((bf)gh)/(bf)m1)ps)l)bP H i3(gb){T oh=es+j;V(oh>0?log((H)oh):-30.0)-a4*E hb l;bC jH(T lV,T o4,T eW,T h7,T o3,T lm){bf eR=e0(lV,o4,eW),fr=e0(h7,o3,lm);A(eR>fr+1e-18L)aH A(eR+1e-18L<fr r A(lV!=h7)V lV>h7;A(eW!=lm)V eW<lm;V o4<o3;bC lh(gb){
V dG&&(!aR||jH(aw,fX,lf,dw))bP T bl(H a1){V(T)((bf)a7*(bf)a1)bP X qI(){V jW>1e-12||hM>1e-9 bP H d2(T j){V 1.0/f(bh(H)gh))bP H af hW O,H ga){V ga*bd[bB hb bs[bB bP X qf(gb,T c7,T dR,T aX,X aU){V aU?(E<aX):(dG&&(aX>a7||jH(aw,c7,dR,aX)));cS cO(B*g,bR K){g[0]=g[J+1]=J;
iA(g+1,K+1,fS*J);cS qH(eL,B&Y,B&a2,B&bD){Y=E>M?F:E;a2=E>M?M:F-1;bD=E>M?E:M bP B gp(B a,aQ Q){V(a<<6)|kU(Q);cS k5(bR S,l7){T Y=hu,E=0,j=0,l=0;cv cj=be;E+=hT*Y+hv[F]*at[F];Y+=at[F];A(G<J){j+=bd[F][S bX];l+=bs[F][S bX];}}g8=j;jo=l;c3=E;bC d7(bR S,l7,X&iw){b6 oS[o],cQ[o],P=0;
++P;iw=p;cv cj=be;A(F<0||F>=J||oS[F]==P){iw=i;e8}oS[F]=P;cQ[F]=G;A(G<mF[F]||G>mG[F])iw=i;}aB(t[D,O]:mH)A(cQ[D]>=cQ[O])iw=i;k5(S,g8,jo,c3);V iw&&c3<=a7;aa pW(bR S,gb y!lh(aw))V;T jk g6 s d7(S,jk,a5)||!lh(jk))V;aR=p;cO(d1,S);fX=qM;lf=qL;dw=qK;cN=e0(jk);nh=i3(jk);
cS kt(bR S,gb y E>a7)V s aR||cN<=0.0L||i3(aw)>=nh-1e-6)pW(S,aw);bC f4(bR S){hP A(!d7(S,g3 r X p2=lh(aw);A(p2)pW(S,aw);V p2 bP X ia(cI){T m=at[F]*b7[M],d=at[M]*hT;A(m!=d)V m<d;V hT!=b7[M]?hT>b7[M]:F<M;aa lk(v cr&du,X&a5){a5=p;aO mg(J,0);ap iM++mg[O];de ah aO Z;
Z.gj;ap A(!mg[D])Z fR b(aC,q(Z))aW Z[aC];de fR iM A(!--mg[O])Z.a0(O)n q(de)!=J){a5=i;V;}ap{dn[D]fy g5 fy}a8(D,de)iM{eJ eE eJ.hE(dn[D]cJ nQ aW de[C];iM{g5 .dp(O);g5 .hE(en[O]cJ;}}aa rR(){ap{bS[D]ah bE[D]ah fF[D]=(aF==aA);}ds(kO,0,he(X)iL;cP=i;gz=0;ap{A(fF[D]){
++gz;A(aF>=1&&aF<=J)kO[aF]=p;}fv Q=en[nF s g5 .eO(eJ cJ){bS[je;bE[O]fR cP=p;}}}re=(gz>0);dN=(gz>=f(8,J/20));jD ah pX ah aB(B G=1;G<=J;y kO[G]){++G;z;}B K=G;bU(G<=J&&!kO[G]){jD.a0(G);++G;}pX.bn(K,G-1);}ap b(O,J)dT[bB=(D==O||lC||aF+1>ej||aA+1<el||(g5 .dm(O)&&g5 .eO(eJ cJ));
ds(gI,0,fS*J);a8(D,de)nN gI[O]<gI[D]+1)gI[O]=gI[D]+1;aa lo(){eY=ig;ap{T lP=0;fv Q=en[nF;A(hj[O]<gk)lP+=jZ;}lT[D]=lP;eY+=lP;}aa od(X lw bi){cr du(J);ap du[D]=bS[D]bp fG=0;fG<16&&(fG==0||ad()<k);++fG){X a5=p;lk(du,a5)s a5)aV;X b0=i;a8(D,de)iM A(el<aF+1){el=aF+iV nQ aW de[C];
iM A(aA>ej-1){aA=ej-iV;}}b6 dl aJ;b(g,2)b(O,J){B m=J+1,d=0;v ay&K=g?en[O]:eJ;bR N=g?a6:aD;fv Q=K bN;Q;Q&=Q-1){B G=N[gp(a,Q)];++hU;m=h(m,G);d=f(d,G)n d>=m y!g){B E=0;jb A(hU){E=f(E,G-1)+hU;hU=0 n el<E+1){el=E+iV;cT{B E=J+1;fI(G,d,m)A(hU){E=h(E,G+1)-hU;hU=0 n ej>E-1){
ej=E-iV;}}}}b6 bx aJ aJ;eN(F,J+1)ds(bx[F],0,fS iL;bO++bx[aD am[a6 am;fI(F,J,1)eN(M,J)bx[eD+=bx[F+1][M]+bx[F][M-1]-bx[F+1][M-1];eN(F,J)aP(M,F,J){B E=bx[eD cl==dF&&E<J&&(bx[1][M]-bx[1]ei>E||bx[F][J]-bx[M+1][J]>E))b(W,J)A(aD[W]<F||a6[W]>M y aD[W]>=F&&aD[W]<=M){
aD[W]=M+iV n a6[W]>=F&&a6[W]<=M){a6[W]=F-iV;}}}X dW=i;ap ja&&aA<=el&&!eJ fz){du[je;eJ eE eJ.hE(dn[D]cJ;dW=p n!dW){T p6=lx;ap bv(O,D+1,J)p6+=eJ fz?aZ*gl:(lC?g0*al:h(aZ*gl,g0*al));T dd=a7-p6;A(dd>=0){ap bv(O,D+1,J)A(!eJ fz&&!lC){T g=jZ;A(g>dd){du[O]fR dW=p c1-g>dd){
du[je;dW=p;aT!dW&&(lw||dd<=a7/200)&&dd<a7/5+1){aB(B D=0;D<J cz D){ay cW=dn[D];cW eE ja&&!eJ fz&&!lC){ay o5=en[O];o5 .dp(O);T l=0;X d5=i;ce<hd&&!d5;++C)aB(aQ Q=cW.a[C];Q&&!d5;Q&=Q-1)cj=gp(C,Q);b(W,hd)aB(aQ Y=o5 .a[W]&~en[F].a[W]&~dn[F].a[W]fM{B M=gp(W,Y);T g=at[F]*b7[M]-at[M]*hT;
A(g>0&&(l+=g)>dd){d5=p;bq aT d5){du[O]fR dW=p;}}}}aT dW){b0=p;lk(du,a5)s a5)aV;ap du[D]ah ap fv Q=en[nF s g5 .eO(eJ cJ)du[je;aT lw&&b0)kP=p s b0)bq X a5=p;lk(du,a5);A(lw&&!a5)kP=p;rR();aa qq(){b6 bc[o],d[o];bO{bc[C]=ae?bb[C]:hi[C];d[bc am=C;}id[0]=ie[0]g4 aW bc[C];
id[dH=id[C]+aZ;ie[dH=ie[C]+al;}t a1=bo D,B G)->T{V al*id[G]+aZ*(ij-ie[G]);};ag T as[o];ap as[D]=a1(D,cs(d[D],aF-1,aA-1));ap{dP[D][D]=0.0f;ja)cj=f(aF,el-1)-1,M=h(aA,ej-1)-1;T d5;A(ae){T Y=aZ+g0,a2=al+gl;B m=0,aC=J;bU(m<aC){B Q=(m+aC)>>1;A(Y*b7[bc[Q]]<=a2*at[bc[Q]])aC=Q;
dK m=Q+1;}d5=pk(O,m)-as[O])cA{B hy[5]={d[D],d[O],(d[D]+d[O])>>1,F,M};d5=1LL<<62;a8(m,hy){m=F<=M?cs(m,f(0,F),bZ M)):cs(m,0,J);d5=h(d5,pk(O,m)-as[O])bH dP[bB=(float)((d5+f(0LL,jZ)/2)*a4 bH}dA o6{dA dL{B f2,j7;T dZ;};bj<bj<dL>>j;aO fH,fG,Z;explicit o6(B aS):j(aS),fH(aS),fG(aS){
Z.et(aS);}bT m3 hW O,T E){j[D].a0({O,q(j[O]),E});j[O].a0({D,q(j[D])-1,0});bC qj(B K,B e){fill(dX(fH),-1);Z ah fH[K]=0;Z.a0(K);b(aC,q(Z))aW Z[aC];aB(t&l:j[D])A(l.dZ>0&&fH[l.f2]<0){fH[l.f2]=fH[D]+1;Z.a0(l.f2 bH V fH[e]>=0;}bk T nx hW e,T a1 y D==e||!a1)V a1 bp&C=fG[D];
C<q(j[D]);++C){t&l=j[D][C];A(l.dZ>0&&fH[l.f2]==fH[D]+1)A(T N=nx(l.f2,e,h(a1,l.dZ))){l.dZ-=N;j[l.f2][l.j7].dZ+=N;V N;}}V 0;}bk T qV(B K,B e){T a1=0;bU(qj(K,e)){fill(dX(fG),0);bU(T N=nx(K,e,1LL<<60))a1+=N;}V a1;}};bk bT m5(v aO&b3,aO&gN,B&cB bi){B G=q(b3)s G)V;
A(G==1||ad()>k){t e=b3;f0(e bA,pt;V;}T kF=0,of=0;gf{gN[b3 am=C;kF+=at[b3 am;of+=b7[b3 am;}aO gM,mS;{o6 g(G+2);B gX=G,f5=G+1;T bL=0;gf aW b3[C];T F=al*kF-aZ*of;A(F>0){g.m3(gX,C,F);bL+=F c1 F<0)g.m3(C,f5,-F);nN gN[O]>=0)g.m3(gN[O],C,10000000000000000LL);}T it=g.qV(gX,f5);
A(bL-it>0)gf(g.fH[C]>=0?gM:mS).a0(b3 ax;}a8(D,b3)gN[D]=-1;A(gM c9||mS c9){t e=b3;f0(e bA,pt;V;}m5(gM,gN,cB,k);m5(mS,gN,cB,k);aa ns(H k){B cB=0;aO gN(J,-1),fb(J);iota(dX(fb),0);m5(fb,gN,cB,k);bC qP(B rl,X cV,v ay&pY,bR qv){b6 ls[o],f8[o];B gq g4 A(!pY.dm(C)){
ls[C]=qv[C]s ls ax f8[gq++]=C;}aB(B G=rl;cV?(G<=J):(G>=1);G+=cV?1:-1){B db=-1,ak=cV?(J+1):0;b(C,gq)aW f8[C];A(cV?(aF<=G&&aA<ak):(aA>=G&&aF>ak)){ak=cV?aA:aF;db=C;aT db<0||(cV?(ak<G):(ak>G))r B D=f8[db];f8[db]=f8[--gq];nC A(!pY.dm(O)&&!--ls[O])f8[gq++]=O;}aH}
using r0=H(*)(B,B,B,bT*);bk X jI(B*S,X cV,r0 qX,bT*hz,B eQ=48 bi=1e9){ay b9;b9 fy b6 bI[o];ap bI[D]=(B)(cV?bE[fU:bS[fU);S[0]=S[J+1]=J;gY by;by.gj;X k2=ae||ew;b(K,J){B G=cV?(K+1):(J-K),cZ=-1,rU=cV?S bg:S bX;by ah ap A(!b9 fz&&!bI[D]&&(cV?aF<=G:aA>=G)){by.bn(-qX(D,rU,G,hz),D);
A(cZ<0||(cV?(aA<a6[cZ]||(aA==a6[cZ]&&ia(D,cZ))):(aF>aD[cZ]||(aF==aD[cZ]&&ia(cZ,D)))))cZ=D n cZ<0 r B b0=-1;A(eQ>0&&q(by)>1 y k2){b0=min_element(dX(by))->eo;b9 .dp(b0);pl]cA{f0(dX(by));B nr=0;aB(t[ii,D]:by){(bT)ii;A(D==cZ){b0=D;aV n(nr&3)==0 cx>k){eQ=0;aV n nr++>=eQ)aV;
b9 eE nC--bI[O];A(qP(G+(cV?1:-1),cV,b9,bI)){b0=D;bq nC++bI[O];b9 .gv(D)fV b0<0||(b0==cZ&&!k2)){b0=cZ;b9 .dp(b0);pl];}be=b0;}aH bC p0(B cB,B b8,v cX&dW,aO&kR bi=1e9,cX*c8 fP,cX*cu fP y cB<=0||b8<cB r H eu=1e30,b2 cg;aB(H Y:dW)A(Y<1e16){eu=h(eu,Y);
b2=f(b2,Y)n eu>b2 r H b4=f(1e-12,b2-eu);ki T m0=10000000000LL,r1=100000000000000LL,oB=1LL<<60;bj<T>F(cB*b8),D(cB+1,0),O(b8+1,0),ba(b8+1);b(C,q(dW))F[C]=(dW[C]>=1e16)?r1:(T)llround((dW[C]-eu)/b4*m0);aO N(b8+1,0),pc(b8+1,0);bj<char>b9(b8+1);eN(C,cB){A((C&31)==0 cx>k r N[0]=C;
B fl=0;fill(dX(ba),oB);fill(dX(b9),0);do{b9[fl]=1;B p1=N[fl],i9=0;T jN=oB,sc=D[p1];v T*jz=&F[(p1-1)*b8];eN(W,b8)A(!b9[W]){T E=jz[W-1]-sc-O[W]cl<ba[W]){ba[W]=E;pc[W]=fl n ba[W]<jN){jN=ba[W];i9=W;aT!i9 r aP(W,0,b8){A(b9[W]){D[N c0+=jN;O[W]-=jN cA ba[W]-=jN;
}fl=i9;}bU(N[fl]);do{B i9=pc[fl];N[fl]=N[i9];fl=i9;}bU(fl);}kR.assign(cB,-1);eN(W,b8)A(N[W]>=1&&N[W]<=cB)kR[N[W]-1]=W-1;b(C,cB)A(kR[C]<0||dW[C*b8+kR am>=1e16 r A(c8){c8->hH(cB);b(C,cB)(*c8)[C]=eu+(H)D[dH/m0*b4 n cu){cu->hH(b8);b(W,b8)(*cu)[W]=(H)O[W+1]/m0*b4;
}aH bC pN(B cD,H gL aI aI,v H*j8,H d9,H dc,B dl,H*pL,H*oV,X oW){H sd=dl>1?f(ab dc/dl-(d9/dl)*(d9/dl)):aM H kn=hh(sd)*0.10;A(kn<=1e-12 r ag H j9 aI,aK aI;H fG=1.0/kn;b(D,cD){H b2=j8[D];b(O,cD){H a=gL[bB;gL[bB=(a>-1e29&&(a-b2)*fG>-650.0)?exp((a-b2)*fG):aM}j9[D]=aK[D]=1.0;
}b(Z,20){b(O,cD){H K=aM b(D,cD)K+=gL[bB*j9[D];aK[O pr b(D,cD){H K=aM b(O,cD)K+=gL[bB*aK[O];j9[D pr}b(C,cD){A(j9[C]>1e-300)pL[C]=j8[C]-kn*log(j9 ax;dD!oW)pL[C]=aM A(aK[C]>1e-300)oV[C]=-kn*log(aK ax;dD!oW)oV[C]=aM}aH}ag float fc[o]gi float(*fh)[o]=dP;dk X f3(H Y){
V g9(Y)<1e300;aa oc(H nW){ag H bD[o]aJ,hB[o]aJ,h8[o]aJ,hI[o],qC aJ;fh=dP;H e=f(1e-8,0.30*jW);A(J<4||!cP||ew||dN||!aj||kP||e<=1e-8||!f3(e)||!(a4>dh||!f3(a4))V;ap jh B m=aF,d=aA;A(m<1||m>d||d>J)V;b(G,m)e6=aM aP(G,d+1,J+1)e6=aM t a1=bo G)->T{V al*id bg+aZ*(ij-ie bg);
};T Q=a1(m);aP(G,m+1,d)Q=h(Q,a1(G));jb e6=(H)(a1(G)-Q)*a4;}a8(D,de)jh B m=aF,d=aA;H lt=bE[fU lE)bE[fU):bh Q=1e300;jb{H Z=aM a8(F,bE[D])Z+=hB[F]bg;iR=e6+lt*Z;pv b(G,m)hB[fN=aM jb{dB+=exp((Q-iR)/e);hB[fN=dB;}
aP(G,d+1,J+1)hB[fN=dB s(dB>dh||!f3(pz hB[fN=-e*log(f(1e-12,hB[fN*jp))nQ jh B D=de[C],m=aF,d=aA;H lu=bS[fU lE)bS[fU):bh Q=1e300;jb{H Z=aM a8(M,bS[D])Z+=h8[M]bX;iR=e6+lu*Z;pv aB(B G=J+1;G>d;--G)h8[fN=aM fI(G,d,m){dB+=exp((Q-iR)/e);h8[fN=dB;}
fI(G,m-1,0)h8[fN=dB s(dB>dh||!f3(pz h8[fN=-e*log(f(1e-12,h8[fN*jp));}ap jh H lt=bE[fU lE)bE[fU):bh lu=bS[fU lE)bS[fU):1.0;H Q=1e300,K=aM l5{H oi=ab oj=aM a8(F,bE[D])oi+=hB[F]bg;a8(M,bS[D])oj+=h8[M]bX;e6+=lt*oi+lu*oj;A(e6<Q)Q=e6 n!f3(Q))V;l5{e6=exp((Q-e6)/e);
K+=e6*e6 n!(K>dh||!f3(K))V;hI[D]=1.0/hh(K)s f3(hI[D]))V;}ap jh fc[D][D]=dP[D][D];ja y dT[bB){fc[bB=dP[bB;z;}B F=f(aF,el-1),M=h(aA,ej-1);v H*jX=bD[D],*jY=bD[O]+1;H oM=ab d9=ab dc=ab oN=aM B G=F;aB(;G+3<=M;G+=4){oM+=jX[G]*jY[G];d9+=jX bX*jY bX;dc+=jX[G+2]*jY[G+2];
oN+=jX[G+3]*jY[G+3];}H K=(oM+d9)+(dc+oN);aB(;G<=M;++G)K+=jX[G]*jY[G];H ez=K*hI[D]*hI[O]s f3(ez))V;H E=-e*log(cs(ez,1e-12,1.0));float ba=0.5f*(dP[bB+(float)(E+(f(0LL,jZ)/2)*a4))s f3(ba))V;fc[bB=ba;aT ad()<=nW)fh=fc;aa ho(H c){v float(*eQ)[o]=fh;H eX=f(eY,aR?dw:eY)*a4;
H dM=(eX>0.10)?h(3.5,1.00*hh(1.0+f(ev,eX>0.85?6.0 cf))):0.02;ag H gL aI aI,j8 aI,oQ aI,oR aI;X pZ=i;A(J>=4){H d9=ab dc=aM B dl=0;ap{H b2 cg;ja&&!dT[bB){H a=lI-dM*eQ[bB;gL[bB=a;A(a>b2)b2=a;d9+=a;dc+=a*a;++dl cA gL[bB cg;j8[D]=b2;}pZ=pN(J,gL,j8,d9,dc,dl,oQ,oR,i);
}B rj=h(J-1,40),p4=h(J-1,24);gY c6;c6 .gj;cX cF;cF.gj;b6 dq[o],P=0;H a3=0;B gE=0;b(g,2)ap{++P;B E=0;c6 ah cF ah b(O,J)cj=g?O:D,M=g?D:O;A(F==M||dT[eD)z;H a=af(F,M,c)-dM*eQ[eD;c6 .bn(-(pZ?(a-(g?oQ[F]:oR[M])):a),O)s g)cF.a0(af(F,M,c)-dM*dP[eD)n!g&&!cF c9){B Q=q(cF)/2;
iu(fw,fw+Q,cF g1;a3+=*max_element(fw+Q,cF g1-cF[Q];++gE;}B*qO=g?dz[D]:dt[D];B hL=h(rj,q(c6));A(hL>0){fK(c6,hL,p);b(C,hL)pw aT p4>0&&q(c6)>hL&&dM>0.01){aB(t&p5:c6){B O=p5 .eo;p5 .dO=-af(g?O:D,g?D:O,c);}B ir=h(q(c6),hL+p4);fK(c6,ir,p);ce<ir&&E<lz;++C)A(dq[c6[fO]!=P)pw}
}(g?gm:iW=E n gE>0)hM=a3/gE;}dA iY{B S aJ,bK aI;T c2 aJ,cm aJ,iy aJ,ix aJ,iD aJ,iC aJ;T em=0,dL=0,dj=0;X jx=i;bk bT fW(bR F){cO(S,F);mQ();aa mQ(){c2[0]=cm[0]=iy[0]=ix[0]=iD[0]=iD[1]=iC[0]=iC[1]=0;k5(S,em,dL,dj);op(1);aa op(B x){aP(G,f(1,x),J)cj=be;bK[F]=G;
T mD=at[F],oY=hT;iy[G]=iy bg+mD*cm bg;ix[G]=ix bg+mD*oY;c2[G]=c2 bg+mD;cm[G]=cm bg+oY;A(G>1){br S bg;iD[G]=iD bg+bd[F][N]-bd[N][F];iC[G]=iC bg+bs[F][N]-bs[N][F];}}jx=i;cS k4(y jx)op(1);aa rQ(B x,B w){aB(B G=f(1,x),l=bZ w);G<=l;++G)cj=be;bK[F]=G;c2[G]=c2 bg+at[F];
cm[G]=cm bg+hT;}jx=p;cS jy(cI,T&bI,T&cK,T&bJ)v{A(!jx){bI=iD[M]-iD[F];cK=iC[M]-iC[F];bJ=2*(iy[M]-iy ei)+(ix[M]-ix ei)-(cm ei+cm[M])*(c2[M]-c2 ei);V;}bI=cK=0;T c3=0,b8=0,ov=0,hI=0;ec aW be,O=S[F+M-G];c3+=ov*al;ov+=aZ;b8+=hI*gl;hI+=g0;A(G<M){B a=S bX;bI+=bd[a][D]-bd[D][a];
cK+=bs[a][D]-bs[D][a];}}bJ=b8-c3 bP X ln(cI)v aW aY,O=b5;A(M<aF||M>aA||F<el||F>ej r lA A(ch<=M r a8(a,bE[O])A(ch>=F r aH bC qE(eL)v{A(ae)aH B iF=dF,pA=E-M;ec A(G+pA>a6[be]r px A(iF<=pA){ec l3{B j4=ch;A(j4>M&&j4<=E r cT{aP(G,M+1,E)a8(a,bE[S[G]]){B j4=ch;A(j4>=F&&j4<=M r}
}aH bC kc(cI)v{A(ae)aH ec{B d8=F+M-G;A(d8<aD[be]||d8>a6[be]r}ec l3 A(ch<=M r aH bC qp(eL)v{B iF=dF,pI=E>M?E-iF+1:E;b(e,iF)aW S[M-e];A(pI+e<aF||pI+e>aA r}A(E>M){px ec l3 A(ch<=E r}dK{bv(G,E,F)A(G+iF>a6[be]r ec{l3 A(ch<=M r a8(a,bE[S[G]])A(ch>=E&&ch<F r}}aH cS gG(hN,B x,B w){
em+=bI;dL+=cK;dj+=bJ;rQ(di);aa la(cI,hN){bV(aY,b5);gG(ai,d0;aa lM(eL,hN){rotate(jf,S+E+1);gG(ai,F,E);aa oH(cI,hN){gS(jf);gG(ai,d0;aa qi(eL,hN){gS(jf)cl>M)rotate(jf,S+E+1);dK rotate(S+E,jf);gG(ai,h(F,E),f(M,E)bH;dk bT ep(eL,B g,T&j,T&l){j+=bd[eD-bd[E][g];l+=bs[eD-bs[E][g];
cS lO iS,cI,T&j,T&l,T&E){bR S=K.S;B D=aY,O=b5;E=(g0-aZ)*(eH[M-1]-eH[F])+(al-gl)*(ck[M-1]-ck[F])+g0*al-aZ*gl;j=l=0;ep(cw,O,cw,D gd(D,dC,O,dC,j,l);A(F+1==M)ep(O,D,D,O,j,l);dK{ep(O,S[F+1],D,S[F+1]gd(S[M-1],D,S[M-1],O,j,l);}cS jm iS,eL,nB;j=l=0;
G=(ck[E]-ck[M])*(eH[M]-eH ei)-(ck[M]-ck ei)*pn(S[E],aY,b5,dC gd(b5,nJ,j,l);cS nZ iS,cI,nB;K.jy(F,M,j,l,G);ep(cw,b5,cw,aY gd(aY,dC,b5,dC,j,l);cS qU iS,eL,nB;K.jy(F,M,j,l,G);T Y=ck[M]-ck ei,a2=eH[M]-eH ei cl>M){G+=(ck[E]-ck[M])*a2-Y*pn(S[E],b5,b5,dC gd(aY,nJ,j,l)cA{
G+=Y*(eH ei-eH[E-1])-(ck ei-ck[E-1])*a2;ep(S[E-1],b5,S[E-1],S[E]gd(aY,S[E],cw,aY gd(cw,dC,b5,dC,j,l);}cS qA iS y K.dj<=a7)kt(K.S,K.em,K.dL,K.dj)bP X nV iS,gb,H ga){V K.dj+dG&&(es+K.em<=0||ga*j hb l-a4*E>1e-13)&&jH(K.em+j,K.dL+l,K.dj+E,K.em,K.dL,K.dj);}ag H mX aI aI;
ag float o0 aI aI;bk bT qk(eA ff,H fY=ab B kV=0 bi=1e9,X gC=i){(bT)k;(bT)gC;ag H hG aI,eW aI,gR aI,dy aI,mT aI,lq aI,li aI aI,nj aI;aP(C,0,J)hG[C]=eW[C]=gR[C]=dy[C]=-1e18;t ib=bo D,B O,H Q){V(D==J||O==J)?0.0:(c*bd[bB-ff*bs[bB-Q*fh[bB);};t a5=bo D,B O){
V D==J?(O<J&&el<=1):(O==J?(D<J&&aA>=J):!dT[bB);};jd nG(D,O,fY);hG[D]=f(hG[D],a);dy[O]=f(dy[O],a);}aP(C,0,J){A(hG[C]<-1e17)hG[C]=aM A(dy[C]<-1e17)dy[C]=aM}jd nG(D,O,fY);eW[O]=f(eW[O],a-hG[D]);gR[D]=f(gR[D],a-dy[O]);}aP(C,0,J){mT[C]=0.5*(hG[C]+(gR[C]<-1e17?0.0:gR ax);
lq[C]=0.5*((eW[C]<-1e17?0.0:eW ax+dy ax n J>=6&&kV>=0){H d9=ab dc=aM B dl=0;jd{H b2 cg;nG(D,O,fY);li[bB=a;A(a>b2)b2=a;A(D<J&&O<J){d9+=a;dc+=a*a;++dl;cT li[bB cg;nj[D]=b2;}pN(J+1,li,nj,d9,dc,dl,mT,lq,p);}jd aP(O,0,J){H a=ib(D,O,dh-mT[D]-lq[O];mX[bB=a;o0[O][D]=(float)a;
}}ag aO hr[o],jC gi ay fs[o],gT gi float ht[o],ih[o];T m4=0;bk X ql(eA ff){B by=0;cX cF;aO aK;cF.gj;aK.gj;b(a,J){fs[a]fy gT[a]fy hr[a]ah jC[a]ah ht[a]=ih[a]=0.0f;}b(a,J){X b4=i;b(g,2){cF pu)cF.a0(c*bd[eD-ff*bs[eD);}B aS=q(cF);A(aS<12)z;br aS/2,Z=(4*aS)/5;
iu(fw,fw+Z,cF g1;H mN=cF[Z],b2=*max_element(fw+Z,cF g1;iu(fw,fw+N,fw+Z);H og=cF[N],f1=b2-mN;A(f1<=1e-6||f1<=2.1*f(1e-9,mN-og))z;H r7=mN+0.15*f1;aK pu&&c*bd[eD-ff*bs[eD>=r7)aK.a0(D)n!aK c9&&q(aK)<=h(16,aS/5)){ay&Q=g?gT[a]:fs[a];a8(D,aK){Q eE(g?jC[D]:hr[D]).a0(a);
}(g?ih[a]:ht[a])=(float)(0.95*(b2-og));b4=p;}}by+=b4;}V by>=f(8,J/4);aa nk(){T j5=0,by=lx;bO jg by+=al*j5;j5+=aZ;}m4=by;b6 hw[o],dx gi H d4[o],cY[o];B cE g4 jg hw[cE]=dx[cE]=C;d4[cE]=aZ;cY[cE]=al;++cE;bU(cE>=2&&d4[cE-2]*cY[cE-1]>d4[cE-1]*cY[cE-2]){dx[cE-2]=dx[cE-1];
d4[cE-2]+=d4[cE-1];cY[cE-2]+=cY[cE-1];--cE;}}X ny=i;b(e,cE){H rP=cY[e]>0.0?d4[e]/cY[e]:aM aP(C,hw[e],dx[e])jg kM[D]=cY[e]>0.0?rP*al:(H)aZ;A(g9(kM[D]-aZ)>1e-6*f(bh(H)aZ))ny=p;}}ca=ny&&(by>eY+f(1LL,a7/30));aa lR(){ne=!ne;bO{B sb=J+1-a6[C],cB=J+1-aD[C];aD[C]=sb;
a6[C]=cB;bV(dn[C],en ax;bV(bE[C],bS ax;bV(at[C],b7 ax;}bO bv(W,C+1,J){bV(bd[e9,bd[W]ax;bV(bs[e9,bs[W]ax;bV(dT[e9,dT[W]ax;bV(dP[e9,dP[W]ax;A(fh==fc)bV(fc[e9,fc[W]ax;}gS(bb,bb+J);bO hj[bb am=C;lo();gS(hi,hi+J)s ae&&aj)nk();}dA qd{B cD=0,P=0,da=0;bj<aQ>jS;aO in,i6;
dk B oz(aQ G)v{V(B)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(cD-1));}bT oG(B K){cD=K;jS.assign(cD,0);in.assign(cD,0);i6 .assign(cD,0);P=1;}bT fW(B dZ){B K=1;bU(K<dZ)K<<=1;oG(K);da=0;}bT nS(){++P;da=0;}bT rd(){t a5=cd(jS);t ez=cd(in),kF=cd(i6);B rF=cD,rE=P;oG(cD<<1);
b(C,rF)A(kF[C]==rE){br oz(a5 ax;bU(i6[N]==1)N=(fT&(cD-1);i6[N]=1;jS[N]=a5[C];in[N]=ez[C];}}B rc(aQ mj,B rC y da*2+4>=cD)rd();br oz(mj);bU(i6[N]==P y jS[N]==mj)V in[N];N=(fT&(cD-1);}i6[N]=P;jS[N]=mj;in[N]=rC;++da;V-1;}};
bk X lU(eA ff,H b1,B gW,X hA,B*mE,l7 bi,X*kx fP,H fY=ab B kV=0,X gC=i,H*oJ fP,bR k8 fP,H rJ=dh{A(kx)*kx=i;dA qZ{X M;~qZ(y M)lR(bH nd{gC};A(gC)lR();cr iZ(J+2),lc,gB;B mp=0;cv{bO aW bb[C];A(aF<=G&&aA>=G)eI fR}mp=f(mp,q(eI));}X bF=(mp>64),b9=hA&&ql(c,ff);X gU=kV<0,h3=aj&&!gU;
B dO=-1;A(gU y!b9||!bF r ap A(!ht[D]y dO>=0||aF>1 r dO=D;}}qk(c,ff,fY,b9?0:kV,k,gC);H f1=ad();X cp=hA&&h3&&ca,fJ=bF||b9||cp;X kv=hA&&h3&&a7>=eY&&(!cp||eY>=bl(0.90));T ru=(a7-eY)+(cp?a7/30:0);ag ay eQ aJ,m2 aJ,n2[o],le aJ,ld aJ;ag X mr aJ;b6 b4[o],dq[o],mu=0;
ag T m6[o],m7[o],pP[o],mZ[o],k0 gi H ma gi aO f2 aI;ay jF{},ok{};A(fJ){ds(eQ lB;ds(m2 lB;ds(mr,0,he(X)iL;ds(le lB;ap{jF eE mr[aA]=p;B d=gk;m6[d]=aZ;m7[d]=al;pP[d]=lT[D];aP(G,a6[D],J)eQ[G]eE l5{m2[G]eE le[G].dp(d)fV bF){gB.hH(J+2);ap{n2[D]fy a8(a,bE[D])n2[D].dp(a);
A(bE[D]c9)ok eE}cv{gB[G]=eI;f0(gB[G]fQ,gB[G].end(),[](cI){V a6[F]<a6[M];});}gY c6;c6 .gj;jd{c6 ah f2[D]ah b(O,J)A(D==J?el<=1:(D!=O&&!dT[bB))c6 .bn(-mX[bB,O);B e=h(32,q(c6));fK(c6,e,p);b(C,e)f2[D].a0(c6[fO);aT cp){ds(ld lB;A(bF)lc.hH(J+2);bO jg b4[D]=C;mZ[C]=aZ;
k0[C]=al;ma[C]=kM[D];l5{ld[G].dp(C);A(bF)lc[G]fR}}}dA qa{aQ Q,aC;H as;B bc,E,N;fE F;};dA o9{H K;T O;fE m;B aS,N;};ay pi{};bj<qa>gF={{0ULL,0ULL,ab 0,1,-1,(fE)-1}},cH;bj<ay>i0,mC,fA,mz,aK,n0,kh,my,hy,mw;X ky=bF&&h3&&(!cp||kv);A(fJ)i0 .a0(pi);A(bF)fA.a0(ok);
A(b9)aK.a0(pi);A(ky)kh.a0(jF);A(cp)hy.a0(jF);bj<o9>bt={{ab 0,(fE)J,-1,-1}},dU;bj<bj<fE>>mI(J+2);cr mK(J+2);qd fn;fn.fW(f(512,gW*8));b6 mM[o],no[o],oF gi T iz aI,j2 aI,d4[o],cY[o],lr[o],nn[o],kI aI,j3 aI;ag H kJ aI,nw[o],np[o],h5[64];B rk=bF?4:(gW>=2500?6:8),pC=bF?12:64;
X dZ=bF;gY gD,fp,bm;gD.gj;H pB=f1;cv{A((G&7)==0){H e=ad();A(e>k r A((hA||k8)&&!(G&31)){H a1=28*(k-e)/((e-pB+1e-7)*(J-G+1));A(a1<0.96)gW=h(gW,f(16,B(gW*a1)));pB=e;}}B gr=q(eI),gA=(B)iZ bX bM s gr r aQ qW=(!bF&&gr==64)?~0ULL:(!bF?((1ULL<<gr)-1ULL):0ULL);
aQ jP=0,nb=0,nc=0,oE=0,lY[64];B bw[64]s bF y k8)b(W,gA)A(k8[iZ bX c0>G)oE fx W;a8(D,iZ[G])mM[D]=-1;b(W,gA)mM[iZ bX c0=W;b(C,gr)aW eI[C];bw[C]=mM[D];A(aA==G)jP fx C;A(aA==G+1)nb fx C;A(aA<=G+2)nc fx C;aQ F=0;b(W,gr)A(dn[D].dm(eI[W]))F fx W;lY[C]=F;cT b(C,gr)oF[eI am=C;
A(h3){iz[0]=j2[0]g4 aW bb[C];X j=aF>G;iz[dH=iz[C]+(j?aZ:0);j2[dH=j2[C]+(j?al:0)n!bF)b(C,gr){B d=hj[eI am;d4[C]=iz[d];cY[C]=j2[d]n cp){kI[0]=j3[0]=0;kJ[0]=aM bO jg X j=aF>G;kI[dH=kI[C]+(j?aZ:0);j3[dH=j3[C]+(j?al:0);kJ[dH=kJ[C]+(j?kM[D]cf bH}mI bg.hH(bt bM);
mK bg.hH(bt bM);b(C,q(bt)){mI bg[C]=bt[C].m;mK bg[C]=bt[C].N;}cH ah dU ah fn ah B qw=h(bF?12:3,J-G);b(fk,q(gF)){v t&az=gF[fk];B fj=az.E s fj)z;ay d3,eX;A(fJ)iU d3 bN=jF bN&~i0[fk]bN;aQ Q=az.Q,eU=0,jK=0,ni=0;X jL=i;B me=0 s bF){eU=qW^Q;aQ iK=jP&eU;A(iK&(iK-1))z;
jK=iK?iK:eU s iK&&G<J){aQ pe=nb&eU;B dy=gZ(pe);A(dy>2)z;A(dy==2)jK&=pe n!iK&&G+1<J){aQ pf=nc&eU;B jJ=gZ(pf);A(jJ>3)z;A(jJ==3)jK&=pf n!jK)z;aB(aQ Y=Q fM{B C=kU(Y);A(bw[C]>=0)ni fx bw[C];cT{iU eX bN=m2[G]bN&d3 bN;aP(g,0,qw)A(g==0||((g<=3||!(g&1))&&mr[G+g])){
B E=0;iU E+=gZ(eQ[G+g]bN&d3 bN)cl>g+1){jL=p;aV n E==g+1){iU eX bN&=eQ[G+g]bN;me=g+1;aV;aT jL)z;B j6=0;iU{eX bN&=fA[fk]bN;j6+=gZ(eX bN)n!j6)z n h3 y!cp||kv){T ka=0,kb=0 s bF){aB(aQ Y=eU fM{B C=kU(Y),D=eI[C];lr[C]=aZ*(cY[C]+kb)-al*(d4[C]+ka)-lT[D];ka+=aZ;kb+=al;
cT{fv Y=kh[fk]bN&le[G]bN fM{B d=gp(a,Y);lr[d]=m6[d]*(j2[d]+kb)-m7[d]*(iz[d]+ka)-pP[d];ka+=m6[d];kb+=m7[d]fV cp){T j5=0,mO=0;H ol=aM fv Y=hy[fk]bN&ld[G]bN fM{B d=gp(a,Y);nw[d]=0.55*(mZ[d]*(j3[d]+mO)-k0[d]*(kI[d]+j5))+0.45*(ma[d]*(j3[d]+mO)-k0[d]*(kJ[d]+ol));
j5+=mZ[d];mO+=k0[d];ol+=ma[d];}}}v o9*g7=&bt[az.bc];B lS[64];b(e,fj){H K=ha K;B a1=G==1?dO:-1;A(b9&&ha m<J)a8(a,hr[g7[e].m])A(aK[fk]iO!fs[a jc y!gU)K-=ht[a];dK{A(a1>=0)K cg;a1=a;}}lS[e]=a1;h5[e]=K;}t qN=bo N,H&ak,T&db,B&c5)->X aW eI[N];T c8=(h3&&(!cp||kv))?lr[bF?gk:N]:0;
H dM=h3?b1*(cp?nw[b4[D]]:(H)c8)cf,jM=aM A(gU){a8(a,jC[D])A(d3 .dm(a)){H mn=0.30 s fs[a].pU(d3 cJ)mn+=0.15;A(fs[a].eO(fs[D]cJ||gT[a].eO(gT[D]cJ)mn+=0.25;jM-=mn*hM;A(a6[a]<J){d3 .gv(D);X qu=!gT[a jc;d3 eE A(qu r}}}dD b9 y aK[fk]fz y ht[D]>0.0f&&!fs[D jc)jM+=ht[D];
A(ih[D]>0.0f&&!gT[D jc)jM+=ih[D];}d3 .gv(D);a8(a,jC[D])A(d3 iO!gT[a jc)jM-=ih[a];d3 eE}H eZ=(G==J?mX[D][J]cf)-dM+jM;v float*gx=o0[D];ak cg;db=0;c5=-1;b(e,fj){A(gU&&((lS[e]>=0&&lS[e]!=D)||(G>1&&!fs[D].dm(ha m))))z;A(kv&&ha O+c8>ru)z;H O=h5[e]+gx[ha m]+eZ nP db=ha O+c8;
c5=az.bc+e;}}V c5>=0;};t oe=bo N,H ak,T db,B c5)aW eI[N];aQ pH=!bF?(ni|(bw[N]>=0?(1ULL<<bw[N]):0ULL)):0ULL,pG=az.aC^l0[D];B C=fn.rc(!bF?pH:pG,q(cH));A(C<0){C=q(cH);cH.a0({pH,pG,ak,-1,0,fk,(fE)D});}B l=q(dU);dU.a0({ak,db,(fE)D,hV bc,c5});hV bc=l;++hV E;A(ak>hV as)hV as=ak;
}s bF){aB(aQ Y=jK fM{br kU(Y);A((Q&lY[N])!=lY[N])z po)oe(N,ak,db,c5);cT{gD ah++mu;t jq=bo D)->X{A(!eX fz||dq[D]==mu r dq[D]=mu;br oF[D]po){np[N]=ak;nn[N]=db;no[N]=c5;gD.bn(-ak,N);aH}e8};A(gU&&G>1){b(e,fj)a8(D,hr[g7[e].m])jq(D)c1 gU||(me>0&&me<=14)){fv Y=eX nO cA{
B rI=b9?3:(fj<=2?14:9);t lX=bQ v aO&O,B m){B j=0;a8(D,O)A(jq(D)&&++j>=m)bq;b(e,fj){B m=ha m;A(b9&&m<J)a8(D,hr[m])jq(D);lX(f2[m],rI)n b9)fv Y=eX bN&aK[fk]nO;lX(gB[G],6);A(aj)lX(cp?lc[G]:eI,8);A(q(gD)<(b9?3:pC))fv Y=eX nO;}B ft=gU&&G==1?q(gD):h(pC,q(gD));fK(gD,ft);
b(C,ft){br gD[fO;oe(N,np[N],nn[N],no[N])fV cH c9 r X ez=(q(cH)>gW);A(ez)dZ=p;B mk=ez?gW:q(cH);fp ah A(ez){b(C,q(cH))fp.bn(-hV as+(k8?rJ*gZ(hV Q&oE)cf),C);fK(fp,gW);}gF ah bt ah gF.et(mk);t jA=bQ X a1,bj<ay>&O y a1){O ah O.et(mk bH;jA(fJ,mC);jA(bF,mz);jA(b9,n0);
jA(ky,my);jA(cp,mw);b(e,mk){v t&K=cH[ez?fp[e].eo:e];B iv=q(bt)s ez&&!bF){q2 bt.a0(dU[l])cA{bm ah q2 bm.bn(-dU[l].K,l);B ft=h(q(bm),rk);fK(bm,ft);b(W,ft)bt.a0(dU[bm[W].eo]);}gF.a0({K.Q,K.aC,K.as,iv,q(bt)-iv,-1,(fE)-1});A(fJ){ay F=i0[K.N];F.dp(K.F);mC.a0(F);
A(bF){ay d=fA[K.N];d.gv(K.F);a8(O,bS[K.F])A(n2[O].pU(F cJ)d.dp(O);mz.a0(d)n b9){ay M=aK[K.N],d;M.gv(K.F);iU d bN=jF bN&~F bN;a8(a,hr[K.F])A(d iO!M iO!fs[a].eO(d cJ)M.dp(a);a8(a,jC[K.F])A(d iO!M iO!gT[a].eO(d cJ)M.dp(a);n0 .a0(M)n ky){ay d=kh[K.N];d.gv(hj[K.F]);
my.a0(d)n cp){ay d=hy[K.N];d.gv(b4[K.F]);mw.a0(d)fV fJ)i0 .bV(mC);A(bF)fA.bV(mz);A(b9)aK.bV(n0);A(ky)kh.bV(my);A(cp)hy.bV(mw)n oJ)*oJ=ad()-f1;A(bt c9 r A(kx)*kx=!dZ;fp ah b(C,q(bt))fp.bn(-bt[C].K,C);f0(dX(fp));A(nd.M){lR();nd.M=i;}X eZ=!hA&&!dZ,k7=i;B b8=h(q(fp),eZ?8:24);
bf c5=-1.0L;T aX=1LL<<62;b6 cQ aJ;b(e,b8){B C=fp[e].eo,N=bt[C].N;cQ[0]=cQ[J+1]=J;cQ[J]=bt[C].m;fI(G,J-1,1){cQ[G]=mI[G][N];N=mK[G][N]n gC)gS(cQ+1,cQ+J+1);hP d7(cQ,g3 s a5)z;A(dG)kt(cQ,aw);A((eZ&&!e)||(!eZ&&(dG?(!k7||c5<0||e0(aw)>c5):(!k7&&E<aX)))y dG)c5=e0(aw);
dK aX=E;k7=p;cO(mE,cQ);g8=j;jo=l;c3=E;}}V k7;bC qY(eA ff,H b1,B*mE,l7 bi){X eZ=i;V lU(c,ff,b1,J<=18?30000:4096,i,mE,g8,jo,c3,k,&eZ,ab 0,i)&&eZ;}using qz=X(*)(H,H,H,B*,T&,T&,T&,H);bk X r2(qz k3 bi){B S aJ;nI dJ=i;A(k3(ab ab a4,S,aw,k)){f4(S);bz;}
H c=d2(aR?fX:50000LL*(J-1)),x=ab w=1e9;ce<9 cz C y!k3(c,2.0e-6,a4,S,aw,k))aV;bz;A(dG){f4(S);A gh>0){H cL=d2(j);A(g9(cL-c)<=c*1e-9){hn=p;bq(c*gh)<1.0?x:w)=c;c=pm?iP:cL);A(x>0.0&&w<=x*(1.0+1e-6))aV;z;cT{H mo=a4,fn=a4*2.0 g6=i bp K=0;K<28 cz K y!k3(c,2.0e-6,fn q4 a5=p;
bq mo=fn;fn*=2.5 n a5)aB(B K=0;K<12 cz K){H Q=0.5*(mo+fn)s k3(c,2.0e-6,Q q4 fn=Q cA mo=Q;}}H cL=d2(aR?fX:j);A(g9(cL-c)<=c*1e-5)aV;c=pm?iP:cL);}V dJ;bC lj(v aO&b3,eA fo,aO&fq bi,B cZ=-1,B n7=-1,cX*c8 fP,cX*cu fP){B G=q(b3)s G){fq ah aH}A(G==1){fq=b3;aH}B K=G+1;
H fY=1e-6;cX Q(K*K,dh;A(cZ>=0&&cZ<J)gf{H a=af(cZ,b3[C],c);Q[G*K+C]nL n n7>=0&&n7<J)gf{H a=af(b3[C],n7,c);Q[C*K+G]nL;}gf aW b3[C];b(W,G)A(C!=W&&!dT[D][b3 c0){H a=af(D,b3[W],c)-fo*dP[D][b3 c0;Q[C*K+W]nL;}}H i4=fY*40.0;gf{Q[C*K+C]=1e18;b(W,G)A(C!=W&&dT[b3 am[b3 c0)Q[C*K+W]=i4;
}Q[G*K+G]=1e18;aO ar s p0(K,K,Q,ar,k,c8,cu)r aO az(K,-1);cr d6;b(C,K)A(az[C]<0){aO E bp Y=C;az[Y]<0;Y=ar[Y]){az[Y]=1;E.a0(Y);}d6 .a0(cd(E));}aB(B F=q(d6);F>1 aL;--F){br-1,Z=-1,Y=-1,a2=-1;H ak=1e30;b(C,q(d6))A(!d6[C]c9&&(N<0||d6[C]bM<d6[N]bM))N=C;v t&aK=d6[N];
B is=q(aK);b(bc,q(d6))A(bc!=N&&!d6[bc]c9){v t&gw=d6[bc];B x=q(gw);b(C,is)aW aK[C],eU=aK[(C+1)%is];H i0=Q[D*K+eU];b(W,x){B O=gw[W],pa=gw[(W+1)%x];H g=Q[D*K+pa]+Q[O*K+eU]-i0-Q[O*K+pa];A(g<ak){ak=g;Z=bc;Y=C;a2=W;}}aT Z<0)aV;v t&gw=d6[Z];B x=q(gw);aO gP;gP.et(x+is);
aP(e,0,a2)gP.a0(gw[e]);eN(e,is)gP.a0(aK[(Y+e)%is]);bv(e,a2+1,x)gP.a0(gw[e]);d6[Z]=cd(gP);d6[N]ah}fq ah fq.et(G);b(g,2)g2 E:d6)A(!E c9){br-1;b(C,q(E))A(E[C]==G)N=C;A((N>=0)!=(g==0))z;bv(e,(N>=0?1:0),q(E)){B O=E[((N>=0?N:0)+e)%E bM];A(O<G)fq.a0(b3[O]bH V q(fq)==G;
aa lg(B*S y!ae||J<=2)V;T aw;k5(S,aw);B dx=0;X kZ=(dG);bf as=kZ?e0(aw):-1.0L;T aX=E;bv(d,1,J){B a1=S[d],K=S[d+1],m=S[d==1?J:d-1];j+=bd[m][a1]-bd[a1][K];l+=bs[m][a1]-bs[a1][K];E+=(n3-at[a1])*b7[a1]-at[a1]*(ij-b7[a1]);A(dG){bf N=e0(aw)s kZ||N>as){kZ=p;as=N;dx=d;
aX=E;}}dD!kZ&&E<aX){aX=E;dx=d;aT dx>0)rotate(S+1,S+1+dx,S+J+1);aa ju(B*S){lJ S);e7||aq>bl(1.035))V;H dg eb 35&&aq>a7 ek{q1=0,aX=0;H dx cg;eN(F,J)aW P.aY,x=aF,w=aA;a8(a,bE[D])x=f(x,P.ch+1);lA w=h(w,P.ch-1);aP(E,x,w)A(E!=F){hR F,E,ed);T j,l,G;jm(P,ed,j,l,G);
A(G>=0)z;H d=(c*j hb l-a4*G)/(-G*a4);A(d>dx&&iQ){dx=d;hk=Y;jr=a2;js=bD;c7=j;dR=l;aX=G fV hk<0)aV;P.lM(hk,jr,js,c7,dR,aX);dg}e7){cO(S,P.S);eC}bC kl(bY,v f7&a3,eA b1,X aU bi,X&cG,X&az){cG=az=i;B aN=q(a3);A(aN<2||aN>13 ji r B F=a3 .front().dO,M=a3 .back().eo,kA=P.cw,jt=P.dC;
X ri=(dF==aN);B co[13],jO[13],eZ[13],dd[13],cb[13];T hq[13],eT[13];ag ay m8[13],hs[13];aQ gA[13]={},o1[13]={};iT{B Y=a3[C].dO,a2=a3[fO;co[C]=a2-Y+1;jO[C]=P.S[Y];eZ[C]=P.S[a2];hq[C]=P.c2[a2]-P.c2[Y-1];eT[C]=P.cm[a2]-P.cm[Y-1];B m=F,d=M-co[C]+1;
m8[C]fy hs[C]fy b(e,co[C])aW P.S[Y+e];m=f(m,aF-e);d=h(d,aA-e);m8[C]eE hs[C].hE(dn[D]cJ;}dd[C]=m;cb[C]=d;}iT b(W,C)A(m8[W].eO(hs[C]cJ){gA[C]fx W;o1[W]fx C n ri)iT{dd[C]=f(dd[C],F+gZ(gA ax);cb[C]=h(cb[C],M-gZ(o1 ax);A(dd[C]>cb[C]r}b6 an aJ,eV aJ;T c7=dI,dR=P.dL,aX=aq;
X fD=i;t cR=bQ bR Z){X hJ=p;b(e,aN)A(Z[e]!=e){hJ=i;aV n hJ){az=p;V;}cO(an,P.S);br F;b(e,aN)aP(G,a3[Z[e]].dO,a3[Z[e]].eo)an[N++]=dE;hP d7(an,g3 s a5)V cl>a7)cG=p;A(qf(aw,c7,dR,aX,aU)){c7=j;dR=l;aX=E;fD=p;cO(eV,an bH;t mc=bo C,B W)->H{V aU?0.0:af(C==aN?kA:eZ[C],W==aN+1?jt:jO[W],c);
};{H ib[14][14],pb[14],fL[14];iT{pb[C]=mc(aN,C);fL[C]=mc(C,aN+1);b(W,aN)ib[e9=C==W?-1e18:mc(C,W);}B gX=1<<aN;v H eM cg;ag H ao[(1<<13)*13];ag jT cC[(1<<13)*13];b6 kC[1<<13];ag T kD[1<<13];fill(ao,ao+gX*aN,eM);kC[0]=0;kD[0]=0;bv(Q,1,gX){B m=Q&-Q,C=kT(m);kC[Q]=kC[Q^m]+co[C];
kD[Q]=kD[Q^m]+hq[C];}iT A(!gA[C]&&F>=dd[C]&&F<=cb ax ao[(1<<C)*aN+C]=pb[C];bv(Q,1,gX-1){br F+kC[Q],d3=(gX-1)^Q;X jL=i bp Y=d3 fM A(N>cb[kT(Y)]){jL=p;aV n jL)z;v H*jz=&ao[Q*aN];B gq[14],E=0 bp Y=Q fM{B m=kT(Y);A(jz[m]>ge)gq[E++]=m n!E)z;T rx=kD[Q]bp Y=d3 fM aW kT(Y);
A(N<dd[D]||N>cb[D]||(Q&(B)gA[D])!=(B)gA[D])z;H dM=-b1*rx*eT[D],ak=eM;B hw=-1;b(e,E){B m=gq[e];H O=jz[m]+ib[m][D]nP hw=m;aT hw>=0){B C=(Q|(1<<D))*aN+D;A(ak+dM>ao ax{ao[C]=ak+dM;cC[C]=(jT)hw;}}}}B a1=gX-1,m=-1;H ak=eM;iT A(ao[a1*aN+C]>ge&&ao[a1*aN+C]+fL[C]>ak){
ak=ao[a1*aN+C]+fL[C];m=C n m<0 r B Z[14]bp e=aN-1,E=a1;e>=0;--e){Z[e]=m;br cC[E*aN+m];E^=1<<m;m=N;}cR(Z)n!fD r iA(P.S+F,eV+F,fS*(dF));P.gG(c7-dI,dR-P.dL,aX-aq,d0;eC aH bC r5(bY,v f7&a3,H c,X aU bi){X cG=i,az=i;A(aU)V kl(P,a3,ab a4,p,k gg;H b1=aq>=bl(0.96)?lp():a4;
A(kl(P,a3,c,b1,i,k gg)aH q0 kl(P,a3,c,f(a4,b1*0.35),i,k gg)aH A(az||!cG r aB(H Q:{2.5,8.0,25.0,90.0})hQ>=k)aV;A(kl(P,a3,c,b1*Q,i,k gg)aH A(az||!cG)bq e8}bk f7 pR(cI,aO av){f0(dX(av));av.erase(unique(dX(av)),av g1;f7 mb;B E=F;a8(Y,av)A(Y>=E&&Y<M){mb.bn(E,Y);
E=Y+1;}mb.bn(E,M);V mb;}bk f7 mA(v bY,cI,B aN,H c,X aU,dr&aG,B mt){B io=dF;aN=h(aN,io);gY fi;fi.et(io-1);bv(G,F,M)aW dE,O=P.S bX;H K=aU?0.0:(lI);A(mt!=0&&aZ*gl>g0*al)K-=(jZ)*a4*20.0;A(mt==2)K+=aG.kQ()*f(1e-4,hM*0.6);fi.bn(K,G);}aO av;A(mt==3&&q(fi)>aN-1){
B mJ=h(q(fi),3*(aN-1));fK(fi,mJ);b(C,mJ)bV(fi[C],fi[bG C,mJ-1)])cA fK(fi,aN-1);b(C,aN-1)av.a0(fi[fO);V pR(F,M,cd(av));}aO h9(v bY,H c,B mm);bk X qJ(bY,cI,v char*fZ,eA b1,X&cG,X&az){cG=az=i;B co=dF;A(co<3 r b6 cW[o],dV[o],bw[o],cL gi T kG aI,kH aI;br 0,Z=0;
ec(fZ[G]?cW[N++]:dV[Z++])=dE s N||!Z||(fT*(Z+1)>32768 r kG[0]=kH[0]=0;b(C,N){kG[dH=kG[C]+at[cW am;bw[C]=0;}b(W,Z){kH[W+1]=kH[W]+at[dV c0;cL[W]=0 n cP)b(C,N)b(W,Z){A(dn[cW am.dm(dV[W]))bw[C]=W+1;dD dn[dV c0 .dm(cW ax)cL[W]=f(cL[W],C+1);}B hK=Z+1,n6=(fT*hK*2;
v H eM cg;ag H ao[65536];ag jT cC[65536];fill(ao,ao+n6,eM);B kA=P.cw,jt=P.dC s bw[0]&&aD[cW[0]]<=F&&F<=a6[cW[0]])ao[hK*2]=af(kA,cW[0],c)s cL[0]&&aD[dV[0]]<=F&&F<=a6[dV[0]])ao[3]=af(kA,dV[0],c);aP(C,0,N)aP(W,0,Z){A((!C&&!W)||(C==N&&W==Z))z;B as=(C*hK+W)*2;
H jU=C?ao[as]:eM,jV=W?ao[as+1]:eM;X iv=jU>ge,e1=jV>ge s iv&&!e1)z;B bL=F+C+W,rA=C?cW[C-1]:J,rB=W?dV[W-1]:J;T bJ=kG[C]+kH[W];t ou=bo a,B cH){H ak=iv?jU+af(rA,a,c):eM;jT dY=0;A(e1){H O=jV+af(rB,a,c)nP dY=1;}}H pJ=ak-b1*(b7[a]*bJ);A(pJ>ao[cH]){ao[cH]=pJ;cC[cH]=dY;
}};A(C<N&&W>=bw[C]&&aD[cW am<=bL&&bL<=a6[cW am)ou(cW[C],((C+1)*hK+W)*2);A(W<Z&&C>=cL[W]&&aD[dV c0<=bL&&bL<=a6[dV c0)ou(dV[W],(C*hK+W+1)*2+1);}B i4=(N*hK+Z)*2;H i2=ao[i4]>ge?ao[i4]+af(cW[N-1],jt,c):eM;H jP=ao[i4+1]>ge?ao[i4+1]+af(dV[Z-1],jt,c):eM;
A(i2<ge&&jP<ge r B K=jP>i2,gF=N,nq=Z;b6 an aJ;cO(an,P.S);X hJ=p;fI(G,M,F){jT bL=cC[(gF*hK+nq)*2+K];B O=K?dV[--nq]:cW[--gF];A(O!=dE)hJ=i;an[G]=O;K=(B)bL n hJ){az=p;e8}hP d7(an,g3 s a5 r A(E>a7){cG=p;e8}e7&&!jH(aw,hO r iA(P.S+F,an+F,fS*co);P.gG(j-dI,l-P.dL,E-aq,d0;
eC aH bC rt(bY,cI,v char*fZ,eA k){H b1=aq>=bl(0.99)?lp():a4;X cG=i,az=i;A(l4,b1 gg)aH q0 l4,f(a4,b1*0.35)gg)aH A(az||!cG r H x=b1,w=b1*2.5 bp K=0;K<5 cz K y l4,w gg)aH A(!cG)aV;x=w;w*=3.0 n!cG)aB(B K=0;K<4 cz K){H hC=iP;A(l4,hC gg)aH(cG?x:w)=hC;}
e8 bC rp(bY,H&c bi,dr&aG,X cq y J<6 ji r l2;ag char fZ aJ;t mV=bQ cI y!rt(P,F,M,fZ,c,k)r bz;dg aH};t n5=bQ cI,B Y,B a2){F=f(1,F);M=bZ M);B m=dF,N=a2-Y+1,Z=m-N;A(m<4||N<1||Z<1||(fT*(Z+1)>32000 r nK m);aP(G,Y,a2)fZ[G]=1;V mV(d0;};B aN=(ae||fe>=80)?h(75,f(16,J/4)):h(48,f(12,fe/2));
eb(cq?10:6)aL ek{t iJ=h9(P,c,16)g6=i;ce<h(q(iJ),e?4:(cq?8:5))&&!a5 cz C){B Q=iJ[C],F=f(1,Q-aN+1),M=bZ Q+aN),D=S[Q],O=S[Q+1];b(W,h(3,cM[D]))ea[dt[D]c0;A(N>Q&&N-Q<=125)M=f(M,bZ N+6));}b(W,h(3,eq[O]))ea[dz[O]c0;A(N<=Q&&Q-N<=125)F=h(F,f(1,N-6));}
bU((Q-F+2)*(M-Q+1)>32000 y Q-F>M-Q)++F;dK--M n n5(F,M,F,Q)){a5=p;bq lD(2,iW&&!a5 cz W)ea[dt[D]c0;A(N<Q&&Q-N<=85){B Z=31000/(Q-fT-2,Y=f(1,N-12);a5=n5(Y,bZ Q+h(aN,f(8,Z-(N-Y)))),N,Q-1 bH lD(2,eq[O])&&!a5 cz W)ea[dz[O]c0;A(N>Q+1&&N-Q-1<=85){B Z=31000/(N-Q)-2,a2=bZ N+12);
a5=n5(f(1,Q-h(aN,f(8,Z-(a2-fT))+1),a2,Q+1,N-1)fV!a5)aV n cP&&!dN)eb(cq?4:2)aL ek aW S[df)],E=D;aO b0={D};bU(q(b0)<36&&!bE[E]c9){E=bE[E][bW(q(bE[E]))];b0 .a0(E);}E=D;bU(q(b0)<36&&!bS[E]c9){E=bS[E][bW(q(bS[E]))];b0 .a0(E);}br q(b0);A(N<3)z;B x=J,w=1;a8(Y,b0){
x=h(x,bK[Y]);w=f(w,bK[Y]);}B Q=bZ N+30000/(fT),F=f(1,x-f(0,Q-(w-x+1))/2),M=bZ F+Q-1);F=f(1,M-Q+1);nK(dF));a8(Y,b0)A(bK[Y]>=F&&bK[Y]<=M)fZ[bK[Y]]=1;mV(d0 n ad()<k){br h(24,f(6,J/20)),Q=bZ N+28000/(fT),F=Q>=J?1:df-Q+1),M=bZ F+Q-1);gY O;O.et(dF);
ec O.bn(af(S bg,be,c)+af(be,S bX,c)+aG.kQ()*f(1e-4,hM*0.5),G);B G=h(N,q(O)/2);A(G>=2){fK(O,G);nK(dF));gf fZ[O[fO]=1;mV(d0;}}V dJ;bC oI(bY,cI,eA ry bi){B Q=dF;A(Q<8||Q>180 ji r A(!ae){ec A(aD[dE]>F||a6[dE]<M r ay g;g fy ec aW dE;A(g fz r g.hE(g5 cJ;}}
aO b3(P.S+F,P.S+M+1),b4 s lj(b3,c,ry,b4,k,P.cw,P.dC)r b6 an aJ;cO(an,P.S);b(C,Q)an[F+C]=b4[C];hP A(!d7(an,g3 r e7&&!jH(aw,hO r P.fW(an);eC aH}bk aO h9(v bY,H c,B rn y J<2)V{};gY O;O.et(J-1);bv(G,1,J)A(!(fF[dE]&&fF[P.S bX]))O.bn(af(dE,P.S bX,c),G);
A(O c9)bv(G,1,J)O.bn(af(dE,P.S bX,c),G);B ft=h(rn,q(O));fK(O,ft,p);aO d;d.et(ft);b(C,ft)d.a0(O[fO);V d;}dA qc{iY&K;H c,mm;B ct[7]={},r4=0;X eO(B aS,H jQ){B i8=B(min_element(ct,ct+aS)-ct);B F=ct[i8];T oU=ck[F],bJ=0;B pS[7],pT[7];bv(C,1,aS){B Y=ct[(i8+1)%aS],a2=J;
b(W,aS)A(ct[W]>Y&&ct[W]<a2){a2=ct[W];i8=W n a2==J r pS[C]=Y;pT[C]=a2;bJ+=(oU-ck[Y])*(eH[a2]-eH[Y]);oU+=ck[a2]-ck[Y]n jQ<=a4*bJ||K.dj+bJ>a7 r h1 Z;cO(Z bA,K.S);bv(C,1,aS)aP(W,pS[C]+1,pT[C])Z[++F]=K.S[W]s f4(Z bA)r K.fW(Z bA);c=d2(K.em);
aH bC oq(B aS,H jQ y(++r4&511)==0 cx>=mm)aH B G=ct[aS-1],D=K.be;jQ-=af(D,K.S bX,c);A(aS>=5&&(aS&1)){H g=jQ+af(D,K.S[ct[0]+1],c);A(g>0.0&&eO(aS,g))aH}A(aS>=7 r b(C,h(aS<3?12:5,cM[D])){B O=dt[D][C],M=K.bK[O]-1 s M||find(ct,ct+aS,M)!=ct+aS)z;H dQ=jQ+lI;A(dQ<0)z;
ct[aS]=M;A(oq(aS+1,dQ))aH}e8}bT rW(){aB(B G:h9(K,c,160))hQ>=mm)V;ct[0]=G;oq(1,dh;}}};bk X r9(bY,H&c,X gx,eL)nH r bR S=P.S;t lQ=bQ){eC dg aH};T ai;hR M,E,ed)cl>M?(E<=a6[b5]):(E>=aD[aY])){jm(P,ed,ai)l8 iQ){lF;V lQ();aT gx&&M>F&&(E>M?(E<=a6[aY]):(E>=aD[b5]))){
qU(P,F,M,E,ai)l8 P.qp(F,M,E)){P.qi(F,M,E,ai);V lQ();aT gx&&E>M+1&&M>F){T j,l,G;P.jy(ef;P.jy(M+1,E,j,l,G);bI+=j;cK+=l;bJ+=G;ep(cw,b5,cw,aY,bI,cK);ep(aY,S[E],b5,dC,bI,cK);ep(dC,nJ,bI,cK)l8 P.kc(d0&&P.kc(M+1,E)){gS(P.S+F,P.S+M+1);gS(P.S+M+1,P.S+E+1);P.gG(ai,F,E);
P.k4();V lQ(bH e8 bC rX(bY bi,B au=18 y J<4 r l2,gx=(e4>0.35);A(gx)P.k4();H dg t dv=h9(P,c,16);t fa=bQ eL){V r9(P,c,gx,F,M,E);};t cR=bo x,B w,X h2)aW S[x],O=S[w];b(W,h(au,eq[D])){B Z=bK[dz[D]c0;A(fa(di,Z>w?Z:Z+1))aH}b(W,h(au,cM[O])){B Z=bK[dt[O]c0;A(fa(di,Z<x?Z:Z-1))aH}
A(h2){a8(E,dv)A(fa(di,E>w?E:E+1))aH A(fa(di,1)||fa(di,J))aH}e8};l9{B Y=aY;b(C,h(au,cM[Y]))py aC=cR(F+1,N-1,p);dD N<F&&C<h(au,8)){a8(E,dv)A(!aC&&E>=N&&E<F)aC=fa(N,E,F)s aC&&N>1)lD(au,cM[S[N-1]])&&!aC;++W){B Z=bK[dt[S[N-1]]c0-1 pq n!aC&&F<J)lD(au,eq[S[F+1]])&&!aC;
++W){B Z=bK[dz[S[F+1]]c0 pq;aT aC){bz;bq}}eb h(q(dv),18)aL ek cj=dv[e];A(F<1||F>=J)z;B Y=aY;b(C,h(8,cM[Y]))py{aB(B E=N;E<=J q3 bp E=1;E<=F q3 c1 N<F)aB(B Z=N;Z<F&&!aC;++Z)aC=fa(N,Z,F);A(aC){bz;bq}}aB(B M=2;M<=J cz M){B O=b5;b(C,h(au,eq[O]))ea[dz[O]am;A(N<M-1&&cR(N+1,M-1,i)){
bz;bq}}V dJ;cS qT(v bY,eL,B Z[3],B ar[3],T&bI,T&cK,T&bJ){eG=F;cy=M;eF=E;ar[0]=P.S[E];ar[1]=P.aY;ar[2]=P.b5;A(pj])n cy>eF){bV(cy,eF);bV(ar[1],ar[2])n pj]);}t k6=bo C){V C==eG?ar[0]:(C==cy?ar[1]:(C==eF?ar[2]:P.S ax);};B az[6]={eG-1,eG,cy-1,cy,eF-1,eF};B eU=(B)(unique(az,az+6)-az);
bI=cK=0;b(e,eU){B G=az[e];bI+=bd[k6(G)][k6(G+1)]-bd[dE][P.S bX];cK+=bs[k6(G)][k6(G+1)]-bs[dE][P.S bX];}T e1=P.c2[cy-1]-P.c2[eG],eR=P.cm[cy-1]-P.cm[eG],hD=P.c2[eF-1]-P.c2[cy],bx=P.cm[eF-1]-P.cm[cy];t nl=bo sf,B n8,B n9){
V at[sf]*(eR+bx+b7[n8]+b7[n9])+at[n8]*(bx+b7[n9])+b7[n8]*e1+b7[n9]*(e1+hD);};bJ=nl(ar[0],ar[1],ar[2])-nl(P.S[eG],P.S[cy],P.S[eF])bP X qo(v bY,v B Z[3],v B ar[3]y!cP)aH t d8=bo a){V a==ar[0]?eG:(a==ar[1]?cy:(a==ar[2]?eF:P.ch));};b(e,3){
a8(a,bS[ar[e]])A(d8(a)<=Z[e]r a8(a,bE[ar[e]])A(d8(a)>=Z[e]r}aH bC rY(bY bi,B au=14 y J<3 r l2;H dg aB(B F=1;F<=J cz F){B im=aY;A(fF[im])z;b(jp,h(au,eq[im])){B M=bK[dz[im][jp]]+1;A(M<1||M>J||M==F||M<aD[im]||M>a6[im])z;B h2=b5;A(fF[h2])z;b(rh,h(au,eq[h2])){
B E=bK[dz[h2][rh]]+1 cl<1||E>J||E==F||E==M||E<aD[h2]||E>a6[h2])z;B e5=S[E];A(F<aD[e5]||F>a6[e5]||fF[e5])z;B Z[3],ar[3];T ai;qT(P,F,M,E,Z,ar,ai)l8 qo(P,Z,ar)){P.S[eG]=ar[0];P.S[cy]=ar[1];P.S[eF]=ar[2];P.gG(ai,eG,eF);eC dg bz;goto sa;}}}sa:;}V dJ;bC hp(bY,X aU bi,X gJ=i){
l2;H dg t iI=bQ){e7){eC dg}};t kY=bQ hN)->X{A(aU)V bJ<0;A(aq+bJ>a7 r V aq>a7||nV(P,ai,c);}bp bL=0;bL<4 cz bL){X fD=i;B rw=(aU||gJ)?h(J-1,20):h(J-1,6)bp F=1;F<=J cz F)aW aY s jj){q1=0,aX=0;H as cg;t il=bo E y E<1||E>J||E==F||E<aF||E>aA)V;hR F,l1 s kY(ai))V;
H K=c*bI hb cK-a4*bJ;A(K>as&&iQ){as=K;hk=Y;jr=a2;js=bD;c7=bI;dR=cK;aX=bJ;}};b(C,eq[D])ea[dz[D]am;il(N<F?N+1:N);}b(C,cM[D])ea[dt[D]am;il(N>F?N-1:N)n hk>0){P.lM(hk,jr,js,c7,dR,aX);iI();fD=bz;z;}}aB(B co=(aU||gJ?1:2);co<=rw&&F+co-1<=J;++co){B M=F+co-1,O=b5;X ba=i;
t ko=bo E)->X nH||(E>M?E>ej:E<aF)r hR M,l1 s kY(ai)||!iQ r lF;iI();aH};A(aU||gJ){B b4=(J>250&&co>5)?2:1,gO=bZ ej),iq=f(1,aF);bv(G,F,M)gO=h(gO,a6[be]+M-G);aP(G,M+1,gO)A(G-co<aD[be]){gO=G-1;bq aB(B E=M+1;E<=gO&&!ba;E+=b4)ba=ko(E);aP(G,F+1,M)iq=f(iq,aD[be]-(G-F));
fI(G,F-1,iq)A(G+co>a6[be]){iq=G+1;bq aB(B E=F-1;E>=iq&&!ba;E-=b4)ba=ko(E)cA{ce<h(gm,24)&&!ba;++C)ea[dz[D]am;ba=ko(N>M?N:fT;}ce<h(cM[O],24)&&!ba;++C)ea[dt[O]am;ba=ko(N<F?N:N-1);aT ba){fD=bz;bq}}l9 aW aY,ir=bZ aA);aP(M,F+1,ir)A(aD[b5]<=F){T ai;lO(P,ef;A(kY(ai)&&P.ln(d0){
P.la(ef;iI();fD=bz;D=aY;ir=bZ aA)fV!jj&&(!dN||gJ||kd<=0)aL){X aC=rX(P,k,dN?10:(gJ?20:14));A(aC){fD=bz;iI();}kd=aC?0:2 c1 kd>0)--kd;A((e4>0.45||aU||gJ||kf<=0)aL){P.k4();X aC=i;t n4=bQ cI y M<=F+1||M>a6[aY]||F<aD[b5]r T ai;nZ(P,ef;A(kY(ai)&&P.kc(d0){P.oH(ef;
P.k4();iI();aC=fD=bz;aH}e8}s aU&&e4>0.45){l9 aW aY;b(C,h(24,cM[D]))ea[dt[D]am;A(N>F+1&&n4(F+1,N))aV;A(N<F-1&&n4(N+1,F))bq aT!aC||gJ||aU)l9 aP(M,F+2,J){A(M>a6[aY])aV;n4(d0;}kf=aC?0:5 c1 kf>0)--kf s jj&&(dN||mh||gJ||ke<=0)aL){X aC=rY(P,k,(dN||mh)?16:10);A(aC){
fD=bz;iI();}ke=aC?0:5 c1 ke>0)--ke s fD)bq V dJ;bC ro(bY,H&c nD A(ae){ag v B rZ[]={2,3,4,6,8};eb(cq?22:10)aL ek{B b4=bG bZ 22),bZ cq?160:95)),F;A(aj&&e<6&&J>=30){B au=rZ[bW(5)],rv=bG 1,au-1)*J/au;F=cs(rv-b4/2+bG-8,8),1,J-b4+1)cA F=df-b4+1);
H fo=(aj&&(e&1))?(e%4==1?0.35:1.5):aM A(oI(P,F,F+b4-1,c,fo,k)){bz;dg}cT{f7 kk bp K=1;K<=J;){ay g{};B l=K;bU(l<=J&&!g.dm(P.S[l])&&!fF[P.S[l]]){g.hE(en[P.S[l]]cJ;++l n l-1>=K+1)kk.bn(K,l-1);K=(l==K)?K+1:l;}eb h(q(kk),cq?16:6)aL ek{t[F,M]=kk[bW(q(kk))];A(dF<8)z;
A(dF>100){F=bG F,M-80);M=F+80;}H fo=aj?(e%3==0?0.0:(e%3==1?0.35:1.2)):aM A(oI(P,F,M,c,fo,k)){bz;dg}}}V dJ;bC rq(bY,X aU,H&c nD t cR=bQ v f7&a3)hQ<k&&r5(P,a3,c,aU,k)){bz;dg}};A(J>=3 aL){B aN=bZ cq?12:10),kj=f(2,aN/2);f7 a3 bp F=1;F<=J-aN+1 aL;F+=kj){a3 ah bv(G,F,F+aN)a3 .bn(G,G);
cR(a3)n J>aN){a3 ah aP(G,J-aN+1,J)a3 .bn(G,G);cR(a3);aT J>12 aL){cR(mA(P,1,J,cq?13:12,c,aU,aG,0));cR(mA(P,1,J,12,c,aU,aG,1));t iJ=h9(P,c,24);eb h(q(iJ),cq?10:4)aL ek{aO av={iJ[e]};B r3=ae?J:h(120,f(20,fe/2))bp W=0;W<q(av)&&q(av)<12;++W){b(g,2)aW P.S[av[W]+g],count=g?gm:cM[D];
b(C,h(count,10)){br g?P.bK[dz[D]am:P.bK[dt[D]am-1;A(N&&N<J&&abs(N-iJ[e])<=r3&&find(dX(av),N)==av g1{av.a0(N);bq}aT q(av)<4)z;f0(dX(av));cR(pR(av.front()+1,av.back(),av));}eb(cq?16:8)aL ek{B b4=bG bZ 18),J),F=df-b4+1);cR(mA(P,F,F+b4-1,cq?bG 11,13):11,c,aU,aG,e%4)bH V dJ;
bC jB(bY,X aU nD H dg A(!jj&&J>=6 aL y rp(P,c,h(k,ad()+(hZ)*0.55),aG,cq))bz;A((ae||fe>=60)aL&&ro(P,c,h(k,ad()+(hZ)*0.45),aG,cq))bz n rq(P,aU,c,k,aG,cq))bz;V dJ;aa pQ(bY bi,dr&aG){b6 ac aJ,dM[o];cO(ac,P.S);t na=bo&gK,B&eS,T&E){gK=eS=0;T j,l;cv cj=ac[G];dM[F]=G;
gK+=f(0,aD[F]-G)+f(0,G-a6[F]);}ap nN dM[D]>=dM[O])++eS;k5(ac,aw);};B gK,eS;T E;na(gK,eS,E);t jO=bo C,B N,T Y){V(Y>a7?(Y-a7)*a4*100.0 cf)+C*5.0+N*20.0;};H bt=jO(gK,eS,E),cR=ad()bp C=0;!aR;++C y(C&255)==0 cx>=k)aV;H f5=2.0*pow(2.5e-4,h(bh(ad()-cR)/f(1e-4,k-cR)));
B F=df),M=df);A((gK||eS)&&bW(4)){eb 8&&F>=aD[ac[F]]&&F<=a6[ac[F]]ek{B G=df);A(G<aD[ac[G]]||G>a6[ac[G]])F=G;}M=cs(bG aD[ac[F]],a6[ac[F]]),1,J)n F==M)z;bV(ac[F],ac[M]);B cH,d8;T b8;na(cH,d8,b8);H dU=jO(cH,d8,b8);A(dU<=bt||aG.rV()*f5<bt-dU){gK=cH;eS=d8;E=b8;
bt=dU s gK&&!eS&&dG&&f4(ac)){P.fW(ac);V;cT bV(ac[F],ac[M]);}aa mW(bY bi,dr&aG,H km=bh H hL=bh X aU=i){H cR=ad(),lN=k-cR;A(lN<=0.002||J<=2)V;bR S=P.S,*bK=P.bK;t kN=bo D){V bK[dz[D][aG.ob(gm)]];};t gQ=bo D){V bK[dt[D][aG.ob(iW]];};H f6,kS;A(aU){f6=f(bh 0.02*a7/f(1,J));
kS=1e-4 cA{H dY=f(hM*0.55,jW*0.7),i2=i3(hO;cX dQ;eb 350&&dQ bM<180 ek cj=df),D=aY,E;A(gm&&(e&1)){E=kN(D)cl<F)++E c1 iW{E=gQ(D)cl>F)--E cA E=bG aF,aA)cl==F||E<aF||E>aA)z;hR F,l1;H i1=i3(dI+bI,P.dL+cK,aq+bJ)-i2;A(i1<-1e-9&&i1>-0.2)dQ.a0(-i1)n dQ bM>=16){B Z=q(dQ)/2;
iu(dQ fQ,dQ fQ+Z,dQ g1;dY=dQ[Z]*0.55;}dY=cs(dY,8e-5,0.04);f6=dY*km*0.68;kS=h(f6*0.4,f(1.5e-7,dY*0.035*hL));}H hl=aq>a7?8.0+2.0*ev:1.0+ev,fm=ab mi=aM t pO=bQ){T Z=es+dI;fm=Z>0?log((H)Z):-30.0;mi=Z>0?1.0/Z:aM};pO();t g7=bQ gb)->H{A(aU)V-(H)E;
H Y=(j-dI)*mi,gM=(mi>0.0&&g9(Y)<0.04)?(fm+Y*(1.0-Y*(0.5-Y/3.0))):gh>0?log((H)gh)):-30.0);V gM-a4*E hb l-(E>a7?hl*(E-a7)*a4 cf);};H kg=g7(hO,f5=f6,gO=log(kS/f6),lW=aM B hf=0,ks=0,n1=0;X kp=aU||lN<=1.0;T aX=aq;b6 cn aJ;A(aU)cO(cn,S);ag H ip[1025];
A(ip[1]==dh eN(Z,1024)ip[Z]=log(Z/1024.0);t dB=bQ hN)->X{H g=g7(dI+bI,P.dL+cK,aq+bJ)-kg;A(g>=dh aH A(g<-12.0*f5 r aQ Y=aG.iH();B Z=(B)(Y>>54);H a1=(Y&0xFFFFFFFFULL)*2.3283064365386963e-10;V(Z?ip[Z]+a1*(ip[Z+1]-ip[Z]):log((a1+1e-12)/1024.0))*f5<g;};t lv=bQ y!kp)++n1;
A(aU){kg=-(H)aq;A(aq<aX){aX=aq;cO(cn,S);cT{pO();kg=g7(hO;}eC};t iG=bQ eL)nH||(E>M?E>a6[b5]:E<aD[aY]))V;hR M,l1;A(dB(ai)&&iQ){lF;lv(bH;X e5=!jj;B eW=350,dy=gz>=f(3,J/25)?600:900,jJ=960,nm=jJ+(e4>0.65?240:(e4>0.35?80:0));B se=nm+(e5&&!dN?330:0);T g8=dI;B fJ=q(jD);
t mL=bQ){V pp);};t nz=bo D,B&x,B&w){x=aF;w=aA;A(cP&&ew){a8(a,bE[D])x=f(x,ch+1);lA w=h(w,ch-1 bH;aO dv=e5?h9(P,d2(dI),44):aO{};aB(aQ C=0;;++C y!kp)++ks;A(aU&&aq<=a7)aV s aU&&(C&63)==0){lW+=aq>a7;++hf n(C&4095)==0){H ex=ad();A(ex>=k)aV;
H cC=(ex-cR)/lN s kp&&ks>=16384 y cC<0.08&&n1<ks*0.06&&f6<0.04){f6=h(0.04,f6*1.65);gO=log(kS/f6)cA kp=p;ks=n1=0;}f5=f6*exp(gO*cC)s aU&&hf>0){H h6=lW/hf;lW=aM hf=0;A(cC>0.88?(h6>0.0||aq>a7):h6>0.3)hl=h(1e6,hl*(cC>0.88?1.6:1.25));dD h6<0.08&&aq>=bl(0.97))hl=f(0.25,hl*0.85);
kg=g7(hO n e5&&(C&16383)==0)dv=h9(P,d2(dI),44)s aU&&(C&65535)==0&&llabs(dI-g8)>f(5000LL,(es+g8)/25)){g8=dI;ho(d2(dI)bH B Q=bW(se);A(Q<eW)cj=mL(),D=aY,di,E;nz(D,di);A(x>=w)z;A(e5&&hS<88&&(gm||iW){A nE[D]){E=kN(D)cl<F)++E cA{E=gQ(D)cl>F)--E n E<x||E>w)E=bG di)cA{
B g=bW(2)?J:bZ f(8,fe/2));E=bG f(x,F-g),h(w,F+g));}iG(F,F,E)c1 Q<dy)cj,M,E=-1,d=hS,K=q(dv)s ae&&!aU&&d>=48){B aC=bG 2,bZ 4<<bW(4))),N=df-aC+1);iG(N,bG N,N+aC-2),N+aC-1);z c1 e5&&K&&d<28){B G=dv[bW(h(K,18))],Y=be s cM[Y])z;br gQ(Y);A(N>G+1){F=G+1;M=N-1 c1 N<G){
B Z=K>=2&&!bW(2)?dv[bW(K)]:bG N,G-1);F=N;M=(Z>=N&&Z<G)?Z:bG N,G-1);E=G cA z c1 K>=3&&d<60){B m=hS<70?h(K,18):K,Y=dv[bW(m)],a2=dv[bW(m)];A(Y==a2)z;A(Y>a2)bV(Y,a2);F=Y+1;M=a2 cA{B Y=hS,m=bG 2,f(2,h(J-1,Y<45?5:(Y<78?20:f(2,J/3)))));F=df-m+1);M=F+m-1;}
B D=aY,O=b5 cl<1 y e5&&hS<88&&(gm||cM[O])){A nE[O]){br kN(D);E=N>M?N:N+1 cA{br gQ(O);E=N<F?N:N-1;cT E=(K&&!bW(2))?dv[bW(K)]:bG aF,ej);}iG(F,M,E)c1 Q<jJ)cj=mL(),D=aY,di;nz(D,di);A(x>=w)z;B M=(!bW(5)&&F<w)?F+1:((e5&&hS<72&&(gm||iW)?(nE[D])?kN(D)+1:gQ(D)-1):bG di));
A(M<x||M>w||M==F)z;A(F>M)bV(d0;A(M>a6[aY]||F<aD[b5])z;T ai;lO(P,ef;A(dB(ai)&&P.ln(d0){P.la(ef;lv(bH dD Q<nm)cj=mL();A(F>=J)z;B m=bZ a6[aY]);A(m<=F)z;B M=(e5&&e4>0.45&&hS<70&&F>1&&cM[cw])?gQ(cw):bG F+1,bW(2)?h(m,F+f(4,h(60,fe))):m);A(M<=F||M>m||F<aD[b5])z;
T ai;nZ(P,ef;A(dB(ai)&&P.kc(d0){P.oH(ef;lv();cT{B Y=df-1)s cM[S[Y]])z;B a2=gQ(S[Y])-1;A(a2==Y||!a2||!cM[S[a2]])z;B bD=gQ(S[a2])-1;A(Y<a2 y bD>a2)iG(Y+1,a2,bD);dD bD<Y)iG(bD+1,Y,a2)c1 a2<bD&&bD<Y)iG(a2+1,bD,Y);
aT aU y aq>aX)P.fW(cn)c1 aR&&dw>=bl(0.94))ev=cs(0.5*ev+0.5*hl,ab 200.0);dK ev*=0.5;aa rT(bY bi,dr&aG){e7)V;hp(P,p,er(k,0.14),p);e7)V;jB(P,p,er(k,0.14),aG,p);e7)V;mW(P,k,aG,bh bh p);e7){eC V n ad()<k)hp(P,p,k,p);aa rK(bY,dr&aG,B mB y J<8||mB<=0)V;A(ae&&e4>0.5&&J>=16&&bW(3)!=0){
B eR=bG 2,J/3),bx=bG eR+2,2*J/3),oX=bG bx+2,J-2);b6 a9 aJ;l6;B Z=1;eN(G,eR)lH aP(G,oX+1,J)lH aP(G,bx+1,oX)lH aP(G,eR+1,bx)lH T dQ,dU,b8 g6;d7(a9,dQ,dU,b8,a5);A(a5&&b8<=bl(1.04)){P.fW(a9);eC V;}}B lZ=0,fJ=q(jD);T p8=bl(1.04);eb mB*14&&lZ<mB ek{T ai s dN&&!bW(2)){
B io=bG 1,h(f(1,J/6),30)),F=df-io+1),M=F+io-1,E=bG aD[P.aY],a6[P.b5])cl>=F&&E<=M)z;hR M,E,ed);A(iQ){jm(P,ed,ai);A(aq+bJ<=p8){lF;eC++lZ;}cT cj=pp-1);B D=P.aY,w=bZ aA);A(cP)lA A(P.ch-1<w)w=P.ch-1;A(F>=J||fF[D]||w<=F)z;B M=bG F+1,w);A(fF[P.b5])z;A(P.ln(d0){lO(P,ef;
A(aq+bJ<=p8){P.la(ef;eC++lZ;}}}}aa hm(bR S){ag char cG[1<<16];char*N=cG;cv{A(G>1)*N++ =' ';B O=be+1,ik=0;char e[8];bU(O){e[ik++]=(char)('0'+O%10);O/=10;}bU(ik)*N++ =e[--ik];}*N++ ='\n';fwrite(cG,1,(size_t)(N-cG),stdout);}dA go{h1 S;nI a5=i,fC=i;bf av=-1;B cc=0;
};dA o8{H f8,qs;};dA o7{H f8;bR rz;};H nY hW,B,bT*N){B Q=*(bR)N;V Q==0?-(H)aA*1e6-gk:Q==1?(H)aF*1e6+gk:Q==2?-(H)gk:Q==3?(H)gk:Q==4?-(H)h0[D]:(H)h0[D];}H qQ hW cC,B G,bT*N){v t&E=*(v o8*)N;V(cC<J?af(cC,D,E.f8)cf)-E.qs*0.002*h0[D]/J+(aA-G<5?1e-4/f(1,aA-G+1)cf);
}H qy hW cC,B,bT*N){v t&E=*(v o7*)N;V((cC<J&&E.rz[cC]==D)?10.0 cf)+(cC<J?af(cC,D,E.f8)cf)-0.0004*(aj?(H)h0[D]:0.5*(aF+aA))/J;}H qR hW,B,bT*N){V-h0[D]+((dr*)N)->kQ()*100.0;aa lL(fu,bR F,B cc){go K;cO(K.S bA,F);K.cc=cc;d7(K.S bA,lG,K.a5)s K.a5)V;K.fC=K.dG;A(K.fC){
K.av=e0(lG);kt(K.S bA,lG);}aE.a0(cd(K))bP X qr(v go&F,v go&M){V F.fC!=M.fC?F.fC>M.fC:(F.fC?F.av>M.av:F.E<M.E);aa m9(fu){bv(C,1,q(aE)){go G=cd(aE ax;B W=C;bU(W>0&&qr(G,aE[W-1])){aE[W]=cd(aE[W-1]);--W;}aE[W]=cd(G);}aa ot(fu,bR a9,eA k,B cc,B fj,X rf){hP d7(a9,g3;
A(a5){gc,cc);V;}b6 an aJ,bL[o],d8[o];A(cP){H b1=aj?(rf?a4*3.0:a4):aM b(g,2){cO(an,a9);cv bL[an[G]]=G;B K=g?-1:1;bO aW de[g?J-1-C:C],Q=g?J+1:0,N=bL[D];a8(a,(g?bS[D]:bE[D]))Q=g?h(Q,bL[a]):f(Q,bL[a]);A(g?(N>Q):(N<Q)){B M=Q,d=g?f(1,aF):bZ aA);H as cg;T hq=0,eT=0 bp Z=N+K;
g?(Z>=d):(Z<=d);Z+=K){B a=an[Z];hq+=at[a];eT+=b7[a];A(g?(Z<=Q):(Z>=Q)){B Y=g?an[Z-1]:a,a2=g?a:an[Z+1];T bJ=g?(aZ*eT-al*hq):(al*hq-aZ*eT);H by=af(Y,D,c)+af(D,a2,c)-af(Y,a2,c)-b1*bJ;A(by>as){as=by;M=Z;}}}aB(B G=N;G!=M;G+=K){an[G]=an[G+K];bL[an[G]]=G;}an[M]=D;
bL[D]=M;}}d7(an,g3;A(a5 y E>a7&&aj)ju(an);lL(aE,an,cc)fV fj>0){fill(d8,d8+J,-1);bv(G,1,J)A(!dT[a9[G]][a9 bX])d8[a9[G]]=a9 bX;o7 hz{c,d8};A(jI(an,p,qy,&hz,fj,k))lL(aE,an,cc bH bk T mU(fu,v aO&fb,H c,B cc bi,cX*rG fP,cX*rH fP)hQ>=k)V-1;aO kL s lj(fb,c,ab kL,k,-1,-1,rG,rH))V-1;
T j=0;ce+1<J;++C)j+=bd[kL am[kL[dH];b6 a9 aJ;l6;bO a9[dH=kL[C];A(ae){lg(a9);gc,cc);A(e4>0.7){gS(a9+1,a9+J+1);lg(a9);gc,cc+100);cT ot(aE,a9,c,k,cc,40,i);V j;aa qG(fu,v cr&i5,eA k,B cc,H fo)hQ>=k)V;b6 a9 aJ;l6;br 1;g2 j:i5){aO K;B l=N>1?a9[N-1]:-1;
A(q(j)<=1||!lj(j,c,fo,K,k,l,-1))K=j;a8(D,K)a9[N++]=D n N==J+1)ot(aE,a9,c,k,cc,(!ew||!cP)?32:0,p);aa oa(fu,eA k,v cX&c8,v cX&cu){X ox=(q(c8)>=J&&q(cu)>=J);ag X h6[o];B mx g4{h6[C]=((b7[C]*n3+at[C]*ij)*a4<0.02);mx+=h6[C];}cX oK=c8,ng=cu;
t jv=bQ cr gs,H b1,B cc,H fo,X r8=i y!ox||gs bM<2 ji)V;b6 hx[o];T d4[32],cY[32],c2[32],eT[32];H qF[32],i7[32],e1[32],hD[32]bp bu=0;bu<4 cz bu){B bw=q(gs);A(bw<2||bw>32)aV;b(E,bw){d4[E]=cY[E]=0;a8(D,gs[E]){hx[D]=E;d4[E]+=aZ;cY[E]+=al;}}c2[0]=eT[bw-1]=0;
bv(E,1,bw)c2[E]=c2[E-1]+d4[E-1];fI(E,bw-2,0)eT[E]=eT[E+1]+cY[E+1];X k2=(bu==0&&mx>0&&mx<J/2);cr pF(bw);B ba=0;ap{b(E,bw)hc=i7[E]=e1[E]=hD[E]cg;b(O,J)A(O!=D&&(!k2||!h6[O])){B E=hx[O];H h4=af(O,D,c)+oK[O],kz=lI+ng[O];A(h4>hc){i7[E]=hc;hc=h4 c1 h4>i7[E])i7[E]=h4;
A(kz>e1[E]){hD[E]=e1[E];e1[E]=kz c1 kz>hD[E])hD[E]=kz;}B aX=hx[D];H as cg;b(E,bw)A(hc>-1e29){T rD=d4[E]-(hx[D]==E?aZ:0),S=cY[E]-(hx[D]==E?al:0);H qg=(r8&&i7[E]>-1e29)?(0.5*(hc+i7[E]+e1[E]+hD[E])):(hc+e1[E]);H by=qg-b1*a4*(al*(c2[E]+(rD>>1))+aZ*(eT[E]+(S>>1)));
A(by>as){as=by;aX=E;}}ba+=(aX!=hx[D]);pF[aX]fR}gs ah aB(t&j:pF)A(!j c9)gs.a0(cd(j))s ba)aV n gs bM>=2)hX gs,c,k,cc,fo);};cr a3;ce<J;){B W=C+1;bU(W<J&&at[bb am*b7[bb c0==at[bb c0*b7[bb am)++W;a3 .bn(bb+C,bb+W);C=W n a3 bM>=2&&a3 bM<=32){hX a3,c,k,31,dh;A(a3 bM<=16 y ox aL){
B K=J+1;cX Q(K*K,dh,nt,nu;aO d;bO{Q[C*K+C]=1e18;b(W,J)A(C!=W)Q[W*K+C]=-af(C,W,c);}Q[J*K+J]=1e18;A(p0(K,K,Q,d,k,&nt,&nu))bO{oK[C]=0.5*(c8[C]+nu ax;ng[C]=0.5*(cu[C]+nt ax;}}jv(a3,bh 30,ab i);jv(a3,bh 130,ab p bH aB(B au:{2,3,4,6,8,12,16})A(au*3<=J aL){cr c7;
b(C,au)c7 .bn(bb+C*J/au,bb+(C+1)*J/au);hX c7,c,k,32+au,0.25);A(au<=3 aL)hX c7,c,k,160+au,1.8);A((au==2&&ig<bl(0.75))||(au>=3&&au<=8)){jv(c7,bh 140+au,0.35,i);A(au<=6)jv(c7,2.2,150+au,0.6,i)n au==8)aB(B a1=0;a1<3 cz a1){H dZ=(a1==0?0.005:(a1==1?0.02:0.06))*a7;
cr gE;ce<J;){aO j;T nf=0,ow=0,j6=0;bU(C<J)aW bb[C];T gB=aZ*ow-al*nf s j c9&&j6+gB>dZ)aV;j6+=gB;nf+=aZ;ow+=al;j fR++C;}gE.a0(cd(j))n gE bM>=2&&gE bM<=40)hX gE,c,k,170+a1,0.4 bH aa rL(fu,H&c bi){aO fb(J);iota(dX(fb),0);cX c8,cu,kq,kr;T h7=mU(aE,fb,c,20,k,&c8,&cu);
A(h7>=0&&c*(es+h7)<0.94 aL){H x=c,w=h(c*25.0,d2(h7));bf c5=aR?cN:-1.0L;ce<(ae?7:4)&&w>x*(ae?1.015:1.05)aL;++C){H Q=iP;T j=mU(aE,fb,Q,29,k,&kq,&kr);A(j<0)aV;(Q*gh)<1.0?x:w)=Q eK&&cN>c5){c5=cN;c8=kq;cu=kr;}}c=iP;A(ae aL&&mU(aE,fb,c,29,k,&kq,&kr)>=0){c8=cd(kq);
cu=cd(kr);aT ae&&aj&&J>=20)oa(aE,c,k,c8,cu)s ae aL){t il=bQ v cr&i5,B km y i5 bM<2 ji)V;br 1,b2=0;g2 j:i5){B K=q(j),w=N+K-1;b2=f(b2,K);a8(D,j)A(aF>w||aA<N)V;N=w+1 n N!=J+1||b2<4)V;hX i5,c,k,km,aj?0.25 cf);A(aj&&b2>=24 aL){cr a3;X b4=i;g2 j:i5){B K=q(j);X mf=(K>=24);
A(mf&&cP){ay g{};a8(D,j)g.hE(g5 cJ;a8(D,j)A(g fz){mf=i;aV;aT!mf){a3 .a0(j);z;}b4=p;t F=j;f0(F bA,F bA+K,ia);a3 .bn(F fQ,F fQ+K/2);a3 .bn(F fQ+K/2,F g1 n b4)hX a3,c,k,km+2,0.35 bH;B oy=0 s ew){b6 f9 aJ,fA aJ;ds(f9,0,fS iL;ds(fA,0,fS iL;bO{++f9[aD am;++fA[a6 am;
}cv{f9[G]+=f9 bg;fA[G]+=fA bg;}cr jR;B eS=0;cv A(f9[G]==G&&fA[G]==G){aO M;bO A(aD[C]>eS&&a6[C]<=G)M.a0(C);jR.a0(cd(M));eS=G n jR bM>=2&&jR bM<=40){oy=q(jR);il(jR,50);aT cP aL){B Q=*max_element(gI,gI+J);A(Q>=1&&Q<=30&&Q+1!=oy){cr fm(Q+1);bO fm[gI am.a0(C);
il(fm,56);aT aj&&J>=20&&jE<=J&&ew&&!ca aL)oa(aE,c,er(k,0.22),c8,cu bH X iE(bR hF,bR iB,H c);bk bT rM(fu,H c,X bu,dr&aG){b6 a9 aJ,eV aJ;H k=ci*0.56,eP<=64?h(0.95,cU*0.25):h(1.32,cU*0.34));X qx=(!ae&&(bu||(aj&&eP<=64)))||(ae&&bu&&aj);A(qx aL){H cn=aR?ee:c,ml=0.02;
nI kw=i;B qn=f(512,96000000/f(1,J*36));t hg=bQ H ga,H b1,B qm,X hA,B r6,H rs,B qh,X gC,B*pK fP)hQ>=k r X D=i;H o2=aM A(!lU(ga,2.0e-6,b1,h(qm,qn),hA,a9,aw,k,&D,rs,qh,gC,&o2)r ml=f(0.008,o2)cl>a7&&aj){ju(a9)g6;d7(a9,g3;}gc,r6);kw=D;A(pK)cO(pK,a9);aH};A(eP<=64){
B gu=cs(450000/f(1,J*f(8,eP)),220,900);H mq=(bu&&aj)?0.5 cf,mv=aj?a4:aM B jG=bu?2:0;t kW=bQ H F){V bu?F:aM};X ey=hg(kW(cn),mv,gu,p,70,mq,bu?1:0,i,eV);H gy=ml eK)cn=ee;B fg=gu s kw aL){fg=cs((B)(gu*((hZ)*0.45/gy)),gu+120,eP<=40?18000:4000);
ey=hg(kW(cn),mv,fg,p,71,mq,jG,i,eV)||ey eK)cn=ee n ey&&kw&&dG aL){H kX=d2(j);X rg=(a7==eY);ce<(bu?3:1)aL;++C y!hg(kW(kX),a4,f(3000,fg),rg,73+C,ab 0,i)||!kw||E>a7)aV s bu){hn=p;bq H cL=d2(j);A(g9(cL-kX)<=kX*1e-7){hn=p;bq kX=cL;aT!hn aL){
B ll=cs((B)(gu*((hZ)*0.85/gy)),220,h(fg,2400));A(hg(kW(cn),mv,ll,p,72,mq,jG,p)&&ey)iE(eV,a9,cn);A(aj&&bu aL){gn a4*3.0,h(1100,gu*2),p,76,bh 2,i)eK&&dw>=bl(0.96)aL)gn a4*10.0,h(900,gu*2),p,77,bh 2,i);}cT{H qS=k;k=er(k,0.52);X p9=!ae&&hg(c,ab 1400,p,78,ab-1,i);
k=qS;B gt=ae?180:(ca?320:(eP<=120?640:380));H rO=m4>bl(0.95)?5.0:(m4>bl(0.85)?2.0:1.0);H kE=aj?(ca?a4*rO:a4)cf,rr=aj?(ca?(fh==fc?0.50 cf):0.75):aM bf cQ=aR?cN:-1.0L;X ey=gn kE,gt,p,70,rr,ca?0:1,i,eV);H gy=ml;T p7=E;
X rm=ey&&cQ>0.0L&&(ae?(E>a7||e0(aw)<cQ*0.992L):((!ca||p9)&&dG&&e0(aw)<cQ*0.975L))eK)cn=ee s rm aL){H d=hZ;B nX=(B)(gt*(d*0.45/gy)),it=(B)(gt*(d*0.80/gy)),fg=gt,jG=ca?0:2;H pE=ca?((!ey||p7>a7)?kE*1.8:f(a4,kE*(p7<bl(0.995)?0.65:0.80))):kE;
H pD=aj?(ca?(fh==fc?0.75 cf):1.0):aM A(nX>=gt+60||(ca&&it>=220)){fg=cs(nX,h(it,ca?220:gt+60),h(it,ca?1400:2200));ey=gn pE,fg,p,71,pD,jG,i,eV)||ey eK)cn=ee;}H gR=hZ;A(gR>=gy*0.40){B ll=cs((B)(gt*(gR*0.85/gy)),180,h(fg,ca?1100:1600));
A(gn pE,ll,p,72,pD,jG,p)&&ey)iE(eV,a9,cn)n aj&&!ca&&aR&&dw>=bl(0.96)aL)gn a4*3.5,h(1000,fg),p,76,bh 2,i);A(dN&&aR&&aj&&!p9){k=ci*0.64,1.05)g6=gn 2*a4,800,p,79,bh 2,p,eV);A(gn 2*a4,720,p,79,bh 2,i)&&a5)iE(eV,a9,cn bH aT aE c9){go K;K.S[0]=K.S[J+1]=J;bO K.S[dH=de[C];
d7(K.S bA,lG,K.a5);aE.a0(cd(K));}m9(aE)s aR){od(p,ci*0.52,0.15));lo();A(cP)ns(ci*0.56,0.12));H fr=ci*0.62,0.22)bp Z=0;Z<3 cx<fr;++Z){B Q=Z==0?4:(Z==1?2:5);A(jI(a9,Z<2,nY,&Q,128,fr))gc,80+Z);}m9(aE)bp d=0;!aR cx<cU*0.90;++d){B i8=h(d,q(aE)-1);
lJ aE[i8].S bA)s aE[i8].a5)pQ(P,ci*0.94,0.6),aG);dK{rT(P,ci*0.90,0.45),aG);e7&&f4(P.S))aV;A(d>=2&&!aR)pQ(P,ci*0.94,0.6),aG)n d>=6&&!aR cx<cU*0.88&&jI(a9,p,qR,&aG,32,ci*0.90,0.08))){gc,85+d);m9(aE)fV aR&&aj&&dw>=bl(0.988)){H as=ab i2=i3(fX,lf,0);g2 aK:aE)A(!aK.fC&&aK.a5&&aK.E>dw){
H nv=(aK.E-dw)*a4,i1=i3(aK.j,aK.l,0)-i2;A(nv>1e-4&&i1>dh as=f(as,i1/nv);}ev=cs(as-bh ab 40.0);A(dw>=bl(0.995))ev=f(ev,3.0);}bC iE(bR hF,bR iB,H c){b6 gH aJ,md[o][2],f1[o][2],a9 aJ;ag T c7[o][2],dR[o][2],aX[o][2];ag int8_t oZ[o][2],b0[o];B Q=0,g=0;gH[0]=0;
aQ pg=0,ph=0,hs=0,oO=0;cv{pg^=l0[hF[G]];ph^=l0[iB[G]];hs+=nA[hF[G]];oO+=nA[iB[G]];A(pg==ph&&hs==oO)gH[++Q]=G n Q<2 r T pd=hu;b(C,Q){B x=gH[C]+1,w=gH[dH;aP(G,x,w)A(hF[G]!=iB[G]){++g;bq b(E,2){bR Z=E?iB:hF;T Y=pd,aK=0,j=0,l=0;aP(G,x,w)aW Z[G];aK+=al*Y+hv[D]*aZ;
Y+=aZ;A(G<w){j+=bd[D][Z bX];l+=bs[D][Z bX];}}c7[eB=j;dR[eB=l;aX[eB=aK;md[eB=Z[x];f1[eB=Z[w];}aP(G,x,w)pd+=at[hF[G]]n g<2 r l6;X dJ=i;bf c5=aR?cN:-1.0L;t mP=bQ H b1,T&c3,X&e2)->X{t ii=bo C,B E){V c*c7[eB hb dR[eB-b1*aX[eB;};H ao[2]={ii(0,0),ii(0,1)};bv(C,1,Q){
H b3[2];b(E,2){H jU=ao[0]+af(f1[C-1][0],md[eB,c),jV=ao[1]+af(f1[C-1][1],md[eB,c);oZ[eB=jV>jU;b3[E]=f(jU,jV)+ii(C,E);}ao[0]=b3[0];ao[1]=b3[1];}B E=ao[1]>ao[0],dq=0;fI(C,Q-1,0){b0[C]=(int8_t)E;dq|=1<<E;A(C)E=oZ[eB n dq!=3){c3=0;e2=i;e8}
b(C,Q)iA(a9+gH[C]+1,(b0[C]?iB:hF)+gH[C]+1,fS*(gH[dH-gH ax);T j,l g6;d7(a9,j,l,c3,a5);e2=a5&&c3<=a7;A(e2){kt(a9,j,l,c3);bf N=e0(j,l,c3);A(N>c5){c5=N;bz;}}V a5;};T c3=0;X e2=i;A(mP(a4,c3,e2)&&!e2&&c3>a7){H x=a4,w=a4*2.5 bp K=0;K<10&&!e2;++K){mP(w,c3,e2)s e2){
x=w;w*=3.0;aT e2)b(K,6){H hC=iP;mP(hC,c3,e2);(e2?w:x)=hC;}}V dJ;aa rS(B kK bi){h1 os=lK,fq,di,on;B om=kK<2?13:22;X j7=kK&1;cv aW os[G];on[D]=j7?J+1-G:G;x[D]=aF;w[D]=aA;aF=f(aF,G-om);aA=h(aA,G+om);}T aw;H ga=ee;
H b1=j7&&dw>bl(0.99)?h(lp(),5*a4):a4 g6=lU(ga,2e-6,b1,kK<2?480:300,i,fq bA,aw,k,nullptr,ab 0,j7,nullptr,on bA,hM*(kK<2?0.12:0.23));ap{aF=x[D];aA=w[D]n a5)iE(fq bA,os bA,ga);aa rN(fu,H c,X bu,dr&aG y kP)fh=dP;dD bu&&aR&&fh==dP cx<cU*0.65)oc(ci*0.68,0.065));
A(bu)ho(aR?ee:c);B dY=(!aE c9&&aE[0].fC)?aE[0].cc:0;bj<h1>gV eK)gV.a0(lK);g2 aK:aE y!aK.fC&&aR)z g6=p;g2 K:gV){B g=0;cv g+=(K[G]!=aK.be);A(g<f(4,J/10)){a5=i;aV;aT a5){gV.a0(aK.S);A(gV bM>=4)aV;aT gV c9)gV.a0(aE[0].S);bj<pair<bf,h1>>bm;t jw=bQ v bY y aq>a7)V;
H F=d2(dI);g2 l:bm)iE(P.S,l.eo bA,F);bf av=e0(hO;B hC=f(6,J/15),f9=-1,d5=J+1,fL=-1;b(C,q(bm)){B g=0;cv g+=(bm[fO[G]!=dE);A(g<d5){d5=g;f9=C n fL<0||bm[C].dO<bm[fL].dO)fL=C;}t dq=bQ){h1 Y;cO(Y bA,P.S);V make_pair(av,Y);};
A(d5<hC y f9>=0&&av>bm[f9].dO+1e-12L)bm[f9]=dq()c1 q(bm)<6)bm.a0(dq());dD fL>=0&&av>bm[fL].dO+1e-12L)bm[fL]=dq();};H k=ci*0.54,0.24);ce<q(gV)aL;++C){H K=er(k,C?0.045:0.12);lJ gV[C]bA);e7){hp(P,i,ad()+(K-ad())*0.55,i);jB(P,i,K,aG,i);jw(P);aT aR&&bu)ho(ee);
X lb=((dY>=20&&dY<60)||(dY>=120&&dY<180))&&ae&&!aj&&e4<=0.70;X mY=(eY>=bl(0.997))||(gz>J/2)eK&&((!lb&&!dN&&!mY)||e4>0.65)cx<cU*0.72){X aC=(e4>0.65);H D=aC?h(1.57,(cU-ad())*0.75):h(2.38,(cU-ad())*0.81);A(D>0.04){lJ d1);mW(P,ad()+D,aG,aC?0.65:0.55,aC?0.15:1.5);
A(aq>a7&&aq<=bl(1.04)){ju(P.S);P.mQ();}e7 cx<cU-0.05){hp(P,i,ci-0.04,0.08),i);jw(P)n bu)ho(ee bH H oT=(lb||mY)?0.06:(dN?0.16:0.22),cb=(lb||mY)?0.12:(dN?0.28:0.45);k=cU-0.01;iY ac;hY aR?d1:aE[0].S bA);T fm=fX;bf kB=cN;B a3=0,e3=0;H n6[]={0.25,0.25,0.25};B ik[]={
0,0,0};bU(ad()<k){++e3;A(bu&&aR&&J>=40 cx+0.14<k y!ae&&eP>25&&e3%4==2&&e3<16)rS(e3/4,er(k,0.26));A(fe>=50&&e3%5==1&&e3<18&&(ae||e3>1)){hY d1);qc{ac,ee,er(k,0.065)}.rW(bH H gM=hZ;A(gM<0.012)aV;H K=h(0.24,gM),ic=ad()+K;A(a3>=2&&e3%3==2&&bm bM>=2){aO j;
b(C,q(bm))A(!aR||bm[C].dO>=cN*0.985L)j.a0(C);A(j bM>=2)hY bm[j[bW(q(j))]].eo bA);dD aR)hY d1)c1 aR)hY d1);B G=(e3-1)%3,bL=ik[G]+(a3>=3?h(10,a3):0);A(bL>0&&e3>1)rK(ac,aG,h(bL,f(4,h(20,J/8))));H h5=(a3>=3&&e3%3==0)?f(cb,0.42):cb;bf fr=cN;A(h5>0.04)mW(ac,ad()+K*h5,aG,n6[G],0.25);
X pM=aR&&cN>fr+1e-12L;fr=cN;A(ac.dj>a7&&ac.dj<=bl(1.04)){ju(ac.S);ac.mQ()n ac.dj<=a7 cx<ic){hp(ac,i,ad()+(ic-ad())*0.50,a3>=2||e3==1);jB(ac,i,ic,aG,p);jw(ac)c1 aR cx<ic){hY d1);jB(ac,i,ic,aG,p);jw(ac);}X h4=aR&&cN>fr+1e-12L;A(pM||(h5>=0.12&&h4&&bL>0))cb=h(0.65,cb*1.25+0.06);
dD h5>0.04)cb=f(oT,cb*0.78);A(h4&&!pM&&!bL)cb=f(oT,cb*0.88)eK&&cN>kB+1e-12L){kB=cN;a3=0;A(bu&&llabs(fX-fm)>f(2000LL,(es+fm)/50)){fm=fX;ho(ee);cT{++a3 eK aL){hY d1);hp(ac,i,er(k,0.05),a3%2==0);jB(ac,i,er(k,0.06),aG,p);A(cN>kB+1e-12L){kB=cN;a3=0;aT a3>=8)a3=0;
}}b6 a9 aJ;A(ae&&aR){cO(a9,d1);lg(a9);f4(a9)n aR){hP A(!d7(d1,g3){aR=i;g2 aK:aE)A(f4(aK.S bA))bq}}}B main(){using namespace rb;oA=ly::now();ag qb jl;J=(B)eg;A(J<=0)V 0;hu=eg;a7=eg;hd=(J+63)>>6;a4=1.0/a7;bO{oC[C]=jl.ms();at[C]=eg;b7[C]=eg;hv[C]=eg;es+=oC[C];
lx+=b7[C]*hu+hv[C]*at[C];n3+=at[C];ij+=b7[C];}m1=es+100000LL*(J-1);bO b(W,J)bd[e9=jl.ms();bO b(W,J)bs[e9=(fE)jl.ms();jE=(B)eg;mH.hH(jE);b(C,jE)aW(B)eg-1,O=(B)eg-1;mH[C]={D,O};bS[je;bE[O]fR}bO{mF[C]=aD[C]=(B)eg;mG[C]=a6[C]=(B)eg n J==1){B N[3]={1,0,1};hm(N);
V 0 n J==2){B eR[4]={2,0,1,2},bx[4]={2,1,0,2};f4(eR);f4(bx);hm(aR?d1:eR);V 0;}dr aG(0x2291A20261217ULL^(aQ)(J*1000003+jE)^(aQ)a7);bO{l0[C]=aG.iH();nA[C]=aG.iH();}iota(bb,bb+J,0);f0(bb,bb+J,ia);T mR=0;{T hz=hu,oo=hu;ig g4 aW bb[C],O=bb[J-1-C];gk=C;ig+=al*hz+hv[D]*aZ;
hz+=aZ;mR+=gl*oo+hv[O]*g0;oo+=g0;}}aj=((mR-ig)*a4>0.002)||(mR>a7);od(i,h(cU*0.08,0.25));lo();T pV g4 pV+=a6[C]-aD[C]+1;fe=(B)(pV/J);mh=(fe<=f(12,J/5));eP=0;cv{B E g4 A(aD[C]<=G&&a6[C]>=G)++E;eP=f(eP,E);}ew=p;ce<J&&ew;++C)A(mF[C]>1||mG[C]<J)ew=i;ae=!cP&&ew;
H p3=1.0/f(bh(H)(es+50000LL*(J-1)));{H d9=0,dc=0,oP=0,eu=1e30,b2 cg;B da=0,kj=J>200?2:1;ce<J;C+=kj)aB(B W=C+1;W<J;W+=kj){H F=af(C,W,p3),M=af(W,C,p3);d9+=F+M;dc+=F*F+M*M;oP+=g9(F-M);eu=h({eu,F,M});b2=f({b2,F,M});da+=2 n da){H Q=d9/da,k1=hh(f(ab dc/da-Q*Q));
jW=k1>1e-12?k1:(b2-eu);e4=k1>1e-12?cs(1.0-(oP/(da/2))/(1.5*k1),ab 1.0):aM}}X fB=(jW>1e-12)s fB){ce<J&&!fB;++C)b(W,J)A(C!=W&&(bd[e9||bs[e9)){fB=p;aV;aT J<=18||eP<=14){r2(qY,h(cU*0.50,1.5))eK&&hn){hm(d1);V 0;aT cP)ns(ci*0.20,0.35));dK bO h0[C]=hj[C];bj<go>aE;
B a9 aJ;H k=ci*0.22,0.30);iA(hi,cP?de bA:bb,fS*J);T aX=1LL<<62;b(C,6)A((C<4||cP)&&(C<2||ad()<k)&&jI(a9,!(C&1),nY,&C,C<2?0:64,k)){gc,C+1)s aE c9&&aE.back().E<aX){aX=aE.back().E;iA(hi,a9+1,fS*J);aT!ae&&aj)nk();A(fB)qq();T gP g4{k9 Q=0;b(W,J)A(!dT[e9)Q=f(Q,bd[e9);
gP+=Q;}H c=d2(gP);A(fB){ho(c);H qt[]={ab 0.25,bh 4.0,16.0};ce<(aj?5:2)cx<cU*0.22;++C){o8 E{c,qt[C]};A(jI(a9,p,qQ,&E,32,cU*0.25))gc,10+C);aT!fB&&aR&&dw<=eY){hm(d1);V 0;}k=ci*0.30,0.50);A(fB aL)rL(aE,c,k);A(fB cx<cU*0.40)oc(ci*0.45,0.065));rM(aE,c,fB,aG)eK&&hn){
hm(d1);V 0;}rN(aE,c,fB,aG);hm(aR?d1:aE[0].S bA);V 0;}
