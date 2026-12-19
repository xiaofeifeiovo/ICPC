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
#define bT __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bT __attribute__((noinline))
#else
#define bT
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
#define bl else
#define bL void
#define z push_back
#define aq static
#define aK break
#define ey continue
#define dU inline
#define pu data
#define nS clear
#define iS long
#define br vector
#define dW second
#define b3 emplace_back
#define px size
#define bN while
#define bV swap
#define g2 sizeof
#define nU begin
#define pw empty
#define cZ first
#define f4 reserve
#define py move
#define df memset
#define dI clamp
#define dH struct
#define eQ fabs
#define eB sort
#define f7 int16_t
#define fk fill
#define gS __builtin_popcountll
#define gL resize
#define gM reverse
#define hx memcpy
#define ij nth_element
#define ia uint8_t
#define kE __builtin_ctz
#define kF __builtin_ctzll
#define kS constexpr
#define d(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define aB(i,v) for(int i:v)
#define du(i,n) for(int i=1;i<=(n);++i)
#define bp(i,a,b) for(int i=(a);i<(b);++i)
#define cx(v) v.begin(),v.end()
#define eY(i,a,b) for(int i=(a);i>=(b);--i)
#define ak bJ,cS,bK
#define bG &&b1()<l
#define dl &&b1()
#define el Z,a1,bm
#define cM C E,C N
#define aT Y,k,D
#define al }bT bL
#define q )T h;
#define eF T h;
#define as d(B,J)
#define em b=dE(P.ex);
#define ad ap[F]
#define co aA(C B=0;B
#define am P.ds
#define at ax[F]
#define a8 [p+2]
#define bH d(F,J)
#define bi X[G]
#define iF P.X[G
#define bC .pu()
#define aU .nS();
#define aH a5[F]
#define b8 aN.pv(
#define fQ ;Z;Z&=Z-1)
#define aL aC[F]
#define bh }bT W
#define cn std::py
#define ej aA(C f=0;f<
#define fv d(c,hV)aA(aO
#define aM {C F=
#define bs aN.nT
#define gX P.ex,P.dV,am
#define ku w C*X=P.X,*bM=P.bM;W fa=h
#define ab X[E]
#define bX }bl A(
#define d6 du(G,J)
#define eE A(am<=a7
#define hE S bJ,S cS,S bK
#define ah [p+1]
#define d7 ;}dU bL
#define bQ ;}dU
#define d8 X[E-1]
#define gY S Y,S k,S D
#define ek aR(G,E,N)
#define bR .c[c]
#define bt [&](C
#define kv D,el);S ak;jZ(P,el,ak)
#define n ;}A(
#define aI }}A(
#define bB .px()
#define ks H l,dy&aN,W dF){W fa=h
#define dN X[N+1]
#define fu br<gk>&aE
#define ei {C M=bM
#define b6 X[N]
#define b7 iT&P
#define kt bU,b2))T m;A(b2
#define dk b8 1,J
#define nB S aT;W a2;de(aX,aT,a2);A(!a2
#define cP bM[c]
#define au aq C
#define eq E,N,ak)
#define er eP.pz()
#define nI F]bR;Q;Q&=Q-1){C O=gm(c,Q)
#define l1 aA(C E=1;E<J bG;++E)
#define fS *(J+2))
#define dR B].dW
#define nJ aR(F,0,J)aR(O,0,J)
#define l2 ad*ax[O]-ap[O]*at
#define ae [B]]
#define ai T m;
#define nK {A(D<1||D>J||(D>=E&&D<=N)
#define bj iS H
#define dp .dv(F);
#define dq d(B,G)
#define cp fa=m
#define iH aB(O,dz[F])
#define dS D<=a7
#define gZ lH(aE,a9
#define ga ,Y,k);f1
#define hF C el;q6(E,
#define cq P.bi
#define fz cH.nU()
#define nL S&Y,S&k,S&G){w C*X=K.X
#define fT =nullptr
#define cN ,hV)
#define dn q1(P);
#define dO N-E+1
#define en dE(fb)
#define dP H b,H
#define kw a9[0]=a9[J+1]=J
#define dQ f2(dG
#define nG aB(O,(cd?cG[F]:bv[F]))
#define cE .pw()
#define c1 B+1]
#define bI :0.0
#define fR .z(F);
#define nH ((!bs(2)&&ez[F])||!cV
#define kx S&ch,S&ja,S&c7
#define ky ;A(nV(P,ak,b)&&
#define iG sqrt(s*r)
#define bZ ;aA(C
#define cO G-1]
#define fy |=1ULL<<
#define eo E][N]
#define eH =-1e30
#define kz aB(c,cG[X[G]])
#define l0 qB(P,E,N,fc,b
#define ep ;using
#define aV [B])
#define d9 a[1]
#define eG B][D]
#define fw b1()>=l
#define nC X[D+1],X[D],X[D+1]
#define fx end())
#define nD =-c;g5=j(g5,eQ(c))
#define nE ;bN(D>='0'&&D<='9'){
#define bD [&](
#define bY aK;}
#define dm .q0();
#define nF df(fc+E,0,g2(char)*
#define fU .dt(F)
#define es B][V]
#define eJ iU[G]
#define cs K.bk
#define dA ;W a2
#define et F][O]
#define ct }}bl
#define iL P.q3(el)
#define v ;A(!
#define c2 [V]]
#define eK ,0,g2
#define nM cT[F].f5(cC[O]cN)
#define jS X+E,X+N+1
#define dB bG;++
#define dC E,N)
#define eL ;A(aP
#define jT aR(B,0,J)
#define l6 K.Y,K.k,K.D
#define l7 .g4(cC[F]cN;
#define cu ;A(D
#define cQ ;}bl
#define eM a[0]
#define eN K.cR
#define hI bs(100)
#define l8 cC[F].dt(O)
#define nN aN.jY()*j(1e-4,hb*
#define l3 aA(C V=0;V<g
#define dT P.ex
#define cr {C E
#define gf D=hW()
#define l4 P.lI(el,ak);
#define y ){A(
#define bE 0.0,
#define iI B]=0.5*(
#define iJ .dt(c)&&
#define pb (cU>s&&cU<r)?cU:((s>0.0&&r<1e8)
#define jP ].f5(dM cN
#define g0 ap[O]
#define jQ F].z(O)
#define bS w C*
#define bc C M=
#define g1 aA(w t&
#define jR aR(G,s,r)
#define l5 aB(c,cG[F])
#define hH ,W aG,H
#define eI a[2]
#define iK d(B,aJ)
#define pc (eN[D]-eN[N]);f1(d8,dN,d8,ab ga
#define pd ;H ao;S dd;C c8;A(qC(M,ao,dd,c8)
#define pe j(0LL,a4(F,x)-aw[F])+j(0LL,a4
#define pf eM>d9){bV(eM,d9);bV(av[0],av[1
#define gg eR*0.5
#define pa aB(O,(cd?cG[b9]:bv[b9]))--bJ[O
#define hG -2.0e-6*
#define ba g(J,
#define bb P.X[
#define cF 1.0,
#define dr G+1]
#define gb d(O,J)
#define gc f4(J)
#define gd hZ[F]
#define ge ax[O]
#define gh ez[F]
#define hT aT,a2)
#define gi hY(cv,
#define iP d(c,hV)
#define jW Y=0,k=0
#define nP bR fQ jX(gm(c,Z))
#define nQ ;A(O>ao){ao=O;
#define po C ha=-1,jc=-1,jd=-1;S cA=0,dg
#define eO cM,C D
#define dD lG bC
#define pp *expl(-(bj)D/(bj)a7)*expl(-2.0e-6L*(bj
#define iQ }T fa;bh
#define pq f bC+f bB,iV);aB(F,f)gw[F]=cJ++
#define lE ;as aM gl[B];
#define lF a9[a++]=cq;
#define bu ,H l
#define ev [E-1]
#define iR b1()<l)
#define ew C x=
#define gj (f3+Y
#define pr aU bH cr=i?c:F,N=i?F:c v ef[eo
#define ps nJ A(a2(F,O)){H c=i7(F,O,g5)
#define nR aS(cq,iF+1],b)
#define pt aA(C k=K.bd;k>=0;k=dh[k].aQ)
#define c3 bG){
#define fZ .nU()
#define fW aC[O]
#define fX M+1)
#define hN l-b1()
#define a0 )ey;
#define b0 );}}
#define eu ;++f)
#define ph ,kt&&ac>a6*1.15&&am<bW(0.995)&&
#define pi {dx[c9[dR]=P;qD[D++]=c9[dR;
#define jU q9,q8,q7
#define pj aR(G,N+1,D)A(G-i8<aC[bi]q
#define pk &&!aD;++D)aD=hX(E+1,M-1,D)
#define iM 1;b9=m
#define iN cV[F])
#define iO (w iT&K
#define nO aB(O,cG[F])A(
#define lD aR(M,K,k)
#define fY a5[O]
#define hO [p];aq
#define jV aG&&qA()
#define pl ei[dw[Z]ae;W aD=h;A(M>E+1)
#define pm (gv>0&&fN>0)?iW[bs(fN)]:dk
#define pn ;A(a>=M&&a<E)aD=hX(M,a,E)
#define hP ax[E]
#define hQ g3[f].
#define hR cI[B].
#define hS (C F,C
#define hJ q5(aE,
#define hK ag.f0(
#define fV ;}aI
#define l9 A(hX(s,r,
#define lA iT P;P.f0(
#define hL q2[G]
#define pg ,X,aT,l))aK;A(dS){fF(X);
#define lB ,aN,dF))cp
#define hM bs(2)
#define lC )){cp;em}
#define hU q4[D]
namespace rT{using namespace std ep S=iS iS ep aO=unsigned iS iS ep ki=uint32_t ep kc=int32_t ep lu=chrono::steady_clock ep aF=br<C>ep cK=br<H>ep cW=br<pair<C,C>>ep eg=br<pair<H,C>>ep cw=br<br<C>>;kS C p=500,qw=8,lv=64 ep gx=array<C,p+2>;template<class fG>dU C o(w fG&O){
T(C)O bB d7 ed(eg&O,C G,W K=h){C aQ=o(O);A(G<aQ)ij(O fZ,O fZ+G,O.fx;A(K)eB(O fZ,O fZ+g(G,aQ));}lu::time_point o9;kS H dG=(H)TIME_LIMIT_SEC;dU H b1(){T chrono::duration<H>(lu::now()-o9).count()bQ H f2(H D,H i){T g(D,b1()+i);}dH qt{aq kS size_t oC=1<<20;char N[oC];
size_t B=0,aQ=0;dU char hW(y B>=aQ){aQ=fread(N,1,oC,stdin);B=0 v aQ)T 0;}T N[B++]bQ S pz(){char gf;bN(D&&D<=' ')gf;S O=0 nE O=O*10+(D-'0');gf;}T O bQ kc ms(){char gf;bN(D&&D<=' ')gf;kc O=0,a4=0;C i=0 nE O=O*10+(D-'0');gf n D=='.'){gf nE A(i<3){a4=a4*10+(D-'0');
++i;}gf;}}bN(i<3){a4*=10;++i;}T O*1000+a4;}};dH dy{aO K[4];explicit dy(aO rR=0x9e3779b97f4a7c15ULL){t fC=[](aO&Z){aO bm=(Z+=0x9e3779b97f4a7c15ULL);bm=(bm^(bm>>30))*0xbf58476d1ce4e5b9ULL;bm=(bm^(bm>>27))*0x94d049bb133111ebULL;T bm^(bm>>31);};d(B,4)K[B]=fC(rR);
}aq dU aO oq(aO Z,C G){T(Z<<G)|(Z>>(64-G))bQ aO hi(){w aO e=oq(K[1]*5,7)*9,f=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=f;K[3]=oq(K[3],45);T e bQ C nT(C aQ){T(C)(((ki)hi()*(aO)aQ)>>32)bQ C pv(C s,C r){T s+nT(r-s+1)bQ H jY(){
T(hi()>>11)*(1.0/9007199254740992.0)bQ H rM(){H F=jY();T log(F<1e-18?1e-18:F)bQ C oX(C db){aO Z=hi();ki e=(ki)(((Z>>32)*100)>>32);T(C)(((Z&0xFFFFFFFFULL)*(ki)g(e<30?1:(e<65?4:(e<90?12:db)),db))>>32 b0;dH af{aO c[qw];dU bL q0(){df(c eK(c))d7 dv(C B){c[B>>6]fy(B&63)d7 gr(C B){
c[B>>6]&=~(1ULL<<(B&63))bQ W dt(C B)w{T(c[B>>6]>>(B&63))&1ULL d7 g4(w af&bd,C di){d(B,di)c[B]|=bd.c[B]bQ W f5(w af&bd,C di)w{d(B,di)A(c[B]&bd.c aV ai eF}dU W pM(w af&bd,C di)w{aO E=0;d(B,di)E|=c[B]&~bd.c[B];T E==0 bQ C sa(C di)w{C D=0;d(B,di)D+=gS(c aV;T D;
}};C J,j6,hV;S i9,a7,lt,kg,j5,j2=0,eW=0,f3=0,lx=0;H a6=bE fA=0.0;dU H kT(){T(1.0+fA)*a6;}kc oB ah,be ah ah;f7 bw ah ah;S ap ah,ax ah,iA ah,lO[p];C mE[p],mF[p],aC[p],a5[p];cW mG;af cC[p],cT[p];W ef[p][p],dK[p],k3 a8;aF cG[p],bv[p],ee,iW;cW n6;C bg[p],hZ[p],gw[p],gA[p],gl[p];
H k1[p];W cl=h;S jf ah,jg ah;float h5[p][p];aO kr[p],nA[p];H eC=bE kq=bE hb=0.0;W ck=h,mh=h,aW=h,fp=h,kb=h,dc=h,an=h,i5=h;C eh=0,eZ=0,gv=0;C cV[p],ez[p];C dw[p][lv],e3[p][lv];W aP=h;gx lG;S fb=-1,ld=0,e0=numeric_limits<S>::j();bj cX=-1.0L;H nk eH;C kP=0,kO=0,kN=0;
bT bj e5(gY y lx==0)T 100.0L pp)k);A gj<=0)T 0.0L;T 100.0L*((bj)gj)/(bj)lx)pp)k)bQ H hq(gY){S od=f3+Y;T(od>0?log((H)od):-30.0)-a6*D hG k;bh jA(S lQ,S nW,S eT,S h0,S o3,S lk){bj ea=e5(lQ,nW,eT),fr=e5(h0,o3,lk);A(ea>fr+1e-18L)ai A(ea+1e-18L<fr q A(lQ!=h0)T lQ>h0;
A(eT!=lk)T eT<lk;T nW<o3;bh lf(gY){T dS&&(!aP||jA(aT,fb,ld,e0))bQ S bW(H a4){T(S)((bj)a7*(bj)a4)bQ W qA(){T kq>1e-12||hb>1e-9 bQ H dE(S Y){T 1.0/j(cF(H)gj))bQ H aS hS O,H gT){T gT*be[et hG bw[et bQ W oD(gY,S cA,S dg,S aY,W aG){
T aG?(D<aY):(dS&&(aY>a7||jA(aT,cA,dg,aY)))d7 cY(C*i,bS K){i[0]=i[J+1]=J;hx(i+1,K+1,g2(C)*J)d7 q6(eO,C&Z,C&a1,C&bm){Z=D>N?E:D;a1=D>N?N:E-1;bm=D>N?D:N bQ C gm(C c,aO Q){T(c<<6)|kF(Q)d7 kX(bS X,kx){S Z=i9,D=0,jW;d6 cr=bi;D+=hP*Z+iA[E]*ap[E];Z+=ap[E];A(G<J){Y+=be[E][X[dr];
k+=bw[E][X[dr];}}ch=Y;ja=k;c7=D;bh de(bS X,kx,W&il){au oL[p],cb[p],P=0;++P;il=m;d6 cr=bi;A(E<0||E>=J||oL[E]==P){il=h;eF}oL[E]=P;cb[E]=G;A(G<mE[E]||G>mF[E])il=h;}aA(t[F,O]:mG)A(cb[F]>=cb[O])il=h;kX(X,ch,ja,c7);T il&&c7<=a7;al pP(bS X,gY y!lf(aT))T;S jU dA v de(X,jU,a2)||!lf(jU))T;
aP=m;cY(dD,X);fb=q9;ld=q8;e0=q7;cX=e5(jU);nk=hq(jU)d7 kh(bS X,gY y D>a7)T v aP||cX<=0.0L||hq(aT)>=nk-1e-6)pP(X,aT);bh fF(bS X){S aT dA v de(X,hT q W p0=lf(aT);A(p0)pP(X,aT);T p0 bQ W iV(cM){S x=ap[E]*ax[N],e=ap[N]*hP;A(x!=e)T x<e;T hP!=ax[N]?hP>ax[N]:E<N;
al li(w cw&dz,W&a2){a2=m;aF mg(J,0);bH iH++mg[O];ee aU aF a;a.gc;bH A(!mg[F])a fR d(aD,o(a))aM a[aD];ee fR iH A(!--mg[O])a.z(O)n o(ee)!=J){a2=h;T;}bH{cC[F]dm cT[F]dm}aB(F,ee)iH{cC[O]dp cC[O]l7}eY(B,J-1,0)aM ee[B];iH{cT[F].dv(O);cT[F].g4(cT[O]cN;}}al rI(){
bH{cG[F]aU bv[F]aU dK[F]=(aL==aH);}df(k3 eK(W)fS;ck=h;gv=0;bH{A(dK[F]){++gv;A(aL>=1&&aL<=J)k3[aL]=m;}fv Q=cT[nI v nM{cG[jQ;bv[O]fR ck=m;}}}kb=(gv>0);dc=(gv>=j(8,J/20));iW aU n6 aU aA(C G=1;G<=J;y k3[G]){++G;ey;}C K=G;bN(G<=J&&!k3[G]){iW.z(G);++G;}n6 .b3(K,G-1);
}bH gb ef[et=(F==O||l8||aL+1>fY||aH+1<fW||(cT[F].dt(O)&&nM);df(gA eK(C)*J);aB(F,ee)nO gA[O]<gA[F]+1)gA[O]=gA[F]+1;al lm(){eW=j2;bH{S lK=0;fv Q=cT[nI;A(hZ[O]<gd)lK+=l2;}lO[F]=lK;eW+=lK;}al oZ(W qf bu){cw dz(J);bH dz[F]=cG[F]bZ h3=0;h3<16&&(h3==0||iR;++h3){
W a2=m;li(dz,a2)v a2)aK;W b9=h;aB(F,ee)iH A(fW<aL+1){fW=aL+iM;}eY(B,J-1,0)aM ee[B];iH A(aH>fY-1){aH=fY-iM;}}au q2 a8;d(i,2)gb{ew J+1,e=0;w af&K=i?cT[O]:cC[O];bS M=i?a5:aC;fv Q=K bR;Q;Q&=Q-1){C G=M[gm(c,Q)];++hL;x=g(x,G);e=j(e,G)n e>=x y!i){C D=0;aR(G,x,e)A(hL){
D=j(D,G-1)+hL;hL=0 n fW<D+1){fW=D+iM;ct{C D=J+1;eY(G,e,x)A(hL){D=g(D,G+1)-hL;hL=0 n fY>D-1){fY=D-iM;}}}}au c0 a8 a8;du(E,J+1)df(c0[E]eK(C)fS;as++c0[aC ae[a5 ae;eY(E,J,1)du(N,J)c0[eo+=c0[E+1][N]+c0[E][N-1]-c0[E+1][N-1];du(E,J)aR(N,E,J){
C D=c0[eo cu==dO&&D<J&&(c0[1][N]-c0[1]ev>D||c0[E][J]-c0[N+1][J]>D))d(V,J)A(aC[V]<E||a5[V]>N y aC[V]>=E&&aC[V]<=N){aC[V]=N+iM n a5[V]>=E&&a5[V]<=N){a5[V]=E-iM;}}}W dZ=h;bH gb A(F!=O&&aH<=fW&&!cC[O]fU){dz[jQ;cC[O]dp cC[O]l7 dZ=m n!dZ){S p4=lt;
bH bp(O,F+1,J)p4+=cC[O]fU?ad*ge:(l8?g0*at:g(ad*ge,g0*at));S dj=a7-p4;A(dj>=0){bH bp(O,F+1,J)A(!cC[O]fU&&!l8){S i=l2;A(i>dj){dz[O]fR dZ=m;bX-i>dj){dz[jQ;dZ=m;aI!dZ&&(qf||dj<=a7/200)&&dj<a7/5+1){aA(C F=0;F<J dB F){af ci=cC[F];ci dp gb A(F!=O&&!cC[O]fU&&!l8){
af o4=cT[O];o4 .dv(O);S k=0;W bx=h;co<hV&&!bx;++B)aA(aO Q=ci.c[B];Q&&!bx;Q&=Q-1)cr=gm(B,Q);d(V,hV)aA(aO Z=o4 .c[V]&~cT[E].c[V]&~cC[E].c[V]fQ{C N=gm(V,Z);S i=ap[E]*ax[N]-ap[N]*hP;A(i>0&&(k+=i)>dj){bx=m;bY aI bx){dz[O]fR dZ=m;}}}}aI dZ){b9=m;li(dz,a2)v a2)aK;
bH dz[F]aU bH fv Q=cT[nI v nM dz[jQ;aI!b9)bY W a2=m;li(dz,a2);rI();al qX(){au bd[p],e[p];as{bd[B]=aW?bg[B]:gl[B];e[bd ae=B;}jf[0]=jg[0]=0;as aM bd[B];jf[c1=jf[B]+ad;jg[c1=jg[B]+at;}t a4=bt F,C G)->S{T at*jf[G]+ad*(j5-jg[G]);};aq S aw[p];bH aw[F]=a4(F,dI(e[F],aL-1,aH-1));
bH{h5[F][F]=0.0f;gb A(F!=O)cr=j(aL,fW-1)-1,N=g(aH,fY-1)-1;S bx;A(aW){S Z=ad+g0,a1=at+ge;ew 0,aD=J;bN(x<aD){C Q=(x+aD)>>1;A(Z*ax[bd[Q]]<=a1*ap[bd[Q]])aD=Q;bl x=Q+1;}bx=pe(O,x)-aw[O])cQ{C hj[5]={e[F],e[O],(e[F]+e[O])>>1,E,N};bx=1LL<<62;aB(x,hj){x=E<=N?dI(x,j(0,E),ba N)):dI(x,0,J);
bx=g(bx,pe(O,x)-aw[O])b0 h5[et=(float)((bx+j(0LL,l2)/2)*a6 b0}dH o5{dH dV{C fO,iu;S da;};br<br<dV>>Y;aF f8,h3,a;explicit o5(C aQ):Y(aQ),f8(aQ),h3(aQ){a.f4(aQ);}bL m0 hS O,S D){Y[F].z({O,o(Y[O]),D});Y[O].z({F,o(Y[F])-1,0});bh qP(C K,C f){fk(cx(f8),-1);a aU f8[K]=0;
a.z(K);d(aD,o(a))aM a[aD];aA(t&k:Y[F])A(k.da>0&&f8[k.fO]<0){f8[k.fO]=f8[F]+1;a.z(k.fO b0 T f8[f]>=0;}bT S nx hS f,S a4 y F==f||!a4)T a4 bZ&B=h3[F];B<o(Y[F]);++B){t&k=Y[F][B];A(k.da>0&&f8[k.fO]==f8[F]+1)A(S M=nx(k.fO,f,g(a4,k.da))){k.da-=M;Y[k.fO][k.iu].da+=M;
T M;}}T 0;}bT S qn(C K,C f){S a4=0;bN(qP(K,f)){fk(cx(h3),0);bN(S M=nx(K,f,1LL<<60))a4+=M;}T a4;}};bT bL mb(w aF&b4,aF&gF,C&cJ bu){C G=o(b4)v G)T;A(G==1||b1()>l){t f=b4;eB(f bC,pq;T;}S jt=0,ob=0;dq{gF[b4 ae=B;jt+=ap[b4 ae;ob+=ax[b4 ae;}aF gE,mR;{o5 i(G+2);
C gR=G,fG=G+1;S bP=0;dq aM b4[B];S E=at*jt-ad*ob;A(E>0){i.m0(gR,B,E);bP+=E;bX E<0)i.m0(B,fG,-E);nO gF[O]>=0)i.m0(gF[O],B,10000000000000000LL);}S ii=i.qn(gR,fG);A(bP-ii>0)dq(i.f8[B]>=0?gE:mR).z(b4 aV;}aB(F,b4)gF[F]=-1;A(gE cE||mR cE){t f=b4;eB(f bC,pq;T;}mb(gE,gF,cJ,l);
mb(mR,gF,cJ,l);al nu(H l){C cJ=0;aF gF(J,-1),fd(J);iota(cx(fd),0);mb(fd,gF,cJ,l);bh qh(C ra,W cd,w af&pQ,bS qc){au lq[p],fJ[p];C gy=0;as A(!pQ.dt(B)){lq[B]=qc[B]v lq aV fJ[gy++]=B;}aA(C G=ra;cd?(G<=J):(G>=1);G+=cd?1:-1){C dd=-1,ao=cd?(J+1):0;d(B,gy)aM fJ[B];
A(cd?(aL<=G&&aH<ao):(aH>=G&&aL>ao)){ao=cd?aH:aL;dd=B;aI dd<0||(cd?(ao<G):(ao>G))q C F=fJ[dd];fJ[dd]=fJ[--gy];nG A(!pQ.dt(O)&&!--lq[O])fJ[gy++]=O;}ai}using qp=H(*)(C,C,C,bL*);bT W jB(C*X,W cd,qp qF,bL*hk,C gH=48 bu=1e9){af bA;bA dm au bJ[p];bH bJ[F]=(C)(cd?bv[F]bB:cG[F]bB);
X[0]=X[J+1]=J;eg bf;bf.gc;W je=aW||fp;d(K,J){C G=cd?(K+1):(J-K),cj=-1,rL=cd?X[cO:X[dr;bf aU bH A(!bA fU&&!bJ[F]&&(cd?aL<=G:aH>=G)){bf.b3(-qF(F,rL,G,hk),F);A(cj<0||(cd?(aH<a5[cj]||(aH==a5[cj]&&iV(F,cj))):(aL>aC[cj]||(aL==aC[cj]&&iV(cj,F)))))cj=F n cj<0 q C b9=-1;
A(gH>0&&o(bf)>1 y je){b9=min_element(cx(bf))->dW;bA.dv(b9);pa]cQ{eB(cx(bf));C nt=0;aA(t[j4,F]:bf){(bL)j4;A(F==cj){b9=F;aK n(nt&3)==0 dl>l){gH=0;aK n nt++>=gH)aK;bA dp nG--bJ[O];A(qh(G+(cd?1:-1),cd,bA,bJ)){b9=F;bY nG++bJ[O];bA.gr(F)fV b9<0||(b9==cj&&!je)){
b9=cj;bA.dv(b9);pa];}bi=b9;}ai bh jM(C cJ,C aj,w cK&dZ,aF&k4 bu=1e9,cK*c4 fT,cK*d1 fT y cJ<=0||aj<cJ q H f9=1e30,bO eH;aA(H Z:dZ)A(Z<1e16){f9=g(f9,Z);bO=j(bO,Z)n f9>bO q H b5=j(1e-12,bO-f9);kS S lw=10000000000LL,qq=100000000000000LL,oA=1LL<<60;
br<S>E(cJ*aj),F(cJ+1,0),O(aj+1,0),c6(aj+1);d(B,o(dZ))E[B]=(dZ[B]>=1e16)?qq:(S)llround((dZ[B]-f9)/b5*lw);aF M(aj+1,0),pT(aj+1,0);br<char>bA(aj+1);du(B,cJ){A((B&31)==0 dl>l q M[0]=B;C fm=0;fk(cx(c6),oA);fk(cx(bA),0);do{bA[fm]=1;C oz=M[fm],hw=0;S jG=oA,r5=F[oz];
w S*hd=&E[(oz-1)*aj];du(V,aj)A(!bA[V]){S D=hd[V-1]-r5-O[V]cu<c6[V]){c6[V]=D;pT[V]=fm n c6[V]<jG){jG=c6[V];hw=V;aI!hw q aR(V,0,aj){A(bA[V]){F[M c2+=jG;O[V]-=jG cQ c6[V]-=jG;}fm=hw;}bN(M[fm]);do{C hw=pT[fm];M[fm]=M[hw];fm=hw;}bN(fm);}k4 .assign(cJ,-1);
du(V,aj)A(M[V]>=1&&M[V]<=cJ)k4[M[V]-1]=V-1;d(B,cJ)A(k4[B]<0||dZ[B*aj+k4 ae>=1e16 q A(c4){c4->gL(cJ);d(B,cJ)(*c4)[B]=f9+(H)F[c1/lw*b5 n d1){d1->gL(aj);d(V,aj)(*d1)[V]=(H)O[V+1]/lw*b5;}ai al i6(H b){H e4=j(eW,aP?e0:eW)*a6;
H eV=(e4>0.65)?g(3.5,0.85*sqrt(1.0+j(fA,e4>0.85?6.0 bI))):((e4>0.10)?0.35:0.02);C rY=g(J-1,40),p2=g(J-1,24);eg c9;c9 .gc;cK cH;cH.gc;au dx[p],P=0;H a3=0;C g6=0;d(i,2)bH{++P;C D=0;c9 aU cH aU gb cr=i?O:F,N=i?F:O;A(E==N||ef[eo a0 H c=aS(E,N,b)-eV*h5[eo;
c9 .b3(-c,O)v i)cH.z(c)n!i&&!cH cE){C Q=o(cH)/2;ij(fz,fz+Q,cH.fx;a3+=*max_element(fz+Q,cH.fx-cH[Q];++g6;}C*qD=i?e3[F]:dw[F];C hA=g(rY,o(c9));A(hA>0){ed(c9,hA,m);d(B,hA)pi aI p2>0&&o(c9)>hA&&eV>0.01){aA(t&p3:c9){C O=p3 .dW;p3 .cZ=-aS(i?O:F,i?F:O,b);}C ig=g(o(c9),hA+p2);
ed(c9,ig,m);co<ig&&D<lv;++B)A(dx[c9[dR]!=P)pi}}(i?gh:iN=D n g6>0)hb=a3/g6;}dH iT{C X a8,bM ah;S bk a8,cR a8,in a8,im a8,i1 a8,i0 a8;S ex=0,dV=0,ds=0;W k9=h;bT bL f0(bS E){cY(X,E);mP();al mP(){bk[0]=cR[0]=in[0]=im[0]=i1[0]=i1[1]=i0[0]=i0[1]=0;kX(X,ex,dV,ds);
oj(1);al oj(C s){aR(G,j(1,s),J)cr=bi;bM[E]=G;S mC=ap[E],jy=hP;in[G]=in[cO+mC*cR[cO;im[G]=im[cO+mC*jy;bk[G]=bk[cO+mC;cR[G]=cR[cO+jy;A(G>1){bc X[cO;i1[G]=i1[cO+be[E][M]-be[M][E];i0[G]=i0[cO+bw[E][M]-bw[M][E];}}k9=h d7 kW(y k9)oj(1);al rH(C s,C r){aA(C G=j(1,s),k=ba r);
G<=k;++G)cr=bi;bM[E]=G;bk[G]=bk[cO+ap[E];cR[G]=cR[cO+hP;}k9=m d7 kA(cM,S&bJ,S&cS,S&bK)w{A(!k9){bJ=i1[N]-i1[E];cS=i0[N]-i0[E];bK=2*(in[N]-in ev)+(im[N]-im ev)-(cR ev+cR[N])*(bk[N]-bk ev);T;}bJ=cS=0;S c7=0,aj=0,op=0,oo=0;ek aM bi,O=X[E+N-G];c7+=op*at;op+=ad;
aj+=oo*ge;oo+=g0;A(G<N){C c=X[dr;bJ+=be[c][F]-be[F][c];cS+=bw[c][F]-bw[F][c];}}bK=aj-c7 bQ W ll(cM)w aM ab,O=b6;A(N<aL||N>aH||E<fW||E>fY q l5 A(cP<=N q aB(c,bv[O])A(cP>=E q ai bh q3(eO)w{A(aW)ai C i8=dO,p8=D-N;ek A(G+p8>a5[bi]q pj A(i8<=p8){ek kz{C ir=cP;
A(ir>N&&ir<=D q ct{aR(G,N+1,D)aB(c,bv[X[G]]){C ir=cP;A(ir>=E&&ir<=N q}}ai bh kM(cM)w{A(aW)ai ek{C dL=E+N-G;A(dL<aC[bi]||dL>a5[bi]q}ek kz A(cP<=N q ai bh qW(eO)w{C i8=dO,pH=D>N?D-i8+1:D;d(f,i8)aM X[N-f];A(pH+f<aL||pH+f>aH q}A(D>N){pj ek kz A(cP<=D q}bl{bp(G,D,E)A(G+i8>a5[bi]q ek{
kz A(cP<=N q aB(c,bv[X[G]])A(cP>=D&&cP<E q}}T m d7 g8(hE,C s,C r){ex+=bJ;dV+=cS;ds+=bK;rH(s,r);al lX(cM,hE){bV(ab,b6);g8(ak,dC;al lI(eO,hE){rotate(jS,X+D+1);g8(ak,E,D);al oI(cM,hE){gM(jS);g8(ak,dC;al qO(eO,hE){gM(jS)cu>N)rotate(jS,X+D+1);bl rotate(X+D,jS);
g8(ak,g(E,D),j(N,D)b0;dU bL f1(eO,C i,S&Y,S&k){Y+=be[eo-be[D][i];k+=bw[eo-bw[D][i]d7 lJ iO,cM,S&Y,S&k,S&D){bS X=K.X;C F=ab,O=b6;D=(g0-ad)*(eN[N-1]-eN[E])+(at-ge)*(cs[N-1]-cs[E])+g0*at-ad*ge;Y=k=0;f1(d8,O,d8,F ga(F,dN,O,dN,Y,k);A(E+1==N)f1(O,F,F,O,Y,k);bl{
f1(O,X[E+1],F,X[E+1]ga(X[N-1],F,X[N-1],O,Y,k b0 dU bL jZ iO,eO,nL;Y=k=0;G=(cs[D]-cs[N])*(eN[N]-eN ev)-(cs[N]-cs ev)*pc(X[D],ab,b6,dN ga(b6,nC,Y,k)d7 nZ iO,cM,nL;K.kA(E,N,Y,k,G);f1(d8,b6,d8,ab ga(ab,dN,b6,dN,Y,k)d7 qm iO,eO,nL;K.kA(E,N,Y,k,G);S Z=cs[N]-cs ev,a1=eN[N]-eN ev cu>N){
G+=(cs[D]-cs[N])*a1-Z*pc(X[D],b6,b6,dN ga(ab,nC,Y,k)cQ{G+=Z*(eN ev-eN[D-1])-(cs ev-cs[D-1])*a1;f1(X[D-1],b6,X[D-1],X[D]ga(ab,X[D],d8,ab ga(d8,dN,b6,dN,Y,k b0 dU bL q1 iO y K.ds<=a7)kh(K.X,K.ex,K.dV,K.ds)bQ W nV iO,gY,H gT){
T K.ds+dS&&(f3+K.ex<=0||gT*Y hG k-a6*D>1e-13)&&jA(K.ex+Y,K.dV+k,K.ds+D,K.ex,K.dV,K.ds);}aq H mV ah ah,lV ah,lU ah;aq float o0 ah ah;aq W lT=h,oH=h;bT bL qR(dP fe,H g5=bE C j7=0 bu=1e9,W fg=h){aq H h9 ah,eT ah,gK ah,e2 ah,kB ah,kU ah;jT h9[B]=eT[B]=gK[B]=e2[B]=-1e18;
t i7=bt F,C O,H Q){T(F==J||O==J)?0.0:(b*be[et-fe*bw[et-Q*h5[et);};t a2=bt F,C O){T F==J?(O<J&&fW<=1):(O==J?(F<J&&aH>=J):!ef[et);};ps;h9[F]=j(h9[F],c);e2[O]=j(e2[O],c);}jT{A(h9[B]<-1e17)h9[B]=0.0;A(e2[B]<-1e17)e2[B]=0.0;}ps;eT[O]=j(eT[O],c-h9[F]);gK[F]=j(gK[F],c-e2[O]);
}jT{kB[iI h9[B]+(gK[B]<-1e17?0.0:gK aV);kU[iI(eT[B]<-1e17?0.0:eT aV+e2 aV n j7==1&&J>=6 c3 lT=h;C K=J+1;cK e6(K*K,1e18),p9(K*K,1e18),hm,hn,ln,lo;aF e;nJ A(a2(F,O))e6[F*K+O]=p9[O*K+F]=-i7(F,O,g5);A(jM(K,K,e6,e,l,&hm,&hn)&&jM(K,K,p9,e,l,&ln,&lo)){W eA=m;d(B,K)A(j({
eQ(hm aV,eQ(hn aV,eQ(ln aV,eQ(lo aV})>1e6){eA=h;aK n eA){lT=m;oH=fg;jT{lV[B]=-0.5*(hm[B]+lo aV;lU[B]=-0.5*(hn[B]+ln aV;}}aI j7>0&&lT){W f=(fg!=oH);jT{kB[iI kB[B]+(f?lU[B]:lV aV);kU[iI kU[B]+(f?lV[B]:lU aV b0 nJ{H c=i7(F,O,0.0)-kB[F]-kU[O];mV[et=c;o0[O][F]=(float)c;
}}aq aF he[p],iy hO af fs[p],gN hO float hg[p],j3[p];S ma=0;bT W qS(dP fe){C bf=0;cK cH;aF aa;cH.gc;aa.gc;d(c,J){fs[c]dm gN[c]dm he[c]aU iy[c]aU hg[c]=j3[c]=0.0f;}d(c,J){W b5=h;d(i,2){cH pr)cH.z(b*be[eo-fe*bw[eo);}C aQ=o(cH);A(aQ<12 a0 bc aQ/2,a=(4*aQ)/5;
ij(fz,fz+a,cH.fx;H mM=cH[a],bO=*max_element(fz+a,cH.fx;ij(fz,fz+M,fz+a);H oc=cH[M],fE=bO-mM;A(fE<=1e-6||fE<=2.1*j(1e-9,mM-oc)a0 H r0=mM+0.15*fE;aa pr&&b*be[eo-fe*bw[eo>=r0)aa.z(F)n!aa cE&&o(aa)<=g(16,aQ/5)){af&Q=i?gN[c]:fs[c];aB(F,aa){Q dp(i?iy[F]:he[F]).z(c);
}(i?j3[c]:hg[c])=(float)(0.95*(bO-oc));b5=m;}}bf+=b5;}T bf>=j(8,J/4);al nm(){S is=0,bf=lt lE bf+=at*is;is+=ad;}ma=bf;au aZ[p],e1 hO H cB[p],bn[p];C cL=0 lE aZ[cL]=e1[cL]=B;cB[cL]=ad;bn[cL]=at;++cL;bN(cL>=2&&cB[cL-2]*bn[cL-1]>cB[cL-1]*bn[cL-2]){e1[cL-2]=e1[cL-1];
cB[cL-2]+=cB[cL-1];bn[cL-2]+=bn[cL-1];--cL;}}W ny=h;d(f,cL){H rF=bn[f]>0.0?cB[f]/bn[f]bI;aR(B,aZ[f],e1[f])aM gl[B];k1[F]=bn[f]>0.0?rF*at:(H)ad;A(eQ(k1[F]-ad)>1e-6*j(cF(H)ad))ny=m;}}cl=ny&&(bf>eW+j(1LL,a7/30));al lM(){as{C rr=J+1-a5[B],cJ=J+1-aC[B];aC[B]=rr;
a5[B]=cJ;bV(cC[B],cT aV;bV(bv[B],cG aV;bV(ap[B],ax aV;}as bp(V,B+1,J){bV(be[es,be[V]aV;bV(bw[es,bw[V]aV;bV(ef[es,ef[V]aV;bV(h5[es,h5[V]aV;}gM(bg,bg+J);as hZ[bg ae=B;lm();gM(gl,gl+J)v aW&&an)nm();}dH qv{C fD=0,P=0,db=0;br<aO>jL;aF jN,ht;dU C oy(aO G)w{
T(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(fD-1));}bL oG(C K){fD=K;jL.assign(fD,0);jN.assign(fD,0);ht.assign(fD,0);P=1;}bL f0(C da){C K=1;bN(K<da)K<<=1;oG(K);db=0;}bL nS(){++P;db=0;}bL qI(){t a2=cn(jL);t h7=cn(jN),jt=cn(ht);C rv=fD,ru=P;oG(fD<<1);d(B,rv)A(jt[B]==ru){
bc oy(a2 aV;bN(ht[M]==1)M=(fX&(fD-1);ht[M]=1;jL[M]=a2[B];jN[M]=h7[B];}}C qH(aO mj,C rs y db*2+4>=fD)qI();bc oy(mj);bN(ht[M]==P y jL[M]==mj)T jN[M];M=(fX&(fD-1);}ht[M]=P;jL[M]=mj;jN[M]=rs;++db;T-1;}};
bT W lP(dP fe,H ac,C gQ,W h2,C*mD,kx bu,W*kn fT,H g5=bE C j7=0,W fg=h,H*nh fT,bS ka fT,H r9=0.0 y kn)*kn=h;dH qr{W N;~qr(y N)lM(b0 nd{fg};A(fg)lM();cw iU(J+2),la,gV;C mp=0;d6{as aM bg[B];A(aL<=G&&aH>=G)eJ fR}mp=j(mp,o(eJ));}W bF=(mp>64),bA=h2&&qS(b,fe);W gO=j7<0,hC=an&&!gO;
C cZ=-1;A(gO y!bA||!bF q bH A(!hg[F]y cZ>=0||aL>1 q cZ=F;}}qR(b,fe,g5,bA?0:j7,l,fg);H fE=b1();W d5=h2&&hC&&cl,fN=bF||bA||d5;W kl=h2&&hC&&a7>=eW&&(!d5||eW>=bW(0.90));S rk=(a7-eW)+(d5?a7/30:0);aq af gH a8,lz a8,mB[p],lc a8,lb a8;aq W mr a8;au b5[p],dx[p],hy=0;
aq S m4[p],m5[p],oQ[p],mX[p],kC hO H mY hO aF fO ah;af j8{},oe{};A(fN){df(gH eK(af)fS;df(lz eK(af)fS;df(mr eK(W)fS;df(lc eK(af)fS;bH{j8 dp mr[aH]=m;C e=gd;m4[e]=ad;m5[e]=at;oQ[e]=lO[F];aR(G,a5[F],J)gH[G]dp aR(G,aC[F],a5[F]){lz[G]dp lc[G].dv(e)fV bF){gV.gL(J+2);
bH{mB[F]dm aB(c,bv[F])mB[F].dv(c);A(bv[F]cE)oe dp}d6{gV[G]=eJ;eB(gV[G]fZ,gV[G].end(),[](cM){T a5[E]<a5[N];});}eg c9;c9 .gc;aR(F,0,J){c9 aU fO[F]aU gb A(F==J?fW<=1:(F!=O&&!ef[et))c9 .b3(-mV[et,O);C f=g(32,o(c9));ed(c9,f,m);d(B,f)fO[F].z(c9[dR);aI d5){df(lb eK(af)fS;
A(bF)la.gL(J+2)lE b5[F]=B;mX[B]=ad;kC[B]=at;mY[B]=k1[F];aR(G,aC[F],a5[F]){lb[G].dv(B);A(bF)la[G]fR}}}dH qs{aO Q,aD;H aw;C bd,D,M;f7 E;};dH o8{H K;S O;f7 x;C aQ,M;};af pZ{};br<qs>g7={{0ULL,0ULL,bE 0,1,-1,(f7)-1}},cI;br<af>hl,n0,fL,my,aa,mz,kR,mx,hj,mv;W ko=bF&&hC&&(!d5||kl);
A(fN)hl.z(pZ);A(bF)fL.z(oe);A(bA)aa.z(pZ);A(ko)kR.z(j8);A(d5)hj.z(j8);br<o8>by={{bE 0,(f7)J,-1,-1}},dh;br<br<f7>>mH(J+2);cw mJ(J+2);qv e6;e6 .f0(j(512,gQ*8));au mL[p],nq[p],oF hO S io ah,ip ah,cB[p],bn[p],lp[p],np[p],jw ah,iq ah;aq H jx ah,nw[p],nr[p],gz[64];
C rZ=bF?4:(gQ>=2500?6:8),pB=bF?12:64;W da=bF;eg gW,fq,bo;gW.gc;H pA=fE;d6{A((G&7)==0){H f=b1();A(f>l q A((h2||ka)&&!(G&31)){H a4=28*(l-f)/((f-pA+1e-7)*(J-G+1));A(a4<0.96)gQ=g(gQ,j(16,C(gQ*a4)));pA=f;}}
C gn=o(eJ),gU=(C)iU[dr bB v gn q aO qE=(!bF&&gn==64)?~0ULL:(!bF?((1ULL<<gn)-1ULL):0ULL);aO jI=0,nb=0,nc=0,oE=0,m2[64];C bz[64]v bF y ka)d(V,gU)A(ka[iU[dr c2>G)oE fy V;aB(F,iU[G])mL[F]=-1;d(V,gU)mL[iU[dr c2=V;d(B,gn)aM eJ[B];bz[B]=mL[F];A(aH==G)jI fy B;A(aH==G+1)nb fy B;
A(aH<=G+2)nc fy B;aO E=0;d(V,gn)A(cC[F].dt(eJ[V]))E fy V;m2[B]=E;ct d(B,gn)oF[eJ ae=B;A(hC){io[0]=ip[0]=0;as aM bg[B];W Y=aL>G;io[c1=io[B]+(Y?ad:0);ip[c1=ip[B]+(Y?at:0)n!bF)d(B,gn){C e=hZ[eJ ae;cB[B]=io[e];bn[B]=ip[e]n d5){jw[0]=iq[0]=0;jx[0]=0.0 lE W Y=aL>G;
jw[c1=jw[B]+(Y?ad:0);iq[c1=iq[B]+(Y?at:0);jx[c1=jx[B]+(Y?k1[F]bI b0}mH[cO.gL(by bB);mJ[cO.gL(by bB);d(B,o(by)){mH[cO[B]=by[B].x;mJ[cO[B]=by[B].M;}cI aU dh aU e6 aU C qd=g(bF?12:3,J-G);d(fl,o(g7)){w t&b2=g7[fl];C fi=b2 .D v fi a0 af dM,e4;A(fN)iP dM bR=j8 bR&~hl[fl]bR;
aO Q=b2 .Q,d4=0,jD=0,nl=0;W jE=h;C md=0 v bF){d4=qE^Q;aO iE=jI&d4;A(iE&(iE-1)a0 jD=iE?iE:d4 v iE&&G<J){aO pV=nb&d4;C e2=gS(pV);A(e2>2 a0 A(e2==2)jD&=pV n!iE&&G+1<J){aO pW=nc&d4;C jC=gS(pW);A(jC>3 a0 A(jC==3)jD&=pW n!jD a0 aA(aO Z=Q fQ{C B=kF(Z);A(bz[B]>=0)nl fy bz[B];
ct{iP e4 bR=lz[G]bR&dM bR;aR(i,0,qd)A(i==0||((i<=3||!(i&1))&&mr[G+i])){C D=0;iP D+=gS(gH[G+i]bR&dM bR)cu>i+1){jE=m;aK n D==i+1){iP e4 bR&=gH[G+i]bR;md=i+1;aK;aI jE a0 C it=0;iP{e4 bR&=fL[fl]bR;it+=gS(e4 bR)n!it)ey n hC y!d5||kl){S kK=0,kL=0 v bF){aA(aO Z=d4 fQ{
C B=kF(Z),F=eJ[B];lp[B]=ad*(bn[B]+kL)-at*(cB[B]+kK)-lO[F];kK+=ad;kL+=at;ct{fv Z=kR[fl]bR&lc[G]bR fQ{C e=gm(c,Z);lp[e]=m4[e]*(ip[e]+kL)-m5[e]*(io[e]+kK)-oQ[e];kK+=m4[e];kL+=m5[e]fV d5){S is=0,mN=0;H of=0.0;fv Z=hj[fl]bR&lb[G]bR fQ{C e=gm(c,Z);
nw[e]=0.55*(mX[e]*(iq[e]+mN)-kC[e]*(jw[e]+is))+0.45*(mY[e]*(iq[e]+mN)-kC[e]*(jx[e]+of));is+=mX[e];mN+=kC[e];of+=mY[e];}}}w o8*g3=&by[b2 .bd];C lN[64];d(f,fi){H K=hQ K;C a4=G==1?cZ:-1;A(bA&&hQ x<J)aB(c,he[g3[f].x])A(aa[fl]iJ!fs[c jP y!gO)K-=hg[c];bl{A(a4>=0)K eH;
a4=c;}}lN[f]=a4;gz[f]=K;}t qC=bt M,H&ao,S&dd,C&c8)->W aM eJ[M];S c4=(hC&&(!d5||kl))?lp[bF?gd:M]:0;H eV=hC?ac*(d5?nw[b5[F]]:(H)c4)bI,jF=0.0;A(gO){aB(c,iy[F])A(dM.dt(c)){H mn=0.30 v fs[c].pM(dM cN)mn+=0.15;A(fs[c].f5(fs[F]cN||gN[c].f5(gN[F]cN)mn+=0.25;jF-=mn*hb;
A(a5[c]<J){dM.gr(F);W qb=!gN[c jP;dM dp A(qb q}}bX bA y aa[fl]fU y hg[F]>0.0f&&!fs[F jP)jF+=hg[F];A(j3[F]>0.0f&&!gN[F jP)jF+=j3[F];}dM.gr(F);aB(c,iy[F])A(dM iJ!gN[c jP)jF-=j3[c];dM dp}H eX=(G==J?mV[F][J]bI)-eV+jF;w float*gt=o0[F];ao eH;dd=0;c8=-1;d(f,fi){
A(gO&&((lN[f]>=0&&lN[f]!=F)||(G>1&&!fs[F].dt(hQ x)))a0 A(kl&&hQ O+c4>rk a0 H O=gz[f]+gt[hQ x]+eX nQ dd=hQ O+c4;c8=b2 .bd+f;}}T c8>=0;};t oa=bt M,H ao,S dd,C c8)aM eJ[M];aO pG=!bF?(nl|(bz[M]>=0?(1ULL<<bz[M]):0ULL)):0ULL,pF=b2 .aD^kr[F];C B=e6 .qH(!bF?pG:pF,o(cI));
A(B<0){B=o(cI);cI.z({pG,pF,ao,-1,0,fl,(f7)F});}C k=o(dh);dh.z({ao,dd,(f7)F,hR bd,c8});hR bd=k;++hR D;A(ao>hR aw)hR aw=ao;}v bF){aA(aO Z=jD fQ{bc kF(Z);A((Q&m2[M])!=m2[M])ey pd)oa(M,ao,dd,c8);ct{gW aU++hy;t jX=bt F)->W{A(!e4 fU||dx[F]==hy q dx[F]=hy;bc oF[F]pd){
nr[M]=ao;np[M]=dd;nq[M]=c8;gW.b3(-ao,M);ai}eF};A(gO&&G>1){d(f,fi)aB(F,he[g3[f].x])jX(F);bX gO||(md>0&&md<=14)){fv Z=e4 nP cQ{C r8=bA?3:(fi<=2?14:9);t m1=bD w aF&O,C x){C Y=0;aB(F,O)A(jX(F)&&++Y>=x)bY;d(f,fi){ew hQ x;A(bA&&x<J)aB(F,he[x])jX(F);m1(fO[x],r8)n bA)fv Z=e4 bR&aa[fl]nP;
m1(gV[G],6);A(an)m1(d5?la[G]:eJ,8);A(o(gW)<(bA?3:pB))fv Z=e4 nP;}C ft=gO&&G==1?o(gW):g(pB,o(gW));ed(gW,ft);d(B,ft){bc gW[dR;oa(M,nr[M],np[M],nq[M])fV cI cE q W h7=(o(cI)>gQ);A(h7)da=m;C mk=h7?gQ:o(cI);fq aU A(h7){d(B,o(cI))fq.b3(-hR aw+(ka?r9*gS(hR Q&oE)bI),B);
ed(fq,gQ);}g7 aU by aU g7 .f4(mk);t iw=bD W a4,br<af>&O y a4){O aU O.f4(mk b0;iw(fN,n0);iw(bF,my);iw(bA,mz);iw(ko,mx);iw(d5,mv);d(f,mk){w t&K=cI[h7?fq[f].dW:f];C ik=o(by)v h7&&!bF){pt by.z(dh[k])cQ{bo aU pt bo.b3(-dh[k].K,k);C ft=g(o(bo),rZ);ed(bo,ft);d(V,ft)by.z(dh[bo[V].dW]);
}g7 .z({K.Q,K.aD,K.aw,ik,o(by)-ik,-1,(f7)-1});A(fN){af E=hl[K.M];E.dv(K.E);n0 .z(E);A(bF){af e=fL[K.M];e.gr(K.E);aB(O,cG[K.E])A(mB[O].pM(E cN)e.dv(O);my.z(e)n bA){af N=aa[K.M],e;N.gr(K.E);iP e bR=j8 bR&~E bR;aB(c,he[K.E])A(e iJ!N iJ!fs[c].f5(e cN)N.dv(c);
aB(c,iy[K.E])A(e iJ!N iJ!gN[c].f5(e cN)N.dv(c);mz.z(N)n ko){af e=kR[K.M];e.gr(hZ[K.E]);mx.z(e)n d5){af e=hj[K.M];e.gr(b5[K.E]);mv.z(e)fV fN)hl.bV(n0);A(bF)fL.bV(my);A(bA)aa.bV(mz);A(ko)kR.bV(mx);A(d5)hj.bV(mv)n nh)*nh=b1()-fE;A(by cE q A(kn)*kn=!da;
fq aU d(B,o(by))fq.b3(-by[B].K,B);eB(cx(fq));A(nd.N){lM();nd.N=h;}W eX=!h2&&!da,kZ=h;C aj=g(o(fq),eX?8:24);bj c8=-1.0L;S aY=1LL<<62;au cb a8;d(f,aj){C B=fq[f].dW,M=by[B].M;cb[0]=cb[J+1]=J;cb[J]=by[B].x;eY(G,J-1,1){cb[G]=mH[G][M];M=mJ[G][M]n fg)gM(cb+1,cb+J+1);
S aT dA;de(cb,hT v a2 a0 A(dS)kh(cb,aT);A((eX&&!f)||(!eX&&(dS?(!kZ||c8<0||e5(aT)>c8):(!kZ&&D<aY)))y dS)c8=e5(aT);bl aY=D;kZ=m;cY(mD,cb);ch=Y;ja=k;c7=D;}}T kZ;bh qG(dP fe,H ac,C*mD,kx bu){W eX=h;T lP(b,fe,ac,J<=18?30000:4096,h,mD,ch,ja,c7,l,&eX,bE 0,h)&&eX;
}using qo=W(*)(H,H,H,C*,S&,S&,S&,H);bT W rU(qo kV bu){C X a8;S jW,D=0;W fa=h;A(kV(bE bE a6,X,aT,l)){fF(X);cp;}H b=dE(aP?fb:50000LL*(J-1)),s=bE r=1e9;co<9 dB B y!kV(b,2.0e-6,a6,X,aT,l))aK;cp;A(dS){fF(X);A gj>0){H cU=dE(Y);A(eQ(cU-b)<=b*1e-9){i5=m;bY(b*gj)<1.0?s:r)=b;
b=pb?iG:cU);A(s>0.0&&r<=s*(1.0+1e-6))aK;ey;ct{H mo=a6,e6=a6*2.0 dA=h bZ K=0;K<28 dB K y!kV(b,2.0e-6,e6 pg a2=m;bY mo=e6;e6*=2.5 n a2)aA(C K=0;K<12 dB K){H Q=0.5*(mo+e6)v kV(b,2.0e-6,Q pg e6=Q cQ mo=Q;}}H cU=dE(aP?fb:Y);A(eQ(cU-b)<=b*1e-5)aK;b=pb?iG:cU);
iQ lh(w aF&b4,dP fo,aF&d3 bu,C cj=-1,C n7=-1,cK*c4 fT,cK*d1 fT){C G=o(b4)v G){d3 aU T m n G==1){d3=b4;ai}C K=G+1;H g5=1e-6;cK Q(K*K,0.0);A(cj>=0&&cj<J)dq{H c=aS(cj,b4[B],b);Q[G*K+B]nD n n7>=0&&n7<J)dq{H c=aS(b4[B],n7,b);Q[B*K+G]nD;}dq aM b4[B];d(V,G)A(B!=V&&!ef[F][b4 c2){
H c=aS(F,b4[V],b)-fo*h5[F][b4 c2;Q[B*K+V]nD;}}H hr=g5*40.0;dq{Q[B*K+B]=1e18;d(V,G)A(B!=V&&ef[b4 ae[b4 c2)Q[B*K+V]=hr;}Q[G*K+G]=1e18;aF av v jM(K,K,Q,av,l,c4,d1)q aF b2(K,-1);cw dJ;d(B,K)A(b2[B]<0){aF D bZ Z=B;b2[Z]<0;Z=av[Z]){b2[Z]=1;D.z(Z);}dJ.z(cn(D));}
aA(C E=o(dJ);E>1 bG;--E){bc-1,a=-1,Z=-1,a1=-1;H ao=1e30;d(B,o(dJ))A(!dJ[B]cE&&(M<0||dJ[B]bB<dJ[M]bB))M=B;w t&aa=dJ[M];C ih=o(aa);d(bd,o(dJ))A(bd!=M&&!dJ[bd]cE){w t&gs=dJ[bd];C s=o(gs);d(B,ih)aM aa[B],d4=aa[(B+1)%ih];H hl=Q[F*K+d4];d(V,s){C O=gs[V],pR=gs[(V+1)%s];
H i=Q[F*K+pR]+Q[O*K+d4]-hl-Q[O*K+pR];A(i<ao){ao=i;a=bd;Z=B;a1=V;}}aI a<0)aK;w t&gs=dJ[a];C s=o(gs);aF gI;gI.f4(s+ih);aR(f,0,a1)gI.z(gs[f]);du(f,ih)gI.z(aa[(Z+f)%ih]);bp(f,a1+1,s)gI.z(gs[f]);dJ[a]=cn(gI);dJ[M]aU}d3 aU d3 .f4(G);d(i,2)g1 D:dJ)A(!D cE){bc-1;
d(B,o(D))A(D[B]==G)M=B;A((M>=0)!=(i==0)a0 bp(f,(M>=0?1:0),o(D)){C O=D[((M>=0?M:0)+f)%D bB];A(O<G)d3 .z(b4[O]b0 T o(d3)==G;al le(C*X y!aW||J<=2)T;S aT;kX(X,aT);C e1=0;W kJ=(dS);bj aw=kJ?e5(aT):-1.0L;S aY=D;bp(e,1,J){C a4=X[e],K=X[e+1],x=X[e==1?J:e-1];Y+=be[x][a4]-be[a4][K];
k+=bw[x][a4]-bw[a4][K];D+=(kg-ap[a4])*ax[a4]-ap[a4]*(j5-ax[a4]);A(dS){bj M=e5(aT)v kJ||M>aw){kJ=m;aw=M;e1=e;aY=D;}bX!kJ&&D<aY){aY=D;e1=e;aI e1>0)rotate(X+1,X+1+e1,X+J+1);}W me(b7,w cW&ry,dP ac hH rz bu);bT bL k6(C*X){lA X);eE||am>bW(1.035))T;H em ej 35&&am>a7 eu{
po=0,aY=0;H e1 eH;du(E,J)aM P.ab,s=aL,r=aH;aB(c,bv[F])s=j(s,P.cP+1);l5 r=g(r,P.cP-1);aR(D,s,r)A(D!=E){hF E,D,el);S Y,k,G;jZ(P,el,Y,k,G);A(G>=0 a0 H e=(b*Y hG k-a6*G)/(-G*a6);A(e>e1&&iL){e1=e;ha=Z;jc=a1;jd=bm;cA=Y;dg=k;aY=G fV ha<0)aK;P.lI(ha,jc,jd,cA,dg,aY);
em}eE){cY(X,P.X);dn}bh jj(b7,w cW&a3,dP ac hH l,W&bU,W&b2){bU=b2=h;C aJ=o(a3);A(aJ<2||aJ>13||fw q C E=a3 .front().cZ,N=a3 .back().dW,kd=P.d8,k5=P.dN;W qN=(dO==aJ);C d2[13],jH[13],eX[13],dj[13],cf[13];S ec[13],cm[13];aq af eA[13],hf[13];aO gU[13]={},o1[13]={
};iK{C Z=a3[B].cZ,a1=a3[dR;d2[B]=a1-Z+1;jH[B]=bb Z];eX[B]=bb a1];ec[B]=P.bk[a1]-P.bk[Z-1];cm[B]=P.cR[a1]-P.cR[Z-1];ew E,e=N-d2[B]+1;eA[B]dm hf[B]dm d(f,d2[B])aM bb Z+f];x=j(x,aL-f);e=g(e,aH-f);eA[B]dp hf[B]l7}dj[B]=x;cf[B]=e;}iK d(V,B)A(eA[V].f5(hf[B]cN){
gU[B]fy V;o1[V]fy B n qN)iK{dj[B]=j(dj[B],E+gS(gU aV);cf[B]=g(cf[B],N-gS(o1 aV);A(dj[B]>cf[B]q}au aX a8,eS a8;S cA=dT,dg=P.dV,aY=am;W f6=h;t cc=bD bS a){W fC=m;d(f,aJ)A(a[f]!=f){fC=h;aK n fC){b2=m;T;}cY(aX,P.X);bc E;d(f,aJ)aR(G,a3[a[f]].cZ,a3[a[f]].dW)aX[M++]=cq;
nB)T cu>a7)bU=m;A(oD(aT,cA,dg,aY,aG)){cA=Y;dg=k;aY=D;f6=m;cY(eS,aX b0;t lS=bt B,C V)->H{T aG?0.0:aS(B==aJ?kd:eX[B],V==aJ+1?k5:jH[V],b);};{H i7[14][14],pS[14],fP[14];iK{pS[B]=lS(aJ,B);fP[B]=lS(B,aJ+1);d(V,aJ)i7[es=B==V?-1e18:lS(B,V);}C gR=1<<aJ;w H eR eH;aq H ar[(1<<13)*13];
aq ia bq[(1<<13)*13];au jq[1<<13];aq S jr[1<<13];fk(ar,ar+gR*aJ,eR);jq[0]=0;jr[0]=0;bp(Q,1,gR){ew Q&-Q,B=kE(x);jq[Q]=jq[Q^x]+d2[B];jr[Q]=jr[Q^x]+ec[B];}iK A(!gU[B]&&E>=dj[B]&&E<=cf aV ar[(1<<B)*aJ+B]=pS[B];bp(Q,1,gR-1){bc E+jq[Q],dM=(gR-1)^Q;W jE=h bZ Z=dM fQ A(M>cf[kE(Z)]){
jE=m;aK n jE a0 w H*hd=&ar[Q*aJ];C gy[14],D=0 bZ Z=Q fQ{ew kE(Z);A(hd[x]>gg)gy[D++]=x n!D a0 S rn=jr[Q]bZ Z=dM fQ aM kE(Z);A(M<dj[F]||M>cf[F]||(Q&(C)gU[F])!=(C)gU[F]a0 H eV=-ac*rn*cm[F],ao=eR;C aZ=-1;d(f,D){ew gy[f];H O=hd[x]+i7[x][F]nQ aZ=x;aI aZ>=0){C B=(Q|(1<<F))*aJ+F;
A(ao+eV>ar aV{ar[B]=ao+eV;bq[B]=(ia)aZ;}}}}C a4=gR-1,x=-1;H ao=eR;iK A(ar[a4*aJ+B]>gg&&ar[a4*aJ+B]+fP[B]>ao){ao=ar[a4*aJ+B]+fP[B];x=B n x<0 q C a[14]bZ f=aJ-1,D=a4;f>=0;--f){a[f]=x;bc bq[D*aJ+x];D^=1<<x;x=M;}cc(a)n!f6 q hx(P.X+E,eS+E,g2(C)*(dO));P.g8(cA-dT,dg-P.dV,aY-am,dC;
dn ai bh rX(b7,w cW&a3,H b hH l){W bU=h,b2=h;A(aG)T jj(P,a3,bE a6,m,l,bU,b2);H ac=am>=bW(0.96)?kT():a6;A(jj(P,a3,b,ac,h,l ph jj(P,a3,b,j(a6,ac*0.35),h,l,kt||!bU q aA(H Q:{2.5,8.0,25.0,90.0}y fw)aK;A(jj(P,a3,b,ac*Q,h,l,kt||!bU)bY eF}bT cW oS(cM,aF az){eB(cx(az));
az.erase(unique(cx(az)),az.fx;cW mZ;C D=E;aB(Z,az)A(Z>=D&&Z<N){mZ.b3(D,Z);D=Z+1;}mZ.b3(D,N);T mZ;}bT cW m7(w b7,cM,C aJ,H b,W aG,dy&aN,C mt){C gD=dO;aJ=g(aJ,gD);eg fh;fh.f4(gD-1);bp(G,E,N)aM cq,O=iF+1];H K=aG?0.0:(aS(F,O,b));A(mt!=0&&ad*ge>g0*at)K-=(l2)*a6*20.0;
A(mt==2)K+=nN 0.6);fh.b3(K,G);}aF az;A(mt==3&&o(fh)>aJ-1){C mI=g(o(fh),3*(aJ-1));ed(fh,mI);d(B,mI)bV(fh[B],fh[b8 B,mI-1)])cQ ed(fh,aJ-1);d(B,aJ-1)az.z(fh[dR);T oS(E,N,cn(az));}bT C rS(w b7,w cW&rG,cW&d3,W*ca){df(ca eK(W)fS;d3 aU af n5,d4;n5 dm d4 dm C iv=0;
aA(t[K,k]:rG y o(d3)>=130)aK;A(K<1||k>J||K>k||ca[K-1]||ca[k+1]a0 C gD=k-K+1;A(o(d3)+1>J-(iv+gD)+1 a0 W cy=h;lD aM bb M];A(ca[M]||dK[F]||n5 fU){cy=m;aK;aI cy a0 af lg,bx;lg dm bx dm lD aM bb M];lg dp bx l7 bx.g4(cT[F]cN n bx.f5(d4 cN a0 d3 .b3(K,k);d4 .g4(lg cN;
n5 .g4(bx cN;iv+=gD;lD ca[M]=m;}eB(cx(d3));T iv;bh me(b7,w cW&hd,dP ac hH bO bu){aq W ca a8;cW aZ;C iv=rS(P,hd,aZ,ca),G=o(aZ);A(G<2 q A(kb)aR(M,aZ.front().cZ,aZ.back().dW)A(dK[bb M]]q au ce a8,m9 ah,ch[p],oJ[p],nf[p],fI a8,m3 a8,eP a8;aq S cB[p],bn[p],ec a8,cm a8,kj a8,kk a8;
C Q=0;du(M,J)A(!ca[M]){m9[bb M]]=Q;ce[Q++]=bb M];}C cD=Q+1;A(G>cD q fk(fI,fI+cD,-1)bZ M=1,B=0,Y=0;M<=J;++M y B<G&&M==aZ[B].cZ){ch[B]=Y;fI[Y]=B++n!ca[M])++Y;}C s=0,r=Q;A(kb){eY(Y,ch[0]-1,0)A(dK[ce[Y]]){s=Y+1;bY bp(Y,ch[G-1],Q)A(dK[ce[Y]]){r=Y;bY}C aj=r-s+1;
A(aj<G q dq{t[K,k]=aZ[B];cB[B]=P.bk[k]-P.bk[K-1];bn[B]=P.cR[k]-P.cR[K-1];ew s,e=r;lD{aB(c,bv[P.X[M]])A(P.cP<K)x=j(x,m9[c]+1);aB(c,cG[P.X[M]])A(P.cP>k)e=g(e,m9[c]);}oJ[B]=x;nf[B]=e;}ec[0]=kj[0]=cm[Q]=kk[Q]=0;d(B,Q){ec[c1=ec[B]+ap[ce ae;kj[c1=kj[B]+(fI[B]>=0?cB[fI ae:0);
}eY(B,Q-1,0){cm[B]=cm[c1+ax[ce ae;kk[B]=kk[c1+(fI[c1>=0?bn[fI[c1]:0);}aA(C Y=0,E=0;Y<cD;++Y){m3[Y]=Y+1+E;A(fI[Y]>=0)E+=aZ[fI[Y]].dW-aZ[fI[Y]].cZ+1;}cK hy(G*aj,1e18);C oV=g(iv,10);dq{t[K,k]=aZ[B];C qQ=bb K],cz=bb k];aR(Y,oJ[B],nf[B]){A(!aW&&Y!=ch aV{W a2=m;
aR(f,0,k-K)aM bb K+f];A(m3[Y]+f+oV<aL||m3[Y]+f-oV>aH){a2=h;aK;aI!a2 a0}C oY=Y?ce[Y-1]:J,bq=Y<Q?ce[Y]:J;H bf=aG?0.0:(aS(oY,qQ,b)+aS(cz,bq,b)-aS(oY,bq,b));H bU=ec[Y]+bO*(kj[Y]-(ch[B]<Y?cB[B]:0));H jy=cm[Y]+bO*(kk[Y]-(ch[B]>Y?bn[B]:0));
hy[B*aj+(Y-s)]=-(bf-ac*(bn[B]*bU+cB[B]*jy)b0 aF lZ v jM(G,aj,hy,lZ,l)q W fC=m;dq A(lZ[B]+s!=ch aV fC=h;A(fC q fk(eP,eP+cD,-1);dq eP[lZ[B]+s]=B;au aX a8;aX[0]=aX[J+1]=J;bc 1;d(Y,cD){A(eP[Y]>=0)aR(Z,aZ[eP[Y]].cZ,aZ[eP[Y]].dW)aX[M++]=bb Z];
A(Y<Q)aX[M++]=ce[Y]n M!=J+1 q nB||!oD(aT,gX,aG)q P.f0(aX);dn ai}aF h1(w b7,H b,C mm);bT W qB(b7,cM,w char*fc,dP ac,W&bU,W&b2){bU=b2=h;C d2=dO;A(d2<3 q au ci[p],dX[p],bz[p],cU hO S ju ah,jv ah;bc 0,a=0;ek(fc[G]?ci[M++]:dX[a++])=cq v M||!a||(fX*(a+1)>32768 q ju[0]=jv[0]=0;
d(B,M){ju[c1=ju[B]+ap[ci ae;bz[B]=0;}d(V,a){jv[V+1]=jv[V]+ap[dX c2;cU[V]=0 n ck)d(B,M)d(V,a){A(cC[ci ae.dt(dX[V]))bz[B]=V+1;bl A(cC[dX c2 .dt(ci aV)cU[V]=j(cU[V],B+1);}C ce=a+1,n3=(fX*ce*2;w H eR eH;aq H ar[65536];aq ia bq[65536];fk(ar,ar+n3,eR);
C kd=P.d8,k5=P.dN v bz[0]&&aC[ci[0]]<=E&&E<=a5[ci[0]])ar[ce*2]=aS(kd,ci[0],b)v cU[0]&&aC[dX[0]]<=E&&E<=a5[dX[0]])ar[3]=aS(kd,dX[0],b);aR(B,0,M)aR(V,0,a){A((!B&&!V)||(B==M&&V==a)a0 C aw=(B*ce+V)*2;H ib=B?ar[aw]:eR,ic=V?ar[aw+1]:eR;
W ik=ib>gg,e7=ic>gg v ik&&!e7 a0 C bP=E+B+V,r3=B?ci[B-1]:J,r4=V?dX[V-1]:J;S bK=ju[B]+jv[V];t on=bt c,C cI){H ao=ik?ib+aS(r3,c,b):eR;ia cz=0;A(e7){H O=ic+aS(r4,c,b)nQ cz=1;}}H pI=ao-ac*(ax[c]*bK);A(pI>ar[cI]){ar[cI]=pI;bq[cI]=cz;}};
A(B<M&&V>=bz[B]&&aC[ci ae<=bP&&bP<=a5[ci ae)on(ci[B],((B+1)*ce+V)*2);A(V<a&&B>=cU[V]&&aC[dX c2<=bP&&bP<=a5[dX c2)on(dX[V],(B*ce+V+1)*2+1);}C hr=(M*ce+a)*2;H hp=ar[hr]>gg?ar[hr]+aS(ci[M-1],k5,b):eR;H jI=ar[hr+1]>gg?ar[hr+1]+aS(dX[a-1],k5,b):eR;A(hp<gg&&jI<gg q C K=jI>hp,g7=M,ns=a;
au aX a8;cY(aX,P.X);W fC=m;eY(G,N,E){ia bP=bq[(g7*ce+ns)*2+K];C O=K?dX[--ns]:ci[--g7];A(O!=cq)fC=h;aX[G]=O;K=(C)bP n fC){b2=m;eF}nB q A(D>a7){bU=m;eF}eE&&!jA(aT,gX)q hx(P.X+E,aX+E,g2(C)*d2);P.g8(Y-dT,k-P.dV,D-am,dC;dn ai bh rj(b7,cM,w char*fc,dP l){H ac=am>=bW(0.99)?kT():a6;
W bU=h,b2=h;A(l0,ac ph l0,j(a6,ac*0.35),kt||!bU q H s=ac,r=ac*2.5 bZ K=0;K<5 dB K y l0,r,bU,b2))ai A(!bU)aK;s=r;r*=3.0 n!bU)aA(C K=0;K<4 dB K){H h4=iG;A(l0,h4,bU,b2))ai(bU?s:r)=h4;}eF bh rf(b7,H&b bu,dy&aN,W dF y J<6||fw q ku;aq char fc a8;t mT=bD cM y!rj(P,E,N,fc,b,l)q cp;
em ai};t n2=bD cM,C Z,C a1){E=j(1,E);N=ba N);ew dO,M=a1-Z+1,a=x-M;A(x<4||M<1||a<1||(fX*(a+1)>32000 q nF x);aR(G,Z,a1)fc[G]=1;T mT(dC;};C aJ=(aW||eh>=80)?g(75,j(16,J/4)):g(48,j(12,eh/2));ej(dF?10:6)bG eu{t iD=h1(P,b,16)dA=h;co<g(o(iD),f?4:(dF?8:5))&&!a2 dB B){
C Q=iD[B],E=j(1,Q-aJ+1),N=ba Q+aJ),F=X[Q],O=X[Q+1];d(V,g(3,cV[F]))ei[dw[F]c2;A(M>Q&&M-Q<=125)N=j(N,ba M+6));}d(V,g(3,ez[O]))ei[e3[O]c2;A(M<=Q&&Q-M<=125)E=g(E,j(1,M-6));}bN((Q-E+2)*(N-Q+1)>32000 y Q-E>N-Q)++E;bl--N n n2(E,N,E,Q)){a2=m;bY l3(2,iN&&!a2 dB V)ei[dw[F]c2;
A(M<Q&&Q-M<=85){C a=31000/(Q-fX-2,Z=j(1,M-12);a2=n2(Z,ba Q+g(aJ,j(8,a-(M-Z)))),M,Q-1 b0 l3(2,ez[O])&&!a2 dB V)ei[e3[O]c2;A(M>Q+1&&M-Q-1<=85){C a=31000/(M-Q)-2,a1=ba M+12);a2=n2(j(1,Q-g(aJ,j(8,a-(a1-fX))+1),a1,Q+1,M-1)fV!a2)aK n ck&&!dc)ej(dF?4:2)bG eu aM X[dk)],D=F;
aF b9={F};bN(o(b9)<36&&!bv[D]cE){D=bv[D][bs(o(bv[D]))];b9 .z(D);}D=F;bN(o(b9)<36&&!cG[D]cE){D=cG[D][bs(o(cG[D]))];b9 .z(D);}bc o(b9);A(M<3 a0 C s=J,r=1;aB(Z,b9){s=g(s,bM[Z]);r=j(r,bM[Z]);}C Q=ba M+30000/(fX),E=j(1,s-j(0,Q-(r-s+1))/2),N=ba E+Q-1);E=j(1,N-Q+1);
nF(dO));aB(Z,b9)A(bM[Z]>=E&&bM[Z]<=N)fc[bM[Z]]=1;mT(dC n iR{bc g(24,j(6,J/20)),Q=ba M+28000/(fX),E=Q>=J?1:dk-Q+1),N=ba E+Q-1);eg O;O.f4(dO);ek O.b3(aS(X[cO,bi,b)+aS(bi,X[dr,b)+nN 0.5),G);C G=g(M,o(O)/2);A(G>=2){ed(O,G);nF(dO));dq fc[O[dR]=1;mT(dC;}iQ ng(b7,cM,dP ro bu){
C Q=dO;A(Q<8||Q>180||fw q A(!aW){ek A(aC[cq]>E||a5[cq]<N q af i;i dm ek aM cq;A(i fU q i.g4(cT[F]cN;}}aF b4(P.X+E,P.X+N+1),b5 v lh(b4,b,ro,b5,l,P.d8,P.dN)q au aX a8;cY(aX,P.X);d(B,Q)aX[E+B]=b5[B];S aT dA v de(aX,hT q eE&&!jA(aT,gX)q P.f0(aX);dn ai}bT aF h1(w b7,H b,C rc y J<2)T{
};eg O;O.f4(J-1);bp(G,1,J)A(!(dK[cq]&&dK[iF+1]]))O.b3(nR,G);A(O cE)bp(G,1,J)O.b3(nR,G);C ft=g(rc,o(O));ed(O,ft,m);aF e;e.f4(ft);d(B,ft)e.z(O[dR);T e;}dH qu{iT&K;H b,mm;C d0[7]={},rW=0;W f5(C aQ,H jJ){C hv=C(min_element(d0,d0+aQ)-d0);C E=d0[hv];S oN=cs[E],bK=0;
C oT[7],pL[7];bp(B,1,aQ){C Z=d0[(hv+1)%aQ],a1=J;d(V,aQ)A(d0[V]>Z&&d0[V]<a1){a1=d0[V];hv=V n a1==J q oT[B]=Z;pL[B]=a1;bK+=(oN-cs[Z])*(eN[a1]-eN[Z]);oN+=cs[a1]-cs[Z]n jJ<=a6*bK||K.ds+bK>a7 q gx a;cY(a bC,K.X);bp(B,1,aQ)aR(V,oT[B]+1,pL[B])a[++E]=K.X[V]v fF(a bC)q K.f0(a bC);
b=dE(K.ex);ai bh ok(C aQ,H jJ y(++rW&511)==0 dl>=mm)ai C G=d0[aQ-1],F=K.bi;jJ-=aS(F,K.X[dr,b);A(aQ>=5&&(aQ&1)){H i=jJ+aS(F,K.X[d0[0]+1],b);A(i>0.0&&f5(aQ,i))T m n aQ>=7 q d(B,g(aQ<3?12:5,cV[F])){C O=dw[F][B],N=K.bM[O]-1 v N||find(d0,d0+aQ,N)!=d0+aQ a0 H cD=jJ+aS(F,O,b);
A(cD<0 a0 d0[aQ]=N;A(ok(aQ+1,cD))ai}eF}bL rN(){aA(C G:h1(K,b,160)y b1()>=mm)T;d0[0]=G;ok(1,0.0 b0};bT W r2(b7,H&b,W gt,eO)nK q bS X=P.X;t lL=bD){dn em ai};S ak;hF N,D,el)cu>N?(D<=a5[b6]):(D>=aC[ab])){jZ(P,el,ak)ky iL){l4 T lL();aI gt&&N>E&&(D>N?(D<=a5[ab]):(D>=aC[b6]))){
qm(P,E,N,D,ak)ky P.qW(E,N,D)){P.qO(E,N,D,ak);T lL();aI gt&&D>N+1&&N>E){S Y,k,G;P.kA(eq;P.kA(N+1,D,Y,k,G);bJ+=Y;cS+=k;bK+=G;f1(d8,b6,d8,ab,bJ,cS);f1(ab,X[D],b6,dN,bJ,cS);f1(dN,nC,bJ,cS)ky P.kM(dC&&P.kM(N+1,D)){gM(P.X+E,P.X+N+1);gM(P.X+N+1,P.X+D+1);P.g8(ak,E,D);
P.kW();T lL(b0 eF bh rO(b7 bu,C ay=18 y J<4 q ku,gt=(eC>0.35);A(gt)P.kW();H em t cy=h1(P,b,16);t hX=bD eO){T r2(P,b,gt,E,N,D);};t cc=bt s,C r,W hB)aM X[s],O=X[r];d(V,g(ay,ez[F])){C a=bM[e3[F]c2;l9 a>r?a:a+1))ai}d(V,g(ay,cV[O])){C a=bM[dw[O]c2;l9 a<s?a:a-1))T m n hB){
aB(D,cy)l9 D>r?D:D+1))ai l9 1)||hX(s,r,J))ai}eF};l1{C Z=ab;d(B,g(ay,cV[Z]))pl aD=cc(E+1,M-1,m);bl A(M<E&&B<g(ay,8)){aB(D,cy)A(!aD&&D>=M&&D<E)aD=hX(M,D,E)v aD&&M>1)l3(ay,cV[X[M-1]])&&!aD;++V){C a=bM[dw[X[M-1]]c2-1 pn n!aD&&E<J)l3(ay,ez[X[E+1]])&&!aD;++V){C a=bM[e3[X[E+1]]c2 pn;
aI aD){cp;bY}}ej g(o(cy),18)bG eu cr=cy[f];A(E<1||E>=J a0 C Z=ab;d(B,g(8,cV[Z]))pl{aA(C D=M;D<=J pk bZ D=1;D<=E pk;bX M<E)aA(C a=M;a<E&&!aD;++a)aD=hX(M,a,E);A(aD){cp;bY}}aA(C N=2;N<=J dB N){C O=b6;d(B,g(ay,ez[O]))ei[e3[O]ae;A(M<N-1&&cc(M+1,N-1,h)){cp;bY}}
T fa d7 ql(w b7,eO,C a[3],C av[3],S&bJ,S&cS,S&bK){eM=E;d9=N;eI=D;av[0]=bb D];av[1]=P.ab;av[2]=P.b6;A(pf])n d9>eI){bV(d9,eI);bV(av[1],av[2])n pf]);}t kY=bt B){T B==eM?av[0]:(B==d9?av[1]:(B==eI?av[2]:P.X aV);};C b2[6]={eM-1,eM,d9-1,d9,eI-1,eI};C d4=(C)(unique(b2,b2+6)-b2);
bJ=cS=0;d(f,d4){C G=b2[f];bJ+=be[kY(G)][kY(G+1)]-be[cq][iF+1]];cS+=bw[kY(G)][kY(G+1)]-bw[cq][iF+1]];}S e7=P.bk[d9-1]-P.bk[eM],ea=P.cR[d9-1]-P.cR[eM],h6=P.bk[eI-1]-P.bk[d9],c0=P.cR[eI-1]-P.cR[d9];t nn=bt r7,C n8,C n9){
T ap[r7]*(ea+c0+ax[n8]+ax[n9])+ap[n8]*(c0+ax[n9])+ax[n8]*e7+ax[n9]*(e7+h6);};bK=nn(av[0],av[1],av[2])-nn(bb eM],bb d9],bb eI])bQ W qV(w b7,w C a[3],w C av[3]y!ck)ai t dL=bt c){T c==av[0]?eM:(c==av[1]?d9:(c==av[2]?eI:P.cP));};d(f,3){
aB(c,cG[av[f]])A(dL(c)<=a[f]q aB(c,bv[av[f]])A(dL(c)>=a[f]q}ai bh rP(b7 bu,C ay=14 y J<3 q ku;H em aA(C E=1;E<=J dB E){C iZ=ab;A(dK[iZ]a0 d(qL,g(ay,ez[iZ])){C N=bM[e3[iZ][qL]]+1;A(N<1||N>J||N==E||N<aC[iZ]||N>a5[iZ]a0 C hB=b6;A(dK[hB]a0 d(qM,g(ay,ez[hB])){
C D=bM[e3[hB][qM]]+1 cu<1||D>J||D==E||D==N||D<aC[hB]||D>a5[hB]a0 C eD=X[D];A(E<aC[eD]||E>a5[eD]||dK[eD]a0 C a[3],av[3];S ak;ql(P,E,N,D,a,av,ak)ky qV(P,a,av)){bb eM]=av[0];bb d9]=av[1];bb eI]=av[2];P.g8(ak,eM,eI);dn em cp;goto rq;}}}rq:;iQ hc(b7 hH l,W gB=h){
ku;H em t iC=bD){eE){dn em}};t kI=bD hE)->W{A(aG)T bK<0;A(am+bK>a7 q T am>a7||nV(P,ak,b);}bZ bP=0;bP<4 dB bP){W f6=h;C rm=(aG||gB)?g(J-1,20):g(J-1,6)bZ E=1;E<=J dB E)aM ab v jV){po=0,aY=0;H aw eH;t iY=bt D y D<1||D>J||D==E||D<aL||D>aH)T;hF E,kv v kI(ak))T;
H K=b*bJ hG cS-a6*bK;A(K>aw&&iL){aw=K;ha=Z;jc=a1;jd=bm;cA=bJ;dg=cS;aY=bK;}};d(B,ez[F])ei[e3[F]ae;iY(M<E?M+1:M);}d(B,cV[F])ei[dw[F]ae;iY(M>E?M-1:M)n ha>0){P.lI(ha,jc,jd,cA,dg,aY);iC();f6=cp;ey;}}aA(C d2=(aG||gB?1:2);d2<=rm&&E+d2-1<=J;++d2){C N=E+d2-1,O=b6;
W c6=h;t jl=bt D)->W nK||(D>N?D>fY:D<aL)q hF N,kv v kI(ak)||!iL q l4 iC();ai};A(aG||gB){C b5=(J>250&&d2>5)?2:1,gG=ba fY),ie=j(1,aL);bp(G,E,N)gG=g(gG,a5[bi]+N-G);aR(G,N+1,gG)A(G-d2<aC[bi]){gG=G-1;bY aA(C D=N+1;D<=gG&&!c6;D+=b5)c6=jl(D);aR(G,E+1,N)ie=j(ie,aC[bi]-(G-E));
eY(G,E-1,ie)A(G+d2>a5[bi]){ie=G+1;bY aA(C D=E-1;D>=ie&&!c6;D-=b5)c6=jl(D)cQ{co<g(gh,24)&&!c6;++B)ei[e3[F]ae;c6=jl(M>N?M:fX;}co<g(cV[O],24)&&!c6;++B)ei[dw[O]ae;c6=jl(M<E?M:M-1);aI c6){f6=cp;bY}}l1 aM ab,ig=ba aH);aR(N,E+1,ig)A(aC[b6]<=E){S ak;lJ(P,eq;A(kI(ak)&&P.ll(dC){
P.lX(eq;iC();f6=cp;F=ab;ig=ba aH)fV!jV&&(!dc||gB||kN<=0)c3 W aD=rO(P,l,dc?10:(gB?20:14));A(aD){f6=cp;iC();}kN=aD?0:2;bX kN>0)--kN;A((eC>0.45||aG||gB||kP<=0)c3 P.kW();W aD=h;t n1=bD cM y N<=E+1||N>a5[ab]||E<aC[b6]q S ak;nZ(P,eq;A(kI(ak)&&P.kM(dC){P.oI(eq;P.kW();
iC();aD=f6=cp;ai}eF}v aG&&eC>0.45){l1 aM ab;d(B,g(24,cV[F]))ei[dw[F]ae;A(M>E+1&&n1(E+1,M))aK;A(M<E-1&&n1(M+1,E))bY aI!aD||gB||aG)l1 aR(N,E+2,J){A(N>a5[ab])aK;n1(dC;}kP=aD?0:5;bX kP>0)--kP v jV&&(dc||mh||gB||kO<=0)c3 W aD=rP(P,l,(dc||mh)?16:10);A(aD){f6=cp;
iC();}kO=aD?0:5;bX kO>0)--kO v f6)bY T fa;bh rd(b7,H&b,ks;A(aW){aq w C rQ[]={2,3,4,6,8};ej(dF?22:10)bG eu{C b5=b8 ba 22),ba dF?160:95)),E;A(an&&f<6&&J>=30){C ay=rQ[bs(5)],rl=b8 1,ay-1)*J/ay;E=dI(rl-b5/2+b8-8,8),1,J-b5+1)cQ E=dk-b5+1);H fo=(an&&(f&1))?(f%4==1?0.35:1.5)bI;
A(ng(P,E,E+b5-1,b,fo,l lC ct{cW ji bZ K=1;K<=J;){af i{};C k=K;bN(k<=J&&!i.dt(bb k])&&!dK[bb k]]){i.g4(cT[bb k]]cN;++k n k-1>=K+1)ji.b3(K,k-1);K=(k==K)?K+1:k;}ej g(o(ji),dF?16:6)bG eu{t[E,N]=ji[bs(o(ji))];A(dO<8 a0 A(dO>100){E=b8 E,N-80);N=E+80;}
H fo=an?(f%3==0?0.0:(f%3==1?0.35:1.2))bI;A(ng(P,E,N,b,fo,l lC}iQ re(b7 hH&b,ks;H ac=am>=bW(0.99)?kT():a6;t pO=bD w cW&aZ,H bO y aZ bB<2)T;A(me(P,aZ,b,aG?a6:ac,aG,bO,l)||(!aG&&am>=bW(0.90)bG&&me(P,aZ,b,j(a6*4.0,ac*3.5),h,bO,l)lC};C s=1,r=J;A(kb){C Q=0;aA(t[K,k]:n6)A(k-K+1>Q){
Q=k-K+1;s=K;r=k n Q<10 q}C eA=r-s+1,jO=g(eA/3,aW?(dF?120:70):g(40,j(6,eh/2)));A(jO<2 q t di=bt G){T aS(iF-1],cq,b)+nR;};cW aZ;eg O;t n4=bD eg&a,C G,H bO){ed(a,G);aZ aU dq aZ.b3(a[dR,a[dR);pO(aZ,bO);};A(an&&!aG){jR O.b3((ap[cq]*(H)j5+ax[cq]*(H)kg)*(1.0+0.05*aN.jY()),G);
eB(cx(O))v hM)n4(O,g(eA,jO*2),0.5);bl{bc j(4,eA/3);eg K;d(B,M)K.b3(di(O[dR),O[dR);n4(K,g(M,b8 10,28)),1.0);aI!aG c3 O aU jR O.b3(di(G)+nN 0.4),G);n4(O,g(eA,jO*2),1.0)n iR{C N=!bs(3)&&eA>=24?2:1;aZ aU aA(C G=s;G+N-1<=r;G+=N+1)aZ.b3(G,G+N-1)bZ B=o(aZ)-1;B>0;
--B)bV(aZ[B],aZ[bs(B+1)]);A(o(aZ)>jO)aZ.gL(jO);pO(aZ,hM?1.0 bI);iQ rg(b7 hH&b,ks;t cc=bD w cW&a3 y b1()<l&&rX(P,a3,b,aG,l lC};A(J>=3 c3 C aJ=ba dF?12:10),jh=j(2,aJ/2);cW a3 bZ E=1;E<=J-aJ+1 bG;E+=jh){a3 aU bp(G,E,E+aJ)a3 .b3(G,G);cc(a3)n J>aJ){a3 aU aR(G,J-aJ+1,J)a3 .b3(G,G);
cc(a3);aI J>12 c3 cc(m7(P,1,J,dF?13:12,b,aG,aN,0));cc(m7(P,1,J,12,b,aG,aN,1));t iD=h1(P,b,24);ej g(o(iD),dF?10:4)bG eu{aF az={iD[f]};C rV=aW?J:g(120,j(20,eh/2))bZ V=0;V<o(az)&&o(az)<12;++V){d(i,2)aM bb az[V]+i],count=i?gh:cV[F];d(B,g(count,10)){bc i?P.bM[e3[F]ae:P.bM[dw[F]ae-1;
A(M&&M<J&&abs(M-iD[f])<=rV&&find(cx(az),M)==az.fx{az.z(M);bY}aI o(az)<4 a0 eB(cx(az));cc(oS(az.front()+1,az.back(),az));}ej(dF?16:8)bG eu{C b5=b8 ba 18),J),E=dk-b5+1);cc(m7(P,E,E+b5-1,dF?b8 11,13):11,b,aG,aN,f%4));}iQ ix(b7,W aG,ks;
H em A(!jV&&J>=6 bG y rf(P,b,g(l,b1()+(hN)*0.55)lB;A((aW||eh>=60)bG&&rd(P,b,g(l,b1()+(hN)*0.45)lB n!dc&&J>=10 bG&&(aW||eh>=20)&&re(P,aG,b,l lB;A(rg(P,aG,b,l lB;T fa;al oR(b7 bu,dy&aN){au ag a8,eV[p];cY(ag,P.X);t na=bt&gC,C&eb,S&D){gC=eb=0;S Y,k;d6 cr=ag[G];
eV[E]=G;gC+=j(0,aC[E]-G)+j(0,G-a5[E]);}bH nO eV[F]>=eV[O])++eb;kX(ag,aT);};C gC,eb;S D;na(gC,eb,D);t jH=bt B,C M,S Z){T(Z>a7?(Z-a7)*a6*100.0 bI)+B*5.0+M*20.0;};H by=jH(gC,eb,D),cc=b1()bZ B=0;!aP;++B y(B&255)==0 dl>=l)aK;H fG=2.0*pow(2.5e-4,g(cF(b1()-cc)/j(1e-4,l-cc)));
C E=dk),N=dk);A((gC||eb)&&bs(4)){ej 8&&E>=aC[ag[E]]&&E<=a5[ag[E]]eu{C G=dk);A(G<aC[ag[G]]||G>a5[ag[G]])E=G;}N=dI(b8 aC[ag[E]],a5[ag[E]]),1,J)n E==N a0 bV(ag[E],ag[N]);C cI,dL;S aj;na(cI,dL,aj);H dh=jH(cI,dL,aj);A(dh<=by||aN.rM()*fG<by-dh){gC=cI;eb=dL;D=aj;
by=dh v gC&&!eb&&dS&&fF(ag)){P.f0(ag);T;ct bV(ag[E],ag[N]);}al mU(b7 bu,dy&aN,H jk=cF H hA=cF W aG=h){H cc=b1(),ls=l-cc;A(ls<=0.002||J<=2)T;bS X=P.X,*bM=P.bM;t k2=bt F){T bM[e3[F][aN.oX(gh)]];};t gJ=bt F){T bM[dw[F][aN.oX(iN]];};H fH,jb;A(aG){fH=j(cF 0.02*a7/j(1,J));
jb=1e-4 cQ{H cz=j(hb*0.55,kq*0.7),hp=hq(gX);cK cD;ej 350&&cD bB<180 eu cr=dk),F=ab,D;A(gh&&(f&1)){D=k2(F)cu<E)++D;bX iN{D=gJ(F)cu>E)--D cQ D=b8 aL,aH)cu==E||D<aL||D>aH a0 hF E,kv;H ho=hq(dT+bJ,P.dV+cS,am+bK)-hp;A(ho<-1e-9&&ho>-0.2)cD.z(-ho)n cD bB>=16){C a=o(cD)/2;
ij(cD fZ,cD fZ+a,cD.fx;cz=cD[a]*0.55;}cz=dI(cz,8e-5,0.04);fH=cz*jk*0.68;jb=g(fH*0.4,j(1.5e-7,cz*0.035*hA));}H i3=am>a7?8.0+2.0*fA:1.0+fA,fn=bE mi=0.0;t oP=bD){S a=f3+dT;fn=a>0?log((H)a):-30.0;mi=a>0?1.0/a bI;};oP();t g3=bD gY)->H{A(aG)T-(H)D;
H Z=(Y-dT)*mi,gE=(mi>0.0&&eQ(Z)<0.04)?(fn+Z*(1.0-Z*(0.5-Z/3.0))):gj>0?log((H)gj)):-30.0);T gE-a6*D hG k-(D>a7?i3*(D-a7)*a6 bI);};H kQ=g3(gX),fG=fH,gG=log(jb/fH),lR=0.0;C hW=0,kf=0,mA=0;W jm=aG||ls<=1.0;S aY=am;au cv a8;A(aG)cY(cv,X);aq H id[1025];
A(id[1]==0.0)du(a,1024)id[a]=log(a/1024.0);t ly=bD hE)->W{H i=g3(dT+bJ,P.dV+cS,am+bK)-kQ;A(i>=0.0)ai A(i<-12.0*fG q aO Z=aN.hi();C a=(C)(Z>>54);H a4=(Z&0xFFFFFFFFULL)*2.3283064365386963e-10;T(a?id[a]+a4*(id[a+1]-id[a]):log((a4+1e-12)/1024.0))*fG<i;};t lr=bD y!jm)++mA;
A(aG){kQ=-(H)am;A(am<aY){aY=am;cY(cv,X);ct{oP();kQ=g3(gX);}dn};t hh=bD eO)nK||(D>N?D>a5[b6]:D<aC[ab]))T;hF N,kv;A(ly(ak)&&iL){l4 lr(b0;W eD=!jV;C eT=350,e2=gv>=j(3,J/25)?600:900,jC=960,no=jC+(eC>0.65?240:(eC>0.35?80:0));C r6=no+(eD&&!dc?330:0);S ch=dT;C fN=o(iW);
t mK=bD){T pm);};t nz=bt F,C&s,C&r){s=aL;r=aH;A(ck&&fp){aB(c,bv[F])s=j(s,cP+1);l5 r=g(r,cP-1 b0;aF cy=eD?h1(P,dE(dT),44):aF{};aA(aO B=0;;++B y!jm)++kf;A(aG&&am<=a7)aK v aG&&(B&63)==0){lR+=am>a7;++hW n(B&4095)==0){H di=b1();A(di>=l)aK;
H bq=(di-cc)/ls v jm&&kf>=16384 y bq<0.08&&mA<kf*0.06&&fH<0.04){fH=g(0.04,fH*1.65);gG=log(jb/fH)cQ jm=m;kf=mA=0;}fG=fH*exp(gG*bq)v aG&&hW>0){H ca=lR/hW;lR=0.0;hW=0;A(bq>0.88?(ca>0.0||am>a7):ca>0.3)i3=g(1e6,i3*(bq>0.88?1.6:1.25));bl A(ca<0.08&&am>=bW(0.97))i3=j(0.25,i3*0.85);
kQ=g3(gX)n eD&&(B&16383)==0)cy=h1(P,dE(dT),44)v aG&&(B&65535)==0&&llabs(dT-ch)>j(5000LL,(f3+ch)/25)){ch=dT;i6(dE(dT)b0 C Q=bs(r6);A(Q<eT)cr=mK(),F=ab,s,r,D;nz(F,s,r);A(s>=r a0 A(eD&&hI<88&&(gh||iN){A nH[F]){D=k2(F)cu<E)++D cQ{D=gJ(F)cu>E)--D n D<s||D>r)D=b8 s,r)cQ{
C i=hM?J:ba j(8,eh/2));D=b8 j(s,E-i),g(r,E+i));}hh(E,E,D);bX Q<e2)cr,N,D=-1,e=hI,K=o(cy)v aW&&!aG&&e>=48){C aD=b8 2,ba 4<<bs(4))),M=dk-aD+1);hh(M,b8 M,M+aD-2),M+aD-1);ey;bX eD&&K&&e<28){C G=cy[bs(g(K,18))],Z=bi v cV[Z]a0 bc gJ(Z);A(M>G+1){E=G+1;N=M-1;bX M<G){
C a=K>=2&&!hM?cy[bs(K)]:b8 M,G-1);E=M;N=(a>=M&&a<G)?a:b8 M,G-1);D=G cQ ey;bX K>=3&&e<60){ew hI<70?g(K,18):K,Z=cy[bs(x)],a1=cy[bs(x)];A(Z==a1 a0 A(Z>a1)bV(Z,a1);E=Z+1;N=a1 cQ{C Z=hI,x=b8 2,j(2,g(J-1,Z<45?5:(Z<78?20:j(2,J/3)))));E=dk-x+1);N=E+x-1;}
C F=ab,O=b6 cu<1 y eD&&hI<88&&(gh||cV[O])){A nH[O]){bc k2(F);D=M>N?M:M+1 cQ{bc gJ(O);D=M<E?M:M-1;ct D=(K&&!hM)?cy[bs(K)]:b8 aL,fY);}hh(E,N,D);bX Q<jC)cr=mK(),F=ab,s,r;nz(F,s,r);A(s>=r a0 C N=(!bs(5)&&E<r)?E+1:((eD&&hI<72&&(gh||iN)?(nH[F])?k2(F)+1:gJ(F)-1):b8 s,r));
A(N<s||N>r||N==E a0 A(E>N)bV(dC;A(N>a5[ab]||E<aC[b6]a0 S ak;lJ(P,eq;A(ly(ak)&&P.ll(dC){P.lX(eq;lr();}bX Q<no)cr=mK();A(E>=J a0 ew ba a5[ab]);A(x<=E a0 C N=(eD&&eC>0.45&&hI<70&&E>1&&cV[d8])?gJ(d8):b8 E+1,hM?g(x,E+j(4,g(60,eh))):x);A(N<=E||N>x||E<aC[b6]a0 S ak;
nZ(P,eq;A(ly(ak)&&P.kM(dC){P.oI(eq;lr();ct{C Z=dk-1)v cV[X[Z]]a0 C a1=gJ(X[Z])-1;A(a1==Z||!a1||!cV[X[a1]]a0 C bm=gJ(X[a1])-1;A(Z<a1 y bm>a1)hh(Z+1,a1,bm);bl A(bm<Z)hh(bm+1,Z,a1);bX a1<bm&&bm<Z)hh(a1+1,bm,Z);aI aG y am>aY)P.f0(cv);bX aP&&e0>=bW(0.94))fA=dI(0.5*fA+0.5*i3,bE 200.0);
bl fA*=0.5;al rK(b7 bu,dy&aN){eE)T;hc(P,m,f2(l,0.14),m);eE)T;ix(P,m,f2(l,0.14),aN,m);eE)T;mU(P,l,aN,cF cF m);eE){dn T n iR hc(P,m,l,m);al rA(b7,dy&aN,C m8 y J<8||m8<=0)T;A(aW&&eC>0.5&&J>=16&&bs(3)!=0){C ea=b8 2,J/3),c0=b8 ea+2,2*J/3),pK=b8 c0+2,J-2);au a9 a8;
kw;C a=1;du(G,ea)lF aR(G,pK+1,J)lF aR(G,c0+1,pK)lF aR(G,ea+1,c0)lF S cD,dh,aj dA;de(a9,cD,dh,aj,a2);A(a2&&aj<=bW(1.04)){P.f0(a9);dn T;}}C lW=0,fN=o(iW);S p6=bW(1.04);ej m8*14&&lW<m8 eu{S ak v dc&&!hM){
C gD=b8 1,g(j(1,J/6),30)),E=dk-gD+1),N=E+gD-1,D=b8 aC[P.ab],a5[P.b6])cu>=E&&D<=N a0 hF N,D,el);A(iL){jZ(P,el,ak);A(am+bK<=p6){l4 dn++lW;}ct cr=pm-1);C F=P.ab,r=ba aH);A(ck)l5 A(P.cP-1<r)r=P.cP-1;A(E>=J||dK[F]||r<=E a0 C N=b8 E+1,r);A(dK[P.b6]a0 A(P.ll(dC){
lJ(P,eq;A(am+bK<=p6){P.lX(eq;dn++lW;}}}}al i4(bS X){aq char bU[1<<16];char*M=bU;d6{A(G>1)*M++ =' ';C O=bi+1,iX=0;char f[8];bN(O){f[iX++]=(char)('0'+O%10);O/=10;}bN(iX)*M++ =f[--iX];}*M++ ='\n';fwrite(bU,1,(size_t)(M-bU),stdout);}dH gk{gx X;S jW,D=0 dA=h,fM=h;
bj az=-1;C cg=0;};dH o7{H fJ,qZ;};dH o6{H fJ;bS rp;};H nY hS,C,bL*M){C Q=*(bS)M;T Q==0?-(H)aH*1e6-gd:Q==1?(H)aL*1e6+gd:Q==2?-(H)gd:Q==3?(H)gd:Q==4?-(H)gw[F]:(H)gw[F];}H qi hS bq,C G,bL*M){w t&D=*(w o7*)M;T(bq<J?aS(bq,F,D.fJ)bI)-D.qZ*0.002*gw[F]/J+(aH-G<5?1e-4/j(1,aH-G+1)bI);
}H qg hS bq,C,bL*M){w t&D=*(w o6*)M;T((bq<J&&D.rp[bq]==F)?10.0 bI)+(bq<J?aS(bq,F,D.fJ)bI)-0.0004*(an?(H)gw[F]:0.5*(aL+aH))/J;}H qj hS,C,bL*M){T-gw[F]+((dy*)M)->jY()*100.0;al lH(fu,bS E,C cg){gk K;cY(K.X bC,E);K.cg=cg;de(K.X bC,l6,K.a2)v K.a2)T;K.fM=K.dS;A(K.fM){
K.az=e5(l6);kh(K.X bC,l6);}aE.z(cn(K))bQ W qY(w gk&E,w gk&N){T E.fM!=N.fM?E.fM>N.fM:(E.fM?E.az>N.az:E.D<N.D);al m6(fu){bp(B,1,o(aE)){gk G=cn(aE aV;C V=B;bN(V>0&&qY(G,aE[V-1])){aE[V]=cn(aE[V-1]);--V;}aE[V]=cn(G);}al om(fu,bS a9,dP l,C cg,C fi,W qJ){S aT dA;
de(a9,hT;A(a2){gZ,cg);T;}au aX a8,bP[p],dL[p];A(ck){H ac=an?(qJ?a6*3.0:a6)bI;d(i,2){cY(aX,a9);d6 bP[aX[G]]=G;C K=i?-1:1;as aM ee[i?J-1-B:B],Q=i?J+1:0,M=bP[F];aB(c,(i?cG[F]:bv[F]))Q=i?g(Q,bP[c]):j(Q,bP[c]);A(i?(M>Q):(M<Q)){C N=Q,e=i?j(1,aL):ba aH);H aw eH;
S ec=0,cm=0 bZ a=M+K;i?(a>=e):(a<=e);a+=K){C c=aX[a];ec+=ap[c];cm+=ax[c];A(i?(a<=Q):(a>=Q)){C Z=i?aX[a-1]:c,a1=i?c:aX[a+1];S bK=i?(ad*cm-at*ec):(at*ec-ad*cm);H bf=aS(Z,F,b)+aS(F,a1,b)-aS(Z,a1,b)-ac*bK;A(bf>aw){aw=bf;N=a;}}}aA(C G=M;G!=N;G+=K){aX[G]=aX[G+K];
bP[aX[G]]=G;}aX[N]=F;bP[F]=N;}}de(aX,hT;A(a2 y D>a7&&an)k6(aX);lH(aE,aX,cg)fV fi>0){fk(dL,dL+J,-1);bp(G,1,J)A(!ef[a9[G]][a9[dr])dL[a9[G]]=a9[dr;o6 hk{b,dL};A(jB(aX,m,qg,&hk,fi,l))lH(aE,aX,cg b0 bT S mS(fu,w aF&fd,H b,C cg bu,cK*rw fT,cK*rx fT y fw)T-1;
aF k0 v lh(fd,b,bE k0,l,-1,-1,rw,rx))T-1;S Y=0;co+1<J;++B)Y+=be[k0 ae[k0[c1];au a9 a8;kw;as a9[c1=k0[B];A(aW){le(a9);gZ,cg);A(eC>0.7){gM(a9+1,a9+J+1);le(a9);gZ,cg+100);ct om(aE,a9,b,l,cg,40,h);T Y;al q5(fu,w cw&hs,dP l,C cg,H fo y fw)T;au a9 a8;kw;bc 1;g1 Y:hs){
aF K;C k=M>1?a9[M-1]:-1;A(o(Y)<=1||!lh(Y,b,fo,K,l,k,-1))K=Y;aB(F,K)a9[M++]=F n M==J+1)om(aE,a9,b,l,cg,(!fp||!ck)?32:0,m);al oW(fu,dP l,w cK&c4,w cK&d1){W ow=(o(c4)>=J&&o(d1)>=J);aq W ca[p];C mw=0;as{ca[B]=((ax[B]*kg+ap[B]*j5)*a6<0.02);mw+=ca[B];}cK ni=c4,nj=d1;
t k7=bD cw go,H ac,C cg,H fo,W r1=h y!ow||go bB<2||fw)T;au iB[p];S cB[32],bn[32],bk[32],cm[32];H q4[32],hu[32],e7[32],h6[32]bZ c5=0;c5<4 dB c5){C bz=o(go);A(bz<2||bz>32)aK;d(D,bz){cB[D]=bn[D]=0;aB(F,go[D]){iB[F]=D;cB[D]+=ad;bn[D]+=at;}}bk[0]=cm[bz-1]=0;
bp(D,1,bz)bk[D]=bk[D-1]+cB[D-1];eY(D,bz-2,0)cm[D]=cm[D+1]+bn[D+1];W je=(c5==0&&mw>0&&mw<J/2);cw pE(bz);C c6=0;bH{d(D,bz)hU=hu[D]=e7[D]=h6[D]eH;gb A(O!=F&&(!je||!ca[O])){C D=iB[O];H hD=aS(O,F,b)+ni[O],kp=aS(F,O,b)+nj[O];A(hD>hU){hu[D]=hU;hU=hD;bX hD>hu[D])hu[D]=hD;
A(kp>e7[D]){h6[D]=e7[D];e7[D]=kp;bX kp>h6[D])h6[D]=kp;}C aY=iB[F];H aw eH;d(D,bz)A(hU>-1e29){S rt=cB[D]-(iB[F]==D?ad:0),X=bn[D]-(iB[F]==D?at:0);H qx=(r1&&hu[D]>-1e29)?(0.5*(hU+hu[D]+e7[D]+h6[D])):(hU+e7[D]);H bf=qx-ac*a6*(at*(bk[D]+(rt>>1))+ad*(cm[D]+(X>>1)));
A(bf>aw){aw=bf;aY=D;}}c6+=(aY!=iB[F]);pE[aY]fR}go aU aA(t&Y:pE)A(!Y cE)go.z(cn(Y))v c6)aK n go bB>=2)hJ go,b,l,cg,fo);};cw a3;co<J;){C V=B+1;bN(V<J&&ap[bg ae*ax[bg c2==ap[bg c2*ax[bg ae)++V;a3 .b3(bg+B,bg+V);B=V n a3 bB>=2&&a3 bB<=32){hJ a3,b,l,31,0.0);
A(a3 bB<=16 y ow c3 C K=J+1;cK Q(K*K,0.0),hm,hn;aF e;as{Q[B*K+B]=1e18;d(V,J)A(B!=V)Q[V*K+B]=-aS(B,V,b);}Q[J*K+J]=1e18;A(jM(K,K,Q,e,l,&hm,&hn))as{ni[iI c4[B]+hn aV;nj[iI d1[B]+hm aV;}}k7(a3,cF 30,bE h);k7(a3,cF 130,bE m b0 aA(C ay:{2,3,4,6,8,12,16})A(ay*3<=J c3 cw cA;
d(B,ay)cA.b3(bg+B*J/ay,bg+(B+1)*J/ay);hJ cA,b,l,32+ay,0.25);A(ay<=3 bG)hJ cA,b,l,160+ay,1.8);A((ay==2&&j2<bW(0.75))||(ay>=3&&ay<=8)){k7(cA,cF 140+ay,0.35,h);A(ay<=6)k7(cA,2.2,150+ay,0.6,h)n ay==8)aA(C a4=0;a4<3 dB a4){H da=(a4==0?0.005:(a4==1?0.02:0.06))*a7;
cw g6;co<J;){aF Y;S ne=0,ov=0,it=0;bN(B<J)aM bg[B];S gV=ad*ov-at*ne v Y cE&&it+gV>da)aK;it+=gV;ne+=ad;ov+=at;Y fR++B;}g6 .z(cn(Y))n g6 bB>=2&&g6 bB<=40)hJ g6,b,l,170+a4,0.4 b0 al rB(fu,H&b bu){aF fd(J);iota(cx(fd),0);cK c4,d1,jo,ke;S h0=mS(aE,fd,b,20,l,&c4,&d1);
A(h0>=0&&b*(f3+h0)<0.94 c3 H s=b,r=g(b*25.0,dE(h0));bj c8=aP?cX:-1.0L;co<(aW?7:4)&&r>s*(aW?1.015:1.05)bG;++B){H Q=iG;S Y=mS(aE,fd,Q,29,l,&jo,&ke);A(Y<0)aK;(Q*gj)<1.0?s:r)=Q eL&&cX>c8){c8=cX;c4=jo;d1=ke;}}b=iG;A(aW bG&&mS(aE,fd,b,29,l,&jo,&ke)>=0){c4=cn(jo);
d1=cn(ke);aI aW&&an&&J>=20)oW(aE,b,l,c4,d1)v aW c3 t iY=bD w cw&hs,C jk y hs bB<2||fw)T;bc 1,bO=0;g1 Y:hs){C K=o(Y),r=M+K-1;bO=j(bO,K);aB(F,Y)A(aL>r||aH<M)T;M=r+1 n M!=J+1||bO<4)T;hJ hs,b,l,jk,an?0.25 bI);A(an&&bO>=24 c3 cw a3;W b5=h;g1 Y:hs){C K=o(Y);W mf=(K>=24);
A(mf&&ck){af i{};aB(F,Y)i.g4(cT[F]cN;aB(F,Y)A(i fU){mf=h;aK;aI!mf){a3 .z(Y);ey;}b5=m;t E=Y;eB(E bC,E bC+K,iV);a3 .b3(E fZ,E fZ+K/2);a3 .b3(E fZ+K/2,E.fx n b5)hJ a3,b,l,jk+2,0.35 b0;C ox=0 v fp){au fK a8,fL a8;df(fK eK(C)fS;df(fL eK(C)fS;as{++fK[aC ae;++fL[a5 ae;
}d6{fK[G]+=fK[cO;fL[G]+=fL[cO;}cw jK;C eb=0;d6 A(fK[G]==G&&fL[G]==G){aF N;as A(aC[B]>eb&&a5[B]<=G)N.z(B);jK.z(cn(N));eb=G n jK bB>=2&&jK bB<=40){ox=o(jK);iY(jK,50);aI ck c3 C Q=*max_element(gA,gA+J);A(Q>=1&&Q<=30&&Q+1!=ox){cw fn(Q+1);as fn[gA ae.z(B);iY(fn,56);
aI an&&J>=20&&j6<=J&&fp&&!cl bG)oW(aE,b,f2(l,0.22),c4,d1 b0 W i2(bS h8,bS hz,H b);bT bL rC(fu,H b,W c5,dy&aN){au a9 a8,eS a8;H l=dQ*0.56,eZ<=64?g(0.95,dG*0.25):g(1.32,dG*0.34));W qe=(!aW&&(c5||(an&&eZ<=64)))||(aW&&c5&&an);A(qe c3 H cv=aP?en:b,ml=0.02;S jW,D=0;
W km=h;C qU=j(512,96000000/j(1,J*36));t hY=bD H gT,H ac,C qT,W h2,C qz,H ri,C qy,W fg,C*pJ fT y fw q W F=h;H o2=0.0 v lP(gT,2.0e-6,ac,g(qT,qU),h2,a9,aT,l,&F,ri,qy,fg,&o2)q ml=j(0.008,o2)cu>a7&&an){k6(a9)dA;de(a9,hT;}gZ,qz);km=F;A(pJ)cY(pJ,a9);ai};A(eZ<=64){
C gq=dI(450000/j(1,J*j(8,eZ)),220,900);H mq=(c5&&an)?0.5 bI,mu=an?a6 bI;C j9=c5?2:0;t kG=bD H E){T c5?E bI;};W fB=hY(kG(cv),mu,gq,m,70,mq,c5?1:0,h,eS);H gu=ml eL)cv=en;C ff=gq v km c3 ff=dI((C)(gq*((hN)*0.45/gu)),gq+120,eZ<=40?18000:4000);
fB=hY(kG(cv),mu,ff,m,71,mq,j9,h,eS)||fB eL)cv=en n fB&&km&&dS c3 H kH=dE(Y);W qK=(a7==eW);co<(c5?3:1)bG;++B y!hY(kG(kH),a6,j(3000,ff),qK,73+B,bE 0,h)||!km||D>a7)aK v c5){i5=m;bY H cU=dE(Y);A(eQ(cU-kH)<=kH*1e-7){i5=m;bY kH=cU;
aI!i5 c3 C lj=dI((C)(gq*((hN)*0.85/gu)),220,g(ff,2400));A(hY(kG(cv),mu,lj,m,72,mq,j9,m)&&fB)i2(eS,a9,cv);A(an&&c5 c3 gi a6*3.0,g(1100,gq*2),m,76,cF 2,h)eL&&e0>=bW(0.96)bG)gi a6*10.0,g(900,gq*2),m,77,cF 2,h);}ct{H qk=l;l=f2(l,0.52);W p7=!aW&&hY(b,bE 1400,m,78,bE-1,h);
l=qk;C gp=aW?180:(cl?320:(eZ<=120?640:380));H rE=ma>bW(0.95)?5.0:(ma>bW(0.85)?2.0:1.0);H js=an?(cl?a6*rE:a6)bI,rh=an?(cl?0.0:0.75)bI;bj cb=aP?cX:-1.0L;W fB=gi js,gp,m,70,rh,cl?0:1,h,eS);H gu=ml;S p5=D;
W rb=fB&&cb>0.0L&&(aW?(D>a7||e5(aT)<cb*0.992L):((!cl||p7)&&dS&&e5(aT)<cb*0.975L))eL)cv=en v rb c3 H e=hN;C nX=(C)(gp*(e*0.45/gu)),ii=(C)(gp*(e*0.80/gu)),ff=gp,j9=cl?0:2;H pD=cl?((!fB||p5>a7)?js*1.8:j(a6,js*(p5<bW(0.995)?0.65:0.80))):js;H pC=an?(cl?0.0:1.0)bI;
A(nX>=gp+60||(cl&&ii>=220)){ff=dI(nX,g(ii,cl?220:gp+60),g(ii,cl?1400:2200));fB=gi pD,ff,m,71,pC,j9,h,eS)||fB eL)cv=en;}H gK=hN;A(gK>=gu*0.40){C lj=dI((C)(gp*(gK*0.85/gu)),180,g(ff,cl?1100:1600));
A(gi pD,lj,m,72,pC,j9,m)&&fB)i2(eS,a9,cv)n an&&!cl&&aP&&e0>=bW(0.96)bG)gi a6*3.5,g(1000,ff),m,76,cF 2,h);A(dc&&aP&&an&&!p7){l=dQ*0.64,1.05)dA=gi 2*a6,800,m,79,cF 2,m,eS);A(gi 2*a6,720,m,79,cF 2,h)&&a2)i2(eS,a9,cv b0 aI aE cE){gk K;K.X[0]=K.X[J+1]=J;as K.X[c1=ee[B];
de(K.X bC,l6,K.a2);aE.z(cn(K));}m6(aE)v aP){oZ(m,dQ*0.52,0.15));lm();A(ck)nu(dQ*0.56,0.12));H fr=dQ*0.62,0.22)bZ a=0;a<3 dl<fr;++a){C Q=a==0?4:(a==1?2:5);A(jB(a9,a<2,nY,&Q,128,fr))gZ,80+a);}m6(aE)bZ e=0;!aP dl<dG*0.90;++e){C hv=g(e,o(aE)-1);
lA aE[hv].X bC)v aE[hv].a2)oR(P,dQ*0.94,0.6),aN);bl{rK(P,dQ*0.90,0.45),aN);eE&&fF(P.X))aK;A(e>=2&&!aP)oR(P,dQ*0.94,0.6),aN)n e>=6&&!aP dl<dG*0.88&&jB(a9,m,qj,&aN,32,dQ*0.90,0.08))){gZ,85+e);m6(aE)fV aP&&an&&e0>=bW(0.988)){H aw=bE hp=hq(fb,ld,0);g1 aa:aE)A(!aa.fM&&aa.a2&&aa.D>e0){
H nv=(aa.D-e0)*a6,ho=hq(aa.Y,aa.k,0)-hp;A(nv>1e-4&&ho>0.0)aw=j(aw,ho/nv);}fA=dI(aw-cF bE 40.0);A(e0>=bW(0.995))fA=j(fA,3.0);}bh i2(bS h8,bS hz,H b){au g9 a8,mc[p][2],fE[p][2],a9 a8;aq S cA[p][2],dg[p][2],aY[p][2];aq int8_t oU[p][2],b9[p];C Q=0,i=0;g9[0]=0;
aO pX=0,pY=0,hf=0,ou=0;d6{pX^=kr[h8[G]];pY^=kr[hz[G]];hf+=nA[h8[G]];ou+=nA[hz[G]];A(pX==pY&&hf==ou)g9[++Q]=G n Q<2 q S pU=i9;d(B,Q){C s=g9[B]+1,r=g9[c1;jR A(h8[G]!=hz[G]){++i;bY d(D,2){bS a=D?hz:h8;S Z=pU,aa=0,jW;jR aM a[G];aa+=at*Z+iA[F]*ad;Z+=ad;A(G<r){
Y+=be[F][a[dr];k+=bw[F][a[dr];}}cA[eG=Y;dg[eG=k;aY[eG=aa;mc[eG=a[s];fE[eG=a[r];}jR pU+=ap[h8[G]]n i<2 q kw;W fa=h;bj c8=aP?cX:-1.0L;t mO=bD H ac,S&c7,W&e8)->W{t j4=bt B,C D){T b*cA[eG hG dg[eG-ac*aY[eG;};H ar[2]={j4(0,0),j4(0,1)};bp(B,1,Q){H b4[2];d(D,2){
H ib=ar[0]+aS(fE[B-1][0],mc[eG,b),ic=ar[1]+aS(fE[B-1][1],mc[eG,b);oU[eG=ic>ib;b4[D]=j(ib,ic)+j4(B,D);}ar[0]=b4[0];ar[1]=b4[1];}C D=ar[1]>ar[0],dx=0;eY(B,Q-1,0){b9[B]=(int8_t)D;dx|=1<<D;A(B)D=oU[eG n dx!=3){c7=0;e8=h;eF}
d(B,Q)hx(a9+g9[B]+1,(b9[B]?hz:h8)+g9[B]+1,g2(C)*(g9[c1-g9 aV);S Y,k dA;de(a9,Y,k,c7,a2);e8=a2&&c7<=a7;A(e8){kh(a9,Y,k,c7);bj M=e5(Y,k,c7);A(M>c8){c8=M;cp;}}T a2;};S c7=0;W e8=h;A(mO(a6,c7,e8)&&!e8&&c7>a7){H s=a6,r=a6*2.5 bZ K=0;K<10&&!e8;++K){mO(r,c7,e8)v e8){
s=r;r*=3.0;aI e8)d(K,6){H h4=iG;mO(h4,c7,e8);(e8?r:s)=h4;}}T fa;al rJ(C jz bu){gx ol=lG,d3,s,r,oh;C og=jz<2?13:22;W iu=jz&1;d6 aM ol[G];oh[F]=iu?J+1-G:G;s[F]=aL;r[F]=aH;aL=j(aL,G-og);aH=g(aH,G+og);}S aT;H gT=en;
H ac=iu&&e0>bW(0.99)?g(kT(),5*a6):a6 dA=lP(gT,2e-6,ac,jz<2?480:300,h,d3 bC,aT,l,nullptr,bE 0,iu,nullptr,oh bC,hb*(jz<2?0.12:0.23));bH{aL=s[F];aH=r[F]n a2)i2(d3 bC,ol bC,gT);al rD(fu,H b,W c5,dy&aN y c5)i6(aP?en:b);C cz=(!aE cE&&aE[0].fM)?aE[0].cg:0;br<gx>gP eL)gP.z(lG);
g1 aa:aE y!aa.fM&&aP)ey dA=m;g1 K:gP){C i=0;d6 i+=(K[G]!=aa.bi);A(i<j(4,J/10)){a2=h;aK;aI a2){gP.z(aa.X);A(gP bB>=4)aK;aI gP cE)gP.z(aE[0].X);br<pair<bj,gx>>bo;t k8=bD w b7 y am>a7)T;H E=dE(dT);g1 k:bo)i2(P.X,k.dW bC,E);bj az=e5(gX);C h4=j(6,J/15),fK=-1,bx=J+1,fP=-1;
d(B,o(bo)){C i=0;d6 i+=(bo[dR[G]!=cq);A(i<bx){bx=i;fK=B n fP<0||bo[B].cZ<bo[fP].cZ)fP=B;}t dx=bD){gx Z;cY(Z bC,P.X);T make_pair(az,Z);};A(bx<h4 y fK>=0&&az>bo[fK].cZ+1e-12L)bo[fK]=dx();bX o(bo)<6)bo.z(dx());bl A(fP>=0&&az>bo[fP].cZ+1e-12L)bo[fP]=dx();};H l=dQ*0.54,0.24);
co<o(gP)bG;++B){H K=f2(l,B?0.045:0.12);lA gP[B]bC);eE){hc(P,h,b1()+(K-b1())*0.55,h);ix(P,h,K,aN,h);k8(P);aI aP&&c5)i6(en);W lY=((cz>=20&&cz<60)||(cz>=120&&cz<180))&&aW&&!an&&eC<=0.70;W mW=(eW>=bW(0.997))||(gv>J/2)eL&&((!lY&&!dc&&!mW)||eC>0.65)dl<dG*0.72){
W aD=(eC>0.65);H F=aD?g(1.57,(dG-b1())*0.75):g(2.38,(dG-b1())*0.81);A(F>0.04){lA dD);mU(P,b1()+F,aN,aD?0.65:0.55,aD?0.15:1.5);A(am>a7&&am<=bW(1.04)){k6(P.X);P.mP();}eE dl<dG-0.05){hc(P,h,dQ-0.04,0.08),h);
k8(P)n c5)i6(en b0 H oM=(lY||mW)?0.06:(dc?0.16:0.22),cf=(lY||mW)?0.12:(dc?0.28:0.45);l=dG-0.01;iT ag;hK aP?dD:aE[0].X bC);S fn=fb;bj jp=cX;C a3=0,e9=0;H n3[]={0.25,0.25,0.25};C iX[]={0,0,0};bN(iR{++e9;A(c5&&aP&&J>=40 dl+0.14<l y!aW&&eZ>25&&e9%4==2&&e9<16)rJ(e9/4,f2(l,0.26));
A(eh>=50&&e9%5==1&&e9<18&&(aW||e9>1)){hK dD);qu{ag,en,f2(l,0.065)}.rN(b0 H gE=hN;A(gE<0.012)aK;H K=g(0.24,gE),iz=b1()+K;A(a3>=2&&e9%3==2&&bo bB>=2){aF Y;d(B,o(bo))A(!aP||bo[B].cZ>=cX*0.985L)Y.z(B);A(Y bB>=2)hK bo[Y[bs(o(Y))]].dW bC);bl A(aP)hK dD);bX aP)hK dD);
C G=(e9-1)%3,bP=iX[G]+(a3>=3?g(10,a3):0);A(bP>0&&e9>1)rA(ag,aN,g(bP,j(4,g(20,J/8))));H gz=(a3>=3&&e9%3==0)?j(cf,0.42):cf;bj fr=cX;A(gz>0.04)mU(ag,b1()+K*gz,aN,n3[G],0.25);W oO=aP&&cX>fr+1e-12L;fr=cX;A(ag.ds>a7&&ag.ds<=bW(1.04)){k6(ag.X);ag.mP()n ag.ds<=a7 dl<iz){
hc(ag,h,b1()+(iz-b1())*0.50,a3>=2||e9==1);ix(ag,h,iz,aN,m);k8(ag);bX aP dl<iz){hK dD);ix(ag,h,iz,aN,m);k8(ag);}W hD=aP&&cX>fr+1e-12L;A(oO||(gz>=0.12&&hD&&bP>0))cf=g(0.65,cf*1.25+0.06);bl A(gz>0.04)cf=j(oM,cf*0.78);A(hD&&!oO&&!bP)cf=j(oM,cf*0.88)eL&&cX>jp+1e-12L){
jp=cX;a3=0;A(c5&&llabs(fb-fn)>j(2000LL,(f3+fn)/50)){fn=fb;i6(en);ct{++a3 eL c3 hK dD);hc(ag,h,f2(l,0.05),a3%2==0);ix(ag,h,f2(l,0.06),aN,m);A(cX>jp+1e-12L){jp=cX;a3=0;aI a3>=8)a3=0;}}au a9 a8;A(aW&&aP){cY(a9,dD);le(a9);fF(a9)n aP){S aT dA v de(dD,hT){aP=h;
g1 aa:aE)A(fF(aa.X bC))bY}}}C main(){using namespace rT;o9=lu::now();aq qt eP;J=(C)er;A(J<=0)T 0;i9=er;a7=er;hV=(J+63)>>6;a6=1.0/a7;as{oB[B]=eP.ms();ap[B]=er;ax[B]=er;iA[B]=er;f3+=oB[B];lt+=ax[B]*i9+iA[B]*ap[B];kg+=ap[B];j5+=ax[B];}lx=f3+100000LL*(J-1);as d(V,J)be[es=eP.ms();
as d(V,J)bw[es=(f7)eP.ms();j6=(C)er;mG.gL(j6);d(B,j6)aM(C)er-1,O=(C)er-1;mG[B]={F,O};cG[jQ;bv[O]fR}as{mE[B]=aC[B]=(C)er;mF[B]=a5[B]=(C)er n J==1){C M[3]={1,0,1};i4(M);T 0 n J==2){C ea[4]={2,0,1,2},c0[4]={2,1,0,2};fF(ea);fF(c0);i4(aP?dD:ea);T 0;}
dy aN(0x2291A20261217ULL^(aO)(J*1000003+j6)^(aO)a7);as{kr[B]=aN.hi();nA[B]=aN.hi();}iota(bg,bg+J,0);eB(bg,bg+J,iV);S mQ=0;{S hk=i9,oi=i9;j2=0;as aM bg[B],O=bg[J-1-B];gd=B;j2+=at*hk+iA[F]*ad;hk+=ad;mQ+=ge*oi+iA[O]*g0;oi+=g0;}}an=((mQ-j2)*a6>0.002)||(mQ>a7);
oZ(h,g(dG*0.08,0.25));lm();S pN=0;as pN+=a5[B]-aC[B]+1;eh=(C)(pN/J);mh=(eh<=j(12,J/5));eZ=0;d6{C D=0;as A(aC[B]<=G&&a5[B]>=G)++D;eZ=j(eZ,D);}fp=m;co<J&&fp;++B)A(mE[B]>1||mF[B]<J)fp=h;aW=!ck&&fp;H p1=1.0/j(cF(H)(f3+50000LL*(J-1)));{H os=0,ot=0,oK=0,f9=1e30,bO eH;
C db=0,jh=J>200?2:1;co<J;B+=jh)aA(C V=B+1;V<J;V+=jh){H E=aS(B,V,p1),N=aS(V,B,p1);os+=E+N;ot+=E*E+N*N;oK+=eQ(E-N);f9=g({f9,E,N});bO=j({bO,E,N});db+=2 n db){H Q=os/db,kD=sqrt(j(bE ot/db-Q*Q));kq=kD>1e-12?kD:(bO-f9);eC=kD>1e-12?dI(1.0-(oK/(db/2))/(1.5*kD),bE 1.0)bI;
}}W fj=(kq>1e-12)v fj){co<J&&!fj;++B)d(V,J)A(B!=V&&(be[es||bw[es)){fj=m;aK;aI J<=18||eZ<=14){rU(qG,g(dG*0.50,1.5))eL&&i5){i4(dD);T 0;aI ck)nu(dQ*0.20,0.35));bl as gw[B]=hZ[B];br<gk>aE;C a9 a8;H l=dQ*0.22,0.30);hx(gl,ck?ee bC:bg,g2(C)*J);S aY=1LL<<62;
d(B,6)A((B<4||ck)&&(B<2||iR&&jB(a9,!(B&1),nY,&B,B<2?0:64,l)){gZ,B+1)v aE cE&&aE.back().D<aY){aY=aE.back().D;hx(gl,a9+1,g2(C)*J);aI!aW&&an)nm();A(fj)qX();S gI=0;as{kc Q=0;d(V,J)A(!ef[es)Q=j(Q,be[es);gI+=Q;}H b=dE(gI);A(fj){i6(b);H qa[]={bE 0.25,cF 4.0,16.0}
;co<(an?5:2)dl<dG*0.22;++B){o7 D{b,qa[B]};A(jB(a9,m,qi,&D,32,dG*0.25))gZ,10+B);aI!fj&&aP&&e0<=eW){i4(dD);T 0;}l=dQ*0.30,0.50);A(fj bG)rB(aE,b,l);rC(aE,b,fj,aN)eL&&i5){i4(dD);T 0;}rD(aE,b,fj,aN);i4(aP?dD:aE[0].X bC);T 0;}
