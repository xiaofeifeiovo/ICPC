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
#define i max
#define v const
#define t auto
#define bn else
#define bM void
#define z push_back
#define aq static
#define aL break
#define ey continue
#define dV inline
#define pn data
#define nL clear
#define iN long
#define bs vector
#define dX second
#define b4 emplace_back
#define pq size
#define bO while
#define bW swap
#define g0 sizeof
#define nN begin
#define pp empty
#define cZ first
#define f3 reserve
#define pr move
#define d0 clamp
#define dh memset
#define dL struct
#define eS fabs
#define eE sort
#define f6 int16_t
#define fj fill
#define gO __builtin_popcountll
#define gH resize
#define gI reverse
#define hu memcpy
#define id nth_element
#define iV uint8_t
#define jW __builtin_ctz
#define jX __builtin_ctzll
#define kM constexpr
#define d(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define aD(i,v) for(int i:v)
#define dx(i,n) for(int i=1;i<=(n);++i)
#define br(i,a,b) for(int i=(a);i<(b);++i)
#define cx(v) v.begin(),v.end()
#define eZ(i,a,b) for(int i=(a);i>=(b);--i)
#define al bK,cS,bL
#define bH &&b2()<l
#define dp &&b2()
#define en Z,a1,bo
#define cO C F,C N
#define aT Y,k,D
#define am }bU bM
#define q )T h;
#define at d(B,J)
#define eG T h;
#define dO b=dG(P.ex);
#define ad ap[E]
#define cp aA(C B=0;B
#define ar P.dv
#define au ay[E]
#define a7 [p+2]
#define bI d(E,J)
#define bj X[G]
#define iB P.X[G
#define bE .pn()
#define aH a6[E]
#define aU .nL();
#define b9 aF.po(
#define fP ;Z;Z&=Z-1)
#define aM aB[E]
#define bi }bU W
#define co std::pr
#define em aA(C e=0;e<
#define ft d(c,hR)aA(aO
#define aN {C E=
#define ak aF.nM
#define gV P.ex,P.dW,ar
#define km v C*X=P.X,*bN=P.bN;W fZ=h
#define ab X[F]
#define bX }bn A(
#define d7 dx(G,J)
#define eF A(ar<=a8
#define hD S bK,S cS,S bL
#define ah [p+1]
#define d8 ;}dV bM
#define bR ;}dV
#define d9 X[F-1]
#define gW S Y,S k,S D
#define fO aR(G,F,N)
#define bS .c[c]
#define bt [&](C
#define kn D,en);S al;jS(P,en,al)
#define m ;}A(
#define aJ }}A(
#define ko H l,e1&aF,W cV){W fZ=h
#define dN X[N+1]
#define fs bs<gh>&aE
#define bD .pq()
#define ek {C M=bN
#define b7 X[N]
#define b8 iO&P
#define kl bV,b3))T n;A(b3
#define dn b9 1,J
#define n3 S aT;W a2;dg(aX,aT,a2);A(!a2
#define el F,N,al)
#define av aq C
#define es eQ.ps()
#define cc bN[c]
#define n8 E]bS;Q;Q&=Q-1){C O=gj(c,Q)
#define ku aA(C F=1;F<J bH;++F)
#define n9 (fM&&ak(100)<72&&(cu[E]||c1
#define fS *(J+2))
#define dS B].dX
#define nA aR(E,0,J)aR(O,0,J)
#define kv ad*ay[O]-ap[O]*au
#define ae [B]]
#define ai T n;
#define bk iN H
#define nB {A(D<1||D>J||(D>=F&&D<=N)
#define ds .dy(E);
#define dt d(B,G)
#define bl fZ=n
#define iD aD(O,e2[E])
#define dT D<=a8
#define gX l8(aE,a9
#define gY ,Y,k);f0
#define hE C en;py(F,
#define cq P.bj
#define fx cJ.nN()
#define fT =nullptr
#define nC S&Y,S&k,S&G){v C*X=K.X
#define cP ,hR)
#define dr pu(P);
#define dP N-F+1
#define eq dG(fa)
#define dQ H b,H
#define kp a9[0]=a9[J+1]=J
#define dR f1(dH
#define n6 aD(O,(ce?cI[E]:c9[E]))
#define cG .pp()
#define c2 B+1]
#define bJ :0.0
#define fR .z(E);
#define n7 ((!ak(2)&&cu[E])||!c1
#define kq S&ch,S&jV,S&c8
#define kr ;A(nO(P,al,b)&&
#define iC sqrt(s*r)
#define bZ ;aA(C
#define cQ G-1]
#define fw |=1ULL<<
#define er F][N]
#define eH =-1e30
#define ks aD(c,cI[X[G]])
#define kt q3(P,F,N,fb,b
#define aV [B])
#define dA a[1]
#define eI B][D]
#define fu b2()>=l
#define n4 X[D+1],X[D],X[D+1]
#define fv end())
#define bF [&](
#define bY aL;}
#define dq .pt();
#define fQ .dw(E)
#define eo B][V]
#define ep ;using
#define n5 dh(fb+F,0,g0(char)*
#define nE =-c;g3=i(g3,eS(c))
#define nF ;bO(D>='0'&&D<='9'){
#define eK iP[G]
#define cr K.bm
#define dB ;W a2
#define et E][O]
#define iH P.pw(en)
#define x ;A(!
#define c3 [V]]
#define eL ,0,g0
#define nG cT[E].f4(cE[O]cP)
#define dC }}bn
#define jN X+F,X+N+1
#define dD bH;++
#define dE F,N)
#define eM ;A(aP
#define jO aR(B,0,J)
#define kz K.Y,K.k,K.D
#define l0 .g2(cE[E]cP;
#define bA 0.0,
#define cs ;A(D
#define eN a[0]
#define l1 cE[E].dw(O)
#define eO K.cR
#define dU P.ex
#define ct {C F
#define gd D=hS()
#define kw aA(C V=0;V<g(
#define kx P.l9(en,al);
#define iE B]=0.5*(
#define iF .dw(c)&&
#define cd ;}bn
#define fy ap[O]
#define y ){A(
#define pT (cU>s&&cU<r)?cU:((s>0.0&&r<1e8)
#define pU i(0LL,a4(E,w)-ax[E])+i(0LL,a4
#define nD aF.jU()*i(1e-4,hY*
#define jK ].f4(dM cP
#define jL E].z(O)
#define bT v C*
#define bc C M=
#define fz aA(v t&
#define jM aR(G,s,r)
#define ky aD(c,cI[E])
#define hH ,W aI,H
#define eJ a[2]
#define pV (eO[D]-eO[N]);f0(d9,dN,d9,ab gY
#define pW ;H ao;S df;C cA;A(q4(M,ao,df,cA)
#define pX eN>dA){bW(eN,dA);bW(aw[0],aw[1
#define ge eT*0.5
#define pY aD(O,(ce?cI[bB]:c9[bB]))--bK[O
#define iG d(B,aK)
#define hF -2.0e-6*
#define ba g(J,
#define bb P.X[
#define cH 1.0,
#define du G+1]
#define gZ d(O,J)
#define ga f3(J)
#define gb hV[E]
#define gc ay[O]
#define hG aT,a2)
#define gf hU(cv,
#define iK d(c,hR)
#define jR Y=0,k=0
#define nI bS fP jT(gj(c,Z))
#define pg C hW=-1,jY=-1,jZ=-1;S cC=0,di
#define nJ ;A(O>ao){ao=O;
#define eP cO,C D
#define dF l7 bE
#define ph *expl(-(bk)D/(bk)a8)*expl(-2.0e-6L*(bk
#define iL }T fZ;bi
#define pi e bE+e bD,iQ);aD(E,e)gq[E]=cL++
#define l5 ;at aN gi[B];
#define l6 a9[a++]=cq;
#define bu ,H l
#define ev [F-1]
#define iM b2()<l)
#define ew C w=
#define gg (f2+Y
#define pj aU bI ct=j?c:E,N=j?E:c x eh[er
#define pk aR(G,N+1,D)A(G-iS<aB[bj]q fO
#define pl nA A(a2(E,O)){H c=hX(E,O,g3)
#define nK aS(cq,iB+1],b)
#define pm aA(C k=K.bd;k>=0;k=dj[k].aQ)
#define c4 bH){
#define fX .nN()
#define fY aB[O]
#define fU M+1)
#define hJ l-b2()
#define a0 )ey;
#define b1 );}}
#define pa ,kl&&ac>a5*1.15&&ar<bh(0.995)&&
#define pb {e0[cB[dS]=P;q5[D++]=cB[dS;
#define jP q1,q0,pz
#define pc &&!aC;++D)aC=hT(F+1,M-1,D)
#define iI 1;bB=n
#define iJ (v iO&K
#define nH aD(O,cI[E])A(
#define l4 aR(M,K,k)
#define eu ;++e)
#define fV a6[O]
#define hK [p];aq
#define hL g1[e].
#define jQ aI&&q2()
#define pd ek[dz[Z]ae;W aC=h;A(M>F+1)
#define pe (i3>0&&fL>0)?iR[ak(fL)]:dn
#define pf ;A(a>=M&&a<F)aC=hT(M,a,F)
#define hM ay[F]
#define hN cK[B].
#define hO (C E,C
#define hP px(aE,
#define hQ ag.ez(
#define fW ;}aJ
#define l2 A(hT(s,r,
#define hI pv[G]
#define pZ ,X,aT,l))aL;A(dT){fE(X);
#define l3 iO P;P.ez(
namespace rR{using namespace std ep S=iN iN ep aO=unsigned iN iN ep kb=uint32_t ep kW=int32_t ep ll=chrono::steady_clock ep aG=bs<C>ep cM=bs<H>ep cW=bs<pair<C,C>>ep ei=bs<pair<H,C>>ep cw=bs<bs<C>>;kM C p=500,qo=8,lm=64 ep gr=array<C,p+2>;template<class fF>dV C o(v fF&O){
T(C)O bD d8 ef(ei&O,C G,W K=h){C aQ=o(O);A(G<aQ)id(O fX,O fX+G,O.fv;A(K)eE(O fX,O fX+g(G,aQ));}ll::time_point o2;kM H dH=(H)TIME_LIMIT_SEC;dV H b2(){T chrono::duration<H>(ll::now()-o2).count()bR H f1(H D,H j){T g(D,b2()+j);}dL ql{aq kM size_t o5=1<<20;char N[o5];
size_t B=0,aQ=0;dV char hS(y B>=aQ){aQ=fread(N,1,o5,stdin);B=0 x aQ)T 0;}T N[B++]bR S ps(){char gd;bO(D&&D<=' ')gd;S O=0 nF O=O*10+(D-'0');gd;}T O bR kW mk(){char gd;bO(D&&D<=' ')gd;kW O=0,a4=0;C j=0 nF O=O*10+(D-'0');gd m D=='.'){gd nF A(j<3){a4=a4*10+(D-'0');
++j;}gd;}}bO(j<3){a4*=10;++j;}T O*1000+a4;}};dL e1{aO K[4];explicit e1(aO rP=0x9e3779b97f4a7c15ULL){t fA=[](aO&Z){aO bo=(Z+=0x9e3779b97f4a7c15ULL);bo=(bo^(bo>>30))*0xbf58476d1ce4e5b9ULL;bo=(bo^(bo>>27))*0x94d049bb133111ebULL;T bo^(bo>>31);};d(B,4)K[B]=fA(rP);
}aq dV aO oj(aO Z,C G){T(Z<<G)|(Z>>(64-G))bR aO hf(){v aO f=oj(K[1]*5,7)*9,e=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=e;K[3]=oj(K[3],45);T f bR C nM(C aQ){T(C)(((kb)hf()*(aO)aQ)>>32)bR C po(C s,C r){T s+nM(r-s+1)bR H jU(){
T(hf()>>11)*(1.0/9007199254740992.0)bR H rK(){H E=jU();T log(E<1e-18?1e-18:E)bR C oQ(C dc){aO Z=hf();kb f=(kb)(((Z>>32)*100)>>32);T(C)(((Z&0xFFFFFFFFULL)*(kb)g(f<25?3:(f<60?12:(f<85?30:dc)),dc))>>32 b1;dL af{aO c[qo];dV bM pt(){dh(c eL(c))d8 dy(C B){c[B>>6]fw(B&63)d8 gl(C B){
c[B>>6]&=~(1ULL<<(B&63))bR W dw(C B)v{T(c[B>>6]>>(B&63))&1ULL d8 g2(v af&bd,C dk){d(B,dk)c[B]|=bd.c[B]bR W f4(v af&bd,C dk)v{d(B,dk)A(c[B]&bd.c aV ai eG}dV W oO(v af&bd,C dk)v{aO F=0;d(B,dk)F|=c[B]&~bd.c[B];T F==0 bR C rz(C dk)v{C D=0;d(B,dk)D+=gO(c aV;T D;
}};C J,iz,hR;S i4,a8,lk,jj,ix,iu=0,eX=0,f2=0,lp=0;H a5=bA eb=0.0;dV H kN(){T(1.0+eb)*a5;}kW o4 ah,be ah ah;f6 bv ah ah;S ap ah,ay ah,i5 ah,lC[p];C m6[p],m7[p],aB[p],a6[p];cW m8;af cE[p],cT[p];W eh[p][p],dJ[p],jy a7;aG cI[p],c9[p],eg,iR;cW my;C bg[p],hV[p],gq[p],g6[p],gi[p];
H jw[p];W cl=h;S ja ah,jb ah;float h3[p][p];aO kk[p],n2[p];H dm=bA kj=bA hY=0.0;W ck=h,mZ=h,aW=h,gE=h,kV=h,dd=h,an=h,i1=h;C ej=0,ea=0,i3=0;C c1[p],cu[p];C dz[p][lm],e6[p][lm];W aP=h;gr l7;S fa=-1,lS=0,e3=numeric_limits<S>::i();bk cX=-1.0L;H nb eH;C kJ=0,kI=0,kH=0;
bU bk e8(gW y lp==0)T 100.0L ph)k);A gg<=0)T 0.0L;T 100.0L*((bk)gg)/(bk)lp)ph)k)bR H hn(gW){S oX=f2+Y;T(oX>0?log((H)oX):-30.0)-a5*D hF k;bi j5(S lE,S nw,S eV,S gw,S nv,S lZ){bk ec=e8(lE,nw,eV),fp=e8(gw,nv,lZ);A(ec>fp+1e-18L)ai A(ec+1e-18L<fp q A(lE!=gw)T lE>gw;
A(eV!=lZ)T eV<lZ;T nw<nv;bi lU(gW){T dT&&(!aP||j5(aT,fa,lS,e3))bR S bh(H a4){T(S)((bk)a8*(bk)a4)bR W q2(){T kj>1e-12||hY>1e-9 bR H dG(S Y){T 1.0/i(cH(H)gg))bR H aS hO O,H gP){T gP*be[et hF bv[et bR W o6(gW,S cC,S di,S aY,W aI){
T aI?(D<aY):(dT&&(aY>a8||j5(aT,cC,di,aY)))d8 cY(C*j,bT K){j[0]=j[J+1]=J;hu(j+1,K+1,g0(C)*J)d8 py(eP,C&Z,C&a1,C&bo){Z=D>N?F:D;a1=D>N?N:F-1;bo=D>N?D:N bR C gj(C c,aO Q){T(c<<6)|jX(Q)d8 kR(bT X,kq){S Z=i4,D=0,jR;d7 ct=bj;D+=hM*Z+i5[F]*ap[F];Z+=ap[F];A(G<J){Y+=be[F][X[du];
k+=bv[F][X[du];}}ch=Y;jV=k;c8=D;bi dg(bT X,kq,W&ig){av oo[p],ca[p],P=0;++P;ig=n;d7 ct=bj;A(F<0||F>=J||oo[F]==P){ig=h;eG}oo[F]=P;ca[F]=G;A(G<m6[F]||G>m7[F])ig=h;}aA(t[E,O]:m8)A(ca[E]>=ca[O])ig=h;kR(X,ch,jV,c8);T ig&&c8<=a8;am pI(bT X,gW y!lU(aT))T;S jP dB x dg(X,jP,a2)||!lU(jP))T;
aP=n;cY(dF,X);fa=q1;lS=q0;e3=pz;cX=e8(jP);nb=hn(jP)d8 ka(bT X,gW y D>a8)T x aP||cX<=0.0L||hn(aT)>=nb-1e-6)pI(X,aT);bi fE(bT X){S aT dB x dg(X,hG q W ou=lU(aT);A(ou)pI(X,aT);T ou bR W iQ(cO){S w=ap[F]*ay[N],f=ap[N]*hM;A(w!=f)T w<f;T hM!=ay[N]?hM>ay[N]:F<N;
am lX(v cw&e2,W&a2){a2=n;aG mY(J,0);bI iD++mY[O];eg aU aG a;a.ga;bI A(!mY[E])a fR d(aC,o(a))aN a[aC];eg fR iD A(!--mY[O])a.z(O)m o(eg)!=J){a2=h;T;}bI{cE[E]dq cT[E]dq}aD(E,eg)iD{cE[O]ds cE[O]l0}eZ(B,J-1,0)aN eg[B];iD{cT[E].dy(O);cT[E].g2(cT[O]cP;}}am rG(){
bI{cI[E]aU c9[E]aU dJ[E]=(aM==aH);}dh(jy eL(W)fS;ck=h;i3=0;bI{A(dJ[E]){++i3;A(aM>=1&&aM<=J)jy[aM]=n;}ft Q=cT[n8 x nG{cI[jL;c9[O]fR ck=n;}}}kV=(i3>0);dd=(i3>=i(8,J/20));iR aU my aU aA(C G=1;G<=J;y jy[G]){++G;ey;}C K=G;bO(G<=J&&!jy[G]){iR.z(G);++G;}my.b4(K,G-1);
}bI gZ eh[et=(E==O||l1||aM+1>fV||aH+1<fY||(cT[E].dw(O)&&nG);dh(g6 eL(C)*J);aD(E,eg)nH g6[O]<g6[E]+1)g6[O]=g6[E]+1;am lb(){eX=iu;bI{S li=0;ft Q=cT[n8;A(hV[O]<gb)li+=kv;}lC[E]=li;eX+=li;}am oS(W qV bu){cw e2(J);bI e2[E]=cI[E]bZ h0=0;h0<16&&(h0==0||iM;++h0){
W a2=n;lX(e2,a2)x a2)aL;W bB=h;aD(E,eg)iD A(fY<aM+1){fY=aM+iI;}eZ(B,J-1,0)aN eg[B];iD A(aH>fV-1){aH=fV-iI;}}av pv a7;d(j,2)gZ{ew J+1,f=0;v af&K=j?cT[O]:cE[O];bT M=j?a6:aB;ft Q=K bS;Q;Q&=Q-1){C G=M[gj(c,Q)];++hI;w=g(w,G);f=i(f,G)m f>=w y!j){C D=0;aR(G,w,f)A(hI){
D=i(D,G-1)+hI;hI=0 m fY<D+1){fY=D+iI;dC{C D=J+1;eZ(G,f,w)A(hI){D=g(D,G+1)-hI;hI=0 m fV>D-1){fV=D-iI;}}}}av bz a7 a7;dx(F,J+1)dh(bz[F]eL(C)fS;at++bz[aB ae[a6 ae;eZ(F,J,1)dx(N,J)bz[er+=bz[F+1][N]+bz[F][N-1]-bz[F+1][N-1];dx(F,J)aR(N,F,J){
C D=bz[er cs==dP&&D<J&&(bz[1][N]-bz[1]ev>D||bz[F][J]-bz[N+1][J]>D))d(V,J)A(aB[V]<F||a6[V]>N y aB[V]>=F&&aB[V]<=N){aB[V]=N+iI m a6[V]>=F&&a6[V]<=N){a6[V]=F-iI;}}}W da=h;bI gZ A(E!=O&&aH<=fY&&!cE[O]fQ){e2[jL;cE[O]ds cE[O]l0 da=n m!da){S oy=lk;
bI br(O,E+1,J)oy+=cE[O]fQ?ad*gc:(l1?fy*au:g(ad*gc,fy*au));S dl=a8-oy;A(dl>=0){bI br(O,E+1,J)A(!cE[O]fQ&&!l1){S j=kv;A(j>dl){e2[O]fR da=n;bX-j>dl){e2[jL;da=n;aJ!da&&(qV||dl<=a8/200)&&dl<a8/5+1){aA(C E=0;E<J dD E){af ci=cE[E];ci ds gZ A(E!=O&&!cE[O]fQ&&!l1){
af nx=cT[O];nx.dy(O);S k=0;W bw=h;cp<hR&&!bw;++B)aA(aO Q=ci.c[B];Q&&!bw;Q&=Q-1)ct=gj(B,Q);d(V,hR)aA(aO Z=nx.c[V]&~cT[F].c[V]&~cE[F].c[V]fP{C N=gj(V,Z);S j=ap[F]*ay[N]-ap[N]*hM;A(j>0&&(k+=j)>dl){bw=n;bY aJ bw){e2[O]fR da=n;}}}}aJ da){bB=n;lX(e2,a2)x a2)aL;
bI e2[E]aU bI ft Q=cT[n8 x nG e2[jL;aJ!bB)bY W a2=n;lX(e2,a2);rG();am qN(){av bd[p],f[p];at{bd[B]=aW?bg[B]:gi[B];f[bd ae=B;}ja[0]=jb[0]=0;at aN bd[B];ja[c2=ja[B]+ad;jb[c2=jb[B]+au;}t a4=bt E,C G)->S{T au*ja[G]+ad*(ix-jb[G]);};aq S ax[p];bI ax[E]=a4(E,d0(f[E],aM-1,aH-1));
bI{h3[E][E]=0.0f;gZ A(E!=O)ct=i(aM,fY-1)-1,N=g(aH,fV-1)-1;S bw;A(aW){S Z=ad+fy,a1=au+gc;ew 0,aC=J;bO(w<aC){C Q=(w+aC)>>1;A(Z*ay[bd[Q]]<=a1*ap[bd[Q]])aC=Q;bn w=Q+1;}bw=pU(O,w)-ax[O])cd{C hg[5]={f[E],f[O],(f[E]+f[O])>>1,F,N};bw=1LL<<62;aD(w,hg){w=F<=N?d0(w,i(0,F),ba N)):d0(w,0,J);
bw=g(bw,pU(O,w)-ax[O])b1 h3[et=(float)((bw+i(0LL,kv)/2)*a5 b1}dL ny{dL dW{C fD,io;S db;};bs<bs<dW>>Y;aG f7,h0,a;explicit ny(C aQ):Y(aQ),f7(aQ),h0(aQ){a.f3(aQ);}bM ls hO O,S D){Y[E].z({O,o(Y[O]),D});Y[O].z({E,o(Y[E])-1,0});bi qs(C K,C e){fj(cx(f7),-1);a aU f7[K]=0;
a.z(K);d(aC,o(a))aN a[aC];aA(t&k:Y[E])A(k.db>0&&f7[k.fD]<0){f7[k.fD]=f7[E]+1;a.z(k.fD b1 T f7[e]>=0;}bU S no hO e,S a4 y E==e||!a4)T a4 bZ&B=h0[E];B<o(Y[E]);++B){t&k=Y[E][B];A(k.db>0&&f7[k.fD]==f7[E]+1)A(S M=no(k.fD,e,g(a4,k.db))){k.db-=M;Y[k.fD][k.io].db+=M;
T M;}}T 0;}bU S qd(C K,C e){S a4=0;bO(qs(K,e)){fj(cx(h0),0);bO(S M=no(K,e,1LL<<60))a4+=M;}T a4;}};bU bM mU(v aG&b5,aG&gB,C&cL bu){C G=o(b5)x G)T;A(G==1||b2()>l){t e=b5;eE(e bE,pi;T;}S jo=0,oU=0;dt{gB[b5 ae=B;jo+=ap[b5 ae;oU+=ay[b5 ae;}aG gA,mK;{ny j(G+2);
C gN=G,fF=G+1;S bQ=0;dt aN b5[B];S F=au*jo-ad*oU;A(F>0){j.ls(gN,B,F);bQ+=F;bX F<0)j.ls(B,fF,-F);nH gB[O]>=0)j.ls(gB[O],B,10000000000000000LL);}S ic=j.qd(gN,fF);A(bQ-ic>0)dt(j.f7[B]>=0?gA:mK).z(b5 aV;}aD(E,b5)gB[E]=-1;A(gA cG||mK cG){t e=b5;eE(e bE,pi;T;}mU(gA,gB,cL,l);
mU(mK,gB,cL,l);am nl(H l){C cL=0;aG gB(J,-1),fc(J);iota(cx(fc),0);mU(fc,gB,cL,l);bi qX(C rX,W ce,v af&pJ,bT qS){av lf[p],fH[p];C gs=0;at A(!pJ.dw(B)){lf[B]=qS[B]x lf aV fH[gs++]=B;}aA(C G=rX;ce?(G<=J):(G>=1);G+=ce?1:-1){C df=-1,ao=ce?(J+1):0;d(B,gs)aN fH[B];
A(ce?(aM<=G&&aH<ao):(aH>=G&&aM>ao)){ao=ce?aH:aM;df=B;aJ df<0||(ce?(ao<G):(ao>G))q C E=fH[df];fH[df]=fH[--gs];n6 A(!pJ.dw(O)&&!--lf[O])fH[gs++]=O;}ai}using qh=H(*)(C,C,C,bM*);bU W j6(C*X,W ce,qh qf,bM*hh,C gC=48 bu=1e9){af bC;bC dq av bK[p];bI bK[E]=(C)(ce?c9[E]bD:cI[E]bD);
X[0]=X[J+1]=J;ei bf;bf.ga;W k9=aW||gE;d(K,J){C G=ce?(K+1):(J-K),cj=-1,rJ=ce?X[cQ:X[du;bf aU bI A(!bC fQ&&!bK[E]&&(ce?aM<=G:aH>=G)){bf.b4(-qf(E,rJ,G,hh),E);A(cj<0||(ce?(aH<a6[cj]||(aH==a6[cj]&&iQ(E,cj))):(aM>aB[cj]||(aM==aB[cj]&&iQ(cj,E)))))cj=E m cj<0 q C bB=-1;
A(gC>0&&o(bf)>1 y k9){bB=min_element(cx(bf))->dX;bC.dy(bB);pY]cd{eE(cx(bf));C nk=0;aA(t[iw,E]:bf){(bM)iw;A(E==cj){bB=E;aL m(nk&3)==0 dp>l){gC=0;aL m nk++>=gC)aL;bC ds n6--bK[O];A(qX(G+(ce?1:-1),ce,bC,bK)){bB=E;bY n6++bK[O];bC.gl(E)fW bB<0||(bB==cj&&!k9)){
bB=cj;bC.dy(bB);pY];}bj=bB;}ai bi jH(C cL,C aj,v cM&da,aG&jz bu=1e9,cM*c5 fT,cM*d2 fT y cL<=0||aj<cL q H f8=1e30,bP eH;aA(H Z:da)A(Z<1e16){f8=g(f8,Z);bP=i(bP,Z)m f8>bP q H b6=i(1e-12,bP-f8);kM S ln=10000000000LL,qi=100000000000000LL,o3=1LL<<60;
bs<S>F(cL*aj),E(cL+1,0),O(aj+1,0),c7(aj+1);d(B,o(da))F[B]=(da[B]>=1e16)?qi:(S)llround((da[B]-f8)/b6*ln);aG M(aj+1,0),pM(aj+1,0);bs<char>bC(aj+1);dx(B,cL){A((B&31)==0 dp>l q M[0]=B;C fl=0;fj(cx(c7),o3);fj(cx(bC),0);do{bC[fl]=1;C ot=M[fl],ht=0;S jB=o3,qy=E[ot];
v S*ha=&F[(ot-1)*aj];dx(V,aj)A(!bC[V]){S D=ha[V-1]-qy-O[V]cs<c7[V]){c7[V]=D;pM[V]=fl m c7[V]<jB){jB=c7[V];ht=V;aJ!ht q aR(V,0,aj){A(bC[V]){E[M c3+=jB;O[V]-=jB cd c7[V]-=jB;}fl=ht;}bO(M[fl]);do{C ht=pM[fl];M[fl]=M[ht];fl=ht;}bO(fl);}jz.assign(cL,-1);
dx(V,aj)A(M[V]>=1&&M[V]<=cL)jz[M[V]-1]=V-1;d(B,cL)A(jz[B]<0||da[B*aj+jz ae>=1e16 q A(c5){c5->gH(cL);d(B,cL)(*c5)[B]=f8+(H)E[c2/ln*b6 m d2){d2->gH(aj);d(V,aj)(*d2)[V]=(H)O[V+1]/ln*b6;}ai am i2(H b){H e7=i(eX,aP?e3:eX)*a5;
H eW=(e7>0.65)?g(3.5,0.85*sqrt(1.0+i(eb,e7>0.85?6.0 bJ))):((e7>0.10)?0.35:0.02);C qE=g(J-1,40),ow=g(J-1,24);ei cB;cB.ga;cM cJ;cJ.ga;av e0[p],P=0;H a3=0;C gT=0;d(j,2)bI{++P;C D=0;cB aU cJ aU gZ ct=j?O:E,N=j?E:O;A(F==N||eh[er a0 H c=aS(F,N,b)-eW*h3[er;
cB.b4(-c,O)x j)cJ.z(c)m!j&&!cJ cG){C Q=o(cJ)/2;id(fx,fx+Q,cJ.fv;a3+=*max_element(fx+Q,cJ.fv-cJ[Q];++gT;}C*q5=j?e6[E]:dz[E];C h9=g(qE,o(cB));A(h9>0){ef(cB,h9,n);d(B,h9)pb aJ ow>0&&o(cB)>h9&&eW>0.01){aA(t&ox:cB){C O=ox.dX;ox.cZ=-aS(j?O:E,j?E:O,b);}C ia=g(o(cB),h9+ow);
ef(cB,ia,n);cp<ia&&D<lm;++B)A(e0[cB[dS]!=P)pb}}(j?cu[E]:c1[E])=D m gT>0)hY=a3/gT;}dL iO{C X a7,bN ah;S bm a7,cR a7,ii a7,ih a7,hy a7,hx a7;S ex=0,dW=0,dv=0;W k4=h;bU bM ez(bT F){cY(X,F);mH();am mH(){bm[0]=cR[0]=ii[0]=ih[0]=hy[0]=hy[1]=hx[0]=hx[1]=0;kR(X,ex,dW,dv);
mI(1);am mI(C s){aR(G,i(1,s),J)ct=bj;bN[F]=G;S mt=ap[F],jt=hM;ii[G]=ii[cQ+mt*cR[cQ;ih[G]=ih[cQ+mt*jt;bm[G]=bm[cQ+mt;cR[G]=cR[cQ+jt;A(G>1){bc X[cQ;hy[G]=hy[cQ+be[F][M]-be[M][F];hx[G]=hx[cQ+bv[F][M]-bv[M][F];}}k4=h d8 kQ(y k4)mI(1);am rF(C s,C r y dm>0.35){
mI(s);T;}aA(C G=i(1,s),k=ba r);G<=k;++G)ct=bj;bN[F]=G;bm[G]=bm[cQ+ap[F];cR[G]=cR[cQ+hM;}k4=n d8 k5(cO,S&bK,S&cS,S&bL)v{A(!k4){bK=hy[N]-hy[F];cS=hx[N]-hx[F];bL=2*(ii[N]-ii ev)+(ih[N]-ih ev)-(cR ev+cR[N])*(bm[N]-bm ev);T;}bK=cS=0;S c8=0,aj=0,oi=0,oh=0;fO aN bj,O=X[F+N-G];
c8+=oi*au;oi+=ad;aj+=oh*gc;oh+=fy;A(G<N){C c=X[du;bK+=be[c][E]-be[E][c];cS+=bv[c][E]-bv[E][c];}}bL=aj-c8 bR W la(cO)v aN ab,O=b7;A(N<aM||N>aH||F<fY||F>fV q ky A(cc<=N q aD(c,c9[O])A(cc>=F q ai bi pw(eP)v{A(aW)ai C iS=dP,re=D-N;fO A(G+re>a6[bj]q pk ks{C oV=cc;
A(oV>N&&oV<=D q}ai bi kG(cO)v{A(aW)ai fO{C dK=F+N-G;A(dK<aB[bj]||dK>a6[bj]q}fO ks A(cc<=N q ai bi qM(eP)v{C iS=dP,pA=D>N?D-iS+1:D;d(e,iS)aN X[N-e];A(pA+e<aM||pA+e>aH q}A(D>N){pk ks A(cc<=D q}bn{br(G,D,F)A(G+iS>a6[bj]q fO{ks A(cc<=N q aD(c,c9[X[G]])A(cc>=D&&cc<F q}
}T n d8 g4(hD,C s,C r){ex+=bK;dW+=cS;dv+=bL;rF(s,r);am lM(cO,hD){bW(ab,b7);g4(al,dE;am l9(eP,hD){rotate(jN,X+D+1);g4(al,F,D);am oB(cO,hD){gI(jN);g4(al,dE;am qr(eP,hD){gI(jN)cs>N)rotate(jN,X+D+1);bn rotate(X+D,jN);g4(al,g(F,D),i(N,D)b1;dV bM f0(eP,C j,S&Y,S&k){
Y+=be[er-be[D][j];k+=bv[er-bv[D][j]d8 lh iJ,cO,S&Y,S&k,S&D){bT X=K.X;C E=ab,O=b7;D=(fy-ad)*(eO[N-1]-eO[F])+(au-gc)*(cr[N-1]-cr[F])+fy*au-ad*gc;Y=k=0;f0(d9,O,d9,E gY(E,dN,O,dN,Y,k);A(F+1==N)f0(O,E,E,O,Y,k);bn{f0(O,X[F+1],E,X[F+1]gY(X[N-1],E,X[N-1],O,Y,k b1 dV bM jS iJ,eP,nC;
Y=k=0;G=(cr[D]-cr[N])*(eO[N]-eO ev)-(cr[N]-cr ev)*pV(X[D],ab,b7,dN gY(b7,n4,Y,k)d8 nR iJ,cO,nC;K.k5(F,N,Y,k,G);f0(d9,b7,d9,ab gY(ab,dN,b7,dN,Y,k)d8 qc iJ,eP,nC;K.k5(F,N,Y,k,G);S Z=cr[N]-cr ev,a1=eO[N]-eO ev cs>N){G+=(cr[D]-cr[N])*a1-Z*pV(X[D],b7,b7,dN gY(ab,n4,Y,k)cd{
G+=Z*(eO ev-eO[D-1])-(cr ev-cr[D-1])*a1;f0(X[D-1],b7,X[D-1],X[D]gY(ab,X[D],d9,ab gY(d9,dN,b7,dN,Y,k b1 dV bM pu iJ y K.dv<=a8)ka(K.X,K.ex,K.dW,K.dv)bR W nO iJ,gW,H gP){T K.dv+dT&&(f2+K.ex<=0||gP*Y hF k-a5*D>1e-13)&&j5(K.ex+Y,K.dW+k,K.dv+D,K.ex,K.dW,K.dv);
}aq H mO ah ah,lK ah,lx ah;aq float nr ah ah;aq W lw=h,oA=h;bU bM qH(dQ fd,H g3=bA C j2=0 bu=1e9,W ff=h){aq H h7 ah,eV ah,gG ah,e5 ah,k6 ah,kO ah;jO h7[B]=eV[B]=gG[B]=e5[B]=-1e18;t hX=bt E,C O,H Q){T(E==J||O==J)?0.0:(b*be[et-fd*bv[et-Q*h3[et);};t a2=bt E,C O){
T E==J?(O<J&&fY<=1):(O==J?(E<J&&aH>=J):!eh[et);};pl;h7[E]=i(h7[E],c);e5[O]=i(e5[O],c);}jO{A(h7[B]<-1e17)h7[B]=0.0;A(e5[B]<-1e17)e5[B]=0.0;}pl;eV[O]=i(eV[O],c-h7[E]);gG[E]=i(gG[E],c-e5[O]);}jO{k6[iE h7[B]+(gG[B]<-1e17?0.0:gG aV);
kO[iE(eV[B]<-1e17?0.0:eV aV+e5 aV m j2==1&&J>=6 c4 lw=h;C K=J+1;cM e9(K*K,1e18),p2(K*K,1e18),hj,hk,lc,ld;aG f;nA A(a2(E,O))e9[E*K+O]=p2[O*K+E]=-hX(E,O,g3);A(jH(K,K,e9,f,l,&hj,&hk)&&jH(K,K,p2,f,l,&lc,&ld)){W eD=n;d(B,K)A(i({eS(hj aV,eS(hk aV,eS(lc aV,eS(ld aV}
)>1e6){eD=h;aL m eD){lw=n;oA=ff;jO{lK[B]=-0.5*(hj[B]+ld aV;lx[B]=-0.5*(hk[B]+lc aV;}}aJ j2>0&&lw){W e=(ff!=oA);jO{k6[iE k6[B]+(e?lx[B]:lK aV);kO[iE kO[B]+(e?lK[B]:lx aV b1 nA{H c=hX(E,O,0.0)-k6[E]-kO[O];mO[et=c;nr[O][E]=(float)c;}}
aq aG hb[p],is hK af fq[p],gJ hK float hd[p],iv[p];S mT=0;bU W qI(dQ fd){C bf=0;cM cJ;aG aa;cJ.ga;aa.ga;d(c,J){fq[c]dq gJ[c]dq hb[c]aU is[c]aU hd[c]=iv[c]=0.0f;}d(c,J){W b6=h;d(j,2){cJ pj)cJ.z(b*be[er-fd*bv[er);}C aQ=o(cJ);A(aQ<12 a0 bc aQ/2,a=(4*aQ)/5;id(fx,fx+a,cJ.fv;
H mE=cJ[a],bP=*max_element(fx+a,cJ.fv;id(fx,fx+M,fx+a);H oW=cJ[M],fC=bP-mE;A(fC<=1e-6||fC<=2.1*i(1e-9,mE-oW)a0 H qt=mE+0.15*fC;aa pj&&b*be[er-fd*bv[er>=qt)aa.z(E)m!aa cG&&o(aa)<=g(16,aQ/5)){af&Q=j?gJ[c]:fq[c];aD(E,aa){Q ds(j?is[E]:hb[E]).z(c);}
(j?iv[c]:hd[c])=(float)(0.95*(bP-oW));b6=n;}}bf+=b6;}T bf>=i(8,J/4);am nd(){S im=0,bf=lk l5 bf+=au*im;im+=ad;}mT=bf;av aZ[p],e4 hK H cD[p],bp[p];C cN=0 l5 aZ[cN]=e4[cN]=B;cD[cN]=ad;bp[cN]=au;++cN;bO(cN>=2&&cD[cN-2]*bp[cN-1]>cD[cN-1]*bp[cN-2]){e4[cN-2]=e4[cN-1];
cD[cN-2]+=cD[cN-1];bp[cN-2]+=bp[cN-1];--cN;}}W np=h;d(e,cN){H rD=bp[e]>0.0?cD[e]/bp[e]bJ;aR(B,aZ[e],e4[e])aN gi[B];jw[E]=bp[e]>0.0?rD*au:(H)ad;A(eS(jw[E]-ad)>1e-6*i(cH(H)ad))np=n;}}cl=np&&(bf>eX+i(1LL,a8/30));am lA(){at{C rp=J+1-a6[B],cL=J+1-aB[B];aB[B]=rp;
a6[B]=cL;bW(cE[B],cT aV;bW(c9[B],cI aV;bW(ap[B],ay aV;}at br(V,B+1,J){bW(be[eo,be[V]aV;bW(bv[eo,bv[V]aV;bW(eh[eo,eh[V]aV;bW(h3[eo,h3[V]aV;}gI(bg,bg+J);at hV[bg ae=B;lb();gI(gi,gi+J)x aW&&an)nd();}dL qn{C fB=0,P=0,dc=0;bs<aO>jG;aG jI,hq;dV C os(aO G)v{
T(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(fB-1));}bM o9(C K){fB=K;jG.assign(fB,0);jI.assign(fB,0);hq.assign(fB,0);P=1;}bM ez(C db){C K=1;bO(K<db)K<<=1;o9(K);dc=0;}bM nL(){++P;dc=0;}bM q8(){t a2=co(jG);t h5=co(jI),jo=co(hq);C rt=fB,rs=P;o9(fB<<1);d(B,rt)A(jo[B]==rs){
bc os(a2 aV;bO(hq[M]==1)M=(fU&(fB-1);hq[M]=1;jG[M]=a2[B];jI[M]=h5[B];}}C q7(aO mb,C rq y dc*2+4>=fB)q8();bc os(mb);bO(hq[M]==P y jG[M]==mb)T jI[M];M=(fU&(fB-1);}hq[M]=P;jG[M]=mb;jI[M]=rq;++dc;T-1;}};
bU W lD(dQ fd,H ac,C gM,W gy,C*mu,kq bu,W*kg fT,H g3=bA C j2=0,W ff=h,H*nY fT,bT kU fT,H r1=0.0 y kg)*kg=h;dL qj{W N;~qj(y N)lA(b1 nV{ff};A(ff)lA();cw iP(J+2),lP,gR;C mh=0;d7{at aN bg[B];A(aM<=G&&aH>=G)eK fR}mh=i(mh,o(eK));}W bG=(mh>64),bC=gy&&qI(b,fd);W gK=j2<0,hB=an&&!gK;
C cZ=-1;A(gK y!bC||!bG q bI A(!hd[E]y cZ>=0||aM>1 q cZ=E;}}qH(b,fd,g3,bC?0:j2,l,ff);H fC=b2();W d6=gy&&hB&&cl,fL=bG||bC||d6;W ke=gy&&hB&&a8>=eX&&(!d6||eX>=bh(0.90));S ri=(a8-eX)+(d6?a8/30:0);aq af gC a7,lr a7,m3[p],lR a7,lQ a7;aq W mj a7;av b6[p],e0[p],hv=0;
aq S mV[p],ly[p],oJ[p],mQ[p],k7 hK H mR hK aG fD ah;af j3{},oY{};A(fL){dh(gC eL(af)fS;dh(lr eL(af)fS;dh(mj eL(W)fS;dh(lR eL(af)fS;bI{j3 ds mj[aH]=n;C f=gb;mV[f]=ad;ly[f]=au;oJ[f]=lC[E];aR(G,a6[E],J)gC[G]ds aR(G,aB[E],a6[E]){lr[G]ds lR[G].dy(f)fW bG){gR.gH(J+2);
bI{m3[E]dq aD(c,c9[E])m3[E].dy(c);A(c9[E]cG)oY ds}d7{gR[G]=eK;eE(gR[G]fX,gR[G].end(),[](cO){T a6[F]<a6[N];});}ei cB;cB.ga;aR(E,0,J){cB aU fD[E]aU gZ A(E==J?fY<=1:(E!=O&&!eh[et))cB.b4(-mO[et,O);C e=g(32,o(cB));ef(cB,e,n);d(B,e)fD[E].z(cB[dS);aJ d6){dh(lQ eL(af)fS;
A(bG)lP.gH(J+2)l5 b6[E]=B;mQ[B]=ad;k7[B]=au;mR[B]=jw[E];aR(G,aB[E],a6[E]){lQ[G].dy(B);A(bG)lP[G]fR}}}dL qk{aO Q,aC;H ax;C bd,D,M;f6 F;};dL o1{H K;S O;f6 w;C aQ,M;};af pS{};bs<qk>gU={{0ULL,0ULL,bA 0,1,-1,(f6)-1}},cK;bs<af>hi,ms,fJ,mq,aa,mr,kL,mp,hg,mn;W kh=bG&&hB&&(!d6||ke);
A(fL)hi.z(pS);A(bG)fJ.z(oY);A(bC)aa.z(pS);A(kh)kL.z(j3);A(d6)hg.z(j3);bs<o1>bx={{bA 0,(f6)J,-1,-1}},dj;bs<bs<f6>>m9(J+2);cw mB(J+2);qn e9;e9 .ez(i(512,gM*8));av mD[p],nh[p],o8 hK S ij ah,ik ah,cD[p],bp[p],le[p],ng[p],jr ah,il ah;aq H js ah,nn[p],ni[p],gp[64];
C qF=bG?4:(gM>=2500?6:8),p4=bG?12:64;W db=bG;ei gS,fo,bq;gS.ga;H p3=fC;d7{A((G&7)==0){H e=b2();A(e>l q A((gy||kU)&&!(G&31)){H a4=28*(l-e)/((e-p3+1e-7)*(J-G+1));A(a4<0.96)gM=g(gM,i(16,C(gM*a4)));p3=e;}}
C gt=o(eK),gQ=(C)iP[du bD x gt q aO qe=(!bG&&gt==64)?~0ULL:(!bG?((1ULL<<gt)-1ULL):0ULL);aO jD=0,nT=0,nU=0,o7=0,lu[64];C by[64]x bG y kU)d(V,gQ)A(kU[iP[du c3>G)o7 fw V;aD(E,iP[G])mD[E]=-1;d(V,gQ)mD[iP[du c3=V;d(B,gt)aN eK[B];by[B]=mD[E];A(aH==G)jD fw B;A(aH==G+1)nT fw B;
A(aH<=G+2)nU fw B;aO F=0;d(V,gt)A(cE[E].dw(eK[V]))F fw V;lu[B]=F;dC d(B,gt)o8[eK ae=B;A(hB){ij[0]=ik[0]=0;at aN bg[B];W Y=aM>G;ij[c2=ij[B]+(Y?ad:0);ik[c2=ik[B]+(Y?au:0)m!bG)d(B,gt){C f=hV[eK ae;cD[B]=ij[f];bp[B]=ik[f]m d6){jr[0]=il[0]=0;js[0]=0.0 l5 W Y=aM>G;
jr[c2=jr[B]+(Y?ad:0);il[c2=il[B]+(Y?au:0);js[c2=js[B]+(Y?jw[E]bJ b1}m9[cQ.gH(bx bD);mB[cQ.gH(bx bD);d(B,o(bx)){m9[cQ[B]=bx[B].w;mB[cQ[B]=bx[B].M;}cK aU dj aU e9 aU C qT=g(bG?12:3,J-G);d(fk,o(gU)){v t&b3=gU[fk];C fh=b3 .D x fh a0 af dM,e7;A(fL)iK dM bS=j3 bS&~hi[fk]bS;
aO Q=b3 .Q,d5=0,j8=0,nc=0;W j9=h;C lJ=0 x bG){d5=qe^Q;aO iA=jD&d5;A(iA&(iA-1)a0 j8=iA?iA:d5 x iA&&G<J){aO pO=nT&d5;C e5=gO(pO);A(e5>2 a0 A(e5==2)j8&=pO m!iA&&G+1<J){aO pP=nU&d5;C j7=gO(pP);A(j7>3 a0 A(j7==3)j8&=pP m!j8 a0 aA(aO Z=Q fP{C B=jX(Z);A(by[B]>=0)nc fw by[B];
dC{iK e7 bS=lr[G]bS&dM bS;aR(j,0,qT)A(j==0||((j<=3||!(j&1))&&mj[G+j])){C D=0;iK D+=gO(gC[G+j]bS&dM bS)cs>j+1){j9=n;aL m D==j+1){iK e7 bS&=gC[G+j]bS;lJ=j+1;aL;aJ j9 a0 C in=0;iK{e7 bS&=fJ[fk]bS;in+=gO(e7 bS)m!in)ey m hB y!d6||ke){S kE=0,kF=0 x bG){aA(aO Z=d5 fP{
C B=jX(Z),E=eK[B];le[B]=ad*(bp[B]+kF)-au*(cD[B]+kE)-lC[E];kE+=ad;kF+=au;dC{ft Z=kL[fk]bS&lR[G]bS fP{C f=gj(c,Z);le[f]=mV[f]*(ik[f]+kF)-ly[f]*(ij[f]+kE)-oJ[f];kE+=mV[f];kF+=ly[f]fW d6){S im=0,mF=0;H oZ=0.0;ft Z=hg[fk]bS&lQ[G]bS fP{C f=gj(c,Z);
nn[f]=0.55*(mQ[f]*(il[f]+mF)-k7[f]*(jr[f]+im))+0.45*(mR[f]*(il[f]+mF)-k7[f]*(js[f]+oZ));im+=mQ[f];mF+=k7[f];oZ+=mR[f];}}}v o1*g1=&bx[b3 .bd];C lB[64];d(e,fh){H K=hL K;C a4=G==1?cZ:-1;A(bC&&hL w<J)aD(c,hb[g1[e].w])A(aa[fk]iF!fq[c jK y!gK)K-=hd[c];bn{A(a4>=0)K eH;
a4=c;}}lB[e]=a4;gp[e]=K;}t q4=bt M,H&ao,S&df,C&cA)->W aN eK[M];S c5=(hB&&(!d6||ke))?le[bG?gb:M]:0;H eW=hB?ac*(d6?nn[b6[E]]:(H)c5)bJ,jA=0.0;A(gK){aD(c,is[E])A(dM.dw(c)){H mf=0.30 x fq[c].oO(dM cP)mf+=0.15;A(fq[c].f4(fq[E]cP||gJ[c].f4(gJ[E]cP)mf+=0.25;jA-=mf*hY;
A(a6[c]<J){dM.gl(E);W qR=!gJ[c jK;dM ds A(qR q}}bX bC y aa[fk]fQ y hd[E]>0.0f&&!fq[E jK)jA+=hd[E];A(iv[E]>0.0f&&!gJ[E jK)jA+=iv[E];}dM.gl(E);aD(c,is[E])A(dM iF!gJ[c jK)jA-=iv[c];dM ds}H eY=(G==J?mO[E][J]bJ)-eW+jA;v float*gn=nr[E];ao eH;df=0;cA=-1;d(e,fh){
A(gK&&((lB[e]>=0&&lB[e]!=E)||(G>1&&!fq[E].dw(hL w)))a0 A(ke&&hL O+c5>ri a0 H O=gp[e]+gn[hL w]+eY nJ df=hL O+c5;cA=b3 .bd+e;}}T cA>=0;};t oT=bt M,H ao,S df,C cA)aN eK[M];aO p9=!bG?(nc|(by[M]>=0?(1ULL<<by[M]):0ULL)):0ULL,p8=b3 .aC^kk[E];C B=e9 .q7(!bG?p9:p8,o(cK));
A(B<0){B=o(cK);cK.z({p9,p8,ao,-1,0,fk,(f6)E});}C k=o(dj);dj.z({ao,df,(f6)E,hN bd,cA});hN bd=k;++hN D;A(ao>hN ax)hN ax=ao;}x bG){aA(aO Z=j8 fP{bc jX(Z);A((Q&lu[M])!=lu[M])ey pW)oT(M,ao,df,cA);dC{gS aU++hv;t jT=bt E)->W{A(!e7 fQ||e0[E]==hv q e0[E]=hv;bc o8[E]pW){
ni[M]=ao;ng[M]=df;nh[M]=cA;gS.b4(-ao,M);ai}eG};A(gK&&G>1){d(e,fh)aD(E,hb[g1[e].w])jT(E);bX gK||(lJ>0&&lJ<=14)){ft Z=e7 nI cd{C rw=bC?3:(fh<=2?14:9);t lt=bF v aG&O,C w){C Y=0;aD(E,O)A(jT(E)&&++Y>=w)bY;d(e,fh){ew hL w;A(bC&&w<J)aD(E,hb[w])jT(E);lt(fD[w],rw)m bC)ft Z=e7 bS&aa[fk]nI;
lt(gR[G],6);A(an)lt(d6?lP[G]:eK,8);A(o(gS)<(bC?3:p4))ft Z=e7 nI;}C fr=gK&&G==1?o(gS):g(p4,o(gS));ef(gS,fr);d(B,fr){bc gS[dS;oT(M,ni[M],ng[M],nh[M])fW cK cG q W h5=(o(cK)>gM);A(h5)db=n;C mc=h5?gM:o(cK);fo aU A(h5){d(B,o(cK))fo.b4(-hN ax+(kU?r1*gO(hN Q&o7)bJ),B);
ef(fo,gM);}gU aU bx aU gU.f3(mc);t iq=bF W a4,bs<af>&O y a4){O aU O.f3(mc b1;iq(fL,ms);iq(bG,mq);iq(bC,mr);iq(kh,mp);iq(d6,mn);d(e,mc){v t&K=cK[h5?fo[e].dX:e];C ie=o(bx)x h5&&!bG){pm bx.z(dj[k])cd{bq aU pm bq.b4(-dj[k].K,k);C fr=g(o(bq),qF);ef(bq,fr);d(V,fr)bx.z(dj[bq[V].dX]);
}gU.z({K.Q,K.aC,K.ax,ie,o(bx)-ie,-1,(f6)-1});A(fL){af F=hi[K.M];F.dy(K.F);ms.z(F);A(bG){af f=fJ[K.M];f.gl(K.F);aD(O,cI[K.F])A(m3[O].oO(F cP)f.dy(O);mq.z(f)m bC){af N=aa[K.M],f;N.gl(K.F);iK f bS=j3 bS&~F bS;aD(c,hb[K.F])A(f iF!N iF!fq[c].f4(f cP)N.dy(c);
aD(c,is[K.F])A(f iF!N iF!gJ[c].f4(f cP)N.dy(c);mr.z(N)m kh){af f=kL[K.M];f.gl(hV[K.F]);mp.z(f)m d6){af f=hg[K.M];f.gl(b6[K.F]);mn.z(f)fW fL)hi.bW(ms);A(bG)fJ.bW(mq);A(bC)aa.bW(mr);A(kh)kL.bW(mp);A(d6)hg.bW(mn)m nY)*nY=b2()-fC;A(bx cG q A(kg)*kg=!db;
fo aU d(B,o(bx))fo.b4(-bx[B].K,B);eE(cx(fo));A(nV.N){lA();nV.N=h;}W eY=!gy&&!db,kT=h;C aj=g(o(fo),eY?8:24);bk cA=-1.0L;S aY=1LL<<62;av ca a7;d(e,aj){C B=fo[e].dX,M=bx[B].M;ca[0]=ca[J+1]=J;ca[J]=bx[B].w;eZ(G,J-1,1){ca[G]=m9[G][M];M=mB[G][M]m ff)gI(ca+1,ca+J+1);
S aT dB;dg(ca,hG x a2 a0 A(dT)ka(ca,aT);A((eY&&!e)||(!eY&&(dT?(!kT||cA<0||e8(aT)>cA):(!kT&&D<aY)))y dT)cA=e8(aT);bn aY=D;kT=n;cY(mu,ca);ch=Y;jV=k;c8=D;}}T kT;bi q6(dQ fd,H ac,C*mu,kq bu){W eY=h;T lD(b,fd,ac,J<=18?30000:4096,h,mu,ch,jV,c8,l,&eY,bA 0,h)&&eY;
}using qg=W(*)(H,H,H,C*,S&,S&,S&,H);bU W rS(qg kP bu){C X a7;S jR,D=0;W fZ=h;A(kP(bA bA a5,X,aT,l)){fE(X);bl;}H b=dG(aP?fa:50000LL*(J-1)),s=bA r=1e9;cp<9 dD B y!kP(b,2.0e-6,a5,X,aT,l))aL;bl;A(dT){fE(X);A gg>0){H cU=dG(Y);A(eS(cU-b)<=b*1e-9){i1=n;bY(b*gg)<1.0?s:r)=b;
b=pT?iC:cU);A(s>0.0&&r<=s*(1.0+1e-6))aL;ey;dC{H mg=a5,e9=a5*2.0 dB=h bZ K=0;K<28 dD K y!kP(b,2.0e-6,e9 pZ a2=n;bY mg=e9;e9*=2.5 m a2)aA(C K=0;K<12 dD K){H Q=0.5*(mg+e9)x kP(b,2.0e-6,Q pZ e9=Q cd mg=Q;}}H cU=dG(aP?fa:Y);A(eS(cU-b)<=b*1e-5)aL;b=pT?iC:cU);
iL lW(v aG&b5,dQ fn,aG&d4 bu,C cj=-1,C mz=-1,cM*c5 fT,cM*d2 fT){C G=o(b5)x G){d4 aU T n m G==1){d4=b5;ai}C K=G+1;H g3=1e-6;cM Q(K*K,0.0);A(cj>=0&&cj<J)dt{H c=aS(cj,b5[B],b);Q[G*K+B]nE m mz>=0&&mz<J)dt{H c=aS(b5[B],mz,b);Q[B*K+G]nE;}dt aN b5[B];d(V,G)A(B!=V&&!eh[E][b5 c3){
H c=aS(E,b5[V],b)-fn*h3[E][b5 c3;Q[B*K+V]nE;}}H ho=g3*40.0;dt{Q[B*K+B]=1e18;d(V,G)A(B!=V&&eh[b5 ae[b5 c3)Q[B*K+V]=ho;}Q[G*K+G]=1e18;aG aw x jH(K,K,Q,aw,l,c5,d2)q aG b3(K,-1);cw dI;d(B,K)A(b3[B]<0){aG D bZ Z=B;b3[Z]<0;Z=aw[Z]){b3[Z]=1;D.z(Z);}dI.z(co(D));}
aA(C F=o(dI);F>1 bH;--F){bc-1,a=-1,Z=-1,a1=-1;H ao=1e30;d(B,o(dI))A(!dI[B]cG&&(M<0||dI[B]bD<dI[M]bD))M=B;v t&aa=dI[M];C ib=o(aa);d(bd,o(dI))A(bd!=M&&!dI[bd]cG){v t&gm=dI[bd];C s=o(gm);d(B,ib)aN aa[B],d5=aa[(B+1)%ib];H hi=Q[E*K+d5];d(V,s){C O=gm[V],pK=gm[(V+1)%s];
H j=Q[E*K+pK]+Q[O*K+d5]-hi-Q[O*K+pK];A(j<ao){ao=j;a=bd;Z=B;a1=V;}}aJ a<0)aL;v t&gm=dI[a];C s=o(gm);aG gD;gD.f3(s+ib);aR(e,0,a1)gD.z(gm[e]);dx(e,ib)gD.z(aa[(Z+e)%ib]);br(e,a1+1,s)gD.z(gm[e]);dI[a]=co(gD);dI[M]aU}d4 aU d4 .f3(G);d(j,2)fz D:dI)A(!D cG){bc-1;
d(B,o(D))A(D[B]==G)M=B;A((M>=0)!=(j==0)a0 br(e,(M>=0?1:0),o(D)){C O=D[((M>=0?M:0)+e)%D bD];A(O<G)d4 .z(b5[O]b1 T o(d4)==G;am lT(C*X y!aW||J<=2)T;S aT;kR(X,aT);C e4=0;W kD=(dT);bk ax=kD?e8(aT):-1.0L;S aY=D;br(f,1,J){C a4=X[f],K=X[f+1],w=X[f==1?J:f-1];Y+=be[w][a4]-be[a4][K];
k+=bv[w][a4]-bv[a4][K];D+=(jj-ap[a4])*ay[a4]-ap[a4]*(ix-ay[a4]);A(dT){bk M=e8(aT)x kD||M>ax){kD=n;ax=M;e4=f;aY=D;}bX!kD&&D<aY){aY=D;e4=f;aJ e4>0)rotate(X+1,X+1+e4,X+J+1);}W mW(b8,v cW&rx,dQ ac hH ry bu);bU bM k1(C*X){l3 X);eF||ar>bh(1.035))T;H dO em 35&&ar>a8 eu{
pg=0,aY=0;H e4 eH;dx(F,J)aN P.ab,s=aM,r=aH;aD(c,c9[E])s=i(s,P.cc+1);ky r=g(r,P.cc-1);aR(D,s,r)A(D!=F){hE F,D,en);S Y,k,G;jS(P,en,Y,k,G);A(G>=0 a0 H f=(b*Y hF k-a5*G)/(-G*a5);A(f>e4&&iH){e4=f;hW=Z;jY=a1;jZ=bo;cC=Y;di=k;aY=G fW hW<0)aL;P.l9(hW,jY,jZ,cC,di,aY);
dO}eF){cY(X,P.X);dr}bi je(b8,v cW&a3,dQ ac hH l,W&bV,W&b3){bV=b3=h;C aK=o(a3);A(aK<2||aK>13||fu q C F=a3 .front().cZ,N=a3 .back().dX,kX=P.d9,k0=P.dN;W qD=(dP==aK);C d3[13],jC[13],eY[13],dl[13],cf[13];S ee[13],cm[13];aq af eD[13],hc[13];aO gQ[13]={},ns[13]={
};iG{C Z=a3[B].cZ,a1=a3[dS;d3[B]=a1-Z+1;jC[B]=bb Z];eY[B]=bb a1];ee[B]=P.bm[a1]-P.bm[Z-1];cm[B]=P.cR[a1]-P.cR[Z-1];ew F,f=N-d3[B]+1;eD[B]dq hc[B]dq d(e,d3[B])aN bb Z+e];w=i(w,aM-e);f=g(f,aH-e);eD[B]ds hc[B]l0}dl[B]=w;cf[B]=f;}iG d(V,B)A(eD[V].f4(hc[B]cP){
gQ[B]fw V;ns[V]fw B m qD)iG{dl[B]=i(dl[B],F+gO(gQ aV);cf[B]=g(cf[B],N-gO(ns aV);A(dl[B]>cf[B]q}av aX a7,eU a7;S cC=dU,di=P.dW,aY=ar;W f5=h;t cb=bF bT a){W fA=n;d(e,aK)A(a[e]!=e){fA=h;aL m fA){b3=n;T;}cY(aX,P.X);bc F;d(e,aK)aR(G,a3[a[e]].cZ,a3[a[e]].dX)aX[M++]=cq;
n3)T cs>a8)bV=n;A(o6(aT,cC,di,aY,aI)){cC=Y;di=k;aY=D;f5=n;cY(eU,aX b1;t lH=bt B,C V)->H{T aI?0.0:aS(B==aK?kX:eY[B],V==aK+1?k0:jC[V],b);};{H hX[14][14],pL[14],fN[14];iG{pL[B]=lH(aK,B);fN[B]=lH(B,aK+1);d(V,aK)hX[eo=B==V?-1e18:lH(B,V);}C gN=1<<aK;v H eT eH;aq H as[(1<<13)*13];
aq iV c0[(1<<13)*13];av jk[1<<13];aq S jl[1<<13];fj(as,as+gN*aK,eT);jk[0]=0;jl[0]=0;br(Q,1,gN){ew Q&-Q,B=jW(w);jk[Q]=jk[Q^w]+d3[B];jl[Q]=jl[Q^w]+ee[B];}iG A(!gQ[B]&&F>=dl[B]&&F<=cf aV as[(1<<B)*aK+B]=pL[B];br(Q,1,gN-1){bc F+jk[Q],dM=(gN-1)^Q;W j9=h bZ Z=dM fP A(M>cf[jW(Z)]){
j9=n;aL m j9 a0 v H*ha=&as[Q*aK];C gs[14],D=0 bZ Z=Q fP{ew jW(Z);A(ha[w]>ge)gs[D++]=w m!D a0 S rl=jl[Q]bZ Z=dM fP aN jW(Z);A(M<dl[E]||M>cf[E]||(Q&(C)gQ[E])!=(C)gQ[E]a0 H eW=-ac*rl*cm[E],ao=eT;C aZ=-1;d(e,D){ew gs[e];H O=ha[w]+hX[w][E]nJ aZ=w;aJ aZ>=0){C B=(Q|(1<<E))*aK+E;
A(ao+eW>as aV{as[B]=ao+eW;c0[B]=(iV)aZ;}}}}C a4=gN-1,w=-1;H ao=eT;iG A(as[a4*aK+B]>ge&&as[a4*aK+B]+fN[B]>ao){ao=as[a4*aK+B]+fN[B];w=B m w<0 q C a[14]bZ e=aK-1,D=a4;e>=0;--e){a[e]=w;bc c0[D*aK+w];D^=1<<w;w=M;}cb(a)m!f5 q hu(P.X+F,eU+F,g0(C)*(dP));P.g4(cC-dU,di-P.dW,aY-ar,dE;
dr ai bi rV(b8,v cW&a3,H b hH l){W bV=h,b3=h;A(aI)T je(P,a3,bA a5,n,l,bV,b3);H ac=ar>=bh(0.96)?kN():a5;A(je(P,a3,b,ac,h,l pa je(P,a3,b,i(a5,ac*0.35),h,l,kl||!bV q aA(H Q:{2.5,8.0,25.0,90.0}y fu)aL;A(je(P,a3,b,ac*Q,h,l,kl||!bV)bY eG}bU cW oL(cO,aG b0){eE(cx(b0));
b0 .erase(unique(cx(b0)),b0 .fv;cW mS;C D=F;aD(Z,b0)A(Z>=D&&Z<N){mS.b4(D,Z);D=Z+1;}mS.b4(D,N);T mS;}bU cW m0(v b8,cO,C aK,H b,W aI,e1&aF,C ml){C g9=dP;aK=g(aK,g9);ei fg;fg.f3(g9-1);br(G,F,N)aN cq,O=iB+1];H K=aI?0.0:(aS(E,O,b));A(ml!=0&&ad*gc>fy*au)K-=(kv)*a5*20.0;
A(ml==2)K+=nD 0.6);fg.b4(K,G);}aG b0;A(ml==3&&o(fg)>aK-1){C mA=g(o(fg),3*(aK-1));ef(fg,mA);d(B,mA)bW(fg[B],fg[b9 B,mA-1)])cd ef(fg,aK-1);d(B,aK-1)b0 .z(fg[dS);T oL(F,N,co(b0));}bU C rQ(v b8,v cW&rE,cW&d4,W*de){dh(de eL(W)fS;d4 aU af mx,d5;mx dq d5 dq C ip=0;
aA(t[K,k]:rE y o(d4)>=130)aL;A(K<1||k>J||K>k||de[K-1]||de[k+1]a0 C g9=k-K+1;A(o(d4)+1>J-(ip+g9)+1 a0 W cy=h;l4 aN bb M];A(de[M]||dJ[E]||mx fQ){cy=n;aL;aJ cy a0 af lV,bw;lV dq bw dq l4 aN bb M];lV ds bw l0 bw.g2(cT[E]cP m bw.f4(d5 cP a0 d4 .b4(K,k);d5 .g2(lV cP;
mx.g2(bw cP;ip+=g9;l4 de[M]=n;}eE(cx(d4));T ip;bi mW(b8,v cW&ha,dQ ac hH bP bu){aq W de a7;cW aZ;C ip=rQ(P,ha,aZ,de),G=o(aZ);A(G<2 q A(kV)aR(M,aZ.front().cZ,aZ.back().dX)A(dJ[bb M]]q av cn a7,m2 ah,ch[p],oC[p],oD[p],fG a7,lv a7,eQ a7;aq S cD[p],bp[p],ee a7,cm a7,kc a7,kd a7;
C Q=0;dx(M,J)A(!de[M]){m2[bb M]]=Q;cn[Q++]=bb M];}C cF=Q+1;A(G>cF q fj(fG,fG+cF,-1)bZ M=1,B=0,Y=0;M<=J;++M y B<G&&M==aZ[B].cZ){ch[B]=Y;fG[Y]=B++m!de[M])++Y;}C s=0,r=Q;A(kV){eZ(Y,ch[0]-1,0)A(dJ[cn[Y]]){s=Y+1;bY br(Y,ch[G-1],Q)A(dJ[cn[Y]]){r=Y;bY}C aj=r-s+1;
A(aj<G q dt{t[K,k]=aZ[B];cD[B]=P.bm[k]-P.bm[K-1];bp[B]=P.cR[k]-P.cR[K-1];ew s,f=r;l4{aD(c,c9[P.X[M]])A(P.cc<K)w=i(w,m2[c]+1);aD(c,cI[P.X[M]])A(P.cc>k)f=g(f,m2[c]);}oC[B]=w;oD[B]=f;}ee[0]=kc[0]=cm[Q]=kd[Q]=0;d(B,Q){ee[c2=ee[B]+ap[cn ae;kc[c2=kc[B]+(fG[B]>=0?cD[fG ae:0);
}eZ(B,Q-1,0){cm[B]=cm[c2+ay[cn ae;kd[B]=kd[c2+(fG[c2>=0?bp[fG[c2]:0);}aA(C Y=0,F=0;Y<cF;++Y){lv[Y]=Y+1+F;A(fG[Y]>=0)F+=aZ[fG[Y]].dX-aZ[fG[Y]].cZ+1;}cM hv(G*aj,1e18);C pF=g(ip,10);dt{t[K,k]=aZ[B];C qG=bb K],cz=bb k];aR(Y,oC[B],oD[B]){A(!aW&&Y!=ch aV{W a2=n;
aR(e,0,k-K)aN bb K+e];A(lv[Y]+e+pF<aM||lv[Y]+e-pF>aH){a2=h;aL;aJ!a2 a0}C oR=Y?cn[Y-1]:J,c0=Y<Q?cn[Y]:J;H bf=aI?0.0:(aS(oR,qG,b)+aS(cz,c0,b)-aS(oR,c0,b));H bV=ee[Y]+bP*(kc[Y]-(ch[B]<Y?cD[B]:0));H jt=cm[Y]+bP*(kd[Y]-(ch[B]>Y?bp[B]:0));
hv[B*aj+(Y-s)]=-(bf-ac*(bp[B]*bV+cD[B]*jt)b1 aG lO x jH(G,aj,hv,lO,l)q W fA=n;dt A(lO[B]+s!=ch aV fA=h;A(fA q fj(eQ,eQ+cF,-1);dt eQ[lO[B]+s]=B;av aX a7;aX[0]=aX[J+1]=J;bc 1;d(Y,cF){A(eQ[Y]>=0)aR(Z,aZ[eQ[Y]].cZ,aZ[eQ[Y]].dX)aX[M++]=bb Z];
A(Y<Q)aX[M++]=cn[Y]m M!=J+1 q n3||!o6(aT,gV,aI)q P.ez(aX);dr ai}aG gx(v b8,H b,C me);bU W q3(b8,cO,v char*fb,dQ ac,W&bV,W&b3){bV=b3=h;C d3=dP;A(d3<3 q av ci[p],dZ[p],by[p],cU hK S jp ah,jq ah;bc 0,a=0;fO(fb[G]?ci[M++]:dZ[a++])=cq x M||!a||(fU*(a+1)>32768 q jp[0]=jq[0]=0;
d(B,M){jp[c2=jp[B]+ap[ci ae;by[B]=0;}d(V,a){jq[V+1]=jq[V]+ap[dZ c3;cU[V]=0 m ck)d(B,M)d(V,a){A(cE[ci ae.dw(dZ[V]))by[B]=V+1;bn A(cE[dZ c3 .dw(ci aV)cU[V]=i(cU[V],B+1);}C cn=a+1,mv=(fU*cn*2;v H eT eH;aq H as[65536];aq iV c0[65536];fj(as,as+mv,eT);
C kX=P.d9,k0=P.dN x by[0]&&aB[ci[0]]<=F&&F<=a6[ci[0]])as[cn*2]=aS(kX,ci[0],b)x cU[0]&&aB[dZ[0]]<=F&&F<=a6[dZ[0]])as[3]=aS(kX,dZ[0],b);aR(B,0,M)aR(V,0,a){A((!B&&!V)||(B==M&&V==a)a0 C ax=(B*cn+V)*2;H iW=B?as[ax]:eT,iX=V?as[ax+1]:eT;
W ie=iW>ge,eA=iX>ge x ie&&!eA a0 C bQ=F+B+V,qw=B?ci[B-1]:J,qx=V?dZ[V-1]:J;S bL=jp[B]+jq[V];t og=bt c,C cK){H ao=ie?iW+aS(qw,c,b):eT;iV cz=0;A(eA){H O=iX+aS(qx,c,b)nJ cz=1;}}H pB=ao-ac*(ay[c]*bL);A(pB>as[cK]){as[cK]=pB;c0[cK]=cz;}};
A(B<M&&V>=by[B]&&aB[ci ae<=bQ&&bQ<=a6[ci ae)og(ci[B],((B+1)*cn+V)*2);A(V<a&&B>=cU[V]&&aB[dZ c3<=bQ&&bQ<=a6[dZ c3)og(dZ[V],(B*cn+V+1)*2+1);}C ho=(M*cn+a)*2;H hm=as[ho]>ge?as[ho]+aS(ci[M-1],k0,b):eT;H jD=as[ho+1]>ge?as[ho+1]+aS(dZ[a-1],k0,b):eT;A(hm<ge&&jD<ge q C K=jD>hm,gU=M,nj=a;
av aX a7;cY(aX,P.X);W fA=n;eZ(G,N,F){iV bQ=c0[(gU*cn+nj)*2+K];C O=K?dZ[--nj]:ci[--gU];A(O!=cq)fA=h;aX[G]=O;K=(C)bQ m fA){b3=n;eG}n3 q A(D>a8){bV=n;eG}eF&&!j5(aT,gV)q hu(P.X+F,aX+F,g0(C)*d3);P.g4(Y-dU,k-P.dW,D-ar,dE;dr ai bi rh(b8,cO,v char*fb,dQ l){H ac=ar>=bh(0.99)?kN():a5;
W bV=h,b3=h;A(kt,ac pa kt,i(a5,ac*0.35),kl||!bV q H s=ac,r=ac*2.5 bZ K=0;K<5 dD K y kt,r,bV,b3))ai A(!bV)aL;s=r;r*=3.0 m!bV)aA(C K=0;K<4 dD K){H h2=iC;A(kt,h2,bV,b3))ai(bV?s:r)=h2;}eG bi rc(b8,H&b bu,e1&aF,W cV y J<6||fu q km;aq char fb a7;t mM=bF cO y!rh(P,F,N,fb,b,l)q bl;
dO ai};t m5=bF cO,C Z,C a1){F=i(1,F);N=ba N);ew dP,M=a1-Z+1,a=w-M;A(w<4||M<1||a<1||(fU*(a+1)>32000 q n5 w);aR(G,Z,a1)fb[G]=1;T mM(dE;};C aK=(aW||ej>=80)?g(75,i(16,J/4)):g(48,i(12,ej/2));em(cV?10:6)bH eu{t i9=gx(P,b,16)dB=h;cp<g(o(i9),e?4:(cV?8:5))&&!a2 dD B){
C Q=i9[B],F=i(1,Q-aK+1),N=ba Q+aK),E=X[Q],O=X[Q+1];d(V,g(3,c1[E]))ek[dz[E]c3;A(M>Q&&M-Q<=125)N=i(N,ba M+6));}d(V,g(3,cu[O]))ek[e6[O]c3;A(M<=Q&&Q-M<=125)F=g(F,i(1,M-6));}bO((Q-F+2)*(N-Q+1)>32000 y Q-F>N-Q)++F;bn--N m m5(F,N,F,Q)){a2=n;bY kw 2,c1[E])&&!a2 dD V)ek[dz[E]c3;
A(M<Q&&Q-M<=85){C a=31000/(Q-fU-2,Z=i(1,M-12);a2=m5(Z,ba Q+g(aK,i(8,a-(M-Z)))),M,Q-1 b1 kw 2,cu[O])&&!a2 dD V)ek[e6[O]c3;A(M>Q+1&&M-Q-1<=85){C a=31000/(M-Q)-2,a1=ba M+12);a2=m5(i(1,Q-g(aK,i(8,a-(a1-fU))+1),a1,Q+1,M-1)fW!a2)aL m ck&&!dd)em(cV?4:2)bH eu aN X[dn)],D=E;
aG bB={E};bO(o(bB)<36&&!c9[D]cG){D=c9[D][ak(o(c9[D]))];bB.z(D);}D=E;bO(o(bB)<36&&!cI[D]cG){D=cI[D][ak(o(cI[D]))];bB.z(D);}bc o(bB);A(M<3 a0 C s=J,r=1;aD(Z,bB){s=g(s,bN[Z]);r=i(r,bN[Z]);}C Q=ba M+30000/(fU),F=i(1,s-i(0,Q-(r-s+1))/2),N=ba F+Q-1);F=i(1,N-Q+1);
n5(dP));aD(Z,bB)A(bN[Z]>=F&&bN[Z]<=N)fb[bN[Z]]=1;mM(dE m iM{bc g(24,i(6,J/20)),Q=ba M+28000/(fU),F=Q>=J?1:dn-Q+1),N=ba F+Q-1);ei O;O.f3(dP);fO O.b4(aS(X[cQ,bj,b)+aS(bj,X[du,b)+nD 0.5),G);C G=g(M,o(O)/2);A(G>=2){ef(O,G);n5(dP));dt fb[O[dS]=1;mM(dE;}iL oE(b8,cO,dQ rm bu){
C Q=dP;A(Q<8||Q>180||fu q A(!aW){fO A(aB[cq]>F||a6[cq]<N q af j;j dq fO aN cq;A(j fQ q j.g2(cT[E]cP;}}aG b5(P.X+F,P.X+N+1),b6 x lW(b5,b,rm,b6,l,P.d9,P.dN)q av aX a7;cY(aX,P.X);d(B,Q)aX[F+B]=b6[B];S aT dB x dg(aX,hG q eF&&!j5(aT,gV)q P.ez(aX);dr ai}bU aG gx(v b8,H b,C rZ y J<2)T{
};ei O;O.f3(J-1);br(G,1,J)A(!(dJ[cq]&&dJ[iB+1]]))O.b4(nK,G);A(O cG)br(G,1,J)O.b4(nK,G);C fr=g(rZ,o(O));ef(O,fr,n);aG f;f.f3(fr);d(B,fr)f.z(O[dS);T f;}dL qm{iO&K;H b,me;C d1[7]={},rU=0;W f4(C aQ,H jE){C hs=C(min_element(d1,d1+aQ)-d1);C F=d1[hs];S oG=cr[F],bL=0;
C oM[7],oN[7];br(B,1,aQ){C Z=d1[(hs+1)%aQ],a1=J;d(V,aQ)A(d1[V]>Z&&d1[V]<a1){a1=d1[V];hs=V m a1==J q oM[B]=Z;oN[B]=a1;bL+=(oG-cr[Z])*(eO[a1]-eO[Z]);oG+=cr[a1]-cr[Z]m jE<=a5*bL||K.dv+bL>a8 q gr a;cY(a bE,K.X);br(B,1,aQ)aR(V,oM[B]+1,oN[B])a[++F]=K.X[V]x fE(a bE)q K.ez(a bE);
b=dG(K.ex);ai bi od(C aQ,H jE y(++rU&511)==0 dp>=me)ai C G=d1[aQ-1],E=K.bj;jE-=aS(E,K.X[du,b);A(aQ>=5&&(aQ&1)){H j=jE+aS(E,K.X[d1[0]+1],b);A(j>0.0&&f4(aQ,j))T n m aQ>=7 q d(B,g(aQ<3?12:5,c1[E])){C O=dz[E][B],N=K.bN[O]-1 x N||find(d1,d1+aQ,N)!=d1+aQ a0 H cF=jE+aS(E,O,b);
A(cF<0 a0 d1[aQ]=N;A(od(aQ+1,cF))ai}eG}bM rL(){aA(C G:gx(K,b,160)y b2()>=me)T;d1[0]=G;od(1,0.0 b1};bU W qv(b8,H&b,W gn,eP)nB q bT X=P.X;t lj=bF){dr dO ai};S al;hE N,D,en)cs>N?(D<=a6[b7]):(D>=aB[ab])){jS(P,en,al)kr iH){kx T lj();aJ gn&&N>F&&(D>N?(D<=a6[ab]):(D>=aB[b7]))){
qc(P,F,N,D,al)kr P.qM(F,N,D)){P.qr(F,N,D,al);T lj();aJ gn&&D>N+1&&N>F){S Y,k,G;P.k5(el;P.k5(N+1,D,Y,k,G);bK+=Y;cS+=k;bL+=G;f0(d9,b7,d9,ab,bK,cS);f0(ab,X[D],b7,dN,bK,cS);f0(dN,n4,bK,cS)kr P.kG(dE&&P.kG(N+1,D)){gI(P.X+F,P.X+N+1);gI(P.X+N+1,P.X+D+1);P.g4(al,F,D);
P.kQ();T lj(b1 eG bi rM(b8 bu,C az=18 y J<4 q km,gn=(dm>0.35);A(gn)P.kQ();H dO t cy=gx(P,b,16);t hT=bF eP){T qv(P,b,gn,F,N,D);};t cb=bt s,C r,W hA)aN X[s],O=X[r];d(V,g(az,cu[E])){C a=bN[e6[E]c3;l2 a>r?a:a+1))ai}d(V,g(az,c1[O])){C a=bN[dz[O]c3;l2 a<s?a:a-1))T n m hA){
aD(D,cy)l2 D>r?D:D+1))ai l2 1)||hT(s,r,J))ai}eG};ku{C Z=ab;d(B,g(az,c1[Z]))pd aC=cb(F+1,M-1,n);bn A(M<F&&B<g(az,8)){aD(D,cy)A(!aC&&D>=M&&D<F)aC=hT(M,D,F)x aC&&M>1)kw az,c1[X[M-1]])&&!aC;++V){C a=bN[dz[X[M-1]]c3-1 pf m!aC&&F<J)kw az,cu[X[F+1]])&&!aC;++V){C a=bN[e6[X[F+1]]c3 pf;
aJ aC){bl;bY}}em g(o(cy),18)bH eu ct=cy[e];A(F<1||F>=J a0 C Z=ab;d(B,g(8,c1[Z]))pd{aA(C D=M;D<=J pc bZ D=1;D<=F pc;bX M<F)aA(C a=M;a<F&&!aC;++a)aC=hT(M,a,F);A(aC){bl;bY}}aA(C N=2;N<=J dD N){C O=b7;d(B,g(az,cu[O]))ek[e6[O]ae;A(M<N-1&&cb(M+1,N-1,h)){bl;bY}}
T fZ d8 qb(v b8,eP,C a[3],C aw[3],S&bK,S&cS,S&bL){eN=F;dA=N;eJ=D;aw[0]=bb D];aw[1]=P.ab;aw[2]=P.b7;A(pX])m dA>eJ){bW(dA,eJ);bW(aw[1],aw[2])m pX]);}t kS=bt B){T B==eN?aw[0]:(B==dA?aw[1]:(B==eJ?aw[2]:P.X aV);};C b3[6]={eN-1,eN,dA-1,dA,eJ-1,eJ};C d5=(C)(unique(b3,b3+6)-b3);
bK=cS=0;d(e,d5){C G=b3[e];bK+=be[kS(G)][kS(G+1)]-be[cq][iB+1]];cS+=bv[kS(G)][kS(G+1)]-bv[cq][iB+1]];}S eA=P.bm[dA-1]-P.bm[eN],ec=P.cR[dA-1]-P.cR[eN],h4=P.bm[eJ-1]-P.bm[dA],bz=P.cR[eJ-1]-P.cR[dA];t ne=bt r0,C n0,C n1){
T ap[r0]*(ec+bz+ay[n0]+ay[n1])+ap[n0]*(bz+ay[n1])+ay[n0]*eA+ay[n1]*(eA+h4);};bL=ne(aw[0],aw[1],aw[2])-ne(bb eN],bb dA],bb eJ])bR W qL(v b8,v C a[3],v C aw[3]y!ck)ai t dK=bt c){T c==aw[0]?eN:(c==aw[1]?dA:(c==aw[2]?eJ:P.cc));};d(e,3){
aD(c,cI[aw[e]])A(dK(c)<=a[e]q aD(c,c9[aw[e]])A(dK(c)>=a[e]q}ai bi rN(b8 bu,C az=14 y J<3 q km;H dO aA(C F=1;F<=J dD F){C iU=ab;A(dJ[iU]a0 d(qB,g(az,cu[iU])){C N=bN[e6[iU][qB]]+1;A(N<1||N>J||N==F||N<aB[iU]||N>a6[iU]a0 C hA=b7;A(dJ[hA]a0 d(qC,g(az,cu[hA])){
C D=bN[e6[hA][qC]]+1 cs<1||D>J||D==F||D==N||D<aB[hA]||D>a6[hA]a0 C fM=X[D];A(F<aB[fM]||F>a6[fM]||dJ[fM]a0 C a[3],aw[3];S al;qb(P,F,N,D,a,aw,al)kr qL(P,a,aw)){bb eN]=aw[0];bb dA]=aw[1];bb eJ]=aw[2];P.g4(al,eN,eJ);dr dO bl;goto ro;}}}ro:;iL hZ(b8 hH l,W g7=h){
km;H dO t i8=bF){eF){dr dO}};t kC=bF hD)->W{A(aI)T bL<0;A(ar+bL>a8 q T ar>a8||nO(P,al,b);}bZ bQ=0;bQ<4 dD bQ){W f5=h;C rk=(aI||g7)?g(J-1,20):g(J-1,6)bZ F=1;F<=J dD F)aN ab x jQ){pg=0,aY=0;H ax eH;t iT=bt D y D<1||D>J||D==F||D<aM||D>aH)T;hE F,kn x kC(al))T;
H K=b*bK hF cS-a5*bL;A(K>ax&&iH){ax=K;hW=Z;jY=a1;jZ=bo;cC=bK;di=cS;aY=bL;}};d(B,cu[E])ek[e6[E]ae;iT(M<F?M+1:M);}d(B,c1[E])ek[dz[E]ae;iT(M>F?M-1:M)m hW>0){P.l9(hW,jY,jZ,cC,di,aY);i8();f5=bl;ey;}}aA(C d3=(aI||g7?1:2);d3<=rk&&F+d3-1<=J;++d3){C N=F+d3-1,O=b7;
W c7=h;t jg=bt D)->W nB||(D>N?D>fV:D<aM)q hE N,kn x kC(al)||!iH q kx i8();ai};A(aI||g7){C b6=(J>250&&d3>5)?2:1,h1=ba fV),iZ=i(1,aM);br(G,F,N)h1=g(h1,a6[bj]+N-G);aR(G,N+1,h1)A(G-d3<aB[bj]){h1=G-1;bY aA(C D=N+1;D<=h1&&!c7;D+=b6)c7=jg(D);aR(G,F+1,N)iZ=i(iZ,aB[bj]-(G-F));
eZ(G,F-1,iZ)A(G+d3>a6[bj]){iZ=G+1;bY aA(C D=F-1;D>=iZ&&!c7;D-=b6)c7=jg(D)cd{cp<g(cu[E],24)&&!c7;++B)ek[e6[E]ae;c7=jg(M>N?M:fU;}cp<g(c1[O],24)&&!c7;++B)ek[dz[O]ae;c7=jg(M<F?M:M-1);aJ c7){f5=bl;bY}}ku aN ab,ia=ba aH);aR(N,F+1,ia)A(aB[b7]<=F){S al;lh(P,el;A(kC(al)&&P.la(dE){
P.lM(el;i8();f5=bl;E=ab;ia=ba aH)fW!jQ&&(!dd||g7||kH<=0)c4 W aC=rM(P,l,dd?10:(g7?20:14));A(aC){f5=bl;i8();}kH=aC?0:2;bX kH>0)--kH;A((dm>0.45||aI||g7||kJ<=0)c4 P.kQ();W aC=h;t m4=bF cO y N<=F+1||N>a6[ab]||F<aB[b7]q S al;nR(P,el;A(kC(al)&&P.kG(dE){P.oB(el;P.kQ();
i8();aC=f5=bl;ai}eG}x aI&&dm>0.45){ku aN ab;d(B,g(24,c1[E]))ek[dz[E]ae;A(M>F+1&&m4(F+1,M))aL;A(M<F-1&&m4(M+1,F))bY aJ!aC||g7||aI)ku aR(N,F+2,J){A(N>a6[ab])aL;m4(dE;}kJ=aC?0:5;bX kJ>0)--kJ x jQ&&(dd||mZ||g7||kI<=0)c4 W aC=rN(P,l,(dd||mZ)?16:10);A(aC){f5=bl;
i8();}kI=aC?0:5;bX kI>0)--kI x f5)bY T fZ;bi ra(b8,H&b,ko;A(aW){aq v C rO[]={2,3,4,6,8};em(cV?22:10)bH eu{C b6=b9 ba 22),ba cV?160:95)),F;A(an&&e<6&&J>=30){C az=rO[ak(5)],rj=b9 1,az-1)*J/az;F=d0(rj-b6/2+b9-8,8),1,J-b6+1)cd F=dn-b6+1);H fn=(an&&(e&1))?(e%4==1?0.35:1.5)bJ;
A(oE(P,F,F+b6-1,b,fn,l)){bl;dO}dC{cW jd bZ K=1;K<=J;){af j{};C k=K;bO(k<=J&&!j.dw(bb k])&&!dJ[bb k]]){j.g2(cT[bb k]]cP;++k m k-1>=K+1)jd.b4(K,k-1);K=(k==K)?K+1:k;}em g(o(jd),cV?16:6)bH eu{t[F,N]=jd[ak(o(jd))];A(dP<8 a0 A(dP>100){F=b9 F,N-80);N=F+80;}
H fn=an?(e%3==0?0.0:(e%3==1?0.35:1.2))bJ;A(oE(P,F,N,b,fn,l)){bl;dO}}iL rb(b8 hH&b,ko;H ac=ar>=bh(0.99)?kN():a5;t pH=bF v cW&aZ,H bP y aZ bD<2)T;A(mW(P,aZ,b,aI?a5:ac,aI,bP,l)||(!aI&&ar>=bh(0.90)bH&&mW(P,aZ,b,i(a5*4.0,ac*3.5),h,bP,l))){bl;dO}};C s=1,r=J;A(kV){
C Q=0;aA(t[K,k]:my)A(k-K+1>Q){Q=k-K+1;s=K;r=k m Q<10 q}C eD=r-s+1,jJ=g(eD/3,aW?(cV?120:70):g(40,i(6,ej/2)));A(jJ<2 q t dk=bt G){T aS(iB-1],cq,b)+nK;};cW aZ;ei O;t mw=bF ei&a,C G,H bP){ef(a,G);aZ aU dt aZ.b4(a[dS,a[dS);pH(aZ,bP);};A(an&&!aI){
jM O.b4((ap[cq]*(H)ix+ay[cq]*(H)jj)*(1.0+0.05*aF.jU()),G);eE(cx(O))x ak(2))mw(O,g(eD,jJ*2),0.5);bn{bc i(4,eD/3);ei K;d(B,M)K.b4(dk(O[dS),O[dS);mw(K,g(M,b9 10,28)),1.0);aJ!aI c4 O aU jM O.b4(dk(G)+nD 0.4),G);mw(O,g(eD,jJ*2),1.0)m iM{C N=!ak(3)&&eD>=24?2:1;
aZ aU aA(C G=s;G+N-1<=r;G+=N+1)aZ.b4(G,G+N-1)bZ B=o(aZ)-1;B>0;--B)bW(aZ[B],aZ[ak(B+1)]);A(o(aZ)>jJ)aZ.gH(jJ);pH(aZ,ak(2)?1.0 bJ);iL rd(b8 hH&b,ko;t cb=bF v cW&a3 y b2()<l&&rV(P,a3,b,aI,l)){bl;dO}};A(J>=3 c4 C aK=ba cV?12:10),jc=i(2,aK/2);cW a3 bZ F=1;F<=J-aK+1 bH;
F+=jc){a3 aU br(G,F,F+aK)a3 .b4(G,G);cb(a3)m J>aK){a3 aU aR(G,J-aK+1,J)a3 .b4(G,G);cb(a3);aJ J>12 c4 cb(m0(P,1,J,cV?13:12,b,aI,aF,0));cb(m0(P,1,J,12,b,aI,aF,1));t i9=gx(P,b,24);em g(o(i9),cV?10:4)bH eu{aG b0={i9[e]};C rT=aW?J:g(120,i(20,ej/2))bZ V=0;V<o(b0)&&o(b0)<12;
++V){d(j,2)aN bb b0[V]+j],count=j?cu[E]:c1[E];d(B,g(count,10)){bc j?P.bN[e6[E]ae:P.bN[dz[E]ae-1;A(M&&M<J&&abs(M-i9[e])<=rT&&find(cx(b0),M)==b0 .fv{b0 .z(M);bY}aJ o(b0)<4 a0 eE(cx(b0));cb(oL(b0 .front()+1,b0 .back(),b0));}em(cV?16:8)bH eu{C b6=b9 ba 18),J),F=dn-b6+1);
cb(m0(P,F,F+b6-1,cV?b9 11,13):11,b,aI,aF,e%4));}iL ir(b8,W aI,ko;H dO A(!jQ&&J>=6 bH y rc(P,b,g(l,b2()+(hJ)*0.55),aF,cV))bl;A((aW||ej>=60)bH&&ra(P,b,g(l,b2()+(hJ)*0.45),aF,cV))bl m!dd&&J>=10 bH&&(aW||ej>=20)&&rb(P,aI,b,l,aF,cV))bl;A(rd(P,aI,b,l,aF,cV))bl;
T fZ;am oK(b8 bu,e1&aF){av ag a7,eW[p];cY(ag,P.X);t nS=bt&g8,C&ed,S&D){g8=ed=0;S Y,k;d7 ct=ag[G];eW[F]=G;g8+=i(0,aB[F]-G)+i(0,G-a6[F]);}bI nH eW[E]>=eW[O])++ed;kR(ag,aT);};C g8,ed;S D;nS(g8,ed,D);t jC=bt B,C M,S Z){T(Z>a8?(Z-a8)*a5*100.0 bJ)+B*5.0+M*20.0;
};H bx=jC(g8,ed,D),cb=b2()bZ B=0;!aP;++B y(B&255)==0 dp>=l)aL;H fF=2.0*pow(2.5e-4,g(cH(b2()-cb)/i(1e-4,l-cb)));C F=dn),N=dn);A((g8||ed)&&ak(4)){em 8&&F>=aB[ag[F]]&&F<=a6[ag[F]]eu{C G=dn);A(G<aB[ag[G]]||G>a6[ag[G]])F=G;}N=d0(b9 aB[ag[F]],a6[ag[F]]),1,J)m F==N a0 bW(ag[F],ag[N]);
C cK,dK;S aj;nS(cK,dK,aj);H dj=jC(cK,dK,aj);A(dj<=bx||aF.rK()*fF<bx-dj){g8=cK;ed=dK;D=aj;bx=dj x g8&&!ed&&dT&&fE(ag)){P.ez(ag);T;dC bW(ag[F],ag[N]);}am mN(b8 bu,e1&aF,H jf=cH H h9=cH W aI=h){H cb=b2(),nu=l-cb;A(nu<=0.002||J<=2)T;bT X=P.X,*bN=P.bN;t jx=bt E){
T bN[e6[E][aF.oQ(cu[E])]];};t gF=bt E){T bN[dz[E][aF.oQ(c1[E])]];};H i6,lo;A(aI){i6=i(cH 0.02*a8/i(1,J));lo=1e-4 cd{H cz=i(hY*0.55,kj*0.7),hm=hn(gV);cM cF;em 350&&cF bD<180 eu ct=dn),E=ab,D;A(cu[E]&&(e&1)){D=jx(E)cs<F)++D;bX c1[E]){
D=gF(E)cs>F)--D cd D=b9 aM,aH)cs==F||D<aM||D>aH a0 hE F,kn;H hl=hn(dU+bK,P.dW+cS,ar+bL)-hm;A(hl<-1e-9&&hl>-0.2)cF.z(-hl)m cF bD>=16){C a=o(cF)/2;id(cF fX,cF fX+a,cF.fv;cz=cF[a]*0.55;}cz=d0(cz,8e-5,0.04);i6=cz*jf*0.68;lo=g(i6*0.4,i(1.5e-7,cz*0.035*h9));}
H kY=eb,h8=ar>a8?i(50.0,eb*4.0):i(18.0,eb*2.0),fm=bA ma=0.0;t oI=bF){S a=f2+dU;fm=a>0?log((H)a):-30.0;ma=a>0?1.0/a bJ;};oI();t g1=bF gW)->H{A(aI)T-(H)D;H Z=(Y-dU)*ma,gA=(ma>0.0&&eS(Z)<0.04)?(fm+Z*(1.0-Z*(0.5-Z/3.0))):gg>0?log((H)gg)):-30.0);H e=kY+h8*((D-a8)*a5);
T gA-a5*D hF k-(e>0.0?0.5*e*e/h8 bJ);};H kK=g1(gV),fF=i6,h1=log(lo/i6),lG=0.0;C hS=0;S aY=ar;av cv a7;A(aI)cY(cv,X);aq H iY[1025];A(iY[1]==0.0)dx(a,1024)iY[a]=log(a/1024.0);t lq=bF hD)->W{H j=g1(dU+bK,P.dW+cS,ar+bL)-kK;A(j>=0.0)ai A(j<-12.0*fF q aO Z=aF.hf();
C a=(C)(Z>>54);H a4=(Z&0xFFFFFFFFULL)*2.3283064365386963e-10;T(a?iY[a]+a4*(iY[a+1]-iY[a]):log((a4+1e-12)/1024.0))*fF<j;};t lg=bF y aI){kK=-(H)ar;A(ar<aY){aY=ar;cY(cv,X);dC{oI();kK=g1(gV);}dr};t he=bF eP)nB||(D>N?D>a6[b7]:D<aB[ab]))T;hE N,kn;A(lq(al)&&iH){
kx lg(b1;W fM=!jQ;C eV=350,e5=900,j7=960,nf=j7+(dm>0.65?240:(dm>0.35?80:0));C qz=nf+(fM&&!dd?330:0);S ch=dU;C fL=o(iR);t mC=bF){T pe);};t nq=bt E,C&s,C&r){s=aM;r=aH;A(ck){aD(c,c9[E])s=i(s,cc+1);ky r=g(r,cc-1 b1;aG cy=fM?gx(P,dG(dU),44):aG{};aA(aO B=0;;
++B y aI&&ar<=a8)aL x aI&&(B&63)==0){lG+=(ar-a8)*a5;++hS m(B&4095)==0){H dk=b2();A(dk>=l)aL;H c0=(dk-cb)/nu;fF=i6*exp(h1*c0)x aI&&hS>0){H lF=lG/hS;lG=0.0;hS=0;kY=d0(kY+0.35*h8*lF,bA 500.0);A(lF>0.0||(c0>0.88&&ar>a8))h8=g(1e7,h8*(c0>0.88?2.8:1.7));bn A(lF<-0.015)h8=i(8.0,h8*0.82);
kK=g1(gV)m fM&&(B&16383)==0)cy=gx(P,dG(dU),44)x aI&&(B&65535)==0&&llabs(dU-ch)>i(5000LL,(f2+ch)/25)){ch=dU;i2(dG(dU)b1 C Q=ak(qz);A(Q<eV)ct=mC(),E=ab,s,r,D;nq(E,s,r);A(s>=r a0 A n9[E])){A n7[E]){D=jx(E)cs<F)++D cd{D=gF(E)cs>F)--D m D<s||D>r)D=b9 s,r)cd{C j=ak(2)?J:ba i(8,ej/2));
D=b9 i(s,F-j),g(r,F+j));}he(F,F,D);bX Q<e5)ct,N,D=-1,f=ak(100),K=o(cy)x aW&&!aI&&f>=48){C aC=b9 2,ba 4<<ak(4))),M=dn-aC+1);he(M,b9 M,M+aC-2),M+aC-1);ey;bX fM&&K&&f<28){C G=cy[ak(g(K,18))],Z=bj x c1[Z]a0 bc gF(Z);A(M>G+1){F=G+1;N=M-1;bX M<G){C a=K>=2&&!ak(2)?cy[ak(K)]:b9 M,G-1);
F=M;N=(a>=M&&a<G)?a:b9 M,G-1);D=G cd ey;bX K>=3&&f<60){ew ak(100)<70?g(K,18):K,Z=cy[ak(w)],a1=cy[ak(w)];A(Z==a1 a0 A(Z>a1)bW(Z,a1);F=Z+1;N=a1 cd{C Z=ak(100),w=b9 2,i(2,g(J-1,Z<45?5:(Z<78?20:i(2,J/3)))));F=dn-w+1);N=F+w-1;}C E=ab,O=b7 cs<1){A n9[O])){A n7[O]){
bc jx(E);D=M>N?M:M+1 cd{bc gF(O);D=M<F?M:M-1;dC D=(K&&!ak(2))?cy[ak(K)]:b9 aM,fV);}he(F,N,D);bX Q<j7)ct=mC(),E=ab,s,r;nq(E,s,r);A(s>=r a0 C N=(!ak(5)&&F<r)?F+1:(n9[E]))?(n7[E])?jx(E)+1:gF(E)-1):b9 s,r));A(N<s||N>r||N==F a0 A(F>N)bW(dE;A(N>a6[ab]||F<aB[b7]a0 S al;
lh(P,el;A(lq(al)&&P.la(dE){P.lM(el;lg();}bX Q<nf)ct=mC();A(F>=J a0 ew ba a6[ab]);A(w<=F a0 C N=(fM&&dm>0.45&&ak(100)<70&&F>1&&c1[d9])?gF(d9):b9 F+1,ak(2)?g(w,F+i(4,g(60,ej))):w);A(N<=F||N>w||F<aB[b7]a0 S al;nR(P,el;A(lq(al)&&P.kG(dE){P.oB(el;lg();dC{
C Z=dn-1)x c1[X[Z]]a0 C a1=gF(X[Z])-1;A(a1==Z||!a1||!c1[X[a1]]a0 C bo=gF(X[a1])-1;A(Z<a1 y bo>a1)he(Z+1,a1,bo);bn A(bo<Z)he(bo+1,Z,a1);bX a1<bo&&bo<Z)he(a1+1,bo,Z);aJ aI y ar>aY)P.ez(cv);bX aP&&e3>=bh(0.94))eb=d0(0.5*eb+0.5*kY,bA 200.0);bn eb*=0.5;am rI(b8 bu,e1&aF){
eF)T;hZ(P,n,f1(l,0.14),n);eF)T;ir(P,n,f1(l,0.14),aF,n);eF)T;mN(P,l,aF,cH cH n);eF){dr T m iM hZ(P,n,l,n);am r2(b8,e1&aF,C m1 y J<8||m1<=0)T;A(aW&&dm>0.5&&J>=16&&ak(3)!=0){C ec=b9 2,J/3),bz=b9 ec+2,2*J/3),pD=b9 bz+2,J-2);av a9 a7;kp;C a=1;
dx(G,ec)l6 aR(G,pD+1,J)l6 aR(G,bz+1,pD)l6 aR(G,ec+1,bz)l6 S cF,dj,aj dB;dg(a9,cF,dj,aj,a2);A(a2&&aj<=bh(1.04)){P.ez(a9);dr T;}}C lL=0,fL=o(iR);S p0=bh(1.04);em m1*14&&lL<m1 eu{S al x dd&&!ak(2)){
C g9=b9 1,g(i(1,J/6),30)),F=dn-g9+1),N=F+g9-1,D=b9 aB[P.ab],a6[P.b7])cs>=F&&D<=N a0 hE N,D,en);A(iH){jS(P,en,al);A(ar+bL<=p0){kx dr++lL;}dC ct=pe-1);C E=P.ab,r=ba aH);A(ck)ky A(P.cc-1<r)r=P.cc-1;A(F>=J||dJ[E]||r<=F a0 C N=b9 F+1,r);A(dJ[P.b7]a0 A(P.la(dE){
lh(P,el;A(ar+bL<=p0){P.lM(el;dr++lL;}}}}am i0(bT X){aq char bV[1<<16];char*M=bV;d7{A(G>1)*M++ =' ';C O=bj+1,iy=0;char e[8];bO(O){e[iy++]=(char)('0'+O%10);O/=10;}bO(iy)*M++ =e[--iy];}*M++ ='\n';fwrite(bV,1,(size_t)(M-bV),stdout);}dL gh{gr X;S jR,D=0 dB=h,fK=h;
bk b0=-1;C cg=0;};dL o0{H fH,qP;};dL nz{H fH;bT rn;};H nQ hO,C,bM*M){C Q=*(bT)M;T Q==0?-(H)aH*1e6-gb:Q==1?(H)aM*1e6+gb:Q==2?-(H)gb:Q==3?(H)gb:Q==4?-(H)gq[E]:(H)gq[E];}H qY hO c0,C G,bM*M){v t&D=*(v o0*)M;T(c0<J?aS(c0,E,D.fH)bJ)-D.qP*0.002*gq[E]/J+(aH-G<5?1e-4/i(1,aH-G+1)bJ);
}H qW hO c0,C,bM*M){v t&D=*(v nz*)M;T((c0<J&&D.rn[c0]==E)?10.0 bJ)+(c0<J?aS(c0,E,D.fH)bJ)-0.0004*(an?(H)gq[E]:0.5*(aM+aH))/J;}H qZ hO,C,bM*M){T-gq[E]+((e1*)M)->jU()*100.0;am l8(fs,bT F,C cg){gh K;cY(K.X bE,F);K.cg=cg;dg(K.X bE,kz,K.a2)x K.a2)T;K.fK=K.dT;A(K.fK){
K.b0=e8(kz);ka(K.X bE,kz);}aE.z(co(K))bR W qO(v gh&F,v gh&N){T F.fK!=N.fK?F.fK>N.fK:(F.fK?F.b0>N.b0:F.D<N.D);am lz(fs){br(B,1,o(aE)){gh G=co(aE aV;C V=B;bO(V>0&&qO(G,aE[V-1])){aE[V]=co(aE[V-1]);--V;}aE[V]=co(G);}am of(fs,bT a9,dQ l,C cg,C fh,W q9){S aT dB;
dg(a9,hG;A(a2){gX,cg);T;}av aX a7,bQ[p],dK[p];A(ck){H ac=an?(q9?a5*3.0:a5)bJ;d(j,2){cY(aX,a9);d7 bQ[aX[G]]=G;C K=j?-1:1;at aN eg[j?J-1-B:B],Q=j?J+1:0,M=bQ[E];aD(c,(j?cI[E]:c9[E]))Q=j?g(Q,bQ[c]):i(Q,bQ[c]);A(j?(M>Q):(M<Q)){C N=Q,f=j?i(1,aM):ba aH);H ax eH;
S ee=0,cm=0 bZ a=M+K;j?(a>=f):(a<=f);a+=K){C c=aX[a];ee+=ap[c];cm+=ay[c];A(j?(a<=Q):(a>=Q)){C Z=j?aX[a-1]:c,a1=j?c:aX[a+1];S bL=j?(ad*cm-au*ee):(au*ee-ad*cm);H bf=aS(Z,E,b)+aS(E,a1,b)-aS(Z,a1,b)-ac*bL;A(bf>ax){ax=bf;N=a;}}}aA(C G=M;G!=N;G+=K){aX[G]=aX[G+K];
bQ[aX[G]]=G;}aX[N]=E;bQ[E]=N;}}dg(aX,hG;A(a2 y D>a8&&an)k1(aX);l8(aE,aX,cg)fW fh>0){fj(dK,dK+J,-1);br(G,1,J)A(!eh[a9[G]][a9[du])dK[a9[G]]=a9[du;nz hh{b,dK};A(j6(aX,n,qW,&hh,fh,l))l8(aE,aX,cg b1 bU S mL(fs,v aG&fc,H b,C cg bu,cM*ru fT,cM*rv fT y fu)T-1;
aG jv x lW(fc,b,bA jv,l,-1,-1,ru,rv))T-1;S Y=0;cp+1<J;++B)Y+=be[jv ae[jv[c2];av a9 a7;kp;at a9[c2=jv[B];A(aW){lT(a9);gX,cg);A(dm>0.7){gI(a9+1,a9+J+1);lT(a9);gX,cg+100);dC of(aE,a9,b,l,cg,40,h);T Y;am px(fs,v cw&hp,dQ l,C cg,H fn y fu)T;av a9 a7;kp;bc 1;fz Y:hp){
aG K;C k=M>1?a9[M-1]:-1;A(o(Y)<=1||!lW(Y,b,fn,K,l,k,-1))K=Y;aD(E,K)a9[M++]=E m M==J+1)of(aE,a9,b,l,cg,(!gE||!ck)?32:0,n);am oP(fs,dQ l,v cM&c5,v cM&d2){W op=(o(c5)>=J&&o(d2)>=J);aq W de[p];C mo=0;at{de[B]=((ay[B]*jj+ap[B]*ix)*a5<0.02);mo+=de[B];}cM nZ=c5,na=d2;
t k2=bF cw gu,H ac,C cg,H fn,W qu=h y!op||gu bD<2||fu)T;av i7[p];S cD[32],bp[32],bm[32],cm[32];H gz[32],hr[32],eA[32],h4[32]bZ c6=0;c6<4 dD c6){C by=o(gu);A(by<2||by>32)aL;d(D,by){cD[D]=bp[D]=0;aD(E,gu[D]){i7[E]=D;cD[D]+=ad;bp[D]+=au;}}bm[0]=cm[by-1]=0;
br(D,1,by)bm[D]=bm[D-1]+cD[D-1];eZ(D,by-2,0)cm[D]=cm[D+1]+bp[D+1];W k9=(c6==0&&mo>0&&mo<J/2);cw p7(by);C c7=0;bI{d(D,by)gz[D]=hr[D]=eA[D]=h4[D]eH;gZ A(O!=E&&(!k9||!de[O])){C D=i7[O];H hC=aS(O,E,b)+nZ[O],ki=aS(E,O,b)+na[O];A(hC>gz[D]){hr[D]=gz[D];gz[D]=hC;
bX hC>hr[D])hr[D]=hC;A(ki>eA[D]){h4[D]=eA[D];eA[D]=ki;bX ki>h4[D])h4[D]=ki;}C aY=i7[E];H ax eH;d(D,by)A(gz[D]>-1e29){S rr=cD[D]-(i7[E]==D?ad:0),X=bp[D]-(i7[E]==D?au:0);H qp=(qu&&hr[D]>-1e29)?(0.5*(gz[D]+hr[D]+eA[D]+h4[D])):(gz[D]+eA[D]);
H bf=qp-ac*a5*(au*(bm[D]+(rr>>1))+ad*(cm[D]+(X>>1)));A(bf>ax){ax=bf;aY=D;}}c7+=(aY!=i7[E]);p7[aY]fR}gu aU aA(t&Y:p7)A(!Y cG)gu.z(co(Y))x c7)aL m gu bD>=2)hP gu,b,l,cg,fn);};cw a3;cp<J;){C V=B+1;bO(V<J&&ap[bg ae*ay[bg c3==ap[bg c3*ay[bg ae)++V;a3 .b4(bg+B,bg+V);
B=V m a3 bD>=2&&a3 bD<=32){hP a3,b,l,31,0.0);A(a3 bD<=16 y op c4 C K=J+1;cM Q(K*K,0.0),hj,hk;aG f;at{Q[B*K+B]=1e18;d(V,J)A(B!=V)Q[V*K+B]=-aS(B,V,b);}Q[J*K+J]=1e18;A(jH(K,K,Q,f,l,&hj,&hk))at{nZ[iE c5[B]+hk aV;na[iE d2[B]+hj aV;}}k2(a3,cH 30,bA h);k2(a3,cH 130,bA n b1 aA(C az:{
2,3,4,6,8,12,16})A(az*3<=J c4 cw cC;d(B,az)cC.b4(bg+B*J/az,bg+(B+1)*J/az);hP cC,b,l,32+az,0.25);A(az<=3 bH)hP cC,b,l,160+az,1.8);A((az==2&&iu<bh(0.75))||(az>=3&&az<=8)){k2(cC,cH 140+az,0.35,h);A(az<=6)k2(cC,2.2,150+az,0.6,h)m az==8)aA(C a4=0;a4<3 dD a4){
H db=(a4==0?0.005:(a4==1?0.02:0.06))*a8;cw gT;cp<J;){aG Y;S nW=0,nX=0,in=0;bO(B<J)aN bg[B];S gR=ad*nX-au*nW x Y cG&&in+gR>db)aL;in+=gR;nW+=ad;nX+=au;Y fR++B;}gT.z(co(Y))m gT bD>=2&&gT bD<=40)hP gT,b,l,170+a4,0.4 b1 am r3(fs,H&b bu){aG fc(J);iota(cx(fc),0);
cM c5,d2,jh,ji;S gw=mL(aE,fc,b,20,l,&c5,&d2);A(gw>=0&&b*(f2+gw)<0.94 c4 H s=b,r=g(b*25.0,dG(gw));bk cA=aP?cX:-1.0L;cp<(aW?7:4)&&r>s*(aW?1.015:1.05)bH;++B){H Q=iC;S Y=mL(aE,fc,Q,29,l,&jh,&ji);A(Y<0)aL;(Q*gg)<1.0?s:r)=Q eM&&cX>cA){cA=cX;c5=jh;d2=ji;}}b=iC;
A(aW bH&&mL(aE,fc,b,29,l,&jh,&ji)>=0){c5=co(jh);d2=co(ji);aJ aW&&an&&J>=20)oP(aE,b,l,c5,d2)x aW c4 t iT=bF v cw&hp,C jf y hp bD<2||fu)T;bc 1,bP=0;fz Y:hp){C K=o(Y),r=M+K-1;bP=i(bP,K);aD(E,Y)A(aM>r||aH<M)T;M=r+1 m M!=J+1||bP<4)T;hP hp,b,l,jf,an?0.25 bJ);A(an&&bP>=24 c4 cw a3;
W b6=h;fz Y:hp){C K=o(Y);W mX=(K>=24);A(mX&&ck){af j{};aD(E,Y)j.g2(cT[E]cP;aD(E,Y)A(j fQ){mX=h;aL;aJ!mX){a3 .z(Y);ey;}b6=n;t F=Y;eE(F bE,F bE+K,iQ);a3 .b4(F fX,F fX+K/2);a3 .b4(F fX+K/2,F.fv m b6)hP a3,b,l,jf+2,0.35 b1;C oq=0 x gE){av fI a7,fJ a7;dh(fI eL(C)fS;
dh(fJ eL(C)fS;at{++fI[aB ae;++fJ[a6 ae;}d7{fI[G]+=fI[cQ;fJ[G]+=fJ[cQ;}cw jF;C ed=0;d7 A(fI[G]==G&&fJ[G]==G){aG N;at A(aB[B]>ed&&a6[B]<=G)N.z(B);jF.z(co(N));ed=G m jF bD>=2&&jF bD<=40){oq=o(jF);iT(jF,50);aJ ck c4 C Q=*max_element(g6,g6+J);A(Q>=1&&Q<=30&&Q+1!=oq){
cw fm(Q+1);at fm[g6 ae.z(B);iT(fm,56);aJ an&&J>=20&&iz<=J&&gE&&!cl bH)oP(aE,b,f1(l,0.22),c5,d2 b1 W hz(bT h6,bT hw,H b);bU bM rA(fs,H b,W c6,e1&aF){av a9 a7,eU a7;H l=dR*0.56,ea<=64?g(0.95,dH*0.25):g(1.32,dH*0.34));W qU=(!aW&&(c6||(an&&ea<=64)))||(aW&&c6&&an);
A(qU c4 H cv=aP?eq:b,md=0.02;S jR,D=0;W kf=h;C qK=i(512,96000000/i(1,J*36));t hU=bF H gP,H ac,C qJ,W gy,C rW,H rg,C qq,W ff,C*pC fT y fu q W E=h;H nt=0.0 x lD(gP,2.0e-6,ac,g(qJ,qK),gy,a9,aT,l,&E,rg,qq,ff,&nt)q md=i(0.008,nt)cs>a8&&an){k1(a9)dB;dg(a9,hG;}gX,rW);
kf=E;A(pC)cY(pC,a9);ai};A(ea<=64){C gk=d0(450000/i(1,J*i(8,ea)),220,900);H mi=(c6&&an)?0.5 bJ,mm=an?a5 bJ;C j4=c6?2:0;t kA=bF H F){T c6?F bJ;};W f9=hU(kA(cv),mm,gk,n,70,mi,c6?1:0,h,eU);H go=md eM)cv=eq;C fe=gk x kf c4 fe=d0((C)(gk*((hJ)*0.45/go)),gk+120,ea<=40?18000:4000);
f9=hU(kA(cv),mm,fe,n,71,mi,j4,h,eU)||f9 eM)cv=eq m f9&&kf&&dT c4 H kB=dG(Y);W qA=(a8==eX);cp<(c6?3:1)bH;++B y!hU(kA(kB),a5,i(3000,fe),qA,73+B,bA 0,h)||!kf||D>a8)aL x c6){i1=n;bY H cU=dG(Y);A(eS(cU-kB)<=kB*1e-7){i1=n;bY kB=cU;
aJ!i1 c4 C lY=d0((C)(gk*((hJ)*0.85/go)),220,g(fe,2400));A(hU(kA(cv),mm,lY,n,72,mi,j4,n)&&f9)hz(eU,a9,cv);A(an&&c6 c4 gf a5*3.0,g(1100,gk*2),n,76,cH 2,h)eM&&e3>=bh(0.96)bH)gf a5*10.0,g(900,gk*2),n,77,cH 2,h);}dC{H qa=l;l=f1(l,0.52);W p1=!aW&&hU(b,bA 1400,n,78,bA-1,h);
l=qa;C gv=aW?180:(cl?320:(ea<=120?640:380));H rC=mT>bh(0.95)?5.0:(mT>bh(0.85)?2.0:1.0);H jm=an?(cl?a5*rC:a5)bJ,rf=an?(cl?0.0:0.75)bJ;bk ca=aP?cX:-1.0L;W f9=gf jm,gv,n,70,rf,cl?0:1,h,eU);H go=md;S oz=D;
W rY=f9&&ca>0.0L&&(aW?(D>a8||e8(aT)<ca*0.992L):((!cl||p1)&&dT&&e8(aT)<ca*0.975L))eM)cv=eq x rY c4 H f=hJ;C nP=(C)(gv*(f*0.45/go)),ic=(C)(gv*(f*0.80/go)),fe=gv,j4=cl?0:2;H p6=cl?((!f9||oz>a8)?jm*1.8:i(a5,jm*(oz<bh(0.995)?0.65:0.80))):jm;H p5=an?(cl?0.0:1.0)bJ;
A(nP>=gv+60||(cl&&ic>=220)){fe=d0(nP,g(ic,cl?220:gv+60),g(ic,cl?1400:2200));f9=gf p6,fe,n,71,p5,j4,h,eU)||f9 eM)cv=eq;}H gG=hJ;A(gG>=go*0.40){C lY=d0((C)(gv*(gG*0.85/go)),180,g(fe,cl?1100:1600));
A(gf p6,lY,n,72,p5,j4,n)&&f9)hz(eU,a9,cv)m an&&!cl&&aP&&e3>=bh(0.96)bH)gf a5*3.5,g(1000,fe),n,76,cH 2,h);A(dd&&aP&&an&&!p1){l=dR*0.64,1.05)dB=gf 2*a5,800,n,79,cH 2,n,eU);A(gf 2*a5,720,n,79,cH 2,h)&&a2)hz(eU,a9,cv b1 aJ aE cG){gh K;K.X[0]=K.X[J+1]=J;at K.X[c2=eg[B];
dg(K.X bE,kz,K.a2);aE.z(co(K));}lz(aE)x aP){oS(n,dR*0.52,0.15));lb();A(ck)nl(dR*0.56,0.12));H fp=dR*0.62,0.22)bZ a=0;a<3 dp<fp;++a){C Q=a==0?4:(a==1?2:5);A(j6(a9,a<2,nQ,&Q,128,fp))gX,80+a);}lz(aE)bZ f=0;!aP dp<dH*0.90;++f){C hs=g(f,o(aE)-1);
l3 aE[hs].X bE)x aE[hs].a2)oK(P,dR*0.94,0.6),aF);bn{rI(P,dR*0.90,0.45),aF);eF&&fE(P.X))aL;A(f>=2&&!aP)oK(P,dR*0.94,0.6),aF)m f>=6&&!aP dp<dH*0.88&&j6(a9,n,qZ,&aF,32,dR*0.90,0.08))){gX,85+f);lz(aE)fW aP&&an&&e3>=bh(0.988)){H ax=bA hm=hn(fa,lS,0);fz aa:aE)A(!aa.fK&&aa.a2&&aa.D>e3){
H nm=(aa.D-e3)*a5,hl=hn(aa.Y,aa.k,0)-hm;A(nm>1e-4&&hl>0.0)ax=i(ax,hl/nm);}eb=d0(ax-cH bA 40.0);A(e3>=bh(0.995))eb=i(eb,3.0);}bi hz(bT h6,bT hw,H b){av g5 a7,lI[p][2],fC[p][2],a9 a7;aq S cC[p][2],di[p][2],aY[p][2];aq int8_t pE[p][2],bB[p];C Q=0,j=0;g5[0]=0;
aO pQ=0,pR=0,hc=0,om=0;d7{pQ^=kk[h6[G]];pR^=kk[hw[G]];hc+=n2[h6[G]];om+=n2[hw[G]];A(pQ==pR&&hc==om)g5[++Q]=G m Q<2 q S pN=i4;d(B,Q){C s=g5[B]+1,r=g5[c2;jM A(h6[G]!=hw[G]){++j;bY d(D,2){bT a=D?hw:h6;S Z=pN,aa=0,jR;jM aN a[G];aa+=au*Z+i5[E]*ad;Z+=ad;A(G<r){
Y+=be[E][a[du];k+=bv[E][a[du];}}cC[eI=Y;di[eI=k;aY[eI=aa;lI[eI=a[s];fC[eI=a[r];}jM pN+=ap[h6[G]]m j<2 q kp;W fZ=h;bk cA=aP?cX:-1.0L;t mG=bF H ac,S&c8,W&eB)->W{t iw=bt B,C D){T b*cC[eI hF di[eI-ac*aY[eI;};H as[2]={iw(0,0),iw(0,1)};br(B,1,Q){H b5[2];d(D,2){
H iW=as[0]+aS(fC[B-1][0],lI[eI,b),iX=as[1]+aS(fC[B-1][1],lI[eI,b);pE[eI=iX>iW;b5[D]=i(iW,iX)+iw(B,D);}as[0]=b5[0];as[1]=b5[1];}C D=as[1]>as[0],e0=0;eZ(B,Q-1,0){bB[B]=(int8_t)D;e0|=1<<D;A(B)D=pE[eI m e0!=3){c8=0;eB=h;eG}
d(B,Q)hu(a9+g5[B]+1,(bB[B]?hw:h6)+g5[B]+1,g0(C)*(g5[c2-g5 aV);S Y,k dB;dg(a9,Y,k,c8,a2);eB=a2&&c8<=a8;A(eB){ka(a9,Y,k,c8);bk M=e8(Y,k,c8);A(M>cA){cA=M;bl;}}T a2;};S c8=0;W eB=h;A(mG(a5,c8,eB)&&!eB&&c8>a8){H s=a5,r=a5*2.5 bZ K=0;K<10&&!eB;++K){mG(r,c8,eB)x eB){
s=r;r*=3.0;aJ eB)d(K,6){H h2=iC;mG(h2,c8,eB);(eB?r:s)=h2;}}T fZ;am rH(C ju bu){gr oe=l7,d4,s,r,ob;C oa=ju<2?13:22;W io=ju&1;d7 aN oe[G];ob[E]=io?J+1-G:G;s[E]=aM;r[E]=aH;aM=i(aM,G-oa);aH=g(aH,G+oa);}S aT;H gP=eq;
H ac=io&&e3>bh(0.99)?g(kN(),5*a5):a5 dB=lD(gP,2e-6,ac,ju<2?480:300,h,d4 bE,aT,l,nullptr,bA 0,io,nullptr,ob bE,hY*(ju<2?0.12:0.23));bI{aM=s[E];aH=r[E]m a2)hz(d4 bE,oe bE,gP);am rB(fs,H b,W c6,e1&aF y c6)i2(aP?eq:b);C cz=(!aE cG&&aE[0].fK)?aE[0].cg:0;bs<gr>gL eM)gL.z(l7);
fz aa:aE y!aa.fK&&aP)ey dB=n;fz K:gL){C j=0;d7 j+=(K[G]!=aa.bj);A(j<i(4,J/10)){a2=h;aL;aJ a2){gL.z(aa.X);A(gL bD>=4)aL;aJ gL cG)gL.z(aE[0].X);bs<pair<bk,gr>>bq;t k3=bF v b8 y ar>a8)T;H F=dG(dU);fz k:bq)hz(P.X,k.dX bE,F);bk b0=e8(gV);C h2=i(6,J/15),fI=-1,bw=J+1,fN=-1;
d(B,o(bq)){C j=0;d7 j+=(bq[dS[G]!=cq);A(j<bw){bw=j;fI=B m fN<0||bq[B].cZ<bq[fN].cZ)fN=B;}t e0=bF){gr Z;cY(Z bE,P.X);T make_pair(b0,Z);};A(bw<h2 y fI>=0&&b0>bq[fI].cZ+1e-12L)bq[fI]=e0();bX o(bq)<6)bq.z(e0());bn A(fN>=0&&b0>bq[fN].cZ+1e-12L)bq[fN]=e0();};H l=dR*0.54,0.24);
cp<o(gL)bH;++B){H K=f1(l,B?0.045:0.12);l3 gL[B]bE);eF){hZ(P,h,b2()+(K-b2())*0.55,h);ir(P,h,K,aF,h);k3(P);aJ aP&&c6)i2(eq);W lN=((cz>=20&&cz<60)||(cz>=120&&cz<180))&&aW&&!an&&dm<=0.70;W mP=(eX>=bh(0.997))||(i3>J/2)eM&&((!lN&&!dd&&!mP)||dm>0.65)dp<dH*0.72){
W aC=(dm>0.65);H E=aC?g(1.57,(dH-b2())*0.75):g(2.38,(dH-b2())*0.81);A(E>0.04){l3 dF);mN(P,b2()+E,aF,aC?0.65:0.55,aC?0.15:0.30);A(ar>a8&&ar<=bh(1.04)){k1(P.X);P.mH();}eF dp<dH-0.05){hZ(P,h,dR-0.04,0.08),h);
k3(P)m c6)i2(eq b1 H oF=(lN||mP)?0.06:(dd?0.16:0.22),cf=(lN||mP)?0.12:(dd?0.28:0.45);l=dH-0.01;iO ag;hQ aP?dF:aE[0].X bE);S fm=fa;bk kZ=cX;C a3=0,eC=0;H mv[]={0.30,0.70,1.35};C iy[]={0,3,7};bO(iM{++eC;A(c6&&aP&&J>=40 dp+0.14<l y!aW&&ea>25&&eC%4==2&&eC<16)rH(eC/4,f1(l,0.26));
A(ej>=50&&eC%5==1&&eC<18&&(aW||eC>1)){hQ dF);qm{ag,eq,f1(l,0.065)}.rL(b1 H gA=hJ;A(gA<0.012)aL;H K=g(0.24,gA),it=b2()+K;A(a3>=2&&eC%3==2&&bq bD>=2){aG Y;d(B,o(bq))A(!aP||bq[B].cZ>=cX*0.985L)Y.z(B);A(Y bD>=2)hQ bq[Y[ak(o(Y))]].dX bE);bn A(aP)hQ dF);bX aP)hQ dF);
C G=(eC-1)%3,bQ=iy[G]+(a3>=3?g(10,a3):0);A(bQ>0&&eC>1)r2(ag,aF,g(bQ,i(4,g(20,J/8))));H gp=(a3>=3&&eC%3==0)?i(cf,0.42):cf;bk fp=cX;A(gp>0.04)mN(ag,b2()+K*gp,aF,mv[G],0.25);W oH=aP&&cX>fp+1e-12L;fp=cX;A(ag.dv>a8&&ag.dv<=bh(1.04)){k1(ag.X);ag.mH()m ag.dv<=a8 dp<it){
hZ(ag,h,b2()+(it-b2())*0.50,a3>=2||eC==1);ir(ag,h,it,aF,n);k3(ag);bX aP dp<it){hQ dF);ir(ag,h,it,aF,n);k3(ag);}W hC=aP&&cX>fp+1e-12L;A(oH||(gp>=0.12&&hC&&bQ>0))cf=g(0.65,cf*1.25+0.06);bn A(gp>0.04)cf=i(oF,cf*0.78);A(hC&&!oH&&!bQ)cf=i(oF,cf*0.88)eM&&cX>kZ+1e-12L){
kZ=cX;a3=0;A(c6&&llabs(fa-fm)>i(2000LL,(f2+fm)/50)){fm=fa;i2(eq);dC{++a3 eM c4 hQ dF);hZ(ag,h,f1(l,0.05),a3%2==0);ir(ag,h,f1(l,0.06),aF,n);A(cX>kZ+1e-12L){kZ=cX;a3=0;aJ a3>=8)a3=0;}}av a9 a7;A(aW&&aP){cY(a9,dF);lT(a9);fE(a9)m aP){S aT dB x dg(dF,hG){aP=h;
fz aa:aE)A(fE(aa.X bE))bY}}}C main(){using namespace rR;o2=ll::now();aq ql eQ;J=(C)es;A(J<=0)T 0;i4=es;a8=es;hR=(J+63)>>6;a5=1.0/a8;at{o4[B]=eQ.mk();ap[B]=es;ay[B]=es;i5[B]=es;f2+=o4[B];lk+=ay[B]*i4+i5[B]*ap[B];jj+=ap[B];ix+=ay[B];}lp=f2+100000LL*(J-1);at d(V,J)be[eo=eQ.mk();
at d(V,J)bv[eo=(f6)eQ.mk();iz=(C)es;m8 .gH(iz);d(B,iz)aN(C)es-1,O=(C)es-1;m8[B]={E,O};cI[jL;c9[O]fR}at{m6[B]=aB[B]=(C)es;m7[B]=a6[B]=(C)es m J==1){C M[3]={1,0,1};i0(M);T 0 m J==2){C ec[4]={2,0,1,2},bz[4]={2,1,0,2};fE(ec);fE(bz);i0(aP?dF:ec);T 0;}
e1 aF(0x2291A20261217ULL^(aO)(J*1000003+iz)^(aO)a8);at{kk[B]=aF.hf();n2[B]=aF.hf();}iota(bg,bg+J,0);eE(bg,bg+J,iQ);S mJ=0;{S hh=i4,oc=i4;iu=0;at aN bg[B],O=bg[J-1-B];gb=B;iu+=au*hh+i5[E]*ad;hh+=ad;mJ+=gc*oc+i5[O]*fy;oc+=fy;}}an=((mJ-iu)*a5>0.002)||(mJ>a8);
oS(h,g(dH*0.08,0.25));lb();S pG=0;at pG+=a6[B]-aB[B]+1;ej=(C)(pG/J);mZ=(ej<=i(12,J/5));ea=0;d7{C D=0;at A(aB[B]<=G&&a6[B]>=G)++D;ea=i(ea,D);}gE=n;cp<J&&gE;++B)A(m6[B]>1||m7[B]<J)gE=h;aW=!ck&&gE;H ov=1.0/i(cH(H)(f2+50000LL*(J-1)));{H ok=0,ol=0,on=0,f8=1e30,bP eH;
C dc=0,jc=J>200?2:1;cp<J;B+=jc)aA(C V=B+1;V<J;V+=jc){H F=aS(B,V,ov),N=aS(V,B,ov);ok+=F+N;ol+=F*F+N*N;on+=eS(F-N);f8=g({f8,F,N});bP=i({bP,F,N});dc+=2 m dc){H Q=ok/dc,k8=sqrt(i(bA ol/dc-Q*Q));kj=k8>1e-12?k8:(bP-f8);dm=k8>1e-12?d0(1.0-(on/(dc/2))/(1.5*k8),bA 1.0)bJ;
}}W fi=(kj>1e-12)x fi){cp<J&&!fi;++B)d(V,J)A(B!=V&&(be[eo||bv[eo)){fi=n;aL;aJ J<=18||ea<=14){rS(q6,g(dH*0.50,1.5))eM&&i1){i0(dF);T 0;aJ ck)nl(dR*0.20,0.35));bn at gq[B]=hV[B];bs<gh>aE;C a9 a7;H l=dR*0.22,0.30);hu(gi,ck?eg bE:bg,g0(C)*J);S aY=1LL<<62;
d(B,6)A((B<4||ck)&&(B<2||iM&&j6(a9,!(B&1),nQ,&B,B<2?0:64,l)){gX,B+1)x aE cG&&aE.back().D<aY){aY=aE.back().D;hu(gi,a9+1,g0(C)*J);aJ!aW&&an)nd();A(fi)qN();S gD=0;at{kW Q=0;d(V,J)A(!eh[eo)Q=i(Q,be[eo);gD+=Q;}H b=dG(gD);A(fi){i2(b);H qQ[]={bA 0.25,cH 4.0,16.0}
;cp<(an?5:2)dp<dH*0.22;++B){o0 D{b,qQ[B]};A(j6(a9,n,qY,&D,32,dH*0.25))gX,10+B);aJ!fi&&aP&&e3<=eX){i0(dF);T 0;}l=dR*0.30,0.50);A(fi bH)r3(aE,b,l);rA(aE,b,fi,aF)eM&&i1){i0(dF);T 0;}rB(aE,b,fi,aF);i0(aP?dF:aE[0].X bE);T 0;}
