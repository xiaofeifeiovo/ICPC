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
#define bi __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bi __attribute__((noinline))
#else
#define bi
#endif
#define A int
#define B if
#define G double
#define T return
#define Z false
#define V bool
#define l true
#define c min
#define bW vector
#define z for
#define dR size
#define a max
#define o const
#define bh else
#define r auto
#define ap break
#define aW static
#define of push_back
#define ad void
#define fM continue
#define rv begin
#define oe clear
#define dS inline
#define hl long
#define bL size_t
#define gj sizeof
#define cc second
#define od emplace_back
#define m6 pair
#define m7 data
#define bP while
#define bA memcpy
#define bx swap
#define og end
#define rx empty
#define cJ int16_t
#define cr nth_element
#define eL reserve
#define rw move
#define dN sort
#define gl __builtin_ctzll
#define dU clamp
#define dH first
#define dL struct
#define eZ fabs
#define eR fill
#define fR memset
#define fY resize
#define g9 reverse
#define hD __builtin_popcountll
#define hR int8_t
#define i6 constexpr
#define jX uint8_t
#define kZ __builtin_ctz
#define X(i,n) for(int i=0;i<(n);++i)
#define aC(i,a,b) for(int i=(a);i<=(b);++i)
#define aO(i,v) for(int i:v)
#define eJ(i,n) for(int i=1;i<=(n);++i)
#define cG(i,a,b) for(int i=(a);i<(b);++i)
#define dF(v) v.begin(),v.end()
#define e3(i,a,b) for(int i=(a);i>=(b);--i)
#define dc O.gk,O.eH,O.ix
#define cs 1,bf,be);eq
#define b8 &&av()<a1
#define gU 1,bf,be);
#define cL &&av()
#define b5 bf,be,b9
#define e6 h=dn(O.gk);
#define aj O.ix
#define ij dn(O.gk)
#define b .dR()
#define dP bW<m6<A,A>>
#define w O.W[
#define j )T Z;
#define ct A D,A K
#define ec T Z;
#define ar }bi ad
#define ik ,gj(A)*(H+2));
#define a5 .oe();
#define az X(C,H)
#define ay ai[F]
#define e5 (P)((hl G)x
#define aX aH[F]
#define an .rv()
#define b7 aV[F]
#define fo es,dT,a7,b5)
#define bQ w J]
#define oI (G)bf-2.0e-6*(G)be-a9*(G)b9
#define jy !aA&&(kK>1e-12||kI>1e-9)
#define a8 [g+2]
#define df z(A C=0;C
#define eA {A N=O.er
#define jz es,dT,a7
#define rO E+=aV[D]*dE+kJ[D]*ai[D];dE+=ai
#define bS }bi V
#define b1 aE.kE(
#define bc X(F,H)
#define fA go(O.W,dc);
#define cv std::rw
#define aM {A F=
#define dg c3,bg,aG
#define aQ a6[F]
#define d4 B(aj<=x
#define at aE.gh(
#define dh ;eJ(J,H)
#define lh A es=E>K?D:E,dT=E>K?K:D-1
#define ee ;i;i&=i-1)
#define bd n,q,E
#define bT [&](A
#define bU w D]
#define af [g+1]
#define hX a1)){hm=l;e6}}
#define k0 O.gk+bf,O.eH+be,aj+b9
#define k1 G&h,G a1,dp&aE,V c7)
#define rP 1],W[D],-cs(W[K],W[K+1]
#define fB aC(J,D,K)
#define f9 bW<m6<G,A>>
#define cM hm=l;
#define cC ;}bh B(
#define dd D,K,b5)
#define im X(dA,c6)z(a2
#define gV P bf,P be,P b9
#define by .og())
#define de iy.m7()
#define bC gi&O
#define cN C].cc
#define a3 }}B(
#define aY T l;
#define hV (dA<<6)|gl
#define ae ;z(A
#define ak ap;}
#define cu .e[dA]
#define fq er[e]
#define as aW A
#define ed fO.ry()
#define in ,P&bf,P&be,P&b9)
#define aD bW<A>
#define hW O,D,K,g2,h
#define uc {n+=bl[D][W[J+1]];q+=c5[D]
#define fr s0(aI,aP
#define e9 b1 1,H
#define oJ (fS&&at 100)<72&&(d3[F]||cd[
#define aT [C]]
#define bR D-1]
#define bJ C+1]
#define il P n,P q,P E)
#define ub A D=W[J];rO[D];B(J<H)uc[W
#define e8 bW<bW<A>>
#define lf aC(F,0,H)aC(M,0,H)
#define lg ay*aV[M]-ai[M]*b7
#define fp ,gj(A)*
#define b0 ;}dS
#define fv H+1]=H
#define oN {B(E<1||E>H||(E>=D&&E<=K)
#define d8 1ULL<<
#define lm 1.0/a(1.0,(G)(cS+
#define io aO(M,dr[F])
#define gY bW<gm>&aI
#define rR d=g4[F]cu;d;d&=d-1){A M
#define gZ kG,j2,m8
#define p ;}B(
#define fE .of(F);
#define ei kF[(bL
#define oO +=b7*dE+kJ[F]*ay;dE+=ay;
#define ej V hm=Z
#define dQ K-D+1
#define eC ,cs(W
#define oP aO(M,(cp?cg[F]:cW[F]))
#define cP .rx()
#define c0 hl G
#define fw =nullptr
#define ek X(C,J)
#define bD :0.0
#define oQ S.W.m7(),S.n,S.q,S.E
#define hZ cF,dq,aJ
#define oR ((!at 2)&&d3[F])||!cd
#define k4 array<A,g+2
#define ip aF);B(!aF
#define lk B(aN)ce=dn(dO)
#define di F][M]
#define oK O,h,c(a1,av()+(a1-av())
#define k3 w J+1]
#define ud -cs(W[E],W[E+1],-gU
#define ue P dE=gu,E=0,n=0,q=0
#define cO b8;++
#define eB C][Q]
#define fu hn[F]
#define ef hn[M]
#define ll aO(e,cg[W[J]])
#define cZ J-1]
#define d7 m[1]
#define gX X(C,v)
#define aa [C])
#define dj w K]
#define oL fR(g2+D,0,gj(char)*
#define cD ;B(E
#define dk gn[J]
#define oM =-e;mA=a(mA,eZ(e))
#define rQ ;bP(E>='0'&&E<='9'){
#define bz ;}bh
#define ca }}bh
#define eg C][E]
#define eh G h,G
#define fD .ho(F);
#define hY V aF;kH(
#define li [F]>0.0f&&!mC
#define lj ,dB,cR)
#define d5 c(eI
#define k2 W+D,W+K+1
#define gW b5)&&O
#define fs D][K]
#define d6 o r&
#define fC =-1e30
#define ft g4[F]
#define fH aH[M]
#define k6 aC(C,0,H)
#define a4 .of(
#define rY ){char E=f4();bP(E&&E<=' ')E=f4()
#define oV aE.kM()*a(1e-4,kI*
#define lq z(A Q=0;Q<c
#define fI cL<cb
#define cE [Q]]
#define fJ .cU(F)
#define eF m[0]
#define lr aP[0]=aP[fv;
#define bV av()+
#define cQ bW<G>
#define ir C]=0.5*(
#define bE 0.0,
#define uf (c4[C]+j4)-ok[F];j4+=ay;j5+=b7;
#define rZ aO(M,(cp?cg[bX]:cW[bX]))--f2[M
#define eG W[J]
#define ep O.gk
#define dm O.er
#define g0 g3[C]
#define k7 (G)j3[F]
#define ls a7=E>K?E:K
#define oW 0,gj(V)*(H+2))
#define bK c(H,
#define c1 [&](
#define em .rz();
#define rU ;G ao;P aK;A cX;B(s7(bn,ao,aK,cX)
#define rV eF>d7){bx(eF,d7);bx(aR[0],aR[1
#define gd eK*0.5
#define rW a(0LL,mD(F,f)-kL[F])+a(0LL,mD
#define rX bM&fQ,A ea)o{a2 D=0;X(C,ea)D|=
#define fy o A*W
#define ge X(M,H)
#define fz oh(ce,
#define dl ,V aA
#define d9 {A D
#define k5 aC(J,f,k)
#define ln aO(e,cg[F])
#define oT ,P&cw,P&gq,P&cY
#define lo ;V aF;B(!kH
#define y ;B(!
#define fF .m7()
#define eD m[2]
#define fG S.cT
#define eE S.cf
#define lp .gs(fu,c6);
#define iq X(C,iz)
#define gf et[C]
#define en }z(A
#define eo D,K)
#define oU {G bY=sqrt(f*k);
#define rS z(A q=fb.jU;q>=0;q=bg[q].aR)
#define rT fG[E]-fG[K]);eq(W[bR,W[K+1
#define ha cL<fN)
#define oS ;P n=0,q=0,E=0
#define hb Y=0;Y<
#define ga (A F,A
#define fx ;bh B(
#define gb ,c8,cb
#define el O.fq
#define gc eL(H)
#define kC bq=0;bq<
#define ug D?D:D-1,a7=E>D?E:D;P b5;gr
#define rk B(aF(F,M)){G e=i9(F,M,kp);
#define oZ ;B(M>ao){ao=M;
#define m0 <=x)go(O.W
#define m1 -2.0e-6*(G)
#define iu 1;m9=l
#define m2 ((bL)aB*aB
#define iv A dD=c(
#define rl &&!ah;++E)ah=hp(D+1,N-1,E)
#define kD s4,s3,s2
#define uh kq);aO(F,Y)j3[F]=cH++;T;}
#define rm dv)B(s6(O,D,E,aA)){ah=dM=
#define rn ;B(m>=N&&m<D)ah=hp(N,m,D)
#define oa B(cS+ep>0&&h*oI<=1e-13
#define fK ct,A E
#define gg T hm;bS
#define ro *expl(-(c0)E/(c0)x)*expl(-2.0e-6L*(c0
#define iw ,aE,c7))cM
#define rp a5 bc d9=t?e:F,K=t?F:e y eb[fs
#define ob ,W[E+1]eC[D-rP,ud
#define oc ue dh{ub[J+1]];}
#define rq z(bL mB=0;mB<m b;++mB)aM m[mB];
#define m3 aw(bQ,k3,h)
#define rr aC(J,K+1,E)B(J-jT<aH[eG]j fB
#define ra oj<=oi)f=dU(f,a(0,oj),bK oi));
#define rb .cU(bQ)?gF[hA++]:mF[hB++])=bQ
#define lv az aM gt[C];
#define lw (dC an,dC an+
#define lx ){hq=l;ak B
#define rc {fP[dC[cN]=O;s5[b2++]=dC[cN;
#define rd aL a5 cG(J,D,D+v)aL.od(J,J);
#define is bC,o dP&
#define g1 an+dD
#define ly ||av()>=a1 j
#define lz aP[m++]=bQ
#define hi ,O.W ik
#define k9 lj)aY B(
#define re cR&&du>a9*1.15&&aj<e5*0.995L)&&
#define rf ){r Y=bB;dN(Y fF,Y fF+Y b,uh
#define kA ae D=1;D
#define rg eA[f1[i]aT;V ah=Z;B(N>D+1)
#define rh A es=E>D?D:E,dT=E>ug(O,fo;
#define ri =0 rQ M=M*10+(E-'0');E=f4()
#define br ,G a1
#define it ;B(aN&&
#define kB [F]a4 M)
#define oY aO(M,cg[F])B(
#define a0 )fM;
#define c2 (G)(
#define rj i8[C]=ay*(bm[C]+j5)-b7*uf
#define oX ;cr(bb an,bb an+
#define lt gi O;O.cq(
#define hc B(av()
#define lu aC(N,S,q)
#define k8 X(Y,v)
#define hd b2[J]
#define he aV[M]
#define hf ai[M]
#define hg b);B
#define hh gp[C]
#define au .od(
#define rs im rR=hV(d)y ft.ah(ef,c6))
#define rt (i1>0&&mE>0)?jG[at mE)]:e9
#define ru ,W,bd,a1))ap cD<=x){fc(W);
#define hj s1[E]
#define fL a6[M]
#define m4 B(hp(f,k,
#define hk fp H);
#define m5 g5[F]:d==
namespace tk{using namespace std;using P=hl hl;using a2=unsigned hl hl;using ty=uint32_t;using kT=int32_t;using mG=chrono::steady_clock;i6 A g=500,sO=8,mI=64;mG::time_point pQ;i6 G eI=(G)TIME_LIMIT_SEC;dS G av(){T chrono::duration<G>(mG::now()-pQ).count();
}dL sM{aW i6 bL pT=1<<20;char K[pT];bL C=0,f0=0;dS char f4(){B(C>=f0){f0=fread(K,1,pT,stdin);C=0 y f0)T 0;}T K[C++]b0 P ry(rY;P M ri;}T M b0 kT nz(rY;kT M=0,bu=0;A t ri p E=='.'){E=f4()rQ B(t<3){bu=bu*10+(E-'0');++t;}E=f4();}}bP(t<3){bu*=10;++t;}T M*1000+bu;
}};dL dp{a2 S[4];explicit dp(a2 th=0x9e3779b97f4a7c15ULL){r gC=[](a2&i){a2 co=(i+=0x9e3779b97f4a7c15ULL);co=(co^(co>>30))*0xbf58476d1ce4e5b9ULL;co=(co^(co>>27))*0x94d049bb133111ebULL;T co^(co>>31);};X(C,4)S[C]=gC(th);}aW dS a2 r7(a2 i,A J){T(i<<J)|(i>>(64-J))b0 a2 lA(){
o a2 aU=r7(S[1]*5,7)*9,Y=S[1]<<17;S[2]^=S[0];S[3]^=S[1];S[1]^=S[2];S[0]^=S[3];S[2]^=Y;S[3]=r7(S[3],45);T aU b0 A gh(A f0){T(A)(((ty)lA()*(a2)f0)>>32)b0 A kE(A f,A k){T f+gh(k-f+1)b0 G kM(){T(lA()>>11)*(1.0/9007199254740992.0)b0 G r6(){G F=kM();T log(F<1e-18?1e-18:F)b0 A ps(A b2){
A aU=gh(100);B(aU<25)T gh(b2<3?b2:3);B(aU<60)T gh(b2<12?b2:12);B(aU<85)T gh(b2<30?b2:30);T gh(b2);}};dL bM{a2 e[sO];dS ad rz(){fR(e,0,gj(e))b0 ad ho(A C){e[C>>6]|=d8(C&63)b0 ad pB(A C){e[C>>6]&=~(d8(C&63))b0 V cU(A C)o{T(e[C>>6]>>(C&63))&1ULL b0 ad gs(o bM&fQ,A ea){
X(C,ea)e[C]|=fQ.e[C]b0 V ah(o rX e[C]&fQ.e[C];T D!=0 b0 V ds(o rX e[C]&~fQ.e[C];T D==0 b0 A ui(A ea)o{A E=0;X(C,ea)E+=hD(e aa;T E;}};A H,kX,c6;P gu,x,ol,jv,iH,l1=0,ex=0,cS=0,mL=0;G a9=bE eT=0.0;dS G ma(){T(1.0+eT)*a9;}kT pS af,bl af af;cJ c5 af af;P ai af,aV af,kJ af,ok[g];
A oC[g],oD[g],aH[g],a6[g];dP oE;bM hn[g],g4[g];V eb[g][g],dJ[g],la a8;aD cg[g],cW[g],f8,jG;dP nO;A bk[g],g5[g],j3[g],gL[g],gt[g];G jm[g];V cz=Z;P kz af,l0 af;float gw[g][g];a2 kr[g],nR[g];G f6=bE kK=bE kI=0.0;V cI=Z,mQ=Z,bO=Z,iU=Z,kS=Z,eP=Z,aZ=Z,jp=Z;A eu=0,fV=0,i1=0;
A cd[g],d3[g];A f1[g][mI],dy[g][mI];V aN=Z;k4>iy;P dO=-1,n7=0,eN=numeric_limits<P>::a();c0 cj=-1.0L;G pk fC;A kl=0,kj=0,kk=0,ki=0;bi c0 ew(il{B(mL==0)T 100.0L ro)q);B(cS+n<=0)T 0.0L;T 100.0L*((c0)(cS+n)/(c0)mL)ro)q)b0 G hv(il{P h1=cS+n;T(h1>0?log((G)h1):-30.0)-a9*(G)E m1 q;
bS hG(P ml,P oq,P c9,P hN,P op,P nH){c0 eV=ew(ml,oq,c9),jj=ew(hN,op,nH);B(eV>jj+1e-18L)aY B(eV+1e-18L<jj j B(ml!=hN)T ml>hN;B(c9!=nH)T c9<nH;T oq<op;bS n9(il{T E<=x&&(!aN||hG(bd,dO,n7,eN))b0 G dn(P n){T lm n))b0 G aw ga M,G dW){
T dW*bl[di-2.0e-6*c5[di b0 V mN(P c3,P bg,P aG,P cF,P dq,P aJ dl){T aA?(aG<aJ):(aG<=x&&(aJ>x||hG(dg,hZ)));bS kH(fy oT,V&jg){as rC[g],da[g],O=0;++O;jg=l dh d9=eG;B(D<0||D>=H||rC[D]==O){jg=Z;ec}rC[D]=O;da[D]=J;B(J<oC[D]||J>oD[D])jg=Z;}z(r[F,M]:oE)B(da[F]>=da[M])jg=Z;
oc}cw=n;gq=q;cY=E;T jg&&E<=x;ar rN(fy,il{B(!n9(bd))T;P kD lo(W,kD,aF)||!n9(kD))T;aN=l;iy[0]=iy[fv;bA(&iy[1],&W[1]hk dO=s4;n7=s3;eN=s2;cj=ew(kD);pk=hv(kD)b0 ad go(fy,il{B(E>x)T y aN||cj<=0.0L||hv(bd)>=pk-1e-6)rN(W,bd);bS fc(fy){P bd lo(W,bd,aF)j V dM=n9(bd);
B(dM)rN(W,bd);T dM b0 V kq(ct){P dZ=ai[D]*aV[K],aU=ai[K]*aV[D];B(dZ!=aU)T dZ<aU;T aV[D]!=aV[K]?aV[D]>aV[K]:D<K;ar nE(o e8&dr,V&aF){aF=l;aD mP(H,0);bc io++mP[M];f8 a5 aD m;m.gc;bc B(!mP[F])m fE rq f8 fE io B(!--mP[M])m a4 M)p(A)f8 b!=H){aF=Z;T;}bc{fu em ft em}
aO(F,f8)io{ef fD ef lp}e3(C,H-1,0)aM f8[C];io{ft.ho(M);ft.gs(g4[M],c6);}}ar ta(){bc{cg[F]a5 cW[F]a5 dJ[F]=(aX==aQ);}fR(la,oW;cI=Z;i1=0;bc{B(dJ[F]){++i1;B(aX>=1&&aX<=H)la[aX]=l;}rs{cg kB;cW[M]fE cI=l;}}}kS=(i1>0);eP=(i1>=a(8,H/20));jG a5 nO a5 z(A J=1;J<=H;
){B(la[J]){++J;fM;}A S=J;bP(J<=H&&!la[J]){jG a4 J);++J;}nO au S,J-1);}bc ge eb[di=(F==M||fu.cU(M)||aX+1>fL||aQ+1<fH||(ft.cU(M)&&ft.ah(ef,c6)));fR(gL,0 hk aO(F,f8)oY gL[M]<gL[F]+1)gL[M]=gL[F]+1;ar mZ(){ex=l1;bc{P j2=0;im rR=hV(d);B(g5[M]<g5[F])j2+=lg;}ok[F]=j2;
ex+=j2;}ar pt(V tB br){e8 dr(H);bc dr[F]=cg[F]ae kC 16&&(bq==0||av()<a1);++bq){V aF=l;nE(dr,ip)ap;V m9=Z;aO(F,f8)io B(fH<aX+1){fH=aX+iu;}e3(C,H-1,0)aM f8[C];io B(aQ>fL-1){aQ=fL-iu;}}as b2 a8;X(t,2)ge{A ck=H+1,bH=0;o bM&aq=t?g4[M]:ef;o A*nv=t?a6:aH;im d=aq cu;
d;d&=d-1){A J=nv[hV(d)];++hd;ck=c(ck,J);bH=a(bH,J)p bH>=ck){B(!t){A s=0;aC(J,ck,bH)B(hd){s=a(s,J-1)+hd;hd=0 p fH<s+1){fH=s+iu;ca{A s=H+1;e3(J,bH,ck)B(hd){s=c(s,J+1)-hd;hd=0 p fL>s-1){fL=s-iu;}}}}as bw a8 a8;eJ(D,H+1)fR(bw[D],0 ik az++bw[aH aT[a6 aT;
e3(D,H,1)eJ(K,H)bw[fs+=bw[D+1][K]+bw[D][K-1]-bw[D+1][K-1];eJ(D,H)aC(K,D,H){A fO=bw[fs;B(fO==dQ&&fO<H&&(bw[1][K]-bw[1][bR>fO||bw[D][H]-bw[K+1][H]>fO))X(Q,H)B(aH[Q]<D||a6[Q]>K){B(aH[Q]>=D&&aH[Q]<=K){aH[Q]=K+iu p a6[Q]>=D&&a6[Q]<=K){a6[Q]=D-iu;}}}V hE=Z;
bc ge B(F!=M&&aQ<=fH&&!ef fJ){dr kB;ef fD ef lp hE=l p!hE){P px=ol;bc cG(M,F+1,H)px+=ef fJ?ay*he:(fu.cU(M)?hf*b7:c(ay*he,hf*b7));P bj=x-px;B(bj>=0){bc cG(M,F+1,H){B(ef fJ||fu.cU(M)a0 P t=lg;B(t>bj){dr[M]fE hE=l cC-t>bj){dr kB;hE=l;a3!hE&&(tB||bj<=x/200)&&bj<x/5+1){
z(A F=0;F<H cO F){bM ch=fu;ch fD ge{B(F==M||ef fJ||fu.cU(M)a0 bM om=g4[M];om.ho(M);P fl=0;V ax=Z ae dA=0;dA<c6&&!ax;++dA)z(a2 gT=ch cu;gT&&!ax;gT&=gT-1)d9=hV(gT);X(lG,c6)z(a2 lK=om.e[lG]&~g4[D].e[lG]&~hn[D].e[lG];lK;lK&=lK-1){A K=(lG<<6)|gl(lK);P t=ai[D]*aV[K]-ai[K]*aV[D];
B(t>0&&(fl+=t)>bj){ax=l;ak a3 ax){dr[M]fE hE=l;}}}}a3 hE){m9=l;nE(dr,ip)ap;bc dr[F]a5 bc rs dr kB;a3!m9)ak V aF=l;nE(dr,aF);ta();ar sG(){as b3[g],f5[g];B(cI){az{f5[C]=j3[C];b3[j3 aT=C;ca{az{b3[C]=bk[C];f5[C]=g5[C];}}kz[0]=l0[0]=0;az aM b3[C];kz[bJ=kz[C]+ay;
l0[bJ=l0[C]+b7;}r mD=bT F,A J)->P{T b7*kz[J]+ay*(iH-l0[J]);};aW P kL[g];bc kL[F]=mD(F,f5[F]);bc{gw[F][F]=0.0f;ge B(F!=M){A oj=a(aX,fH-1)-1,oi=c(aQ,fL-1)-1;P jL y cI){P sz=ay+hf,eW=b7+he;A f=0,k=H;bP(f<k){A bY=(f+k)>>1;A i=b3[bY];B(sz*aV[i]<=eW*ai[i])k=bY;
bh f=bY+1 p ra jL=rW(M,f)-kL[M])bz{A dz[3]={f5[F],f5[M],(f5[F]+f5[M])>>1};jL=1LL<<62;aO(f,dz){B(ra P t=rW(M,f)-kL[M]);B(t<jL)jL=t;}}gw[di=(float)(c2 jL+a(0LL,lg)/2)*a9);}}}dL pM{dL eH{A iG,td;P eO;};bW<bW<eH>>n;aD ez,bq,m;explicit pM(A f0):n(f0),ez(f0),bq(f0){
m.eL(f0);}ad mv ga M,P E){n[F]a4{M,(A)n[M]b,E});n[M]a4{F,(A)n[F]b-1,0});bS s8(A S,A Y){eR(dF(ez),-1);m a5 ez[S]=0;m a4 S);rq z(r&q:n[F])B(q.eO>0&&ez[q.iG]<0){ez[q.iG]=ez[F]+1;m a4 q.iG);}}T ez[Y]>=0;}bi P pJ ga Y,P bu){B(F==Y||!bu)T bu ae&C=bq[F];C<(A)n[F]b;
++C){r&q=n[F][C];B(q.eO>0&&ez[q.iG]==ez[F]+1)B(P N=pJ(q.iG,Y,c(bu,q.eO))){q.eO-=N;n[q.iG][q.td].eO+=N;T N;}}T 0;}bi P tK(A S,A Y){P bu=0;bP(s8(S,Y)){eR(dF(bq),0);bP(P N=pJ(S,Y,1LL<<60))bu+=N;}T bu;}};bi ad nk(o aD&bB,aD&gS,A&cH br){A J=(A)bB b y J)T;
B(J==1||av()>a1 rf P lO=0,pu=0;ek{gS[bB aT=C;lO+=ai[bB aT;pu+=aV[bB aT;}aD gQ,nc;{pM t(J+2);A gG=J,hC=J+1;P eW=0;ek aM bB[C];P D=b7*lO-ay*pu;B(D>0){t.mv(gG,C,D);eW+=D cC D<0)t.mv(C,hC,-D);oY gS[M]>=0)t.mv(gS[M],C,10000000000000000LL);}P sp=t.tK(gG,hC);
B(eW-sp>0)ek(t.ez[C]>=0?gQ:nc)a4 bB aa;}aO(F,bB)gS[F]=-1;B(gQ cP||nc cP rf nk(gQ,gS,cH,a1);nk(nc,gS,cH,a1);ar pC(G a1){A cH=0;aD gS(H,-1),fe(H);iota(dF(fe),0);nk(fe,gS,cH,a1);bS tE(A tT,V cp,o bM&d1,o A*t8){as f2[g],ci[g];A eM=0;az B(!d1 .cU(C)){f2[C]=t8[C]y f2 aa ci[eM++]=C;
en J=tT;cp?(J<=H):(J>=1);J+=cp?1:-1){A aK=-1,ao=cp?(H+1):0;X(C,eM)aM ci[C];B(cp?(aX<=J&&aQ<ao):(aQ>=J&&aX>ao)){ao=cp?aQ:aX;aK=C;a3 aK<0||(cp?(ao<J):(ao>J))j A F=ci[aK];ci[aK]=ci[--eM];oP B(!d1 .cU(M)&&!--f2[M])ci[eM++]=M;}aY}using sJ=G(*)(A,A,A,ad*);
bi V jM(A*W,V cp,sJ tL,ad*dE,A nw=48 br=1e9){bM d1;d1 em as f2[g];bc f2[F]=(A)(cp?cW[F]b:cg[F]b);W[0]=W[fv;f9 a7;a7 .gc;V rF=bO||iU;X(dv,H){A J=cp?(dv+1):(H-dv),e1=-1,tb=cp?W[cZ:W[J+1];a7 a5 bc B(!d1 fJ&&!f2[F]&&(cp?aX<=J:aQ>=J)){a7 au-tL(F,tb,J,dE),F);
B(e1<0||(cp?(aQ<a6[e1]||(aQ==a6[e1]&&kq(F,e1))):(aX>aH[e1]||(aX==aH[e1]&&kq(e1,F)))))e1=F p e1<0 j A bX=-1;B(nw>0&&(A)a7 b>1){B(rF){r sU=min_element(dF(a7));bX=sU->cc;d1 .ho(bX);rZ]bz{dN(dF(a7));A p8=0;z(r[tn,F]:a7){(ad)tn;B(F==e1){bX=F;ak B((p8&3)==0 cL>a1){
nw=0;ak B(p8++>=nw)ap;d1 fD oP--f2[M];B(tE(J+(cp?1:-1),cp,d1,f2)){bX=F;ak oP++f2[M];d1 .pB(F);}a3 bX<0||(bX==e1&&!rF)){bX=e1;d1 .ho(bX);rZ];}eG=bX;}aY bS jA(A cH,A aG,o cQ&jK,aD&h3 br=1e9,cQ*cA fw,cQ*e0 fw){B(cH<=0||aG<cH j G ck=1e30,bH fC;z(G i:jK)B(i<1e16){
B(i<ck)ck=i;B(i>bH)bH=i p ck>bH j G nm=a(1e-12,bH-ck);i6 P mJ=10000000000LL;i6 P mH=100000000000000LL;i6 P pR=1LL<<60;bW<P>D((bL)cH*aG);z(bL C=0;C<jK b;++C)D[C]=(jK[C]>=1e16)?mH:(P)llround((jK[C]-ck)/nm*(G)mJ);bW<P>F(cH+1,0),M(aG+1,0),iQ(aG+1);aD N(aG+1,0),qr(aG+1,0);
bW<char>d1(aG+1);eJ(C,cH){B((C&31)==0 cL>a1 j N[0]=C;A fT=0;eR(dF(iQ),pR);eR(dF(d1),0);do{d1[fT]=1;A qg=N[fT],iM=0;P jR=pR,ua=F[qg];o P*ku=&D[(bL)(qg-1)*aG];eJ(Q,aG)B(!d1[Q]){P s=ku[Q-1]-ua-M[Q];B(s<iQ[Q]){iQ[Q]=s;qr[Q]=fT p iQ[Q]<jR){jR=iQ[Q];iM=Q;a3!iM j aC(Q,0,aG){
B(d1[Q]){F[N cE+=jR;M[Q]-=jR bz iQ[Q]-=jR;}fT=iM;}bP(N[fT]);do{A iM=qr[fT];N[fT]=N[iM];fT=iM;}bP(fT);}h3 .assign(cH,-1);eJ(Q,aG)B(N[Q]>=1&&N[Q]<=cH)h3[N[Q]-1]=Q-1;X(C,cH)B(h3[C]<0||jK[(bL)C*aG+h3 aT>=1e16 j B(cA){cA->fY(cH);X(C,cH)(*cA)[C]=ck+(G)F[bJ/(G)mJ*nm p e0){
e0->fY(aG);X(Q,aG)(*e0)[Q]=(G)M[Q+1]/(G)mJ*nm;}aY ar ig(G h){P sC=a(ex,aN?eN:ex);G nJ=(G)sC*a9;G pD=(nJ>0.65)?c(3.5,0.85*sqrt(1.0+a(eT,nJ>0.85?6.0 bD))):((nJ>0.10)?0.35:0.02);A d0=c(H-1,40),hT=c(H-1,24);f9 dC;dC.gc;cQ bb;bb.gc;as fP[g],O=0;G rK=0;A mY=0;X(t9,2){
V g6=(t9==0);bc{++O;A b2=0;dC a5 bb a5 ge d9=g6?F:M,K=g6?M:F;B(D==K||eb[fs a0 G e=aw(D,K,h)-pD*gw[fs;dC au-e,M);B(g6)bb a4 e)p g6&&!bb cP){bL bY=bb b/2 oX bY,bb by;rK+=*max_element(bb an+bY,bb by-bb[bY];++mY;}A*s5=g6?f1[F]:dy[F];A iF=c(d0,(A)dC hg(iF>0){cr lw iF,dC by;
dN lw iF);X(C,iF)rc a3 hT>0&&(A)dC b>iF&&pD>0.01){z(r&pw:dC){A M=pw.cc,D=g6?F:M,K=g6?M:F;pw.dH=-(aw(D,K,h));}A gR=c((A)dC b,iF+hT);cr lw gR,dC by;dN lw gR);df<gR&&b2<mI;++C)B(fP[dC[cN]!=O)rc}}(g6?cd[F]:d3[F])=b2;a3 mY>0)kI=rK/mY;}dL gi{A W a8,er af;
P cf a8,cT a8,jl a8,jk a8,iY a8,iX a8;P gk=0,eH=0,ix=0;V ks=Z;bi ad cq(o A*D){W[0]=W[fv;bA(W+1,D+1 hk sd();ar sd(){cf[0]=cT[0]=jl[0]=jk[0]=iY[0]=iY[1]=iX[0]=iX[1]=0;oc}gk=n;eH=q;ix=E;na(1);ar na(A f){aC(J,a(1,f),H)d9=eG;er[D]=J;P o9=ai[D],lW=aV[D];jl[J]=jl[cZ+o9*cT[cZ;
jk[J]=jk[cZ+o9*lW;cf[J]=cf[cZ+o9;cT[J]=cT[cZ+lW;B(J>1){A N=W[cZ;iY[J]=iY[cZ+bl[D][N]-bl[N][D];iX[J]=iX[cZ+c5[D][N]-c5[N][D];}}ks=Z b0 ad kN(){B(ks)na(1);ar se(A f,A k){B(f6>0.35){na(f);T;en J=a(1,f),q=bK k);J<=q;++J)d9=eG;er[D]=J;cf[J]=cf[cZ+ai[D];cT[J]=cT[cZ+aV[D];
}ks=l b0 ad kt(ct in o{B(!ks){bf=iY[K]-iY[D];be=iX[K]-iX[D];b9=2*(jl[K]-jl[bR)+(jk[K]-jk[bR)-(cT[bR+cT[K])*(cf[K]-cf[bR);T;}bf=be=0;P cY=0,aG=0,eX=0,jq=0;fB aM eG,M=W[D+K-J];cY+=eX*b7;eX+=ay;aG+=jq*he;jq+=hf;B(J<K){A e=W[J+1];bf+=bl[e][F]-bl[F][e];be+=c5[e][F]-c5[F][e];
}}b9=aG-cY b0 V nI(ct)o aM W[D],M=W[K];B(K<aX||K>aQ||D<fH||D>fL j ln B(fq<=K j aO(e,cW[M])B(fq>=D j aY bS hJ(fK)o{A jT=dQ,sk=E-K;fB B(J+sk>a6[eG]j rr ll{A qy=fq;B(qy>K&&qy<=E j}aY bS kg(ct)o{fB{A fW=D+K-J;B(fW<aH[eG]||fW>a6[eG]j}fB ll B(fq<=K j aY bS sE(fK)o{
A jT=dQ,qD=E>K?E-jT+1:E;X(Y,jT)aM W[K-Y];B(qD+Y<aX||qD+Y>aQ j}B(E>K){rr ll B(fq<=E j}bh{cG(J,E,D)B(J+jT>a6[eG]j fB{ll B(fq<=K j aO(e,cW[W[J]])B(fq>=E&&fq<D j}}aY}dS ad fk(gV,A f,A k){gk+=bf;eH+=be;ix+=b9;se(f,k);ar n4(ct,gV){bx(W[D],W[K]);fk(b5,eo;ar gH(fK,gV){
rotate(k2,W+E+1);fk(b5,D,E);ar pZ(ct,gV){g9(k2);fk(b5,eo;ar sS(fK,gV){g9(k2)cD>K)rotate(k2,W+E+1);bh rotate(W+E,k2);fk(b5,c(D,E),a(K,E));}};dS ad eq ga M,A aL,P&bf,P&be){bf+=aL*bl[di;be+=aL*c5[di b0 ad mf(o gi&S,ct in{fy=S.W;A F=W[D],M=W[K];
b9=(hf-ay)*(fG[K-1]-fG[D])+(b7-he)*(eE[K-1]-eE[D])+hf*b7-ay*he;bf=be=0;eq(W[bR,M,cs(F,W[K+1]eC[bR,F,-cs(M,W[K+1],-gU B(D+1==K){eq(M,F,cs(F,M,-gU}bh{eq(M,W[D+1]eC[K-1],F,cs(F,W[D+1],-cs(W[K-1],M,-gU}}dS ad gr(o gi&S,fK in{fy=S.W;bf=be=0;
b9=(eE[E]-eE[K])*(fG[K]-fG[bR)-(eE[K]-eE[bR)*(rT]eC[E],W[D]eC[K]ob}dS ad qM(o gi&S,ct in{S.kt(dd;eq(S.W[bR,S.W[K],cs(S.W[D],S.W[K+1],cs(S.W[bR,S.W[D],-cs(S.W[K],S.W[K+1],-gU}dS ad tJ(o gi&S,fK in{S.kt(dd;fy=S.W;P qG=eE[K]-eE[bR,po=fG[K]-fG[bR cD>K){
b9+=(eE[E]-eE[K])*po-qG*(rT]eC[E],W[K]eC[D]ob}bh{b9+=qG*(fG[bR-fG[E-1])-(eE[bR-eE[E-1])*po;eq(W[E-1],W[K]eC[D],W[E]eC[bR,W[K+1]eC[E-1],W[E],-cs(W[D-rP,-gU}}aW G ng af af,n2 af,n1 af;aW float pL af af;aW V n0=Z,pY=Z;bi ad sA(eh fh,G kp=bE A kb=0 br=1e9,V fj=Z){
aW G g3 af,c9 af,h2 af,cy af,kv af,kn af;k6 g0=c9[C]=h2[C]=cy[C]=-1e18;r i9=bT F,A M,G st){T(F==H||M==H)?0.0:(h*bl[di-fh*c5[di-st*gw[di);};r aF=bT F,A M){T F==H?(M<H&&fH<=1):(M==H?(F<H&&aQ>=H):!eb[di);};lf rk g3[F]=a(g3[F],e);cy[M]=a(cy[M],e);}k6{B(g0<-1e17)g0=0.0;
B(cy[C]<-1e17)cy[C]=0.0;}lf rk c9[M]=a(c9[M],e-g3[F]);h2[F]=a(h2[F],e-cy[M]);}k6{kv[ir g0+(h2[C]<-1e17?0.0:h2 aa);kn[ir(c9[C]<-1e17?0.0:c9 aa+cy aa p kb==1&&H>=6 b8){n0=Z;A aB=H+1;cQ iO m2,1e18),eS m2,1e18),mc,md,hs,ht;aD h3;lf B(aF(F,M)){G E=-i9(F,M,kp);
iO[(bL)F*aB+M]=eS[(bL)M*aB+F]=E p jA(aB,aB,iO,h3,a1,&mc,&md)&&jA(aB,aB,eS,h3,a1,&hs,&ht)){V rA=l;X(C,aB)B(a({eZ(mc aa,eZ(md aa,eZ(hs aa,eZ(ht aa})>1e6){rA=Z;ak B(rA){n0=l;pY=fj;k6{n2[C]=-0.5*(mc[C]+ht aa;n1[C]=-0.5*(md[C]+hs aa;}}a3 kb>0&&n0){V rM=(fj!=pY);
k6{kv[ir kv[C]+(rM?n1[C]:n2 aa);kn[ir kn[C]+(rM?n2[C]:n1 aa);}}lf{G e=i9(F,M,0.0)-kv[F]-kn[M];ng[di=e;pL[M][F]=(float)e;}}aW aD iA[g],iB[g],kx[g],ni[g];aW float iC[g],iD[g];dS V mC(o aD&M,o bM&K){aO(i,M)B(K.cU(i))aY ec bS sB(eh fh){A a7=0;cQ bb;aD bF;bb.gc;
bF.gc;X(e,H){iA[e]a5 iB[e]a5 kx[e]a5 ni[e]a5 iC[e]=iD[e]=0.0f;}X(e,H){V ac=Z;X(t,2){B(t?a6[e]>=H:aH[e]<=1 a0 bb rp)bb a4 h*bl[fs-fh*c5[fs);}A eU=(A)bb b;B(eU<12 a0 A qh=eU/2,kU=(4*eU)/5 oX kU,bb by;G nU=bb[kU],bH=*max_element(bb an+kU,bb by oX qh,bb an+kU);
G qz=bb[qh],np=bH-nU;B(np<=1e-6||np<=2.1*a(1e-9,nU-qz)a0 G ts=nU+0.15*np;bF rp&&h*bl[fs-fh*c5[fs>=ts)bF a4 F)p!bF cP&&(A)bF b<=c(16,eU/5)){(t?iB[e]:iA[e])=bF;(t?iD[e]:iC[e])=(float)(0.95*(bH-qz));ac=l;a3 ac)++a7 p a7<a(8,H/4)j X(e,H){aO(F,iA[e])kx[F]a4 e);
aO(M,iB[e])ni[M]a4 e);}aY ar p3(){P dE=gu,a7=0;lv a7 oO}as ag[g],dx[g];aW G c4[g],bm[g];A cK=0;lv ag[cK]=dx[cK]=C;c4[cK]=(G)ay;bm[cK]=(G)b7;++cK;bP(cK>=2&&c4[cK-2]*bm[cK-1]>c4[cK-1]*bm[cK-2]){dx[cK-2]=dx[cK-1];c4[cK-2]+=c4[cK-1];bm[cK-2]+=bm[cK-1];--cK;}}
V pK=Z;X(Y,cK){G ld=bm[Y]>0.0?c4[Y]/bm[Y]bD;aC(C,ag[Y],dx[Y])aM gt[C];jm[F]=bm[Y]>0.0?ld*(G)b7:(G)ay;B(eZ(jm[F]-(G)ay)>1e-6*a(1.0,(G)ay))pK=l;}}cz=pK&&(a7>ex+a(1LL,x/25));ar mj(){az{A sv=H+1-a6[C],cH=H+1-aH[C];aH[C]=sv;a6[C]=cH;bx(hn[C],g4 aa;bx(cW[C],cg aa;
bx(ai[C],aV aa;}az cG(Q,C+1,H){bx(bl[eB,bl[Q]aa;bx(c5[eB,c5[Q]aa;bx(eb[eB,eb[Q]aa;bx(gw[eB,gw[Q]aa;}g9(bk,bk+H);az g5[bk aT=C;mZ();g9(gt,gt+H);B(cI&&aZ)p3();}dL pU{A aB=0,O=0,b2=0;bW<a2>j9;aD jB,hz;dS A qf(a2 J)o{T(A)(((J^(J>>30))*0xbf58476d1ce4e5b9ULL)&(aB-1));
}ad pX(A S){aB=S;j9 .assign(aB,0);jB.assign(aB,0);hz.assign(aB,0);O=1;}ad cq(A eO){A S=1;bP(S<eO)S<<=1;pX(S);b2=0;}ad oe(){++O;b2=0;}ad tN(){r aF=cv(j9);r t2=cv(jB),lO=cv(hz);A t1=aB,t0=O;pX(aB<<1);X(C,t1)B(lO[C]==t0){A N=qf(aF aa;bP(hz[N]==1)N=(N+1)&(aB-1);
hz[N]=1;j9[N]=aF[C];jB[N]=t2[C];}}A mn(a2 gP,A sw){B(b2*2+4>=aB)tN();A N=qf(gP);bP(hz[N]==O){B(j9[N]==gP)T jB[N];N=(N+1)&(aB-1);}hz[N]=O;j9[N]=gP;jB[N]=sw;++b2;T-1;}};bi V qV(eh fh,G cl,A bZ,V hy,A*oB oT br,V*gE fw,G kp=bE A kb=0,V fj=Z,G*pg fw){B(gE)*gE=Z;
dL sK{V K;~sK(){B(K)mj();}}kG{fj};B(fj)mj();e8 gn(H+2),jJ,jI;A gT=0 dh{az aM bk[C];B(aX<=J&&aQ>=J)dk fE}gT=a(gT,(A)dk b);}V d2=(gT>64);V h7=hy&&sB(h,fh);sA(h,fh,kp,h7?0:kb,a1,fj);G tq=av();V iT=d2||h7;V iJ=hy&&aZ&&cz;V tz=hy&&aZ&&(x>=ex);P sq=(x-ex)+(iJ?x/30:0);
aW bM gy a8,mM a8;aW V o6 a8;as rE[g],o1[g],jb=0;aW aD nK af;bM mx;mx em B(iT){fR(gy,0,gj(bM)*(H+2));fR(mM,0,gj(bM)*(H+2));fR(o6,oW;bc{mx fD o6[aQ]=l;aC(J,a6[F],H)gy[J]fD aC(J,aH[F],a6[F])mM[J]fD a3 d2){jI.fY(H+2)dh{jI[J]=dk;dN(jI[J]an,jI[J].og(),[](ct){T a6[D]<a6[K];
});}f9 eY;eY.gc;aC(F,0,H){eY a5 nK[F]a5 ge B(F==H?fH<=1:(F!=M&&!eb[di))eY au-ng[di,M);iv 32,(A)eY hg(dD<(A)eY b)cr(eY an,eY g1,eY by;dN(eY an,eY g1);X(C,dD)nK[F]a4 eY[cN);a3 iJ){az rE[gt aT=C;jJ.fY(H+2)dh lv B(aX<=J&&aQ>=J)jJ[J]fE}}dL sL{a2 d,qc;G aq;A jU,b2,sZ;
cJ sT;};dL pP{G a7;P hS;cJ bp;A aR,am;};bM tZ{};bW<sL>gI={{0ULL,0ULL,bE 0,1,-1,(cJ)-1}},b6;bW<bM>jP,lN;B(iT)jP a4 tZ);bW<pP>bs={{bE 0,(cJ)H,-1,-1}},bg;bW<bW<cJ>>ia(H+2);e8 ic(H+2);pU iO,eS;iO.cq(a(512,bZ*4));eS.cq(a(1024,bZ*8));as nT[g],p6[g],pW[g];
aW P lR af,lU af,c4[g],bm[g],i8[g],p5[g],lS af,lV af,oz[g],nC[g];aW G lT af,p0[g],pI[g],p7[g],ov[64];A tS=d2?4:(bZ>=2500?6:8),q3=d2?12:64;V eO=d2;f9 dz,b3,bG;dz.gc dh{B((J&7)==0 cL>a1 j A iz=(A)dk b,sQ=(A)gn[J+1]b y iz j a2 mk=(!d2&&iz==64)?~0ULL:(!d2?((d8 iz)-1ULL):0ULL);
a2 qS=0,qT=0,qU=0,my[64];A bN[64]y d2){aO(F,gn[J])nT[F]=-1;X(Q,sQ)nT[gn[J+1]cE=Q;iq aM dk[C];bN[C]=nT[F];B(aQ==J)qS|=d8 C;B(aQ==J+1)qT|=d8 C;B(aQ<=J+2)qU|=d8 C;a2 D=0;X(Q,iz)B(fu.cU(dk[Q]))D|=d8 Q;my[C]=D;ca{iq pW[dk aT=C p aZ){lR[0]=lU[0]=0;az aM bk[C];lR[bJ=lR[C]+(aX>J?ay:0);
lU[bJ=lU[C]+(aX>J?b7:0);}iq{A aU=g5[dk aT;c4[C]=lR[aU];bm[C]=lU[aU]p iJ){lS[0]=lV[0]=0;lT[0]=0.0;lv V mr=(aX>J);lS[bJ=lS[C]+(mr?ay:0);lV[bJ=lV[C]+(mr?b7:0);lT[bJ=lT[C]+(mr?jm[F]bD);}iq{A aU=rE[jJ[J]aT;oz[C]=lS[aU];nC[C]=lV[aU];p0[C]=lT[aU];}}}ia[cZ.fY(bs b);
ic[cZ.fY(bs b);z(bL C=0;C<bs b;++C){ia[cZ[C]=bs[C].bp;ic[cZ[C]=bs[C].am;}b6 a5 bg a5 iO a5 eS a5 A tA=c(d2?12:3,H-J);z(bL i0=0;i0<gI b;++i0){d6 cR=gI[i0];A j6=cR.b2 y j6 a0 bM ba,i5;B(iT)X(dA,c6)ba cu=mx cu&~jP[i0]cu;a2 d=cR.d,bI=0,jQ=0,oy=0;V hq=Z;A ms=0 y d2){
bI=mk^d;a2 fm=qS&bI;B(fm&(fm-1)a0 jQ=fm?fm:bI y fm&&J<H){a2 qP=qT&bI;A cy=hD(qP);B(cy>2 a0 B(cy==2)jQ&=qP p!fm&&J+1<H){a2 qQ=qU&bI;A jN=hD(qQ);B(jN>3 a0 B(jN==3)jQ&=qQ p!jQ a0 z(a2 i=d ee{A C=gl(i);B(bN[C]>=0)oy|=d8 bN[C];ca{X(dA,c6)i5 cu=mM[J]cu&ba cu;aC(t,0,tA)B(t==0||o6[J+t]){
A E=0;X(dA,c6)E+=hD(gy[J+t]cu&ba cu)cD>t+1 lx(E==t+1){X(dA,c6)i5 cu&=gy[J+t]cu;ms=t+1;ap;a3 hq)fM p aZ){P j4=0,j5=0 y d2){z(a2 i=bI ee{A C=gl(i),F=dk[C];rj ca{iq aM dk[C];B(ba fJ){rj}a3 iJ){P r0=0,nX=0;G r1=0.0;iq aM jJ[J][C];B(ba fJ){
pI[F]=0.55*c2 ay*(nC[C]+nX)-b7*(oz[C]+r0))+0.45*(jm[F]*c2 nC[C]+nX)-(G)b7*(p0[C]+r1));r0+=ay;nX+=b7;r1+=jm[F];}}}}o pP*e2=&bs[cR.jU];X(Y,j6){G a7=e2[Y].a7;B(h7&&e2[Y].bp<H){aO(e,kx[e2[Y].bp])B(ba.cU(e)&&!mC(iA[e],ba))a7-=iC[e];}ov[Y]=a7;}r s7=bT bn,G&ao,P&aK,A&cX)->V aM dk[bn];
P cA=aZ?i8[bn]:0;G gJ=aZ?cl*(iJ?pI[F]:(G)cA)bD;G lD=0.0;B(h7){B(iC li(iA[F],ba))lD+=iC[F];B(iD li(iB[F],ba))lD+=iD[F];ba.pB(F);aO(e,ni[F])B(ba.cU(e)&&!mC(iB[e],ba))lD-=iD[e];ba fD}G fl=(J==H?ng[F][H]bD)-gJ+lD;o float*tC=pL[F];ao fC;aK=0;cX=-1;X(Y,j6){
B(tz&&e2[Y].hS+cA>sq a0 G M=ov[Y]+(G)tC[e2[Y].bp]+fl oZ aK=e2[Y].hS+cA;cX=cR.jU+Y;}}T cX>=0;};r pv=bT bn,G ao,P aK,A cX)aM dk[bn];a2 je=!d2?(oy|(bN[bn]>=0?(d8 bN[bn]):0ULL)):0ULL;a2 qB=cR.qc^kr[F],gP=!d2?je:qB;A gN=iO.mn(gP,(A)b6 hg(gN<0){gN=(A)b6 b;b6 a4{
je,qB,ao,-1,0,(A)i0,(cJ)F});}A hM=eS.mn(((a2)gN<<10)|(a2)F,(A)bg hg(hM<0){hM=(A)bg b;bg a4{ao,aK,(cJ)F,b6[gN].jU,cX});b6[gN].jU=hM;++b6[gN].b2 cC ao>bg[hM].a7){bg[hM].a7=ao;bg[hM].hS=aK;bg[hM].am=cX p ao>b6[gN].aq)b6[gN].aq=ao;}y d2){z(a2 i=jQ ee{A bn=gl(i);
B((d&my[bn])!=my[bn])fM rU)pv(bn,ao,aK,cX);ca{dz a5 o bM&tU=jP[i0];r qk=bT F){aO(e,cW[F])B(!tU.cU(e)j aY};r jx=bT F)->V{B(!i5 fJ||o1[F]==jb j o1[F]=jb y qk(F)j A bn=pW[F]rU){p7[bn]=ao;p5[bn]=aK;p6[bn]=cX;dz au-ao,bn);aY}ec};B(ms>0&&ms<=14){++jb;im i=i5 cu ee jx(hV(i))bz{
++jb;A t3=h7?3:(j6<=2?14:9);r mw=c1 o aD&M,A gR){A n=0;aO(F,M)B(jx(F)&&++n>=gR)ak;X(Y,j6){A bp=e2[Y].bp;B(h7&&bp<H)aO(F,kx[bp])jx(F);mw(nK[bp],t3)p h7){im i=i5 cu ee aM hV(i);B(o1[F]!=jb&&qk(F)&&((iC li(iA[F],ba))||(iD li(iB[F],ba))))jx(F);}}mw(jI[J],6);B(aZ)mw(iJ?jJ[J]:dk,8);
B((A)dz b<q3){im i=i5 cu ee jx(hV(i));}}iv q3,(A)dz hg(dD<(A)dz b)cr(dz an,dz g1,dz by;X(co,dD){A bn=dz[co].cc;pv(bn,p7[bn],p5[bn],p6[bn]);}a3 b6 cP j V ji=((A)b6 b>bZ);B(ji)eO=l;A mV=ji?bZ:(A)b6 b;b3 a5 B(ji){X(C,(A)b6 .dR())b3 au-b6[C].aq,C);cr(b3 an,b3 an+bZ,b3 by;
}gI a5 bs a5 gI.eL(mV);B(iT){lN a5 lN.eL(mV);}X(f7,mV){A dI=ji?b3[f7].cc:f7;d6 fb=b6[dI];A qH=(A)bs b y ji&&!d2){rS bs a4 bg[q])bz{bG a5 rS bG au-bg[q].a7,q);iv(A)bG b,tS);B((A)bG b>dD)cr(bG an,bG g1,bG by;X(Q,dD)bs a4 bg[bG[Q].cc]);}gI a4{
fb.d,fb.qc,fb.aq,qH,(A)bs b-qH,-1,(cJ)-1});B(iT){bM qE=jP[fb.sZ];qE.ho(fb.sT);lN a4 qE);a3 iT)jP.bx(lN)p pg)*pg=av()-tq;B(bs cP j B(gE)*gE=!eO;b3 a5 X(C,(A)bs.dR())b3 au-bs[C].a7,C);dN(dF(b3));B(kG.K){mj();kG.K=Z;}V mi=!hy&&!eO,kR=Z;A aG=c((A)b3 b,mi?8:24);
c0 cX=-1.0L;P aJ=1LL<<62;as da a8;X(f7,aG){A C=b3[f7].cc,N=bs[C].am;da[0]=da[fv;da[H]=bs[C].bp;e3(J,H-1,1){da[J]=ia[J][N];N=ic[J][N]p fj)g9(da+1,da+H+1);P bd;hY da,bd,ip)fM cD<=x)go(da,bd);B((mi&&!f7)||(!mi&&(E<=x?(!kR||cX<0||ew(bd)>cX):(!kR&&E<aJ)))){B(E<=x)cX=ew(bd);
bh aJ=E;kR=l;bA(oB,da ik cw=n;gq=q;cY=E;}}T kR;bS tM(eh fh,G cl,A*oB oT br){V fl=Z;T qV(h,fh,cl,H<=18?30000:4096,Z,oB,cw,gq,cY,a1,&fl,bE 0,Z)&&fl;}using sI=V(*)(G,G,G,A*,P&,P&,P&,G);bi V tl(sI ko br){A W a8 oS;ej;B(ko(bE bE a9,W,bd,a1)){fc(W);cM}G h=lm(aN?dO:50000LL*(H-1))));
G ff=bE fd=1e9 ae kC 9 cO bq){B(!ko(h,2.0e-6,a9,W,bd,a1))ap;cM B(E<=x){fc(W);B(cS+n>0){G bv=1.0/c2 cS+n);B(eZ(bv-h)<=h*1e-9){jp=l;ak B(h*c2 cS+n)<1.0)ff=a(ff,h);bh fd=c(fd,h);B(bv>ff&&bv<fd)h=bv fx ff>0.0&&fd<1e8){h=sqrt(ff*fd);B(fd<=ff*(1.0+1e-6))ak bh h=bv;
fM;ca{G f=a9,k=a9*2.0;V aF=Z ae S=0;S<28 cO S){B(!ko(h,2.0e-6,k ru aF=l;ak f=k;k*=2.5 p aF)z(A S=0;S<12 cO S){G bY=0.5*(f+k)y ko(h,2.0e-6,bY ru k=bY bz f=bY;}}G bv=lm(aN?dO:n)));B(eZ(bv-h)<=h*1e-5)ap;h=(bv>ff&&bv<fd)?bv:((ff>0.0&&fd<1e8)?sqrt(ff*fd):bv);}
gg nD(o aD&bB,eh o5,aD&iV br,A me=-1,A mh=-1,cQ*oF fw,cQ*oG fw){A J=(A)bB b y J){iV a5 aY}B(J==1){iV=bB;aY}A aB=J+1;G mA=1e-6;cQ kF m2,0.0);B(me>=0&&me<H)ek{G e=aw(me,bB[C],h);ei)J*aB+C]oM p mh>=0&&mh<H)ek{G e=aw(bB[C],mh,h);ei)C*aB+J]oM;}ek aM bB[C];X(Q,J)B(C!=Q&&!eb[F][bB cE){
G e=aw(F,bB[Q],h)-o5*gw[F][bB cE;ei)C*aB+Q]oM;}}G mH=mA*40.0;ek{ei)C*aB+C]=1e18;X(Q,J)B(C!=Q&&eb[bB aT[bB cE)ei)C*aB+Q]=mH;}ei)J*aB+J]=1e18;aD cn y jA(aB,aB,kF,cn,a1,oF,oG)j aD mW(aB,-1);e8 dG;X(C,aB)B(mW[C]<0){aD E ae i=C;mW[i]<0;i=cn[i]){mW[i]=1;E a4 i);
}dG a4 cv(E));en eM=(A)dG b;eM>1 b8;--eM){A gC=-1,kf=-1,ox=-1,nA=-1;G aK=1e30;X(C,(A)dG.dR())B(!dG[C]cP&&(gC<0||dG[C]b<dG[gC]b))gC=C;d6 bF=dG[gC];A bp=(A)bF b;X(fQ,(A)dG.dR())B(fQ!=gC&&!dG[fQ]cP){d6 hL=dG[fQ];A f=(A)hL b;X(mS,bp)aM bF[mS],bI=bF[(mS+1)%bp];
G t5=ei)F*aB+bI];X(mR,f){A M=hL[mR],qp=hL[(mR+1)%f];G qi=ei)F*aB+qp]+ei)M*aB+bI]-t5-ei)M*aB+qp];B(qi<aK){aK=qi;kf=fQ;ox=mS;nA=mR;}}a3 kf<0)ap;d6 hL=dG[kf];A f=(A)hL b;aD ja;ja.eL(f+bp);aC(Y,0,nA)ja a4 hL[Y]);eJ(Y,bp)ja a4 bF[(ox+Y)%bp]);cG(Y,nA+1,f)ja a4 hL[Y]);
dG[kf]=cv(ja);dG[gC]a5}iV a5 iV.eL(J);X(lY,2)z(d6 E:dG)B(!E cP){A aS=-1;X(C,(A)E.dR())B(E[C]==J)aS=C;B((aS>=0)!=(lY==0)a0 cG(Y,(aS>=0?1:0),(A)E.dR()){A M=E[((aS>=0?aS:0)+Y)%E b];B(M<J)iV a4 bB[M]);}}T(A)iV b==J;ar n8(A*W){B(!bO||H<=2)T;oc}A dx=0;V ke=(E<=x);
c0 aq=ke?ew(bd):-1.0L;P aJ=E;cG(aU,1,H){A bu=W[aU],a7=W[aU+1],hU=W[aU==1?H:aU-1];n+=bl[hU][bu]-bl[bu][a7];q+=c5[hU][bu]-c5[bu][a7];E+=(jv-ai[bu])*aV[bu]-ai[bu]*(iH-aV[bu])cD<=x){c0 S=ew(bd)y ke||S>aq){ke=l;aq=S;dx=aU;aJ=E;ca B(!ke&&E<aJ){aJ=E;dx=aU;
a3 dx>0)rotate(W+1,W+1+dx,W+H+1);}V l5(is cV,G h dl,A bZ=0 br=1e9);V mO(is dw,eh cl dl,G o0 br);bi ad sc(A*W){lt W);d4||(G)aj>(G)x*1.035)T;G dW=ij ae kC 35&&aj>x;++bq){A ce=-1,ev=-1;P cF=0,dq=0,aJ=0;G dx fC;eJ(D,H)aM bU,f=aX,k=aQ;aO(e,cW[F])f=a(f,el+1);ln k=c(k,el-1);
aC(E,f,k)B(E!=D){rh B(b9>=0 a0 G ld=(dW*oI)/(-(G)b9*a9);B(ld>dx&&O.hJ(jz)){dx=ld;ce=D;ev=E;cF=bf;dq=be;aJ=b9;}a3 ce<0)ap;B(ev>ce)O.gH(ce,ce,ev,hZ);bh O.gH(ev,ce-1,ce,hZ);dW=ij;}d4){bA(W hi fA}bS l4(is cV,eh cl dl,A bZ br,V&mu,V&qq){mu=qq=Z;A v=(A)cV b;
B(v<2||v>(bZ?56:13)ly A D=cV.front().dH,K=cV.back().cc,hU=w bR,lc=w K+1];V mU=(dQ==v);A ab[56],j7[56],fl[56],bj[56],cB[56];P gp[56],et[56];aW bM fZ[56],es[56];a2 fU[56]={},nu[56]={};gX{A i=cV[C].dH,h9=cV[cN;ab[C]=h9-i+1;j7[C]=w i];fl[C]=w h9];hh=O.cf[h9]-O.cf[i-1];
gf=O.cT[h9]-O.cT[i-1];A ns=D,nW=K-ab[C]+1;fZ[C]em es[C]em X(Y,ab[C])aM w i+Y];ns=a(ns,aX-Y);nW=c(nW,aQ-Y);fZ[C]fD es[C]lp}bj[C]=ns;cB[C]=nW;}gX X(Q,C)B(fZ[Q].ah(es[C],c6)){fU[C]|=d8 Q;nu[Q]|=d8 C p mU)gX{bj[C]=a(bj[C],D+hD(fU aa);cB[C]=c(cB[C],K-hD(nu aa);
B(bj[C]>cB[C]j}as bo a8,pj a8;P cF=ep,dq=O.eH,aJ=aj;V dM=Z;r ql=c1 o A*nj){V gA=l;k8 B(nj[Y]!=Y){gA=Z;ak B(gA){qq=l;T;}bA(bo hi A ib=D;k8 aC(J,cV[nj[Y]].dH,cV[nj[Y]].cc)bo[ib++]=bQ;P dg;hY bo,dg,ip)T;B(aG>x)mu=l;V jH=mN(dg,hZ,aA);B(jH){cF=c3;dq=bg;aJ=aG;dM=l;
bA(pj,bo ik}};r hw=bT C,A Q)->G{B(aA)T 0.0;A F=C==v?hU:fl[C],M=Q==v+1?lc:j7[Q];T aw(F,M,h);}y bZ){G i9[14][14],qO[14],mg[14];gX{qO[C]=hw(v,C);mg[C]=hw(C,v+1);X(Q,v)i9[eB=C==Q?-1e18:hw(C,Q);}o A gG=1<<v;o G eK fC;aW G aS[(1<<13)*13];aW jX g7[(1<<13)*13];as lI[1<<13];
aW P lJ[1<<13];eR(aS,aS+gG*v,eK);lI[0]=0;lJ[0]=0;cG(d,1,gG){A dZ=d&-d,C=kZ(dZ);lI[d]=lI[d^dZ]+ab[C];lJ[d]=lJ[d^dZ]+hh;}gX B(!fU[C]&&D>=bj[C]&&D<=cB aa aS[(1<<C)*v+C]=qO[C];cG(d,1,gG-1){A ac=D+lI[d],ba=(gG-1)^d;V hq=Z ae i=ba ee B(ac>cB[kZ(i)]lx(hq a0 o G*ku=&aS[d*v];
A gn[14],eM=0 ae i=d ee{A dZ=kZ(i);B(ku[dZ]>gd)gn[eM++]=dZ p!eM a0 P sr=lJ[d]ae i=ba ee{A aR=kZ(i);B(ac<bj[aR]||ac>cB[aR]||(d&(A)fU[aR])!=(A)fU[aR]a0 G gJ=-cl*(G)sr*(G)et[aR],ao=eK;A ag=-1;X(Y,eM){A dZ=gn[Y];G M=ku[dZ]+i9[dZ][aR]oZ ag=dZ;a3 ag>=0){A dI=(d|(1<<aR))*v+aR;
B(ao+gJ>aS[dI]){aS[dI]=ao+gJ;g7[dI]=(jX)ag;}}}}A dY=gG-1,iN=-1;G ao=eK;gX B(aS[dY*v+C]>gd&&aS[dY*v+C]+mg[C]>ao){ao=aS[dY*v+C]+mg[C];iN=C p iN<0 j A b3[14]ae Y=v-1,s=dY;Y>=0;--Y){b3[Y]=iN;A am=g7[s*v+iN];s^=1<<iN;iN=am;}ql(b3)bz{a2 gy[58],pb[58];B(mU)k8{a2 q6=0,ci=0;
gX{B(cB[C]<=D+Y)q6|=d8 C;B(bj[C]<=D+Y)ci|=d8 C;}gy[Y]=q6;pb[Y]=ci;}A b3[56];iota(b3,b3+v,0);dN(b3,b3+v,bT C,A Q){P t=hh*et[Q]-gp[Q]*gf;T t?t<0:(gf!=et[Q]?gf>et[Q]:C<Q);});P q2=0,qL=0,eX=0;k8{q2+=eX*et[b3[Y]];eX+=gp[b3[Y]];}eX=0;gX{qL+=eX*gf;eX+=hh;}P q5=x-(aj-qL+q2);
V tW=!aA&&aZ&&q5>=0;aW G nf[57][58];G g3[57],c9[58];eR(g3,g3+v+1,-1e18);eR(c9,c9+v+2,-1e18);r qJ=bT C,A Q){T Q!=v&&(C==v?(Q<v&&!fU[Q]):(Q==v+1?!nu[C]:(C!=Q&&!((fU[C]>>Q)&1ULL))));};aC(C,0,v){aC(Q,0,v+1)B(qJ(C,Q))g0=a(g0,hw(C,Q));B(g0<-1e17)g0=0.0;}aC(Q,0,v+1){
aC(C,0,v)B(qJ(C,Q))c9[Q]=a(c9[Q],hw(C,Q)-g3 aa;B(c9[Q]<-1e17)c9[Q]=0.0;}aC(C,0,v)aC(Q,0,v+1)B(Q!=v)nf[eB=hw(C,Q)-g0-c9[Q];dL sN{a2 d;P hS;G a7;cJ ac,am;hR bp;};bZ=c(bZ,96);aW hR ia[58][96];aW cJ ic[58][96];bW<sN>s={{0ULL,0,bE(cJ)D,(cJ)-1,(hR)-1}},cn;pU o4;
o4 .cq(2048);a2 mk=(d8 v)-1ULL;V pp=Z;P i8[56];f9 bt;k8{B((Y&7)==0 cL>=a1 j cn a5 o4 a5 X(aK,(A)s.dR()){d6 S=s[aK];ia[Y][aK]=S.bp;ic[Y][aK]=S.am;a2 d=S.d,bI=mk^d,dW=bI;A ac=S.ac;V hq=Z;B(mU){dW&=pb[Y]ae t=0;t<=3&&Y+t<v;++t){a2 qR=bI&gy[Y+t];A E=hD(qR)cD>t+1 lx(E==t+1){
dW&=qR;ak ca z(a2 i=bI ee B(ac>cB[gl(i)]lx(hq||!dW a0 B(aZ){P j4=0,j5=0;X(J,v){A C=b3[J];B((bI>>C)&1ULL){i8[C]=hh*j5-gf*j4;j4+=hh;j5+=gf;}}}bt a5 z(a2 i=dW ee aM gl(i);B((d&fU[F])!=fU[F]||ac<bj[F]||ac>cB[F]a0 P cA=aZ?i8[F]:0;B(tW&&S.hS+cA>q5){pp=l;fM;}
bt au-(S.a7+nf[S.bp<0?v:(A)S.bp][F]+(Y==v-1?nf[F][v+1]bD)-cl*(G)cA),F);}A nq=c(6,(A)bt hg(nq<(A)bt b)cr(bt an,bt an+nq,bt by;X(co,nq)aM bt[co].cc;G eU=-bt[co].dH;P b6=S.hS+(aZ?i8[F]:0);a2 je=d|(d8 F);A dI=o4 .mn((je<<6)|(a2)F,(A)cn hg(dI<0)cn a4{
je,b6,eU,(cJ)(ac+ab[F]),(cJ)aK,(hR)F})fx eU>cn[dI].a7){cn[dI].a7=eU;cn[dI].hS=b6;cn[dI].am=(cJ)aK;}a3 cn cP){B(pp)mu=l;ec}B((A)cn b>bZ){bt a5 X(C,(A)cn.dR())bt au-cn[C].a7,C);cr(bt an,bt an+bZ,bt by;s a5 X(C,bZ)s a4 cn[bt[cN])bz s.bx(cn);}bt a5 X(C,(A)s.dR())bt au-s[C].a7,C);
dN(dF(bt));A rJ[56];X(f7,c((A)bt.dR(),8)){A aK=bt[f7].cc;hR py=s[aK].bp;cJ am=s[aK].am;e3(Y,v-1,0){rJ[Y]=(A)py;py=ia[Y][am];am=ic[Y][am];}ql(rJ);a3!dM j bA(O.W+D,pj+D fp(dQ));O.fk(cF-ep,dq-O.eH,aJ-aj,eo;B(aJ m0,hZ);aY bS l5(is cV,G h dl,A bZ br){V dB=Z,cR=Z;
B(aA)T l4(O,cV,bE a9,l,bZ,a1 lj;G du=(aj>=e5*0.96L))?ma():a9;B(l4(O,cV,h,du,Z,bZ,a1 k9!bZ&&re l4(O,cV,h,a(a9,du*0.35),Z,0,a1 k9(!bZ&&cR)||!dB j z(G d:{2.5,8.0,25.0,90.0}){hc>=a1)ap;B(l4(O,cV,h,du*d,Z,bZ,a1 k9(!bZ&&cR)||!dB)ak ec}bi dP rI(ct,aD b4){dN(dF(b4));
b4 .erase(unique(dF(b4)),b4 by;dP cV;A E=D;aO(i,b4)B(i>=E&&i<K){cV au E,i);E=i+1;}cV au E,K);T cV;}bi dP ju(o bC,ct,A v,G h dl,dp&aE,A o3){A ab=dQ;v=c(v,ab);f9 dX;dX.eL(ab-1);cG(J,D,K)aM bQ,M=k3;G S=aA?0.0:(aw(F,M,h));B(o3!=0&&ay*he>hf*b7)S-=c2 lg)*a9*20.0;
B(o3==2)S+=oV 0.6);dX au S,J);}aD b4;B(o3==3&&(A)dX b>v-1){A oH=c((A)dX b,3*(v-1));cr(dX an,dX an+oH,dX by;X(C,oH)bx(dX[C],dX[b1 C,oH-1)])bz cr(dX an,dX an+(v-1),dX by;X(C,v-1)b4 a4 dX[cN);T rI(D,K,cv(b4));}bi A ti(o is nY,dP&jh,V*fn){fR(fn,oW;jh a5 bM nN,bI;
nN em bI em A jr=0;z(r[S,q]:nY){B((A)jh b>=130)ap;B(S<1||q>H||S>q||fn[S-1]||fn[q+1]a0 A ab=q-S+1;B((A)jh b+1>H-(jr+ab)+1 a0 V ax=Z;lu aM w N];B(fn[N]||dJ[F]||nN fJ){ax=l;ap;a3 ax a0 bM nB,fg;nB em fg em lu aM w N];nB fD fg lp fg.gs(ft,c6)p fg.ah(bI,c6)a0 jh au S,q);
bI.gs(nB,c6);nN.gs(fg,c6);jr+=ab;lu fn[N]=l;}dN(dF(jh));T jr;bS mO(is nY,eh cl dl,G o0 br){aW V fn a8;dP dw;A jr=ti(O,nY,dw,fn),J=(A)dw b;B(J<2 j B(kS)aC(N,dw.front().dH,dw.back().cc)B(dJ[w N]]j as gB a8,no af,cw[g],pd[g],pe[g],f3 a8,mz a8,iL a8;
aW P c4[g],bm[g],gp a8,et a8,lB a8,lC a8;A d=0;eJ(N,H)B(!fn[N]){no[w N]]=d;gB[d++]=w N];}A c3=d+1;B(J>c3 j eR(f3,f3+c3,-1)ae N=1,aK=0,mp=0;N<=H;++N){B(aK<J&&N==dw[aK].dH){cw[aK]=mp;f3[mp]=aK++p!fn[N])++mp;}A hx=0,mo=d;B(kS){e3(n,cw[0]-1,0)B(dJ[gB[n]]){hx=n+1;
ak cG(n,cw[J-1],d)B(dJ[gB[n]]){mo=n;ak}A aG=mo-hx+1;B(aG<J j ek{r[S,q]=dw[C];c4[C]=O.cf[q]-O.cf[S-1];bm[C]=O.cT[q]-O.cT[S-1];A dK=hx,nb=mo;lu{aO(e,cW[O.W[N]])B(el<S)dK=a(dK,no[e]+1);aO(e,cg[O.W[N]])B(el>q)nb=c(nb,no[e]);}pd[C]=dK;pe[C]=nb;}gp[0]=lB[0]=et[d]=lC[d]=0;
X(C,d){gp[bJ=hh+ai[gB aT;lB[bJ=lB[C]+(f3[C]>=0?c4[f3 aT:0);}e3(C,d-1,0){gf=et[bJ+aV[gB aT;lC[C]=lC[bJ+(f3[bJ>=0?bm[f3[bJ]:0);en n=0,D=0;n<c3;++n){mz[n]=n+1+D;B(f3[n]>=0)D+=dw[f3[n]].cc-dw[f3[n]].dH+1;}cQ kF((bL)J*aG,1e18);A pq=c(jr,10);ek{r[S,q]=dw[C];A s9=w S],cx=w q];
aC(n,pd[C],pe[C]){B(!bO&&n!=cw aa{V qK=l;aC(Y,0,q-S)aM w S+Y];B(mz[n]+Y+pq<aX||mz[n]+Y-pq>aQ){qK=Z;ap;a3!qK a0}A jo=n?gB[n-1]:H,am=n<d?gB[n]:H;G a7=aA?0.0:(aw(jo,s9,h)+aw(cx,am,h)-aw(jo,am,h));G dB=(G)gp[n]+o0*c2 lB[n]-(cw[C]<n?c4[C]:0));
G lW=(G)et[n]+o0*c2 lC[n]-(cw[C]>n?bm[C]:0));ei)C*aG+(n-hx)]=-(a7-cl*((G)bm[C]*dB+(G)c4[C]*lW));}}aD n6 y jA(J,aG,kF,n6,a1)j V gA=l;ek B(n6[C]+hx!=cw aa gA=Z;B(gA j eR(iL,iL+c3,-1);ek iL[n6[C]+hx]=C;as bo a8;bo[0]=bo[fv;A N=1;X(n,c3){
B(iL[n]>=0)aC(i,dw[iL[n]].dH,dw[iL[n]].cc)bo[N++]=w i];B(n<d)bo[N++]=gB[n]p N!=H+1 j P gZ;hY bo,gZ,ip||!mN(gZ,dc,aA)j O.cq(bo);B(m8 m0,gZ);aY}aD hO(o bC,G h,A q0);bi V lL(bC,ct,o char*g2,eh cl,V&qe,V&qs){qe=qs=Z;A ab=dQ;B(ab<3 j as ch[g],dV[g],bN[g],bv[g];
aW P lP af,lQ af;A N=0,m=0;fB(g2[J]?ch[N++]:dV[m++])=bQ y N||!m||(N+1)*(m+1)>32768 j lP[0]=lQ[0]=0;X(C,N){lP[bJ=lP[C]+ai[ch aT;bN[C]=0;}X(Q,m){lQ[Q+1]=lQ[Q]+ai[dV cE;bv[Q]=0 p cI)X(C,N)X(Q,m){B(hn[ch aT.cU(dV[Q]))bN[C]=Q+1 fx hn[dV cE.cU(ch aa)bv[Q]=a(bv[Q],C+1);
}A h5=m+1,nL=(N+1)*h5*2;o G eK fC;aW G aS[65536];aW jX g7[65536];eR(aS,aS+nL,eK);A hU=w bR,lc=w K+1]y bN[0]&&aH[ch[0]]<=D&&D<=a6[ch[0]])aS[h5*2]=aw(hU,ch[0],h)y bv[0]&&aH[dV[0]]<=D&&D<=a6[dV[0]])aS[3]=aw(hU,dV[0],h);aC(C,0,N)aC(Q,0,m){B((!C&&!Q)||(C==N&&Q==m)a0 A aq=(C*h5+Q)*2;
G jY=C?aS[aq]:eK,jZ=Q?aS[aq+1]:eK;V qF=jY>gd,jf=jZ>gd y qF&&!jf a0 A er=D+C+Q,tw=C?ch[C-1]:H,tx=Q?dV[Q-1]:H;P b9=lP[C]+lQ[Q];r r4=bT e,A b6){G ao=qF?jY+aw(tw,e,h):eK;jX cx=0;B(jf){G M=jZ+aw(tx,e,h)oZ cx=1;}}G eU=ao-cl*c2 aV[e]*b9);B(eU>aS[b6]){aS[b6]=eU;g7[b6]=cx;
}};B(C<N&&Q>=bN[C]&&aH[ch aT<=er&&er<=a6[ch aT)r4(ch[C],((C+1)*h5+Q)*2);B(Q<m&&C>=bv[Q]&&aH[dV cE<=er&&er<=a6[dV cE)r4(dV[Q],(C*h5+Q+1)*2+1);}A kP=(N*h5+m)*2;G hu=aS[kP]>gd?aS[kP]+aw(ch[N-1],lc,h):eK;G fm=aS[kP+1]>gd?aS[kP+1]+aw(dV[m-1],lc,h):eK;
B(hu<gd&&fm<gd j A S=fm>hu,gI=N,p9=m;as bo a8;bA(bo hi V gA=l;e3(J,K,D){jX eW=g7[(gI*h5+p9)*2+S];A M=S?dV[--p9]:ch[--gI];B(M!=bQ)gA=Z;bo[J]=M;S=(A)eW p gA){qs=l;ec}P gZ;hY bo,gZ,ip j B(m8>x){qe=l;ec}d4&&!hG(gZ,dc)j bA(O.W+D,bo+D fp ab);O.fk(kG-ep,j2-O.eH,m8-aj,eo;
go(O.W,gZ);aY bS ny(bC,ct,o char*g2,eh a1){G du=(aj>=e5*0.99L))?ma():a9;V dB=Z,cR=Z;B(lL(hW,du k9 re lL(hW,a(a9,du*0.35)lj)aY B(cR||!dB j G f=du,k=du*2.5 ae S=0;S<5 cO S){B(lL(hW,k k9!dB)ap;f=k;k*=3.0 p!dB)z(A S=0;S<4 cO S)oU B(lL(hW,bY lj)aY(dB?f:k)=bY;}
ec bS si(bC,k1{B(H<6 ly ej;aW char g2 a8;r nM=c1 ct,A qt,A qu)->V{D=a(1,D);K=bK K);A ab=dQ,N=qu-qt+1,m=ab-N;B(ab<4||N<1||m<1||(N+1)*(m+1)>32000 j oL ab);aC(J,qt,qu)g2[J]=1 y ny(hW,a1)j cM e6 aY};A kY=(bO||eu>=80)?c(75,a(16,H/4)):c(48,a(12,eu/2))ae iE=0;iE<(c7?10:6)b8;
++iE){r fa=hO(O,h,16);V h6=Z;df<c((A)fa b,iE?4:(c7?8:5))&&!h6 cO C){A d=fa[C],D=a(1,d-kY+1),K=bK d+kY),F=w d],M=w d+1];X(Q,c(3,cd[F]))eA[f1[F]cE;B(N>d&&N-d<=125)K=a(K,bK N+6));}X(Q,c(3,d3[M]))eA[dy[M]cE;B(N<=d&&d-N<=125)D=c(D,a(1,N-6));}bP((d-D+2)*(K-d+1)>32000){
B(d-D>K-d)++D;bh--K p nM(D,K,D,d)){h6=l;ak lq(2,cd[F])&&!h6 cO Q)eA[f1[F]cE;B(N<d&&d-N<=85){A nV=31000/(d-N+1)-2,pV=a(1,N-12);h6=nM(pV,bK d+c(kY,a(8,nV-(N-pV)))),N,d-1);}}lq(2,d3[M])&&!h6 cO Q)eA[dy[M]cE;B(N>d+1&&N-d-1<=85){A nV=31000/(N-d)-2,pc=bK N+12);
h6=nM(a(1,d-c(kY,a(8,nV-(pc-N+1)))+1),pc,d+1,N-1);}a3!h6)ak B(cI&&!eP)z(A hb(c7?4:2)b8;++Y)aM w e9)],s=F;aD bX={F};bP((A)bX b<36&&!cW[s]cP){s=cW[s][at(A)cW[s]b)];bX a4 s);}s=F;bP((A)bX b<36&&!cg[s]cP){s=cg[s][at(A)cg[s]b)];bX a4 s);}A N=(A)bX b;B(N<3 a0 A f=H,k=1;
aO(i,bX){f=c(f,dm[i]);k=a(k,dm[i]);}A gx=bK N+30000/(N+1)),D=a(1,f-a(0,gx-(k-f+1))/2),K=bK D+gx-1);D=a(1,K-gx+1);oL(dQ));aO(i,bX)B(dm[i]>=D&&dm[i]<=K)g2[dm[i]]=1;B(ny(hW,hX hc<a1){A aA=c(24,a(6,H/20)),gx=bK aA+28000/(aA+1));A D=gx>=H?1:e9-gx+1),K=bK D+gx-1);
f9 ax;ax.eL(dQ);fB ax au aw(w cZ,bQ,h)+m3+oV 0.5),J);iv aA,(A)ax b/2);B(dD>=2){cr(ax an,ax g1,ax by;oL(dQ));X(C,dD)g2[ax[cN]=1;B(ny(hW,hX}gg pf(bC,ct,eh o5 br){A d=dQ;B(d<8||d>180 ly B(!bO){fB B(aH[bQ]>D||a6[bQ]<K j bM t;t em fB aM bQ;B(t fJ j t.gs(ft,c6);
}}aD bB(O.W+D,O.W+K+1),ac y nD(bB,h,o5,ac,a1,w bR,w K+1])j as bo a8;bA(bo hi X(C,d)bo[D+C]=ac[C];P dg lo(bo,dg,aF)j d4&&!hG(dg,dc)j O.cq(bo);go(O.W,dg);aY bS s6(bC,A D,A E dl){B(D==E j A f=c(D,E),k=a(D,E),F=bU,hA=0,hB=0;as ds a8,gF[g],mF[g]cD<D){cG(J,E,D)(fu rb;
gF[hA++]=F y hB j bA(ds,gF fp hA);bA(ds+hA,mF fp hB)bz{gF[hA++]=F;aC(J,D+1,E)(ft rb y hB j bA(ds,mF fp hB);bA(ds+hB,gF fp hA);}A N=hA+hB;X(C,N)B(f+C<aH[ds aT||f+C>a6[ds aT j P bf=0,be=0,qI=0,qC=0,eX=0,jq=0;
eq(w f-1],ds[0],cs(ds[N-1],w k+1],cs(w f-1],w f],-cs(w k],w k+1],-gU X(C,N){A gE=w f+C],bI=ds[C];qI+=eX*aV[gE];eX+=ai[gE];qC+=jq*aV[bI];jq+=ai[bI];B(C+1<N){eq(bI,ds[bJ,cs(gE,w f+bJ,-gU}}P c3=ep+bf,bg=O.eH+be,aG=aj+qC-qI y mN(dg,dc,aA)j bA(O.W+f,ds fp N);
O.fk(c3-ep,bg-O.eH,aG-aj,f,k);B(aG m0,dg);aY}bi aD hO(o bC,G h,A q0){B(H<2)T{};f9 M;M.eL(H-1);cG(J,1,H)B(!(dJ[bQ]&&dJ[k3]))M au m3,J);B(M cP)cG(J,1,H)M au m3,J);iv q0,(A)M b);cr(M an,M g1,M by;dN(M an,M g1);aD aU;aU.eL(dD);X(C,dD)aU a4 M[cN);T aU;
bS tu(bC,G&h,V jS,fK)oN j r oA=c1 gV){B(aj+b9>x j oa j T hG(k0,dc);};P b5;lh,ls cD>K?(E<=a6[dj]):(E>=aH[bU])){gr(O,fo;B(oA(gW.hJ(jz)){O.gH(fo;fA e6 aY a3 jS&&K>D&&(E>K?(E<=a6[bU]):(E>=aH[dj]))){tJ(O,D,K,E,b5);B(oA(gW.sE(D,K,E)){O.sS(D,K,E,b5);fA e6 aY a3 jS&&E>K+1&&K>D){
P qW,os,cy;O.kt(dd;O.kt(K+1,E,qW,os,cy);bf+=qW;be+=os;b9+=cy;fy=O.W;eq(W[bR,W[K]eC[D],W[E]eC[K+1]ob B(oA(gW.kg(eo&&O.kg(K+1,E)){g9(O.W+D,O.W+K+1);g9(O.W+K+1,O.W+E+1);O.fk(b5,D,E);O.kN();fA e6 aY}}ec bS te(bC br,A al=18){B(H<4 j ej,jS=(f6>0.35);B(jS)O.kN();
G e6 r ax=hO(O,h,16);r hp=c1 fK){T tu(O,h,jS,D,K,E);};r qm=bT f,A k,V tV){A qw=w f],qx=w k];X(Q,c(al,d3[qw])){A m=dm[dy[qw]cE;m4 m>k?m:m+1))aY}X(Q,c(al,cd[qx])){A m=dm[f1[qx]cE;m4 m<f?m:m-1))aY}B(tV){aO(aJ,ax)m4 aJ>k?aJ:aJ+1))aY m4 1)||hp(f,k,H))aY}ec}kA<H cO D){
A i=bU;X(C,c(al,cd[i]))rg ah=qm(D+1,N-1,l)fx N<D&&C<c(al,8)){aO(aJ,ax)B(!ah&&aJ>=N&&aJ<D)ah=hp(N,aJ,D)y ah&&N>1)lq(al,cd[w N-1]])&&!ah;++Q){A m=dm[f1[w N-1]]cE-1 rn p!ah&&D<H)lq(al,d3[w D+1]])&&!ah;++Q){A m=dm[dy[w D+1]]cE rn;a3 ah){cM ak}en aK=0;aK<c((A)ax b,18)b8;
++aK)d9=ax[aK];B(D<1||D>=H a0 A i=bU;X(C,c(8,cd[i]))rg{z(A E=N;E<=H rl ae E=1;E<=D rl cC N<D)z(A m=N;m<D&&!ah;++m)ah=hp(N,m,D);B(ah){cM ak}en K=2;K<=H cO K){A co=dj;X(C,c(al,d3[co]))eA[dy[co]aT;B(N<K-1&&qm(N+1,K-1,Z)){cM ak}}T hm b0 ad tI(o bC,fK,A m[3],A aR[3]in{
eF=D;d7=K;eD=E;aR[0]=w E];aR[1]=bU;aR[2]=dj;B(rV])p d7>eD){bx(d7,eD);bx(aR[1],aR[2])p rV]);}r hP=bT C){T C==eF?aR[0]:(C==d7?aR[1]:(C==eD?aR[2]:w C]));};A cR[6]={eF-1,eF,d7-1,d7,eD-1,eD};A bI=(A)(unique(cR,cR+6)-cR);bf=be=0;X(Y,bI){A J=cR[Y];bf+=bl[hP(J)][hP(J+1)]-bl[bQ][k3];
be+=c5[hP(J)][hP(J+1)]-c5[bQ][k3];}P jf=O.cf[d7-1]-O.cf[eF],eV=O.cT[d7-1]-O.cT[eF],sx=O.cf[eD-1]-O.cf[d7],bw=O.cT[eD-1]-O.cT[d7];r p4=bT tY,A nP,A nQ){T ai[tY]*(eV+bw+aV[nP]+aV[nQ])+ai[nP]*(bw+aV[nQ])+aV[nP]*jf+aV[nQ]*(jf+sx);};
b9=p4(aR[0],aR[1],aR[2])-p4(w eF],w d7],w eD])b0 V sD(o bC,o A m[3],o A aR[3]){B(!cI)aY r fW=bT e){T e==aR[0]?eF:(e==aR[1]?d7:(e==aR[2]?eD:el));};X(Y,3){aO(e,cg[aR[Y]])B(fW(e)<=m[Y]j aO(e,cW[aR[Y]])B(fW(e)>=m[Y]j}aY bS tf(bC br,A al=14){B(H<3 j ej;G e6 z(A D=1;
D<=H cO D){A jV=bU;B(dJ[jV]a0 X(tQ,c(al,d3[jV])){A K=dm[dy[jV][tQ]]+1;B(K<1||K>H||K==D||K<aH[jV]||K>a6[jV]a0 A jW=dj;B(dJ[jW]a0 X(tR,c(al,d3[jW])){A E=dm[dy[jW][tR]]+1 cD<1||E>H||E==D||E==K||E<aH[jW]||E>a6[jW]a0 A fS=w E];B(D<aH[fS]||D>a6[fS]||dJ[fS]a0 A m[3],aR[3];
P b5;tI(O,D,K,E,m,aR,b5);B(aj+b9>x a0 oa a0 B(hG(k0,dc)&&sD(O,m,aR)){w eF]=aR[0];w d7]=aR[1];w eD]=aR[2];O.fk(b5,eF,eD);fA e6 cM goto su;}}}su:;}gg ii(bC dl br,V dY=Z){ej;G e6 r iI=c1){d4){fA e6}};r kd=c1 gV)->V{B(aA)T b9<0;B(aj+b9>x j B(aj>x)aY oa j T hG(k0,dc);
}ae lY=0;lY<4 cO lY){V dM=Z;A sl=(aA||dY)?c(H-1,20):c(H-1,6)kA<=H cO D)aM bU;B(jy){A ev=-1;P cF=0,dq=0,aJ=0;G p1 fC;r qo=bT E){B(E<1||E>H||E==D||E<aX||E>aQ)T;P b5 cD>D)gr(O,D,D,E,b5);bh gr(O,E,D-1,D,b5)y kd(b5))T;G a7=h*oI;B(a7>p1&&(E>D?O.hJ(D,D,E):O.hJ(E,D-1,D))){
p1=a7;ev=E;cF=bf;dq=be;aJ=b9;}};X(C,d3[F])eA[dy[F]aT;qo(N<D?N+1:N);}X(C,cd[F])eA[f1[F]aT;qo(N>D?N-1:N)p ev>0){B(ev>D)O.gH(D,D,ev,hZ);bh O.gH(ev,D-1,D,hZ);iI();dM=cM fM;}en ab=(aA||dY?1:2);ab<=sl&&D+ab-1<=H;++ab){A K=D+ab-1,M=dj;V cm=Z;r l9=bT E)->V oN||(E>K?E>fL:E<aX)j lh,ls;
P b5;gr(O,fo y kd(b5)||!O.hJ(jz)j O.gH(fo;iI();aY};B(aA||dY){A dv=(H>250&&ab>5)?2:1,jF=bK fL),jE=a(1,aX);cG(J,D,K)jF=c(jF,a6[bQ]+K-J);aC(J,K+1,jF)B(J-ab<aH[bQ]){jF=J-1;ak z(A E=K+1;E<=jF&&!cm;E+=dv)cm=l9(E);aC(J,D+1,K)jE=a(jE,aH[bQ]-(J-D));e3(J,D-1,jE)B(J+ab>a6[bQ]){
jE=J+1;ak z(A E=D-1;E>=jE&&!cm;E-=dv)cm=l9(E)bz{df<c(d3[F],24)&&!cm;++C)eA[dy[F]aT;cm=l9(N>K?N:N+1);}df<c(cd[M],24)&&!cm;++C)eA[f1[M]aT;cm=l9(N<D?N:N-1);a3 cm){dM=cM ak}en D=1;D<H cO D)aM bU,gR=bK aQ);aC(K,D+1,gR)B(aH[dj]<=D){P b5;mf(O,dd;B(kd(gW.nI(eo){O.n4(dd;
iI();dM=cM F=bU;gR=bK aQ);}a3 jy&&(!eP||dY||ki<=0)b8){V ah=te(O,a1,eP?10:(dY?20:14));B(ah){dM=cM iI();}ki=ah?0:2 cC ki>0)--ki;B((f6>0.45||aA||dY||kl<=0)b8){O.kN();V ah=Z kA<H cO D)aC(K,D+2,H){B(K>a6[bU])ap;P b5;qM(O,dd;B(kd(gW.kg(eo){O.pZ(dd;O.kN();iI();ah=dM=cM}
}kl=ah?0:5 cC kl>0)--kl;B(jy&&(eP||mQ||dY||kj<=0)b8){V ah=tf(O,a1,(eP||mQ)?16:10);B(ah){dM=cM iI();}kj=ah?0:5 cC kj>0)--kj;B(cI&&(aA||dY||kk<=0)b8){V ah=Z;A dv=(H>200)?3:1 kA<=H cO D)aM bU;B(aX<D)z(A E=a(aX,D-120);E<D;E+=rm cM ak F=bU;B(aQ>D)z(A E=c(aQ,D+120);
E>D;E-=rm cM ak}kk=ah?0:4 cC kk>0)--kk y dM)ak gg sg(bC,k1{ej;B(bO){aW o A tg[]={2,3,4,6,8}ae hb(c7?22:10)b8;++Y){A ac=b1 bK 22),bK c7?160:95)),D;B(aZ&&Y<6&&H>=30){A al=tg[at 5)],bY=b1 1,al-1)*H/al;D=dU(bY-ac/2+b1-8,8),1,H-ac+1)bz D=e9-ac+1);G jc=(aZ&&(Y&1))?(Y%4==1?0.35:1.5)bD;
B(pf(O,D,D+ac-1,h,jc,hX}bh{dP l2 ae S=1;S<=H;){bM t{};A q=S;bP(q<=H&&!t.cU(w q])&&!dJ[w q]]){t.gs(g4[w q]],c6);++q p q-1>=S+1)l2 au S,q-1);S=(q==S)?S+1:q;en hb c((A)l2 b,c7?16:6)b8;++Y){r[D,K]=l2[at(A)l2 b)];B(dQ<8 a0 B(dQ>100){D=b1 D,K-60);K=D+60 p pf(O,D,K,h,aZ?0.3 bD,hX}
gg sh(bC dl,k1{ej;G du=aj>=e5*0.99L)?ma():a9;r l8=c1 o dP&ag,G bH){B(ag b<2)T;B(mO(O,ag,h,aA?a9:du,aA,bH,a1)||(!aA&&aj>=e5*0.90L)b8&&mO(O,ag,h,a(a9*4.0,du*3.5),Z,bH,a1))){cM e6}};A f=1,k=H;B(kS){A ag=0;z(r[S,q]:nO)B(q-S+1>ag){ag=q-S+1;f=S;k=q p ag<10 j}
A fZ=k-f+1,jC=c(fZ/3,bO?(c7?120:70):c(40,a(6,eu/2)));B(jC<2 j r ea=bT J){T aw(w cZ,bQ,h)+m3;};dP ag;f9 M;B(aZ&&!aA){k5 M au((G)ai[bQ]*(G)iH+(G)aV[bQ]*(G)jv)*(1.0+0.05*aE.kM()),J);dN(dF(M));ag a5 B(!at 2)){X(C,c(fZ,jC*2))ag au M[cN,M[cN);l8(ag,0.5)bz{
A jo=a(4,fZ/3),dD=c(jo,b1 10,28));f9 dT;X(C,jo)dT au ea(M[cN),M[cN);cr(dT an,dT g1,dT by;X(C,dD)ag au dT[cN,dT[cN);l8(ag,1.0);a3!aA b8){M a5 k5 M au ea(J)+oV 0.4),J);iv fZ,jC*2);cr(M an,M g1,M by;ag a5 X(C,dD)ag au M[cN,M[cN);l8(ag,1.0)p av()<a1){A K=!at 3)&&fZ>=24?2:1;
ag a5 z(A J=f;J+K-1<=k;J+=K+1)ag au J,J+K-1)ae C=(A)ag b-1;C>0;--C)bx(ag[C],ag[at C+1)]);B((A)ag b>jC)ag.fY(jC);l8(ag,at 2)?1.0 bD);}gg sj(bC dl,k1{ej;r db=c1 o dP&aL,A nF=0){hc<a1&&l5(O,aL,h,aA,nF,hX;B(H>=3 b8){A v=bK c7?12:10),dv=a(2,v/2);dP aL kA<=H-v+1 b8;
D+=dv){rd db(aL)p H>v){aL a5 aC(J,H-v+1,H)aL au J,J);db(aL);a3 H>12 b8){db(ju(O,1,H,c7?13:12,h,aA,aE,0));db(ju(O,1,H,12,h,aA,aE,1))y aA&&c7)db(ju(O,1,H,bK 20),h,Z,aE,0),48);r fa=hO(O,h,24)ae hb c((A)fa b,c7?10:4)b8;++Y){A kV=fa[Y],i=w kV],h9=w kV+1];aD b4={
kV};X(C,c(4,cd[i]))eA[f1[i]aT;B(N>1)b4 a4 N-1);}X(C,c(4,d3[h9]))eA[dy[h9]aT;B(N<H)b4 a4 N);}aO(aF,fa){B((A)b4 b>=12)ap;B(abs(aF-kV)<=180)b4 a4 aF)p(A)b4 b>12)b4 .fY(12);r aL=rI(1,H,cv(b4));B((A)aL b>=3&&(A)aL b<=13)db(aL);en hb(c7?16:8)b8;++Y){A ac=b1 bK 18),H),D=e9-ac+1);
db(ju(O,D,D+ac-1,c7?b1 11,13):11,h,aA,aE,Y%4));}}gg q1(bC,k1{B(H<14 ly ej y bO){r fa=hO(O,h,20);A bN=c((A)fa b,c7?6:3),nL=bN+(c7?4:2);dP aL;aL.eL(48);df<nL cO C){A v=bK b1 22,c7?44:34));A D=C<bN?dU(fa[C]-v/2+b1-4,4),1,H-v+1):e9-v+1);rd B(l5(O,aL,h,Z,48,hX}
B(H>20 b8)df<(c7?2:1)b8;++C){A ac=C?b1 bK 40),H):H,D=C?e9-ac+1):1;B(l5(O,ju(O,D,D+ac-1,c(ac,b1 18,30)),h,Z,aE,C),h,Z,56,hX gg js(bC dl br,dp&aE,V c7){ej;G e6 B(jy&&H>=6 b8){
B(si(oK*0.55)iw B(!bO&&H>=14 b8&&q1(oK*0.45)iw B((bO||eu>=60)b8&&sg(oK*0.45)iw B(bO&&H>=20 b8&&q1(O,h,a1 iw}B(!eP&&H>=10 b8&&(bO||eu>=20)&&sh(O,aA,h,a1 iw B(sj(O,aA,h,a1 iw T hm;ar rH(bC br,dp&aE){as s a8,gJ[g];bA(s hi r qN=bT&gO,A&h0,P&E){gO=h0=0 dh d9=s[J];
gJ[D]=J;B(J<aH[D])gO+=aH[D]-J fx J>a6[D])gO+=J-a6[D];}bc oY gJ[F]>=gJ[M])++h0;P dE=gu;E=0 dh d9=s[J];rO[D];}};A gO,h0;P E;qN(gO,h0,E);r j7=bT C,A N,P hK){T(hK>x?c2 hK-x)*a9*100.0 bD)+C*5.0+N*20.0;};G bs=j7(gO,h0,E),db=av()ae bq=0;!aN;++bq){B((bq&255)==0 cL>=a1)ap;
G am=c(1.0,(av()-db)/a(1e-4,a1-db)),hC=2.0*pow(2.5e-4,am);A D=e9),K=e9);B(D==K a0 bx(s[D],s[K]);A b6,fW;P aG;qN(b6,fW,aG);G bg=j7(b6,fW,aG);B(bg<=bs||aE.r6()*hC<bs-bg){gO=b6;h0=fW;E=aG;bs=bg y gO&&!h0&&E<=x&&fc(s)){O.cq(s);T;ca bx(s[D],s[K]);}
ar ne(bC,G rL,dp&aE,G to=1.0,G tp=1.0 dl=Z){G db=av(),oo=rL-db;B(oo<=0.002||H<=2)T;r lZ=bT F){T dm[dy[F][aE.ps(d3[F])]];};r iZ=bT F){T dm[f1[F][aE.ps(cd[F])]];};G i2,mK;B(aA){i2=a(1.0,0.02*(G)x/a(1,H));mK=1e-4 bz{G cx=a(kI*0.55,kK*0.7),hu=hv(dc);cQ c3 ae hb 350&&c3 b<180;
++Y)d9=e9),F=bU,E;B(d3[F]&&(Y&1)){E=lZ(F)cD<D)++E cC cd[F]){E=iZ(F)cD>D)--E bz E=b1 aX,aQ)cD==D||E<aX||E>aQ a0 rh G i7=hv(k0)-hu;B(i7<-1e-9&&i7>-0.2)c3 a4-i7)p c3 b>=16){bL m=c3 b/2;cr(c3 an,c3 an+m,c3 by;cx=c3[m]*0.55;}cx=dU(cx,8e-5,0.04);i2=cx*to;
mK=c(i2*0.4,a(1.5e-7,cx*0.002*tp));}G kW=eT,h4=aj>x?a(50.0,eT*4.0):a(18.0,eT*2.0),pA=bE mX=0.0;r rG=c1){P h1=cS+ep;pA=h1>0?log((G)h1):-30.0;mX=h1>0?1.0/(G)h1 bD;};rG();r e2=c1 il->G{B(aA)T-(G)E;
G i=c2 n-ep)*mX,gQ=(mX>0.0&&eZ(i)<0.04)?(pA+i*(1.0-i*(0.5-i/3.0))):(cS+n>0?log(c2 cS+n)):-30.0);G Y=kW+h4*(c2 E-x)*a9);T gQ-a9*(G)E m1 q-(Y>0.0?0.5*Y*Y/h4 bD);};G jO=e2(dc),hC=i2,nv=log(mK/i2),mq=0.0;A f4=0;P aJ=aj;as ce a8;B(aA)bA(ce hi r jH=c1 gV)->V{G qA=e2(k0);
T qA>=jO||aE.r6()*hC<qA-jO;};r mb=c1){B(aA){jO=-(G)aj;B(aj<aJ){aJ=aj;bA(ce hi ca{rG();jO=e2(dc);}d4)fA};r qn=c1 fK)oN||(E>K?E>a6[dj]:E<aH[bU]))T;lh,ls;P b5;gr(O,fo;B(jH(gW.hJ(jz)){O.gH(fo;mb();}};A c9=360,cy=620,jN=860,tX=jN+(f6>0.65?160:(f6>0.35?65:20));
V fS=jy;P dK=ep;A mE=(A)jG b;r nS=c1){T rt);};r pG=bT F,A&f,A&k){f=aX;k=aQ;B(cI){aO(e,cW[F])B(el+1>f)f=el+1;ln B(el-1<k)k=el-1;}};aD ax=fS?hO(O,ij,44):aD{};z(a2 bq=0;;++bq){B(aA&&aj<=x)ap y aA&&(bq&63)==0){mq+=c2 aj-x)*a9;++f4 p(bq&4095)==0){G ea=av();B(ea>=rL)ap;
G am=(ea-db)/oo;hC=i2*exp(nv*am)y aA&&f4>0){G mm=mq/f4;mq=0.0;f4=0;kW=dU(kW+0.35*h4*mm,bE 500.0);B(mm>0.0||(am>0.88&&aj>x))h4=c(1e7,h4*(am>0.88?2.8:1.7))fx mm<-0.015)h4=a(8.0,h4*0.82);
jO=e2(dc)p fS&&(bq&16383)==0)ax=hO(O,ij,44)y aA&&(bq&65535)==0&&llabs(ep-dK)>a(5000LL,(cS+dK)/25)){dK=ep;ig(ij);}}A cm=at tX);B(cm<c9)d9=nS(),F=bU,f,k,E;pG(F,f,k);B(f>=k a0 B oJ F])){B oR[F]){E=lZ(F)cD<D)++E bz{E=iZ(F)cD>D)--E p E<f||E>k)E=b1 f,k)bz{A r2=at 2)?H:bK a(8,eu/2));
E=b1 a(f,D-r2),c(k,D+r2));}qn(D,D,E)cC cm<cy)d9,K,E=-1,kE=at 100),aq=(A)ax b;B(fS&&aq&&kE<28){A d0=ax[at c(aq,18))],i=w d0]y cd[i]a0 A N=iZ(i);B(N>d0+1){D=d0+1;K=N-1 cC N<d0){A m=aq>=2&&!at 2)?ax[at aq)]:b1 N,d0-1);D=N;K=(m>=N&&m<d0)?m:b1 N,d0-1);E=d0 bz fM cC aq>=3&&kE<60){
A gv=at 100)<70?c(aq,18):aq,d0=ax[at gv)],hT=ax[at gv)];B(d0==hT a0 B(d0>hT)bx(d0,hT);D=d0+1;K=hT bz{A aU=at 100),ab=b1 2,a(2,c(H-1,aU<45?5:(aU<78?20:a(2,H/3)))));D=e9-ab+1);K=D+ab-1;}A F=bU,M=dj cD<1){B oJ M])){B oR[M]){A N=lZ(F);E=N>K?N:N+1 bz{A N=iZ(M);
E=N<D?N:N-1;ca E=(aq&&!at 2))?ax[at aq)]:b1 aX,fL);}qn(D,K,E)cC cm<jN)d9=nS(),F=bU,f,k;pG(F,f,k);B(f>=k a0 A K=(!at 5)&&D<k)?D+1:(oJ F]))?(oR[F])?lZ(F)+1:iZ(F)-1):b1 f,k));B(K<f||K>k||K==D a0 B(D>K)bx(eo;B(K>a6[bU]||D<aH[dj]a0 P b5;mf(O,dd;B(jH(gW.nI(eo){
O.n4(dd;mb();ca d9=nS();B(D>=H a0 A gv=bK a6[bU]);B(gv<=D a0 A K=(fS&&f6>0.45&&at 100)<70&&D>1&&cd[w bR])?iZ(w bR):b1 D+1,at 2)?c(gv,D+a(4,c(60,eu))):gv);B(K<=D||K>gv||D<aH[dj]a0 P b5;qM(O,dd;B(jH(gW.kg(eo){O.pZ(dd;mb();}a3 aA){
B(aj>aJ)O.cq(ce)cC aN&&eN>=e5*0.94L))eT=dU(0.5*eT+0.5*kW,bE 200.0);bh eT*=0.5;ar tc(bC br,dp&aE){d4)T;ii(O,l,c(a1,bV 0.14),l);d4)T;js(O,l,c(a1,bV 0.14),aE,l);d4)T;ne(O,a1,aE,1.0,1.0,l);d4){fA T p av()<a1)ii(O,l,a1,l);ar t4(bC,dp&aE,A nn){B(H<8||nn<=0)T;
B(bO&&f6>0.5&&H>=16&&at 3)==0){A eV=b1 2,H/3),bw=b1 eV+2,2*H/3),pn=b1 bw+2,H-2);as aP a8;lr A m=1;eJ(J,eV)lz;aC(J,pn+1,H)lz;aC(J,bw+1,pn)lz;aC(J,eV+1,bw)lz;P dg;hY aP,dg,aF);B(aF&&aG<=(P)(x*1.04)){O.cq(aP);B(aG m0,dg);T;}}A n3=0,mE=(A)jG b;P pz=(P)(x*1.04)ae hb nn*14&&n3<nn;
++Y){P b5 y eP&&!at 2)){A ab=b1 1,c(a(1,H/6),30)),D=e9-ab+1),K=D+ab-1,E=b1 aH[bU],a6[dj])cD>=D&&E<=K a0 lh,ls;B(O.hJ(jz)){gr(O,fo;B(aj+b9<=pz){O.gH(fo;d4)fA++n3;}ca d9=rt-1);A F=bU,k=bK aQ);B(cI)ln B(el-1<k)k=el-1;B(D>=H||dJ[F]||k<=D a0 A K=b1 D+1,k);B(dJ[dj]a0 B(O.nI(eo){
mf(O,dd;B(aj+b9<=pz){O.n4(dd;d4)fA++n3;}}}}ar id(fy){aW char dB[1<<16];char*N=dB dh{B(J>1)*N++ =' ';A M=eG+1,jw=0;char Y[8];bP(M){Y[jw++]=(char)('0'+M%10);M/=10;}bP(jw)*N++ =Y[--jw];}*N++ ='\n';fwrite(dB,1,(bL)(N-dB),stdout);}dL gm{k4>W oS;V aF=Z,ey=Z;c0 b4=-1;
A dt=0;};dL pO{G ci,t6;};dL pN{G ci;o A*iS;};G ou ga,A,ad*N){A d=*(o A*)N;T d==0?-(G)aQ*1e6-m5 1?(G)aX*1e6+m5 2?-(G)m5 3?(G)m5 4?-k7:k7;}G tF ga am,A J,ad*N){d6 E=*(o pO*)N;T(am<H?aw(am,F,E.ci)bD)-E.t6*0.002*k7/H+(aQ-J<5?1e-4/a(1,aQ-J+1)bD);}G tD ga am,A,ad*N){
d6 E=*(o pN*)N;T((am<H&&E.iS[am]==F)?10.0 bD)+(am<H?aw(am,F,E.ci)bD)-0.0004*(aZ?k7:0.5*(aX+aQ))/H;}G tG ga,A,ad*N){T-k7+((dp*)N)->kM()*100.0;ar s0(gY,o A*D,A dt){gm S;S.W[0]=S.W[fv;bA(&S.W[1],D+1 hk S.dt=dt;kH(oQ,S.aF)y S.aF)T;S.ey=S.E<=x;B(S.ey){S.b4=ew(S.n,S.q,S.E);
go(oQ);}aI a4 cv(S))b0 V sH(o gm&D,o gm&K){B(D.ey!=K.ey)T D.ey>K.ey;T D.ey?D.b4>K.b4:D.E<K.E;ar nl(gY){z(bL C=1;C<aI b;++C){gm gP=cv(aI aa;bL Q=C;bP(Q>0&&sH(gP,aI[Q-1])){aI[Q]=cv(aI[Q-1]);--Q;}aI[Q]=cv(gP);}}bi P nd(gY,o aD&fe,G ci,A dt,G cb,cQ*oF fw,cQ*oG fw){
hc>=cb)T-1;aD g8 y nD(fe,ci,bE g8,cb,-1,-1,oF,oG))T-1;P qZ=0;df+1<H;++C)qZ+=bl[g8 aT[g8[bJ];as aP a8;B(bO){lr az aP[bJ=g8[C];n8(aP);fr,dt);B(f6>0.7){g9(aP+1,aP+H+1);n8(aP);fr,dt+100);ca{as iS[g];eR(iS,iS+H,-1);df+1<H;++C)B(!eb[g8 aT[g8[bJ])iS[g8 aT=g8[bJ;
pN dE{ci,iS};B(jM(aP,l,tD,&dE,40,cb))fr,dt);}T qZ;ar ih(gY,o e8&tO,G c8,G cb,A dt,G jc){hc>=cb)T;as aP a8;lr A ib=1;z(d6 hQ:tO){aD ac;A tH=ib>1?aP[ib-1]:-1;B((A)hQ b<=1||!nD(hQ,c8,jc,ac,cb,tH,-1))ac=hQ;aO(F,ac)aP[ib++]=F p ib==H+1)fr,dt);ar sW(gY,G c8,G cb,o cQ&cA,o cQ&e0){
V qd=((A)cA b>=H&&(A)e0 b>=H);aW V mT[g];A o8=0;az{mT[C]=(c2 aV[C]*jv+ai[C]*iH)*a9<0.02);o8+=mT[C];}cQ ph=cA,pi=e0;r kw=c1 e8 hF,G ss,A dt,G jc,V tt=Z){B(!qd||hF b<2||av()>=cb)T;as i3[g];P c4[32],bm[32],lb[32],l3[32];G s1[32],iP[32],iR[32],jd[32]ae gM=0;gM<4 fI;
++gM){A bN=(A)hF b;B(bN<2||bN>32)ap;X(E,bN){c4[E]=bm[E]=0;aO(F,hF[E]){i3[F]=E;c4[E]+=ay;bm[E]+=b7;}}lb[0]=l3[bN-1]=0;cG(E,1,bN)lb[E]=lb[E-1]+c4[E-1];e3(E,bN-2,0)l3[E]=l3[E+1]+bm[E+1];V tj=(gM==0&&o8>0&&o8<H/2);e8 q9(bN);A cm=0;bc{X(E,bN)hj=iP[E]=iR[E]=jd[E]fC;
ge B(M!=F&&(!tj||!mT[M])){A E=i3[M];G h8=aw(M,F,c8)+ph[M],lF=aw(F,M,c8)+pi[M];B(h8>hj){iP[E]=hj;hj=h8 cC h8>iP[E])iP[E]=h8;B(lF>iR[E]){jd[E]=iR[E];iR[E]=lF cC lF>jd[E])jd[E]=lF;}A aJ=i3[F];G aq fC;X(E,bN)B(hj>-1e29){P sy=c4[E]-(i3[F]==E?ay:0),W=bm[E]-(i3[F]==E?b7:0);
G sP=(tt&&iP[E]>-1e29)?(0.5*(hj+iP[E]+iR[E]+jd[E])):(hj+iR[E]);G a7=sP-ss*a9*c2 b7*(lb[E]+(sy>>1))+ay*(l3[E]+(W>>1)));B(a7>aq){aq=a7;aJ=E;a3 aJ!=i3[F])++cm;q9[aJ]fE}hF a5 z(r&n:q9)B(!n cP)hF a4 cv(n))y cm)ak B(hF b>=2)ih(aI,hF gb,dt,jc);};e8 aL;df<H;){A Q=C+1;
bP(Q<H&&ai[bk aT*aV[bk cE==ai[bk cE*aV[bk aT)++Q;aL au bk+C,bk+Q);C=Q p aL b>=2&&aL b<=32){ih(aI,aL gb,31,0.0);B(aL b<=16){B(qd fI){A aB=H+1;cQ eS m2,0.0),hs,ht;aD h2;az{eS[(bL)C*aB+C]=1e18;X(Q,H)B(C!=Q)eS[(bL)Q*aB+C]=-aw(C,Q,c8);}eS[(bL)H*aB+H]=1e18;
B(jA(aB,aB,eS,h2,cb,&hs,&ht))az{ph[ir cA[C]+ht aa;pi[ir e0[C]+hs aa;}}kw(aL,1.0,30,bE Z);kw(aL,1.0,130,bE l);}en al:{2,3,4,6,8,12,16})B(al*3<=H fI){e8 cF;X(aK,al)cF au bk+aK*H/al,bk+(aK+1)*H/al);ih(aI,cF gb,32+al,0.25);B(al<=3 fI)ih(aI,cF gb,160+al,1.8);
B((al==2&&l1<e5*0.75L))||al==3||al==4||al==6||al==8){kw(cF,1.0,140+al,0.35,Z);B(al<=6)kw(cF,2.2,150+al,0.6,Z)p al==8)z(A j8=0;j8<3 fI;++j8){G sF=(j8==0?0.005:(j8==1?0.02:0.06))*(G)x;e8 kh;df<H;){aD hQ;P qX=0,qY=0,r3=0;bP(C<H)aM bk[C];P pa=ay*qY-b7*qX y hQ cP&&c2 r3+pa)>sF)ap;
r3+=pa;qX+=ay;qY+=b7;hQ fE++C;}kh a4 cv(hQ))p kh b>=2&&kh b<=40)ih(aI,kh gb,170+j8,0.4);}}ar sV(gY,G&c8,G cb){aD fe(H);iota(dF(fe),0);cQ cA,e0,l6,l7;G ka=c8;P hN=nd(aI,fe,ka,20,cb,&cA,&e0);B(hN>=0&&ka*c2 cS+hN)<0.94 fI){G f=ka,k=c(ka*25.0,dn(hN));
c0 pl=aN?cj:-1.0L ae kC(bO?7:4)&&k>f*(bO?1.015:1.05)fI;++bq)oU P qa=nd(aI,fe,bY,29,cb,&l6,&l7);B(qa<0)ap;B(bY*c2 cS+qa)<1.0)f=bY;bh k=bY it cj>pl){pl=cj;cA=l6;e0=l7;}}c8=sqrt(f*k);B(bO fI&&nd(aI,fe,c8,29,cb,&l6,&l7)>=0){cA=cv(l6);e0=cv(l7);
a3 bO&&aZ&&H>=20)sW(aI gb,cA,e0)y bO&&cI&&(iU||eu>H/2)fI){A o2=*max_element(gL,gL+H);B(o2>=1&&o2<=30){e8 dK(o2+1);az dK[gL aT a4 C);ih(aI,dK gb,56,aZ?0.2 bD);}}}V lX(o A*gz,o A*iW,G h);bi ad sX(gY,G c8,V eQ,dp&aE){as aP a8,i4 a8;
G fN=d5*0.56,bV(fV<=64?c(0.95,eI*0.25):c(1.32,eI*0.34)))y bO&&eQ ha{G ce=aN?dn(dO):c8,nt=0.02 oS;V lE=Z;r oh=c1 G dW,G cl,A nF,V hy,A tr,G sn,A sR,V fj,A*pm fw){hc>=fN j V F=Z;G on=0.0 y qV(dW,2.0e-6,cl,nF,hy,aP,bd,fN,&F,sn,sR,fj,&on)j nt=a(0.008,on)cD>x&&aZ){
sc(aP);hY aP,bd,aF);}fr,tr);lE=F;B(pm)bA(pm,aP ik aY};B(fV<=64){A hI=dU(450000/a(1,H*a(8,fV)),220,900);G nx=aZ?0.5 bD;V fX=fz aZ?a9 bD,hI,l,70,nx,1,Z,i4);G hr=nt;lk;A fi=hI y lE ha{G ba=fN-av();fi=dU((A)(hI*(ba*0.45/hr)),hI+120,fV<=40?18000:4000);
fX=fz aZ?a9 bD,fi,l,71,nx,2,Z,i4)||fX;lk p fX&&lE&&E<=x ha{G kc=dn(n);V tP=(x==ex)ae kC 3 cL<fN;++bq){B(!oh(kc,a9,a(3000,fi),tP,73+bq,bE 0,Z)||!lE||E>x)ap;G bv=dn(n);B(eZ(bv-kc)<=kc*1e-7){jp=l;ak kc=bv;a3!jp ha{A nG=dU((A)(hI*((fN-av())*0.85/hr)),220,c(fi,2400));
B(fz aZ?a9 bD,nG,l,72,nx,2,l)&&fX)lX(i4,aP,ce);B(aZ ha{fz a9*3.0,c(1100,hI*2),l,76,1.0,2,Z)it eN>=e5*0.96L)ha fz a9*10.0,c(900,hI*2),l,77,1.0,2,Z);}ca{A hH=cz?320:(fV<=120?640:380);G lM=aZ?(cz?a9*5.0:a9)bD;G sm=aZ?(cz?0.0:0.75)bD;V fX=fz lM,hH,l,70,sm,cz?0:1,Z,i4);
G hr=nt;P sf=E;lk;hc<fN){G ba=fN-av();A ow=(A)(hH*(ba*0.45/hr));G q8=cz?((!fX||sf>x)?lM*1.8:a(a9,lM*0.65)):lM;G q7=aZ?(cz?0.0:1.0)bD;A fi=hH;B(cz||ow>=hH+60){fi=dU(ow,cz?(hH+80):(hH+60),cz?900:1600);fX=fz q8,fi,l,71,q7,cz?0:2,Z,i4)||fX;lk;}G r5=fN-av();B(r5>=hr*0.45){
A nG=dU((A)(hH*(r5*0.85/hr)),180,c(fi,cz?700:1200));B(fz q8,nG,l,72,q7,cz?0:2,l)&&fX)lX(i4,aP,ce)p aZ&&!cz&&aN&&eN>=e5*0.96L)ha fz a9*3.5,c(800,fi),l,76,1.0,2,Z);}a3 aI cP){gm S;S.W[0]=S.W[fv;az S.W[bJ=f8[C];kH(oQ,S.aF);aI a4 cv(S));}nl(aI)y aN){pt(l,d5*0.52,bV 0.15));
mZ();B(cI)pC(d5*0.56,bV 0.12));G jj=d5*0.62,bV 0.22)ae m=0;m<3 cL<jj;++m){A d=m==0?4:(m==1?2:5);B(jM(aP,m<2,ou,&d,128,jj))fr,80+m);}nl(aI)ae aU=0;!aN cL<eI*0.90;++aU){A dI=c(aU,(A)aI b-1);lt aI[dI].W fF)y aI[dI].aF)rH(O,d5*0.94,bV 0.6),aE);bh{tc(O,d5*0.90,bV 0.45),aE);
d4&&fc(O.W))ap;B(aU>=2&&!aN)rH(O,d5*0.94,bV 0.6),aE)p aU>=6&&!aN cL<eI*0.88&&jM(aP,l,tG,&aE,32,d5*0.90,bV 0.08))){fr,85+aU);nl(aI);}a3 aN&&aZ&&eN>=e5*0.988L)){G aq=bE hu=hv(dO,n7,0);z(d6 bF:aI)B(!bF.ey&&bF.aF&&bF.E>eN){G pH=c2 bF.E-eN)*a9,i7=hv(bF.n,bF.q,0)-hu;
B(pH>1e-4&&i7>0.0)aq=a(aq,i7/pH);}eT=dU(aq-1.0,bE 40.0);B(eN>=e5*0.995L))eT=a(eT,3.0);}bS lX(o A*gz,o A*iW,G h){as gK a8,mt[g][2],nr[g][2],aP a8;aW P cF[g][2],dq[g][2],aJ[g][2];aW hR g7[g][2],bX[g];A d=0,bB=0;gK[0]=0;a2 qv=0,gF=0,es=0,dT=0 dh{qv^=kr[gz[J]];
gF^=kr[iW[J]];es+=nR[gz[J]];dT+=nR[iW[J]];B(qv==gF&&es==dT)gK[++d]=J p d<2 j P pF=gu;X(C,d){A f=gK[C]+1,k=gK[bJ;k5 B(gz[J]!=iW[J]){++bB;ak X(E,2){o A*m=E?iW:gz;P dE=pF,pE=0,hP=0,f5=0;k5 aM m[J];pE oO B(J<k){hP+=bl[F][m[J+1]];f5+=c5[F][m[J+1]];}}cF[eg=hP;dq[eg=f5;
aJ[eg=pE;mt[eg=m[f];nr[eg=m[k];}k5 pF+=ai[gz[J]]p bB<2 j lr ej;c0 cX=aN?cj:-1.0L;r nZ=c1 G cl,P&cY,V&e4)->V{G aS[2];X(E,2)aS[E]=h*(G)cF[0][E]m1 dq[0][E]-cl*(G)aJ[0][E];cG(C,1,d){G o7[2];X(E,2){G jY=aS[0]+aw(nr[C-1][0],mt[eg,h),jZ=aS[1]+aw(nr[C-1][1],mt[eg,h);
g7[eg=jZ>jY;o7[E]=a(jY,jZ)+h*(G)cF[eg m1 dq[eg-cl*(G)aJ[eg;}aS[0]=o7[0];aS[1]=o7[1];}A hK=aS[1]>aS[0],fP=0;e3(C,d-1,0){bX[C]=(hR)hK;fP|=1<<hK;B(C)hK=g7[C][hK]p fP!=3){cY=0;e4=Z;ec}X(C,d)bA(aP+gK[C]+1,(bX[C]?iW:gz)+gK[C]+1 fp(gK[bJ-gK aa);P cw,gq;hY aP,cw,gq,cY,aF);
e4=aF&&cY<=x;B(e4){go(aP,cw,gq,cY);c0 b4=ew(cw,gq,cY);B(b4>cX){cX=b4;cM}}T aF;};P cY=0;V e4=Z;B(nZ(a9,cY,e4)&&!e4&&cY>x){G f=a9,k=a9*2.5 ae S=0;S<10&&!e4;++S){nZ(k,cY,e4)y e4){f=k;k*=3.0;a3 e4)X(S,6)oU nZ(bY,cY,e4);(e4?k:f)=bY;}}T hm;ar sY(gY,G c8,V gM,dp&aE){
B(gM)ig(aN?dn(dO):c8);A cx=(!aI cP&&aI[0].ey)?aI[0].dt:0;bW<k4>>gD;B(aN)gD a4 iy);z(d6 bF:aI){B(!bF.ey&&aN a0 V aF=l;z(d6 S:gD){A t=0 dh t+=(S[J]!=bF.eG);B(t<a(4,H/10)){aF=Z;ap;a3 aF){gD a4 bF.W);B(gD b>=4)ap;a3 gD cP)gD a4 aI[0].W);bW<m6<c0,k4>> >bG;r le=c1 o bC){
B(aj>x)T;G dW=ij;z(d6 q:bG)lX(O.W,q.cc fF,dW);c0 b4=ew(dc);A so=a(6,H/15),km=-1,fg=H+1,iK=-1;X(C,(A)bG.dR()){A t=0 dh t+=(bG[cN[J]!=bQ);B(t<fg){fg=t;km=C p iK<0||bG[C].dH<bG[iK].dH)iK=C;}r fP=c1){k4>D;D[0]=D[fv;bA(&D[1],&w 1]hk T make_pair(b4,D);};B(fg<so){
B(km>=0&&b4>bG[km].dH+1e-12L)bG[km]=fP()cC(A)bG b<6)bG a4 fP())fx iK>=0&&b4>bG[iK].dH+1e-12L)bG[iK]=fP();};G pr=d5*0.54,bV 0.24);z(bL C=0;C<gD b cL<pr;++C){G bj=c(pr,bV(C?0.045:0.12));lt gD[C]fF);d4){ii(O,Z,bV(bj-av())*0.55,Z);js(O,Z,bj,aE,Z);le(O);a3 aN&&gM)ig(dn(dO));
V n5=((cx>=20&&cx<60)||(cx>=120&&cx<180))&&bO&&!aZ;V nh=(ex>=e5*0.997L))||(i1>H/2)it((!n5&&!eP&&!nh)||f6>0.65)cL<eI*0.72){G p2=c(0.42,(eI-av())*0.28);B(p2>0.04){lt de);ne(O,bV p2,aE,0.55,0.30);d4 cL<eI-0.05){ii(O,Z,d5-0.04,bV 0.08),Z);le(O)p gM)ig(dn(dO));
}}G rD=(n5||nh)?0.06:(eP?0.16:0.22),cB=(n5||nh)?0.12:(eP?0.28:0.45),jD=eI-0.01;gi s;s.cq(aN?de:aI[0].W fF);P dK=dO;c0 lH=cj;A aL=0,ie=0;G tv[]={0.30,0.70,1.35};A jw[]={0,3,7};bP(av()<jD){++ie;G gQ=jD-av();B(gQ<0.012)ap;G bj=c(0.24,gQ),jt=bV bj;B(aL>=2&&ie%3==2&&bG b>=2){
aD kQ;X(C,(A)bG.dR())B(!aN||bG[C].dH>=cj*0.985L)kQ a4 C);B(kQ b>=2)s.cq(bG[kQ[at(A)kQ b)]].cc fF)fx aN)s.cq(de)cC aN)s.cq(de);A f7=(ie-1)%3,eW=jw[f7]+(aL>=3?c(10,aL):0);B(eW>0&&ie>1)t4(s,aE,c(eW,a(4,c(20,H/8))));G kO=(aL>=3&&ie%3==0)?a(cB,0.42):cB;c0 sa=cj;
B(kO>0.04)ne(s,bV bj*kO,aE,tv[f7],0.25);V fb=aN&&cj>sa+1e-12L;c0 sb=cj;B(s.ix<=x cL<jt){ii(s,Z,bV(jt-av())*0.50,aL>=2||ie==1);js(s,Z,jt,aE,l);le(s)cC aN cL<jt){s.cq(de);js(s,Z,jt,aE,l);le(s);}V h8=aN&&cj>sb+1e-12L;
B(fb||(kO>=0.12&&h8&&eW>0))cB=c(0.65,cB*1.25+0.06)fx kO>0.04)cB=a(rD,cB*0.78);B(h8&&!fb&&!eW)cB=a(rD,cB*0.88)it cj>lH+1e-12L){lH=cj;aL=0;B(gM&&llabs(dO-dK)>a(2000LL,(cS+dK)/50)){dK=dO;ig(dn(dO));ca{++aL;B(aN cL<jD){s.cq(de);ii(s,Z,c(jD,bV 0.05),aL%2==0);
js(s,Z,c(jD,bV 0.06),aE,l);B(cj>lH+1e-12L){lH=cj;aL=0;a3 aL>=8)aL=0;}}as aP a8;B(bO&&aN){bA(aP,de ik n8(aP);fc(aP)p aN){P bd lo(de,bd,aF)){aN=Z;z(d6 bF:aI)B(fc(bF.W fF))ak}}}A main(){using namespace tk;pQ=mG::now();aW sM fO;H=(A)ed;B(H<=0)T 0;gu=ed;x=ed;c6=(H+63)>>6;
a9=1.0/(G)x;az{pS[C]=fO.nz();ai[C]=ed;aV[C]=ed;kJ[C]=ed;cS+=pS[C];ol+=aV[C]*gu+kJ[C]*ai[C];jv+=ai[C];iH+=aV[C];}mL=cS+100000LL*(H-1);az X(Q,H)bl[eB=fO.nz();az X(Q,H)c5[eB=(cJ)fO.nz();kX=(A)ed;oE.fY(kX);X(C,kX)aM(A)ed-1,M=(A)ed-1;oE[C]={F,M};cg kB;cW[M]fE}
az{oC[C]=aH[C]=(A)ed;oD[C]=a6[C]=(A)ed p H==1){A N[3]={1,0,1};id(N);T 0 p H==2){A eV[4]={2,0,1,2},bw[4]={2,1,0,2};fc(eV);fc(bw);id(aN?de:eV);T 0;}dp aE(0x2291A20261217ULL^(a2)(H*1000003+kX)^(a2)x);az{kr[C]=aE.lA();nR[C]=aE.lA();}iota(bk,bk+H,0);dN(bk,bk+H,kq);
{P dE=gu;l1=0;az aM bk[C];g5[F]=C;l1 oO}}aZ=(G)jv*(G)iH*0.1*a9>0.03;pt(Z,d5*0.08,0.25));mZ();P iE=0;az iE+=a6[C]-aH[C]+1;eu=(A)(iE/H);mQ=(eu<=a(12,H/5));fV=0 dh{A E=0;az B(aH[C]<=J&&a6[C]>=J)++E;fV=a(fV,E);}iU=l;df<H&&iU;++C)B(oC[C]>1||oD[C]<H)iU=Z;bO=!cI&&iU;
G qj=lm 50000LL*(H-1)));{G r8=0,r9=0,rB=0,ck=1e30,bH fC;A b2=0,dv=H>200?2:1;df<H;C+=dv)z(A Q=C+1;Q<H;Q+=dv){G D=aw(C,Q,qj),K=aw(Q,C,qj);r8+=D+K;r9+=D*D+K*K;rB+=eZ(D-K);ck=c({ck,D,K});bH=a({bH,D,K});b2+=2 p b2){G d=r8/b2,ky=sqrt(a(bE r9/b2-d*d));kK=ky>1e-12?ky:(bH-ck);
f6=ky>1e-12?dU(1.0-(rB/(b2/2))/(1.5*ky),bE 1.0)bD;}}V eQ=(kK>1e-12)y eQ){df<H&&!eQ;++C)X(Q,H)B(C!=Q&&(bl[eB||c5[eB)){eQ=l;ap;a3 H<=18||fV<=14){tl(tM,d5*0.50,1.5))it jp){id(de);T 0;a3 cI)pC(d5*0.20,bV 0.35));bh az j3[C]=g5[C];B(eQ)sG();bW<gm>aI;A aP a8;G ot=d5*0.22,bV 0.30);
bA(gt,cI?f8 fF:bk hk V qb=Z;X(C,6)B((C<4||cI)&&(C<2||av()<ot)&&jM(aP,!(C&1),ou,&C,C<2?0:64,ot)){fr,C+1);B(C==4||(!qb&&C==0)){bA(gt,aP+1 hk B(C==4)qb=l;a3 cI&&aZ)p3();P q4=0;az{kT bH=0;X(Q,H)B(!eb[eB)bH=a(bH,bl[eB);q4+=bH;}G c8=dn(q4);B(eQ){ig(c8);G t7[]={
bE 0.25,1.0,4.0,16.0}ae dA=0;dA<(aZ?5:2)cL<eI*0.22;++dA){pO dE{c8,t7[dA]};B(jM(aP,l,tF,&dE,32,eI*0.25))fr,10+dA);a3!eQ&&aN&&eN<=ex){id(de);T 0;}G cb=d5*0.30,bV 0.50);B(eQ fI)sV(aI gb);sX(aI,c8,eQ,aE)it jp){id(de);T 0;}sY(aI,c8,eQ,aE);id(aN?de:aI[0].W fF);
T 0;}
