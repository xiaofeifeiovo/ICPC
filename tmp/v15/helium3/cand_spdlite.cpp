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
#define aB for
#define k max
#define w const
#define r auto
#define bm else
#define bL void
#define z push_back
#define aq static
#define aM break
#define ew continue
#define dV inline
#define pn data
#define nM clear
#define iN long
#define bs vector
#define dX second
#define b3 emplace_back
#define pq size
#define bN while
#define bV swap
#define gg sizeof
#define nO begin
#define pp empty
#define cZ first
#define f1 reserve
#define pr move
#define dg memset
#define dI clamp
#define dH struct
#define eP fabs
#define eC sort
#define f4 int16_t
#define fi fill
#define gO __builtin_popcountll
#define gH resize
#define gI reverse
#define ht memcpy
#define id nth_element
#define iV uint8_t
#define k9 __builtin_ctz
#define kA __builtin_ctzll
#define kN constexpr
#define d(i,n) for(int i=0;i<(n);++i)
#define aR(i,a,b) for(int i=(a);i<=(b);++i)
#define aA(i,v) for(int i:v)
#define dv(i,n) for(int i=1;i<=(n);++i)
#define bq(i,a,b) for(int i=(a);i<(b);++i)
#define cx(v) v.begin(),v.end()
#define eX(i,a,b) for(int i=(a);i>=(b);--i)
#define ak bJ,cS,bK
#define bG &&b1()<l
#define dm &&b1()
#define ek Z,a1,bn
#define cN C F,C N
#define aT Y,j,D
#define al }bT bL
#define q )T h;
#define eF T h;
#define au d(B,J)
#define dO b=dF(P.ev);
#define ad ap[E]
#define cn aB(C B=0;B
#define am P.dt
#define av ay[E]
#define a8 [p+2]
#define bH d(E,J)
#define bi X[G]
#define iB P.X[G
#define aF a5[E]
#define bC .pn()
#define aU .nM();
#define b8 aG.po(
#define aK aC[E]
#define fO ;Z;Z&=Z-1)
#define bh }bT W
#define cm std::pr
#define ei aB(C f=0;f<
#define fs d(c,hR)aB(aO
#define aN {C E=
#define aj aG.nN
#define gU P.ev,P.dW,am
#define kp w C*X=P.X,*bM=P.bM;W fY=h
#define ab X[F]
#define bX }bm A(
#define bQ .c[c]
#define eE A(am<=a7
#define hC S bJ,S cS,S bK
#define ag [p+1]
#define d7 dv(G,J)
#define d8 ;}dV bL
#define bR ;}dV
#define d9 X[F-1]
#define gV S Y,S j,S D
#define ej aR(G,F,N)
#define kq D,ek);S ak;jU(P,ek,ak)
#define n ;}A(
#define aJ }}A(
#define bB .pq()
#define c1 [&](C
#define kn H l,dz&aG,W cV){W fY=h
#define dN X[N+1]
#define fr bs<gh>&aE
#define at aq C
#define eh {C M=bM
#define b6 X[N]
#define b7 iO&P
#define ko bU,b2))T m;A(b2
#define dl b8 1,J
#define n4 S aT;W a2;df(aX,aT,a2);A(!a2
#define ep F,N,ak)
#define eq eO.ps()
#define n9 E]bQ;Q;Q&=Q-1){C O=gj(c,Q)
#define kw aB(C F=1;F<J bG;++F)
#define nA (fL&&aj(100)<72&&(cu[E]||c0
#define hD *(J+2))
#define dS B].dX
#define co bM[c]
#define nB aR(E,0,J)aR(O,0,J)
#define kx ad*ay[O]-ap[O]*av
#define ae [B]]
#define ah T m;
#define bj iN H
#define nC {A(D<1||D>J||(D>=F&&D<=N)
#define dq .dw(E);
#define dr d(B,G)
#define bk fY=m
#define iD aA(O,e0[E])
#define dT D<=a7
#define gW lA(aE,a9
#define gX ,Y,j);ey
#define hE C ek;py(F,
#define cp P.bi
#define fw cI.nO()
#define fR =nullptr
#define nD S&Y,S&j,S&G){w C*X=K.X
#define cO ,hR)
#define dp pu(P);
#define dP N-F+1
#define en dF(fZ)
#define dQ H b,H
#define kr a9[0]=a9[J+1]=J
#define dR ez(dG
#define n7 aA(O,(cd?bz[E]:c9[E]))
#define cG .pp()
#define c2 B+1]
#define bI :0.0
#define fQ .z(E);
#define n8 ((!aj(2)&&cu[E])||!c0
#define ks S&cg,S&jV,S&c8
#define kt ;A(nP(P,ak,b)&&
#define iC sqrt(t*s)
#define bZ ;aB(C
#define cP G-1]
#define fv |=1ULL<<
#define eo F][N]
#define eG =-1e30
#define ku aA(c,bz[X[G]])
#define kv q3(P,F,N,fa,b
#define aV [B])
#define dA a[1]
#define eH B][D]
#define ft b1()>=l
#define n5 X[D+1],X[D],X[D+1]
#define fu end())
#define bD [&](
#define bY aM;}
#define dn .pt();
#define fP .du(E)
#define el B][V]
#define em ;using
#define n6 dg(fa+F,0,gg(char)*
#define nF =-c;g1=k(g1,eP(c))
#define nG ;bN(D>='0'&&D<='9'){
#define eJ iP[G]
#define cq K.bl
#define dB ;W a2
#define er E][O]
#define cr }}bm
#define iH P.pw(ek)
#define v ;A(!
#define c3 [V]]
#define nH cT[E].f2(cE[O]cO)
#define jN X+F,X+N+1
#define dC bG;++
#define dD F,N)
#define eK ;A(aP
#define jO aR(B,0,J)
#define l1 K.Y,K.j,K.D
#define l2 .g0(cE[E]cO;
#define cs ;A(D
#define cQ ;}bm
#define eL a[0]
#define eM K.cR
#define l3 cE[E].du(O)
#define dU P.ev
#define ct {C F
#define gd D=hS()
#define ky aB(C V=0;V<g(
#define kz P.lB(ek,ak);
#define y ){A(
#define bE 0.0,
#define iE B]=0.5*(
#define iF .du(c)&&
#define fS gg(C)
#define fx ap[O]
#define pT (cU>t&&cU<s)?cU:((t>0.0&&s<1e8)
#define nE aG.jT()*k(1e-4,hX*
#define jK ].f2(dM cO
#define jL E].z(O)
#define bS w C*
#define bc C M=
#define fy aB(w r&
#define jM aR(G,t,s)
#define hH ,W aI,H
#define l0 ,0,gg(ar)hD
#define eI a[2]
#define iG d(B,aL)
#define pU (eM[D]-eM[N]);ey(d9,dN,d9,ab gX
#define pV ;H ao;S de;C cA;A(q4(M,ao,de,cA)
#define pW k(0LL,a4(E,x)-ax[E])+k(0LL,a4
#define pX eL>dA){bV(eL,dA);bV(aw[0],aw[1
#define gc eQ*0.5
#define pY aA(O,(cd?bz[b9]:c9[b9]))--bJ[O
#define hF -2.0e-6*
#define ba g(J,
#define bb P.X[
#define cH 1.0,
#define ds G+1]
#define gY d(O,J)
#define gZ f1(J)
#define ga hV[E]
#define gb ay[O]
#define hG aT,a2)
#define ge hU(cv,
#define iK d(c,hR)
#define jR Y=0,j=0
#define nJ bQ fO jS(gj(c,Z))
#define ph C hW=-1,jX=-1,jY=-1;S cC=0,dh
#define nK ;A(O>ao){ao=O;
#define eN cN,C D
#define dE l9 bC
#define pi *expl(-(bj)D/(bj)a7)*expl(-2.0e-6L*(bj
#define iL }T fY;bh
#define pj f bC+f bB,iQ);aA(E,f)gt[E]=cK++
#define l7 ;au aN gi[B];
#define l8 a9[a++]=cp;
#define bt ,H l
#define et [F-1]
#define iM b1()<l)
#define eu C x=
#define gf (f0+Y
#define pk aU bH ct=i?c:E,N=i?E:c v ee[eo
#define pl nB A(a2(E,O)){H c=i3(E,O,g1)
#define nL aS(cp,iB+1],b)
#define pm aB(C j=K.bd;j>=0;j=di[j].aQ)
#define c4 bG){
#define fV .nO()
#define fW aC[O]
#define fX M+1)
#define hJ l-b1()
#define a0 )ew;
#define es ;++f)
#define fT a5[O]
#define pa ,ko&&ac>a6*1.15&&am<bW(0.995)&&
#define pb {dy[cB[dS]=P;q5[D++]=cB[dS;
#define jP q1,q0,pz
#define pc aR(G,N+1,D)A(G-i4<aC[bi]q
#define pd &&!aD;++D)aD=hT(F+1,M-1,D)
#define iI 1;b9=m
#define iJ (w iO&K
#define nI aA(O,bz[E])A(
#define l5 aR(M,K,j)
#define hK [p];aq
#define hL fz[f].
#define hM cJ[B].
#define jQ aI&&q2()
#define pe eh[dx[Z]ae;W aD=h;A(M>F+1)
#define pf (gs>0&&fK>0)?iR[aj(fK)]:dl
#define pg ;A(a>=M&&a<F)aD=hT(M,a,F)
#define hN ay[F]
#define hO (C E,C
#define hP px(aE,
#define hQ af.ex(
#define fU ;}aJ
#define l6 A(hT(t,s,
#define hI pv[G]
#define pZ ,X,aT,l))aM;A(dT){fC(X);
#define l4 iO P;P.ex(
namespace rR{using namespace std em S=iN iN em aO=unsigned iN iN em kd=uint32_t em kX=int32_t em ln=chrono::steady_clock em aH=bs<C>em cL=bs<H>em cW=bs<pair<C,C>>em ef=bs<pair<H,C>>em cw=bs<bs<C>>;kN C p=500,qo=8,lo=64 em gu=array<C,p+2>;template<class fD>dV C o(w fD&O){
T(C)O bB d8 ec(ef&O,C G,W K=h){C aQ=o(O);A(G<aQ)id(O fV,O fV+G,O.fu;A(K)eC(O fV,O fV+g(G,aQ));}ln::time_point o3;kN H dG=(H)TIME_LIMIT_SEC;dV H b1(){T chrono::duration<H>(ln::now()-o3).count()bR H ez(H D,H i){T g(D,b1()+i);}dH ql{aq kN size_t o6=1<<20;char N[o6];
size_t B=0,aQ=0;dV char hS(y B>=aQ){aQ=fread(N,1,o6,stdin);B=0 v aQ)T 0;}T N[B++]bR S ps(){char gd;bN(D&&D<=' ')gd;S O=0 nG O=O*10+(D-'0');gd;}T O bR kX ml(){char gd;bN(D&&D<=' ')gd;kX O=0,a4=0;C i=0 nG O=O*10+(D-'0');gd n D=='.'){gd nG A(i<3){a4=a4*10+(D-'0');
++i;}gd;}}bN(i<3){a4*=10;++i;}T O*1000+a4;}};dH dz{aO K[4];explicit dz(aO rP=0x9e3779b97f4a7c15ULL){r f9=[](aO&Z){aO bn=(Z+=0x9e3779b97f4a7c15ULL);bn=(bn^(bn>>30))*0xbf58476d1ce4e5b9ULL;bn=(bn^(bn>>27))*0x94d049bb133111ebULL;T bn^(bn>>31);};d(B,4)K[B]=f9(rP);
}aq dV aO oj(aO Z,C G){T(Z<<G)|(Z>>(64-G))bR aO he(){w aO e=oj(K[1]*5,7)*9,f=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=f;K[3]=oj(K[3],45);T e bR C nN(C aQ){T(C)(((kd)he()*(aO)aQ)>>32)bR C po(C t,C s){T t+nN(s-t+1)bR H jT(){
T(he()>>11)*(1.0/9007199254740992.0)bR H rK(){H E=jT();T log(E<1e-18?1e-18:E)bR C oQ(C dc){aO Z=he();kd e=(kd)(((Z>>32)*100)>>32);T(C)(((Z&0xFFFFFFFFULL)*(kd)g(e<25?3:(e<60?12:(e<85?30:dc)),dc))>>32);}};dH ar{aO c[qo];dV bL pt(){dg(c,0,gg(c))d8 dw(C B){c[B>>6]fv(B&63)d8 go(C B){
c[B>>6]&=~(1ULL<<(B&63))bR W du(C B)w{T(c[B>>6]>>(B&63))&1ULL d8 g0(w ar&bd,C dj){d(B,dj)c[B]|=bd.c[B]bR W f2(w ar&bd,C dj)w{d(B,dj)A(c[B]&bd.c aV ah eF}dV W pF(w ar&bd,C dj)w{aO F=0;d(B,dj)F|=c[B]&~bd.c[B];T F==0 bR C rz(C dj)w{C D=0;d(B,dj)D+=gO(c aV;T D;
}};C J,iz,hR;S i5,a7,lm,kb,iy,iv=0,eV=0,f0=0,lq=0;H a6=bE f7=0.0;dV H kO(){T(1.0+f7)*a6;}kX o5 ag,be ag ag;f4 bu ag ag;S ap ag,ay ag,i6 ag,lH[p];C m7[p],m8[p],aC[p],a5[p];cW m9;ar cE[p],cT[p];W ee[p][p],dK[p],jy a8;aH bz[p],c9[p],ed,iR;cW mz;C bg[p],hV[p],gt[p],g5[p],gi[p];
H jw[p];W cj=h;S ja ag,jb ag;float h3[p][p];aO km[p],n3[p];H eD=bE kl=bE hX=0.0;W d2=h,ma=h,aW=h,gE=h,kW=h,dd=h,an=h,i1=h;C eg=0,eY=0,gs=0;C c0[p],cu[p];C dx[p][lo],e4[p][lo];W aP=h;gu l9;S fZ=-1,lW=0,e1=numeric_limits<S>::k();bj cX=-1.0L;H ne eG;C kK=0,kJ=0,kI=0;
bT bj e6(gV y lq==0)T 100.0L pi)j);A gf<=0)T 0.0L;T 100.0L*((bj)gf)/(bj)lq)pi)j)bR H hm(gV){S oW=f0+Y;T(oW>0?log((H)oW):-30.0)-a6*D hF j;bh j5(S lJ,S nx,S eS,S gx,S nw,S ld){bj eZ=e6(lJ,nx,eS),fo=e6(gx,nw,ld);A(eZ>fo+1e-18L)ah A(eZ+1e-18L<fo q A(lJ!=gx)T lJ>gx;
A(eS!=ld)T eS<ld;T nx<nw;bh lY(gV){T dT&&(!aP||j5(aT,fZ,lW,e1))bR S bW(H a4){T(S)((bj)a7*(bj)a4)bR W q2(){T kl>1e-12||hX>1e-9 bR H dF(S Y){T 1.0/k(cH(H)gf))bR H aS hO O,H gP){T gP*be[er hF bu[er bR W o7(gV,S cC,S dh,S aY,W aI){
T aI?(D<aY):(dT&&(aY>a7||j5(aT,cC,dh,aY)))d8 cY(C*i,bS K){i[0]=i[J+1]=J;ht(i+1,K+1,fS*J)d8 py(eN,C&Z,C&a1,C&bn){Z=D>N?F:D;a1=D>N?N:F-1;bn=D>N?D:N bR C gj(C c,aO Q){T(c<<6)|kA(Q)d8 kS(bS X,ks){S Z=i5,D=0,jR;d7 ct=bi;D+=hN*Z+i6[F]*ap[F];Z+=ap[F];A(G<J){Y+=be[F][X[ds];
j+=bu[F][X[ds];}}cg=Y;jV=j;c8=D;bh df(bS X,ks,W&ig){at oE[p],cb[p],P=0;++P;ig=m;d7 ct=bi;A(F<0||F>=J||oE[F]==P){ig=h;eF}oE[F]=P;cb[F]=G;A(G<m7[F]||G>m8[F])ig=h;}aB(r[E,O]:m9)A(cb[E]>=cb[O])ig=h;kS(X,cg,jV,c8);T ig&&c8<=a7;al pI(bS X,gV y!lY(aT))T;S jP dB v df(X,jP,a2)||!lY(jP))T;
aP=m;cY(dE,X);fZ=q1;lW=q0;e1=pz;cX=e6(jP);ne=hm(jP)d8 kc(bS X,gV y D>a7)T v aP||cX<=0.0L||hm(aT)>=ne-1e-6)pI(X,aT);bh fC(bS X){S aT dB v df(X,hG q W ot=lY(aT);A(ot)pI(X,aT);T ot bR W iQ(cN){S x=ap[F]*ay[N],e=ap[N]*hN;A(x!=e)T x<e;T hN!=ay[N]?hN>ay[N]:F<N;
al lb(w cw&e0,W&a2){a2=m;aH mZ(J,0);bH iD++mZ[O];ed aU aH a;a.gZ;bH A(!mZ[E])a fQ d(aD,o(a))aN a[aD];ed fQ iD A(!--mZ[O])a.z(O)n o(ed)!=J){a2=h;T;}bH{cE[E]dn cT[E]dn}aA(E,ed)iD{cE[O]dq cE[O]l2}eX(B,J-1,0)aN ed[B];iD{cT[E].dw(O);cT[E].g0(cT[O]cO;}}al rG(){
bH{bz[E]aU c9[E]aU dK[E]=(aK==aF);}dg(jy,0,gg(W)hD;d2=h;gs=0;bH{A(dK[E]){++gs;A(aK>=1&&aK<=J)jy[aK]=m;}fs Q=cT[n9 v nH{bz[jL;c9[O]fQ d2=m;}}}kW=(gs>0);dd=(gs>=k(8,J/20));iR aU mz aU aB(C G=1;G<=J;y jy[G]){++G;ew;}C K=G;bN(G<=J&&!jy[G]){iR.z(G);++G;}mz.b3(K,G-1);
}bH gY ee[er=(E==O||l3||aK+1>fT||aF+1<fW||(cT[E].du(O)&&nH);dg(g5,0,fS*J);aA(E,ed)nI g5[O]<g5[E]+1)g5[O]=g5[E]+1;al lf(){eV=iv;bH{S lD=0;fs Q=cT[n9;A(hV[O]<ga)lD+=kx;}lH[E]=lD;eV+=lD;}al oS(W qW bt){cw e0(J);bH e0[E]=bz[E]bZ h1=0;h1<16&&(h1==0||iM;++h1){W a2=m;
lb(e0,a2)v a2)aM;W b9=h;aA(E,ed)iD A(fW<aK+1){fW=aK+iI;}eX(B,J-1,0)aN ed[B];iD A(aF>fT-1){aF=fT-iI;}}at pv a8;d(i,2)gY{eu J+1,e=0;w ar&K=i?cT[O]:cE[O];bS M=i?a5:aC;fs Q=K bQ;Q;Q&=Q-1){C G=M[gj(c,Q)];++hI;x=g(x,G);e=k(e,G)n e>=x y!i){C D=0;aR(G,x,e)A(hI){D=k(D,G-1)+hI;
hI=0 n fW<D+1){fW=D+iI;cr{C D=J+1;eX(G,e,x)A(hI){D=g(D,G+1)-hI;hI=0 n fT>D-1){fT=D-iI;}}}}at by a8 a8;dv(F,J+1)dg(by[F],0,fS hD;au++by[aC ae[a5 ae;eX(F,J,1)dv(N,J)by[eo+=by[F+1][N]+by[F][N-1]-by[F+1][N-1];dv(F,J)aR(N,F,J){
C D=by[eo cs==dP&&D<J&&(by[1][N]-by[1]et>D||by[F][J]-by[N+1][J]>D))d(V,J)A(aC[V]<F||a5[V]>N y aC[V]>=F&&aC[V]<=N){aC[V]=N+iI n a5[V]>=F&&a5[V]<=N){a5[V]=F-iI;}}}W da=h;bH gY A(E!=O&&aF<=fW&&!cE[O]fP){e0[jL;cE[O]dq cE[O]l2 da=m n!da){S ox=lm;
bH bq(O,E+1,J)ox+=cE[O]fP?ad*gb:(l3?fx*av:g(ad*gb,fx*av));S dk=a7-ox;A(dk>=0){bH bq(O,E+1,J)A(!cE[O]fP&&!l3){S i=kx;A(i>dk){e0[O]fQ da=m;bX-i>dk){e0[jL;da=m;aJ!da&&(qW||dk<=a7/200)&&dk<a7/5+1){aB(C E=0;E<J dC E){ar ch=cE[E];ch dq gY A(E!=O&&!cE[O]fP&&!l3){
ar ny=cT[O];ny.dw(O);S j=0;W bv=h;cn<hR&&!bv;++B)aB(aO Q=ch.c[B];Q&&!bv;Q&=Q-1)ct=gj(B,Q);d(V,hR)aB(aO Z=ny.c[V]&~cT[F].c[V]&~cE[F].c[V]fO{C N=gj(V,Z);S i=ap[F]*ay[N]-ap[N]*hN;A(i>0&&(j+=i)>dk){bv=m;bY aJ bv){e0[O]fQ da=m;}}}}aJ da){b9=m;lb(e0,a2)v a2)aM;
bH e0[E]aU bH fs Q=cT[n9 v nH e0[jL;aJ!b9)bY W a2=m;lb(e0,a2);rG();al qO(){at bd[p],e[p];au{bd[B]=aW?bg[B]:gi[B];e[bd ae=B;}ja[0]=jb[0]=0;au aN bd[B];ja[c2=ja[B]+ad;jb[c2=jb[B]+av;}r a4=c1 E,C G)->S{T av*ja[G]+ad*(iy-jb[G]);};aq S ax[p];bH ax[E]=a4(E,dI(e[E],aK-1,aF-1));
bH{h3[E][E]=0.0f;gY A(E!=O)ct=k(aK,fW-1)-1,N=g(aF,fT-1)-1;S bv;A(aW){S Z=ad+fx,a1=av+gb;eu 0,aD=J;bN(x<aD){C Q=(x+aD)>>1;A(Z*ay[bd[Q]]<=a1*ap[bd[Q]])aD=Q;bm x=Q+1;}bv=pW(O,x)-ax[O])cQ{C hf[5]={e[E],e[O],(e[E]+e[O])>>1,F,N};bv=1LL<<62;aA(x,hf){x=F<=N?dI(x,k(0,F),ba N)):dI(x,0,J);
bv=g(bv,pW(O,x)-ax[O]));}}h3[er=(float)((bv+k(0LL,kx)/2)*a6);}}}dH nz{dH dW{C fM,ip;S db;};bs<bs<dW>>Y;aH f5,h1,a;explicit nz(C aQ):Y(aQ),f5(aQ),h1(aQ){a.f1(aQ);}bL lt hO O,S D){Y[E].z({O,o(Y[O]),D});Y[O].z({E,o(Y[E])-1,0});bh qG(C K,C f){fi(cx(f5),-1);a aU f5[K]=0;
a.z(K);d(aD,o(a))aN a[aD];aB(r&j:Y[E])A(j.db>0&&f5[j.fM]<0){f5[j.fM]=f5[E]+1;a.z(j.fM);}}T f5[f]>=0;}bT S nr hO f,S a4 y E==f||!a4)T a4 bZ&B=h1[E];B<o(Y[E]);++B){r&j=Y[E][B];A(j.db>0&&f5[j.fM]==f5[E]+1)A(S M=nr(j.fM,f,g(a4,j.db))){j.db-=M;Y[j.fM][j.ip].db+=M;
T M;}}T 0;}bT S qe(C K,C f){S a4=0;bN(qG(K,f)){fi(cx(h1),0);bN(S M=nr(K,f,1LL<<60))a4+=M;}T a4;}};bT bL mU(w aH&b4,aH&gA,C&cK bt){C G=o(b4)v G)T;A(G==1||b1()>l){r f=b4;eC(f bC,pj;T;}S jo=0,oU=0;dr{gA[b4 ae=B;jo+=ap[b4 ae;oU+=ay[b4 ae;}aH g9,mK;{nz i(G+2);
C gN=G,fD=G+1;S bP=0;dr aN b4[B];S F=av*jo-ad*oU;A(F>0){i.lt(gN,B,F);bP+=F;bX F<0)i.lt(B,fD,-F);nI gA[O]>=0)i.lt(gA[O],B,10000000000000000LL);}S ic=i.qe(gN,fD);A(bP-ic>0)dr(i.f5[B]>=0?g9:mK).z(b4 aV;}aA(E,b4)gA[E]=-1;A(g9 cG||mK cG){r f=b4;eC(f bC,pj;T;}mU(g9,gA,cK,l);
mU(mK,gA,cK,l);al no(H l){C cK=0;aH gA(J,-1),fb(J);iota(cx(fb),0);mU(fb,gA,cK,l);bh qY(C rY,W cd,w ar&pJ,bS qT){at lj[p],fG[p];C gv=0;au A(!pJ.du(B)){lj[B]=qT[B]v lj aV fG[gv++]=B;}aB(C G=rY;cd?(G<=J):(G>=1);G+=cd?1:-1){C de=-1,ao=cd?(J+1):0;d(B,gv)aN fG[B];
A(cd?(aK<=G&&aF<ao):(aF>=G&&aK>ao)){ao=cd?aF:aK;de=B;aJ de<0||(cd?(ao<G):(ao>G))q C E=fG[de];fG[de]=fG[--gv];n7 A(!pJ.du(O)&&!--lj[O])fG[gv++]=O;}ah}using qh=H(*)(C,C,C,bL*);bT W j6(C*X,W cd,qh q6,bL*hg,C gC=48 bt=1e9){ar bA;bA dn at bJ[p];bH bJ[E]=(C)(cd?c9[E]bB:bz[E]bB);
X[0]=X[J+1]=J;ef bf;bf.gZ;W jZ=aW||gE;d(K,J){C G=cd?(K+1):(J-K),ci=-1,rJ=cd?X[cP:X[ds;bf aU bH A(!bA fP&&!bJ[E]&&(cd?aK<=G:aF>=G)){bf.b3(-q6(E,rJ,G,hg),E);A(ci<0||(cd?(aF<a5[ci]||(aF==a5[ci]&&iQ(E,ci))):(aK>aC[ci]||(aK==aC[ci]&&iQ(ci,E)))))ci=E n ci<0 q C b9=-1;
A(gC>0&&o(bf)>1 y jZ){b9=min_element(cx(bf))->dX;bA.dw(b9);pY]cQ{eC(cx(bf));C nn=0;aB(r[ix,E]:bf){(bL)ix;A(E==ci){b9=E;aM n(nn&3)==0 dm>l){gC=0;aM n nn++>=gC)aM;bA dq n7--bJ[O];A(qY(G+(cd?1:-1),cd,bA,bJ)){b9=E;bY n7++bJ[O];bA.go(E)fU b9<0||(b9==ci&&!jZ)){
b9=ci;bA.dw(b9);pY];}bi=b9;}ah bh jH(C cK,C ai,w cL&da,aH&jz bt=1e9,cL*c5 fR,cL*d1 fR y cK<=0||ai<cK q H f6=1e30,bO eG;aB(H Z:da)A(Z<1e16){f6=g(f6,Z);bO=k(bO,Z)n f6>bO q H b5=k(1e-12,bO-f6);kN S lp=10000000000LL,qi=100000000000000LL,o4=1LL<<60;
bs<S>F(cK*ai),E(cK+1,0),O(ai+1,0),c7(ai+1);d(B,o(da))F[B]=(da[B]>=1e16)?qi:(S)llround((da[B]-f6)/b5*lp);aH M(ai+1,0),pM(ai+1,0);bs<char>bA(ai+1);dv(B,cK){A((B&31)==0 dm>l q M[0]=B;C fk=0;fi(cx(c7),o4);fi(cx(bA),0);do{bA[fk]=1;C os=M[fk],hs=0;S jB=o4,qx=E[os];
w S*hZ=&F[(os-1)*ai];dv(V,ai)A(!bA[V]){S D=hZ[V-1]-qx-O[V]cs<c7[V]){c7[V]=D;pM[V]=fk n c7[V]<jB){jB=c7[V];hs=V;aJ!hs q aR(V,0,ai){A(bA[V]){E[M c3+=jB;O[V]-=jB cQ c7[V]-=jB;}fk=hs;}bN(M[fk]);do{C hs=pM[fk];M[fk]=M[hs];fk=hs;}bN(fk);}jz.assign(cK,-1);
dv(V,ai)A(M[V]>=1&&M[V]<=cK)jz[M[V]-1]=V-1;d(B,cK)A(jz[B]<0||da[B*ai+jz ae>=1e16 q A(c5){c5->gH(cK);d(B,cK)(*c5)[B]=f6+(H)E[c2/lp*b5 n d1){d1->gH(ai);d(V,ai)(*d1)[V]=(H)O[V+1]/lp*b5;}ah al i2(H b){H e5=k(eV,aP?e1:eV)*a6;
H eT=(e5>0.65)?g(3.5,0.85*sqrt(1.0+k(f7,e5>0.85?6.0 bI))):((e5>0.10)?0.35:0.02);C qF=g(J-1,40),ov=g(J-1,24);ef cB;cB.gZ;cL cI;cI.gZ;at dy[p],P=0;H a3=0;C gT=0;d(i,2)bH{++P;C D=0;cB aU cI aU gY ct=i?O:E,N=i?E:O;A(F==N||ee[eo a0 H c=aS(F,N,b)-eT*h3[eo;
cB.b3(-c,O)v i)cI.z(c)n!i&&!cI cG){C Q=o(cI)/2;id(fw,fw+Q,cI.fu;a3+=*max_element(fw+Q,cI.fu-cI[Q];++gT;}C*q5=i?e4[E]:dx[E];C h8=g(qF,o(cB));A(h8>0){ec(cB,h8,m);d(B,h8)pb aJ ov>0&&o(cB)>h8&&eT>0.01){aB(r&ow:cB){C O=ow.dX;ow.cZ=-aS(i?O:E,i?E:O,b);}C ia=g(o(cB),h8+ov);
ec(cB,ia,m);cn<ia&&D<lo;++B)A(dy[cB[dS]!=P)pb}}(i?cu[E]:c0[E])=D n gT>0)hX=a3/gT;}dH iO{C X a8,bM ag;S bl a8,cR a8,ii a8,ih a8,hx a8,hw a8;S ev=0,dW=0,dt=0;W k4=h;bT bL ex(bS F){cY(X,F);mI();al mI(){bl[0]=cR[0]=ii[0]=ih[0]=hx[0]=hx[1]=hw[0]=hw[1]=0;kS(X,ev,dW,dt);
oc(1);al oc(C t){aR(G,k(1,t),J)ct=bi;bM[F]=G;S m5=ap[F],jt=hN;ii[G]=ii[cP+m5*cR[cP;ih[G]=ih[cP+m5*jt;bl[G]=bl[cP+m5;cR[G]=cR[cP+jt;A(G>1){bc X[cP;hx[G]=hx[cP+be[F][M]-be[M][F];hw[G]=hw[cP+bu[F][M]-bu[M][F];}}k4=h d8 kR(y k4)oc(1);al rF(C t,C s){aB(C G=k(1,t),j=ba s);
G<=j;++G)ct=bi;bM[F]=G;bl[G]=bl[cP+ap[F];cR[G]=cR[cP+hN;}k4=m d8 k5(cN,S&bJ,S&cS,S&bK)w{A(!k4){bJ=hx[N]-hx[F];cS=hw[N]-hw[F];bK=2*(ii[N]-ii et)+(ih[N]-ih et)-(cR et+cR[N])*(bl[N]-bl et);T;}bJ=cS=0;S c8=0,ai=0,oi=0,oh=0;ej aN bi,O=X[F+N-G];c8+=oi*av;oi+=ad;
ai+=oh*gb;oh+=fx;A(G<N){C c=X[ds;bJ+=be[c][E]-be[E][c];cS+=bu[c][E]-bu[E][c];}}bK=ai-c8 bR W le(cN)w aN ab,O=b6;A(N<aK||N>aF||F<fW||F>fT q aA(c,bz[E])A(co<=N q aA(c,c9[O])A(co>=F q ah bh pw(eN)w{A(aW)ah C i4=dP,p1=D-N;ej A(G+p1>a5[bi]q pc A(i4<=p1){ej ku{
C im=co;A(im>N&&im<=D q cr{aR(G,N+1,D)aA(c,c9[X[G]]){C im=co;A(im>=F&&im<=N q}}ah bh kH(cN)w{A(aW)ah ej{C dL=F+N-G;A(dL<aC[bi]||dL>a5[bi]q}ej ku A(co<=N q ah bh qN(eN)w{C i4=dP,pA=D>N?D-i4+1:D;d(f,i4)aN X[N-f];A(pA+f<aK||pA+f>aF q}A(D>N){pc ej ku A(co<=D q}
bm{bq(G,D,F)A(G+i4>a5[bi]q ej{ku A(co<=N q aA(c,c9[X[G]])A(co>=D&&co<F q}}T m d8 g3(hC,C t,C s){ev+=bJ;dW+=cS;dt+=bK;rF(t,s);al lQ(cN,hC){bV(ab,b6);g3(ak,dD;al lB(eN,hC){rotate(jN,X+D+1);g3(ak,F,D);al oC(cN,hC){gI(jN);g3(ak,dD;al qr(eN,hC){gI(jN)cs>N)rotate(jN,X+D+1);
bm rotate(X+D,jN);g3(ak,g(F,D),k(N,D));}};dV bL ey(eN,C i,S&Y,S&j){Y+=be[eo-be[D][i];j+=bu[eo-bu[D][i]d8 lC iJ,cN,S&Y,S&j,S&D){bS X=K.X;C E=ab,O=b6;D=(fx-ad)*(eM[N-1]-eM[F])+(av-gb)*(cq[N-1]-cq[F])+fx*av-ad*gb;Y=j=0;ey(d9,O,d9,E gX(E,dN,O,dN,Y,j);A(F+1==N)ey(O,E,E,O,Y,j);
bm{ey(O,X[F+1],E,X[F+1]gX(X[N-1],E,X[N-1],O,Y,j);}}dV bL jU iJ,eN,nD;Y=j=0;G=(cq[D]-cq[N])*(eM[N]-eM et)-(cq[N]-cq et)*pU(X[D],ab,b6,dN gX(b6,n5,Y,j)d8 nS iJ,cN,nD;K.k5(F,N,Y,j,G);ey(d9,b6,d9,ab gX(ab,dN,b6,dN,Y,j)d8 qd iJ,eN,nD;K.k5(F,N,Y,j,G);
S Z=cq[N]-cq et,a1=eM[N]-eM et cs>N){G+=(cq[D]-cq[N])*a1-Z*pU(X[D],b6,b6,dN gX(ab,n5,Y,j)cQ{G+=Z*(eM et-eM[D-1])-(cq et-cq[D-1])*a1;ey(X[D-1],b6,X[D-1],X[D]gX(ab,X[D],d9,ab gX(d9,dN,b6,dN,Y,j);}}dV bL pu iJ y K.dt<=a7)kc(K.X,K.ev,K.dW,K.dt)bR W nP iJ,gV,H gP){
T K.dt+dT&&(f0+K.ev<=0||gP*Y hF j-a6*D>1e-13)&&j5(K.ev+Y,K.dW+j,K.dt+D,K.ev,K.dW,K.dt);}aq H mO ag ag,lO ag,lN ag;aq float nt ag ag;aq W lM=h,oB=h;bT bL qI(dQ fc,H g1=bE C j2=0 bt=1e9,W fe=h){aq H h7 ag,eS ag,gG ag,e3 ag,k6 ag,kP ag;jO h7[B]=eS[B]=gG[B]=e3[B]=-1e18;
r i3=c1 E,C O,H Q){T(E==J||O==J)?0.0:(b*be[er-fc*bu[er-Q*h3[er);};r a2=c1 E,C O){T E==J?(O<J&&fW<=1):(O==J?(E<J&&aF>=J):!ee[er);};pl;h7[E]=k(h7[E],c);e3[O]=k(e3[O],c);}jO{A(h7[B]<-1e17)h7[B]=0.0;A(e3[B]<-1e17)e3[B]=0.0;}pl;eS[O]=k(eS[O],c-h7[E]);gG[E]=k(gG[E],c-e3[O]);
}jO{k6[iE h7[B]+(gG[B]<-1e17?0.0:gG aV);kP[iE(eS[B]<-1e17?0.0:eS aV+e3 aV n j2==1&&J>=6 c4 lM=h;C K=J+1;cL e7(K*K,1e18),p2(K*K,1e18),hi,hj,lg,lh;aH e;nB A(a2(E,O))e7[E*K+O]=p2[O*K+E]=-i3(E,O,g1);A(jH(K,K,e7,e,l,&hi,&hj)&&jH(K,K,p2,e,l,&lg,&lh)){W eB=m;d(B,K)A(k({
eP(hi aV,eP(hj aV,eP(lg aV,eP(lh aV})>1e6){eB=h;aM n eB){lM=m;oB=fe;jO{lO[B]=-0.5*(hi[B]+lh aV;lN[B]=-0.5*(hj[B]+lg aV;}}aJ j2>0&&lM){W f=(fe!=oB);jO{k6[iE k6[B]+(f?lN[B]:lO aV);kP[iE kP[B]+(f?lO[B]:lN aV);}}nB{H c=i3(E,O,0.0)-k6[E]-kP[O];mO[er=c;nt[O][E]=(float)c;
}}aq aH ha[p],it hK ar fp[p],gJ hK float hc[p],iw[p];S mT=0;bT W qJ(dQ fc){C bf=0;cL cI;aH aa;cI.gZ;aa.gZ;d(c,J){fp[c]dn gJ[c]dn ha[c]aU it[c]aU hc[c]=iw[c]=0.0f;}d(c,J){W b5=h;d(i,2){cI pk)cI.z(b*be[eo-fc*bu[eo);}C aQ=o(cI);A(aQ<12 a0 bc aQ/2,a=(4*aQ)/5;
id(fw,fw+a,cI.fu;H mF=cI[a],bO=*max_element(fw+a,cI.fu;id(fw,fw+M,fw+a);H oV=cI[M],fB=bO-mF;A(fB<=1e-6||fB<=2.1*k(1e-9,mF-oV)a0 H qs=mF+0.15*fB;aa pk&&b*be[eo-fc*bu[eo>=qs)aa.z(E)n!aa cG&&o(aa)<=g(16,aQ/5)){ar&Q=i?gJ[c]:fp[c];aA(E,aa){Q dq(i?it[E]:ha[E]).z(c);
}(i?iw[c]:hc[c])=(float)(0.95*(bO-oV));b5=m;}}bf+=b5;}T bf>=k(8,J/4);al ng(){S in=0,bf=lm l7 bf+=av*in;in+=ad;}mT=bf;at aZ[p],e2 hK H cD[p],bo[p];C cM=0 l7 aZ[cM]=e2[cM]=B;cD[cM]=ad;bo[cM]=av;++cM;bN(cM>=2&&cD[cM-2]*bo[cM-1]>cD[cM-1]*bo[cM-2]){e2[cM-2]=e2[cM-1];
cD[cM-2]+=cD[cM-1];bo[cM-2]+=bo[cM-1];--cM;}}W ns=h;d(f,cM){H rD=bo[f]>0.0?cD[f]/bo[f]bI;aR(B,aZ[f],e2[f])aN gi[B];jw[E]=bo[f]>0.0?rD*av:(H)ad;A(eP(jw[E]-ad)>1e-6*k(cH(H)ad))ns=m;}}cj=ns&&(bf>eV+k(1LL,a7/30));al lF(){au{C rp=J+1-a5[B],cK=J+1-aC[B];aC[B]=rp;
a5[B]=cK;bV(cE[B],cT aV;bV(c9[B],bz aV;bV(ap[B],ay aV;}au bq(V,B+1,J){bV(be[el,be[V]aV;bV(bu[el,bu[V]aV;bV(ee[el,ee[V]aV;bV(h3[el,h3[V]aV;}gI(bg,bg+J);au hV[bg ae=B;lf();gI(gi,gi+J)v aW&&an)ng();}dH qn{C fA=0,P=0,dc=0;bs<aO>jG;aH jI,hp;dV C oq(aO G)w{
T(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(fA-1));}bL oA(C K){fA=K;jG.assign(fA,0);jI.assign(fA,0);hp.assign(fA,0);P=1;}bL ex(C db){C K=1;bN(K<db)K<<=1;oA(K);dc=0;}bL nM(){++P;dc=0;}bL q9(){r a2=cm(jG);r h5=cm(jI),jo=cm(hp);C rt=fA,rs=P;oA(fA<<1);d(B,rt)A(jo[B]==rs){
bc oq(a2 aV;bN(hp[M]==1)M=(fX&(fA-1);hp[M]=1;jG[M]=a2[B];jI[M]=h5[B];}}C q8(aO mc,C rq y dc*2+4>=fA)q9();bc oq(mc);bN(hp[M]==P y jG[M]==mc)T jI[M];M=(fX&(fA-1);}hp[M]=P;jG[M]=mc;jI[M]=rq;++dc;T-1;}};
bT W lI(dQ fc,H ac,C gM,W gz,C*m6,ks bt,W*ki fR,H g1=bE C j2=0,W fe=h,H*nb fR,bS kV fR,H r0=0.0 y ki)*ki=h;dH qj{W N;~qj(y N)lF();}}nW{fe};A(fe)lF();cw iP(J+2),lT,gR;C mi=0;d7{au aN bg[B];A(aK<=G&&aF>=G)eJ fQ}mi=k(mi,o(eJ));}W bF=(mi>64),bA=gz&&qJ(b,fc);W gK=j2<0,hA=an&&!gK;
C cZ=-1;A(gK y!bA||!bF q bH A(!hc[E]y cZ>=0||aK>1 q cZ=E;}}qI(b,fc,g1,bA?0:j2,l,fe);H fB=b1();W d6=gz&&hA&&cj,fK=bF||bA||d6;W kg=gz&&hA&&a7>=eV&&(!d6||eV>=bW(0.90));S ri=(a7-eV)+(d6?a7/30:0);aq ar gC a8,ls a8,m4[p],lV a8,lU a8;aq W mk a8;at b5[p],dy[p],hu=0;
aq S lx[p],ly[p],oJ[p],mQ[p],k7 hK H mR hK aH fM ag;ar j3{},oX{};A(fK){dg(gC l0;dg(ls l0;dg(mk,0,gg(W)hD;dg(lV l0;bH{j3 dq mk[aF]=m;C e=ga;lx[e]=ad;ly[e]=av;oJ[e]=lH[E];aR(G,a5[E],J)gC[G]dq aR(G,aC[E],a5[E]){ls[G]dq lV[G].dw(e)fU bF){gR.gH(J+2);bH{m4[E]dn aA(c,c9[E])m4[E].dw(c);
A(c9[E]cG)oX dq}d7{gR[G]=eJ;eC(gR[G]fV,gR[G].end(),[](cN){T a5[F]<a5[N];});}ef cB;cB.gZ;aR(E,0,J){cB aU fM[E]aU gY A(E==J?fW<=1:(E!=O&&!ee[er))cB.b3(-mO[er,O);C f=g(32,o(cB));ec(cB,f,m);d(B,f)fM[E].z(cB[dS);aJ d6){dg(lU l0;A(bF)lT.gH(J+2)l7 b5[E]=B;mQ[B]=ad;
k7[B]=av;mR[B]=jw[E];aR(G,aC[E],a5[E]){lU[G].dw(B);A(bF)lT[G]fQ}}}dH qk{aO Q,aD;H ax;C bd,D,M;f4 F;};dH o2{H K;S O;f4 x;C aQ,M;};ar pS{};bs<qk>g2={{0ULL,0ULL,bE 0,1,-1,(f4)-1}},cJ;bs<ar>hh,mt,fI,mr,aa,ms,kM,mq,hf,mo;W kj=bF&&hA&&(!d6||kg);A(fK)hh.z(pS);A(bF)fI.z(oX);
A(bA)aa.z(pS);A(kj)kM.z(j3);A(d6)hf.z(j3);bs<o2>bw={{bE 0,(f4)J,-1,-1}},di;bs<bs<f4>>mA(J+2);cw mC(J+2);qn e7;e7 .ex(k(512,gM*8));at mE[p],nk[p],o9 hK S ij ag,ik ag,cD[p],bo[p],li[p],nj[p],jr ag,il ag;aq H js ag,nq[p],nl[p],gw[64];C rX=bF?4:(gM>=2500?6:8),p4=bF?12:64;
W db=bF;ef gS,fn,bp;gS.gZ;H p3=fB;d7{A((G&7)==0){H f=b1();A(f>l q A((gz||kV)&&!(G&31)){H a4=28*(l-f)/((f-p3+1e-7)*(J-G+1));A(a4<0.96)gM=g(gM,k(16,C(gM*a4)));p3=f;}}C gk=o(eJ),gQ=(C)iP[ds bB v gk q aO qf=(!bF&&gk==64)?~0ULL:(!bF?((1ULL<<gk)-1ULL):0ULL);
aO jD=0,nU=0,nV=0,o8=0,lv[64];C bx[64]v bF y kV)d(V,gQ)A(kV[iP[ds c3>G)o8 fv V;aA(E,iP[G])mE[E]=-1;d(V,gQ)mE[iP[ds c3=V;d(B,gk)aN eJ[B];bx[B]=mE[E];A(aF==G)jD fv B;A(aF==G+1)nU fv B;A(aF<=G+2)nV fv B;aO F=0;d(V,gk)A(cE[E].du(eJ[V]))F fv V;lv[B]=F;cr d(B,gk)o9[eJ ae=B;
A(hA){ij[0]=ik[0]=0;au aN bg[B];W Y=aK>G;ij[c2=ij[B]+(Y?ad:0);ik[c2=ik[B]+(Y?av:0)n!bF)d(B,gk){C e=hV[eJ ae;cD[B]=ij[e];bo[B]=ik[e]n d6){jr[0]=il[0]=0;js[0]=0.0 l7 W Y=aK>G;jr[c2=jr[B]+(Y?ad:0);il[c2=il[B]+(Y?av:0);js[c2=js[B]+(Y?jw[E]bI);}}}mA[cP.gH(bw bB);
mC[cP.gH(bw bB);d(B,o(bw)){mA[cP[B]=bw[B].x;mC[cP[B]=bw[B].M;}cJ aU di aU e7 aU C qU=g(bF?12:3,J-G);d(fj,o(g2)){w r&b2=g2[fj];C fg=b2 .D v fg a0 ar dM,e5;A(fK)iK dM bQ=j3 bQ&~hh[fj]bQ;aO Q=b2 .Q,d5=0,j8=0,nf=0;W j9=h;C mW=0 v bF){d5=qf^Q;aO iA=jD&d5;
A(iA&(iA-1)a0 j8=iA?iA:d5 v iA&&G<J){aO pO=nU&d5;C e3=gO(pO);A(e3>2 a0 A(e3==2)j8&=pO n!iA&&G+1<J){aO pP=nV&d5;C j7=gO(pP);A(j7>3 a0 A(j7==3)j8&=pP n!j8 a0 aB(aO Z=Q fO{C B=kA(Z);A(bx[B]>=0)nf fv bx[B];cr{iK e5 bQ=ls[G]bQ&dM bQ;aR(i,0,qU)A(i==0||((i<=3||!(i&1))&&mk[G+i])){
C D=0;iK D+=gO(gC[G+i]bQ&dM bQ)cs>i+1){j9=m;aM n D==i+1){iK e5 bQ&=gC[G+i]bQ;mW=i+1;aM;aJ j9 a0 C io=0;iK{e5 bQ&=fI[fj]bQ;io+=gO(e5 bQ)n!io)ew n hA y!d6||kg){S kF=0,kG=0 v bF){aB(aO Z=d5 fO{C B=kA(Z),E=eJ[B];li[B]=ad*(bo[B]+kG)-av*(cD[B]+kF)-lH[E];kF+=ad;
kG+=av;cr{fs Z=kM[fj]bQ&lV[G]bQ fO{C e=gj(c,Z);li[e]=lx[e]*(ik[e]+kG)-ly[e]*(ij[e]+kF)-oJ[e];kF+=lx[e];kG+=ly[e]fU d6){S in=0,mG=0;H oY=0.0;fs Z=hf[fj]bQ&lU[G]bQ fO{C e=gj(c,Z);nq[e]=0.55*(mQ[e]*(il[e]+mG)-k7[e]*(jr[e]+in))+0.45*(mR[e]*(il[e]+mG)-k7[e]*(js[e]+oY));
in+=mQ[e];mG+=k7[e];oY+=mR[e];}}}w o2*fz=&bw[b2 .bd];C lG[64];d(f,fg){H K=hL K;C a4=G==1?cZ:-1;A(bA&&hL x<J)aA(c,ha[fz[f].x])A(aa[fj]iF!fp[c jK y!gK)K-=hc[c];bm{A(a4>=0)K eG;a4=c;}}lG[f]=a4;gw[f]=K;}r q4=c1 M,H&ao,S&de,C&cA)->W aN eJ[M];S c5=(hA&&(!d6||kg))?li[bF?ga:M]:0;
H eT=hA?ac*(d6?nq[b5[E]]:(H)c5)bI,jA=0.0;A(gK){aA(c,it[E])A(dM.du(c)){H mg=0.30 v fp[c].pF(dM cO)mg+=0.15;A(fp[c].f2(fp[E]cO||gJ[c].f2(gJ[E]cO)mg+=0.25;jA-=mg*hX;A(a5[c]<J){dM.go(E);W qS=!gJ[c jK;dM dq A(qS q}}bX bA y aa[fj]fP y hc[E]>0.0f&&!fp[E jK)jA+=hc[E];
A(iw[E]>0.0f&&!gJ[E jK)jA+=iw[E];}dM.go(E);aA(c,it[E])A(dM iF!gJ[c jK)jA-=iw[c];dM dq}H eW=(G==J?mO[E][J]bI)-eT+jA;w float*gq=nt[E];ao eG;de=0;cA=-1;d(f,fg){A(gK&&((lG[f]>=0&&lG[f]!=E)||(G>1&&!fp[E].du(hL x)))a0 A(kg&&hL O+c5>ri a0 H O=gw[f]+gq[hL x]+eW nK de=hL O+c5;
cA=b2 .bd+f;}}T cA>=0;};r oT=c1 M,H ao,S de,C cA)aN eJ[M];aO p9=!bF?(nf|(bx[M]>=0?(1ULL<<bx[M]):0ULL)):0ULL,p8=b2 .aD^km[E];C B=e7 .q8(!bF?p9:p8,o(cJ));A(B<0){B=o(cJ);cJ.z({p9,p8,ao,-1,0,fj,(f4)E});}C j=o(di);di.z({ao,de,(f4)E,hM bd,cA});hM bd=j;++hM D;A(ao>hM ax)hM ax=ao;
}v bF){aB(aO Z=j8 fO{bc kA(Z);A((Q&lv[M])!=lv[M])ew pV)oT(M,ao,de,cA);cr{gS aU++hu;r jS=c1 E)->W{A(!e5 fP||dy[E]==hu q dy[E]=hu;bc o9[E]pV){nl[M]=ao;nj[M]=de;nk[M]=cA;gS.b3(-ao,M);ah}eF};A(gK&&G>1){d(f,fg)aA(E,ha[fz[f].x])jS(E);bX gK||(mW>0&&mW<=14)){fs Z=e5 nJ cQ{
C rw=bA?3:(fg<=2?14:9);r lu=bD w aH&O,C x){C Y=0;aA(E,O)A(jS(E)&&++Y>=x)bY;d(f,fg){eu hL x;A(bA&&x<J)aA(E,ha[x])jS(E);lu(fM[x],rw)n bA)fs Z=e5 bQ&aa[fj]nJ;lu(gR[G],6);A(an)lu(d6?lT[G]:eJ,8);A(o(gS)<(bA?3:p4))fs Z=e5 nJ;}C fq=gK&&G==1?o(gS):g(p4,o(gS));ec(gS,fq);
d(B,fq){bc gS[dS;oT(M,nl[M],nj[M],nk[M])fU cJ cG q W h5=(o(cJ)>gM);A(h5)db=m;C md=h5?gM:o(cJ);fn aU A(h5){d(B,o(cJ))fn.b3(-hM ax+(kV?r0*gO(hM Q&o8)bI),B);ec(fn,gM);}g2 aU bw aU g2 .f1(md);r ir=bD W a4,bs<ar>&O y a4){O aU O.f1(md);}};ir(fK,mt);ir(bF,mr);ir(bA,ms);
ir(kj,mq);ir(d6,mo);d(f,md){w r&K=cJ[h5?fn[f].dX:f];C ie=o(bw)v h5&&!bF){pm bw.z(di[j])cQ{bp aU pm bp.b3(-di[j].K,j);C fq=g(o(bp),rX);ec(bp,fq);d(V,fq)bw.z(di[bp[V].dX]);}g2 .z({K.Q,K.aD,K.ax,ie,o(bw)-ie,-1,(f4)-1});A(fK){ar F=hh[K.M];F.dw(K.F);mt.z(F);A(bF){
ar e=fI[K.M];e.go(K.F);aA(O,bz[K.F])A(m4[O].pF(F cO)e.dw(O);mr.z(e)n bA){ar N=aa[K.M],e;N.go(K.F);iK e bQ=j3 bQ&~F bQ;aA(c,ha[K.F])A(e iF!N iF!fp[c].f2(e cO)N.dw(c);aA(c,it[K.F])A(e iF!N iF!gJ[c].f2(e cO)N.dw(c);ms.z(N)n kj){ar e=kM[K.M];e.go(hV[K.F]);mq.z(e)n d6){
ar e=hf[K.M];e.go(b5[K.F]);mo.z(e)fU fK)hh.bV(mt);A(bF)fI.bV(mr);A(bA)aa.bV(ms);A(kj)kM.bV(mq);A(d6)hf.bV(mo)n nb)*nb=b1()-fB;A(bw cG q A(ki)*ki=!db;fn aU d(B,o(bw))fn.b3(-bw[B].K,B);eC(cx(fn));A(nW.N){lF();nW.N=h;}W eW=!gz&&!db,kU=h;C ai=g(o(fn),eW?8:24);
bj cA=-1.0L;S aY=1LL<<62;at cb a8;d(f,ai){C B=fn[f].dX,M=bw[B].M;cb[0]=cb[J+1]=J;cb[J]=bw[B].x;eX(G,J-1,1){cb[G]=mA[G][M];M=mC[G][M]n fe)gI(cb+1,cb+J+1);S aT dB;df(cb,hG v a2 a0 A(dT)kc(cb,aT);A((eW&&!f)||(!eW&&(dT?(!kU||cA<0||e6(aT)>cA):(!kU&&D<aY)))y dT)cA=e6(aT);
bm aY=D;kU=m;cY(m6,cb);cg=Y;jV=j;c8=D;}}T kU;bh q7(dQ fc,H ac,C*m6,ks bt){W eW=h;T lI(b,fc,ac,J<=18?30000:4096,h,m6,cg,jV,c8,l,&eW,bE 0,h)&&eW;}using qg=W(*)(H,H,H,C*,S&,S&,S&,H);bT W rS(qg kQ bt){C X a8;S jR,D=0;W fY=h;A(kQ(bE bE a6,X,aT,l)){fC(X);bk;}
H b=dF(aP?fZ:50000LL*(J-1)),t=bE s=1e9;cn<9 dC B y!kQ(b,2.0e-6,a6,X,aT,l))aM;bk;A(dT){fC(X);A gf>0){H cU=dF(Y);A(eP(cU-b)<=b*1e-9){i1=m;bY(b*gf)<1.0?t:s)=b;b=pT?iC:cU);A(t>0.0&&s<=t*(1.0+1e-6))aM;ew;cr{H mh=a6,e7=a6*2.0 dB=h bZ K=0;K<28 dC K y!kQ(b,2.0e-6,e7 pZ a2=m;
bY mh=e7;e7*=2.5 n a2)aB(C K=0;K<12 dC K){H Q=0.5*(mh+e7)v kQ(b,2.0e-6,Q pZ e7=Q cQ mh=Q;}}H cU=dF(aP?fZ:Y);A(eP(cU-b)<=b*1e-5)aM;b=pT?iC:cU);iL la(w aH&b4,dQ fm,aH&d4 bt,C ci=-1,C n0=-1,cL*c5 fR,cL*d1 fR){C G=o(b4)v G){d4 aU T m n G==1){d4=b4;ah}C K=G+1;
H g1=1e-6;cL Q(K*K,0.0);A(ci>=0&&ci<J)dr{H c=aS(ci,b4[B],b);Q[G*K+B]nF n n0>=0&&n0<J)dr{H c=aS(b4[B],n0,b);Q[B*K+G]nF;}dr aN b4[B];d(V,G)A(B!=V&&!ee[E][b4 c3){H c=aS(E,b4[V],b)-fm*h3[E][b4 c3;Q[B*K+V]nF;}}H hn=g1*40.0;dr{Q[B*K+B]=1e18;d(V,G)A(B!=V&&ee[b4 ae[b4 c3)Q[B*K+V]=hn;
}Q[G*K+G]=1e18;aH aw v jH(K,K,Q,aw,l,c5,d1)q aH b2(K,-1);cw dJ;d(B,K)A(b2[B]<0){aH D bZ Z=B;b2[Z]<0;Z=aw[Z]){b2[Z]=1;D.z(Z);}dJ.z(cm(D));}aB(C F=o(dJ);F>1 bG;--F){bc-1,a=-1,Z=-1,a1=-1;H ao=1e30;d(B,o(dJ))A(!dJ[B]cG&&(M<0||dJ[B]bB<dJ[M]bB))M=B;w r&aa=dJ[M];
C ib=o(aa);d(bd,o(dJ))A(bd!=M&&!dJ[bd]cG){w r&gp=dJ[bd];C t=o(gp);d(B,ib)aN aa[B],d5=aa[(B+1)%ib];H hh=Q[E*K+d5];d(V,t){C O=gp[V],pK=gp[(V+1)%t];H i=Q[E*K+pK]+Q[O*K+d5]-hh-Q[O*K+pK];A(i<ao){ao=i;a=bd;Z=B;a1=V;}}aJ a<0)aM;w r&gp=dJ[a];C t=o(gp);aH gD;gD.f1(t+ib);
aR(f,0,a1)gD.z(gp[f]);dv(f,ib)gD.z(aa[(Z+f)%ib]);bq(f,a1+1,t)gD.z(gp[f]);dJ[a]=cm(gD);dJ[M]aU}d4 aU d4 .f1(G);d(i,2)fy D:dJ)A(!D cG){bc-1;d(B,o(D))A(D[B]==G)M=B;A((M>=0)!=(i==0)a0 bq(f,(M>=0?1:0),o(D)){C O=D[((M>=0?M:0)+f)%D bB];A(O<G)d4 .z(b4[O]);}}T o(d4)==G;
al lX(C*X y!aW||J<=2)T;S aT;kS(X,aT);C e2=0;W kE=(dT);bj ax=kE?e6(aT):-1.0L;S aY=D;bq(e,1,J){C a4=X[e],K=X[e+1],x=X[e==1?J:e-1];Y+=be[x][a4]-be[a4][K];j+=bu[x][a4]-bu[a4][K];D+=(kb-ap[a4])*ay[a4]-ap[a4]*(iy-ay[a4]);A(dT){bj M=e6(aT)v kE||M>ax){kE=m;ax=M;e2=e;
aY=D;}bX!kE&&D<aY){aY=D;e2=e;aJ e2>0)rotate(X+1,X+1+e2,X+J+1);}W mX(b7,w cW&rx,dQ ac hH ry bt);bT bL k1(C*X){l4 X);eE||am>bW(1.035))T;H dO ei 35&&am>a7 es{ph=0,aY=0;H e2 eG;dv(F,J)aN P.ab,t=aK,s=aF;aA(c,c9[E])t=k(t,P.co+1);aA(c,bz[E])s=g(s,P.co-1);aR(D,t,s)A(D!=F){
hE F,D,ek);S Y,j,G;jU(P,ek,Y,j,G);A(G>=0 a0 H e=(b*Y hF j-a6*G)/(-G*a6);A(e>e2&&iH){e2=e;hW=Z;jX=a1;jY=bn;cC=Y;dh=j;aY=G fU hW<0)aM;P.lB(hW,jX,jY,cC,dh,aY);dO}eE){cY(X,P.X);dp}bh je(b7,w cW&a3,dQ ac hH l,W&bU,W&b2){bU=b2=h;C aL=o(a3);
A(aL<2||aL>13||ft q C F=a3 .front().cZ,N=a3 .back().dX,kY=P.d9,k0=P.dN;W qE=(dP==aL);C d3[13],jC[13],eW[13],dk[13],ce[13];S eb[13],ck[13];aq ar eB[13],hb[13];aO gQ[13]={},nu[13]={};iG{C Z=a3[B].cZ,a1=a3[dS;d3[B]=a1-Z+1;jC[B]=bb Z];eW[B]=bb a1];eb[B]=P.bl[a1]-P.bl[Z-1];
ck[B]=P.cR[a1]-P.cR[Z-1];eu F,e=N-d3[B]+1;eB[B]dn hb[B]dn d(f,d3[B])aN bb Z+f];x=k(x,aK-f);e=g(e,aF-f);eB[B]dq hb[B]l2}dk[B]=x;ce[B]=e;}iG d(V,B)A(eB[V].f2(hb[B]cO){gQ[B]fv V;nu[V]fv B n qE)iG{dk[B]=k(dk[B],F+gO(gQ aV);ce[B]=g(ce[B],N-gO(nu aV);A(dk[B]>ce[B]q}
at aX a8,eR a8;S cC=dU,dh=P.dW,aY=am;W f3=h;r cc=bD bS a){W f9=m;d(f,aL)A(a[f]!=f){f9=h;aM n f9){b2=m;T;}cY(aX,P.X);bc F;d(f,aL)aR(G,a3[a[f]].cZ,a3[a[f]].dX)aX[M++]=cp;n4)T cs>a7)bU=m;A(o7(aT,cC,dh,aY,aI)){cC=Y;dh=j;aY=D;f3=m;cY(eR,aX);}};r lL=c1 B,C V)->H{
T aI?0.0:aS(B==aL?kY:eW[B],V==aL+1?k0:jC[V],b);};{H i3[14][14],pL[14],fN[14];iG{pL[B]=lL(aL,B);fN[B]=lL(B,aL+1);d(V,aL)i3[el=B==V?-1e18:lL(B,V);}C gN=1<<aL;w H eQ eG;aq H as[(1<<13)*13];aq iV br[(1<<13)*13];at jk[1<<13];aq S jl[1<<13];fi(as,as+gN*aL,eQ);jk[0]=0;
jl[0]=0;bq(Q,1,gN){eu Q&-Q,B=k9(x);jk[Q]=jk[Q^x]+d3[B];jl[Q]=jl[Q^x]+eb[B];}iG A(!gQ[B]&&F>=dk[B]&&F<=ce aV as[(1<<B)*aL+B]=pL[B];bq(Q,1,gN-1){bc F+jk[Q],dM=(gN-1)^Q;W j9=h bZ Z=dM fO A(M>ce[k9(Z)]){j9=m;aM n j9 a0 w H*hZ=&as[Q*aL];C gv[14],D=0 bZ Z=Q fO{
eu k9(Z);A(hZ[x]>gc)gv[D++]=x n!D a0 S rl=jl[Q]bZ Z=dM fO aN k9(Z);A(M<dk[E]||M>ce[E]||(Q&(C)gQ[E])!=(C)gQ[E]a0 H eT=-ac*rl*ck[E],ao=eQ;C aZ=-1;d(f,D){eu gv[f];H O=hZ[x]+i3[x][E]nK aZ=x;aJ aZ>=0){C B=(Q|(1<<E))*aL+E;A(ao+eT>as aV{as[B]=ao+eT;br[B]=(iV)aZ;
}}}}C a4=gN-1,x=-1;H ao=eQ;iG A(as[a4*aL+B]>gc&&as[a4*aL+B]+fN[B]>ao){ao=as[a4*aL+B]+fN[B];x=B n x<0 q C a[14]bZ f=aL-1,D=a4;f>=0;--f){a[f]=x;bc br[D*aL+x];D^=1<<x;x=M;}cc(a)n!f3 q ht(P.X+F,eR+F,fS*(dP));P.g3(cC-dU,dh-P.dW,aY-am,dD;dp ah bh rV(b7,w cW&a3,H b hH l){
W bU=h,b2=h;A(aI)T je(P,a3,bE a6,m,l,bU,b2);H ac=am>=bW(0.96)?kO():a6;A(je(P,a3,b,ac,h,l pa je(P,a3,b,k(a6,ac*0.35),h,l,ko||!bU q aB(H Q:{2.5,8.0,25.0,90.0}y ft)aM;A(je(P,a3,b,ac*Q,h,l,ko||!bU)bY eF}bT cW oL(cN,aH b0){eC(cx(b0));b0 .erase(unique(cx(b0)),b0 .fu;
cW mS;C D=F;aA(Z,b0)A(Z>=D&&Z<N){mS.b3(D,Z);D=Z+1;}mS.b3(D,N);T mS;}bT cW m0(w b7,cN,C aL,H b,W aI,dz&aG,C mm){C g8=dP;aL=g(aL,g8);ef ff;ff.f1(g8-1);bq(G,F,N)aN cp,O=iB+1];H K=aI?0.0:(aS(E,O,b));A(mm!=0&&ad*gb>fx*av)K-=(kx)*a6*20.0;A(mm==2)K+=nE 0.6);ff.b3(K,G);
}aH b0;A(mm==3&&o(ff)>aL-1){C mB=g(o(ff),3*(aL-1));ec(ff,mB);d(B,mB)bV(ff[B],ff[b8 B,mB-1)])cQ ec(ff,aL-1);d(B,aL-1)b0 .z(ff[dS);T oL(F,N,cm(b0));}bT C rQ(w b7,w cW&rE,cW&d4,W*ca){dg(ca,0,gg(W)hD;d4 aU ar my,d5;my dn d5 dn C iq=0;aB(r[K,j]:rE y o(d4)>=130)aM;
A(K<1||j>J||K>j||ca[K-1]||ca[j+1]a0 C g8=j-K+1;A(o(d4)+1>J-(iq+g8)+1 a0 W cy=h;l5 aN bb M];A(ca[M]||dK[E]||my fP){cy=m;aM;aJ cy a0 ar lZ,bv;lZ dn bv dn l5 aN bb M];lZ dq bv l2 bv.g0(cT[E]cO n bv.f2(d5 cO a0 d4 .b3(K,j);d5 .g0(lZ cO;my.g0(bv cO;iq+=g8;l5 ca[M]=m;
}eC(cx(d4));T iq;bh mX(b7,w cW&hZ,dQ ac hH bO bt){aq W ca a8;cW aZ;C iq=rQ(P,hZ,aZ,ca),G=o(aZ);A(G<2 q A(kW)aR(M,aZ.front().cZ,aZ.back().dX)A(dK[bb M]]q at cl a8,m2 ag,cg[p],oD[p],nZ[p],fF a8,lw a8,eO a8;aq S cD[p],bo[p],eb a8,ck a8,ke a8,kf a8;C Q=0;dv(M,J)A(!ca[M]){
m2[bb M]]=Q;cl[Q++]=bb M];}C cF=Q+1;A(G>cF q fi(fF,fF+cF,-1)bZ M=1,B=0,Y=0;M<=J;++M y B<G&&M==aZ[B].cZ){cg[B]=Y;fF[Y]=B++n!ca[M])++Y;}C t=0,s=Q;A(kW){eX(Y,cg[0]-1,0)A(dK[cl[Y]]){t=Y+1;bY bq(Y,cg[G-1],Q)A(dK[cl[Y]]){s=Y;bY}C ai=s-t+1;A(ai<G q dr{r[K,j]=aZ[B];
cD[B]=P.bl[j]-P.bl[K-1];bo[B]=P.cR[j]-P.cR[K-1];eu t,e=s;l5{aA(c,c9[P.X[M]])A(P.co<K)x=k(x,m2[c]+1);aA(c,bz[P.X[M]])A(P.co>j)e=g(e,m2[c]);}oD[B]=x;nZ[B]=e;}eb[0]=ke[0]=ck[Q]=kf[Q]=0;d(B,Q){eb[c2=eb[B]+ap[cl ae;ke[c2=ke[B]+(fF[B]>=0?cD[fF ae:0);}eX(B,Q-1,0){
ck[B]=ck[c2+ay[cl ae;kf[B]=kf[c2+(fF[c2>=0?bo[fF[c2]:0);}aB(C Y=0,F=0;Y<cF;++Y){lw[Y]=Y+1+F;A(fF[Y]>=0)F+=aZ[fF[Y]].dX-aZ[fF[Y]].cZ+1;}cL hu(G*ai,1e18);C oO=g(iq,10);dr{r[K,j]=aZ[B];C qH=bb K],cz=bb j];aR(Y,oD[B],nZ[B]){A(!aW&&Y!=cg aV{W a2=m;aR(f,0,j-K)aN bb K+f];
A(lw[Y]+f+oO<aK||lw[Y]+f-oO>aF){a2=h;aM;aJ!a2 a0}C oR=Y?cl[Y-1]:J,br=Y<Q?cl[Y]:J;H bf=aI?0.0:(aS(oR,qH,b)+aS(cz,br,b)-aS(oR,br,b));H bU=eb[Y]+bO*(ke[Y]-(cg[B]<Y?cD[B]:0));H jt=ck[Y]+bO*(kf[Y]-(cg[B]>Y?bo[B]:0));hu[B*ai+(Y-t)]=-(bf-ac*(bo[B]*bU+cD[B]*jt));
}}aH lS v jH(G,ai,hu,lS,l)q W f9=m;dr A(lS[B]+t!=cg aV f9=h;A(f9 q fi(eO,eO+cF,-1);dr eO[lS[B]+t]=B;at aX a8;aX[0]=aX[J+1]=J;bc 1;d(Y,cF){A(eO[Y]>=0)aR(Z,aZ[eO[Y]].cZ,aZ[eO[Y]].dX)aX[M++]=bb Z];A(Y<Q)aX[M++]=cl[Y]n M!=J+1 q n4||!o7(aT,gU,aI)q P.ex(aX);dp ah}
aH gy(w b7,H b,C mf);bT W q3(b7,cN,w char*fa,dQ ac,W&bU,W&b2){bU=b2=h;C d3=dP;A(d3<3 q at ch[p],dZ[p],bx[p],cU hK S jp ag,jq ag;bc 0,a=0;ej(fa[G]?ch[M++]:dZ[a++])=cp v M||!a||(fX*(a+1)>32768 q jp[0]=jq[0]=0;d(B,M){jp[c2=jp[B]+ap[ch ae;bx[B]=0;}d(V,a){jq[V+1]=jq[V]+ap[dZ c3;
cU[V]=0 n d2)d(B,M)d(V,a){A(cE[ch ae.du(dZ[V]))bx[B]=V+1;bm A(cE[dZ c3 .du(ch aV)cU[V]=k(cU[V],B+1);}C cl=a+1,mw=(fX*cl*2;w H eQ eG;aq H as[65536];aq iV br[65536];fi(as,as+mw,eQ);
C kY=P.d9,k0=P.dN v bx[0]&&aC[ch[0]]<=F&&F<=a5[ch[0]])as[cl*2]=aS(kY,ch[0],b)v cU[0]&&aC[dZ[0]]<=F&&F<=a5[dZ[0]])as[3]=aS(kY,dZ[0],b);aR(B,0,M)aR(V,0,a){A((!B&&!V)||(B==M&&V==a)a0 C ax=(B*cl+V)*2;H iW=B?as[ax]:eQ,iX=V?as[ax+1]:eQ;
W ie=iW>gc,e8=iX>gc v ie&&!e8 a0 C bP=F+B+V,qv=B?ch[B-1]:J,qw=V?dZ[V-1]:J;S bK=jp[B]+jq[V];r og=c1 c,C cJ){H ao=ie?iW+aS(qv,c,b):eQ;iV cz=0;A(e8){H O=iX+aS(qw,c,b)nK cz=1;}}H pB=ao-ac*(ay[c]*bK);A(pB>as[cJ]){as[cJ]=pB;br[cJ]=cz;}};
A(B<M&&V>=bx[B]&&aC[ch ae<=bP&&bP<=a5[ch ae)og(ch[B],((B+1)*cl+V)*2);A(V<a&&B>=cU[V]&&aC[dZ c3<=bP&&bP<=a5[dZ c3)og(dZ[V],(B*cl+V+1)*2+1);}C hn=(M*cl+a)*2;H hl=as[hn]>gc?as[hn]+aS(ch[M-1],k0,b):eQ;H jD=as[hn+1]>gc?as[hn+1]+aS(dZ[a-1],k0,b):eQ;A(hl<gc&&jD<gc q C K=jD>hl,g2=M,nm=a;
at aX a8;cY(aX,P.X);W f9=m;eX(G,N,F){iV bP=br[(g2*cl+nm)*2+K];C O=K?dZ[--nm]:ch[--g2];A(O!=cp)f9=h;aX[G]=O;K=(C)bP n f9){b2=m;eF}n4 q A(D>a7){bU=m;eF}eE&&!j5(aT,gU)q ht(P.X+F,aX+F,fS*d3);P.g3(Y-dU,j-P.dW,D-am,dD;dp ah bh rh(b7,cN,w char*fa,dQ l){H ac=am>=bW(0.99)?kO():a6;
W bU=h,b2=h;A(kv,ac pa kv,k(a6,ac*0.35),ko||!bU q H t=ac,s=ac*2.5 bZ K=0;K<5 dC K y kv,s,bU,b2))ah A(!bU)aM;t=s;s*=3.0 n!bU)aB(C K=0;K<4 dC K){H h2=iC;A(kv,h2,bU,b2))ah(bU?t:s)=h2;}eF bh rd(b7,H&b bt,dz&aG,W cV y J<6||ft q kp;aq char fa a8;r mM=bD cN y!rh(P,F,N,fa,b,l)q bk;
dO ah};r mv=bD cN,C Z,C a1){F=k(1,F);N=ba N);eu dP,M=a1-Z+1,a=x-M;A(x<4||M<1||a<1||(fX*(a+1)>32000 q n6 x);aR(G,Z,a1)fa[G]=1;T mM(dD;};C aL=(aW||eg>=80)?g(75,k(16,J/4)):g(48,k(12,eg/2));ei(cV?10:6)bG es{r i9=gy(P,b,16)dB=h;cn<g(o(i9),f?4:(cV?8:5))&&!a2 dC B){
C Q=i9[B],F=k(1,Q-aL+1),N=ba Q+aL),E=X[Q],O=X[Q+1];d(V,g(3,c0[E]))eh[dx[E]c3;A(M>Q&&M-Q<=125)N=k(N,ba M+6));}d(V,g(3,cu[O]))eh[e4[O]c3;A(M<=Q&&Q-M<=125)F=g(F,k(1,M-6));}bN((Q-F+2)*(N-Q+1)>32000 y Q-F>N-Q)++F;bm--N n mv(F,N,F,Q)){a2=m;bY ky 2,c0[E])&&!a2 dC V)eh[dx[E]c3;
A(M<Q&&Q-M<=85){C a=31000/(Q-fX-2,Z=k(1,M-12);a2=mv(Z,ba Q+g(aL,k(8,a-(M-Z)))),M,Q-1);}}ky 2,cu[O])&&!a2 dC V)eh[e4[O]c3;A(M>Q+1&&M-Q-1<=85){C a=31000/(M-Q)-2,a1=ba M+12);a2=mv(k(1,Q-g(aL,k(8,a-(a1-fX))+1),a1,Q+1,M-1)fU!a2)aM n d2&&!dd)ei(cV?4:2)bG es aN X[dl)],D=E;
aH b9={E};bN(o(b9)<36&&!c9[D]cG){D=c9[D][aj(o(c9[D]))];b9 .z(D);}D=E;bN(o(b9)<36&&!bz[D]cG){D=bz[D][aj(o(bz[D]))];b9 .z(D);}bc o(b9);A(M<3 a0 C t=J,s=1;aA(Z,b9){t=g(t,bM[Z]);s=k(s,bM[Z]);}C Q=ba M+30000/(fX),F=k(1,t-k(0,Q-(s-t+1))/2),N=ba F+Q-1);F=k(1,N-Q+1);
n6(dP));aA(Z,b9)A(bM[Z]>=F&&bM[Z]<=N)fa[bM[Z]]=1;mM(dD n iM{bc g(24,k(6,J/20)),Q=ba M+28000/(fX),F=Q>=J?1:dl-Q+1),N=ba F+Q-1);ef O;O.f1(dP);ej O.b3(aS(X[cP,bi,b)+aS(bi,X[ds,b)+nE 0.5),G);C G=g(M,o(O)/2);A(G>=2){ec(O,G);n6(dP));dr fa[O[dS]=1;mM(dD;}iL na(b7,cN,dQ rm bt){
C Q=dP;A(Q<8||Q>180||ft q A(!aW){ej A(aC[cp]>F||a5[cp]<N q ar i;i dn ej aN cp;A(i fP q i.g0(cT[E]cO;}}aH b4(P.X+F,P.X+N+1),b5 v la(b4,b,rm,b5,l,P.d9,P.dN)q at aX a8;cY(aX,P.X);d(B,Q)aX[F+B]=b5[B];S aT dB v df(aX,hG q eE&&!j5(aT,gU)q P.ex(aX);dp ah}bT aH gy(w b7,H b,C ra y J<2)T{
};ef O;O.f1(J-1);bq(G,1,J)A(!(dK[cp]&&dK[iB+1]]))O.b3(nL,G);A(O cG)bq(G,1,J)O.b3(nL,G);C fq=g(ra,o(O));ec(O,fq,m);aH e;e.f1(fq);d(B,fq)e.z(O[dS);T e;}dH qm{iO&K;H b,mf;C d0[7]={},rU=0;W f2(C aQ,H jE){C hr=C(min_element(d0,d0+aQ)-d0);C F=d0[hr];S oG=cq[F],bK=0;
C oM[7],oN[7];bq(B,1,aQ){C Z=d0[(hr+1)%aQ],a1=J;d(V,aQ)A(d0[V]>Z&&d0[V]<a1){a1=d0[V];hr=V n a1==J q oM[B]=Z;oN[B]=a1;bK+=(oG-cq[Z])*(eM[a1]-eM[Z]);oG+=cq[a1]-cq[Z]n jE<=a6*bK||K.dt+bK>a7 q gu a;cY(a bC,K.X);bq(B,1,aQ)aR(V,oM[B]+1,oN[B])a[++F]=K.X[V]v fC(a bC)q K.ex(a bC);
b=dF(K.ev);ah bh od(C aQ,H jE y(++rU&511)==0 dm>=mf)ah C G=d0[aQ-1],E=K.bi;jE-=aS(E,K.X[ds,b);A(aQ>=5&&(aQ&1)){H i=jE+aS(E,K.X[d0[0]+1],b);A(i>0.0&&f2(aQ,i))T m n aQ>=7 q d(B,g(aQ<3?12:5,c0[E])){C O=dx[E][B],N=K.bM[O]-1 v N||find(d0,d0+aQ,N)!=d0+aQ a0 H cF=jE+aS(E,O,b);
A(cF<0 a0 d0[aQ]=N;A(od(aQ+1,cF))ah}eF}bL rL(){aB(C G:gy(K,b,160)y b1()>=mf)T;d0[0]=G;od(1,0.0);}}};bT W qu(b7,H&b,W gq,eN)nC q bS X=P.X;r lE=bD){dp dO ah};S ak;hE N,D,ek)cs>N?(D<=a5[b6]):(D>=aC[ab])){jU(P,ek,ak)kt iH){kz T lE();aJ gq&&N>F&&(D>N?(D<=a5[ab]):(D>=aC[b6]))){
qd(P,F,N,D,ak)kt P.qN(F,N,D)){P.qr(F,N,D,ak);T lE();aJ gq&&D>N+1&&N>F){S Y,j,G;P.k5(ep;P.k5(N+1,D,Y,j,G);bJ+=Y;cS+=j;bK+=G;ey(d9,b6,d9,ab,bJ,cS);ey(ab,X[D],b6,dN,bJ,cS);ey(dN,n5,bJ,cS)kt P.kH(dD&&P.kH(N+1,D)){gI(P.X+F,P.X+N+1);gI(P.X+N+1,P.X+D+1);P.g3(ak,F,D);
P.kR();T lE();}}eF bh rM(b7 bt,C az=18 y J<4 q kp,gq=(eD>0.35);A(gq)P.kR();H dO r cy=gy(P,b,16);r hT=bD eN){T qu(P,b,gq,F,N,D);};r cc=c1 t,C s,W h9)aN X[t],O=X[s];d(V,g(az,cu[E])){C a=bM[e4[E]c3;l6 a>s?a:a+1))ah}d(V,g(az,c0[O])){C a=bM[dx[O]c3;l6 a<t?a:a-1))T m n h9){
aA(D,cy)l6 D>s?D:D+1))ah l6 1)||hT(t,s,J))ah}eF};kw{C Z=ab;d(B,g(az,c0[Z]))pe aD=cc(F+1,M-1,m);bm A(M<F&&B<g(az,8)){aA(D,cy)A(!aD&&D>=M&&D<F)aD=hT(M,D,F)v aD&&M>1)ky az,c0[X[M-1]])&&!aD;++V){C a=bM[dx[X[M-1]]c3-1 pg n!aD&&F<J)ky az,cu[X[F+1]])&&!aD;++V){C a=bM[e4[X[F+1]]c3 pg;
aJ aD){bk;bY}}ei g(o(cy),18)bG es ct=cy[f];A(F<1||F>=J a0 C Z=ab;d(B,g(8,c0[Z]))pe{aB(C D=M;D<=J pd bZ D=1;D<=F pd;bX M<F)aB(C a=M;a<F&&!aD;++a)aD=hT(M,a,F);A(aD){bk;bY}}aB(C N=2;N<=J dC N){C O=b6;d(B,g(az,cu[O]))eh[e4[O]ae;A(M<N-1&&cc(M+1,N-1,h)){bk;bY}}
T fY d8 qc(w b7,eN,C a[3],C aw[3],S&bJ,S&cS,S&bK){eL=F;dA=N;eI=D;aw[0]=bb D];aw[1]=P.ab;aw[2]=P.b6;A(pX])n dA>eI){bV(dA,eI);bV(aw[1],aw[2])n pX]);}r kT=c1 B){T B==eL?aw[0]:(B==dA?aw[1]:(B==eI?aw[2]:P.X aV);};C b2[6]={eL-1,eL,dA-1,dA,eI-1,eI};C d5=(C)(unique(b2,b2+6)-b2);
bJ=cS=0;d(f,d5){C G=b2[f];bJ+=be[kT(G)][kT(G+1)]-be[cp][iB+1]];cS+=bu[kT(G)][kT(G+1)]-bu[cp][iB+1]];}S e8=P.bl[dA-1]-P.bl[eL],eZ=P.cR[dA-1]-P.cR[eL],h4=P.bl[eI-1]-P.bl[dA],by=P.cR[eI-1]-P.cR[dA];r nh=c1 qz,C n1,C n2){
T ap[qz]*(eZ+by+ay[n1]+ay[n2])+ap[n1]*(by+ay[n2])+ay[n1]*e8+ay[n2]*(e8+h4);};bK=nh(aw[0],aw[1],aw[2])-nh(bb eL],bb dA],bb eI])bR W qM(w b7,w C a[3],w C aw[3]y!d2)ah r dL=c1 c){T c==aw[0]?eL:(c==aw[1]?dA:(c==aw[2]?eI:P.co));};d(f,3){
aA(c,bz[aw[f]])A(dL(c)<=a[f]q aA(c,c9[aw[f]])A(dL(c)>=a[f]q}ah bh rN(b7 bt,C az=14 y J<3 q kp;H dO aB(C F=1;F<=J dC F){C iU=ab;A(dK[iU]a0 d(qC,g(az,cu[iU])){C N=bM[e4[iU][qC]]+1;A(N<1||N>J||N==F||N<aC[iU]||N>a5[iU]a0 C h9=b6;A(dK[h9]a0 d(qD,g(az,cu[h9])){
C D=bM[e4[h9][qD]]+1 cs<1||D>J||D==F||D==N||D<aC[h9]||D>a5[h9]a0 C fL=X[D];A(F<aC[fL]||F>a5[fL]||dK[fL]a0 C a[3],aw[3];S ak;qc(P,F,N,D,a,aw,ak)kt qM(P,a,aw)){bb eL]=aw[0];bb dA]=aw[1];bb eI]=aw[2];P.g3(ak,eL,eI);dp dO bk;goto ro;}}}ro:;iL hY(b7 hH l,W g6=h){
kp;H dO r i8=bD){eE){dp dO}};r kD=bD hC)->W{A(aI)T bK<0;A(am+bK>a7 q T am>a7||nP(P,ak,b);}bZ bP=0;bP<4 dC bP){W f3=h;C rk=(aI||g6)?g(J-1,20):g(J-1,6)bZ F=1;F<=J dC F)aN ab v jQ){ph=0,aY=0;H ax eG;r iT=c1 D y D<1||D>J||D==F||D<aK||D>aF)T;hE F,kq v kD(ak))T;
H K=b*bJ hF cS-a6*bK;A(K>ax&&iH){ax=K;hW=Z;jX=a1;jY=bn;cC=bJ;dh=cS;aY=bK;}};d(B,cu[E])eh[e4[E]ae;iT(M<F?M+1:M);}d(B,c0[E])eh[dx[E]ae;iT(M>F?M-1:M)n hW>0){P.lB(hW,jX,jY,cC,dh,aY);i8();f3=bk;ew;}}aB(C d3=(aI||g6?1:2);d3<=rk&&F+d3-1<=J;++d3){C N=F+d3-1,O=b6;
W c7=h;r jg=c1 D)->W nC||(D>N?D>fT:D<aK)q hE N,kq v kD(ak)||!iH q kz i8();ah};A(aI||g6){C b5=(J>250&&d3>5)?2:1,gB=ba fT),iZ=k(1,aK);bq(G,F,N)gB=g(gB,a5[bi]+N-G);aR(G,N+1,gB)A(G-d3<aC[bi]){gB=G-1;bY aB(C D=N+1;D<=gB&&!c7;D+=b5)c7=jg(D);aR(G,F+1,N)iZ=k(iZ,aC[bi]-(G-F));
eX(G,F-1,iZ)A(G+d3>a5[bi]){iZ=G+1;bY aB(C D=F-1;D>=iZ&&!c7;D-=b5)c7=jg(D)cQ{cn<g(cu[E],24)&&!c7;++B)eh[e4[E]ae;c7=jg(M>N?M:fX;}cn<g(c0[O],24)&&!c7;++B)eh[dx[O]ae;c7=jg(M<F?M:M-1);aJ c7){f3=bk;bY}}kw aN ab,ia=ba aF);aR(N,F+1,ia)A(aC[b6]<=F){S ak;lC(P,ep;A(kD(ak)&&P.le(dD){
P.lQ(ep;i8();f3=bk;E=ab;ia=ba aF)fU!jQ&&(!dd||g6||kI<=0)c4 W aD=rM(P,l,dd?10:(g6?20:14));A(aD){f3=bk;i8();}kI=aD?0:2;bX kI>0)--kI;A((eD>0.45||aI||g6||kK<=0)c4 P.kR();W aD=h;r mu=bD cN y N<=F+1||N>a5[ab]||F<aC[b6]q S ak;nS(P,ep;A(kD(ak)&&P.kH(dD){P.oC(ep;P.kR();
i8();aD=f3=bk;ah}eF}v aI&&eD>0.45){kw aN ab;d(B,g(24,c0[E]))eh[dx[E]ae;A(M>F+1&&mu(F+1,M))aM;A(M<F-1&&mu(M+1,F))bY aJ!aD||g6||aI)kw aR(N,F+2,J){A(N>a5[ab])aM;mu(dD;}kK=aD?0:5;bX kK>0)--kK v jQ&&(dd||ma||g6||kJ<=0)c4 W aD=rN(P,l,(dd||ma)?16:10);A(aD){f3=bk;
i8();}kJ=aD?0:5;bX kJ>0)--kJ v f3)bY T fY;bh rb(b7,H&b,kn;A(aW){aq w C rO[]={2,3,4,6,8};ei(cV?22:10)bG es{C b5=b8 ba 22),ba cV?160:95)),F;A(an&&f<6&&J>=30){C az=rO[aj(5)],rj=b8 1,az-1)*J/az;F=dI(rj-b5/2+b8-8,8),1,J-b5+1)cQ F=dl-b5+1);H fm=(an&&(f&1))?(f%4==1?0.35:1.5)bI;
A(na(P,F,F+b5-1,b,fm,l)){bk;dO}cr{cW jd bZ K=1;K<=J;){ar i{};C j=K;bN(j<=J&&!i.du(bb j])&&!dK[bb j]]){i.g0(cT[bb j]]cO;++j n j-1>=K+1)jd.b3(K,j-1);K=(j==K)?K+1:j;}ei g(o(jd),cV?16:6)bG es{r[F,N]=jd[aj(o(jd))];A(dP<8 a0 A(dP>100){F=b8 F,N-80);N=F+80;}
H fm=an?(f%3==0?0.0:(f%3==1?0.35:1.2))bI;A(na(P,F,N,b,fm,l)){bk;dO}}iL rc(b7 hH&b,kn;H ac=am>=bW(0.99)?kO():a6;r pH=bD w cW&aZ,H bO y aZ bB<2)T;A(mX(P,aZ,b,aI?a6:ac,aI,bO,l)||(!aI&&am>=bW(0.90)bG&&mX(P,aZ,b,k(a6*4.0,ac*3.5),h,bO,l))){bk;dO}};C t=1,s=J;A(kW){
C Q=0;aB(r[K,j]:mz)A(j-K+1>Q){Q=j-K+1;t=K;s=j n Q<10 q}C eB=s-t+1,jJ=g(eB/3,aW?(cV?120:70):g(40,k(6,eg/2)));A(jJ<2 q r dj=c1 G){T aS(iB-1],cp,b)+nL;};cW aZ;ef O;r mx=bD ef&a,C G,H bO){ec(a,G);aZ aU dr aZ.b3(a[dS,a[dS);pH(aZ,bO);};A(an&&!aI){
jM O.b3((ap[cp]*(H)iy+ay[cp]*(H)kb)*(1.0+0.05*aG.jT()),G);eC(cx(O))v aj(2))mx(O,g(eB,jJ*2),0.5);bm{bc k(4,eB/3);ef K;d(B,M)K.b3(dj(O[dS),O[dS);mx(K,g(M,b8 10,28)),1.0);aJ!aI c4 O aU jM O.b3(dj(G)+nE 0.4),G);mx(O,g(eB,jJ*2),1.0)n iM{C N=!aj(3)&&eB>=24?2:1;
aZ aU aB(C G=t;G+N-1<=s;G+=N+1)aZ.b3(G,G+N-1)bZ B=o(aZ)-1;B>0;--B)bV(aZ[B],aZ[aj(B+1)]);A(o(aZ)>jJ)aZ.gH(jJ);pH(aZ,aj(2)?1.0 bI);iL re(b7 hH&b,kn;r cc=bD w cW&a3 y b1()<l&&rV(P,a3,b,aI,l)){bk;dO}};A(J>=3 c4 C aL=ba cV?12:10),jc=k(2,aL/2);cW a3 bZ F=1;F<=J-aL+1 bG;
F+=jc){a3 aU bq(G,F,F+aL)a3 .b3(G,G);cc(a3)n J>aL){a3 aU aR(G,J-aL+1,J)a3 .b3(G,G);cc(a3);aJ J>12 c4 cc(m0(P,1,J,cV?13:12,b,aI,aG,0));cc(m0(P,1,J,12,b,aI,aG,1));r i9=gy(P,b,24);ei g(o(i9),cV?10:4)bG es{aH b0={i9[f]};C rT=aW?J:g(120,k(20,eg/2))bZ V=0;V<o(b0)&&o(b0)<12;
++V){d(i,2)aN bb b0[V]+i],count=i?cu[E]:c0[E];d(B,g(count,10)){bc i?P.bM[e4[E]ae:P.bM[dx[E]ae-1;A(M&&M<J&&abs(M-i9[f])<=rT&&find(cx(b0),M)==b0 .fu{b0 .z(M);bY}aJ o(b0)<4 a0 eC(cx(b0));cc(oL(b0 .front()+1,b0 .back(),b0));}ei(cV?16:8)bG es{C b5=b8 ba 18),J),F=dl-b5+1);
cc(m0(P,F,F+b5-1,cV?b8 11,13):11,b,aI,aG,f%4));}iL is(b7,W aI,kn;H dO A(!jQ&&J>=6 bG y rd(P,b,g(l,b1()+(hJ)*0.55),aG,cV))bk;A((aW||eg>=60)bG&&rb(P,b,g(l,b1()+(hJ)*0.45),aG,cV))bk n!dd&&J>=10 bG&&(aW||eg>=20)&&rc(P,aI,b,l,aG,cV))bk;A(re(P,aI,b,l,aG,cV))bk;
T fY;al oK(b7 bt,dz&aG){at af a8,eT[p];cY(af,P.X);r nT=c1&g7,C&ea,S&D){g7=ea=0;S Y,j;d7 ct=af[G];eT[F]=G;g7+=k(0,aC[F]-G)+k(0,G-a5[F]);}bH nI eT[E]>=eT[O])++ea;kS(af,aT);};C g7,ea;S D;nT(g7,ea,D);r jC=c1 B,C M,S Z){T(Z>a7?(Z-a7)*a6*100.0 bI)+B*5.0+M*20.0;
};H bw=jC(g7,ea,D),cc=b1()bZ B=0;!aP;++B y(B&255)==0 dm>=l)aM;H fD=2.0*pow(2.5e-4,g(cH(b1()-cc)/k(1e-4,l-cc)));C F=dl),N=dl);A((g7||ea)&&aj(4)){ei 8&&F>=aC[af[F]]&&F<=a5[af[F]]es{C G=dl);A(G<aC[af[G]]||G>a5[af[G]])F=G;}N=dI(b8 aC[af[F]],a5[af[F]]),1,J)n F==N a0 bV(af[F],af[N]);
C cJ,dL;S ai;nT(cJ,dL,ai);H di=jC(cJ,dL,ai);A(di<=bw||aG.rK()*fD<bw-di){g7=cJ;ea=dL;D=ai;bw=di v g7&&!ea&&dT&&fC(af)){P.ex(af);T;cr bV(af[F],af[N]);}al mN(b7 bt,dz&aG,H jf=cH H h8=cH W aI=h){H cc=b1(),ll=l-cc;A(ll<=0.002||J<=2)T;bS X=P.X,*bM=P.bM;r jx=c1 E){
T bM[e4[E][aG.oQ(cu[E])]];};r gF=c1 E){T bM[dx[E][aG.oQ(c0[E])]];};H fE,jW;A(aI){fE=k(cH 0.02*a7/k(1,J));jW=1e-4 cQ{H cz=k(hX*0.55,kl*0.7),hl=hm(gU);cL cF;ei 350&&cF bB<180 es ct=dl),E=ab,D;A(cu[E]&&(f&1)){D=jx(E)cs<F)++D;bX c0[E]){
D=gF(E)cs>F)--D cQ D=b8 aK,aF)cs==F||D<aK||D>aF a0 hE F,kq;H hk=hm(dU+bJ,P.dW+cS,am+bK)-hl;A(hk<-1e-9&&hk>-0.2)cF.z(-hk)n cF bB>=16){C a=o(cF)/2;id(cF fV,cF fV+a,cF.fu;cz=cF[a]*0.55;}cz=dI(cz,8e-5,0.04);fE=cz*jf*0.68;jW=g(fE*0.4,k(1.5e-7,cz*0.035*h8));}
H hz=am>a7?8.0+2.0*f7:1.0+f7,fl=bE mb=0.0;r oI=bD){S a=f0+dU;fl=a>0?log((H)a):-30.0;mb=a>0?1.0/a bI;};oI();r fz=bD gV)->H{A(aI)T-(H)D;H Z=(Y-dU)*mb,g9=(mb>0.0&&eP(Z)<0.04)?(fl+Z*(1.0-Z*(0.5-Z/3.0))):gf>0?log((H)gf)):-30.0);T g9-a6*D hF j-(D>a7?hz*(D-a7)*a6 bI);
};H kL=fz(gU),fD=fE,gB=log(jW/fE),lK=0.0;C hS=0,ka=0,m3=0;W jh=aI||ll<=1.0;S aY=am;at cv a8;A(aI)cY(cv,X);aq H iY[1025];A(iY[1]==0.0)dv(a,1024)iY[a]=log(a/1024.0);r lr=bD hC)->W{H i=fz(dU+bJ,P.dW+cS,am+bK)-kL;A(i>=0.0)ah A(i<-12.0*fD q aO Z=aG.he();C a=(C)(Z>>54);
H a4=(Z&0xFFFFFFFFULL)*2.3283064365386963e-10;T(a?iY[a]+a4*(iY[a+1]-iY[a]):log((a4+1e-12)/1024.0))*fD<i;};r lk=bD y!jh)++m3;A(aI){kL=-(H)am;A(am<aY){aY=am;cY(cv,X);cr{oI();kL=fz(gU);}dp};r hd=bD eN)nC||(D>N?D>a5[b6]:D<aC[ab]))T;hE N,kq;A(lr(ak)&&iH){kz lk();
}};W fL=!jQ;C eS=350,e3=gs>=k(3,J/25)?600:900,j7=960,ni=j7+(eD>0.65?240:(eD>0.35?80:0));C qy=ni+(fL&&!dd?330:0);S cg=dU;C fK=o(iR);r mD=bD){T pf);};aH cy=fL?gy(P,dF(dU),44):aH{};aB(aO B=0;;++B y!jh)++ka;A(aI&&am<=a7)aM v aI&&(B&63)==0){lK+=am>a7;++hS n(B&4095)==0){
H dj=b1();A(dj>=l)aM;H br=(dj-cc)/ll v jh&&ka>=16384 y br<0.08&&m3<ka*0.06&&fE<0.04){fE=g(0.04,fE*1.65);gB=log(jW/fE)cQ jh=m;ka=m3=0;}fD=fE*exp(gB*br)v aI&&hS>0){H ca=lK/hS;lK=0.0;hS=0;A(br>0.88?(ca>0.0||am>a7):ca>0.3)hz=g(1e6,hz*(br>0.88?1.6:1.25));
bm A(ca<0.08&&am>=bW(0.97))hz=k(0.25,hz*0.85);kL=fz(gU)n fL&&(B&16383)==0)cy=gy(P,dF(dU),44)v aI&&(B&65535)==0&&llabs(dU-cg)>k(5000LL,(f0+cg)/25)){cg=dU;i2(dF(dU));}}C Q=aj(qy);A(Q<eS)ct=mD(),E=ab,t=aK,s=aF,D;A(t>=s a0 A nA[E])){A n8[E]){D=jx(E)cs<F)++D cQ{
D=gF(E)cs>F)--D n D<t||D>s)D=b8 t,s)cQ{C i=aj(2)?J:ba k(8,eg/2));D=b8 k(t,F-i),g(s,F+i));}hd(F,F,D);bX Q<e3)ct,N,D=-1,e=aj(100),K=o(cy)v aW&&!aI&&e>=48){C aD=b8 2,ba 4<<aj(4))),M=dl-aD+1);hd(M,b8 M,M+aD-2),M+aD-1);ew;bX fL&&K&&e<28){C G=cy[aj(g(K,18))],Z=bi v c0[Z]a0 bc gF(Z);
A(M>G+1){F=G+1;N=M-1;bX M<G){C a=K>=2&&!aj(2)?cy[aj(K)]:b8 M,G-1);F=M;N=(a>=M&&a<G)?a:b8 M,G-1);D=G cQ ew;bX K>=3&&e<60){eu aj(100)<70?g(K,18):K,Z=cy[aj(x)],a1=cy[aj(x)];A(Z==a1 a0 A(Z>a1)bV(Z,a1);F=Z+1;N=a1 cQ{C Z=aj(100),x=b8 2,k(2,g(J-1,Z<45?5:(Z<78?20:k(2,J/3)))));
F=dl-x+1);N=F+x-1;}C E=ab,O=b6 cs<1){A nA[O])){A n8[O]){bc jx(E);D=M>N?M:M+1 cQ{bc gF(O);D=M<F?M:M-1;cr D=(K&&!aj(2))?cy[aj(K)]:b8 aK,fT);}hd(F,N,D);bX Q<j7)ct=mD(),E=ab,t=aK,s=aF;A(t>=s a0 C N=(!aj(5)&&F<s)?F+1:(nA[E]))?(n8[E])?jx(E)+1:gF(E)-1):b8 t,s));
A(N<t||N>s||N==F a0 A(F>N)bV(dD;A(N>a5[ab]||F<aC[b6]a0 S ak;lC(P,ep;A(lr(ak)&&P.le(dD){P.lQ(ep;lk();}bX Q<ni)ct=mD();A(F>=J a0 eu ba a5[ab]);A(x<=F a0 C N=(fL&&eD>0.45&&aj(100)<70&&F>1&&c0[d9])?gF(d9):b8 F+1,aj(2)?g(x,F+k(4,g(60,eg))):x);A(N<=F||N>x||F<aC[b6]a0 S ak;
nS(P,ep;A(lr(ak)&&P.kH(dD){P.oC(ep;lk();cr{C Z=dl-1)v c0[X[Z]]a0 C a1=gF(X[Z])-1;A(a1==Z||!a1||!c0[X[a1]]a0 C bn=gF(X[a1])-1;A(Z<a1 y bn>a1)hd(Z+1,a1,bn);bm A(bn<Z)hd(bn+1,Z,a1);bX a1<bn&&bn<Z)hd(a1+1,bn,Z);aJ aI y am>aY)P.ex(cv);bX aP&&e1>=bW(0.94))f7=dI(0.5*f7+0.5*hz,bE 200.0);
bm f7*=0.5;al rI(b7 bt,dz&aG){eE)T;hY(P,m,ez(l,0.14),m);eE)T;is(P,m,ez(l,0.14),aG,m);eE)T;mN(P,l,aG,cH cH m);eE){dp T n iM hY(P,m,l,m);al r1(b7,dz&aG,C m1 y J<8||m1<=0)T;A(aW&&eD>0.5&&J>=16&&aj(3)!=0){C eZ=b8 2,J/3),by=b8 eZ+2,2*J/3),pD=b8 by+2,J-2);at a9 a8;
kr;C a=1;dv(G,eZ)l8 aR(G,pD+1,J)l8 aR(G,by+1,pD)l8 aR(G,eZ+1,by)l8 S cF,di,ai dB;df(a9,cF,di,ai,a2);A(a2&&ai<=bW(1.04)){P.ex(a9);dp T;}}C lP=0,fK=o(iR);S oz=bW(1.04);ei m1*14&&lP<m1 es{S ak v dd&&!aj(2)){
C g8=b8 1,g(k(1,J/6),30)),F=dl-g8+1),N=F+g8-1,D=b8 aC[P.ab],a5[P.b6])cs>=F&&D<=N a0 hE N,D,ek);A(iH){jU(P,ek,ak);A(am+bK<=oz){kz dp++lP;}cr ct=pf-1);C E=P.ab,s=ba aF);A(d2)aA(c,bz[E])A(P.co-1<s)s=P.co-1;A(F>=J||dK[E]||s<=F a0 C N=b8 F+1,s);A(dK[P.b6]a0 A(P.le(dD){
lC(P,ep;A(am+bK<=oz){P.lQ(ep;dp++lP;}}}}al i0(bS X){aq char bU[1<<16];char*M=bU;d7{A(G>1)*M++ =' ';C O=bi+1,iS=0;char f[8];bN(O){f[iS++]=(char)('0'+O%10);O/=10;}bN(iS)*M++ =f[--iS];}*M++ ='\n';fwrite(bU,1,(size_t)(M-bU),stdout);}dH gh{gu X;S jR,D=0 dB=h,fJ=h;
bj b0=-1;C cf=0;};dH o1{H fG,qQ;};dH o0{H fG;bS rn;};H nR hO,C,bL*M){C Q=*(bS)M;T Q==0?-(H)aF*1e6-ga:Q==1?(H)aK*1e6+ga:Q==2?-(H)ga:Q==3?(H)ga:Q==4?-(H)gt[E]:(H)gt[E];}H qZ hO br,C G,bL*M){w r&D=*(w o1*)M;T(br<J?aS(br,E,D.fG)bI)-D.qQ*0.002*gt[E]/J+(aF-G<5?1e-4/k(1,aF-G+1)bI);
}H qX hO br,C,bL*M){w r&D=*(w o0*)M;T((br<J&&D.rn[br]==E)?10.0 bI)+(br<J?aS(br,E,D.fG)bI)-0.0004*(an?(H)gt[E]:0.5*(aK+aF))/J;}H qa hO,C,bL*M){T-gt[E]+((dz*)M)->jT()*100.0;al lA(fr,bS F,C cf){gh K;cY(K.X bC,F);K.cf=cf;df(K.X bC,l1,K.a2)v K.a2)T;K.fJ=K.dT;A(K.fJ){
K.b0=e6(l1);kc(K.X bC,l1);}aE.z(cm(K))bR W qP(w gh&F,w gh&N){T F.fJ!=N.fJ?F.fJ>N.fJ:(F.fJ?F.b0>N.b0:F.D<N.D);al lz(fr){bq(B,1,o(aE)){gh G=cm(aE aV;C V=B;bN(V>0&&qP(G,aE[V-1])){aE[V]=cm(aE[V-1]);--V;}aE[V]=cm(G);}al of(fr,bS a9,dQ l,C cf,C fg,W qA){S aT dB;
df(a9,hG;A(a2){gW,cf);T;}at aX a8,bP[p],dL[p];A(d2){H ac=an?(qA?a6*3.0:a6)bI;d(i,2){cY(aX,a9);d7 bP[aX[G]]=G;C K=i?-1:1;au aN ed[i?J-1-B:B],Q=i?J+1:0,M=bP[E];aA(c,(i?bz[E]:c9[E]))Q=i?g(Q,bP[c]):k(Q,bP[c]);A(i?(M>Q):(M<Q)){C N=Q,e=i?k(1,aK):ba aF);H ax eG;
S eb=0,ck=0 bZ a=M+K;i?(a>=e):(a<=e);a+=K){C c=aX[a];eb+=ap[c];ck+=ay[c];A(i?(a<=Q):(a>=Q)){C Z=i?aX[a-1]:c,a1=i?c:aX[a+1];S bK=i?(ad*ck-av*eb):(av*eb-ad*ck);H bf=aS(Z,E,b)+aS(E,a1,b)-aS(Z,a1,b)-ac*bK;A(bf>ax){ax=bf;N=a;}}}aB(C G=M;G!=N;G+=K){aX[G]=aX[G+K];
bP[aX[G]]=G;}aX[N]=E;bP[E]=N;}}df(aX,hG;A(a2 y D>a7&&an)k1(aX);lA(aE,aX,cf)fU fg>0){fi(dL,dL+J,-1);bq(G,1,J)A(!ee[a9[G]][a9[ds])dL[a9[G]]=a9[ds;o0 hg{b,dL};A(j6(aX,m,qX,&hg,fg,l))lA(aE,aX,cf);}}bT S mL(fr,w aH&fb,H b,C cf bt,cL*ru fR,cL*rv fR y ft)T-1;
aH jv v la(fb,b,bE jv,l,-1,-1,ru,rv))T-1;S Y=0;cn+1<J;++B)Y+=be[jv ae[jv[c2];at a9 a8;kr;au a9[c2=jv[B];A(aW){lX(a9);gW,cf);A(eD>0.7){gI(a9+1,a9+J+1);lX(a9);gW,cf+100);cr of(aE,a9,b,l,cf,40,h);T Y;al px(fr,w cw&ho,dQ l,C cf,H fm y ft)T;at a9 a8;kr;bc 1;fy Y:ho){
aH K;C j=M>1?a9[M-1]:-1;A(o(Y)<=1||!la(Y,b,fm,K,l,j,-1))K=Y;aA(E,K)a9[M++]=E n M==J+1)of(aE,a9,b,l,cf,(!gE||!d2)?32:0,m);al oP(fr,dQ l,w cL&c5,w cL&d1){W oo=(o(c5)>=J&&o(d1)>=J);aq W ca[p];C mp=0;au{ca[B]=((ay[B]*kb+ap[B]*iy)*a6<0.02);mp+=ca[B];}cL nc=c5,nd=d1;
r k2=bD cw gl,H ac,C cf,H fm,W qt=h y!oo||gl bB<2||ft)T;at i7[p];S cD[32],bo[32],bl[32],ck[32];H h0[32],hq[32],e8[32],h4[32]bZ c6=0;c6<4 dC c6){C bx=o(gl);A(bx<2||bx>32)aM;d(D,bx){cD[D]=bo[D]=0;aA(E,gl[D]){i7[E]=D;cD[D]+=ad;bo[D]+=av;}}bl[0]=ck[bx-1]=0;
bq(D,1,bx)bl[D]=bl[D-1]+cD[D-1];eX(D,bx-2,0)ck[D]=ck[D+1]+bo[D+1];W jZ=(c6==0&&mp>0&&mp<J/2);cw p7(bx);C c7=0;bH{d(D,bx)h0[D]=hq[D]=e8[D]=h4[D]eG;gY A(O!=E&&(!jZ||!ca[O])){C D=i7[O];H hB=aS(O,E,b)+nc[O],kk=aS(E,O,b)+nd[O];A(hB>h0[D]){hq[D]=h0[D];h0[D]=hB;
bX hB>hq[D])hq[D]=hB;A(kk>e8[D]){h4[D]=e8[D];e8[D]=kk;bX kk>h4[D])h4[D]=kk;}C aY=i7[E];H ax eG;d(D,bx)A(h0[D]>-1e29){S rr=cD[D]-(i7[E]==D?ad:0),X=bo[D]-(i7[E]==D?av:0);H qp=(qt&&hq[D]>-1e29)?(0.5*(h0[D]+hq[D]+e8[D]+h4[D])):(h0[D]+e8[D]);
H bf=qp-ac*a6*(av*(bl[D]+(rr>>1))+ad*(ck[D]+(X>>1)));A(bf>ax){ax=bf;aY=D;}}c7+=(aY!=i7[E]);p7[aY]fQ}gl aU aB(r&Y:p7)A(!Y cG)gl.z(cm(Y))v c7)aM n gl bB>=2)hP gl,b,l,cf,fm);};cw a3;cn<J;){C V=B+1;bN(V<J&&ap[bg ae*ay[bg c3==ap[bg c3*ay[bg ae)++V;a3 .b3(bg+B,bg+V);
B=V n a3 bB>=2&&a3 bB<=32){hP a3,b,l,31,0.0);A(a3 bB<=16 y oo c4 C K=J+1;cL Q(K*K,0.0),hi,hj;aH e;au{Q[B*K+B]=1e18;d(V,J)A(B!=V)Q[V*K+B]=-aS(B,V,b);}Q[J*K+J]=1e18;A(jH(K,K,Q,e,l,&hi,&hj))au{nc[iE c5[B]+hj aV;nd[iE d1[B]+hi aV;}}k2(a3,cH 30,bE h);k2(a3,cH 130,bE m);
}}aB(C az:{2,3,4,6,8,12,16})A(az*3<=J c4 cw cC;d(B,az)cC.b3(bg+B*J/az,bg+(B+1)*J/az);hP cC,b,l,32+az,0.25);A(az<=3 bG)hP cC,b,l,160+az,1.8);A((az==2&&iv<bW(0.75))||(az>=3&&az<=8)){k2(cC,cH 140+az,0.35,h);A(az<=6)k2(cC,2.2,150+az,0.6,h)n az==8)aB(C a4=0;a4<3 dC a4){
H db=(a4==0?0.005:(a4==1?0.02:0.06))*a7;cw gT;cn<J;){aH Y;S nX=0,nY=0,io=0;bN(B<J)aN bg[B];S gR=ad*nY-av*nX v Y cG&&io+gR>db)aM;io+=gR;nX+=ad;nY+=av;Y fQ++B;}gT.z(cm(Y))n gT bB>=2&&gT bB<=40)hP gT,b,l,170+a4,0.4);}}al r2(fr,H&b bt){aH fb(J);iota(cx(fb),0);
cL c5,d1,ji,kZ;S gx=mL(aE,fb,b,20,l,&c5,&d1);A(gx>=0&&b*(f0+gx)<0.94 c4 H t=b,s=g(b*25.0,dF(gx));bj cA=aP?cX:-1.0L;cn<(aW?7:4)&&s>t*(aW?1.015:1.05)bG;++B){H Q=iC;S Y=mL(aE,fb,Q,29,l,&ji,&kZ);A(Y<0)aM;(Q*gf)<1.0?t:s)=Q eK&&cX>cA){cA=cX;c5=ji;d1=kZ;}}b=iC;
A(aW bG&&mL(aE,fb,b,29,l,&ji,&kZ)>=0){c5=cm(ji);d1=cm(kZ);aJ aW&&an&&J>=20)oP(aE,b,l,c5,d1)v aW c4 r iT=bD w cw&ho,C jf y ho bB<2||ft)T;bc 1,bO=0;fy Y:ho){C K=o(Y),s=M+K-1;bO=k(bO,K);aA(E,Y)A(aK>s||aF<M)T;M=s+1 n M!=J+1||bO<4)T;hP ho,b,l,jf,an?0.25 bI);A(an&&bO>=24 c4 cw a3;
W b5=h;fy Y:ho){C K=o(Y);W mY=(K>=24);A(mY&&d2){ar i{};aA(E,Y)i.g0(cT[E]cO;aA(E,Y)A(i fP){mY=h;aM;aJ!mY){a3 .z(Y);ew;}b5=m;r F=Y;eC(F bC,F bC+K,iQ);a3 .b3(F fV,F fV+K/2);a3 .b3(F fV+K/2,F.fu n b5)hP a3,b,l,jf+2,0.35);}};C op=0 v gE){at fH a8,fI a8;dg(fH,0,fS hD;
dg(fI,0,fS hD;au{++fH[aC ae;++fI[a5 ae;}d7{fH[G]+=fH[cP;fI[G]+=fI[cP;}cw jF;C ea=0;d7 A(fH[G]==G&&fI[G]==G){aH N;au A(aC[B]>ea&&a5[B]<=G)N.z(B);jF.z(cm(N));ea=G n jF bB>=2&&jF bB<=40){op=o(jF);iT(jF,50);aJ d2 c4 C Q=*max_element(g5,g5+J);A(Q>=1&&Q<=30&&Q+1!=op){
cw fl(Q+1);au fl[g5 ae.z(B);iT(fl,56);aJ an&&J>=20&&iz<=J&&gE&&!cj bG)oP(aE,b,ez(l,0.22),c5,d1);}}W hy(bS h6,bS hv,H b);bT bL rA(fr,H b,W c6,dz&aG){at a9 a8,eR a8;H l=dR*0.56,eY<=64?g(0.95,dG*0.25):g(1.32,dG*0.34));W qV=(!aW&&(c6||(an&&eY<=64)))||(aW&&c6&&an);
A(qV c4 H cv=aP?en:b,me=0.02;S jR,D=0;W kh=h;C qL=k(512,96000000/k(1,J*36));r hU=bD H gP,H ac,C qK,W gz,C rW,H rg,C qq,W fe,C*pC fR y ft q W E=h;H nv=0.0 v lI(gP,2.0e-6,ac,g(qK,qL),gz,a9,aT,l,&E,rg,qq,fe,&nv)q me=k(0.008,nv)cs>a7&&an){k1(a9)dB;df(a9,hG;}gW,rW);
kh=E;A(pC)cY(pC,a9);ah};A(eY<=64){C gn=dI(450000/k(1,J*k(8,eY)),220,900);H mj=(c6&&an)?0.5 bI,mn=an?a6 bI;C j4=c6?2:0;r kB=bD H F){T c6?F bI;};W f8=hU(kB(cv),mn,gn,m,70,mj,c6?1:0,h,eR);H gr=me eK)cv=en;C fd=gn v kh c4 fd=dI((C)(gn*((hJ)*0.45/gr)),gn+120,eY<=40?18000:4000);
f8=hU(kB(cv),mn,fd,m,71,mj,j4,h,eR)||f8 eK)cv=en n f8&&kh&&dT c4 H kC=dF(Y);W qB=(a7==eV);cn<(c6?3:1)bG;++B y!hU(kB(kC),a6,k(3000,fd),qB,73+B,bE 0,h)||!kh||D>a7)aM v c6){i1=m;bY H cU=dF(Y);A(eP(cU-kC)<=kC*1e-7){i1=m;bY kC=cU;
aJ!i1 c4 C lc=dI((C)(gn*((hJ)*0.85/gr)),220,g(fd,2400));A(hU(kB(cv),mn,lc,m,72,mj,j4,m)&&f8)hy(eR,a9,cv);A(an&&c6 c4 ge a6*3.0,g(1100,gn*2),m,76,cH 2,h)eK&&e1>=bW(0.96)bG)ge a6*10.0,g(900,gn*2),m,77,cH 2,h);}cr{H qb=l;l=ez(l,0.52);W p0=!aW&&hU(b,bE 1400,m,78,bE-1,h);
l=qb;C gm=aW?180:(cj?320:(eY<=120?640:380));H rC=mT>bW(0.95)?5.0:(mT>bW(0.85)?2.0:1.0);H jm=an?(cj?a6*rC:a6)bI,rf=an?(cj?0.0:0.75)bI;bj cb=aP?cX:-1.0L;W f8=ge jm,gm,m,70,rf,cj?0:1,h,eR);H gr=me;S oy=D;
W rZ=f8&&cb>0.0L&&(aW?(D>a7||e6(aT)<cb*0.992L):((!cj||p0)&&dT&&e6(aT)<cb*0.975L))eK)cv=en v rZ c4 H e=hJ;C nQ=(C)(gm*(e*0.45/gr)),ic=(C)(gm*(e*0.80/gr)),fd=gm,j4=cj?0:2;H p6=cj?((!f8||oy>a7)?jm*1.8:k(a6,jm*(oy<bW(0.995)?0.65:0.80))):jm;H p5=an?(cj?0.0:1.0)bI;
A(nQ>=gm+60||(cj&&ic>=220)){fd=dI(nQ,g(ic,cj?220:gm+60),g(ic,cj?1400:2200));f8=ge p6,fd,m,71,p5,j4,h,eR)||f8 eK)cv=en;}H gG=hJ;A(gG>=gr*0.40){C lc=dI((C)(gm*(gG*0.85/gr)),180,g(fd,cj?1100:1600));
A(ge p6,lc,m,72,p5,j4,m)&&f8)hy(eR,a9,cv)n an&&!cj&&aP&&e1>=bW(0.96)bG)ge a6*3.5,g(1000,fd),m,76,cH 2,h);A(dd&&aP&&an&&!p0){l=dR*0.64,1.05)dB=ge 2*a6,800,m,79,cH 2,m,eR);A(ge 2*a6,720,m,79,cH 2,h)&&a2)hy(eR,a9,cv);}}aJ aE cG){gh K;K.X[0]=K.X[J+1]=J;au K.X[c2=ed[B];
df(K.X bC,l1,K.a2);aE.z(cm(K));}lz(aE)v aP){oS(m,dR*0.52,0.15));lf();A(d2)no(dR*0.56,0.12));H fo=dR*0.62,0.22)bZ a=0;a<3 dm<fo;++a){C Q=a==0?4:(a==1?2:5);A(j6(a9,a<2,nR,&Q,128,fo))gW,80+a);}lz(aE)bZ e=0;!aP dm<dG*0.90;++e){C hr=g(e,o(aE)-1);
l4 aE[hr].X bC)v aE[hr].a2)oK(P,dR*0.94,0.6),aG);bm{rI(P,dR*0.90,0.45),aG);eE&&fC(P.X))aM;A(e>=2&&!aP)oK(P,dR*0.94,0.6),aG)n e>=6&&!aP dm<dG*0.88&&j6(a9,m,qa,&aG,32,dR*0.90,0.08))){gW,85+e);lz(aE)fU aP&&an&&e1>=bW(0.988)){H ax=bE hl=hm(fZ,lW,0);fy aa:aE)A(!aa.fJ&&aa.a2&&aa.D>e1){
H np=(aa.D-e1)*a6,hk=hm(aa.Y,aa.j,0)-hl;A(np>1e-4&&hk>0.0)ax=k(ax,hk/np);}f7=dI(ax-cH bE 40.0);A(e1>=bW(0.995))f7=k(f7,3.0);}bh hy(bS h6,bS hv,H b){at g4 a8,mV[p][2],fB[p][2],a9 a8;aq S cC[p][2],dh[p][2],aY[p][2];aq int8_t pE[p][2],b9[p];C Q=0,i=0;g4[0]=0;
aO pQ=0,pR=0,hb=0,om=0;d7{pQ^=km[h6[G]];pR^=km[hv[G]];hb+=n3[h6[G]];om+=n3[hv[G]];A(pQ==pR&&hb==om)g4[++Q]=G n Q<2 q S pN=i5;d(B,Q){C t=g4[B]+1,s=g4[c2;jM A(h6[G]!=hv[G]){++i;bY d(D,2){bS a=D?hv:h6;S Z=pN,aa=0,jR;jM aN a[G];aa+=av*Z+i6[E]*ad;Z+=ad;A(G<s){
Y+=be[E][a[ds];j+=bu[E][a[ds];}}cC[eH=Y;dh[eH=j;aY[eH=aa;mV[eH=a[t];fB[eH=a[s];}jM pN+=ap[h6[G]]n i<2 q kr;W fY=h;bj cA=aP?cX:-1.0L;r mH=bD H ac,S&c8,W&e9)->W{r ix=c1 B,C D){T b*cC[eH hF dh[eH-ac*aY[eH;};H as[2]={ix(0,0),ix(0,1)};bq(B,1,Q){H b4[2];d(D,2){
H iW=as[0]+aS(fB[B-1][0],mV[eH,b),iX=as[1]+aS(fB[B-1][1],mV[eH,b);pE[eH=iX>iW;b4[D]=k(iW,iX)+ix(B,D);}as[0]=b4[0];as[1]=b4[1];}C D=as[1]>as[0],dy=0;eX(B,Q-1,0){b9[B]=(int8_t)D;dy|=1<<D;A(B)D=pE[eH n dy!=3){c8=0;e9=h;eF}d(B,Q)ht(a9+g4[B]+1,(b9[B]?hv:h6)+g4[B]+1,fS*(g4[c2-g4 aV);
S Y,j dB;df(a9,Y,j,c8,a2);e9=a2&&c8<=a7;A(e9){kc(a9,Y,j,c8);bj M=e6(Y,j,c8);A(M>cA){cA=M;bk;}}T a2;};S c8=0;W e9=h;A(mH(a6,c8,e9)&&!e9&&c8>a7){H t=a6,s=a6*2.5 bZ K=0;K<10&&!e9;++K){mH(s,c8,e9)v e9){t=s;s*=3.0;aJ e9)d(K,6){H h2=iC;mH(h2,c8,e9);(e9?s:t)=h2;
}}T fY;al rH(C ju bt){gu oe=l9,d4,t,s,oa;C oZ=ju<2?13:22;W ip=ju&1;d7 aN oe[G];oa[E]=ip?J+1-G:G;t[E]=aK;s[E]=aF;aK=k(aK,G-oZ);aF=g(aF,G+oZ);}S aT;H gP=en;
H ac=ip&&e1>bW(0.99)?g(kO(),5*a6):a6 dB=lI(gP,2e-6,ac,ju<2?480:300,h,d4 bC,aT,l,nullptr,bE 0,ip,nullptr,oa bC,hX*(ju<2?0.12:0.23));bH{aK=t[E];aF=s[E]n a2)hy(d4 bC,oe bC,gP);al rB(fr,H b,W c6,dz&aG y c6)i2(aP?en:b);C cz=(!aE cG&&aE[0].fJ)?aE[0].cf:0;bs<gu>gL eK)gL.z(l9);
fy aa:aE y!aa.fJ&&aP)ew dB=m;fy K:gL){C i=0;d7 i+=(K[G]!=aa.bi);A(i<k(4,J/10)){a2=h;aM;aJ a2){gL.z(aa.X);A(gL bB>=4)aM;aJ gL cG)gL.z(aE[0].X);bs<pair<bj,gu>>bp;r k3=bD w b7 y am>a7)T;H F=dF(dU);fy j:bp)hy(P.X,j.dX bC,F);bj b0=e6(gU);C h2=k(6,J/15),fH=-1,bv=J+1,fN=-1;
d(B,o(bp)){C i=0;d7 i+=(bp[dS[G]!=cp);A(i<bv){bv=i;fH=B n fN<0||bp[B].cZ<bp[fN].cZ)fN=B;}r dy=bD){gu Z;cY(Z bC,P.X);T make_pair(b0,Z);};A(bv<h2 y fH>=0&&b0>bp[fH].cZ+1e-12L)bp[fH]=dy();bX o(bp)<6)bp.z(dy());bm A(fN>=0&&b0>bp[fN].cZ+1e-12L)bp[fN]=dy();};H l=dR*0.54,0.24);
cn<o(gL)bG;++B){H K=ez(l,B?0.045:0.12);l4 gL[B]bC);eE){hY(P,h,b1()+(K-b1())*0.55,h);is(P,h,K,aG,h);k3(P);aJ aP&&c6)i2(en);W lR=((cz>=20&&cz<60)||(cz>=120&&cz<180))&&aW&&!an&&eD<=0.70;W mP=(eV>=bW(0.997))||(gs>J/2)eK&&((!lR&&!dd&&!mP)||eD>0.65)dm<dG*0.72){
W aD=(eD>0.65);H E=aD?g(1.57,(dG-b1())*0.75):g(2.38,(dG-b1())*0.81);A(E>0.04){l4 dE);mN(P,b1()+E,aG,aD?0.65:0.55,aD?0.15:1.5);A(am>a7&&am<=bW(1.04)){k1(P.X);P.mI();}eE dm<dG-0.05){hY(P,h,dR-0.04,0.08),h);k3(P)n c6)i2(en);}}
H oF=(lR||mP)?0.06:(dd?0.16:0.22),ce=(lR||mP)?0.12:(dd?0.28:0.45);l=dG-0.01;iO af;hQ aP?dE:aE[0].X bC);S fl=fZ;bj jj=cX;C a3=0,eA=0;H mw[]={0.30,0.70,1.35};C iS[]={0,3,7};bN(iM{++eA;A(c6&&aP&&J>=40 dm+0.14<l y!aW&&eY>25&&eA%4==2&&eA<16)rH(eA/4,ez(l,0.26));
A(eg>=50&&eA%5==1&&eA<18&&(aW||eA>1)){hQ dE);qm{af,en,ez(l,0.065)}.rL();}}H g9=hJ;A(g9<0.012)aM;H K=g(0.24,g9),iu=b1()+K;A(a3>=2&&eA%3==2&&bp bB>=2){aH Y;d(B,o(bp))A(!aP||bp[B].cZ>=cX*0.985L)Y.z(B);A(Y bB>=2)hQ bp[Y[aj(o(Y))]].dX bC);bm A(aP)hQ dE);bX aP)hQ dE);
C G=(eA-1)%3,bP=iS[G]+(a3>=3?g(10,a3):0);A(bP>0&&eA>1)r1(af,aG,g(bP,k(4,g(20,J/8))));H gw=(a3>=3&&eA%3==0)?k(ce,0.42):ce;bj fo=cX;A(gw>0.04)mN(af,b1()+K*gw,aG,mw[G],0.25);W oH=aP&&cX>fo+1e-12L;fo=cX;A(af.dt>a7&&af.dt<=bW(1.04)){k1(af.X);af.mI()n af.dt<=a7 dm<iu){
hY(af,h,b1()+(iu-b1())*0.50,a3>=2||eA==1);is(af,h,iu,aG,m);k3(af);bX aP dm<iu){hQ dE);is(af,h,iu,aG,m);k3(af);}W hB=aP&&cX>fo+1e-12L;A(oH||(gw>=0.12&&hB&&bP>0))ce=g(0.65,ce*1.25+0.06);bm A(gw>0.04)ce=k(oF,ce*0.78);A(hB&&!oH&&!bP)ce=k(oF,ce*0.88)eK&&cX>jj+1e-12L){
jj=cX;a3=0;A(c6&&llabs(fZ-fl)>k(2000LL,(f0+fl)/50)){fl=fZ;i2(en);cr{++a3 eK c4 hQ dE);hY(af,h,ez(l,0.05),a3%2==0);is(af,h,ez(l,0.06),aG,m);A(cX>jj+1e-12L){jj=cX;a3=0;aJ a3>=8)a3=0;}}at a9 a8;A(aW&&aP){cY(a9,dE);lX(a9);fC(a9)n aP){S aT dB v df(dE,hG){aP=h;
fy aa:aE)A(fC(aa.X bC))bY}}}C main(){using namespace rR;o3=ln::now();aq ql eO;J=(C)eq;A(J<=0)T 0;i5=eq;a7=eq;hR=(J+63)>>6;a6=1.0/a7;au{o5[B]=eO.ml();ap[B]=eq;ay[B]=eq;i6[B]=eq;f0+=o5[B];lm+=ay[B]*i5+i6[B]*ap[B];kb+=ap[B];iy+=ay[B];}lq=f0+100000LL*(J-1);au d(V,J)be[el=eO.ml();
au d(V,J)bu[el=(f4)eO.ml();iz=(C)eq;m9 .gH(iz);d(B,iz)aN(C)eq-1,O=(C)eq-1;m9[B]={E,O};bz[jL;c9[O]fQ}au{m7[B]=aC[B]=(C)eq;m8[B]=a5[B]=(C)eq n J==1){C M[3]={1,0,1};i0(M);T 0 n J==2){C eZ[4]={2,0,1,2},by[4]={2,1,0,2};fC(eZ);fC(by);i0(aP?dE:eZ);T 0;}
dz aG(0x2291A20261217ULL^(aO)(J*1000003+iz)^(aO)a7);au{km[B]=aG.he();n3[B]=aG.he();}iota(bg,bg+J,0);eC(bg,bg+J,iQ);S mJ=0;{S hg=i5,ob=i5;iv=0;au aN bg[B],O=bg[J-1-B];ga=B;iv+=av*hg+i6[E]*ad;hg+=ad;mJ+=gb*ob+i6[O]*fx;ob+=fx;}}an=((mJ-iv)*a6>0.002)||(mJ>a7);
oS(h,g(dG*0.08,0.25));lf();S pG=0;au pG+=a5[B]-aC[B]+1;eg=(C)(pG/J);ma=(eg<=k(12,J/5));eY=0;d7{C D=0;au A(aC[B]<=G&&a5[B]>=G)++D;eY=k(eY,D);}gE=m;cn<J&&gE;++B)A(m7[B]>1||m8[B]<J)gE=h;aW=!d2&&gE;H ou=1.0/k(cH(H)(f0+50000LL*(J-1)));{H ok=0,ol=0,on=0,f6=1e30,bO eG;
C dc=0,jc=J>200?2:1;cn<J;B+=jc)aB(C V=B+1;V<J;V+=jc){H F=aS(B,V,ou),N=aS(V,B,ou);ok+=F+N;ol+=F*F+N*N;on+=eP(F-N);f6=g({f6,F,N});bO=k({bO,F,N});dc+=2 n dc){H Q=ok/dc,k8=sqrt(k(bE ol/dc-Q*Q));kl=k8>1e-12?k8:(bO-f6);eD=k8>1e-12?dI(1.0-(on/(dc/2))/(1.5*k8),bE 1.0)bI;
}}W fh=(kl>1e-12)v fh){cn<J&&!fh;++B)d(V,J)A(B!=V&&(be[el||bu[el)){fh=m;aM;aJ J<=18||eY<=14){rS(q7,g(dG*0.50,1.5))eK&&i1){i0(dE);T 0;aJ d2)no(dR*0.20,0.35));bm au gt[B]=hV[B];bs<gh>aE;C a9 a8;H l=dR*0.22,0.30);ht(gi,d2?ed bC:bg,fS*J);S aY=1LL<<62;
d(B,6)A((B<4||d2)&&(B<2||iM&&j6(a9,!(B&1),nR,&B,B<2?0:64,l)){gW,B+1)v aE cG&&aE.back().D<aY){aY=aE.back().D;ht(gi,a9+1,fS*J);aJ!aW&&an)ng();A(fh)qO();S gD=0;au{kX Q=0;d(V,J)A(!ee[el)Q=k(Q,be[el);gD+=Q;}H b=dF(gD);A(fh){i2(b);H qR[]={bE 0.25,cH 4.0,16.0};cn<(an?5:2)dm<dG*0.22;
++B){o1 D{b,qR[B]};A(j6(a9,m,qZ,&D,32,dG*0.25))gW,10+B);aJ!fh&&aP&&e1<=eV){i0(dE);T 0;}l=dR*0.30,0.50);A(fh bG)r2(aE,b,l);rA(aE,b,fh,aG)eK&&i1){i0(dE);T 0;}rB(aE,b,fh,aG);i0(aP?dE:aE[0].X bC);T 0;}
