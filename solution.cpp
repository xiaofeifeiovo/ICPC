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
#define bW __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bW __attribute__((noinline))
#else
#define bW
#endif
#define B int
#define A if
#define F double
#define Q return
#define Z false
#define W bool
#define af vector
#define i true
#define d min
#define cR size
#define a2 for
#define b max
#define j const
#define h auto
#define s else
#define a1 push_back
#define bF break
#define hr continue
#define am void
#define ah static
#define kX pair
#define rU begin
#define j7 clear
#define aD emplace_back
#define hp long
#define cJ second
#define ev inline
#define cI size_t
#define gl sizeof
#define oW data
#define gm first
#define bN while
#define bf memcpy
#define oY empty
#define oZ end
#define rV move
#define cn swap
#define cf sort
#define ci nth_element
#define ck reserve
#define cl struct
#define d3 fill
#define gn __builtin_ctzll
#define dJ int16_t
#define fS clamp
#define gu memset
#define fW resize
#define hP __builtin_popcountll
#define oa assign
#define h8 int8_t
#define iU constexpr
#define jh uint8_t
#define kr __builtin_ctz
#define X(i,n) for(int i=0;i<(n);++i)
#define aW(i,a,b) for(int i=(a);i<=(b);++i)
#define aM(i,v) for(int i:v)
#define eS(i,n) for(int i=1;i<=(n);++i)
#define bz(v) v.begin(),v.end()
#define co(i,a,b) for(int i=(a);i<(b);++i)
#define dL(i,a,b) for(int i=(a);i>=(b);--i)
#define at af<kX<B,B>>
#define dT O.hq,O.dx,O.j9
#define bg 1,bq,bp);eu
#define au &&c9()<v
#define bv &&c9()
#define lp 1,bq,bp);
#define fG k=cv(O.hq);
#define ap O.j9
#define Y .cR()
#define ei bq,bp,bS)
#define g )Q Z;
#define ej bq,bp,bS
#define dW ,gl(B)*(E+2));
#define p O.V[
#define fH (P)((hp F)aA
#define d8 B D,B K
#define av }bW am
#define aC .rU()
#define dX ,gl(B)*
#define d9 a2(B C=0;C
#define dY ;af<kX<F,B>>
#define b4 X(C,E)
#define al ;}bW W
#define aE [l+2]
#define kC !aV&&(kc>1e-12||jE>1e-9)
#define aG .j7();
#define cO std::rV
#define eH {B N=O.dD
#define ds oX(aZ,aT
#define qx G+=aS[D]*cx+hy[D]*ac[D];cx+=ac
#define kD F&k,F v,df&a6,W bE)
#define bO ac[H]
#define dp a6 .j8(1,E
#define dV cB,br,aN
#define bB a6 .j8(
#define bh p J]
#define aL a9[H]
#define aP aF[H]
#define bi m,o,G
#define bj aS[H]
#define dq A(ap<=aA
#define qw k*(F)bq-2.0e-6*(F)bp-aQ*(F)bS
#define io fO,dE,aK
#define ao a6 .et(
#define ft )){hs=i;fG}}
#define bk hs=i;
#define ln B fO=G>K?D:G,dE=G>K?K:D-1
#define bP p D]
#define dr ;eS(J,E)
#define bw X(H,E)
#define bl C].cJ
#define aX {B H=
#define b3 eR&O
#define fF aW(J,D,K)
#define kB O.hq+bq,O.dx+bp,ap+bS
#define lo .f[cS];e;e&=e-1){B
#define a4 af<B>
#define cN [&](B
#define in B H,B,B,am*){Q
#define hb P bq,P bp,P bS)
#define dn jC.oW()
#define gT jA(O.V,dT);
#define ae ;a2(B
#define a0 0.0,
#define hc (cS<<6)|gn
#define dU .oW()
#define cp X(C,J)
#define cQ .oZ())
#define ls hq+=bq;dx+=bp;j9+=bS;jH
#define dc af<af<B>>
#define aq bF;}
#define is jA(O.V
#define bD ah B
#define kF aT[0]=aT[E+1]=E
#define dd jB[(cI
#define it dO,cc))Q i;A(
#define bo D-1]
#define ek fQ.rX()
#define kG X(cS,bT)a2(a5
#define iu ,P&bq,P&bp,P&bS)
#define gV aB);A(!aB
#define bQ [l+1]
#define cY A(c9()
#define gW E+1]=E
#define fu af<go>&aZ
#define tx {m+=c2[D][V[J+1]];o+=cL[D]
#define eK W hs=Z
#define aH [C]]
#define c7 ;}s A(
#define oG (fR&&ao 100)<72&&(d6[H]||ca[
#define gX c;c&=c-1)
#define qy bg(V[bo,V[D],-bg(V[K],V[K
#define b0 ;}}A(
#define cr H][M]
#define lq bO*aS[M]-ac[M]*bj
#define az ;}ev
#define ip P m,P o,P G)
#define bm hp F
#define tw B D=V[J];qx[D];A(J<E)tx[V
#define eJ D,K,ei
#define oC {A(G<1||G>E||(G>=D&&G<=K)
#define cP .rW();
#define lr 1.0/b(1.0,(F)(cT+
#define bn C+1]
#define dA dD[f]
#define iq aM(M,e0[H])
#define bV 0.0)
#define gU rY,g0,fz
#define oD ,F k,F dy,W aV,F gL,F v)
#define c6 J-1]
#define ir O,D,K,g1,k
#define dZ 1ULL<<
#define da K-D+1
#define dt G<=aA
#define oE aM(M,(cm?cb[H]:d7[H]))
#define db -1e30
#define cF .oY()
#define oF =-f;mC=b(mC,fabs(f));}
#define r ;}A(
#define fI F k,F
#define o8 >>30))*0xbf58476d1ce4e5b9ULL
#define o9 .f[cS]&~T.jG.f[cS])
#define oA ((!ao 2)&&d6[H])||!ca
#define kE array<B,l+2
#define eI ht[H]
#define cq O.hq
#define oB O,k,d(v,c9()+(v-c9())
#define tv P cx=hv,G=0,m=0,o=0
#define bC c9()+
#define el fP[M]
#define ly aM(f,cb[V[J]])
#define lz .eg(fP[H],bT);
#define oM gu(g1+D,0,gl(char)*
#define dB q[1]
#define fx .a1(H);
#define gb X(C,x)
#define oN V[bo,V[K+1],bg(V[G
#define cZ au;++
#define kP mB(O,io,ei;
#define kQ aW(J,t,a7)
#define oO ;bN(G>='0'&&G<='9'){
#define em C][G]
#define ct d(eT
#define m0 X(M,E)A(H!=M
#define dw p K]
#define iw fP[H].by
#define ix oa(b6,0)
#define en b8,cA
#define bR [&](
#define cG Q i;
#define iy (F)jD[H]
#define iz rb(aZ,gs,
#define r2 aW(H,0,E)aW(M,0,E)
#define j2 ;W aB;gp
#define m1 ;a2(j h&cK:aZ)
#define du J+1]
#define oL ,nullptr,128,gt))ds,
#define kK V+D,V+K+1
#define kL bf(bM,O.V
#define lu T.m,T.o,T.G
#define kM b(1e-4,jE*
#define b5 d(E,
#define eL q[0]
#define iv G=hu()
#define kN )c1[dg++]=
#define lv a2(B S=0;S<d(
#define lw ;a2(cI C=0;C<
#define w )hr;
#define fJ bv<cA
#define cs ;A(G
#define eM V[J]
#define fv .by(H)
#define hd ][S]];A
#define gY a=0;a<
#define dv O.dD
#define fw fy[C]
#define gZ kZ[C]
#define ga ka[C]
#define lx ,aK=G>K?G:K
#define kO ,dP,ew,aI
#define r1 b(0LL,mF(H,t)-kd[H])+b(0LL,mF
#define qz aM(M,(cm?cb[bY]:d7[bY]))--f6[M
#define r0 eL>dB){cn(eL,dB);cn(aJ[0],aJ[1
#define oH aa){P hw=0,hx=0;
#define oI P f5=aa?g2[H]:0;
#define kH H].a1(M)
#define kI 1;kb=i;}
#define kJ kY(t,a7,
#define oJ (O,aV,k,v,a6,bE)
#define lt O.mG(io,ei;
#define oK ,P&d1,P&gv,P&cW
#define z ;A(!
#define ge eU*0.5
#define rE bG&eD,B eh)j{a5 D=0;X(C,eh)D|=
#define hf )==0 bv
#define eN q[2]
#define eO T.cU
#define eP T.ce
#define bx ].gm
#define eQ a9[M]
#define hg -dy*(F)
#define gf C][S]
#define er ,W aV
#define de {B D
#define hh nullptr)
#define m7 fU,aa?aQ:a0
#define rF =O;(gM?f4[H]:eC[H])[bL++]=cw
#define rG =-(aK-dy*((F)ga*dO+(F)gZ*jQ)
#define gg aS[M]
#define gh ac[M]
#define gi ex[C]
#define gj rZ[C]
#define oS J==E?jF[H][E]:
#define oT P m=0,o=0,G=0;
#define cu ++C)
#define es aF[M]
#define rH X(a3,(B)n.cR()){j h&T=n[a3
#define ty =ff[J][N];N=fg[J][N];}P bi
#define eo }a2(B
#define ep A((B
#define gc ra(aZ,
#define he .ey(H)
#define eq A(aV
#define oQ ;A(M>be){be=M;
#define m4 -2.0e-6*(F)
#define kS 1],-lp
#define fK }Q hs
#define kT re,rd,rc
#define m5 b1(H,M,k)
#define r6 &&!ag;++G)ag=kY(D+1,N-1,G)
#define tz ko);aM(H,a)jD[H]=dN++;Q;}
#define r7 eE)A(rf(O,D,G,aV)){ag=dM=
#define gd j B*V
#define fL d8,B G
#define oR A(cT+cq>0&&qw<=1e-13
#define r8 b3 er,kD{eK;F dz=ap>=fH*0.96L)?oc():aQ
#define r9 *expl(-(bm)G/(bm)aA)*expl(-2.0e-6L*(bm
#define rA kG e=eI lo M=hc(e)z eI.ag(el,bT))
#define rB od<=ob)t=fS(t,b(0,od),b5 ob))
#define rC a2(cI mD=0;mD<q Y;++mD)aX q[mD];
#define m6 (cw aC,cw aC+
#define rD ;dL(J,E-1,1){aT[J]ty j2(aT,bi
#define j5 b3,j at&
#define oP ;tv dr{tw[du];}}
#define dC 0.0;
#define j3 bD aT aE;
#define r3 aW(J,K+1,G)A(J-i1<aF[eM]g fF
#define r4 aY aG co(J,D,D+x)aY.aD(J,J);
#define m2 ||c9()>=v g
#define m3 ae c3=0;c3<
#define r5 +1],qy+1],-bg(V[G],V[G+kS
#define j4 ;A(aO&&
#define kR mE(aT,i,
#define m9 =cN H,B M){
#define oV aM(M,cb[H])A(
#define c8 ,F v
#define fM D,K)
#define rM cc&&dz>aQ*1.15&&ap<fH*0.995L)&&
#define rN b1(p c6,bh,k)+b1(bh,p du,k)
#define rO F dz=(ap>=fH*0.96L))?oc():aQ;
#define rP ,jB,fT,v)g W f7=i;cp A(fT[C]
#define kU ae D=1;D
#define rQ eH[f4[c]aH;W ag=Z;A(N>D+1)
#define rR r2 A(aB(H,M)){F f=jU(H,M);
#define kV ;B cM=d(
#define fN i;aq
#define mA aW(N,T,o)
#define kW X(a,x)
#define aw );}}
#define rS ){h a=b2;cf(a dU,a dU+a Y,tz
#define hk gr[H]
#define hl bL[J]
#define rT ,V,bi,v))bF;A(dt){fh(V);
#define hm n[0]
#define hn gq[C]
#define cH (F)(
#define gk cy[J]
#define ho (B H,B
#define hi (ei&&O
#define j6 <-1e17)
#define oU )ag=kY(N,q,D)
#define rI (i2>0&&mH>0)?jR[ao mH)]:dp
#define rJ (bh)?gB[hM++]:mI[hN++])=bh
#define rK (){char iv;bN(G&&G<=' ')iv;
#define m8 ,a6,bE))bk
#define rL ;X(C,x-1)an.a1(bu[bl);}
#define hj cd[C]
namespace sn{using namespace std;using P=hp hp;using a5=unsigned hp hp;using tA=uint32_t;using le=int32_t;using mJ=chrono::steady_clock;iU B l=500,sN=8,mL=64;mJ::time_point ol;iU F eT=(F)TIME_LIMIT_SEC;ev F c9(){Q chrono::duration<F>(mJ::now()-ol).count();
}cl sJ{ah iU cI on=1<<20;char K[on];cI C=0,fC=0;ev char hu(){A(C>=fC){fC=fread(K,1,on,stdin);C=0 z fC)Q 0;}Q K[C++]az P rX rK P M=0 oO M=M*10+(G-'0');iv;}Q M az le nl rK le M=0,ba=0;B y=0 oO M=M*10+(G-'0');iv r G=='.'){iv oO A(y<3){ba=ba*10+(G-'0');++y;}iv;
}}bN(y<3){ba*=10;++y;}Q M*1000+ba;}};cl df{a5 T[4];explicit df(a5 lJ=0x9e3779b97f4a7c15ULL){h gQ=[](a5&c){a5 dS=(c+=0x9e3779b97f4a7c15ULL);dS=(dS^(dS o8;dS=(dS^(dS>>27))*0x94d049bb133111ebULL;Q dS^(dS>>31);};X(C,4)T[C]=gQ(lJ);}ah ev a5 q8(a5 c,B J){Q(c<<J)|(c>>(64-J))az a5 ky(){
j a5 ak=q8(T[1]*5,7)*9,a=T[1]<<17;T[2]^=T[0];T[3]^=T[1];T[1]^=T[2];T[0]^=T[3];T[2]^=a;T[3]=q8(T[3],45);Q ak az B et(B fC){Q(B)(((tA)ky()*(a5)fC)>>32)az B j8(B t,B a7){Q t+et(a7-t+1)az F i9(){Q(ky()>>11)*(1.0/9007199254740992.0)az F q7(){F H=i9();
Q log(H<1e-18?1e-18:H)az B qm(B bL){B ak=et(100);A(ak<25)Q et(bL<3?bL:3);A(ak<60)Q et(bL<12?bL:12);A(ak<85)Q et(bL<30?bL:30);Q et(bL aw;cl bG{a5 f[sN];ev am rW(){gu(f,0,gl(f))az am ey(B C){f[C>>6]|=dZ(C&63)az am gG(B C){f[C>>6]&=~(dZ(C&63))az W by(B C)j{
Q(f[C>>6]>>(C&63))&1ULL az am eg(j bG&eD,B eh){X(C,eh)f[C]|=eD.f[C]az W ag(j rE f[C]&eD.f[C];Q D!=0 az W eA(j rE f[C]&~eD.f[C];Q D==0 az B qn(B eh)j{B G=0;X(C,eh)G+=hP(f[C]);Q G;}};B E,kp,bT;P hv,aA,oe,jc,iL,nQ=0,f2=0,cT=0,mx=0;F aQ=a0 ed=dC ev F oc(){Q(1.0+ed)*aQ;
}le mu bQ,c2 bQ bQ;dJ cL bQ bQ;P ac bQ,aS bQ,hy bQ,mh[l];B ns[l],nt[l],aF[l],a9[l];at nu;bG fP[l],ht[l];W ea[l][l],e7[l],lE aE;a4 cb[l],d7[l],fb,jR;at nc;B cd[l],gr[l],jD[l],gJ[l];P lM bQ,lN bQ;float hE[l][l];a5 jk[l],nh[l];
F fZ=a0 kc=a0 jE=dC W dI=Z,mt=Z,bd=Z,hI=Z,lb=Z,e3=Z,aa=Z,k7=Z;B eW=0,hD=0,i2=0;B ca[l],d6[l];B f4[l][mL],eC[l][mL];W aO=Z;kE>jC;P dF=-1,n8=0,f1=numeric_limits<P>::b();bm ch=-1.0L;F pX=db;B kl=0,kj=0,kk=0,ki=0;bW bm eY(ip{A(mx==0)Q 100.0L r9)o);A(cT+m<=0)Q 0.0L;
Q 100.0L*((bm)(cT+m)/(bm)mx)r9)o)az F iZ(ip{P hL=cT+m;Q(hL>0?log((F)hL):-30.0)-aQ*(F)G m4 o al hU(P mi,P p7,P c0,P h2,P p6,P nH){bm hJ=eY(mi,p7,c0),gt=eY(h2,p6,nH);A(hJ>gt+1e-18L)cG A(hJ+1e-18L<gt g A(mi!=h2)Q mi>h2;A(c0!=nH)Q c0<nH;Q p7<p6 al nA(ip{
Q dt&&(!aO||hU(bi,dF,n8,f1))az F cv(P m){Q lr m))az F b1 ho M,F f0){Q f0*c2[cr-2.0e-6*cL[cr az W kt(P cB,P br,P aN,P dP,P ew,P aI er){Q aV?(aN<aI):(aN<=aA&&(aI>aA||hU(dV kO)))al gp(gd oK,W&k1){bD qC[l],nw[l],O=0;++O;k1=i dr de=eM;A(D<0||D>=E||qC[D]==O){k1=Z;
Q Z;}qC[D]=O;nw[D]=J;A(J<ns[D]||J>nt[D])k1=Z;}a2(h[H,M]:nu)A(nw[H]>=nw[M])k1=Z oP d1=m;gv=o;cW=G;Q k1&&dt;av qO(gd,ip{A(!nA(bi))Q;P kT;W aB z gp(V,kT,aB)||!nA(kT))Q;aO=i;jC[0]=jC[gW;bf(&jC[1],&V[1]dX E);dF=re;n8=rd;f1=rc;ch=eY(kT);pX=iZ(kT)az am jA(gd,ip{
A(G>aA)Q z aO||ch<=0.0L||iZ(bi)>=pX-1e-6)qO(V,bi)al fh(gd){P bi;W aB z gp(V,bi,aB)g W dM=nA(bi);A(dM)qO(V,bi);Q dM az W ko(d8){P dl=ac[D]*aS[K],ak=ac[K]*aS[D];A(dl!=ak)Q dl<ak;Q aS[D]!=aS[K]?aS[D]>aS[K]:D<K;av nF(j dc&e0,W&aB){aB=i;a4 ms(E,0);bw iq++ms[M];
fb aG a4 q;q.ck(E);bw A(!ms[H])q fx rC fb fx iq A(!--ms[M])q.a1(M)r(B)fb Y!=E){aB=Z;Q;}bw{fP[H]cP eI cP}aM(H,fb)iq{el he;el lz}dL(C,E-1,0)aX fb[C];iq{eI.ey(M);eI.eg(ht[M],bT aw av se(){bw{cb[H]aG d7[H]aG e7[H]=(aP==aL);}gu(lE,0,gl(W)*(E+2));dI=Z;i2=0;bw{A(e7[H]){
++i2;A(aP>=1&&aP<=E)lE[aP]=i;}rA{cb[kH;d7[M]fx dI=i;}}}lb=(i2>0);e3=(i2>=b(8,E/20));jR aG nc aG a2(B J=1;J<=E;){A(lE[J]){++J;hr;}B T=J;bN(J<=E&&!lE[J]){jR.a1(J);++J;}nc.aD(T,J-1);}bw X(M,E)ea[cr=(H==M||iw(M)||aP+1>eQ||aL+1<es||(eI.by(M)&&eI.ag(el,bT)));gu(gJ,0 dX E);
aM(H,fb)oV gJ[M]<gJ[H]+1)gJ[M]=gJ[H]+1;av pm(){f2=nQ;bw{P g0=0;kG e=eI lo M=hc(e);A(gr[M]<hk)g0+=lq;}mh[H]=g0;f2+=g0;}av qo(W ry c8){dc e0(E);bw e0[H]=cb[H]m3 16&&(c3==0||c9()<v);++c3){W aB=i;nF(e0,gV)bF;W kb=Z;aM(H,fb)iq A(es<aP+1){es=aP+kI dL(C,E-1,0)aX fb[C];
iq A(aL>eQ-1){aL=eQ-kI}bD bL aE;X(y,2)X(M,E){B d5=E+1,bs=0;j bG&ar=y?ht[M]:el;kG e=ar lo J=(y?a9:aF)[hc(e)];++hl;d5=d(d5,J);bs=b(bs,J)r bs>=d5){A(!y){B n=0;aW(J,d5,bs)A(hl){n=b(n,J-1)+hl;hl=0 r es<n+1){es=n+kI}s{B n=E+1;dL(J,bs,d5)A(hl){n=d(n,J+1)-hl;hl=0 r eQ>n-1){
eQ=n-kI}}}bD cj aE aE;eS(D,E)gu(cj[D]+1,0 dX E);b4++cj[aF aH[a9 aH;dL(D,E,1)eS(K,E)cj[D][K]+=(D<E?cj[D+1][K]:0)+(K>1?cj[D][K-1]:0)-(D<E&&K>1?cj[D+1][K-1]:0);eS(D,E)aW(K,D,E){B fQ=cj[D][K];
A(fQ==da&&fQ<E&&(cj[1][K]-(D>1?cj[1][bo:0)>fQ||cj[D][E]-(K<E?cj[K+1][E]:0)>fQ))X(S,E)A(aF[S]<D||a9[S]>K){A(aF[S]>=D&&aF[S]<=K){aF[S]=K+1;kb=i r a9[S]>=D&&a9[S]<=K){a9[S]=D-kI}}W hQ=Z;bw m0&&aL<=es&&!el fv){e0[kH;el he;el lz hQ=i r!hQ){P qP=oe;
bw co(M,H+1,E)qP+=el fv?bO*gg:(iw(M)?gh*bj:d(bO*gg,gh*bj));P bt=aA-qP;A(bt>=0){bw co(M,H+1,E){A(el fv||iw(M)w P y=lq;A(y>bt){e0[M]fx hQ=i c7-y>bt){e0[kH;hQ=i b0!hQ&&(ry||bt<=aA/200)&&bt<aA/5+1){a2(B H=0;H<E cZ H){bG cg=fP[H];cg he;X(M,E){A(H==M||el fv||iw(M)w bG of=ht[M];
of.ey(M);P fm=0;W ax=Z ae cS=0;cS<bT&&!ax;++cS)a2(a5 g9=cg.f[cS];g9&&!ax;g9&=g9-1)de=hc(g9);X(l0,bT)a2(a5 ll=of.f[l0]&~ht[D].f[l0]&~fP[D].f[l0];ll;ll&=ll-1){B K=(l0<<6)|gn(ll);P y=ac[D]*aS[K]-ac[K]*aS[D];A(y>0&&(fm+=y)>bt){ax=fN}}A(ax){e0[M]fx hQ=i;}}}}}}
A(hQ){kb=i;nF(e0,gV)bF;bw e0[H]aG bw rA e0[kH b0!kb)aq W aB=i;nF(e0,aB);se();av rr(){bD a8[l],fE[l];A(dI){b4{fE[C]=jD[C];a8[jD aH=C;}}s{b4{a8[C]=hj;fE[C]=gr[C];}}lM[0]=lN[0]=0;b4 aX a8[C];lM[bn=lM[C]+bO;lN[bn=lN[C]+bj;}h mF=cN H,B J)->P{Q bj*lM[J]+bO*(iL-lN[J]);
};ah P kd[l];bw kd[H]=mF(H,fE[H]);bw{hE[H][H]=0.0f;m0){B od=b(aP,es-1)-1,ob=d(aL,eQ-1)-1;P jL z dI){P te=bO+gh,ee=bj+gg;B t=0,a7=E;bN(t<a7){B bK=(t+a7)>>1;B c=a8[bK];A(te*aS[c]<=ee*ac[c])a7=bK;s t=bK+1 r rB;jL=r1(M,t)-kd[M]);}s{B sX[3]={fE[H],fE[M],(fE[H]+fE[M])>>1}
;jL=1LL<<62;aM(t,sX){A(rB;P y=r1(M,t)-kd[M]);A(y<jL)jL=y;}}hE[cr=(float)(cH jL+b(0LL,lq)/2)*aQ aw}cl og{cl dx{B iK,sg;P eX;};af<af<dx>>m;a4 fA,c3,q;explicit og(B fC):m(fC),fA(fC),c3(fC){q.ck(fC);}am mz ho M,P G){m[H].a1({M,(B)m[M]Y,G});m[M].a1({H,(B)m[H]Y-1,0}
)al sR(B T,B a){d3(bz(fA),-1);q aG fA[T]=0;q.a1(T);rC a2(h&o:m[H])A(o.eX>0&&fA[o.iK]<0){fA[o.iK]=fA[H]+1;q.a1(o.iK aw Q fA[a]>=0;}bW P p3 ho a,P ba){A(H==a||!ba)Q ba ae&C=c3[H];C<(B)m[H]Y;cu{h&o=m[H][C];A(o.eX>0&&fA[o.iK]==fA[H]+1)A(P N=p3(o.iK,a,d(ba,o.eX))){
o.eX-=N;m[o.iK][o.sg].eX+=N;Q N;}}Q 0;}bW P s9(B T,B a){P ba=0;bN(sR(T,a)){d3(bz(c3),0);bN(P N=p3(T,a,1LL<<60))ba+=N;}Q ba;}};bW am nP(j a4&b2,a4&g8,B&dN c8){B J=(B)b2 Y z J)Q;A(J==1||c9()>v rS P l6=0,pz=0;cp{g8[b2 aH=C;l6+=ac[b2 aH;pz+=aS[b2 aH;}a4 g7,o7;
{og y(J+2);B gC=J,hO=J+1;P ee=0;cp aX b2[C];P D=bj*l6-bO*pz;A(D>0){y.mz(gC,C,D);ee+=D c7 D<0)y.mz(C,hO,-D);oV g8[M]>=0)y.mz(g8[M],C,10000000000000000LL);}P tI=y.s9(gC,hO);A(ee-tI>0)cp(y.fA[C]>=0?g7:o7).a1(b2[C]);}aM(H,b2)g8[H]=-1;A(g7 cF||o7 cF rS nP(g7,g8,dN,v);
nP(o7,g8,dN,v);av pn(F v){B dN=0;a4 g8(E,-1),gs(E);iota(bz(gs),0);nP(gs,g8,dN,v)al s0(B rg,W cm,j bG&d0,j B*rw){bD f6[l],c1[l];B dg=0;b4 A(!d0 .by(C)){f6[C]=rw[C]z f6[C]kN C;eo J=rg;cm?(J<=E):(J>=1);J+=cm?1:-1){B a3=-1,be=cm?(E+1):0;X(C,dg)aX c1[C];
A(cm?(aP<=J&&aL<be):(aL>=J&&aP>be)){be=cm?aL:aP;a3=C b0 a3<0||(cm?(be<J):(be>J))g B H=c1[a3];c1[a3]=c1[--dg];oE A(!d0 .by(M)&&!--f6[M]kN M;}cG}using oi=F(*)(B,B,B,am*);bW W mE(B*V,W cm,oi mg,am*cx,B ni=48 c8=1e9){bG d0;d0 cP bD f6[l];bw f6[H]=(B)(cm?d7[H]Y:cb[H]Y);
V[0]=V[gW dY aK;aK.ck(E);W qF=bd||hI;X(eE,E){B J=cm?(eE+1):(E-eE),e4=-1,gw=cm?V[c6:V[du;aK aG bw A(!d0 fv&&!f6[H]&&(cm?aP<=J:aL>=J)){aK.aD(-mg(H,gw,J,cx),H);A(e4<0||(cm?(aL<a9[e4]||(aL==a9[e4]&&ko(H,e4))):(aP>aF[e4]||(aP==aF[e4]&&ko(e4,H)))))e4=H r e4<0 g B bY=-1;
A(ni>0&&(B)aK Y>1){A(qF){h sQ=min_element(bz(aK));bY=sQ->cJ;d0 .ey(bY);qz];}s{cf(bz(aK));B pj=0;a2(h[ss,H]:aK){(am)ss;A(H==e4){bY=H;aq A((pj&3 hf>v){ni=0;aq A(pj++>=ni)bF;d0 he;oE--f6[M];A(s0(J+(cm?1:-1),cm,d0,f6)){bY=H;aq oE++f6[M];d0 .gG(H aw}A(bY<0||(bY==e4&&!qF)){
bY=e4;d0 .ey(bY);qz];}eM=bY;}Q i al mr(B dN,B aN,j af<F>&jT,a4&lF c8=1e9){A(dN<=0||aN<dN g F d5=1e30,bs=db;a2(F c:jT)A(c<1e16){A(c<d5)d5=c;A(c>bs)bs=c r d5>bs g F sp=b(1e-12,bs-d5);iU P sM=10000000000LL;iU P mK=100000000000000LL;iU P om=1LL<<60;af<P>D((cI)dN*aN)lw jT Y;
cu D[C]=(jT[C]>=1e16)?mK:(P)llround((jT[C]-d5)/sp*(F)sM);af<P>H(dN+1,0),M(aN+1,0),ik(aN+1);a4 N(aN+1,0),py(aN+1,0);af<char>d0(aN+1);eS(C,dN){A((C&31 hf>v g N[0]=C;B fo=0;d3(bz(ik),om);d3(bz(d0),0);do{d0[fo]=1;B ou=N[fo],ig=0;P jm=om,tB=H[ou];j P*dR=&D[(cI)(ou-1)*aN];
eS(S,aN)A(!d0[S]){P n=dR[S-1]-tB-M[S];A(n<ik[S]){ik[S]=n;py[S]=fo r ik[S]<jm){jm=ik[S];ig=S b0!ig g aW(S,0,aN){A(d0[S]){H[N[S]]+=jm;M[S]-=jm;}s ik[S]-=jm;}fo=ig;}bN(N[fo]);do{B ig=py[fo];N[fo]=N[ig];fo=ig;}bN(fo);}lF.oa(dN,-1);eS(S,aN)A(N[S]>=1&&N[S]<=dN)lF[N[S]-1]=S-1;
X(C,dN)A(lF[C]<0||jT[(cI)C*aN+lF aH>=1e16 g cG av iC(F k){P sU=b(f2,aO?f1:f2);F ph=(F)sU*aQ;F po=(ph>0.65)?d(3.5,0.85*sqrt(1.0+ed)):((ph>0.10)?0.35:0.02);B d4=d(E-1,40),h9=d(E-1,24)dY cw;cw.ck(E);af<F>eV;eV.ck(E);bD fB[l],O=0;F qK=0;B mW=0;X(rx,2){W gM=(rx==0);
bw{++O;B bL=0;cw aG eV aG X(M,E)de=gM?H:M,K=gM?M:H;A(D==K||ea[D][K]w F f=b1(D,K,k)-po*hE[D][K];cw.aD(-f,M);A(gM)eV.a1(f)r gM&&!eV cF){cI bK=eV Y/2;ci(eV aC,eV aC+bK,eV cQ;qK+=*max_element(eV aC+bK,eV cQ-eV[bK];++mW;}B iJ=d(d4,(B)cw Y);A(iJ>0){ci m6 iJ,cw cQ;
cf m6 iJ);X(C,iJ){fB[cw[bl]rF[bl b0 h9>0&&(B)cw Y>iJ&&po>0.01){a2(h&oz:cw){B M=oz.cJ,D=gM?H:M,K=gM?M:H;oz.gm=-(b1(D,K,k));}B ij=d((B)cw Y,iJ+h9);ci m6 ij,cw cQ;cf m6 ij);d9<ij&&bL<mL;cu A(fB[cw[bl]!=O){fB[cw[bl]rF[bl;}}(gM?ca[H]:d6[H])=bL b0 mW>0)jE=qK/mW;
}cl eR{B V aE,dD bQ;P ce aE,cU aE,k5 aE,k4 aE,i5 aE,i4 aE;P hq=0,dx=0,j9=0;W lH=Z;bW am bb(j B*D){V[0]=V[gW;bf(V+1,D+1 dX E);tu();av tu(){ce[0]=cU[0]=k5[0]=k4[0]=i5[0]=i5[1]=i4[0]=i4[1]=0 oP hq=m;dx=o;j9=G;o3(1);av o3(B t){aW(J,b(1,t),E)de=eM;dD[D]=J;P nr=ac[D],jQ=aS[D];
k5[J]=k5[c6+nr*cU[c6;k4[J]=k4[c6+nr*jQ;ce[J]=ce[c6+nr;cU[J]=cU[c6+jQ;A(J>1){B N=V[c6;i5[J]=i5[c6+c2[D][N]-c2[N][D];i4[J]=i4[c6+cL[D][N]-cL[N][D];}}lH=Z az am pD(){A(lH)o3(1);av jH(B t,B a7){A(fZ>0.35){o3(t);Q;eo J=b(1,t),o=b5 a7);J<=o;++J)de=eM;dD[D]=J;ce[J]=ce[c6+ac[D];
cU[J]=cU[c6+aS[D];}lH=i az am q6(d8 iu j{A(!lH){bq=i5[K]-i5[D];bp=i4[K]-i4[D];bS=2*(k5[K]-k5[bo)+(k4[K]-k4[bo)-(cU[bo+cU[K])*(ce[K]-ce[bo);Q;}bq=bp=0;P cW=0,aN=0,ef=0,kA=0;fF aX eM,M=V[D+K-J];cW+=ef*bj;ef+=bO;aN+=kA*gg;kA+=gh;A(J<K){B f=V[du;bq+=c2[f][H]-c2[H][f];
bp+=cL[f][H]-cL[H][f];}}bS=aN-cW az W nI(d8)j aX V[D],M=V[K];A(K<aP||K>aL||D<es||D>eQ g aM(f,cb[H])A(dA<=K g aM(f,d7[M])A(dA>=D g Q i al iT(fL)j{B i1=da,ro=G-K;fF A(J+ro>a9[eM]g r3 ly{B q0=dA;A(q0>K&&q0<=G g}Q i al pg(d8)j{fF{B fs=D+K-J;A(fs<aF[eM]||fs>a9[eM]g}
fF ly A(dA<=K g Q i al sW(fL)j{B i1=da cs>K){B cz=G-i1+1;X(a,i1)aX V[K-a];A(cz+a<aP||cz+a>aL g}r3 ly A(dA<=G g}s{X(a,i1)aX V[K-a]cs+a<aP||G+a>aL g}co(J,G,D)A(J+i1>a9[eM]g fF{ly A(dA<=K g aM(f,d7[V[J]])A(dA>=G&&dA<D g}}cG av n4(d8,hb{cn(V[D],V[K]);ls(fM;av mG(fL,hb{
rotate(kK,V+G+1);ls(D,G);av pR(d8,hb{reverse(kK);ls(fM;av sP(fL,hb{reverse(kK)cs>K)rotate(kK,V+G+1);s rotate(V+G,kK);ls(d(D,G),b(K,G)aw;ev am eu ho M,B aY,P&bq,P&bp){bq+=aY*c2[cr;bp+=aY*cL[cr az am mb(j eR&T,d8 iu{gd=T.V;B H=V[D],M=V[K];
bS=(gh-bO)*(eO[K-1]-eO[D])+(bj-gg)*(eP[K-1]-eP[D])+gh*bj-bO*gg;bq=bp=0;eu(V[bo,M,bg(H,V[K+1],bg(V[bo,H,-bg(M,V[K+kS A(D+1==K){eu(M,H,bg(H,M,-lp}s{eu(M,V[D+1],bg(V[K-1],H,bg(H,V[D+1],-bg(V[K-1],M,-lp}}ev am mB(j eR&T,fL iu{gd=T.V;bq=bp=0;
bS=(eP[G]-eP[K])*(eO[K]-eO[bo)-(eP[K]-eP[bo)*(eO[G]-eO[K]);eu(oN],V[D],bg(V[K],V[G r5}ev am pE(j eR&T,d8 iu{T.q6(eJ;eu(T.V[bo,T.V[K],bg(T.V[D],T.V[K+1],bg(T.V[bo,T.V[D],-bg(T.V[K],T.V[K+kS}ev am s8(j eR&T,fL iu{T.q6(eJ;gd=T.V;P qc=eP[K]-eP[bo,qi=eO[K]-eO[bo cs>K){
bS+=(eP[G]-eP[K])*qi-qc*(eO[G]-eO[K]);eu(oN],V[K],bg(V[D],V[G r5}s{bS+=qc*(eO[bo-eO[G-1])-(eP[bo-eP[G-1])*qi;eu(V[G-1],V[K],bg(V[D],V[G],bg(oN-1],V[G],-qy+kS}}ah F jF bQ bQ;bW am pd(fI jM){ah F fy bQ,c0 bQ,iA bQ,eG bQ;aW(C,0,E)fw=c0[C]=iA[C]=eG[C]=-1e18;
h jU m9 Q(H==E||M==E)?0.0:(k*c2[cr-jM*cL[cr);};h aB m9 Q H==E?(M<E&&es<=1):(M==E?(H<E&&aL>=E):!ea[cr);};rR fy[H]=b(fy[H],f);eG[M]=b(eG[M],f);}aW(C,0,E){A(fw j6 fw=dC A(eG[C]j6 eG[C]=dC}rR c0[M]=b(c0[M],f-fy[H]);iA[H]=b(iA[H],f-eG[M]);}aW(C,0,E){
A(c0[C]j6 c0[C]=dC A(iA[C]j6 iA[C]=dC}r2 jF[cr=jU(H,M)-0.5*(fy[H]+iA[H]+c0[M]+eG[M]);}cl mw{B b6=0,O=0,bL=0;af<a5>ic;a4 id,h6;am bb(B eX){b6=1;bN(b6<eX)b6<<=1;ic.ix;id.ix;h6 .ix;O=1;bL=0;}am j7(){++O;bL=0;}am sB(){af<a5>aB=cO(ic);a4 th=cO(id),l6=cO(h6);B tg=b6,tf=O;
b6<<=1;B jv=b6-1;ic.ix;id.ix;h6 .ix;O=1;X(C,tg)A(l6[C]==tf){B N=(B)(((aB[C]^(aB[C]o8)&jv);bN(h6[N]==1)N=(N+1)&jv;h6[N]=1;ic[N]=aB[C];id[N]=th[C];}}B lZ(a5 hA,B tc){A(bL*2+4>=b6)sB();B jv=b6-1,N=(B)(((hA^(hA o8)&jv);bN(h6[N]==O){A(ic[N]==hA)Q id[N];N=(N+1)&jv;
}h6[N]=O;ic[N]=hA;id[N]=tc;++bL;Q-1;}};bW W pL(fI jM,F dy,B bH,W ld,B*fD oK c8,W*gS=hh{A(gS)*gS=Z;dc cy(E+2);B g9=0 dr{b4 aX hj;A(aP<=J&&aL>=J)gk fx}g9=b(g9,(B)gk Y)r g9>64 g pd(k,jM);W nb=ld&&aa&&(aA>=f2);P hF=aA-f2;cl sI{a5 e;F ar;B g5;};cl ok{F aK;P eb;
dJ bc;B aJ,aU;};af<sI>fl={{0ULL,a0 0}},b9;af<ok>c4={{a0 0,(dJ)E,-1,-1}},br;af<af<dJ>>ff(E+2);dc fg(E+2);mw mS,mT;mS.bb(b(512,bH*8));mT.bb(b(1024,bH*16));bD nz[l];ah P lA bQ,lB bQ,kZ[64],ka[64],g2[64];W eX=Z dr{
A((J&7 hf>v g B i0=(B)gk Y,sO=(B)cy[du Y z i0 g a5 fn=i0==64?~0ULL:((dZ i0)-1ULL),pI=0,pJ=0,n0[64];B cD[64];aM(H,cy[J])nz[H]=-1;X(S,sO)nz[cy[du[S]]=S;X(C,i0)aX gk[C];cD[C]=nz[H];A(aL==J)pI|=dZ C;A(aL==J+1)pJ|=dZ C;a5 D=0;X(S,i0)A(iw(gk[S]))D|=dZ S;n0[C]=D r aa){
lA[0]=lB[0]=0;b4 aX hj;lA[bn=lA[C]+(aP>J?bO:0);lB[bn=lB[C]+(aP>J?bj:0);}X(C,i0){B ak=gr[gk aH;gZ=lA[ak];ga=lB[ak];}}ff[c6 .fW(c4 Y);fg[c6 .fW(c4 Y)lw c4 Y;cu{ff[c6[C]=c4[C].bc;fg[c6[C]=c4[C].aU;}b9 aG br aG mS aG mT aG a2(j h&cc:fl){a5 e=cc.e,bX=fn^e,g4=pI&bX;
A(g4&(g4-1)w a5 hY=g4?g4:bX z g4&&J<E){a5 iY=pJ&bX;B eG=hP(iY);A(eG>2 w A(eG==2)hY&=iY r oH a2(a5 c=bX;gX{B C=gn(c),H=gk[C];g2[C]=bO*(ga+hx)-bj*(gZ+hw)-mh[H];hw+=bO;hx+=bj;}}a5 pa=0;a2(a5 c=e;gX{B C=gn(c);A(cD[C]>=0)pa|=dZ cD[C];}B g3[64],lR=0 ae o=cc.g5;
o>=0&&lR<64;o=c4[o].aJ)g3[lR++]=o z lR w a2(a5 c=hY;gX{B dQ=gn(c);A((e&n0[dQ])!=n0[dQ]w B H=gk[dQ],dG=-1;P f5=aa?g2[dQ]:0,a3=0;F gH=dy*(F)f5,fm=oS a0 be=db;X(a,lR){j h&f8=c4[g3[a]];A(nb&&f8 .eb+f5>hF w F M=f8 .aK+jF[f8 .bc][H]-gH+fm oQ a3=f8 .eb+f5;
dG=g3[a]b0 dG<0 w a5 jz=pa|(cD[dQ]>=0?(dZ cD[dQ]):0ULL);B h7=mS.lZ(jz,(B)b9 Y);A(h7<0){h7=(B)b9 Y;b9 .a1({jz,be,-1});}B dj=mT.lZ(((a5)h7<<10)|(a5)H,(B)br Y);A(dj<0){dj=(B)br Y;br.a1({be,a3,(dJ)H,b9[h7].g5,dG});b9[h7].g5=dj c7 be>br[dj].aK){br[dj].aK=be;br[dj].eb=a3;
br[dj].aU=dG r be>b9[h7].ar)b9[h7].ar=be b0 b9 cF g ep)b9 Y>bH){eX=i dY a8,bJ;X(C,(B)b9 .cR())a8 .aD(-b9[C].ar,C);ci(a8 aC,a8 aC+bH,a8 cQ;fl aG c4 aG X(fa,bH){j h&iG=b9[a8[fa].cJ];bJ aG a2(B o=iG.g5;o>=0;o=br[o].aJ)bJ.aD(-br[o].aK,o);B mP=d((B)bJ Y,8),nq=-1;
ep)bJ Y>mP)ci(bJ aC,bJ aC+mP,bJ cQ;X(S,mP){ok g0=br[bJ[S].cJ];g0 .aJ=nq;nq=(B)c4 Y;c4 .a1(g0);}fl.a1({iG.e,iG.ar,nq}aw s{fl.cn(b9);c4 .cn(br)b0 c4 cF g A(gS)*gS=!eX dY a8;X(C,(B)c4 .cR())a8 .aD(-c4[C].aK,C);cf(bz(a8));W me=!ld&&!eX,la=Z;j3 kF;bm dG=-1.0L;
P aI=1LL<<62;X(fa,d((B)a8 .cR(),me?8:24)){B C=a8[fa].cJ,N=c4[C].aU;aT[E]=c4[C].bc rD,gV w A(dt)jA(aT,bi);A((me&&!fa)||(!me&&(dt?(!la||dG<0||eY(bi)>dG):(!la&&G<aI)))){A(dt)dG=eY(bi);s aI=G;la=i;bf(fD,aT dW d1=m;gv=o;cW=G;}}Q la al sA(fI jM,F dy,B*fD oK c8){
W fm=Z;Q pL(k,jM,dy,E<=18?30000:4096,Z,fD,d1,gv,cW,v,&fm)&&fm;}using sG=W(*)(F,F,F,B*,P&,P&,P&,F);bW W so(sG lQ c8){B V aE;oT eK;A(lQ(a0 a0 aQ,V,bi,v)){fh(V);bk}F k=lr(aO?dF:50000LL*(E-1))));F fj=a0 fi=1e9 m3 9 cZ c3){A(!lQ(k,2.0e-6,aQ,V,bi,v))bF;bk A(dt){
fh(V);A(cT+m>0){F c5=1.0/cH cT+m);A(fabs(c5-k)<=k*1e-9){k7=fN A(k*cH cT+m)<1.0)fj=b(fj,k);s fi=d(fi,k);A(c5>fj&&c5<fi)k=c5;s A(fj>0.0&&fi<1e8){k=sqrt(fj*fi);A(fi<=fj*(1.0+1e-6))aq s k=c5;hr;}}s{F t=aQ,a7=aQ*2.0;W aB=Z ae T=0;T<28 cZ T){A(!lQ(k,2.0e-6,a7 rT aB=fN t=a7;
a7*=2.5 r aB)a2(B T=0;T<12 cZ T){F bK=0.5*(t+a7)z lQ(k,2.0e-6,bK rT a7=bK;}s t=bK;}}F c5=lr(aO?dF:m)));A(fabs(c5-k)<=k*1e-5)bF;k=(c5>fj&&c5<fi)?c5:((fj>0.0&&fi<1e8)?sqrt(fj*fi):c5);fK al nD(j a4&b2,fI jw,F q1,F ne,W o5,a4&im c8,B mZ=-1,B md=-1,at*n2=hh{B J=(B)b2 Y z J){
im aG Q i r J==1){im=b2;cG}B b6=J+1;F mC=1e-6;af<F>jB((cI)b6*b6,bV;A(mZ>=0&&mZ<E)cp{F f=b1(mZ,b2[C],k);dd)J*b6+C]oF A(md>=0&&md<E)cp{F f=b1(b2[C],md,k);dd)C*b6+J]oF F lf=1.0/b(1,E);cp aX b2[C];X(S,J)A(C!=S){B M=b2[S];A(o5&&ea[cr w F f=m5-jw*hE[cr;A(q1>bV{
F p4=cH hk-gr[M])*lf;f-=q1*p4*p4 r ne>bV{F y=(0.5*(aP+aL)-0.5*(es+eQ)+1.0)*lf;f-=(y>0?ne*y:0.2*ne*(-y));}dd)C*b6+S]oF}F mK=mC*40.0;cp{dd)C*b6+C]=1e18;A(o5)X(S,J)A(C!=S&&ea[b2 aH[b2[S]])dd)C*b6+S]=mK;}dd)J*b6+J]=1e18;a4 b7 z mr(b6,b6,jB,b7,v)g A(n2){n2->j7();
cp A(b7[C]<J&&(!o5||!ea[b2 aH[b2[b7 aH]))n2->aD(b2[C],b2[b7 aH);}a4 gF(b6,-1);dc cC;X(C,b6)A(gF[C]<0){a4 G ae c=C;gF[c]<0;c=b7[c]){gF[c]=1;G.a1(c);}cC.a1(cO(G));eo dg=(B)cC Y;dg>1 au;--dg){B gQ=-1,kg=-1,pZ=-1,nB=-1;F a3=1e30;X(C,(B)cC.cR())A(!cC[C]cF&&(gQ<0||cC[C]Y<cC[gQ]Y))gQ=C;
j h&cK=cC[gQ];B bc=(B)cK Y;X(eD,(B)cC.cR())A(eD!=gQ&&!cC[eD]cF){j h&hZ=cC[eD];B t=(B)hZ Y;X(mN,bc)aX cK[mN],bX=cK[(mN+1)%bc];F aj=dd)H*b6+bX];X(mM,t){B M=hZ[mM],pw=hZ[(mM+1)%t];F ov=dd)H*b6+pw]+dd)M*b6+bX]-aj-dd)M*b6+pw];A(ov<a3){a3=ov;kg=eD;pZ=mN;nB=mM;}
}}}A(kg<0)bF;j h&hZ=cC[kg];B t=(B)hZ Y;a4 jt;jt.ck(t+bc);aW(a,0,nB)jt.a1(hZ[a]);eS(a,bc)jt.a1(cK[(pZ+a)%bc]);co(a,nB+1,t)jt.a1(hZ[a]);cC[kg]=cO(jt);cC[gQ]aG}im aG im.ck(J);X(lC,2)a2(j h&G:cC)A(!G cF){B aR=-1;X(C,(B)G.cR())A(G[C]==J)aR=C;
A((aR>=0)!=(lC==0)w co(a,(aR>=0?1:0),(B)G.cR()){B M=G[((aR>=0?aR:0)+a)%G Y];A(M<J)im.a1(b2[M]aw Q(B)im Y==J;av n9(B*V){A(!bd||E<=2)Q oP B gE=0;W kf=(dt);bm ar=kf?eY(bi):-1.0L;P aI=G;co(ak,1,E){B ba=V[ak],aK=V[ak+1],hB=V[ak==1?E:ak-1];m+=c2[hB][ba]-c2[ba][aK];
o+=cL[hB][ba]-cL[ba][aK];G+=(jc-ac[ba])*aS[ba]-ac[ba]*(iL-aS[ba]);A(dt){bm T=eY(bi)z kf||T>ar){kf=i;ar=T;gE=ak;aI=G;}}s A(!kf&&G<aI){aI=G;gE=ak b0 gE>0)rotate(V+1,V+1+gE,V+E+1);}W jb(j5 bU,F k er,B bH=0 c8=1e9);W mp(j5 bZ oD;
bW W sT(B*fD,fI tF,j at*qB,F oy,df&a6 c8,at*l7=nullptr,W pu=Z,F qq=a0 W sm=Z){bD lc[l],kv[l],hX[l],jO[l],jP[l],gF[l],l4[l],kn[l];ah bG dH[l],e1[l];bG iO;iO cP a4 cy(E);b4{lc[C]=kv[C]=gF[C]=cy[C]=C;hX[C]=1;jO[C]=aF[C];jP[C]=a9[C];l4[C]=-1;dH[C]=fP[C];e1[C]=ht[C];
iO.ey(C);}W l2=!hI;h mU=bR a4*a8,B jZ,B ec,B jx,B jy,B l3,j bG&fr,j bG&gA)->W{B aN=(B)cy Y-(jZ>=0?1:0);bD o4[l],c1[l];B dg=0;aM(G,cy)A(G!=jZ){B et=(G==ec)?fr.qn(bT):(dH[G].qn(bT)-(jZ>=0&&dH[G].by(ec)&&dH[G].by(jZ)?1:0));o4[G]=et z et kN G r a8){a8->j7();a8->ck(aN);
}B dD=1;X(T,aN){B a3=-1,gE=E+1;X(C,dg){B G=c1[C],rh=(G==ec?jx:jO[G]);A(rh<=dD){B k9=(G==ec?jy:jP[G]);A(k9<gE){gE=k9;a3=C;}}}A(a3<0||gE<dD g B dQ=c1[a3];c1[a3]=c1[--dg];A(a8)a8->a1(dQ);dD+=(dQ==ec)?l3:hX[dQ];j bG&rv=(dQ==ec)?gA:e1[dQ];kG e=rv.f[cS]&iO lo f=hc(e);
A(f!=ec&&f!=jZ&&!--o4[f]kN f r dQ!=ec&&ec>=0&&fr.by(dQ)&&!--o4[ec]kN ec;}cG};a4 ha,qN;h qL=bR){X(C,(B)ha.cR())kn[ha aH=C;};A(l2){bG h1;h1 cP A(!mU(&ha,-1,-1,0,0,0,h1,h1)g qL();}ah F iR[l],hT[l],iQ[l],hS[l];h fV m9 Q m5-tF*hE[cr;};A(pu){d3(iR,iR+E,db);d3(hT,hT+E,db);
d3(iQ,iQ+E,db);d3(hS,hS+E,db);bw m0&&!ea[cr){F f=fV(H,M);A(f>iR[H]){hT[H]=iR[H];iR[H]=f c7 f>hT[H])hT[H]=f;A(f>iQ[M]){hS[M]=iQ[M];iQ[M]=f c7 f>hS[M])hS[M]=f;}}F lf=1.0/b(1,E);h pC m9 F f=fV(H,M);
A(pu)f+=2.0*((f>=iR[H]-1e-12&&hT[H]>-1e29?f-hT[H]:bV+(f>=iQ[M]-1e-12&&hS[M]>-1e29?f-hS[M]:bV);A(qq>bV{F y=(0.5*(aP+aL-es-eQ)+1.0)*lf;f-=qq*(y>0?y:-0.25*y);}Q f+(oy>0?a6 .i9()*oy:bV;}dY eZ,dR;eZ.ck(E*24);dR.ck(E);A(qB){F dE=sm?b(1e-3,jE*2.0):1e6;
a2(h[H,M]:*qB)A(!ea[cr)eZ.aD(-(dE+pC(H,M)),(H<<10)|M);}bw{dR aG m0&&!ea[cr)dR.aD(-pC(H,M),M)kV 20,(B)dR Y);A(cM){ci(dR aC,dR aC+cM,dR cQ;X(C,cM)eZ.aD(dR[C bx,(H<<10)|dR[bl aw cf(bz(eZ));a2(cI dj=0;dj<eZ Y&&cy Y>1;++dj){A((dj&63 hf>v)bF;
B H=eZ[dj].cJ>>10,M=eZ[dj].cJ&1023,aj=gF[H],bI=gF[M];A(aj==bI||!iO.by(aj)||!iO.by(bI)||kv[aj]!=H||lc[bI]!=M w A(dH[aj].by(bI)||(e1[aj].by(bI)&&e1[aj].ag(dH[bI],bT))w B jx=b(jO[aj],jO[bI]-hX[aj]),jy=d(jP[aj],jP[bI]-hX[aj]),l3=hX[aj]+hX[bI];A(jx>jy w bG fr=dH[aj],gA=e1[aj];
fr.eg(dH[bI],bT);fr.gG(aj);fr.gG(bI);gA.eg(e1[bI],bT);gA.gG(aj);gA.gG(bI);A(l2){A(kn[aj]+1==kn[bI])ha.erase(ha aC+kn[bI]);s cY>v||!mU(&qN,bI,aj,jx,jy,l3,fr,gA)w s ha.cn(qN);}l4[H]=M;kv[aj]=kv[bI];hX[aj]=l3;jO[aj]=jx;jP[aj]=jy ae c=lc[bI];c>=0;c=l4[c])gF[c]=aj;
dH[aj]=fr;e1[aj]=gA;iO.gG(bI);cy.erase(find(bz(cy),bI));aM(di,cy)A(di!=aj){A(e1[di].by(aj)||e1[di].by(bI)){e1[di].ey(aj);e1[di].eg(gA,bT);e1[di].gG(bI)r dH[di].by(aj)||dH[di].by(bI)){dH[di].ey(aj);dH[di].eg(fr,bT);dH[di].gG(bI)b0 l2)qL();}a4 a8;A(l2)a8=cO(ha);
s{bG h1;h1 cP A(!mU(&a8,-1,-1,0,0,0,h1,h1)g}fD[0]=fD[gW;A(l7)l7->j7();B N=1;aM(G,a8){B O=N ae c=lc[G];c>=0;c=l4[c])fD[N++]=c;A(l7)l7->aD(O,N-1);}Q N==E+1 al nE(B*fD,B bH,fI dy,F sq,F tC c8){pd(k,2.0e-6);W nb=aa&&(aA>=f2);P hF=aA-f2;cl oo{bG jG;a5 mn;P eb;
F aK,ma;B bc,aU;};ah bG l1 aE,my aE;eS(J,E+1){l1[J]cP my[J]cP}b4{l1[a9 aH.ey(C);aW(J,aF[C],a9[C])my[J].ey(C);}dc ff(E+2),fg(E+2);af<oo>n(1),b7;hm.jG cP hm.mn=0;hm.eb=0;hm.aK=hm.ma=0;hm.bc=E;hm.aU=-1 dY as;mw hG;hG.bb(b(512,bH*4));ah P g2[l]dr{A((J&15 hf>v g b7 aG ff[c6 .fW(n Y);
fg[c6 .fW(n Y);rH];ff[c6[a3]=T.bc;fg[c6[a3]=T.aU;B cX=-1,fz=0,mf=0;bG iY;iY cP X(cS,bT){A(a5 fn=l1[J]o9{fz+=hP(fn);cX=hc(fn)r J<E)A(a5 fn=l1[du o9{mf+=hP(fn);iY.f[cS]=fn b0 fz>1||(!fz&&mf>2)w A(oH b4 aX hj z T.jG fv){g2[H]=bO*hx-bj*hw-mh[H];hw+=bO;hx+=bj;
}}}as aG h pQ=cN H){aM(f,d7[H])A(!T.jG.by(f))Q;oI A(nb&&T.eb+f5>hF)Q;F o=jF[T.bc][H]hg f5+(oS bV;as.aD(-(o-sq*iy/E+tC/b(1,aL-J+1)),H);};A(fz==1){A(aF[cX]<=J)pQ(cX);}s kG hY=(my[J]o9&(mf==2?iY.f[cS]:~0ULL);hY;hY&=hY-1)pQ(hc(hY))kV 8,(B)as Y)z cM w ci(as aC,as aC+cM,as cQ;
X(a,cM)aX as[a].cJ;oI oo cz=T;cz.jG he;cz.mn^=jk[H];cz.bc=H;cz.aU=a3;cz.aK+=jF[T.bc][H]hg f5+(oS bV;cz.ma=T.aK-as[a bx;cz.eb+=f5;b7 .a1(cz)b0 b7 cF g af<kX<F,B>>a8;X(C,(B)b7 .cR())a8 .aD(-b7[C].ma,C);cf(bz(a8));n aG hG aG a2(h[gN,C]:a8){(am)gN;j h&cz=b7[C];
A(hG.lZ(cz.mn^(jk[cz.bc]*1315423911ULL),1)>=0 w n.a1(cz);ep)n Y>=bH)aq}B a3=-1;bm dG=-1.0L;P aI=1LL<<62;j3 kF;X(C,(B)n.cR()){aT[E]=n[C].bc;B N=n[C].aU rD,gV w A(dt){bm an=eY(bi);A(a3<0||an>dG){dG=an;a3=C;bf(fD,aT dW}}s A(a3<0&&G<aI){aI=G;a3=-2;bf(fD,aT dW}
}Q a3!=-1 al lP(j5 bU,fI dy er,B bH c8,W&mo,W&px){mo=px=Z;B x=(B)bU Y;A(x<2||x>(bH?56:13)m2 B D=bU.front().gm,K=bU.back().cJ,hB=p bo,lG=p K+1];W mO=(da==x);B ab[56],f8[56],fm[56],bt[56],cE[56];P gq[56],ex[56];ah bG fY[56],fO[56];a5 fq[56]={},mR[56]={};gb{
B c=bU[C bx,h0=bU[bl;ab[C]=h0-c+1;f8[C]=p c];fm[C]=p h0];hn=O.ce[h0]-O.ce[c-1];gi=O.cU[h0]-O.cU[c-1];B mQ=D,k8=K-ab[C]+1;fY[C]cP fO[C]cP X(a,ab[C])aX p c+a];mQ=b(mQ,aP-a);k8=d(k8,aL-a);fY[C]he;fO[C]lz}bt[C]=mQ;cE[C]=k8;}gb X(S,C)A(fY[S].ag(fO[C],bT)){fq[C]|=dZ S;
mR[S]|=dZ C r mO)gb{bt[C]=b(bt[C],D+hP(fq[C]));cE[C]=d(cE[C],K-hP(mR[C]));A(bt[C]>cE[C]g}bD bM aE,pW aE;P dP=cq,ew=O.dx,aI=ap;W dM=Z;h pq=bR j B*nN){W f7=i;kW A(nN[a]!=a){f7=Z;aq A(f7){px=i;Q;}kL dW B i7=D;kW aW(J,bU[nN[a]].gm,bU[nN[a]].cJ)bM[i7++]=bh;P dV j2(bM,dV,gV)Q;
A(aN>aA)mo=i;W jS=kt(dV kO,aV);A(jS){dP=cB;ew=br;aI=aN;dM=i;bf(pW,bM dW}};h ia=cN C,B S)->F{eq)Q dC B H=C==x?hB:fm[C],M=S==x+1?lG:f8[S];Q m5;}z bH){F jU[14][14],pG[14],mc[14];gb{pG[C]=ia(x,C);mc[C]=ia(C,x+1);X(S,x)jU[gf=C==S?-1e18:ia(C,S);}j B gC=1<<x;j F eU=db;
ah F aR[(1<<13)*13];ah jh e9[(1<<13)*13];bD lj[1<<13];ah P lk[1<<13];d3(aR,aR+gC*x,eU);lj[0]=0;lk[0]=0;co(e,1,gC){B dl=e&-e,C=kr(dl);lj[e]=lj[e^dl]+ab[C];lk[e]=lk[e^dl]+hn;}gb A(!fq[C]&&D>=bt[C]&&D<=cE[C])aR[(1<<C)*x+C]=pG[C];co(e,1,gC-1){B ad=D+lj[e],q4=(gC-1)^e;
W iV=Z ae c=q4;gX A(ad>cE[kr(c)]){iV=fN A(iV w j F*dR=&aR[e*x];B cy[14],dg=0 ae c=e;gX{B dl=kr(c);A(dR[dl]>ge)cy[dg++]=dl r!dg w P ju=lk[e]ae c=q4;gX{B aJ=kr(c);A(ad<bt[aJ]||ad>cE[aJ]||(e&(B)fq[aJ])!=(B)fq[aJ]w F gH=hg ju*(F)ex[aJ],be=eU;B ay=-1;X(a,dg){B dl=cy[a];
F M=dR[dl]+jU[dl][aJ]oQ ay=dl b0 ay>=0){B e6=(e|(1<<aJ))*x+aJ;A(be+gH>aR[e6]){aR[e6]=be+gH;e9[e6]=(jh)ay;}}}}B dk=gC-1,ii=-1;F be=eU;gb A(aR[dk*x+C]>ge&&aR[dk*x+C]+mc[C]>be){be=aR[dk*x+C]+mc[C];ii=C r ii<0 g B a8[14]ae a=x-1,n=dk;a>=0;--a){a8[a]=ii;B aU=e9[n*x+ii];
n^=1<<ii;ii=aU;}pq(a8);}s{a5 qY[58],pU[58];A(mO)kW{a5 lm=0,c1=0;gb{A(cE[C]<=D+a)lm|=dZ C;A(bt[C]<=D+a)c1|=dZ C;}qY[a]=lm;pU[a]=c1;}B a8[56];iota(a8,a8+x,0);cf(a8,a8+x,cN C,B S){P y=hn*ex[S]-gq[S]*gi;Q y?y<0:(gi!=ex[S]?gi>ex[S]:C<S);});P qU=0,qh=0,ef=0;kW{
qU+=ef*ex[a8[a]];ef+=gq[a8[a]];}ef=0;gb{qh+=ef*gi;ef+=hn;}P qW=aA-(ap-qh+qU);W sZ=!aV&&aa&&qW>=0;ah F nK[57][58];F fy[57],c0[58];d3(fy,fy+x+1,-1e18);d3(c0,c0+x+2,-1e18);h qf=cN C,B S){Q C==x?(S<x&&!fq[S]):(S==x+1?!mR[C]:(C!=S&&!((fq[C]>>S)&1ULL)));};aW(C,0,x){
aW(S,0,x+1)A(qf(C,S))fw=b(fw,ia(C,S));A(fw j6 fw=dC}aW(S,0,x+1){aW(C,0,x)A(qf(C,S))c0[S]=b(c0[S],ia(C,S)-fw);A(c0[S]j6 c0[S]=dC}aW(C,0,x)aW(S,0,x+1)nK[gf=ia(C,S)-fw-c0[S];cl sL{a5 e;P eb;F aK;dJ ad,aU;h8 bc;};bH=d(bH,96);ah h8 ff[58][96];ah dJ fg[58][96];
af<sL>n={{0ULL,0,a0(dJ)D,(dJ)-1,(h8)-1}},b7;mw hG;hG.bb(2048);a5 fn=(dZ x)-1ULL;W qj=Z;P g2[56]dY as;kW{A((a&7 hf>=v g b7 aG hG aG rH];ff[a][a3]=T.bc;fg[a][a3]=T.aU;a5 e=T.e,bX=fn^e,f0=bX;B ad=T.ad;W iV=Z;A(mO){f0&=pU[a]ae y=0;y<=3&&a+y<x;++y){a5 pH=bX&qY[a+y];
B G=hP(pH)cs>y+1){iV=fN A(G==y+1){f0&=pH;aq}}s a2(a5 c=bX;gX A(ad>cE[gn(c)]){iV=fN A(iV||!f0 w A(oH X(J,x){B C=a8[J];A((bX>>C)&1ULL){g2[C]=hn*hx-gi*hw;hw+=hn;hx+=gi;}}}as aG a2(a5 c=f0;gX aX gn(c);A((e&fq[H])!=fq[H]||ad<bt[H]||ad>cE[H]w oI A(sZ&&T.eb+f5>qW){
qj=i;hr;}as.aD(-(T.aK+nK[T.bc<0?x:(B)T.bc][H]+(a==x-1?nK[H][x+1]:bV hg f5),H);}B nV=d(6,(B)as Y);A(nV<(B)as Y)ci(as aC,as aC+nV,as cQ;X(dS,nV)aX as[dS].cJ;F gN=-as[dS bx;P b9=T.eb+(aa?g2[H]:0);a5 jz=e|(dZ H);B e6=hG.lZ((jz<<6)|(a5)H,(B)b7 Y);A(e6<0)b7 .a1({
jz,b9,gN,(dJ)(ad+ab[H]),(dJ)a3,(h8)H});s A(gN>b7[e6].aK){b7[e6].aK=gN;b7[e6].eb=b9;b7[e6].aU=(dJ)a3;}}}A(b7 cF){A(qj)mo=i;Q Z r(B)b7 Y>bH){as aG X(C,(B)b7 .cR())as.aD(-b7[C].aK,C);ci(as aC,as aC+bH,as cQ;n aG X(C,bH)n.a1(b7[as[bl]);}s n.cn(b7);}
as aG X(C,(B)n.cR())as.aD(-n[C].aK,C);cf(bz(as));B qJ[56];X(fa,d((B)as.cR(),8)){B a3=as[fa].cJ;h8 qQ=n[a3].bc;dJ aU=n[a3].aU;dL(a,x-1,0){qJ[a]=(B)qQ;qQ=ff[a][aU];aU=fg[a][aU];}pq(qJ)b0!dM g bf(O.V+D,pW+D dX(da));cq=dP;O.dx=ew;ap=aI;O.jH(fM;A(aI<=aA)is kO);
Q i al jb(j5 bU,F k er,B bH c8){W dO=Z,cc=Z;eq)Q lP(O,bU,a0 aQ,i,bH,v,dO,cc);rO A(lP(O,bU,k,dz,Z,bH,v,it!bH&&rM lP(O,bU,k,b(aQ,dz*0.35),Z,0,v,it(!bH&&cc)||!dO g a2(F e:{2.5,8.0,25.0,90.0}){cY>=v)bF;A(lP(O,bU,k,dz*e,Z,bH,v,it(!bH&&cc)||!dO)aq Q Z;}bW at qI(d8,a4 an){
cf(bz(an));an.erase(unique(bz(an)),an cQ;at bU;B G=D;aM(c,an)A(c>=G&&c<K){bU.aD(G,c);G=c+1;}bU.aD(G,K);Q bU;}bW at ja(j b3,d8,B x,F k er,df&a6,B no){B ab=da;x=d(x,ab)dY bu;bu.ck(ab-1);co(J,D,K)aX bh,M=p du;F T=aV?0.0:(m5);A(no!=0&&bO*gg>gh*bj)T-=cH lq)*aQ*20.0;
A(no==2)T+=a6 .i9()*kM 0.6);bu.aD(T,J);}a4 an;A(no==3&&(B)bu Y>x-1){B nv=d((B)bu Y,3*(x-1));ci(bu aC,bu aC+nv,bu cQ;X(C,nv)cn(bu[C],bu[bB C,nv-1)])rL s{ci(bu aC,bu aC+(x-1),bu cQ rL Q qI(D,K,cO(an));}bW at op(j b3){at q5;B T=1;bN(T<=E){bG y;y cP B o=T;bN(o<=E)aX p o];
A(y fv||e7[H])bF;y.eg(eI,bT);++o r o-1>=T+1)q5 .aD(T,o-1);T=(o==T)?T+1:o;}Q q5;}bW B qD(j j5 fV,B tE,W rq,at&k2,W*cX){gu(cX,0,gl(W)*(E+2));k2 aG bG na,bX;na cP bX cP B jV=0;a2(h[T,o]:fV){ep)k2 Y>=tE)bF;A(T<1||o>E||T>o||cX[T-1]||cX[o+1]w B ab=o-T+1;
A(rq&&(B)k2 Y+1>E-(jV+ab)+1 w W ax=Z;mA aX p N];A(cX[N]||e7[H]||na fv){ax=fN}A(ax w bG nC,fk;nC cP fk cP mA aX p N];nC he;fk lz fk.eg(eI,bT)r fk.ag(bX,bT)w k2 .aD(T,o);bX.eg(nC,bT);na.eg(fk,bT);jV+=ab;mA cX[N]=i;}cf(bz(k2));Q jV al mq(b3,j a4&sr oD{at fV,bZ;
aM(T,sr)A(T>=1&&T<=E)fV.aD(T,T);ah W cX aE;qD(O,fV,E,Z,bZ,cX);B J=(B)bZ Y;A(J<2 g ah P lU aE,lV aE,kZ[l],ka[l],fc bQ,fd bQ;bD jI[l],jJ[l];lU[0]=lV[E+1]=fc[0]=fd[J]=0;eS(N,E)lU[N]=lU[N-1]+(cX[N]?0:ac[p N]]);dL(N,E,1)lV[N]=lV[N+1]+(cX[N]?0:aS[p N]]);cp{
B T=bZ[C bx,H=p T],fp=aP,o2=aL;gZ=bO;ga=bj;aM(f,d7[H])A(O.dA<T)fp=b(fp,O.dA+1);aM(f,cb[H])A(O.dA>T)o2=d(o2,O.dA-1);jI[C]=fp;jJ[C]=o2;fc[bn=fc[C]+gZ;}dL(C,J-1,0)fd[C]=fd[bn+ga;af<F>jB((cI)J*J,1e18);cp aX p bZ[C bx];X(S,J){B iH=bZ[S bx;
A(iH<jI[C]||iH>jJ[C]w F aK=aV?0.0:(b1(p iH-1],H,k)+b1(H,p iH+1],k));F dO=(F)lU[iH-1]+gL*cH fc[S]-(C<S?gZ:0));F jQ=(F)lV[iH+1]+gL*cH fd[S+1]-(C>S?ga:0));dd)C*J+S]rG aw a4 fT z mr(J,J rP!=C)f7=Z;A(f7 g bD bM aE;h pp=bR)->W{P dV j2(bM,dV,gV||!kt(dV,dT,aV)g O.bb(bM);
A(aN<=aA)is,dV);cG};kL dW cp bM[bZ[fT aH.gm]=p bZ[C bx];A(pp())cG af<char>nd(J,0);dc cC dY a8;cp A(!nd[C]&&fT[C]!=C){a4 G;F m=0 ae c=C;!nd[c];c=fT[c]){nd[c]=1;G.a1(c);m+=dd)c*J+c]-dd)c*J+fT[c]]r G Y>=2&&m>1e-12){a8 .aD(-m,(B)cC Y);cC.a1(cO(G))b0 cC Y<=1 g cf(bz(a8));
eK;a2(h[tb,fl]:a8){(am)tb;kL dW aM(c,cC[fl])bM[bZ[fT[c]bx]=p bZ[c bx];A(pp())bk fK al mp(j5 fV oD{ah W cX aE;at bZ;B jV=qD(O,fV,130,i,bZ,cX),J=(B)bZ Y;A(J<2 g A(lb)aW(N,bZ.front().gm,bZ.back().cJ)A(e7[p N]]g bD gP aE,nU bQ,d1[l],jI[l],jJ[l],ez aE,n1 aE,ie aE;
ah P kZ[l],ka[l],gq aE,ex aE,fc aE,fd aE;B e=0;eS(N,E)A(!cX[N]){nU[p N]]=e;gP[e++]=p N];}B cB=e+1;A(J>cB g d3(ez,ez+cB,-1)ae N=1,a3=0,ml=0;N<=E;++N){A(a3<J&&N==bZ[a3 bx){d1[a3]=ml;ez[ml]=a3++r!cX[N])++ml;}B ib=0,mk=e;A(lb){dL(m,d1[0]-1,0)A(e7[gP[m]]){ib=m+1;
aq co(m,d1[J-1],e)A(e7[gP[m]]){mk=m;aq}B aN=mk-ib+1;A(aN<J g cp{h[T,o]=bZ[C];gZ=O.ce[o]-O.ce[T-1];ga=O.cU[o]-O.cU[T-1];B dK=ib,o6=mk;mA{aM(f,d7[O.V[N]])A(O.dA<T)dK=b(dK,nU[f]+1);aM(f,cb[O.V[N]])A(O.dA>o)o6=d(o6,nU[f]);}jI[C]=dK;jJ[C]=o6;}gq[0]=fc[0]=ex[e]=fd[e]=0;
X(C,e){gq[bn=hn+ac[gP aH;fc[bn=fc[C]+(ez[C]>=0?kZ[ez aH:0);}dL(C,e-1,0){gi=ex[bn+aS[gP aH;fd[C]=fd[bn+(ez[bn>=0?ka[ez[bn]:0);eo m=0,D=0;m<cB;++m){n1[m]=m+1+D;A(ez[m]>=0)D+=bZ[ez[m]].cJ-bZ[ez[m]bx+1;}af<F>jB((cI)J*aN,1e18);B qk=d(jV,10);cp{h[T,o]=bZ[C];B sS=p T],d2=p o];
aW(m,jI[C],jJ[C]){A(!bd&&m!=d1[C]){W qg=i;aW(a,0,o-T)aX p T+a];A(n1[m]+a+qk<aP||n1[m]+a-qk>aL){qg=Z;aq}A(!qg w}B k6=m?gP[m-1]:E,aU=m<e?gP[m]:E;F aK=aV?0.0:(b1(k6,sS,k)+b1(d2,aU,k)-b1(k6,aU,k));F dO=(F)gq[m]+gL*cH fc[m]-(d1[C]<m?gZ:0));F jQ=(F)ex[m]+gL*cH fd[m]-(d1[C]>m?ga:0));
dd)C*aN+(m-ib)]rG aw a4 fT z mr(J,aN rP+ib!=d1[C])f7=Z;A(f7 g d3(ie,ie+cB,-1);cp ie[fT[C]+ib]=C;bD bM aE;bM[0]=bM[gW;B N=1;X(m,cB){A(ie[m]>=0)aW(c,bZ[ie[m]].gm,bZ[ie[m]].cJ)bM[N++]=p c];A(m<e)bM[N++]=gP[m]r N!=E+1 g P gU j2(bM,gU,gV||!kt(gU,dT,aV)g O.bb(bM);
A(fz<=aA)is,gU);cG}a4 h3(j b3,F k,B qS);bW W nj(b3,d8,j char*g1,fI dy,W&ot,W&qp){ot=qp=Z;B ab=da;A(ab<3 g bD cg[l],dh[l],cD[l],c5[l];ah P l8 bQ,l9 bQ;B N=0,q=0;fF(g1[J]?cg[N++]:dh[q++])=bh z N||!q||(N+1)*(q+1)>32768 g l8[0]=l9[0]=0;X(C,N){l8[bn=l8[C]+ac[cg aH;
cD[C]=0;}X(S,q){l9[S+1]=l9[S]+ac[dh[S]];c5[S]=0 r dI)X(C,N)X(S,q){A(fP[cg aH.by(dh[S]))cD[C]=S+1;s A(fP[dh[S]].by(cg[C]))c5[S]=b(c5[S],C+1);}B gy=q+1,nY=(N+1)*gy*2;j F eU=db;ah F aR[65536];ah jh e9[65536];d3(aR,aR+nY,eU);
B hB=p bo,lG=p K+1]z cD[0]&&aF[cg[0]]<=D&&D<=a9[cg[0]])aR[gy*2]=b1(hB,cg[0],k)z c5[0]&&aF[dh[0]]<=D&&D<=a9[dh[0]])aR[3]=b1(hB,dh[0],k);aW(C,0,N)aW(S,0,q){A((!C&&!S)||(C==N&&S==q)w B ar=(C*gy+S)*2;F ji=C?aR[ar]:eU,jj=S?aR[ar+1]:eU;
W qb=ji>ge,k0=jj>ge z qb&&!k0 w B dD=D+C+S,sy=C?cg[C-1]:E,sz=S?dh[S-1]:E;P bS=l8[C]+l9[S];h q3=cN f,B b9){F be=qb?ji+b1(sy,f,k):eU;jh d2=0;A(k0){F M=jj+b1(sz,f,k)oQ d2=1;}}F gN=be hg(aS[f]*bS);A(gN>aR[b9]){aR[b9]=gN;e9[b9]=d2;}};
A(C<N&&S>=cD[C]&&aF[cg aH<=dD&&dD<=a9[cg aH)q3(cg[C],((C+1)*gy+S)*2);A(S<q&&C>=c5[S]&&aF[dh[S]]<=dD&&dD<=a9[dh[S]])q3(dh[S],(C*gy+S+1)*2+1);}B lW=(N*gy+q)*2;F iX=aR[lW]>ge?aR[lW]+b1(cg[N-1],lG,k):eU;F g4=aR[lW+1]>ge?aR[lW+1]+b1(dh[q-1],lG,k):eU;
A(iX<ge&&g4<ge g B T=g4>iX,fl=N,pk=q;bD bM aE;kL dW W f7=i;dL(J,K,D){jh ee=e9[(fl*gy+pk)*2+T];B M=T?dh[--pk]:cg[--fl];A(M!=bh)f7=Z;bM[J]=M;T=(B)ee r f7){qp=i;Q Z;}P gU j2(bM,gU,gV g A(fz>aA){ot=i;Q Z;}dq&&!hU(gU,dT)g bf(O.V+D,bM+D dX ab);cq=rY;O.dx=g0;ap=fz;
O.jH(fM;is,gU);Q i al nk(b3,d8,j char*g1,fI v){rO W dO=Z,cc=Z;A(nj(ir,dz,it rM nj(ir,b(aQ,dz*0.35),it cc||!dO g a2(F e:{2.5,8.0,25.0,100.0}){cY>=v)bF;A(nj(ir,dz*e,it cc||!dO)aq Q Z al rl(b3,kD{A(E<6 m2 eK;ah char g1 aE;h nZ=bR d8,B qr,B qs)->W{D=b(1,D);K=b5 K);
B ab=da,N=qs-qr+1,q=ab-N;A(ab<4||N<1||q<1||(N+1)*(q+1)>32000 g oM ab);aW(J,qr,qs)g1[J]=1 z nk(ir,v)g bk fG cG};B kq=(bd||eW>=80)?d(75,b(16,E/4)):d(48,b(12,eW/2))ae iI=0;iI<(bE?10:6)au;++iI){h fe=h3(O,k,16);W gz=Z;d9<d((B)fe Y,iI?4:(bE?8:5))&&!gz cZ C){
B e=fe[C],D=b(1,e-kq+1),K=b5 e+kq),H=p e],M=p e+1];X(S,d(3,ca[H]))eH[f4[H hd(N>e&&N-e<=125)K=b(K,b5 N+6));}X(S,d(3,d6[M]))eH[eC[M hd(N<=e&&e-N<=125)D=d(D,b(1,N-6));}bN((e-D+2)*(K-e+1)>32000){A(e-D>K-e)++D;s--K r nZ(D,K,D,e)){gz=fN lv 2,ca[H])&&!gz cZ S)eH[f4[H hd(N<e&&e-N<=85){
B o0=31000/(e-N+1)-2,pP=b(1,N-12);gz=nZ(pP,b5 e+d(kq,b(8,o0-(N-pP)))),N,e-1 aw lv 2,d6[M])&&!gz cZ S)eH[eC[M hd(N>e+1&&N-e-1<=85){B o0=31000/(N-e)-2,pV=b5 N+12);gz=nZ(b(1,e-d(kq,b(8,o0-(pV-N+1)))+1),pV,e+1,N-1 aw}A(!gz)aq A(dI&&!e3)a2(B gY(bE?4:2)au;++a)aX p dp)],n=H;
a4 bY={H};bN((B)bY Y<36&&!d7[n]cF){n=d7[n][ao(B)d7[n]Y)];bY.a1(n);}n=H;bN((B)bY Y<36&&!cb[n]cF){n=cb[n][ao(B)cb[n]Y)];bY.a1(n);}B N=(B)bY Y;A(N<3 w B t=E,a7=1;aM(c,bY){t=d(t,dv[c]);a7=b(a7,dv[c]);}B hH=b5 N+30000/(N+1)),D=b(1,t-b(0,hH-(a7-t+1))/2),K=b5 D+hH-1);
D=b(1,K-hH+1);oM(da));aM(c,bY)A(dv[c]>=D&&dv[c]<=K)g1[dv[c]]=1;A(nk(ir,v ft cY<v){B aV=d(24,b(6,E/20)),hH=b5 aV+28000/(aV+1));B D=hH>=E?1:dp-hH+1),K=b5 D+hH-1)dY ax;ax.ck(da);fF ax.aD(rN+a6 .i9()*kM 0.5),J)kV aV,(B)ax Y/2);A(cM>=2){ci(ax aC,ax aC+cM,ax cQ;
oM(da));X(C,cM)g1[ax[bl]=1;A(nk(ir,v ft fK al n7(b3,d8,fI jw c8){B e=da;A(e<8||e>180 m2 A(!bd){fF A(aF[bh]>D||a9[bh]<K g bG y;y cP fF aX bh;A(y fv g y.eg(eI,bT aw a4 b2(O.V+D,O.V+K+1),ad z nD(b2,k,jw,a0 a0 i,ad,v,p bo,p K+1])g bD bM aE;kL dW X(C,e)bM[D+C]=ad[C];
P dV;W aB z gp(bM,dV,aB)g dq&&!hU(dV,dT)g O.bb(bM);is,dV);Q i al rf(b3,B D,B G er){A(D==G g B t=d(D,G),a7=b(D,G),H=bP,hM=0,hN=0;bD eA aE,gB[l],mI[l]cs<D){co(J,G,D)(iw rJ;gB[hM++]=H z hN g bf(eA,gB dX hM);bf(eA+hM,mI dX hN);}s{gB[hM++]=H;
aW(J,D+1,G)(eI.by rJ z hN g bf(eA,mI dX hN);bf(eA+hN,gB dX hM);}B N=hM+hN;X(C,N)A(t+C<aF[eA aH||t+C>a9[eA aH g P bq=0,bp=0,qd=0,qa=0,ef=0,kA=0;eu(p t-1],eA[0],bg(eA[N-1],p a7+1],bg(p t-1],p t],-bg(p a7],p a7+kS X(C,N){B gS=p t+C],bX=eA[C];qd+=ef*aS[gS];ef+=ac[gS];
qa+=kA*aS[bX];kA+=ac[bX];A(C+1<N){eu(bX,eA[bn,bg(gS,p t+bn,-lp}}P cB=cq+bq,br=O.dx+bp,aN=ap+qa-qd z kt(dV,dT,aV)g bf(O.V+t,eA dX N);cq=cB;O.dx=br;ap=aN;O.jH(t,a7);A(aN<=aA)is,dV);cG}bW a4 h3(j b3,F k,B qS){A(E<2)Q{}dY M;M.ck(E-1);co(J,1,E)M.aD(b1(bh,p du,k),J)kV qS,(B)M Y);
ci(M aC,M aC+cM,M cQ;cf(M aC,M aC+cM);a4 ak;ak.ck(cM);X(C,cM)ak.a1(M[bl);Q ak al sw(b3,F&k,W mX,fL)oC g h qe=bR hb{A(ap+bS>aA g oR g Q hU(kB,dT);};P ej;ln lx cs>K?(G<=a9[dw]):(G>=aF[bP])){kP A(qe hi.iT(io)){lt gT fG Q i b0 mX&&K>D&&(G>K?(G<=a9[bP]):(G>=aF[dw]))){
s8(O,D,K,G,ei;A(qe hi.sW(D,K,G)){O.sP(D,K,G,ei;gT fG cG}}Q Z al sh(b3 c8,B ai=18){A(E<4 g eK,mX=(fZ>0.35);F fG h ax=h3(O,k,16);h kY=bR fL){Q sw(O,k,mX,D,K,G);};h pr=cN t,B a7,W tD){B qu=p t],qv=p a7];X(S,d(ai,d6[qu])){B q=dv[eC[qu hd(kJ q>a7?q:q+1))cG}X(S,d(ai,ca[qv])){
B q=dv[f4[qv hd(kJ q<t?q:q-1))Q i r tD){aM(aI,ax)A(kJ aI>a7?aI:aI+1))cG A(kJ 1)||kJ E))cG}Q Z;}kU<E cZ D){B c=bP;X(C,d(ai,ca[c]))rQ ag=pr(D+1,N-1,i);s A(N<D&&C<d(ai,8)){aM(aI,ax)A(!ag&&aI>=N&&aI<D)ag=kY(N,aI,D)z ag&&N>1)lv ai,ca[p N-1]])&&!ag;++S){B q=dv[f4[p N-1]][S]]-1;
A(q>=N&&q<D oU r!ag&&D<E)lv ai,d6[p D+1]])&&!ag;++S){B q=dv[eC[p D+1]hd(q>=N&&q<D oU b0 ag){bk aq}eo a3=0;a3<d((B)ax Y,18)au;++a3)de=ax[a3];A(D<1||D>=E w B c=bP;X(C,d(8,ca[c]))rQ{a2(B G=N;G<=E r6 ae G=1;G<=D r6 c7 N<D)a2(B q=N;q<D&&!ag;++q oU;A(ag){bk aq}
eo K=2;K<=E cZ K){B dS=dw;X(C,d(ai,d6[dS]))eH[eC[dS]aH;A(N<K-1&&pr(N+1,K-1,Z)){bk aq}fK az am s7(j b3,fL,B q[3],B aJ[3]iu{eL=D;dB=K;eN=G;aJ[0]=p G];aJ[1]=bP;aJ[2]=dw;A(r0])r dB>eN){cn(dB,eN);cn(aJ[1],aJ[2])r r0]);}h h4=cN C){Q C==eL?aJ[0]:(C==dB?aJ[1]:(C==eN?aJ[2]:p C]));
};B cc[6]={eL-1,eL,dB-1,dB,eN-1,eN};B bX=(B)(unique(cc,cc+6)-cc);bq=bp=0;X(a,bX){B J=cc[a];bq+=c2[h4(J)][h4(J+1)]-c2[bh][p du];bp+=cL[h4(J)][h4(J+1)]-cL[bh][p du];}P k0=O.ce[dB-1]-O.ce[eL],hJ=O.cU[dB-1]-O.cU[eL],td=O.ce[eN-1]-O.ce[dB],cj=O.cU[eN-1]-O.cU[dB];
h pf=cN sd,B nf,B ng){Q ac[sd]*(hJ+cj+aS[nf]+aS[ng])+ac[nf]*(cj+aS[ng])+aS[nf]*k0+aS[ng]*(k0+td);};bS=pf(aJ[0],aJ[1],aJ[2])-pf(p eL],p dB],p eN])az W sV(j b3,j B q[3],j B aJ[3]){A(!dI)cG h fs=cN f){Q f==aJ[0]?eL:(f==aJ[1]?dB:(f==aJ[2]?eN:O.dA));};X(a,3){
aM(f,cb[aJ[a]])A(fs(f)<=q[a]g aM(f,d7[aJ[a]])A(fs(f)>=q[a]g}Q i al si(b3 c8,B ai=14){A(E<3 g eK;F fG a2(B D=1;D<=E cZ D){B jf=bP;A(e7[jf]w X(sD,d(ai,d6[jf])){B K=dv[eC[jf][sD]]+1;A(K<1||K>E||K==D||K<aF[jf]||K>a9[jf]w B jg=dw;A(e7[jg]w X(sE,d(ai,d6[jg])){
B G=dv[eC[jg][sE]]+1 cs<1||G>E||G==D||G==K||G<aF[jg]||G>a9[jg]w B fR=p G];A(D<aF[fR]||D>a9[fR]||e7[fR]w B q[3],aJ[3];P ej;s7(O,D,K,G,q,aJ,ei;A(ap+bS>aA w oR w A(hU(kB,dT)&&sV(O,q,aJ)){p eL]=aJ[0];p dB]=aJ[1];p eN]=aJ[2];cq+=bq;O.dx+=bp;ap+=bS;O.jH(eL,eN);
gT fG bk goto ta;}}}ta:;fK al iE(b3 er c8,W dk=Z){eK;F fG h iM=bR){dq){gT fG}};h ke=bR hb->W{eq)Q bS<0;A(ap+bS>aA g A(ap>aA)cG oR g Q hU(kB,dT);}ae lC=0;lC<4 cZ lC){W dM=Z;B rp=(aV||dk)?d(E-1,20):d(E-1,6)kU<=E cZ D)aX bP;A(kC){B jK=-1;P dP=0,ew=0,aI=0;F pb=db;
h pt=cN G){A(G<1||G>E||G==D||G<aP||G>aL)Q;P ej cs>D)mB(O,D,D,G,ei;s mB(O,G,D-1,D,ei z ke(ei)Q;F aK=qw;A(aK>pb&&(G>D?O.iT(D,D,G):O.iT(G,D-1,D))){pb=aK;jK=G;dP=bq;ew=bp;aI=bS;}};X(C,d6[H])eH[eC[H]aH;pt(N<D?N+1:N);}X(C,ca[H])eH[f4[H]aH;pt(N>D?N-1:N)r jK>0){A(jK>D)O.mG(D,D,jK kO);
s O.mG(jK,D-1,D kO);iM();dM=bk hr;}eo ab=(aV||dk?1:2);ab<=rp&&D+ab-1<=E;++ab){B K=D+ab-1,M=dw;W dm=Z;h kx=cN G)->W oC||(G>K?G>eQ:G<aP)g ln lx;P ej;kP A(!ke(ei||!O.iT(io)g lt iM();cG};eq||dk){B eE=(E>250&&ab>5)?2:1,jr=b5 eQ),jq=b(1,aP);co(J,D,K)jr=d(jr,a9[bh]+K-J);
aW(J,K+1,jr)A(J-ab<aF[bh]){jr=J-1;aq a2(B G=K+1;G<=jr&&!dm;G+=eE)dm=kx(G);aW(J,D+1,K)jq=b(jq,aF[bh]-(J-D));dL(J,D-1,jq)A(J+ab>a9[bh]){jq=J+1;aq a2(B G=D-1;G>=jq&&!dm;G-=eE)dm=kx(G);}s{d9<d(d6[H],24)&&!dm;cu eH[eC[H]aH;dm=kx(N>K?N:N+1);}d9<d(ca[M],24)&&!dm;
cu eH[f4[M]aH;dm=kx(N<D?N:N-1)b0 dm){dM=bk aq}eo D=1;D<E cZ D)aX bP,ij=b5 aL);aW(K,D+1,ij)A(aF[dw]<=D){P ej;mb(O,eJ;A(ke hi.nI(fM){O.n4(eJ;iM();dM=bk H=bP;ij=b5 aL aw}A(kC&&(!e3||dk||ki<=0)au){W ag=sh(O,v,e3?10:(dk?20:14));A(ag){dM=bk iM();}ki=ag?0:2 c7 ki>0)--ki;
A((fZ>0.45||aV||dk||kl<=0)au){O.pD();W ag=Z kU<E cZ D)aW(K,D+2,E){A(K>a9[bP])bF;P ej;pE(O,eJ;A(ke hi.pg(fM){O.pR(eJ;O.pD();iM();ag=dM=bk}}kl=ag?0:5 c7 kl>0)--kl;A(kC&&(e3||mt||dk||kj<=0)au){W ag=si(O,v,(e3||mt)?16:10);A(ag){dM=bk iM();}kj=ag?0:5 c7 kj>0)--kj;
A(dI&&(aV||dk||kk<=0)au){W ag=Z;B eE=(E>200)?3:1 kU<=E cZ D)aX bP;A(aP<D)a2(B G=b(aP,D-120);G<D;G+=r7 bk aq H=bP;A(aL>D)a2(B G=d(aL,D+120);G>D;G-=r7 bk aq}kk=ag?0:4 c7 kk>0)--kk z dM)aq Q hs al ri(b3,kD{eK;A(bd){ah j B sj[]={2,3,4,6,8}ae gY(bE?22:10)au;++a){
B ad=bB b5 22),b5 bE?160:95)),D;A(aa&&a<6&&E>=30){B ai=sj[ao 5)],bK=bB 1,ai-1)*E/ai;D=fS(bK-ad/2+bB-8,8),1,E-ad+1);}s D=dp-ad+1);F nn=(aa&&(a&1))?(a%4==1?0.35:1.5):dC A(n7(O,D,D+ad-1,k,nn,v ft}s{h nT=op(O)ae gY d((B)nT Y,bE?16:6)au;++a){h[D,K]=nT[ao(B)nT Y)];
A(da<8 w A(da>100){D=bB D,K-60);K=D+60 r n7(O,D,K,k,aa?0.3:a0 v ft fK al rj(r8;h kw=bR j at&ay,F bs){A(ay Y<2)Q;A(mp(O,ay,k,aV?aQ:dz,aV,bs,v)||(!aV&&ap>=fH*0.90L)au&&mp(O,ay,k,b(aQ*4.0,dz*3.5),Z,bs,v)ft;B t=1,a7=E;A(lb){B ay=0;a2(h[T,o]:nc)A(o-T+1>ay){ay=o-T+1;
t=T;a7=o r ay<10 g}B fY=a7-t+1,jp=d(fY/3,bd?(bE?120:70):d(40,b(6,eW/2)));A(jp<2 g h eh=cN J){Q rN;};at ay dY M;A(aa&&!aV){kQ M.aD((F)ac[bh]*(F)iL+(F)aS[bh]*(F)jc,J);cf(bz(M));ay aG A(!ao 2)){X(C,d(fY,jp*2))ay.aD(M[bl,M[bl);kw(ay,0.5);}s{B k6=b(4,fY/3),cM=d(k6,bB 10,28))dY dE;
X(C,k6)dE.aD(eh(M[bl),M[bl);ci(dE aC,dE aC+cM,dE cQ;X(C,cM)ay.aD(dE[bl,dE[bl);kw(ay,1.0)b0!aV au){M aG kQ M.aD(eh(J)+a6 .i9()*kM 0.4),J)kV fY,jp*2);ci(M aC,M aC+cM,M cQ;ay aG X(C,cM)ay.aD(M[bl,M[bl);kw(ay,1.0);}cY<v){B K=!ao 3)&&fY>=24?2:1;ay aG a2(B J=t;
J+K-1<=a7;J+=K+1)ay.aD(J,J+K-1)ae C=(B)ay Y-1;C>0;--C)cn(ay[C],ay[ao C+1)]);ep)ay Y>jp)ay.fW(jp);kw(ay,ao 2)?1.0:bV;fK al rm(b3 er,kD{eK;h cV=bR j at&aY,B jN=0){cY<v&&jb(O,aY,k,aV,jN,v ft;A(E>=3 au){B x=b5 bE?12:10),eE=b(2,x/2);at aY kU<=E-x+1 au;D+=eE){r4 cV(aY)r E>x){
aY aG aW(J,E-x+1,E)aY.aD(J,J);cV(aY)b0 E>12 au){cV(ja(O,1,E,bE?13:12,k,aV,a6,0));cV(ja(O,1,E,12,k,aV,a6,1))z aV&&bE)cV(ja(O,1,E,b5 20),k,Z,a6,0),48);h fe=h3(O,k,24)ae gY d((B)fe Y,bE?10:4)au;++a){B lg=fe[a],c=p lg],h0=p lg+1];a4 an={lg};X(C,d(4,ca[c]))eH[f4[c]aH;
A(N>1)an.a1(N-1);}X(C,d(4,d6[h0]))eH[eC[h0]aH;A(N<E)an.a1(N);}aM(aB,fe){ep)an Y>=12)bF;A(abs(aB-lg)<=180)an.a1(aB)r(B)an Y>12)an.fW(12);h aY=qI(1,E,cO(an));ep)aY Y>=3&&(B)aY Y<=13)cV(aY);eo gY(bE?16:8)au;++a){B ad=bB b5 18),E),D=dp-ad+1);
cV(ja(O,D,D+ad-1,bE?bB 11,13):11,k,aV,a6,a%4));}fK al qT(b3,kD{A(E<14 m2 eK z bd){h fe=h3(O,k,20);B cD=d((B)fe Y,bE?6:3),nY=cD+(bE?4:2);at aY;aY.ck(48);d9<nY cZ C){B x=b5 bB 22,bE?44:34));B D=C<cD?fS(fe[C]-x/2+bB-4,4),1,E-x+1):dp-x+1);r4 A(jb(O,aY,k,Z,48,v ft}
A(E>20 au)d9<(bE?2:1)au;cu{B ad=C?bB b5 40),E):E,D=C?dp-ad+1):1;A(jb(O,ja(O,D,D+ad-1,d(ad,bB 18,30)),k,Z,a6,C),k,Z,56,v ft Q hs al rk(r8;h nO=bR a4&M){a2(B C=(B)M Y-1;C>0;--C)cn(M[C],M[ao C+1)]);};h je=bR j a4&bA,F gL){eq){
A(mq(O,bA,a0 aQ,i,gL,v))bk Q r mq(O,bA,k,dz,Z,gL,v)||(ap>=fH*0.90L)au&&mq(O,bA,k,b(aQ*4.0,dz*4.0),Z,gL,v)ft ae e9=1;e9<=2 cZ e9){a4 bA ae J=e9;J<=E;J+=2)bA.a1(J);A(dI)nO(bA);A(bE||(B)bA Y<=160)je(bA,1.0);s{B bK=(B)bA Y/2;je({bA aC,bA aC+bK},1.0);cY<v)je({
bA aC+bK,bA.oZ()},1.0);}eo gY(e3||bE?10:5)au;++a){B ad=a%3==0?E:bB b5 25),b5 b(45,eW*2))),D=dp-ad+1),K=D+ad-1;a4 bA ae J=D+ao 2);J<=K;J+=2)bA.a1(J);nO(bA);ep)bA Y>(bE?140:85))bA.fW(bE?140:85);je(bA,a%3==0?1.0:(a%3==1?0.5:bV)r aa&&E>=16 au){B k8=bB 0,E-1),jN=b5 b(30,E/4));
a4 bA dr A(abs(gr[bh]-k8)<=jN)bA.a1(J);nO(bA);ep)bA Y>120)bA.fW(120);je(bA,1.0);fK al jX(b3 er c8,df&a6,W bE){eK;F fG A(kC&&E>=6 au){A(rl(oB*0.55)m8 A(!bd&&E>=14 au&&qT(oB*0.45)m8 A((bd||eW>=60)au&&ri(oB*0.45)m8 A(bd&&E>=20 au&&qT(O,k,v m8}
A(!e3&&E>=10 au&&(bd||eW>=20)&&rj oJ)bk A(rm oJ)bk A(E>=4 au&&rk oJ)bk Q hs;av qH(b3 c8,df&a6){bD n aE,gH[l];bf(n,O.V dW h pF=cN&g6,B&hK,P&G){g6=hK=0 dr de=n[J];gH[D]=J;A(J<aF[D])g6+=aF[D]-J;s A(J>a9[D])g6+=J-a9[D];}bw oV gH[H]>=gH[M])++hK;P cx=hv;G=0 dr de=n[J];
qx[D];}};B g6,hK;P G;pF(g6,hK,G);h f8=cN C,B N,P hW){Q(hW>aA?cH hW-aA)*aQ*100.0:bV+C*5.0+N*20.0;};F c4=f8(g6,hK,G),cV=c9()ae c3=0;!aO;++c3){A((c3&255 hf>=v)bF;F aU=d(1.0,(c9()-cV)/b(1e-4,v-cV)),hO=2.0*pow(2.5e-4,aU);B D=dp),K=dp);A(D==K w cn(n[D],n[K]);B b9,fs;
P aN;pF(b9,fs,aN);F br=f8(b9,fs,aN);A(br<=c4||a6 .q7()*hO<c4-br){g6=b9;hK=fs;G=aN;c4=br z g6&&!hK&&dt&&fh(n)){O.bb(n);Q;}}s cn(n[D],n[K]);}av nJ(b3,F qM,df&a6,F st=1.0,F su=1.0 er=Z){F cV=c9(),p5=qM-cV;A(p5<=0.002||E<=2)Q;h lD=cN H){Q dv[eC[H][a6 .qm(d6[H])]];
};h i6=cN H){Q dv[f4[H][a6 .qm(ca[H])]];};F hz,mv;eq){hz=b(1.0,0.02*(F)aA/b(1,E));mv=1e-4;}s{F d2=b(jE*0.55,kc*0.7),iX=iZ(dT);af<F>cB ae gY 350&&cB Y<180;++a)de=dp),H=bP,G;A(d6[H]&&(a&1)){G=lD(H)cs<D)++G c7 ca[H]){G=i6(H)cs>D)--G;}
s G=bB aP,aL)cs==D||G<aP||G>aL w B fO=G>D?D:G,dE=G>D?D:D-1,aK=G>D?G:D;P ej;kP F iW=iZ(kB)-iX;A(iW<-1e-9&&iW>-0.2)cB.a1(-iW)r cB Y>=16){cI q=cB Y/2;ci(cB aC,cB aC+q,cB cQ;d2=cB[q]*0.55;}d2=fS(d2,8e-5,0.04);hz=d2*st;mv=d(hz*0.4,b(1.5e-7,d2*0.002*su));}
F lh=ed,gx=ap>aA?b(50.0,ed*4.0):b(18.0,ed*2.0),pl=a0 mV=dC h qG=bR){P hL=cT+cq;pl=hL>0?log((F)hL):-30.0;mV=hL>0?1.0/(F)hL:dC};qG();h lT=bR ip->F{eq)Q-(F)G;F c=cH m-cq)*mV,g7=(mV>0.0&&fabs(c)<0.04)?(pl+c*(1.0-c*(0.5-c/3.0))):(cT+m>0?log(cH cT+m)):-30.0);F a=lh+gx*(cH G-aA)*aQ);
Q g7-aQ*(F)G m4 o-(a>0.0?0.5*a*a/gx:bV;};F jl=lT(dT),hO=hz,rn=log(mv/hz),mm=dC B hu=0;P aI=ap;bD fU aE;eq)bf(fU,O.V dW h jS=bR hb->W{F qZ=lT(kB);Q qZ>=jl||a6 .q7()*hO<qZ-jl;};h mY=bR){eq){jl=-(F)ap;A(ap<aI){aI=ap;bf(fU,O.V dW}}s{qG();jl=lT(dT);}dq)gT};
h ps=bR fL)oC||(G>K?G>a9[dw]:G<aF[bP]))Q;ln lx;P ej;kP A(jS hi.iT(io)){lt mY(aw;B c0=360,eG=620,pe=860,sb=pe+(fZ>0.65?160:(fZ>0.35?65:20));W fR=kC;P dK=cq;B mH=(B)jR Y;h ny=bR){Q rI);};a4 ax=fR?h3(O,cv(cq),44):a4{};a2(a5 c3=0;;++c3){eq&&ap<=aA)bF z aV&&(c3&63)==0){
mm+=cH ap-aA)*aQ;++hu r(c3&4095)==0){F eh=c9();A(eh>=qM)bF;F aU=(eh-cV)/p5;hO=hz*exp(rn*aU)z aV&&hu>0){F mj=mm/hu;mm=dC hu=0;lh=fS(lh+0.35*gx*mj,a0 500.0);A(mj>0.0||(aU>0.88&&ap>aA))gx=d(1e7,gx*(aU>0.88?2.8:1.7));s A(mj<-0.015)gx=b(8.0,gx*0.82);
jl=lT(dT)r fR&&(c3&16383)==0)ax=h3(O,cv(cq),44)z aV&&(c3&65535)==0&&llabs(cq-dK)>b(5000LL,(cT+dK)/25)){dK=cq;iC(cv(cq)aw B dm=ao sb);A(dm<c0)de=ny(),H=bP,G;A oG H])){A oA[H]){G=lD(H)cs<D)++G;}s{G=i6(H)cs>D)--G;}}s{B q2=ao 2)?E:b5 b(8,eW/2));G=bB b(aP,D-q2),d(aL,D+q2));
}ps(D,D,G)c7 dm<eG)de,K,G=-1,j8=ao 100),ar=(B)ax Y;A(fR&&ar&&j8<28){B d4=ax[ao d(ar,18))],c=p d4]z ca[c]w B N=i6(c);A(N>d4+1){D=d4+1;K=N-1 c7 N<d4){B q=ar>=2&&!ao 2)?ax[ao ar)]:bB N,d4-1);D=N;K=(q>=N&&q<d4)?q:bB N,d4-1);G=d4;}s hr c7 ar>=3&&j8<60){
B hC=ao 100)<70?d(ar,18):ar,d4=ax[ao hC)],h9=ax[ao hC)];A(d4==h9 w A(d4>h9)cn(d4,h9);D=d4+1;K=h9;}s{B ak=ao 100),ab=bB 2,b(2,d(E-1,ak<45?5:(ak<78?20:b(2,E/3)))));D=dp-ab+1);K=D+ab-1;}B H=bP,M=dw cs<1){A oG M])){A oA[M]){B N=lD(H);G=N>K?N:N+1;}s{B N=i6(M);
G=N<D?N:N-1;}}s G=(ar&&!ao 2))?ax[ao ar)]:bB aP,eQ);}ps(D,K,G)c7 dm<pe)de=ny(),H=bP,K=(!ao 5)&&D<E)?D+1:(oG H]))?(oA[H])?lD(H)+1:i6(H)-1):bB aP,aL));A(K<1||K>E||K==D w A(D>K)cn(fM;A(K>a9[bP]||D<aF[dw]w P ej;mb(O,eJ;A(jS hi.nI(fM){O.n4(eJ;mY(aw s de=ny();A(D>=E w B hC=b5 a9[bP]);
A(hC<=D w B K=(fR&&fZ>0.45&&ao 100)<70&&D>1&&ca[p bo])?i6(p bo):bB D+1,ao 2)?d(hC,D+b(4,d(60,eW))):hC);A(K<=D||K>hC||D<aF[dw]w P ej;pE(O,eJ;A(jS hi.pg(fM){O.pR(eJ;mY(aw}eq){A(ap>aI)O.bb(fU)c7 aO&&f1>=fH*0.94L))ed=fS(0.5*ed+0.5*lh,a0 200.0);s ed*=0.5;av sf(b3 c8,df&a6){
dq)Q;iE(O,i,d(v,bC 0.14),i);dq)Q;jX(O,i,d(v,bC 0.14),a6,i);dq)Q;nJ(O,v,a6,1.0,1.0,i);dq){gT Q;}cY<v)iE(O,i,v,i);av tj(b3,df&a6,B nS){A(E<8||nS<=0)Q;B n3=0,mH=(B)jR Y;P qR=(P)(aA*1.04)ae gY nS*14&&n3<nS;++a){P ej z e3&&!ao 2)){
B ab=bB 1,d(b(1,E/6),30)),D=dp-ab+1),K=D+ab-1,G=bB aF[bP],a9[dw])cs>=D&&G<=K w ln lx;A(O.iT(io)){kP A(ap+bS<=qR){lt dq)gT++n3;}}}s de=rI-1);A(D>=E||e7[bP]||a9[bP]<=D w B K=bB D+1,b5 a9[bP]));A(e7[dw]w A(O.nI(fM){mb(O,eJ;A(ap+bS<=qR){O.n4(eJ;dq)gT++n3;}}}}
av i8(gd){ah char dO[1<<16];char*N=dO dr{A(J>1)*N++ =' ';B M=eM+1,jd=0;char a[8];bN(M){a[jd++]=(char)('0'+M%10);M/=10;}bN(jd)*N++ =a[--jd];}*N++ ='\n';fwrite(dO,1,(cI)(N-dO),stdout);}cl go{kE>V;oT W aB=Z,f9=Z;bm an=-1;B eB=0;};cl oj{F c1,di;};cl oh{F c1;j B*il;
};F s3(in-(F)aL*1e6-hk;}F s2(in(F)aP*1e6+hk;}F pB(in-(F)hk;}F s5(in(F)hk;}F pA(in-iy;}F p9(in iy;}F s1 ho aU,B J,am*N){j h&G=*(j oj*)N;Q(aU<E?b1(aU,H,G.c1):bV-G.di*0.002*iy/E+(aL-J<5?1e-4/b(1,aL-J+1):bV;}F rz ho aU,B,am*N){j h&G=*(j oh*)N;
Q((aU<E&&G.il[aU]==H)?10.0:bV+(aU<E?b1(aU,H,G.c1):bV-0.0004*(aa?iy:0.5*(aP+aL))/E;}F s4 ho,B,am*N){Q-iy+((df*)N)->i9()*100.0;av oX(fu,j B*D,B eB){go T;T.V[0]=T.V[gW;bf(&T.V[1],D+1 dX E);T.eB=eB;gp(T.V dU,lu,T.aB)z T.aB)Q;T.f9=T.dt;A(T.f9){T.an=eY(lu);jA(T.V dU,lu);
}aZ.a1(cO(T))az W rs(j go&D,j go&K){A(D.f9!=K.f9)Q D.f9>K.f9;Q D.f9?D.an>K.an:D.G<K.G;av nR(fu){a2(cI C=1;C<aZ Y;cu{go hA=cO(aZ[C]);cI S=C;bN(S>0&&rs(hA,aZ[S-1])){aZ[S]=cO(aZ[S-1]);--S;}aZ[S]=cO(hA aw bW P rb(fu,j a4&gs,F c1,F jw,F tt,F sa,B eB,F cA,at*nM){
cY>=cA)Q-1;a4 gO;at eZ z nD(gs,c1,jw,tt,sa,i,gO,cA,-1,-1,nM?&eZ:hh)Q-1;A(nM&&!eZ cF)*nM=cO(eZ);P pO=0;d9+1<E;cu pO+=c2[gO aH[gO[bn];j3 A(bd){kF;b4 aT[bn=gO[C];n9(aT);ds,eB);A(fZ>0.7){reverse(aT+1,aT+E+1);n9(aT);ds,eB+100 aw s{bD il[l];d3(il,il+E,-1);d9+1<E;
cu A(!ea[gO aH[gO[bn])il[gO aH=gO[bn;oh cx{c1,il};A(kR rz,&cx,40,cA))ds,eB);}Q pO;av ra(fu,j dc&sC,F b8,F cA,B eB,F nn){cY>=cA)Q;j3 kF;B i7=1;a2(j h&h5:sC){a4 ad;B s6=i7>1?aT[i7-1]:-1;ep)h5 Y<=1||!nD(h5,b8,nn,a0 a0 i,ad,cA,s6,-1))ad=h5;aM(H,ad)aT[i7++]=H r i7==E+1)ds,eB);
av tl(fu,F b8,F cA){h os=bR j a4&gD){dc m lw gD Y;){cI S=C+1;bN(S<gD Y&&ac[gD aH*aS[gD[S]]==ac[gD[S]]*aS[gD aH)++S;m.aD(gD aC+C,gD aC+S);C=S;}Q m;};a4 sk(cd,cd+E);h aY=os(sk);A(aY Y>=2&&aY Y<=32)gc aY,en,31,bV dY fX;fX.ck(E);b4 fX.aD((F)ac[C]*(F)iL+(F)aS[C]*(F)jc,C);
cf(bz(fX));A(fX[0 bx<0.05*fX[E/2 bx fJ){B ih=0;bN(ih<E/2&&fX[ih bx<0.05*fX[E/2 bx)++ih;A(ih>=4&&ih<=E-4){af<char>ox(E,0);a4 pK,iS;X(C,ih){ox[fX[bl]=1;pK.a1(fX[bl);}b4 A(!ox[cd aH)iS.a1(hj);h hV=os(iS);A(hV Y>12){hV aG X(a3,4)hV.aD(iS aC+a3*iS Y/4,iS aC+(a3+1)*iS Y/4);
}B cD=(B)hV Y;af<P>nx(cD+1,0),lO(cD+1,0);X(G,cD){P eD=0,N=0;aM(M,hV[G]){eD+=gh;N+=gg;}nx[G+1]=nx[G]+eD;lO[G]=N;}dL(G,cD-1,0)lO[G]+=lO[G+1];h n6=hV;X(gK,3){h pT=hV;aM(H,pK){B aI=0;F ar=db;X(G,cD){F hF=db,ju=db;aM(M,n6[G])A(M!=H){hF=b(hF,b1(M,H,b8));ju=b(ju,b1(H,M,b8));
}F aK=hF+ju-aQ*cH bj*nx[G]+bO*lO[G+1]);A(aK>ar){ar=aK;aI=G;}}pT[aI]fx}n6=cO(pT);A(gK==0||gK==2)gc n6,en,gK?130:30,bV;}}eo ai:{2,3,4,5,6,8,12,16,24})A(ai*3<=E fJ){dc dP;X(a3,ai)dP.aD(cd+a3*E/ai,cd+(a3+1)*E/ai);gc dP,en,32+ai,0.25);A(ai<=3 fJ)gc dP,en,160+ai,1.8);
A(ai<=8&&ai!=5){B lK=E/(2*ai);dc lI;lI.aD(cd,cd+lK);X(a3,ai-1)lI.aD(cd+lK+a3*E/ai,cd+lK+(a3+1)*E/ai);lI.aD(cd+lK+(ai-1)*E/ai,cd+E);gc lI,en,132+ai,0.25)r ai==8)a2(B jo=0;jo<3 fJ;++jo){F sY=(jo==0?0.005:(jo==1?0.02:0.06))*(F)aA;dc kh;d9<E;){a4 h5;P pM=0,pN=0,k9=0;
bN(C<E)aX hj;P pS=bO*pN-bj*pM z h5 cF&&cH k9+pS)>sY)bF;k9+=pS;pM+=bO;pN+=bj;h5 fx++C;}kh.a1(cO(h5))r kh Y>=2&&kh Y<=40)gc kh,en,170+jo,0.4 aw av tn(fu,F b8,F cA){A(!aZ cF){eR gw;gw.bb(aZ[0].V dU)m1 A(cK.eB==5||cK.eB==3){gw.bb(cK.V dU);aq a2(h[D,K]:op(gw)){
cY>=cA)bF;n7(gw,D,K,b8,aa?0.2:a0 cA);}oX(aZ,gw.V,54);}a4 bu;bu.a1(0);co(G,1,E){W aB=i;b4 A(aF[C]<=G&&a9[C]>=G+1){aB=Z;aq A(aB)bu.a1(G);}bu.a1(E);A(bu Y>=3){dc pi(bu Y-1);b4 pi[(B)(lower_bound(bz(bu),a9[C])-bu aC)-1].a1(C);gc pi,en,55,aa?0.2:bV r dI&&(hI||eW>E/2)){
B nm=*max_element(gJ,gJ+E);A(nm>=1&&nm<=30){dc dK(nm+1);b4 dK[gJ aH.a1(C);gc dK,en,56,aa?0.2:bV;}}av tk(fu,F&b8,F cA,at&hR,at&iP){a4 gs(E);iota(bz(gs),0);F ks=b8;P h2=iz ks,a0 a0 a0 20,cA,&hR);A(h2>=0&&ks*cH cT+h2)<0.94 fJ){F t=ks,a7=d(ks*25.0,cv(h2));
bm pY=aO?ch:-1.0L m3 5&&a7>t*1.05 fJ;++c3){F bK=sqrt(t*a7);at nX;P oq=iz bK,a0 a0 a0 29,cA,&nX);A(oq<0)bF;A(bK*cH cT+oq)<1.0)t=bK;s a7=bK j4 ch>pY){pY=ch z nX cF)hR=cO(nX aw b8=sqrt(t*a7)r aa&&bd){F lX=d(cA,bC 0.14);F tG[]={0.5,2.0,8.0,25.0};d9<4 bv<lX;
cu iz b8,tG[C],a0 a0 21+C,lX,hh;F ts[]={0.003,0.015};d9<2 bv<lX;cu iz b8,a0 ts[C],a0 25+C,lX,hh c7!bd fJ){iz b8,aa?1.0:a0 a0 0.0025,28,cA,&iP)z aa fJ)iz b8,a0 a0 0.006,27,cA,hh r bd&&aa&&E>=20)tl(aZ,en)z bd fJ)tn(aZ,en);av tp(fu,F b8,W e5,j at&hR,j at&iP,df&a6){
j3 F js=ct*0.36,bC 0.16);A(e5 bv<js){cl sK{F qX;B lJ;F sF;W iD;F sc;W sl;};sK rZ[]={{a0 0,a0 i,0.0025,Z},{aa?0.5:a0 2,a0 i,0.002,i},{aa?0.5:a0 1,a0 i,0.002,Z},{0.8,0,a0 Z,a0 Z},{a0 2,kM 0.25),i,0.002,i},{aa?0.5:a0 0,kM 0.35),i,0.002,Z},};d9<6 bv<js;cu{
j at*iF=(gj.lJ==1)?&hR:((gj.lJ==2)?&iP:hh;A(iF&&iF->oY()w A(gj.qX>0&&!aa w at bU;A(sT(aT,b8,gj.qX,iF,gj.sF,a6,js,&bU,gj.iD,bd?0.0:gj.sc,gj.sl)){ep)bU Y>=2&&(B)bU Y<=48 bv<js){eR cV;cV.bb(aT);jb(cV,bU,b8,Z,(B)bU Y<=13?0:48,js);bf(aT,cV.V dW}ds,60+C aw}
F eF=ct*0.44,bC(hD<=64?d(0.45,eT*0.14):d(0.30,eT*0.12)))z bd&&e5 bv<eF){F fU=aO?(cv(dF)):b8;A(hD<=64){oT W kz=Z;B nG=fS(360000/b(1,E*b(8,hD)),180,700);h jW=bR F f0,F dy,B jN,W ld,B sv){cY>=eF g W H=Z z pL(f0,2.0e-6,dy,jN,ld,aT,bi,eF,&H)g ds,sv);kz=H;cG};W l5=jW(m7 nG,i,70);
A(l5&&aO)fU=cv(dF)z kz bv<eF)l5=jW(m7 1400,i,71)||l5;A(l5&&kz&&dt bv<eF){F ku=cv(m)m3 3 bv<eF;++c3){A(!jW(ku,aQ,2200,Z,73+c3)||!kz||G>aA)bF;F c5=cv(m);A(fabs(c5-ku)<=ku*1e-7){k7=fN ku=c5 b0 aa&&!k7 bv<eF){
jW(fU,aQ*3.0,d(900,nG*2),i,72)j4 f1>=fH*0.96L))jW(fU,aQ*10.0,d(800,nG*2),i,76 aw s{A(nE(aT,144,m7 aa?0.0005:a0 0.0002,eF))ds,70);cY<eF&&aa&&nE(aT,120,fU,aQ*3.0,0.002,0.0005,eF))ds,71);cY<eF&&nE(aT,120,m7 a0 0.0025,eF))ds,72)b0 aZ cF){go T;T.V[0]=T.V[gW;b4 T.V[bn=fb[C];
gp(T.V dU,lu,T.aB);aZ.a1(cO(T));}nR(aZ)z aO){qo(i,ct*0.52,bC 0.15));pm();A(dI)pn(ct*0.56,bC 0.12));F gt=ct*0.62,bC 0.22);cY<gt&&kR pA oL 80);cY<gt&&kR pB oL 81);cY<gt&&mE(aT,Z,p9 oL 82);nR(aZ)ae ak=0;!aO bv<eT*0.90;++ak){B e6=d(ak,(B)aZ Y-1);eR O;
O.bb(aZ[e6].V dU)z aZ[e6].aB)qH(O,ct*0.94,bC 0.6),a6);s{sf(O,ct*0.90,bC 0.45),a6);dq&&fh(O.V))bF;A(ak>=2&&!aO)qH(O,ct*0.94,bC 0.6),a6)r ak>=6&&!aO bv<eT*0.88&&kR s4,&a6,32,ct*0.90,bC 0.08))){ds,85+ak);nR(aZ aw}A(aO&&aa){F ar=a0 iX=iZ(dF,n8,0)m1 A(!cK.f9&&cK.aB&&cK.G>f1){
F p2=cH cK.G-f1)*aQ,iW=iZ(cK.m,cK.o,0)-iX;A(p2>1e-4&&iW>bV ar=b(ar,iW/p2);}ed=fS(ar-1.0,a0 40.0);A(f1>=fH*0.995L))ed=b(ed,3.0 aw bW W ti(j B*i3,j B*k3,F k){bD gI aE,g5[l][2],nW[l][2],aT aE;ah P dP[l][2],ew[l][2],aI[l][2];ah h8 e9[l][2],bY[l];B e=0,b2=0;gI[0]=0;
a5 qt=0,gB=0,fO=0,dE=0 dr{qt^=jk[i3[J]];gB^=jk[k3[J]];fO+=nh[i3[J]];dE+=nh[k3[J]];A(qt==gB&&fO==dE)gI[++e]=J r e<2 g P p1=hv;X(C,e){B t=gI[C]+1,a7=gI[bn;kQ A(i3[J]!=k3[J]){++b2;aq X(G,2){j B*q=G?k3:i3;P cx=p1,p0=0,h4=0,fE=0;kQ aX q[J];p0+=bj*cx+hy[H]*bO;cx+=bO;
A(J<a7){h4+=c2[H][q[du];fE+=cL[H][q[du];}}dP[em=h4;ew[em=fE;aI[em=p0;g5[em=q[t];nW[em=q[a7];}kQ p1+=ac[i3[J]]r b2<2 g kF;eK;bm dG=aO?ch:-1.0L;h o1=bR F dy,P&cW,W&e8)->W{F aR[2];X(G,2)aR[G]=k*(F)dP[0][G]m4 ew[0][G]hg aI[0][G];co(C,1,e){F np[2];X(G,2){
F ji=aR[0]+b1(nW[C-1][0],g5[em,k),jj=aR[1]+b1(nW[C-1][1],g5[em,k);e9[em=jj>ji;np[G]=b(ji,jj)+k*(F)dP[em m4 ew[em hg aI[em;}aR[0]=np[0];aR[1]=np[1];}B hW=aR[1]>aR[0],fB=0;dL(C,e-1,0){bY[C]=(h8)hW;fB|=1<<hW;A(C)hW=e9[C][hW]r fB!=3){cW=0;e8=Z;Q Z;}
X(C,e)bf(aT+gI[C]+1,(bY[C]?k3:i3)+gI[C]+1 dX(gI[bn-gI[C]));P d1,gv j2(aT,d1,gv,cW,aB);e8=aB&&cW<=aA;A(e8){jA(aT,d1,gv,cW);bm an=eY(d1,gv,cW);A(an>dG){dG=an;bk}}Q aB;};P cW=0;W e8=Z;A(o1(aQ,cW,e8)&&!e8&&cW>aA){F t=aQ,a7=aQ*2.5 ae T=0;T<10&&!e8;++T){o1(a7,cW,e8)z e8){
t=a7;a7*=3.0 b0 e8)X(T,6){F bK=sqrt(t*a7);o1(bK,cW,e8);(e8?a7:t)=bK;}fK;av to(fu,F b8,W gK,df&a6){A(gK)iC(aO?cv(dF):b8);B d2=(!aZ cF&&aZ[0].f9)?aZ[0].eB:0;af<kE>>gR;A(aO)gR.a1(jC)m1{A(!cK.f9&&aO w W aB=i;a2(j h&T:gR){B y=0 dr y+=(T[J]!=cK.eM);A(y<b(4,E/10)){
aB=Z;aq}A(aB){gR.a1(cK.V);A(gR Y>=4)aq}A(gR cF)gR.a1(aZ[0].V);af<kX<bm,kE>> >bJ;h iD=bR j b3){A(ap>aA)Q;F f0=cv(cq);a2(j h&o:bJ)ti(O.V,o.cJ dU,f0);bm an=eY(dT);B tH=b(6,E/15),km=-1,fk=E+1,iN=-1;X(C,(B)bJ.cR()){B y=0 dr y+=(bJ[bl[J]!=bh);A(y<fk){fk=y;
km=C r iN<0||bJ[C bx<bJ[iN bx)iN=C;}h fB=bR){kE>D;D[0]=D[gW;bf(&D[1],&p 1]dX E);Q make_pair(an,D);};A(fk<tH){A(km>=0&&an>bJ[km bx+1e-12L)bJ[km]=fB()c7(B)bJ Y<6)bJ.a1(fB());s A(iN>=0&&an>bJ[iN bx+1e-12L)bJ[iN]=fB();};F ql=ct*0.54,bC 0.24)lw gR Y bv<ql;cu{
F bt=d(ql,bC(C?0.045:0.12));eR O;O.bb(gR[C]dU);dq){iE(O,Z,bC(bt-c9())*0.55,Z);jX(O,Z,bt,a6,Z);iD(O)b0 aO&&gK)iC(cv(dF));W n5=((d2>=20&&d2<60)||(d2>=120&&d2<180))&&bd&&(!aa||(aO&&f1>=fH*0.85L)));W nL=(f2>=fH*0.997L))||(i2>E/2)j4((!n5&&!e3&&!nL)||fZ>0.65)bv<eT*0.72){
F pc=d(0.42,(eT-c9())*0.28);A(pc>0.04){eR O;O.bb(dn);nJ(O,bC pc,a6,0.55,0.30);dq bv<eT-0.05){iE(O,Z,ct-0.04,bC 0.08),Z);iD(O)r gK)iC(cv(dF)aw F qE=(n5||nL)?0.06:(e3?0.16:0.22),cE=(n5||nL)?0.12:(e3?0.28:0.45),fp=eT-0.01;eR n;n.bb(aO?dn:aZ[0].V dU);P dK=dF;
bm li=ch;B aY=0,iB=0;F sx[]={0.30,0.70,1.35};B jd[]={0,3,7};bN(c9()<fp){++iB;F g7=fp-c9();A(g7<0.012)bF;F bt=d(0.24,g7),jY=bC bt;A(aY>=2&&iB%3==2&&bJ Y>=2){a4 lY;X(C,(B)bJ.cR())A(!aO||bJ[C bx>=ch*0.985L)lY.a1(C);A(lY Y>=2)n.bb(bJ[lY[ao(B)lY Y)]].cJ dU);
s A(aO)n.bb(dn)c7 aO)n.bb(dn);B fa=(iB-1)%3,ee=jd[fa]+(aY>=3?d(10,aY):0);A(ee>0&&iB>1)tj(n,a6,d(ee,b(4,d(20,E/8))));F g3=(aY>=3&&iB%3==0)?b(cE,0.42):cE;bm tq=ch;A(g3>0.04)nJ(n,bC bt*g3,a6,sx[fa],0.25);W iG=aO&&ch>tq+1e-12L;bm tr=ch;A(n.j9<=aA bv<jY){
iE(n,Z,bC(jY-c9())*0.50,aY>=2||iB==1);jX(n,Z,jY,a6,i);iD(n)c7 aO bv<jY){n.bb(dn);jX(n,Z,jY,a6,i);iD(n);}W pv=aO&&ch>tr+1e-12L;A(iG||(g3>=0.12&&pv&&ee>0))cE=d(0.65,cE*1.25+0.06);s A(g3>0.04)cE=b(qE,cE*0.78);A(pv&&!iG&&!ee)cE=b(qE,cE*0.88)j4 ch>li+1e-12L){li=ch;
aY=0;A(gK&&llabs(dF-dK)>b(2000LL,(cT+dK)/50)){dK=dF;iC(cv(dF)aw s{++aY;A(aO bv<fp){n.bb(dn);iE(n,Z,d(fp,bC 0.05),aY%2==0);jX(n,Z,d(fp,bC 0.06),a6,i);A(ch>li+1e-12L){li=ch;aY=0 b0 aY>=8)aY=0;}}j3 A(bd&&aO){bf(aT,dn dW n9(aT);fh(aT)r aO){P bi;W aB z gp(dn,bi,aB)){
aO=Z m1 A(fh(cK.V dU))aq}}}B main(){using namespace sn;ol=mJ::now();ah sJ fQ;E=(B)ek;A(E<=0)Q 0;hv=ek;aA=ek;bT=(E+63)>>6;aQ=1.0/(F)aA;b4{mu[C]=fQ.nl();ac[C]=ek;aS[C]=ek;hy[C]=ek;cT+=mu[C];oe+=aS[C]*hv+hy[C]*ac[C];jc+=ac[C];iL+=aS[C];}ac[E]=aS[E]=hy[E]=mu[E]=0;
mx=cT+100000LL*(E-1);b4{X(S,E)c2[gf=fQ.nl();c2[C][E]=c2[E][C]=0;}c2[E][E]=0;b4{X(S,E)cL[gf=(dJ)fQ.nl();cL[C][E]=cL[E][C]=0;}cL[E][E]=0;kp=(B)ek;nu.fW(kp);X(C,kp)aX(B)ek-1,M=(B)ek-1;nu[C]={H,M};cb[kH;d7[M]fx}b4{ns[C]=aF[C]=(B)ek;nt[C]=a9[C]=(B)ek r E==1){B N[3]={
1,0,1};i8(N);Q 0 r E==2){B hJ[4]={2,0,1,2},cj[4]={2,1,0,2};fh(hJ);fh(cj);i8(aO?dn:hJ);Q 0;}df a6(0x2291A20261217ULL^(a5)(E*1000003+kp)^(a5)aA);b4{jk[C]=a6 .ky();nh[C]=a6 .ky();}iota(cd,cd+E,0);cf(cd,cd+E,ko);{P cx=hv;nQ=0;b4 aX hj;hk=C;nQ+=bj*cx+hy[H]*bO;
cx+=bO;}}aa=(F)jc*(F)iL*0.1*aQ>0.03;qo(Z,ct*0.08,0.25));pm();P iI=0;b4 iI+=a9[C]-aF[C]+1;eW=(B)(iI/E);mt=(eW<=b(12,E/5));hD=0 dr{B G=0;b4 A(aF[C]<=J&&a9[C]>=J)++G;hD=b(hD,G);}hI=i;d9<E&&hI;cu A(ns[C]>1||nt[C]<E)hI=Z;bd=!dI&&hI;F ow=lr 50000LL*(E-1)));{
F q9=0,qA=0,iF=0,d5=1e30,bs=db;B bL=0,eE=E>200?2:1;d9<E;C+=eE)a2(B S=C+1;S<E;S+=eE){F D=b1(C,S,ow),K=b1(S,C,ow);q9+=D+K;qA+=D*D+K*K;iF+=fabs(D-K);d5=d({d5,D,K});bs=b({bs,D,K});bL+=2 r bL){F e=q9/bL,lL=sqrt(b(a0 qA/bL-e*e));kc=lL>1e-12?lL:(bs-d5);
fZ=lL>1e-12?fS(1.0-(iF/(bL/2))/(1.5*lL),a0 1.0):dC}}W e5=(kc>1e-12)z e5){d9<E&&!e5;cu X(S,E)A(C!=S&&(c2[gf||cL[gf)){e5=fN}gu(hE,0,gl(hE));A(E<=18||hD<=14){so(sA,ct*0.50,1.5))j4 k7){i8(dn);Q 0 b0 dI)pn(ct*0.20,bC 0.35));s b4 jD[C]=gr[C];A(e5)rr();af<go>aZ;
B aT aE;F p8=ct*0.22,bC 0.30);cl sH{W ba;oi mg;B lm;W ru;};sH lS[]={{i,s3,0,Z},{Z,s2,0,Z},{i,pB,64,Z},{Z,s5,64,Z},{i,pA,64,i},{Z,p9,64,i}};X(C,6)A((!lS[C].ru||dI)&&(C<2||c9()<p8)&&mE(aT,lS[C].ba,lS[C].mg,nullptr,lS[C].lm,p8))ds,C+1);P qV=0;b4{le bs=0;
X(S,E)A(!ea[gf)bs=b(bs,c2[gf);qV+=bs;}F b8=cv(qV);A(e5){iC(b8);F rt[]={a0 0.25,1.0,4.0,16.0}ae cS=0;cS<(aa?5:2)bv<eT*0.22;++cS){oj cx{b8,rt[cS]};A(kR s1,&cx,32,eT*0.25))ds,10+cS)b0!e5&&aO&&f1<=f2){i8(dn);Q 0;}F cA=ct*0.30,bC 0.50);at hR,iP;A(e5 fJ)tk(aZ,en,hR,iP);
tp(aZ,b8,e5,hR,iP,a6)j4 k7){i8(dn);Q 0;}to(aZ,b8,e5,a6);i8(aO?dn:aZ[0].V dU);Q 0;}
