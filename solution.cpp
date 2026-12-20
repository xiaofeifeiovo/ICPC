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
#define bj __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bj __attribute__((noinline))
#else
#define bj
#endif
#define A if
#define B int
#define H double
#define V return
#define h false
#define X bool
#define n true
#define i min
#define f max
#define aB for
#define v const
#define d2 else
#define t auto
#define bF void
#define a0 push_back
#define af static
#define aU break
#define z continue
#define d3 inline
#define pu data
#define nH clear
#define iO long
#define bi vector
#define pw size
#define bT while
#define bb swap
#define bm emplace_back
#define ei second
#define hZ sizeof
#define nJ begin
#define pv empty
#define eo reserve
#define px move
#define cr clamp
#define dp memset
#define dB struct
#define dL first
#define g1 fabs
#define f6 int16_t
#define er sort
#define iR sqrt
#define gQ __builtin_popcountll
#define gJ reverse
#define h8 resize
#define i0 memcpy
#define ig nth_element
#define iZ uint8_t
#define kH __builtin_ctz
#define kI __builtin_ctzll
#define kX constexpr
#define b(i,n) for(int i=0;i<(n);++i)
#define aA(i,v) for(int i:v)
#define aI(i,a,b) for(int i=(a);i<=(b);++i)
#define eH(i,n) for(int i=1;i<=(n);++i)
#define bu(i,a,b) for(int i=(a);i<(b);++i)
#define dW(v) v.begin(),v.end()
#define fT(i,a,b) for(int i=(a);i>=(b);--i)
#define aK &&aZ()<k
#define ah bE,cL,bK
#define dD &&aZ()
#define eY Y,a2,bG
#define cJ B F,B M
#define aa }bj bF
#define au j,l,D
#define bP b(C,J)
#define aY as[E]
#define r )V h;
#define ce aB(B C=0;C
#define e3 V h;
#define b3 b(E,J)
#define de c=d1(P.eg);
#define al b8[E]
#define ao P.dh
#define aG [m+1]
#define aL [m+2]
#define aE a6[E]
#define bD .pu()
#define aM aC[E]
#define fF ;Y;Y&=Y-1)
#define df aF.nG(1,J
#define bJ aF.nG(
#define be S[G]
#define bB E][O]
#define cc std::px
#define eW aB(B d=0;d<
#define bC }bj X
#define dd bG[E][G]
#define fm b(Z,hY)aB(aP
#define ag .nH();
#define cd eH(G,J)
#define kq v B*S=P.S,*bL=P.bL;X dJ=h
#define aW S[F]
#define bU }d2 A(
#define e2 A(ao<=a7
#define cu ;}d3 bF
#define bN .Z[Z]
#define cv S[F-1]
#define eX aI(G,F,M)
#define hH P.eg,P.dK,ao)
#define aX {B E=
#define bO ;}d3
#define gV T j,T l,T D
#define bV aF.nI
#define bn [&](B
#define jR aY*b8[O]-as[O]*al
#define kr D,eY);T ah;jc(P,eY,ah)
#define hI T bE,T cL,T bK
#define bI .pw()
#define dC S[M+1]
#define fl bi<gk>&aD
#define aJ V n;
#define iE {B N=bL
#define o ;}A(
#define aS }}A(
#define b2 S[M]
#define eU F,M,ah)
#define eV jb.pz()
#define b4 af B
#define n8 E]bN;Q;Q&=Q-1){B O=gl(Z,Q)
#define n9 aI(O,0,J)A(a5(E,O)){H Z=iU
#define ky aB(B F=1;F<J aK;++F)
#define b5 :0.0
#define cf =-1e30
#define cg bL[Z]
#define bW [G+1]
#define bQ 0.0;
#define bX iP&P
#define nA {A(D<1||D>J||(D>=F&&D<=M)
#define bf [G-1]
#define bg iO H
#define jS aA(O,dq[E])
#define dG D<=a7
#define cx el(ck
#define gW l9(aD,a8
#define ai [C]]
#define e8 .dl(E);
#define gX ,j,l);ej
#define hJ B eY;q4(F,
#define hK T au;X a5;
#define iF *(J+2))
#define jT b(O,J)A(E!=O
#define fJ =nullptr
#define fr cG.nJ()
#define n4 T&j,T&l,T&G){v B*S=K.S
#define dF M-F+1
#define ks aI(G,aC[E],a6[E])
#define eZ d1(fO)
#define kt a8[0]=a8[J+1]=J
#define n5 aA(O,(cU?cB[E]:by[E]))
#define fG .nJ()
#define c8 .pv()
#define bz dJ=n
#define fH .a0(E);
#define n6 ,H k,dn&aF,X cp){X dJ=h
#define e4 py(P);
#define e5 F][M]
#define n7 ((!bV(2)&&ek[E])||!cN
#define ku T&g2,T&je,T&c3
#define kv ;A(nM(P,ah,c)&&
#define s ;A(!
#define fq |=1ULL<<
#define cK ,hY)
#define fI C].ei
#define kw aA(Z,cB[S[G]])
#define e6 H c,H
#define kx q9(P,F,M,fQ,c
#define ea ;using
#define cw a[1]
#define e7 C][D]
#define dE P.be
#define fn aZ()>=k
#define n1 S[D+1],S[D],S[D+1]
#define ac 0.0,
#define fo .end())
#define cT }}d2
#define fp aB(v t&
#define n2 =-Z;fP=f(fP,g1(Z))
#define n3 dp(fQ+F,0,hZ(char)*
#define pX ;bT(D>='0'&&D<='9'){
#define bp ;aB(B
#define eb C][W]
#define eB iQ[G]
#define ci K.c1
#define iI iR(y*x)
#define iJ P.q1(eY)
#define bS [&](
#define eC dk[O]
#define gb ,cH,aw)
#define jX S+F,S+M+1
#define cy aK;++
#define bq aU;}
#define cA ;}d2
#define cz F,M)
#define eD ;A(aQ
#define fx au,a5)
#define l3 K.j,K.l,K.D
#define w ){A(
#define c0 [W]]
#define cj ;A(D
#define dI C+1]
#define eE a[0]
#define pd (cM>y&&cM<x)?cM:((y>0.0&&x<1e8)
#define pe ){char D=em();bT(D&&D<=' ')D=em()
#define hM bV(100)
#define l4 dk[E].dj(O)
#define kz aB(B W=0;W<i
#define eA K.cl
#define dH P.eg
#define ch {B F
#define iH .dj(Z)&&
#define l0 P.lA(eY,ah);
#define b6 [C])
#define gZ b(C,G)
#define pY (eA[D]-eA[M]);ej(cv,dC,cv,aW gX
#define pZ eE>cw){bb(eE,cw);bb(ap[0],ap[1
#define jU ].eI(d4 cK
#define nC T j=0,l=0,D=0;X
#define pa b7);aA(O,(cU?cB[b7]:by[b7]))--
#define jV aI(E,0,J)
#define fK hZ(B)
#define dg y,x
#define fu as[O]
#define jW E].a0(O)
#define bR v B*
#define l1 aA(Z,cB[E])
#define pb ;H ak;T dc;B c4;A(qA(N,ak,dc,c4)
#define ga eG*0.5
#define pc f(0LL,a1(E,p)-aq[E])+f(0LL,a1
#define l2 ,0,hZ(ax)iF
#define fv .q0();
#define fw .dj(E)
#define e9 a[2]
#define fs eh[E]
#define ft ;d2 A(
#define iG b(C,aN)
#define hL -2.0e-6*
#define bY i(J,
#define nB bN fF jd(gl(Z,Y))
#define bo B N=
#define c9 1.0,
#define gY [m];af
#define gd eo(J)
#define ge hc[E]
#define gf b8[O]
#define gg ek[E]
#define bh ,H k
#define ee aC[O]
#define gh ha(cm,
#define iL b(Z,hY)
#define po A(aw&&ay>a3*1.15&&ao<bk(0.995)&&
#define pp B hd=-1,jf=-1,jg=-1;T c6=0,dR
#define pq aB(B l=K.bc;l>=0;l=dT[l].aR)
#define l6 ad(E,O,c)
#define gi nL[E]
#define nE ;A(O>ak){ak=O;
#define iM 1;b7=n
#define iN cN[E])
#define jZ q7,q6,q5
#define pr &&!a9;++D)a9=fS(F+1,N-1,D)
#define eF cJ,B D
#define d0 l8 bD
#define ps *expl(-(bg)D/(bg)a7)*expl(-2.0e-6L*(bg
#define pt d bD+d bI,iS);aA(E,d)gv[E]=cC++
#define l7 a8[a++]=dE;
#define ja aX hb[C];
#define nF b3{A(aZ()>nN)V;
#define ef [F-1]
#define ec a6[O]
#define gc (en+j
#define av );}}
#define fL N+1)
#define ph ag b3 ch=g?Z:E,M=g?E:Z s dS[e5
#define pi {dm[c5[fI]=P;qB[D++]=c5[fI;
#define pj aI(G,M+1,D)A(G-i9<aC[be]r
#define iK (v iP&K
#define nD aA(O,cB[E])A(
#define hP k-aZ()
#define ed ;++d)
#define fz =0;bP
#define hQ g0[d].
#define hR cI[C].
#define hS (B E,B
#define hT iE[gj[
#define jY aT&&q8()
#define pk (gu>0&&fE>0)?iT[bV(fE)]:df
#define pl ]=K>1e-300?1.0/(K+1e-15)b5;}
#define pm =0 pX O=O*10+(D-'0');D=em()
#define pn ;A(a>=N&&a<F)a9=fS(N,a,F)
#define hU b8[F]
#define hV di[G]
#define hW q3(aD,
#define hX ab.fN(
#define fM ;}aS
#define hN nK[E]
#define l5 iP P;P.fN(
#define pf ,S,au,k))aU;A(dG){ex(S);
#define hO q2[D]
#define pg ;}fT(C,J-1,0)aX ew[C];jS
#define fy ;X a5
namespace rU{using namespace std ea T=iO iO ea aP=unsigned iO iO ea kj=uint32_t ea js=int32_t ea lm=chrono::steady_clock ea aO=bi<B>ea cW=bi<H>ea f0=bi<pair<B,B>>ea gP=bi<pair<H,B>>ea cq=bi<bi<B>>;kX B m=500,qu=8,ln=64 ea gw=array<B,m+2>;template<class ey>d3 B q(v ey&O){
V(B)O bI cu eu(gP&O,B G,X K=h){B aR=q(O);A(G<aR)ig(O fG,O fG+G,O fo;A(K)er(O fG,O fG+i(G,aR));}lm::time_point o1;kX H ck=(H)TIME_LIMIT_SEC;d3 H aZ(){V chrono::duration<H>(lm::now()-o1).count()bO H el(H D,H g){V i(D,aZ()+g);}dB qr{af kX size_t o4=1<<20;char M[o4];
size_t C=0,aR=0;d3 char em(w C>=aR){aR=fread(M,1,o4,stdin);C=0 s aR)V 0;}V M[C++]bO T pz(pe;T O pm;}V O bO js mh(pe;js O=0,a1=0;B g pm o D=='.'){D=em()pX A(g<3){a1=a1*10+(D-'0');++g;}D=em(av bT(g<3){a1*=10;++g;}V O*1000+a1;}};dB dn{aP K[4];
explicit dn(aP rT=0x9e3779b97f4a7c15ULL){t hA=[](aP&Y){aP bG=(Y+=0x9e3779b97f4a7c15ULL);bG=(bG^(bG>>30))*0xbf58476d1ce4e5b9ULL;bG=(bG^(bG>>27))*0x94d049bb133111ebULL;V bG^(bG>>31);};b(C,4)K[C]=hA(rT);}af d3 aP oj(aP Y,B G){V(Y<<G)|(Y>>(64-G))bO aP hk(){
v aP e=oj(K[1]*5,7)*9,d=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=d;K[3]=oj(K[3],45);V e bO B nI(B aR){V(B)(((kj)hk()*(aP)aR)>>32)bO B nG(B y,B x){V y+nI(x-y+1)bO H k8(){V(hk()>>11)*(1.0/9007199254740992.0)bO H rO(){H E=k8();V log(E<1e-18?1e-18:E)bO B oS(B dZ){
aP Y=hk();kj e=(kj)(((Y>>32)*100)>>32);V(B)(((Y&0xFFFFFFFFULL)*(kj)i(e<30?1:(e<65?4:(e<90?12:dZ)),dZ))>>32 av;dB ax{aP Z[qu];d3 bF q0(){dp(Z,0,hZ(Z))cu dl(B C){Z[C>>6]fq(C&63)cu gp(B C){Z[C>>6]&=~(1ULL<<(C&63))bO X dj(B C)v{V(Z[C>>6]>>(C&63))&1ULL cu h5(v ax&bc,B fD){
b(C,fD)Z[C]|=bc.Z[C]bO X eI(v ax&bc,B fD)v{b(C,fD)A(Z[C]&bc.Z b6 aJ e3}d3 X pI(v ax&bc,B fD)v{aP F=0;b(C,fD)F|=Z[C]&~bc.Z[C];V F==0 bO B rz(B fD)v{B D=0;b(C,fD)D+=gQ(Z b6;V D;}};B J,j5,hY;T iA,a7,ll,m4,iV,j2=0,eP=0,en=0,lp=0;H a3=ac fB=bQ d3 H la(){V(1.0+fB)*a3;
}js o3 aG,bd aG aG;f6 br aG aG;T as aG,b8 aG,hl aG,lD[m];B mt[m],m5[m],aC[m],a6[m];f0 m6;ax dk[m],eh[m];X dS[m][m],f7[m],k7 aL;aO cB[m],by[m],ew,iT;f0 pL;B ba[m],hc[m],gv[m],g8[m],hb[m];H k5[m];X cZ=h;T iy aG,iz aG;float dM[m][m];X mA=h,lB=h;aP kp[m],n0[m];
H e0=ac jO=ac hD=bQ X cQ=h,mW=h,ae=h,fC=h,qI=h,db=h,aj=h,i7=h;B fU=0,eR=0,gu=0;B cN[m],ek[m];B gj[m][ln],dv[m][ln];X aQ=h;gw l8;T fO=-1,lP=0,ds=numeric_limits<T>::f();bg cO=-1.0L;H oD cf;B kU=0,kT=0,kS=0;bj bg dw(gV w lp==0)V 100.0L ps)l);A gc<=0)V 0.0L;
V 100.0L*((bg)gc)/(bg)lp)ps)l)bO H ht(gV){T oX=en+j;V(oX>0?log((H)oX):-30.0)-a3*D hL l;bC j8(T lF,T ns,T eN,T h0,T nr,T lW){bg eT=dw(lF,ns,eN),fi=dw(h0,nr,lW);A(eT>fi+1e-18L)aJ A(eT+1e-18L<fi r A(lF!=h0)V lF>h0;A(eN!=lW)V eN<lW;V ns<nr;bC lR(gV){
V dG&&(!aQ||j8(au,fO,lP,ds))bO T bk(H a1){V(T)((bg)a7*(bg)a1)bO X q8(){V jO>1e-12||hD>1e-9 bO H d1(T j){V 1.0/f(c9(H)gc))bO H ad hS O,H gR){V gR*bd[bB hL br[bB bO X qM(gV,T c6,T dR,T aV,X aT){V aT?(D<aV):(dG&&(aV>a7||j8(au,c6,dR,aV)))cu cP(B*g,bR K){g[0]=g[J+1]=J;
i0(g+1,K+1,fK*J)cu q4(eF,B&Y,B&a2,B&bG){Y=D>M?F:D;a2=D>M?M:F-1;bG=D>M?D:M bO B gl(B Z,aP Q){V(Z<<6)|kI(Q)cu ka(bR S,ku){T Y=iA,D=0,j=0,l=0;cd ch=be;D+=hU*Y+hl[F]*as[F];Y+=as[F];A(G<J){j+=bd[F][S bW];l+=br[F][S bW];}}g2=j;je=l;c3=D;bC d8(bR S,ku,X&ii){b4 oG[m],cR[m],P=0;
++P;ii=n;cd ch=be;A(F<0||F>=J||oG[F]==P){ii=h;e3}oG[F]=P;cR[F]=G;A(G<mt[F]||G>m5[F])ii=h;}aB(t[E,O]:m6)A(cR[E]>=cR[O])ii=h;ka(S,g2,je,c3);V ii&&c3<=a7;aa pK(bR S,gV w!lR(au))V;T jZ fy s d8(S,jZ,a5)||!lR(jZ))V;aQ=n;cP(d0,S);fO=q7;lP=q6;ds=q5;cO=dw(jZ);
oD=ht(jZ)cu ki(bR S,gV w D>a7)V s aQ||cO<=0.0L||ht(au)>=oD-1e-6)pK(S,au);bC ex(bR S){hK A(!d8(S,fx r X os=lR(au);A(os)pK(S,au);V os bO X iS(cJ){T p=as[F]*b8[M],e=as[M]*hU;A(p!=e)V p<e;V hU!=b8[M]?hU>b8[M]:F<M;aa lU(v cq&dq,X&a5){a5=n;aO mV(J,0);b3 jS++mV[O];
ew ag aO a;a.gd;b3 A(!mV[E])a fH b(a9,q(a))aX a[a9];ew fH jS A(!--mV[O])a.a0(O)o q(ew)!=J){a5=h;V;}b3{dk[E]fv fs fv}aA(E,ew)jS{eC e8 eC.h5(dk[E]cK pg{fs.dl(O);fs.h5(eh[O]cK;}}aa rK(){b3{cB[E]ag by[E]ag f7[E]=(aM==aE);}dp(k7,0,hZ(X)iF;cQ=h;gu=0;b3{A(f7[E]){
++gu;A(aM>=1&&aM<=J)k7[aM]=n;}fm Q=eh[n8 s fs.eI(eC cK){cB[jW;by[O]fH cQ=n;}}}qI=(gu>0);db=(gu>=f(8,J/20));iT ag pL ag aB(B G=1;G<=J;w k7[G]){++G;z;}B K=G;bT(G<=J&&!k7[G]){iT.a0(G);++G;}pL.bm(K,G-1);}b3 b(O,J)dS[bB=(E==O||l4||aM+1>ec||aE+1<ee||(fs.dj(O)&&fs.eI(eC cK));
dp(g8,0,fK*J);aA(E,ew)nD g8[O]<g8[E]+1)g8[O]=g8[E]+1;aa lZ(){eP=j2;b3{T li=0;fm Q=eh[n8;A(hc[O]<ge)li+=jR;}lD[E]=li;eP+=li;}aa oT(X lf bh){cq dq(J);b3 dq[E]=cB[E]bp f8=0;f8<16&&(f8==0||aZ()<k);++f8){X a5=n;lU(dq,a5)s a5)aU;X b7=h;aA(E,ew)jS A(ee<aM+1){ee=aM+iM pg A(aE>ec-1){
aE=ec-iM;}}b4 di aL;b(g,2)b(O,J){B p=J+1,e=0;v ax&K=g?eh[O]:eC;bR N=g?a6:aC;fm Q=K bN;Q;Q&=Q-1){B G=N[gl(Z,Q)];++hV;p=i(p,G);e=f(e,G)o e>=p w!g){B D=0;aI(G,p,e)A(hV){D=f(D,G-1)+hV;hV=0 o ee<D+1){ee=D+iM;cT{B D=J+1;fT(G,e,p)A(hV){D=i(D,G+1)-hV;hV=0 o ec>D-1){
ec=D-iM;}}}}b4 bw aL aL;eH(F,J+1)dp(bw[F],0,fK iF;bP++bw[aC ai[a6 ai;fT(F,J,1)eH(M,J)bw[e5+=bw[F+1][M]+bw[F][M-1]-bw[F+1][M-1];eH(F,J)aI(M,F,J){B D=bw[e5 cj==dF&&D<J&&(bw[1][M]-bw[1]ef>D||bw[F][J]-bw[M+1][J]>D))b(W,J)A(aC[W]<F||a6[W]>M w aC[W]>=F&&aC[W]<=M){
aC[W]=M+iM o a6[W]>=F&&a6[W]<=M){a6[W]=F-iM;}}}X dV=h;b3 jT&&aE<=ee&&!eC fw){dq[jW;eC e8 eC.h5(dk[E]cK;dV=n o!dV){T ox=ll;b3 bu(O,E+1,J)ox+=eC fw?aY*gf:(l4?fu*al:i(aY*gf,fu*al));T dQ=a7-ox;A(dQ>=0){b3 bu(O,E+1,J)A(!eC fw&&!l4){T g=jR;A(g>dQ){dq[O]fH dV=n;
bU-g>dQ){dq[jW;dV=n;aS!dV&&(lf||dQ<=a7/200)&&dQ<a7/5+1){aB(B E=0;E<J cy E){ax cV=dk[E];cV e8 jT&&!eC fw&&!l4){ax nw=eh[O];nw.dl(O);T l=0;X d6=h;ce<hY&&!d6;++C)aB(aP Q=cV.Z[C];Q&&!d6;Q&=Q-1)ch=gl(C,Q);b(W,hY)aB(aP Y=nw.Z[W]&~eh[F].Z[W]&~dk[F].Z[W]fF{B M=gl(W,Y);
T g=as[F]*b8[M]-as[M]*hU;A(g>0&&(l+=g)>dQ){d6=n;bq aS d6){dq[O]fH dV=n;}}}}aS dV){b7=n;lU(dq,a5)s a5)aU;b3 dq[E]ag b3 fm Q=eh[n8 s fs.eI(eC cK)dq[jW;aS lf&&b7)mA=n s b7)bq X a5=n;lU(dq,a5);A(lf&&!a5)mA=n;rK();aa qX(){b4 bc[m],e[m];bP{bc[C]=ae?ba[C]:hb[C];
e[bc ai=C;}iy[0]=iz[0]fz aX bc[C];iy[dI=iy[C]+aY;iz[dI=iz[C]+al;}t a1=bn E,B G)->T{V al*iy[G]+aY*(iV-iz[G]);};af T aq[m];b3 aq[E]=a1(E,cr(e[E],aM-1,aE-1));b3{dM[E][E]=0.0f;jT)ch=f(aM,ee-1)-1,M=i(aE,ec-1)-1;T d6;A(ae){T Y=aY+fu,a2=al+gf;B p=0,a9=J;bT(p<a9){
B Q=(p+a9)>>1;A(Y*b8[bc[Q]]<=a2*as[bc[Q]])a9=Q;d2 p=Q+1;}d6=pc(O,p)-aq[O])cA{B ho[5]={e[E],e[O],(e[E]+e[O])>>1,F,M};d6=1LL<<62;aA(p,ho){p=F<=M?cr(p,f(0,F),bY M)):cr(p,0,J);d6=i(d6,pc(O,p)-aq[O])av dM[bB=(float)((d6+f(0LL,jR)/2)*a3 av}dB nx{dB dK{B et,ir;T dY;
};bi<bi<dK>>j;aO f9,f8,a;explicit nx(B aR):j(aR),f9(aR),f8(aR){a.eo(aR);}bF ls hS O,T D){j[E].a0({O,q(j[O]),D});j[O].a0({E,q(j[E])-1,0});bC qQ(B K,B d){fill(dW(f9),-1);a ag f9[K]=0;a.a0(K);b(a9,q(a))aX a[a9];aB(t&l:j[E])A(l.dY>0&&f9[l.et]<0){f9[l.et]=f9[E]+1;
a.a0(l.et av V f9[d]>=0;}bj T nl hS d,T a1 w E==d||!a1)V a1 bp&C=f8[E];C<q(j[E]);++C){t&l=j[E][C];A(l.dY>0&&f9[l.et]==f9[E]+1)A(T N=nl(l.et,d,i(a1,l.dY))){l.dY-=N;j[l.et][l.ir].dY+=N;V N;}}V 0;}bj T qC(B K,B d){T a1=0;bT(qQ(K,d)){fill(dW(f8),0);bT(T N=nl(K,d,1LL<<60))a1+=N;
}V a1;}};bj bF mT(v aO&b0,aO&gE,B&cC bh){B G=q(b0)s G)V;A(G==1||aZ()>k){t d=b0;er(d bD,pt;V;}T jy=0,oV=0;gZ{gE[b0 ai=C;jy+=as[b0 ai;oV+=b8[b0 ai;}aO gD,mI;{nx g(G+2);B gO=G,ey=G+1;T bM=0;gZ aX b0[C];T F=al*jy-aY*oV;A(F>0){g.ls(gO,C,F);bM+=F;bU F<0)g.ls(C,ey,-F);
nD gE[O]>=0)g.ls(gE[O],C,10000000000000000LL);}T ie=g.qC(gO,ey);A(bM-ie>0)gZ(g.f9[C]>=0?gD:mI).a0(b0 b6;}aA(E,b0)gE[E]=-1;A(gD c8||mI c8){t d=b0;er(d bD,pt;V;}mT(gD,gE,cC,k);mT(mI,gE,cC,k);aa ng(H k){B cC=0;aO gE(J,-1),fR(J);iota(dW(fR),0);mT(fR,gE,cC,k);
bC qg(B rd,X cU,v ax&pM,bR qc){b4 ld[m],f1[m];B gx fz A(!pM.dj(C)){ld[C]=qc[C]s ld b6 f1[gx++]=C;}aB(B G=rd;cU?(G<=J):(G>=1);G+=cU?1:-1){B dc=-1,ak=cU?(J+1):0;b(C,gx)aX f1[C];A(cU?(aM<=G&&aE<ak):(aE>=G&&aM>ak)){ak=cU?aE:aM;dc=C;aS dc<0||(cU?(ak<G):(ak>G))r B E=f1[dc];
f1[dc]=f1[--gx];n5 A(!pM.dj(O)&&!--ld[O])f1[gx++]=O;}aJ}using qn=H(*)(B,B,B,bF*);bj X j9(B*S,X cU,qn qE,bF*hp,B eS=48 bh=1e9){ax bA;bA fv b4 bE[m];b3 bE[E]=(B)(cU?by[E]bI:cB[E]bI);S[0]=S[J+1]=J;gP bx;bx.gd;X jk=ae||fC;b(K,J){B G=cU?(K+1):(J-K),cY=-1,rN=cU?S bf:S bW;
bx ag b3 A(!bA fw&&!bE[E]&&(cU?aM<=G:aE>=G)){bx.bm(-qE(E,rN,G,hp),E);A(cY<0||(cU?(aE<a6[cY]||(aE==a6[cY]&&iS(E,cY))):(aM>aC[cY]||(aM==aC[cY]&&iS(cY,E)))))cY=E o cY<0 r B b7=-1;A(eS>0&&q(bx)>1 w jk){b7=min_element(dW(bx))->ei;bA.dl(pa bE[O]cA{er(dW(bx));B nf=0;
aB(t[j4,E]:bx){(bF)j4;A(E==cY){b7=E;aU o(nf&3)==0 dD>k){eS=0;aU o nf++>=eS)aU;bA e8 n5--bE[O];A(qg(G+(cU?1:-1),cU,bA,bE)){b7=E;bq n5++bE[O];bA.gp(E)fM b7<0||(b7==cY&&!jk)){b7=cY;bA.dl(pa bE[O];}be=b7;}
aJ bC op(B cC,B b9,v cW&dV,aO&k9 bh=1e9,cW*c7 fJ,cW*ct fJ w cC<=0||b9<cC r H fA=1e30,az cf;aB(H Y:dV)A(Y<1e16){fA=i(fA,Y);az=f(az,Y)o fA>az r H b1=f(1e-12,az-fA);kX T lo=10000000000LL,qo=100000000000000LL,o2=1LL<<60;bi<T>F(cC*b9),E(cC+1,0),O(b9+1,0),bZ(b9+1);
b(C,q(dV))F[C]=(dV[C]>=1e16)?qo:(T)llround((dV[C]-fA)/b1*lo);aO N(b9+1,0),pQ(b9+1,0);bi<char>bA(b9+1);eH(C,cC){A((C&31)==0 dD>k r N[0]=C;B fc=0;fill(dW(bZ),o2);fill(dW(bA),0);do{bA[fc]=1;B oq=N[fc],hz=0;T jE=o2,r1=E[oq];v T*jh=&F[(oq-1)*b9];eH(W,b9)A(!bA[W]){
T D=jh[W-1]-r1-O[W]cj<bZ[W]){bZ[W]=D;pQ[W]=fc o bZ[W]<jE){jE=bZ[W];hz=W;aS!hz r aI(W,0,b9){A(bA[W]){E[N c0+=jE;O[W]-=jE cA bZ[W]-=jE;}fc=hz;}bT(N[fc]);do{B hz=pQ[fc];N[fc]=N[hz];fc=hz;}bT(fc);}k9 .assign(cC,-1);eH(W,b9)A(N[W]>=1&&N[W]<=cC)k9[N[W]-1]=W-1;
b(C,cC)A(k9[C]<0||dV[C*b9+k9 ai>=1e16 r A(c7){c7->h8(cC);b(C,cC)(*c7)[C]=fA+(H)E[dI/lo*b1 o ct){ct->h8(b9);b(W,b9)(*ct)[W]=(H)O[W+1]/lo*b1;}aJ bC oK(B cE,H gC aG aG,v H*is,H dA,H dP,B di,H*pC,H*pD,X pE){H r2=di>1?f(ac dP/di-(dA/di)*(dA/di))b5;H jq=iR(r2)*0.10;
A(jq<=1e-12 r af H it aG,aH aG;H f8=1.0/jq;b(E,cE){H az=is[E];b(O,cE){H Z=gC[bB;gC[bB=(Z>-1e29&&(Z-az)*f8>-650.0)?exp((Z-az)*f8)b5;}it[E]=aH[E]=1.0;}b(a,20){b(O,cE){H K=bQ b(E,cE)K+=gC[bB*it[E];aH[O pl b(E,cE){H K=bQ b(O,cE)K+=gC[bB*aH[O];it[E pl}b(C,cE){
A(it[C]>1e-300)pC[C]=is[C]-jq*log(it b6 ft!pE)pC[C]=bQ A(aH[C]>1e-300)pD[C]=-jq*log(aH b6 ft!pE)pD[C]=bQ}aJ}af float(*lY)[m]=dM;d3 X gA(H Y){V g1(Y)<1e300;aa rH(H nN){af float kJ[m]gY H bG[m]aL,nL[m]aL,nK[m]aL,h9[m];lY=dM;H d=f(1e-8,0.30*jO);
A(J<4||!cQ||fC||db||!aj||mA||d<=1e-8||!gA(d)||!(a3>0.0)||!gA(a3))V;nF B p=aM,e=aE;A(p<1||p>e||e>J)V;b(G,p)dd=bQ aI(G,e+1,J+1)dd=bQ t a1=bn G)->T{V al*iy bf+aY*(iV-iz bf);};T Q=a1(p);aI(G,p+1,e)Q=i(Q,a1(G));aI(G,p,e)dd=exp(-((H)(a1(G)-Q)*a3)/d);gi[0]=bQ cd gi[G]=gi bf+dd;
gi[J+1]=gi[J];hN[J+1]=bQ fT(G,J,1)hN[G]=hN bW+dd;hN[0]=hN[1];H K=gi[J]s(K>0.0)||!gA(K))V;H ou=1.0/K;aI(G,0,J+1){gi[G]=-d*log(f(1e-12,gi[G]*ou));hN[G]=-d*log(f(1e-12,hN[G]*ou));}aI(G,p,e)dd=(H)(a1(G)-Q)*a3;}nF H Q=1e300,K=bQ ks{H a=bQ aA(F,by[E])a+=nL[F]bf;
aA(M,cB[E])a+=nK[M]bW;dd+=a;A(dd<Q)Q=dd o!gA(Q))V;ks{dd=exp((Q-dd)/d);K+=dd*dd o!(K>0.0)||!gA(K))V;h9[E]=1.0/iR(K)s gA(h9[E]))V;}nF kJ[E][E]=dM[E][E];jT w dS[bB){kJ[bB=dM[bB;z;}B F=f(aM,ee-1),M=i(aE,ec-1);v H*jP=bG[E],*jQ=bG[O]+1;H ok=ac dA=ac dP=ac ol=bQ B G=F;
aB(;G+3<=M;G+=4){ok+=jP[G]*jQ[G];dA+=jP bW*jQ bW;dP+=jP[G+2]*jQ[G+2];ol+=jP[G+3]*jQ[G+3];}H K=(ok+dA)+(dP+ol);aB(;G<=M;++G)K+=jP[G]*jQ[G];H eq=K*h9[E]*h9[O]s gA(eq))V;H D=-d*log(cr(eq,1e-12,1.0));float bZ=0.5f*(dM[bB+(float)(D+(f(0LL,jR)/2)*a3))s gA(bZ))V;
kJ[bB=bZ;aS aZ()<=nN)lY=kJ;aa i8(H c){v float(*eS)[m]=lB?dM:lY;H eO=f(eP,aQ?ds:eP)*a3;H da=(eO>0.10)?i(3.5,1.00*iR(1.0+f(fB,eO>0.85?6.0 b5))):0.02;af H gC aG aG,is aG,oo aG,oF aG;X pN=h;A(J>=4){H dA=ac dP=bQ B di=0;b3{H az cf;jT&&!dS[bB){H Z=l6-da*eS[bB;gC[bB=Z;
A(Z>az)az=Z;dA+=Z;dP+=Z*Z;++di cA gC[bB cf;is[E]=az;}pN=oK(J,gC,is,dA,dP,di,oo,oF,h);}B rb=i(J-1,40),ov=i(J-1,24);gP c5;c5 .gd;cW cG;cG.gd;b4 dm[m],P=0;H a4=0;B g4=0;b(g,2)b3{++P;B D=0;c5 ag cG ag b(O,J)ch=g?O:E,M=g?E:O;A(F==M||dS[e5)z;H Z=ad(F,M,c)-da*eS[e5;
c5 .bm(-(pN?(Z-(g?oo[F]:oF[M])):Z),O)s g)cG.a0(ad(F,M,c)-da*dM[e5)o!g&&!cG c8){B Q=q(cG)/2;ig(fr,fr+Q,cG fo;a4+=*max_element(fr+Q,cG fo-cG[Q];++g4;}B*qB=g?dv[E]:gj[E];B hC=i(rb,q(c5));A(hC>0){eu(c5,hC,n);b(C,hC)pi aS ov>0&&q(c5)>hC&&da>0.01){aB(t&ow:c5){B O=ow.ei;
ow.dL=-ad(g?O:E,g?E:O,c);}B ic=i(q(c5),hC+ov);eu(c5,ic,n);ce<ic&&D<ln;++C)A(dm[c5[fI]!=P)pi}}(g?gg:iN=D o g4>0)hD=a4/g4;}dB iP{B S aL,bL aG;T c1 aL,cl aL,ik aL,ij aL,i3 aL,i2 aL;T eg=0,dK=0,dh=0;X kE=h;bj bF fN(bR F){cP(S,F);mG();aa mG(){
c1[0]=cl[0]=ik[0]=ij[0]=i3[0]=i3[1]=i2[0]=i2[1]=0;ka(S,eg,dK,dh);od(1);aa od(B y){aI(G,f(1,y),J)ch=be;bL[F]=G;T mr=as[F],oP=hU;ik[G]=ik bf+mr*cl bf;ij[G]=ij bf+mr*oP;c1[G]=c1 bf+mr;cl[G]=cl bf+oP;A(G>1){bo S bf;i3[G]=i3 bf+bd[F][N]-bd[N][F];i2[G]=i2 bf+br[F][N]-br[N][F];
}}kE=h cu kZ(w kE)od(1);aa rJ(B y,B x){aB(B G=f(1,y),l=bY x);G<=l;++G)ch=be;bL[F]=G;c1[G]=c1 bf+as[F];cl[G]=cl bf+hU;}kE=n cu kF(cJ,T&bE,T&cL,T&bK)v{A(!kE){bE=i3[M]-i3[F];cL=i2[M]-i2[F];bK=2*(ik[M]-ik ef)+(ij[M]-ij ef)-(cl ef+cl[M])*(c1[M]-c1 ef);V;}bE=cL=0;
T c3=0,b9=0,oi=0,h9=0;eX aX be,O=S[F+M-G];c3+=oi*al;oi+=aY;b9+=h9*gf;h9+=fu;A(G<M){B Z=S bW;bE+=bd[Z][E]-bd[E][Z];cL+=br[Z][E]-br[E][Z];}}bK=b9-c3 bO X lX(cJ)v aX aW,O=b2;A(M<aM||M>aE||F<ee||F>ec r l1 A(cg<=M r aA(Z,by[O])A(cg>=F r aJ bC q1(eF)v{A(ae)aJ B i9=dF,p1=D-M;
eX A(G+p1>a6[be]r pj A(i9<=p1){eX kw{B io=cg;A(io>M&&io<=D r cT{aI(G,M+1,D)aA(Z,by[S[G]]){B io=cg;A(io>=F&&io<=M r}}aJ bC kR(cJ)v{A(ae)aJ eX{B d9=F+M-G;A(d9<aC[be]||d9>a6[be]r}eX kw A(cg<=M r aJ bC qW(eF)v{B i9=dF,p9=D>M?D-i9+1:D;b(d,i9)aX S[M-d];A(p9+d<aM||p9+d>aE r}
A(D>M){pj eX kw A(cg<=D r}d2{bu(G,D,F)A(G+i9>a6[be]r eX{kw A(cg<=M r aA(Z,by[S[G]])A(cg>=D&&cg<F r}}V n cu g6(hI,B y,B x){eg+=bE;dK+=cL;dh+=bK;rJ(dg);aa lw(cJ,hI){bb(aW,b2);g6(ah,cz;aa lA(eF,hI){rotate(jX,S+D+1);g6(ah,F,D);aa o8(cJ,hI){gJ(jX);g6(ah,cz;aa qP(eF,hI){
gJ(jX)cj>M)rotate(jX,S+D+1);d2 rotate(S+D,jX);g6(ah,i(F,D),f(M,D)av;d3 bF ej(eF,B g,T&j,T&l){j+=bd[e5-bd[D][g];l+=br[e5-br[D][g]cu lh iK,cJ,T&j,T&l,T&D){bR S=K.S;B E=aW,O=b2;D=(fu-aY)*(eA[M-1]-eA[F])+(al-gf)*(ci[M-1]-ci[F])+fu*al-aY*gf;j=l=0;ej(cv,O,cv,E gX(E,dC,O,dC,j,l);
A(F+1==M)ej(O,E,E,O,j,l);d2{ej(O,S[F+1],E,S[F+1]gX(S[M-1],E,S[M-1],O,j,l av d3 bF jc iK,eF,n4;j=l=0;G=(ci[D]-ci[M])*(eA[M]-eA ef)-(ci[M]-ci ef)*pY(S[D],aW,b2,dC gX(b2,n1,j,l)cu nv iK,cJ,n4;K.kF(F,M,j,l,G);ej(cv,b2,cv,aW gX(aW,dC,b2,dC,j,l)cu ql iK,eF,n4;K.kF(F,M,j,l,G);
T Y=ci[M]-ci ef,a2=eA[M]-eA ef cj>M){G+=(ci[D]-ci[M])*a2-Y*pY(S[D],b2,b2,dC gX(aW,n1,j,l)cA{G+=Y*(eA ef-eA[D-1])-(ci ef-ci[D-1])*a2;ej(S[D-1],b2,S[D-1],S[D]gX(aW,S[D],cv,aW gX(cv,dC,b2,dC,j,l av d3 bF py iK w K.dh<=a7)ki(K.S,K.eg,K.dK,K.dh)bO X nM iK,gV,H gR){
V K.dh+dG&&(en+K.eg<=0||gR*j hL l-a3*D>1e-13)&&j8(K.eg+j,K.dK+l,K.dh+D,K.eg,K.dK,K.dh);}af H mN aG aG;af float no aG aG;bj bF qR(e6 fV,H fP=ac B kK=0 bh=1e9,X gU=h){(bF)k;(bF)gU;af H h7 aG,eN aG,gI aG,du aG,mJ aG,lb aG,lS aG aG,nX aG;aI(C,0,J)h7[C]=eN[C]=gI[C]=du[C]=-1e18;
t iU=bn E,B O,H Q){V(E==J||O==J)?0.0:(c*bd[bB-fV*br[bB-Q*dM[bB);};t a5=bn E,B O){V E==J?(O<J&&ee<=1):(O==J?(E<J&&aE>=J):!dS[bB);};jV n9(E,O,fP);h7[E]=f(h7[E],Z);du[O]=f(du[O],Z);}aI(C,0,J){A(h7[C]<-1e17)h7[C]=bQ A(du[C]<-1e17)du[C]=bQ}jV n9(E,O,fP);eN[O]=f(eN[O],Z-h7[E]);
gI[E]=f(gI[E],Z-du[O]);}aI(C,0,J){mJ[C]=0.5*(h7[C]+(gI[C]<-1e17?0.0:gI b6);lb[C]=0.5*((eN[C]<-1e17?0.0:eN b6+du b6 o J>=6&&kK>=0){H dA=ac dP=bQ B di=0;jV{H az cf;n9(E,O,fP);lS[bB=Z;A(Z>az)az=Z;A(E<J&&O<J){dA+=Z;dP+=Z*Z;++di;cT lS[bB cf;nX[E]=az;}oK(J+1,lS,nX,dA,dP,di,mJ,lb,n);
}jV aI(O,0,J){H Z=iU(E,O,0.0)-mJ[E]-lb[O];mN[bB=Z;no[O][E]=(float)Z;}}af aO hg[m],iw gY ax fj[m],gK gY float hi[m],j3[m];T mS=0;bj X qS(e6 fV){B bx=0;cW cG;aO aH;cG.gd;aH.gd;b(Z,J){fj[Z]fv gK[Z]fv hg[Z]ag iw[Z]ag hi[Z]=j3[Z]=0.0f;}b(Z,J){X b1=h;b(g,2){
cG ph)cG.a0(c*bd[e5-fV*br[e5);}B aR=q(cG);A(aR<12)z;bo aR/2,a=(4*aR)/5;ig(fr,fr+a,cG fo;H mD=cG[a],az=*max_element(fr+a,cG fo;ig(fr,fr+N,fr+a);H oW=cG[N],es=az-mD;A(es<=1e-6||es<=2.1*f(1e-9,mD-oW))z;H qw=mD+0.15*es;aH ph&&c*bd[e5-fV*br[e5>=qw)aH.a0(E)o!aH c8&&q(aH)<=i(16,aR/5)){
ax&Q=g?gK[Z]:fj[Z];aA(E,aH){Q e8(g?iw[E]:hg[E]).a0(Z);}(g?j3[Z]:hi[Z])=(float)(0.95*(az-oW));b1=n;}}bx+=b1;}V bx>=f(8,J/4);aa nY(){T ip=0,bx=ll;bP ja bx+=al*ip;ip+=aY;}mS=bx;b4 hm[m],dt gY H d5[m],cX[m];B cF fz ja hm[cF]=dt[cF]=C;d5[cF]=aY;cX[cF]=al;++cF;
bT(cF>=2&&d5[cF-2]*cX[cF-1]>d5[cF-1]*cX[cF-2]){dt[cF-2]=dt[cF-1];d5[cF-2]+=d5[cF-1];cX[cF-2]+=cX[cF-1];--cF;}}X nm=h;b(d,cF){H rI=cX[d]>0.0?d5[d]/cX[d]b5;aI(C,hm[d],dt[d])ja k5[E]=cX[d]>0.0?rI*al:(H)aY;A(g1(k5[E]-aY)>1e-6*f(c9(H)aY))nm=n;}}cZ=nm&&(bx>eP+f(1LL,a7/30));
aa lk(){lB=!lB;bP{B rt=J+1-a6[C],cC=J+1-aC[C];aC[C]=rt;a6[C]=cC;bb(dk[C],eh b6;bb(by[C],cB b6;bb(as[C],b8 b6;}bP bu(W,C+1,J){bb(bd[eb,bd[W]b6;bb(br[eb,br[W]b6;bb(dS[eb,dS[W]b6;bb(dM[eb,dM[W]b6;}gJ(ba,ba+J);bP hc[ba ai=C;lZ();gJ(hb,hb+J)s ae&&aj)nY();}dB qt{
B cE=0,P=0,dZ=0;bi<aP>jJ;aO jK,hw;d3 B nW(aP G)v{V(B)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(cE-1));}bF o7(B K){cE=K;jJ.assign(cE,0);jK.assign(cE,0);hw.assign(cE,0);P=1;}bF fN(B dY){B K=1;bT(K<dY)K<<=1;o7(K);dZ=0;}bF nH(){++P;dZ=0;}bF qH(){t a5=cc(jJ);t eq=cc(jK),jy=cc(hw);
B rx=cE,rw=P;o7(cE<<1);b(C,rx)A(jy[C]==rw){bo nW(a5 b6;bT(hw[N]==1)N=(fL&(cE-1);hw[N]=1;jJ[N]=a5[C];jK[N]=eq[C];}}B qG(aP mY,B ru w dZ*2+4>=cE)qH();bo nW(mY);bT(hw[N]==P w jJ[N]==mY)V jK[N];N=(fL&(cE-1);}hw[N]=P;jJ[N]=mY;jK[N]=ru;++dZ;V-1;}};
bj X lE(e6 fV,H ay,B gN,X h2,B*ms,ku bh,X*km fJ,H fP=ac B kK=0,X gU=h,H*oA fJ,bR jr fJ,H rB=0.0 w km)*km=h;dB qp{X M;~qp(w M)lk(av nR{gU};A(gU)lk();cq iQ(J+2),lM,gT;B me=0;cd{bP aX ba[C];A(aM<=G&&aE>=G)eB fH}me=f(me,q(eB));}X bH=(me>64),bA=h2&&qS(c,fV);X gL=kK<0,hF=aj&&!gL;
B dL=-1;A(gL w!bA||!bH r b3 A(!hi[E]w dL>=0||aM>1 r dL=E;}}qR(c,fV,fP,bA?0:kK,k,gU);H es=aZ();X co=h2&&hF&&cZ,fE=bH||bA||co;X kk=h2&&hF&&a7>=eP&&(!co||eP>=bk(0.90));T rm=(a7-eP)+(co?a7/30:0);af ax eS aL,lr aL,m3[m],lO aL,lN aL;af X mg aL;b4 b1[m],dm[m],mj=0;
af T mU[m],lx[m],oM[m],mP[m],ji gY H mQ gY aO et aG;ax j6{},oY{};A(fE){dp(eS l2;dp(lr l2;dp(mg,0,hZ(X)iF;dp(lO l2;b3{j6 e8 mg[aE]=n;B e=ge;mU[e]=aY;lx[e]=al;oM[e]=lD[E];aI(G,a6[E],J)eS[G]e8 ks{lr[G]e8 lO[G].dl(e)fM bH){gT.h8(J+2);b3{m3[E]fv aA(Z,by[E])m3[E].dl(Z);
A(by[E]c8)oY e8}cd{gT[G]=eB;er(gT[G]fG,gT[G].end(),[](cJ){V a6[F]<a6[M];});}gP c5;c5 .gd;jV{c5 ag et[E]ag b(O,J)A(E==J?ee<=1:(E!=O&&!dS[bB))c5 .bm(-mN[bB,O);B d=i(32,q(c5));eu(c5,d,n);b(C,d)et[E].a0(c5[fI);aS co){dp(lN l2;A(bH)lM.h8(J+2);bP ja b1[E]=C;mP[C]=aY;
ji[C]=al;mQ[C]=k5[E];ks{lN[G].dl(C);A(bH)lM[G]fH}}}dB qq{aP Q,a9;H aq;B bc,D,N;f6 F;};dB o0{H K;T O;f6 p;B aR,N;};ax pW{};bi<qq>g5={{0ULL,0ULL,ac 0,1,-1,(f6)-1}},cI;bi<ax>hq,mq,f3,mo,aH,mp,kW,mn,ho,ml;X kn=bH&&hF&&(!co||kk);A(fE)hq.a0(pW);A(bH)f3 .a0(oY);
A(bA)aH.a0(pW);A(kn)kW.a0(j6);A(co)ho.a0(j6);bi<o0>bs={{ac 0,(f6)J,-1,-1}},dT;bi<bi<f6>>m7(J+2);cq m9(J+2);qt fe;fe.fN(f(512,gN*8));b4 mC[m],nc[m],o6 gY T il aG,im aG,d5[m],cX[m],lc[m],nb[m],k1 aG,in aG;af H k2 aG,nk[m],nd[m],gt[64];B rc=bH?4:(gN>=2500?6:8),p3=bH?12:64;
X dY=bH;gP g3,fg,bl;g3 .gd;H p2=es;cd{A((G&7)==0){H d=aZ();A(d>k r A((h2||jr)&&!(G&31)){H a1=28*(k-d)/((d-p2+1e-7)*(J-G+1));A(a1<0.96)gN=i(gN,f(16,B(gN*a1)));p2=d;}}B gy=q(eB),gS=(B)iQ bW bI s gy r aP qD=(!bH&&gy==64)?~0ULL:(!bH?((1ULL<<gy)-1ULL):0ULL);
aP jG=0,nP=0,nQ=0,o5=0,lu[64];B bv[64]s bH w jr)b(W,gS)A(jr[iQ bW c0>G)o5 fq W;aA(E,iQ[G])mC[E]=-1;b(W,gS)mC[iQ bW c0=W;b(C,gy)aX eB[C];bv[C]=mC[E];A(aE==G)jG fq C;A(aE==G+1)nP fq C;A(aE<=G+2)nQ fq C;aP F=0;b(W,gy)A(dk[E].dj(eB[W]))F fq W;lu[C]=F;cT b(C,gy)o6[eB ai=C;
A(hF){il[0]=im[0]fz aX ba[C];X j=aM>G;il[dI=il[C]+(j?aY:0);im[dI=im[C]+(j?al:0)o!bH)b(C,gy){B e=hc[eB ai;d5[C]=il[e];cX[C]=im[e]o co){k1[0]=in[0]=0;k2[0]=bQ bP ja X j=aM>G;k1[dI=k1[C]+(j?aY:0);in[dI=in[C]+(j?al:0);k2[dI=k2[C]+(j?k5[E]b5 av}m7 bf.h8(bs bI);
m9 bf.h8(bs bI);b(C,q(bs)){m7 bf[C]=bs[C].p;m9 bf[C]=bs[C].N;}cI ag dT ag fe ag B qd=i(bH?12:3,J-G);b(fa,q(g5)){v t&aw=g5[fa];B fY=aw.D s fY)z;ax d4,eO;A(fE)iL d4 bN=j6 bN&~hq[fa]bN;aP Q=aw.Q,eL=0,jB=0,oE=0;X jC=h;B lJ=0 s bH){eL=qD^Q;aP iD=jG&eL;A(iD&(iD-1))z;
jB=iD?iD:eL s iD&&G<J){aP pS=nP&eL;B du=gQ(pS);A(du>2)z;A(du==2)jB&=pS o!iD&&G+1<J){aP pT=nQ&eL;B jA=gQ(pT);A(jA>3)z;A(jA==3)jB&=pT o!jB)z;aB(aP Y=Q fF{B C=kI(Y);A(bv[C]>=0)oE fq bv[C];cT{iL eO bN=lr[G]bN&d4 bN;aI(g,0,qd)A(g==0||((g<=3||!(g&1))&&mg[G+g])){
B D=0;iL D+=gQ(eS[G+g]bN&d4 bN)cj>g+1){jC=n;aU o D==g+1){iL eO bN&=eS[G+g]bN;lJ=g+1;aU;aS jC)z;B iq=0;iL{eO bN&=f3[fa]bN;iq+=gQ(eO bN)o!iq)z o hF w!co||kk){T kP=0,kQ=0 s bH){aB(aP Y=eL fF{B C=kI(Y),E=eB[C];lc[C]=aY*(cX[C]+kQ)-al*(d5[C]+kP)-lD[E];kP+=aY;kQ+=al;
cT{fm Y=kW[fa]bN&lO[G]bN fF{B e=gl(Z,Y);lc[e]=mU[e]*(im[e]+kQ)-lx[e]*(il[e]+kP)-oM[e];kP+=mU[e];kQ+=lx[e]fM co){T ip=0,mE=0;H oZ=bQ fm Y=ho[fa]bN&lN[G]bN fF{B e=gl(Z,Y);nk[e]=0.55*(mP[e]*(in[e]+mE)-ji[e]*(k1[e]+ip))+0.45*(mQ[e]*(in[e]+mE)-ji[e]*(k2[e]+oZ));
ip+=mP[e];mE+=ji[e];oZ+=mQ[e];}}}v o0*g0=&bs[aw.bc];B lC[64];b(d,fY){H K=hQ K;B a1=G==1?dL:-1;A(bA&&hQ p<J)aA(Z,hg[g0[d].p])A(aH[fa]iH!fj[Z jU w!gL)K-=hi[Z];d2{A(a1>=0)K cf;a1=Z;}}lC[d]=a1;gt[d]=K;}t qA=bn N,H&ak,T&dc,B&c4)->X aX eB[N];T c7=(hF&&(!co||kk))?lc[bH?ge:N]:0;
H da=hF?ay*(co?nk[b1[E]]:(H)c7)b5,jD=bQ A(gL){aA(Z,iw[E])A(d4 .dj(Z)){H mc=0.30 s fj[Z].pI(d4 cK)mc+=0.15;A(fj[Z].eI(fj[E]cK||gK[Z].eI(gK[E]cK)mc+=0.25;jD-=mc*hD;A(a6[Z]<J){d4 .gp(E);X qb=!gK[Z jU;d4 e8 A(qb r}}bU bA w aH[fa]fw w hi[E]>0.0f&&!fj[E jU)jD+=hi[E];
A(j3[E]>0.0f&&!gK[E jU)jD+=j3[E];}d4 .gp(E);aA(Z,iw[E])A(d4 iH!gK[Z jU)jD-=j3[Z];d4 e8}H eQ=(G==J?mN[E][J]b5)-da+jD;v float*gr=no[E];ak cf;dc=0;c4=-1;b(d,fY){A(gL&&((lC[d]>=0&&lC[d]!=E)||(G>1&&!fj[E].dj(hQ p))))z;A(kk&&hQ O+c7>rm)z;H O=gt[d]+gr[hQ p]+eQ nE dc=hQ O+c7;
c4=aw.bc+d;}}V c4>=0;};t oU=bn N,H ak,T dc,B c4)aX eB[N];aP p8=!bH?(oE|(bv[N]>=0?(1ULL<<bv[N]):0ULL)):0ULL,p7=aw.a9^kp[E];B C=fe.qG(!bH?p8:p7,q(cI));A(C<0){C=q(cI);cI.a0({p8,p7,ak,-1,0,fa,(f6)E});}B l=q(dT);dT.a0({ak,dc,(f6)E,hR bc,c4});hR bc=l;++hR D;A(ak>hR aq)hR aq=ak;
}s bH){aB(aP Y=jB fF{bo kI(Y);A((Q&lu[N])!=lu[N])z pb)oU(N,ak,dc,c4);cT{g3 ag++mj;t jd=bn E)->X{A(!eO fw||dm[E]==mj r dm[E]=mj;bo o6[E]pb){nd[N]=ak;nb[N]=dc;nc[N]=c4;g3 .bm(-ak,N);aJ}e3};A(gL&&G>1){b(d,fY)aA(E,hg[g0[d].p])jd(E);bU gL||(lJ>0&&lJ<=14)){fm Y=eO nB cA{
B rA=bA?3:(fY<=2?14:9);t lt=bS v aO&O,B p){B j=0;aA(E,O)A(jd(E)&&++j>=p)bq;b(d,fY){B p=hQ p;A(bA&&p<J)aA(E,hg[p])jd(E);lt(et[p],rA)o bA)fm Y=eO bN&aH[fa]nB;lt(gT[G],6);A(aj)lt(co?lM[G]:eB,8);A(q(g3)<(bA?3:p3))fm Y=eO nB;}B fk=gL&&G==1?q(g3):i(p3,q(g3));eu(g3,fk);
b(C,fk){bo g3[fI;oU(N,nd[N],nb[N],nc[N])fM cI c8 r X eq=(q(cI)>gN);A(eq)dY=n;B mZ=eq?gN:q(cI);fg ag A(eq){b(C,q(cI))fg.bm(-hR aq+(jr?rB*gQ(hR Q&o5)b5),C);eu(fg,gN);}g5 ag bs ag g5 .eo(mZ);t iu=bS X a1,bi<ax>&O w a1){O ag O.eo(mZ av;iu(fE,mq);iu(bH,mo);iu(bA,mp);
iu(kn,mn);iu(co,ml);b(d,mZ){v t&K=cI[eq?fg[d].ei:d];B ih=q(bs)s eq&&!bH){pq bs.a0(dT[l])cA{bl ag pq bl.bm(-dT[l].K,l);B fk=i(q(bl),rc);eu(bl,fk);b(W,fk)bs.a0(dT[bl[W].ei]);}g5 .a0({K.Q,K.a9,K.aq,ih,q(bs)-ih,-1,(f6)-1});A(fE){ax F=hq[K.N];F.dl(K.F);mq.a0(F);
A(bH){ax e=f3[K.N];e.gp(K.F);aA(O,cB[K.F])A(m3[O].pI(F cK)e.dl(O);mo.a0(e)o bA){ax M=aH[K.N],e;M.gp(K.F);iL e bN=j6 bN&~F bN;aA(Z,hg[K.F])A(e iH!M iH!fj[Z].eI(e cK)M.dl(Z);aA(Z,iw[K.F])A(e iH!M iH!gK[Z].eI(e cK)M.dl(Z);mp.a0(M)o kn){ax e=kW[K.N];e.gp(hc[K.F]);
mn.a0(e)o co){ax e=ho[K.N];e.gp(b1[K.F]);ml.a0(e)fM fE)hq.bb(mq);A(bH)f3 .bb(mo);A(bA)aH.bb(mp);A(kn)kW.bb(mn);A(co)ho.bb(ml)o oA)*oA=aZ()-es;A(bs c8 r A(km)*km=!dY;fg ag b(C,q(bs))fg.bm(-bs[C].K,C);er(dW(fg));A(nR.M){lk();nR.M=h;}X eQ=!h2&&!dY,kc=h;B b9=i(q(fg),eQ?8:24);
bg c4=-1.0L;T aV=1LL<<62;b4 cR aL;b(d,b9){B C=fg[d].ei,N=bs[C].N;cR[0]=cR[J+1]=J;cR[J]=bs[C].p;fT(G,J-1,1){cR[G]=m7[G][N];N=m9[G][N]o gU)gJ(cR+1,cR+J+1);hK d8(cR,fx s a5)z;A(dG)ki(cR,au);A((eQ&&!d)||(!eQ&&(dG?(!kc||c4<0||dw(au)>c4):(!kc&&D<aV)))w dG)c4=dw(au);
d2 aV=D;kc=n;cP(ms,cR);g2=j;je=l;c3=D;}}V kc;bC qF(e6 fV,H ay,B*ms,ku bh){X eQ=h;V lE(c,fV,ay,J<=18?30000:4096,h,ms,g2,je,c3,k,&eQ,ac 0,h)&&eQ;}using qm=X(*)(H,H,H,B*,T&,T&,T&,H);bj X rV(qm kY bh){B S aL;nC dJ=h;A(kY(ac ac a3,S,au,k)){ex(S);bz;}
H c=d1(aQ?fO:50000LL*(J-1)),y=ac x=1e9;ce<9 cy C w!kY(c,2.0e-6,a3,S,au,k))aU;bz;A(dG){ex(S);A gc>0){H cM=d1(j);A(g1(cM-c)<=c*1e-9){i7=n;bq(c*gc)<1.0?y:x)=c;c=pd?iI:cM);A(y>0.0&&x<=y*(1.0+1e-6))aU;z;cT{H md=a3,fe=a3*2.0 fy=h bp K=0;K<28 cy K w!kY(c,2.0e-6,fe pf a5=n;
bq md=fe;fe*=2.5 o a5)aB(B K=0;K<12 cy K){H Q=0.5*(md+fe)s kY(c,2.0e-6,Q pf fe=Q cA md=Q;}}H cM=d1(aQ?fO:j);A(g1(cM-c)<=c*1e-5)aU;c=pd?iI:cM);}V dJ;bC lT(v aO&b0,e6 ff,aO&fh bh,B cY=-1,B mx=-1,cW*c7 fJ,cW*ct fJ){B G=q(b0)s G){fh ag aJ}A(G==1){fh=b0;aJ}B K=G+1;
H fP=1e-6;cW Q(K*K,0.0);A(cY>=0&&cY<J)gZ{H Z=ad(cY,b0[C],c);Q[G*K+C]n2 o mx>=0&&mx<J)gZ{H Z=ad(b0[C],mx,c);Q[C*K+G]n2;}gZ aX b0[C];b(W,G)A(C!=W&&!dS[E][b0 c0){H Z=ad(E,b0[W],c)-ff*dM[E][b0 c0;Q[C*K+W]n2;}}H hu=fP*40.0;gZ{Q[C*K+C]=1e18;b(W,G)A(C!=W&&dS[b0 ai[b0 c0)Q[C*K+W]=hu;
}Q[G*K+G]=1e18;aO ap s op(K,K,Q,ap,k,c7,ct)r aO aw(K,-1);cq d7;b(C,K)A(aw[C]<0){aO D bp Y=C;aw[Y]<0;Y=ap[Y]){aw[Y]=1;D.a0(Y);}d7 .a0(cc(D));}aB(B F=q(d7);F>1 aK;--F){bo-1,a=-1,Y=-1,a2=-1;H ak=1e30;b(C,q(d7))A(!d7[C]c8&&(N<0||d7[C]bI<d7[N]bI))N=C;v t&aH=d7[N];
B id=q(aH);b(bc,q(d7))A(bc!=N&&!d7[bc]c8){v t&gq=d7[bc];B y=q(gq);b(C,id)aX aH[C],eL=aH[(C+1)%id];H hq=Q[E*K+eL];b(W,y){B O=gq[W],pO=gq[(W+1)%y];H g=Q[E*K+pO]+Q[O*K+eL]-hq-Q[O*K+pO];A(g<ak){ak=g;a=bc;Y=C;a2=W;}}aS a<0)aU;v t&gq=d7[a];B y=q(gq);aO gG;gG.eo(y+id);
aI(d,0,a2)gG.a0(gq[d]);eH(d,id)gG.a0(aH[(Y+d)%id]);bu(d,a2+1,y)gG.a0(gq[d]);d7[a]=cc(gG);d7[N]ag}fh ag fh.eo(G);b(g,2)fp D:d7)A(!D c8){bo-1;b(C,q(D))A(D[C]==G)N=C;A((N>=0)!=(g==0))z;bu(d,(N>=0?1:0),q(D)){B O=D[((N>=0?N:0)+d)%D bI];A(O<G)fh.a0(b0[O]av V q(fh)==G;
aa lQ(B*S w!ae||J<=2)V;T au;ka(S,au);B dt=0;X kO=(dG);bg aq=kO?dw(au):-1.0L;T aV=D;bu(e,1,J){B a1=S[e],K=S[e+1],p=S[e==1?J:e-1];j+=bd[p][a1]-bd[a1][K];l+=br[p][a1]-br[a1][K];D+=(m4-as[a1])*b8[a1]-as[a1]*(iV-b8[a1]);A(dG){bg N=dw(au)s kO||N>aq){kO=n;aq=N;dt=e;
aV=D;}bU!kO&&D<aV){aV=D;dt=e;aS dt>0)rotate(S+1,S+1+dt,S+J+1);aa kB(B*S){l5 S);e2||ao>bk(1.035))V;H de eW 35&&ao>a7 ed{pp=0,aV=0;H dt cf;eH(F,J)aX P.aW,y=aM,x=aE;aA(Z,by[E])y=f(y,P.cg+1);l1 x=i(x,P.cg-1);aI(D,y,x)A(D!=F){hJ F,D,eY);T j,l,G;jc(P,eY,j,l,G);
A(G>=0)z;H e=(c*j hL l-a3*G)/(-G*a3);A(e>dt&&iJ){dt=e;hd=Y;jf=a2;jg=bG;c6=j;dR=l;aV=G fM hd<0)aU;P.lA(hd,jf,jg,c6,dR,aV);de}e2){cP(S,P.S);e4}bC jo(bX,v f0&a4,e6 ay,X aT bh,X&cH,X&aw){cH=aw=h;B aN=q(a4);A(aN<2||aN>13||fn r B F=a4 .front().dL,M=a4 .back().ei,jt=P.cv,kA=P.dC;
X ra=(dF==aN);B cn[13],jF[13],eQ[13],dQ[13],ca[13];T hf[13],eK[13];af ax ly[13],hh[13];aP gS[13]={},np[13]={};iG{B Y=a4[C].dL,a2=a4[fI;cn[C]=a2-Y+1;jF[C]=P.S[Y];eQ[C]=P.S[a2];hf[C]=P.c1[a2]-P.c1[Y-1];eK[C]=P.cl[a2]-P.cl[Y-1];B p=F,e=M-cn[C]+1;
ly[C]fv hh[C]fv b(d,cn[C])aX P.S[Y+d];p=f(p,aM-d);e=i(e,aE-d);ly[C]e8 hh[C].h5(dk[E]cK;}dQ[C]=p;ca[C]=e;}iG b(W,C)A(ly[W].eI(hh[C]cK){gS[C]fq W;np[W]fq C o ra)iG{dQ[C]=f(dQ[C],F+gQ(gS b6);ca[C]=i(ca[C],M-gQ(np b6);A(dQ[C]>ca[C]r}b4 am aL,eM aL;T c6=dH,dR=P.dK,aV=ao;
X f5=h;t cS=bS bR a){X hA=n;b(d,aN)A(a[d]!=d){hA=h;aU o hA){aw=n;V;}cP(am,P.S);bo F;b(d,aN)aI(G,a4[a[d]].dL,a4[a[d]].ei)am[N++]=dE;hK d8(am,fx s a5)V cj>a7)cH=n;A(qM(au,c6,dR,aV,aT)){c6=j;dR=l;aV=D;f5=n;cP(eM,am av;t lH=bn C,B W)->H{V aT?0.0:ad(C==aN?jt:eQ[C],W==aN+1?kA:jF[W],c);
};{H iU[14][14],pP[14],ev[14];iG{pP[C]=lH(aN,C);ev[C]=lH(C,aN+1);b(W,aN)iU[eb=C==W?-1e18:lH(C,W);}B gO=1<<aN;v H eG cf;af H an[(1<<13)*13];af iZ cD[(1<<13)*13];b4 jv[1<<13];af T jw[1<<13];fill(an,an+gO*aN,eG);jv[0]=0;jw[0]=0;bu(Q,1,gO){B p=Q&-Q,C=kH(p);jv[Q]=jv[Q^p]+cn[C];
jw[Q]=jw[Q^p]+hf[C];}iG A(!gS[C]&&F>=dQ[C]&&F<=ca b6 an[(1<<C)*aN+C]=pP[C];bu(Q,1,gO-1){bo F+jv[Q],d4=(gO-1)^Q;X jC=h bp Y=d4 fF A(N>ca[kH(Y)]){jC=n;aU o jC)z;v H*jh=&an[Q*aN];B gx[14],D=0 bp Y=Q fF{B p=kH(Y);A(jh[p]>ga)gx[D++]=p o!D)z;T rp=jw[Q]bp Y=d4 fF aX kH(Y);
A(N<dQ[E]||N>ca[E]||(Q&(B)gS[E])!=(B)gS[E])z;H da=-ay*rp*eK[E],ak=eG;B hm=-1;b(d,D){B p=gx[d];H O=jh[p]+iU[p][E]nE hm=p;aS hm>=0){B C=(Q|(1<<E))*aN+E;A(ak+da>an b6{an[C]=ak+da;cD[C]=(iZ)hm;}}}}B a1=gO-1,p=-1;H ak=eG;iG A(an[a1*aN+C]>ga&&an[a1*aN+C]+ev[C]>ak){
ak=an[a1*aN+C]+ev[C];p=C o p<0 r B a[14]bp d=aN-1,D=a1;d>=0;--d){a[d]=p;bo cD[D*aN+p];D^=1<<p;p=N;}cS(a)o!f5 r i0(P.S+F,eM+F,fK*(dF));P.g6(c6-dH,dR-P.dK,aV-ao,cz;e4 aJ bC rY(bX,v f0&a4,H c,X aT bh){X cH=h,aw=h;A(aT)V jo(P,a4,ac a3,n,k gb;H ay=ao>=bk(0.96)?la():a3;
A(jo(P,a4,c,ay,h,k gb)aJ po jo(P,a4,c,f(a3,ay*0.35),h,k gb)aJ A(aw||!cH r aB(H Q:{2.5,8.0,25.0,90.0}w fn)aU;A(jo(P,a4,c,ay*Q,h,k gb)aJ A(aw||!cH)bq e3}bj f0 oO(cJ,aO at){er(dW(at));at.erase(unique(dW(at)),at fo;f0 mR;B D=F;aA(Y,at)A(Y>=D&&Y<M){mR.bm(D,Y);
D=Y+1;}mR.bm(D,M);V mR;}bj f0 m0(v bX,cJ,B aN,H c,X aT,dn&aF,B mi){B jL=dF;aN=i(aN,jL);gP fX;fX.eo(jL-1);bu(G,F,M)aX dE,O=P.S bW;H K=aT?0.0:(l6);A(mi!=0&&aY*gf>fu*al)K-=(jR)*a3*20.0;A(mi==2)K+=aF.k8()*f(1e-4,hD*0.6);fX.bm(K,G);}aO at;A(mi==3&&q(fX)>aN-1){
B m8=i(q(fX),3*(aN-1));eu(fX,m8);b(C,m8)bb(fX[C],fX[bJ C,m8-1)])cA eu(fX,aN-1);b(C,aN-1)at.a0(fX[fI);V oO(F,M,cc(at));}aO h1(v bX,H c,B mb);bj X q9(bX,cJ,v char*fQ,e6 ay,X&cH,X&aw){cH=aw=h;B cn=dF;A(cn<3 r b4 cV[m],dU[m],bv[m],cM gY T jz aG,k0 aG;bo 0,a=0;
eX(fQ[G]?cV[N++]:dU[a++])=dE s N||!a||(fL*(a+1)>32768 r jz[0]=k0[0]=0;b(C,N){jz[dI=jz[C]+as[cV ai;bv[C]=0;}b(W,a){k0[W+1]=k0[W]+as[dU c0;cM[W]=0 o cQ)b(C,N)b(W,a){A(dk[cV ai.dj(dU[W]))bv[C]=W+1 ft dk[dU c0 .dj(cV b6)cM[W]=f(cM[W],C+1);}B hB=a+1,mw=(fL*hB*2;
v H eG cf;af H an[65536];af iZ cD[65536];fill(an,an+mw,eG);B jt=P.cv,kA=P.dC s bv[0]&&aC[cV[0]]<=F&&F<=a6[cV[0]])an[hB*2]=ad(jt,cV[0],c)s cM[0]&&aC[dU[0]]<=F&&F<=a6[dU[0]])an[3]=ad(jt,dU[0],c);aI(C,0,N)aI(W,0,a){A((!C&&!W)||(C==N&&W==a))z;B aq=(C*hB+W)*2;
H ia=C?an[aq]:eG,ib=W?an[aq+1]:eG;X ih=ia>ga,dx=ib>ga s ih&&!dx)z;B bM=F+C+W,qz=C?cV[C-1]:J,r0=W?dU[W-1]:J;T bK=jz[C]+k0[W];t oh=bn Z,B cI){H ak=ih?ia+ad(qz,Z,c):eG;iZ dX=0;A(dx){H O=ib+ad(r0,Z,c)nE dX=1;}}H pA=ak-ay*(b8[Z]*bK);A(pA>an[cI]){an[cI]=pA;cD[cI]=dX;
}};A(C<N&&W>=bv[C]&&aC[cV ai<=bM&&bM<=a6[cV ai)oh(cV[C],((C+1)*hB+W)*2);A(W<a&&C>=cM[W]&&aC[dU c0<=bM&&bM<=a6[dU c0)oh(dU[W],(C*hB+W+1)*2+1);}B hu=(N*hB+a)*2;H hs=an[hu]>ga?an[hu]+ad(cV[N-1],kA,c):eG;H jG=an[hu+1]>ga?an[hu+1]+ad(dU[a-1],kA,c):eG;
A(hs<ga&&jG<ga r B K=jG>hs,g5=N,ne=a;b4 am aL;cP(am,P.S);X hA=n;fT(G,M,F){iZ bM=cD[(g5*hB+ne)*2+K];B O=K?dU[--ne]:cV[--g5];A(O!=dE)hA=h;am[G]=O;K=(B)bM o hA){aw=n;e3}hK d8(am,fx s a5 r A(D>a7){cH=n;e3}e2&&!j8(au,hH r i0(P.S+F,am+F,fK*cn);P.g6(j-dH,l-P.dK,D-ao,cz;
e4 aJ bC rl(bX,cJ,v char*fQ,e6 k){H ay=ao>=bk(0.99)?la():a3;X cH=h,aw=h;A(kx,ay gb)aJ po kx,f(a3,ay*0.35)gb)aJ A(aw||!cH r H y=ay,x=ay*2.5 bp K=0;K<5 cy K w kx,x gb)aJ A(!cH)aU;y=x;x*=3.0 o!cH)aB(B K=0;K<4 cy K){H h3=iI;A(kx,h3 gb)aJ(cH?y:x)=h3;}
e3 bC rh(bX,H&c bh,dn&aF,X cp w J<6||fn r kq;af char fQ aL;t mL=bS cJ w!rl(P,F,M,fQ,c,k)r bz;de aJ};t mv=bS cJ,B Y,B a2){F=f(1,F);M=bY M);B p=dF,N=a2-Y+1,a=p-N;A(p<4||N<1||a<1||(fL*(a+1)>32000 r n3 p);aI(G,Y,a2)fQ[G]=1;V mL(cz;};B aN=(ae||fU>=80)?i(75,f(16,J/4)):i(48,f(12,fU/2));
eW(cp?10:6)aK ed{t iC=h1(P,c,16)fy=h;ce<i(q(iC),d?4:(cp?8:5))&&!a5 cy C){B Q=iC[C],F=f(1,Q-aN+1),M=bY Q+aN),E=S[Q],O=S[Q+1];b(W,i(3,cN[E]))hT E]c0;A(N>Q&&N-Q<=125)M=f(M,bY N+6));}b(W,i(3,ek[O]))iE[dv[O]c0;A(N<=Q&&Q-N<=125)F=i(F,f(1,N-6));}bT((Q-F+2)*(M-Q+1)>32000 w Q-F>M-Q)++F;
d2--M o mv(F,M,F,Q)){a5=n;bq kz(2,iN&&!a5 cy W)hT E]c0;A(N<Q&&Q-N<=85){B a=31000/(Q-fL-2,Y=f(1,N-12);a5=mv(Y,bY Q+i(aN,f(8,a-(N-Y)))),N,Q-1 av kz(2,ek[O])&&!a5 cy W)iE[dv[O]c0;A(N>Q+1&&N-Q-1<=85){B a=31000/(N-Q)-2,a2=bY N+12);
a5=mv(f(1,Q-i(aN,f(8,a-(a2-fL))+1),a2,Q+1,N-1)fM!a5)aU o cQ&&!db)eW(cp?4:2)aK ed aX S[df)],D=E;aO b7={E};bT(q(b7)<36&&!by[D]c8){D=by[D][bV(q(by[D]))];b7 .a0(D);}D=E;bT(q(b7)<36&&!cB[D]c8){D=cB[D][bV(q(cB[D]))];b7 .a0(D);}bo q(b7);A(N<3)z;B y=J,x=1;aA(Y,b7){
y=i(y,bL[Y]);x=f(x,bL[Y]);}B Q=bY N+30000/(fL),F=f(1,y-f(0,Q-(x-y+1))/2),M=bY F+Q-1);F=f(1,M-Q+1);n3(dF));aA(Y,b7)A(bL[Y]>=F&&bL[Y]<=M)fQ[bL[Y]]=1;mL(cz o aZ()<k){bo i(24,f(6,J/20)),Q=bY N+28000/(fL),F=Q>=J?1:df-Q+1),M=bY F+Q-1);gP O;O.eo(dF);
eX O.bm(ad(S bf,be,c)+ad(be,S bW,c)+aF.k8()*f(1e-4,hD*0.5),G);B G=i(N,q(O)/2);A(G>=2){eu(O,G);n3(dF));gZ fQ[O[fI]=1;mL(cz;}}V dJ;bC o9(bX,cJ,e6 rq bh){B Q=dF;A(Q<8||Q>180||fn r A(!ae){eX A(aC[dE]>F||a6[dE]<M r ax g;g fv eX aX dE;A(g fw r g.h5(fs cK;}}
aO b0(P.S+F,P.S+M+1),b1 s lT(b0,c,rq,b1,k,P.cv,P.dC)r b4 am aL;cP(am,P.S);b(C,Q)am[F+C]=b1[C];hK A(!d8(am,fx r e2&&!j8(au,hH r P.fN(am);e4 aJ}bj aO h1(v bX,H c,B rf w J<2)V{};gP O;O.eo(J-1);bu(G,1,J)A(!(f7[dE]&&f7[P.S bW]))O.bm(ad(dE,P.S bW,c),G);
A(O c8)bu(G,1,J)O.bm(ad(dE,P.S bW,c),G);B fk=i(rf,q(O));eu(O,fk,n);aO e;e.eo(fk);b(C,fk)e.a0(O[fI);V e;}dB qs{iP&K;H c,mb;B cs[7]={},rX=0;X eI(B aR,H jH){B hy=B(min_element(cs,cs+aR)-cs);B F=cs[hy];T oI=ci[F],bK=0;B pG[7],pH[7];bu(C,1,aR){B Y=cs[(hy+1)%aR],a2=J;
b(W,aR)A(cs[W]>Y&&cs[W]<a2){a2=cs[W];hy=W o a2==J r pG[C]=Y;pH[C]=a2;bK+=(oI-ci[Y])*(eA[a2]-eA[Y]);oI+=ci[a2]-ci[Y]o jH<=a3*bK||K.dh+bK>a7 r gw a;cP(a bD,K.S);bu(C,1,aR)aI(W,pG[C]+1,pH[C])a[++F]=K.S[W]s ex(a bD)r K.fN(a bD);c=d1(K.eg);
aJ bC oe(B aR,H jH w(++rX&511)==0 dD>=mb)aJ B G=cs[aR-1],E=K.be;jH-=ad(E,K.S bW,c);A(aR>=5&&(aR&1)){H g=jH+ad(E,K.S[cs[0]+1],c);A(g>0.0&&eI(aR,g))aJ}A(aR>=7 r b(C,i(aR<3?12:5,cN[E])){B O=gj[E][C],M=K.bL[O]-1 s M||find(cs,cs+aR,M)!=cs+aR)z;H dO=jH+l6;A(dO<0)z;
cs[aR]=M;A(oe(aR+1,dO))aJ}e3}bF rP(){aB(B G:h1(K,c,160)w aZ()>=mb)V;cs[0]=G;oe(1,0.0 av};bj X qy(bX,H&c,X gr,eF)nA r bR S=P.S;t lj=bS){e4 de aJ};T ah;hJ M,D,eY)cj>M?(D<=a6[b2]):(D>=aC[aW])){jc(P,eY,ah)kv iJ){l0 V lj();aS gr&&M>F&&(D>M?(D<=a6[aW]):(D>=aC[b2]))){
ql(P,F,M,D,ah)kv P.qW(F,M,D)){P.qP(F,M,D,ah);V lj();aS gr&&D>M+1&&M>F){T j,l,G;P.kF(eU;P.kF(M+1,D,j,l,G);bE+=j;cL+=l;bK+=G;ej(cv,b2,cv,aW,bE,cL);ej(aW,S[D],b2,dC,bE,cL);ej(dC,n1,bE,cL)kv P.kR(cz&&P.kR(M+1,D)){gJ(P.S+F,P.S+M+1);gJ(P.S+M+1,P.S+D+1);P.g6(ah,F,D);
P.kZ();V lj(av e3 bC rQ(bX bh,B ar=18 w J<4 r kq,gr=(e0>0.35);A(gr)P.kZ();H de t dr=h1(P,c,16);t fS=bS eF){V qy(P,c,gr,F,M,D);};t cS=bn y,B x,X hE)aX S[y],O=S[x];b(W,i(ar,ek[E])){B a=bL[dv[E]c0;A(fS(dg,a>x?a:a+1))aJ}b(W,i(ar,cN[O])){B a=bL[gj[O]c0;A(fS(dg,a<y?a:a-1))aJ}
A(hE){aA(D,dr)A(fS(dg,D>x?D:D+1))aJ A(fS(dg,1)||fS(dg,J))aJ}e3};ky{B Y=aW;b(C,i(ar,cN[Y]))hT Y]ai;X a9=h;A(N>F+1)a9=cS(F+1,N-1,n)ft N<F&&C<i(ar,8)){aA(D,dr)A(!a9&&D>=N&&D<F)a9=fS(N,D,F)s a9&&N>1)kz(ar,cN[S[N-1]])&&!a9;++W){
B a=bL[gj[S[N-1]]c0-1 pn o!a9&&F<J)kz(ar,ek[S[F+1]])&&!a9;++W){B a=bL[dv[S[F+1]]c0 pn;aS a9){bz;bq}}eW i(q(dr),18)aK ed ch=dr[d];A(F<1||F>=J)z;B Y=aW;b(C,i(8,cN[Y]))hT Y]ai;X a9=h;A(N>F+1){aB(B D=N;D<=J pr bp D=1;D<=F pr;bU N<F)aB(B a=N;a<F&&!a9;++a)a9=fS(N,a,F);
A(a9){bz;bq}}aB(B M=2;M<=J cy M){B O=b2;b(C,i(ar,ek[O]))iE[dv[O]ai;A(N<M-1&&cS(N+1,M-1,h)){bz;bq}}V dJ cu qk(v bX,eF,B a[3],B ap[3],T&bE,T&cL,T&bK){eE=F;cw=M;e9=D;ap[0]=P.S[D];ap[1]=P.aW;ap[2]=P.b2;A(pZ])o cw>e9){bb(cw,e9);bb(ap[1],ap[2])o pZ]);}t kb=bn C){
V C==eE?ap[0]:(C==cw?ap[1]:(C==e9?ap[2]:P.S b6);};B aw[6]={eE-1,eE,cw-1,cw,e9-1,e9};B eL=(B)(unique(aw,aw+6)-aw);bE=cL=0;b(d,eL){B G=aw[d];bE+=bd[kb(G)][kb(G+1)]-bd[dE][P.S bW];cL+=br[kb(G)][kb(G+1)]-br[dE][P.S bW];}
T dx=P.c1[cw-1]-P.c1[eE],eT=P.cl[cw-1]-P.cl[eE],h4=P.c1[e9-1]-P.c1[cw],bw=P.cl[e9-1]-P.cl[cw];t nZ=bn r4,B my,B mz){V as[r4]*(eT+bw+b8[my]+b8[mz])+as[my]*(bw+b8[mz])+b8[my]*dx+b8[mz]*(dx+h4);};
bK=nZ(ap[0],ap[1],ap[2])-nZ(P.S[eE],P.S[cw],P.S[e9])bO X qV(v bX,v B a[3],v B ap[3]w!cQ)aJ t d9=bn Z){V Z==ap[0]?eE:(Z==ap[1]?cw:(Z==ap[2]?e9:P.cg));};b(d,3){aA(Z,cB[ap[d]])A(d9(Z)<=a[d]r aA(Z,by[ap[d]])A(d9(Z)>=a[d]r}aJ bC rR(bX bh,B ar=14 w J<3 r kq;H de aB(B F=1;
F<=J cy F){B iY=aW;A(f7[iY])z;b(qL,i(ar,ek[iY])){B M=bL[dv[iY][qL]]+1;A(M<1||M>J||M==F||M<aC[iY]||M>a6[iY])z;B hE=b2;A(f7[hE])z;b(rZ,i(ar,ek[hE])){B D=bL[dv[hE][rZ]]+1 cj<1||D>J||D==F||D==M||D<aC[hE]||D>a6[hE])z;B e1=S[D];A(F<aC[e1]||F>a6[e1]||f7[e1])z;B a[3],ap[3];
T ah;qk(P,F,M,D,a,ap,ah)kv qV(P,a,ap)){P.S[eE]=ap[0];P.S[cw]=ap[1];P.S[e9]=ap[2];P.g6(ah,eE,e9);e4 de bz;goto rs;}}}rs:;}V dJ;bC he(bX,X aT bh,X g9=h){kq;H de t iB=bS){e2){e4 de}};t kN=bS hI)->X{A(aT)V bK<0;A(ao+bK>a7 r V ao>a7||nM(P,ah,c);}bp bM=0;bM<4 cy bM){
X f5=h;B ro=(aT||g9)?i(J-1,20):i(J-1,6)bp F=1;F<=J cy F)aX aW s jY){pp=0,aV=0;H aq cf;t iX=bn D w D<1||D>J||D==F||D<aM||D>aE)V;hJ F,kr s kN(ah))V;H K=c*bE hL cL-a3*bK;A(K>aq&&iJ){aq=K;hd=Y;jf=a2;jg=bG;c6=bE;dR=cL;aV=bK;}};b(C,ek[E])iE[dv[E]ai;iX(N<F?N+1:N);
}b(C,cN[E])hT E]ai;iX(N>F?N-1:N)o hd>0){P.lA(hd,jf,jg,c6,dR,aV);iB();f5=bz;z;}}aB(B cn=(aT||g9?1:2);cn<=ro&&F+cn-1<=J;++cn){B M=F+cn-1,O=b2;X bZ=h;t kd=bn D)->X nA||(D>M?D>ec:D<aM)r hJ M,kr s kN(ah)||!iJ r l0 iB();aJ};A(aT||g9){B b1=(J>250&&cn>5)?2:1,gF=bY ec),jN=f(1,aM);
bu(G,F,M)gF=i(gF,a6[be]+M-G);aI(G,M+1,gF)A(G-cn<aC[be]){gF=G-1;bq aB(B D=M+1;D<=gF&&!bZ;D+=b1)bZ=kd(D);aI(G,F+1,M)jN=f(jN,aC[be]-(G-F));fT(G,F-1,jN)A(G+cn>a6[be]){jN=G+1;bq aB(B D=F-1;D>=jN&&!bZ;D-=b1)bZ=kd(D)cA{ce<i(gg,24)&&!bZ;++C)iE[dv[E]ai;bZ=kd(N>M?N:fL;
}ce<i(cN[O],24)&&!bZ;++C)hT O]ai;bZ=kd(N<F?N:N-1);aS bZ){f5=bz;bq}}ky aX aW,ic=bY aE);aI(M,F+1,ic)A(aC[b2]<=F){T ah;lh(P,eU;A(kN(ah)&&P.lX(cz){P.lw(eU;iB();f5=bz;E=aW;ic=bY aE)fM!jY&&(!db||g9||kS<=0)aK){X a9=rQ(P,k,db?10:(g9?20:14));A(a9){f5=bz;iB();}kS=a9?0:2;
bU kS>0)--kS;A((e0>0.45||aT||g9||kU<=0)aK){P.kZ();X a9=h;t mu=bS cJ w M<=F+1||M>a6[aW]||F<aC[b2]r T ah;nv(P,eU;A(kN(ah)&&P.kR(cz){P.o8(eU;P.kZ();iB();a9=f5=bz;aJ}e3}s aT&&e0>0.45){ky aX aW;b(C,i(24,cN[E]))hT E]ai;A(N>F+1&&mu(F+1,N))aU;
A(N<F-1&&mu(N+1,F))bq aS!a9||g9||aT)ky aI(M,F+2,J){A(M>a6[aW])aU;mu(cz;}kU=a9?0:5;bU kU>0)--kU s jY&&(db||mW||g9||kT<=0)aK){X a9=rR(P,k,(db||mW)?16:10);A(a9){f5=bz;iB();}kT=a9?0:5;bU kT>0)--kT s f5)bq V dJ;bC rg(bX,H&c n6;A(ae){af v B rS[]={2,3,4,6,8};eW(cp?22:10)aK ed{
B b1=bJ bY 22),bY cp?160:95)),F;A(aj&&d<6&&J>=30){B ar=rS[bV(5)],rn=bJ 1,ar-1)*J/ar;F=cr(rn-b1/2+bJ-8,8),1,J-b1+1)cA F=df-b1+1);H ff=(aj&&(d&1))?(d%4==1?0.35:1.5)b5;A(o9(P,F,F+b1-1,c,ff,k)){bz;de}cT{f0 jm bp K=1;K<=J;){ax g{};B l=K;bT(l<=J&&!g.dj(P.S[l])&&!f7[P.S[l]]){
g.h5(eh[P.S[l]]cK;++l o l-1>=K+1)jm.bm(K,l-1);K=(l==K)?K+1:l;}eW i(q(jm),cp?16:6)aK ed{t[F,M]=jm[bV(q(jm))];A(dF<8)z;A(dF>100){F=bJ F,M-80);M=F+80;}H ff=aj?(d%3==0?0.0:(d%3==1?0.35:1.2))b5;A(o9(P,F,M,c,ff,k)){bz;de}}}V dJ;bC ri(bX,X aT,H&c n6;
t cS=bS v f0&a4 w aZ()<k&&rY(P,a4,c,aT,k)){bz;de}};A(J>=3 aK){B aN=bY cp?12:10),jl=f(2,aN/2);f0 a4 bp F=1;F<=J-aN+1 aK;F+=jl){a4 ag bu(G,F,F+aN)a4 .bm(G,G);cS(a4)o J>aN){a4 ag aI(G,J-aN+1,J)a4 .bm(G,G);cS(a4);aS J>12 aK){cS(m0(P,1,J,cp?13:12,c,aT,aF,0));
cS(m0(P,1,J,12,c,aT,aF,1));t iC=h1(P,c,24);eW i(q(iC),cp?10:4)aK ed{aO at={iC[d]};B rW=ae?J:i(120,f(20,fU/2))bp W=0;W<q(at)&&q(at)<12;++W){b(g,2)aX P.S[at[W]+g],count=g?gg:cN[E];b(C,i(count,10)){bo g?P.bL[dv[E]ai:P.bL[gj[E]ai-1;A(N&&N<J&&abs(N-iC[d])<=rW&&find(dW(at),N)==at fo{
at.a0(N);bq}aS q(at)<4)z;er(dW(at));cS(oO(at.front()+1,at.back(),at));}eW(cp?16:8)aK ed{B b1=bJ bY 18),J),F=df-b1+1);cS(m0(P,F,F+b1-1,cp?bJ 11,13):11,c,aT,aF,d%4)av V dJ;bC iv(bX,X aT n6;H de A(!jY&&J>=6 aK w rh(P,c,i(k,aZ()+(hP)*0.55),aF,cp))bz;
A((ae||fU>=60)aK&&rg(P,c,i(k,aZ()+(hP)*0.45),aF,cp))bz o ri(P,aT,c,k,aF,cp))bz;V dJ;aa oN(bX bh,dn&aF){b4 ab aL,da[m];cP(ab,P.S);t nO=bn&gB,B&eJ,T&D){gB=eJ=0;T j,l;cd ch=ab[G];da[F]=G;gB+=f(0,aC[F]-G)+f(0,G-a6[F]);}b3 nD da[E]>=da[O])++eJ;ka(ab,au);};B gB,eJ;
T D;nO(gB,eJ,D);t jF=bn C,B N,T Y){V(Y>a7?(Y-a7)*a3*100.0 b5)+C*5.0+N*20.0;};H bs=jF(gB,eJ,D),cS=aZ()bp C=0;!aQ;++C w(C&255)==0 dD>=k)aU;H ey=2.0*pow(2.5e-4,i(c9(aZ()-cS)/f(1e-4,k-cS)));B F=df),M=df);A((gB||eJ)&&bV(4)){eW 8&&F>=aC[ab[F]]&&F<=a6[ab[F]]ed{B G=df);
A(G<aC[ab[G]]||G>a6[ab[G]])F=G;}M=cr(bJ aC[ab[F]],a6[ab[F]]),1,J)o F==M)z;bb(ab[F],ab[M]);B cI,d9;T b9;nO(cI,d9,b9);H dT=jF(cI,d9,b9);A(dT<=bs||aF.rO()*ey<bs-dT){gB=cI;eJ=d9;D=b9;bs=dT s gB&&!eJ&&dG&&ex(ab)){P.fN(ab);V;cT bb(ab[F],ab[M]);}
aa mM(bX bh,dn&aF,H jp=c9 H hC=c9 X aT=h){H cS=aZ(),lg=k-cS;A(lg<=0.002||J<=2)V;bR S=P.S,*bL=P.bL;t k6=bn E){V bL[dv[E][aF.oS(gg)]];};t gH=bn E){V bL[gj[E][aF.oS(iN]];};H ez,kG;A(aT){ez=f(c9 0.02*a7/f(1,J));kG=1e-4 cA{H dX=f(hD*0.55,jO*0.7),hs=ht(hH;cW dO;
eW 350&&dO bI<180 ed ch=df),E=aW,D;A(gg&&(d&1)){D=k6(E)cj<F)++D;bU iN{D=gH(E)cj>F)--D cA D=bJ aM,aE)cj==F||D<aM||D>aE)z;hJ F,kr;H hr=ht(dH+bE,P.dK+cL,ao+bK)-hs;A(hr<-1e-9&&hr>-0.2)dO.a0(-hr)o dO bI>=16){B a=q(dO)/2;ig(dO fG,dO fG+a,dO fo;dX=dO[a]*0.55;}dX=cr(dX,8e-5,0.04);
ez=dX*jp*0.68;kG=i(ez*0.4,f(1.5e-7,dX*0.035*hC));}H i5=ao>a7?8.0+2.0*fB:1.0+fB,fd=ac mX=bQ t oL=bS){T a=en+dH;fd=a>0?log((H)a):-30.0;mX=a>0?1.0/a b5;};oL();t g0=bS gV)->H{A(aT)V-(H)D;H Y=(j-dH)*mX,gD=(mX>0.0&&g1(Y)<0.04)?(fd+Y*(1.0-Y*(0.5-Y/3.0))):gc>0?log((H)gc)):-30.0);
V gD-a3*D hL l-(D>a7?i5*(D-a7)*a3 b5);};H kV=g0(hH,ey=ez,gF=log(kG/ez),lG=bQ B em=0,kh=0,m2=0;X ke=aT||lg<=1.0;T aV=ao;b4 cm aL;A(aT)cP(cm,S);af H jM[1025];A(jM[1]==0.0)eH(a,1024)jM[a]=log(a/1024.0);t lq=bS hI)->X{H g=g0(dH+bE,P.dK+cL,ao+bK)-kV;
A(g>=0.0)aJ A(g<-12.0*ey r aP Y=aF.hk();B a=(B)(Y>>54);H a1=(Y&0xFFFFFFFFULL)*2.3283064365386963e-10;V(a?jM[a]+a1*(jM[a+1]-jM[a]):log((a1+1e-12)/1024.0))*ey<g;};t le=bS w!ke)++m2;A(aT){kV=-(H)ao;A(ao<aV){aV=ao;cP(cm,S);cT{oL();kV=g0(hH;}e4};
t hj=bS eF)nA||(D>M?D>a6[b2]:D<aC[aW]))V;hJ M,kr;A(lq(ah)&&iJ){l0 le(av;X e1=!jY;B eN=350,du=gu>=f(3,J/25)?600:900,jA=960,na=jA+(e0>0.65?240:(e0>0.35?80:0));B r3=na+(e1&&!db?330:0);T g2=dH;B fE=q(iT);t mB=bS){V pk);};t nn=bn E,B&y,B&x){y=aM;x=aE;A(cQ&&fC){
aA(Z,by[E])y=f(y,cg+1);l1 x=i(x,cg-1 av;aO dr=e1?h1(P,d1(dH),44):aO{};aB(aP C=0;;++C w!ke)++kh;A(aT&&ao<=a7)aU s aT&&(C&63)==0){lG+=ao>a7;++em o(C&4095)==0){H fD=aZ();A(fD>=k)aU;H cD=(fD-cS)/lg s ke&&kh>=16384 w cD<0.08&&m2<kh*0.06&&ez<0.04){ez=i(0.04,ez*1.65);
gF=log(kG/ez)cA ke=n;kh=m2=0;}ey=ez*exp(gF*cD)s aT&&em>0){H gz=lG/em;lG=bQ em=0;A(cD>0.88?(gz>0.0||ao>a7):gz>0.3)i5=i(1e6,i5*(cD>0.88?1.6:1.25))ft gz<0.08&&ao>=bk(0.97))i5=f(0.25,i5*0.85);
kV=g0(hH o e1&&(C&16383)==0)dr=h1(P,d1(dH),44)s aT&&(C&65535)==0&&llabs(dH-g2)>f(5000LL,(en+g2)/25)){g2=dH;i8(d1(dH)av B Q=bV(r3);A(Q<eN)ch=mB(),E=aW,dg,D;nn(E,dg);A(y>=x)z;A(e1&&hM<88&&(gg||iN){A n7[E]){D=k6(E)cj<F)++D cA{D=gH(E)cj>F)--D o D<y||D>x)D=bJ dg)cA{
B g=bV(2)?J:bY f(8,fU/2));D=bJ f(y,F-g),i(x,F+g));}hj(F,F,D);bU Q<du)ch,M,D=-1,e=hM,K=q(dr)s ae&&!aT&&e>=48){B a9=bJ 2,bY 4<<bV(4))),N=df-a9+1);hj(N,bJ N,N+a9-2),N+a9-1);z;bU e1&&K&&e<28){B G=dr[bV(i(K,18))],Y=be s cN[Y])z;bo gH(Y);A(N>G+1){F=G+1;M=N-1;bU N<G){
B a=K>=2&&!bV(2)?dr[bV(K)]:bJ N,G-1);F=N;M=(a>=N&&a<G)?a:bJ N,G-1);D=G cA z;bU K>=3&&e<60){B p=hM<70?i(K,18):K,Y=dr[bV(p)],a2=dr[bV(p)];A(Y==a2)z;A(Y>a2)bb(Y,a2);F=Y+1;M=a2 cA{B Y=hM,p=bJ 2,f(2,i(J-1,Y<45?5:(Y<78?20:f(2,J/3)))));F=df-p+1);M=F+p-1;}
B E=aW,O=b2 cj<1 w e1&&hM<88&&(gg||cN[O])){A n7[O]){bo k6(E);D=N>M?N:N+1 cA{bo gH(O);D=N<F?N:N-1;cT D=(K&&!bV(2))?dr[bV(K)]:bJ aM,ec);}hj(F,M,D);bU Q<jA)ch=mB(),E=aW,dg;nn(E,dg);A(y>=x)z;B M=(!bV(5)&&F<x)?F+1:((e1&&hM<72&&(gg||iN)?(n7[E])?k6(E)+1:gH(E)-1):bJ dg));
A(M<y||M>x||M==F)z;A(F>M)bb(cz;A(M>a6[aW]||F<aC[b2])z;T ah;lh(P,eU;A(lq(ah)&&P.lX(cz){P.lw(eU;le();}bU Q<na)ch=mB();A(F>=J)z;B p=bY a6[aW]);A(p<=F)z;B M=(e1&&e0>0.45&&hM<70&&F>1&&cN[cv])?gH(cv):bJ F+1,bV(2)?i(p,F+f(4,i(60,fU))):p);A(M<=F||M>p||F<aC[b2])z;
T ah;nv(P,eU;A(lq(ah)&&P.kR(cz){P.o8(eU;le();cT{B Y=df-1)s cN[S[Y]])z;B a2=gH(S[Y])-1;A(a2==Y||!a2||!cN[S[a2]])z;B bG=gH(S[a2])-1;A(Y<a2 w bG>a2)hj(Y+1,a2,bG)ft bG<Y)hj(bG+1,Y,a2);bU a2<bG&&bG<Y)hj(a2+1,bG,Y);aS aT w ao>aV)P.fN(cm);
bU aQ&&ds>=bk(0.94))fB=cr(0.5*fB+0.5*i5,ac 200.0);d2 fB*=0.5;aa rM(bX bh,dn&aF){e2)V;he(P,n,el(k,0.14),n);e2)V;iv(P,n,el(k,0.14),aF,n);e2)V;mM(P,k,aF,c9 c9 n);e2){e4 V o aZ()<k)he(P,n,k,n);aa rC(bX,dn&aF,B m1 w J<8||m1<=0)V;A(ae&&e0>0.5&&J>=16&&bV(3)!=0){
B eT=bJ 2,J/3),bw=bJ eT+2,2*J/3),pF=bJ bw+2,J-2);b4 a8 aL;kt;B a=1;eH(G,eT)l7 aI(G,pF+1,J)l7 aI(G,bw+1,pF)l7 aI(G,eT+1,bw)l7 T dO,dT,b9 fy;d8(a8,dO,dT,b9,a5);A(a5&&b9<=bk(1.04)){P.fN(a8);e4 V;}}B lv=0,fE=q(iT);T oz=bk(1.04);eW m1*14&&lv<m1 ed{T ah s db&&!bV(2)){
B jL=bJ 1,i(f(1,J/6),30)),F=df-jL+1),M=F+jL-1,D=bJ aC[P.aW],a6[P.b2])cj>=F&&D<=M)z;hJ M,D,eY);A(iJ){jc(P,eY,ah);A(ao+bK<=oz){l0 e4++lv;}cT ch=pk-1);B E=P.aW,x=bY aE);A(cQ)l1 A(P.cg-1<x)x=P.cg-1;A(F>=J||f7[E]||x<=F)z;B M=bJ F+1,x);A(f7[P.b2])z;A(P.lX(cz){lh(P,eU;
A(ao+bK<=oz){P.lw(eU;e4++lv;}}}}aa i6(bR S){af char cH[1<<16];char*N=cH;cd{A(G>1)*N++ =' ';B O=be+1,iW=0;char d[8];bT(O){d[iW++]=(char)('0'+O%10);O/=10;}bT(iW)*N++ =d[--iW];}*N++ ='\n';fwrite(cH,1,(size_t)(N-cH),stdout);}dB gk{gw S;nC a5=h,f4=h;bg at=-1;B cb=0;
};dB nz{H f1,qZ;};dB ny{H f1;bR rr;};H nu hS,B,bF*N){B Q=*(bR)N;V Q==0?-(H)aE*1e6-ge:Q==1?(H)aM*1e6+ge:Q==2?-(H)ge:Q==3?(H)ge:Q==4?-(H)gv[E]:(H)gv[E];}H qh hS cD,B G,bF*N){v t&D=*(v nz*)N;V(cD<J?ad(cD,E,D.f1)b5)-D.qZ*0.002*gv[E]/J+(aE-G<5?1e-4/f(1,aE-G+1)b5);
}H qf hS cD,B,bF*N){v t&D=*(v ny*)N;V((cD<J&&D.rr[cD]==E)?10.0 b5)+(cD<J?ad(cD,E,D.f1)b5)-0.0004*(aj?(H)gv[E]:0.5*(aM+aE))/J;}H qi hS,B,bF*N){V-gv[E]+((dn*)N)->k8()*100.0;aa l9(fl,bR F,B cb){gk K;cP(K.S bD,F);K.cb=cb;d8(K.S bD,l3,K.a5)s K.a5)V;K.f4=K.dG;A(K.f4){
K.at=dw(l3);ki(K.S bD,l3);}aD.a0(cc(K))bO X qY(v gk&F,v gk&M){V F.f4!=M.f4?F.f4>M.f4:(F.f4?F.at>M.at:F.D<M.D);aa lz(fl){bu(C,1,q(aD)){gk G=cc(aD b6;B W=C;bT(W>0&&qY(G,aD[W-1])){aD[W]=cc(aD[W-1]);--W;}aD[W]=cc(G);}aa og(fl,bR a8,e6 k,B cb,B fY,X qJ){hK d8(a8,fx;
A(a5){gW,cb);V;}b4 am aL,bM[m],d9[m];A(cQ){H ay=aj?(qJ?a3*3.0:a3)b5;b(g,2){cP(am,a8);cd bM[am[G]]=G;B K=g?-1:1;bP aX ew[g?J-1-C:C],Q=g?J+1:0,N=bM[E];aA(Z,(g?cB[E]:by[E]))Q=g?i(Q,bM[Z]):f(Q,bM[Z]);A(g?(N>Q):(N<Q)){B M=Q,e=g?f(1,aM):bY aE);H aq cf;T hf=0,eK=0 bp a=N+K;
g?(a>=e):(a<=e);a+=K){B Z=am[a];hf+=as[Z];eK+=b8[Z];A(g?(a<=Q):(a>=Q)){B Y=g?am[a-1]:Z,a2=g?Z:am[a+1];T bK=g?(aY*eK-al*hf):(al*hf-aY*eK);H bx=ad(Y,E,c)+ad(E,a2,c)-ad(Y,a2,c)-ay*bK;A(bx>aq){aq=bx;M=a;}}}aB(B G=N;G!=M;G+=K){am[G]=am[G+K];bM[am[G]]=G;}am[M]=E;
bM[E]=M;}}d8(am,fx;A(a5 w D>a7&&aj)kB(am);l9(aD,am,cb)fM fY>0){fill(d9,d9+J,-1);bu(G,1,J)A(!dS[a8[G]][a8 bW])d9[a8[G]]=a8 bW;ny hp{c,d9};A(j9(am,n,qf,&hp,fY,k))l9(aD,am,cb av bj T mK(fl,v aO&fR,H c,B cb bh,cW*ry fJ,cW*r5 fJ w fn)V-1;aO k4 s lT(fR,c,ac k4,k,-1,-1,ry,r5))V-1;
T j=0;ce+1<J;++C)j+=bd[k4 ai[k4[dI];b4 a8 aL;kt;bP a8[dI=k4[C];A(ae){lQ(a8);gW,cb);A(e0>0.7){gJ(a8+1,a8+J+1);lQ(a8);gW,cb+100);cT og(aD,a8,c,k,cb,40,h);V j;aa q3(fl,v cq&hv,e6 k,B cb,H ff w fn)V;b4 a8 aL;kt;bo 1;fp j:hv){aO K;B l=N>1?a8[N-1]:-1;
A(q(j)<=1||!lT(j,c,ff,K,k,l,-1))K=j;aA(E,K)a8[N++]=E o N==J+1)og(aD,a8,c,k,cb,(!fC||!cQ)?32:0,n);aa oR(fl,e6 k,v cW&c7,v cW&ct){X nU=(q(c7)>=J&&q(ct)>=J);af X gz[m];B mm fz{gz[C]=((b8[C]*m4+as[C]*iV)*a3<0.02);mm+=gz[C];}cW oB=c7,oC=ct;
t kC=bS cq gm,H ay,B cb,H ff,X qx=h w!nU||gm bI<2||fn)V;b4 hn[m];T d5[32],cX[32],c1[32],eK[32];H q2[32],hx[32],dx[32],h4[32]bp bt=0;bt<4 cy bt){B bv=q(gm);A(bv<2||bv>32)aU;b(D,bv){d5[D]=cX[D]=0;aA(E,gm[D]){hn[E]=D;d5[D]+=aY;cX[D]+=al;}}c1[0]=eK[bv-1]=0;
bu(D,1,bv)c1[D]=c1[D-1]+d5[D-1];fT(D,bv-2,0)eK[D]=eK[D+1]+cX[D+1];X jk=(bt==0&&mm>0&&mm<J/2);cq p6(bv);B bZ=0;b3{b(D,bv)hO=hx[D]=dx[D]=h4[D]cf;b(O,J)A(O!=E&&(!jk||!gz[O])){B D=hn[O];H hG=ad(O,E,c)+oB[O],ko=l6+oC[O];A(hG>hO){hx[D]=hO;hO=hG;bU hG>hx[D])hx[D]=hG;
A(ko>dx[D]){h4[D]=dx[D];dx[D]=ko;bU ko>h4[D])h4[D]=ko;}B aV=hn[E];H aq cf;b(D,bv)A(hO>-1e29){T rv=d5[D]-(hn[E]==D?aY:0),S=cX[D]-(hn[E]==D?al:0);H qN=(qx&&hx[D]>-1e29)?(0.5*(hO+hx[D]+dx[D]+h4[D])):(hO+dx[D]);H bx=qN-ay*a3*(al*(c1[D]+(rv>>1))+aY*(eK[D]+(S>>1)));
A(bx>aq){aq=bx;aV=D;}}bZ+=(aV!=hn[E]);p6[aV]fH}gm ag aB(t&j:p6)A(!j c8)gm.a0(cc(j))s bZ)aU o gm bI>=2)hW gm,c,k,cb,ff);};cq a4;ce<J;){B W=C+1;bT(W<J&&as[ba ai*b8[ba c0==as[ba c0*b8[ba ai)++W;a4 .bm(ba+C,ba+W);C=W o a4 bI>=2&&a4 bI<=32){hW a4,c,k,31,0.0);A(a4 bI<=16 w nU aK){
B K=J+1;cW Q(K*K,0.0),nh,ni;aO e;bP{Q[C*K+C]=1e18;b(W,J)A(C!=W)Q[W*K+C]=-ad(C,W,c);}Q[J*K+J]=1e18;A(op(K,K,Q,e,k,&nh,&ni))bP{oB[C]=0.5*(c7[C]+ni b6;oC[C]=0.5*(ct[C]+nh b6;}}kC(a4,c9 30,ac h);kC(a4,c9 130,ac n av aB(B ar:{2,3,4,6,8,12,16})A(ar*3<=J aK){cq c6;
b(C,ar)c6 .bm(ba+C*J/ar,ba+(C+1)*J/ar);hW c6,c,k,32+ar,0.25);A(ar<=3 aK)hW c6,c,k,160+ar,1.8);A((ar==2&&j2<bk(0.75))||(ar>=3&&ar<=8)){kC(c6,c9 140+ar,0.35,h);A(ar<=6)kC(c6,2.2,150+ar,0.6,h)o ar==8)aB(B a1=0;a1<3 cy a1){H dY=(a1==0?0.005:(a1==1?0.02:0.06))*a7;
cq g4;ce<J;){aO j;T nS=0,nT=0,iq=0;bT(C<J)aX ba[C];T gT=aY*nT-al*nS s j c8&&iq+gT>dY)aU;iq+=gT;nS+=aY;nT+=al;j fH++C;}g4 .a0(cc(j))o g4 bI>=2&&g4 bI<=40)hW g4,c,k,170+a1,0.4 av aa rD(fl,H&c bh){aO fR(J);iota(dW(fR),0);cW c7,ct,kf,kg;T h0=mK(aD,fR,c,20,k,&c7,&ct);
A(h0>=0&&c*(en+h0)<0.94 aK){H y=c,x=i(c*25.0,d1(h0));bg c4=aQ?cO:-1.0L;ce<(ae?7:4)&&x>y*(ae?1.015:1.05)aK;++C){H Q=iI;T j=mK(aD,fR,Q,29,k,&kf,&kg);A(j<0)aU;(Q*gc)<1.0?y:x)=Q eD&&cO>c4){c4=cO;c7=kf;ct=kg;}}c=iI;A(ae aK&&mK(aD,fR,c,29,k,&kf,&kg)>=0){c7=cc(kf);
ct=cc(kg);aS ae&&aj&&J>=20)oR(aD,c,k,c7,ct)s ae aK){t iX=bS v cq&hv,B jp w hv bI<2||fn)V;bo 1,az=0;fp j:hv){B K=q(j),x=N+K-1;az=f(az,K);aA(E,j)A(aM>x||aE<N)V;N=x+1 o N!=J+1||az<4)V;hW hv,c,k,jp,aj?0.25 b5);A(aj&&az>=24 aK){cq a4;X b1=h;fp j:hv){B K=q(j);X lK=(K>=24);
A(lK&&cQ){ax g{};aA(E,j)g.h5(fs cK;aA(E,j)A(g fw){lK=h;aU;aS!lK){a4 .a0(j);z;}b1=n;t F=j;er(F bD,F bD+K,iS);a4 .bm(F fG,F fG+K/2);a4 .bm(F fG+K/2,F fo o b1)hW a4,c,k,jp+2,0.35 av;B nV=0 s fC){b4 f2 aL,f3 aL;dp(f2,0,fK iF;dp(f3,0,fK iF;bP{++f2[aC ai;++f3[a6 ai;
}cd{f2[G]+=f2 bf;f3[G]+=f3 bf;}cq jI;B eJ=0;cd A(f2[G]==G&&f3[G]==G){aO M;bP A(aC[C]>eJ&&a6[C]<=G)M.a0(C);jI.a0(cc(M));eJ=G o jI bI>=2&&jI bI<=40){nV=q(jI);iX(jI,50);aS cQ aK){B Q=*max_element(g8,g8+J);A(Q>=1&&Q<=30&&Q+1!=nV){cq fd(Q+1);bP fd[g8 ai.a0(C);
iX(fd,56);aS aj&&J>=20&&j5<=J&&fC&&!cZ aK)oR(aD,c,el(k,0.22),c7,ct av X i4(bR h6,bR i1,H c);bj bF rE(fl,H c,X bt,dn&aF){b4 a8 aL,eM aL;H k=cx*0.56,eR<=64?i(0.95,ck*0.25):i(1.32,ck*0.34));X qe=(!ae&&(bt||(aj&&eR<=64)))||(ae&&bt&&aj);A(qe aK){H cm=aQ?eZ:c,ma=0.02;
nC kl=h;B qU=f(512,96000000/f(1,J*36));t ha=bS H gR,H ay,B qT,X h2,B qv,H rk,B qO,X gU,B*pB fJ w fn r X E=h;H nq=bQ A(!lE(gR,2.0e-6,ay,i(qT,qU),h2,a8,au,k,&E,rk,qO,gU,&nq)r ma=f(0.008,nq)cj>a7&&aj){kB(a8)fy;d8(a8,fx;}gW,qv);kl=E;A(pB)cP(pB,a8);aJ};A(eR<=64){
B go=cr(450000/f(1,J*f(8,eR)),220,900);H mf=(bt&&aj)?0.5 b5,mk=aj?a3 b5;B j7=bt?2:0;t kL=bS H F){V bt?F b5;};X ep=ha(kL(cm),mk,go,n,70,mf,bt?1:0,h,eM);H gs=ma eD)cm=eZ;B fW=go s kl aK){fW=cr((B)(go*((hP)*0.45/gs)),go+120,eR<=40?18000:4000);
ep=ha(kL(cm),mk,fW,n,71,mf,j7,h,eM)||ep eD)cm=eZ o ep&&kl&&dG aK){H kM=d1(j);X qK=(a7==eP);ce<(bt?3:1)aK;++C w!ha(kL(kM),a3,f(3000,fW),qK,73+C,ac 0,h)||!kl||D>a7)aU s bt){i7=n;bq H cM=d1(j);A(g1(cM-kM)<=kM*1e-7){i7=n;bq kM=cM;aS!i7 aK){
B lV=cr((B)(go*((hP)*0.85/gs)),220,i(fW,2400));A(ha(kL(cm),mk,lV,n,72,mf,j7,n)&&ep)i4(eM,a8,cm);A(aj&&bt aK){gh a3*3.0,i(1100,go*2),n,76,c9 2,h)eD&&ds>=bk(0.96)aK)gh a3*10.0,i(900,go*2),n,77,c9 2,h);}cT{H qj=k;k=el(k,0.52);X p0=!ae&&ha(c,ac 1400,n,78,ac-1,h);
k=qj;B gn=ae?180:(cZ?320:(eR<=120?640:380));H rG=mS>bk(0.95)?5.0:(mS>bk(0.85)?2.0:1.0);H jx=aj?(cZ?a3*rG:a3)b5,rj=aj?(cZ?0.0:0.75)b5;bg cR=aQ?cO:-1.0L;X ep=gh jx,gn,n,70,rj,cZ?0:1,h,eM);H gs=ma;T oy=D;
X re=ep&&cR>0.0L&&(ae?(D>a7||dw(au)<cR*0.992L):((!cZ||p0)&&dG&&dw(au)<cR*0.975L))eD)cm=eZ s re aK){H e=hP;B nt=(B)(gn*(e*0.45/gs)),ie=(B)(gn*(e*0.80/gs)),fW=gn,j7=cZ?0:2;H p5=cZ?((!ep||oy>a7)?jx*1.8:f(a3,jx*(oy<bk(0.995)?0.65:0.80))):jx;H p4=aj?(cZ?0.0:1.0)b5;
A(nt>=gn+60||(cZ&&ie>=220)){fW=cr(nt,i(ie,cZ?220:gn+60),i(ie,cZ?1400:2200));ep=gh p5,fW,n,71,p4,j7,h,eM)||ep eD)cm=eZ;}H gI=hP;A(gI>=gs*0.40){B lV=cr((B)(gn*(gI*0.85/gs)),180,i(fW,cZ?1100:1600));
A(gh p5,lV,n,72,p4,j7,n)&&ep)i4(eM,a8,cm)o aj&&!cZ&&aQ&&ds>=bk(0.96)aK)gh a3*3.5,i(1000,fW),n,76,c9 2,h);A(db&&aQ&&aj&&!p0){k=cx*0.64,1.05)fy=gh 2*a3,800,n,79,c9 2,n,eM);A(gh 2*a3,720,n,79,c9 2,h)&&a5)i4(eM,a8,cm av aS aD c8){gk K;K.S[0]=K.S[J+1]=J;bP K.S[dI=ew[C];
d8(K.S bD,l3,K.a5);aD.a0(cc(K));}lz(aD)s aQ){oT(n,cx*0.52,0.15));lZ();A(cQ)ng(cx*0.56,0.12));H fi=cx*0.62,0.22)bp a=0;a<3 dD<fi;++a){B Q=a==0?4:(a==1?2:5);A(j9(a8,a<2,nu,&Q,128,fi))gW,80+a);}lz(aD)bp e=0;!aQ dD<ck*0.90;++e){B hy=i(e,q(aD)-1);
l5 aD[hy].S bD)s aD[hy].a5)oN(P,cx*0.94,0.6),aF);d2{rM(P,cx*0.90,0.45),aF);e2&&ex(P.S))aU;A(e>=2&&!aQ)oN(P,cx*0.94,0.6),aF)o e>=6&&!aQ dD<ck*0.88&&j9(a8,n,qi,&aF,32,cx*0.90,0.08))){gW,85+e);lz(aD)fM aQ&&aj&&ds>=bk(0.988)){H aq=ac hs=ht(fO,lP,0);fp aH:aD)A(!aH.f4&&aH.a5&&aH.D>ds){
H nj=(aH.D-ds)*a3,hr=ht(aH.j,aH.l,0)-hs;A(nj>1e-4&&hr>0.0)aq=f(aq,hr/nj);}fB=cr(aq-c9 ac 40.0);A(ds>=bk(0.995))fB=f(fB,3.0);}bC i4(bR h6,bR i1,H c){b4 g7 aL,lI[m][2],es[m][2],a8 aL;af T c6[m][2],dR[m][2],aV[m][2];af int8_t oQ[m][2],b7[m];B Q=0,g=0;g7[0]=0;
aP pU=0,pV=0,hh=0,om=0;cd{pU^=kp[h6[G]];pV^=kp[i1[G]];hh+=n0[h6[G]];om+=n0[i1[G]];A(pU==pV&&hh==om)g7[++Q]=G o Q<2 r T pR=iA;b(C,Q){B y=g7[C]+1,x=g7[dI;aI(G,y,x)A(h6[G]!=i1[G]){++g;bq b(D,2){bR a=D?i1:h6;T Y=pR,aH=0,j=0,l=0;aI(G,y,x)aX a[G];aH+=al*Y+hl[E]*aY;
Y+=aY;A(G<x){j+=bd[E][a bW];l+=br[E][a bW];}}c6[e7=j;dR[e7=l;aV[e7=aH;lI[e7=a[y];es[e7=a[x];}aI(G,y,x)pR+=as[h6[G]]o g<2 r kt;X dJ=h;bg c4=aQ?cO:-1.0L;t mF=bS H ay,T&c3,X&dy)->X{t j4=bn C,B D){V c*c6[e7 hL dR[e7-ay*aV[e7;};H an[2]={j4(0,0),j4(0,1)};bu(C,1,Q){
H b0[2];b(D,2){H ia=an[0]+ad(es[C-1][0],lI[e7,c),ib=an[1]+ad(es[C-1][1],lI[e7,c);oQ[e7=ib>ia;b0[D]=f(ia,ib)+j4(C,D);}an[0]=b0[0];an[1]=b0[1];}B D=an[1]>an[0],dm=0;fT(C,Q-1,0){b7[C]=(int8_t)D;dm|=1<<D;A(C)D=oQ[e7 o dm!=3){c3=0;dy=h;e3}
b(C,Q)i0(a8+g7[C]+1,(b7[C]?i1:h6)+g7[C]+1,fK*(g7[dI-g7 b6);T j,l fy;d8(a8,j,l,c3,a5);dy=a5&&c3<=a7;A(dy){ki(a8,j,l,c3);bg N=dw(j,l,c3);A(N>c4){c4=N;bz;}}V a5;};T c3=0;X dy=h;A(mF(a3,c3,dy)&&!dy&&c3>a7){H y=a3,x=a3*2.5 bp K=0;K<10&&!dy;++K){mF(x,c3,dy)s dy){
y=x;x*=3.0;aS dy)b(K,6){H h3=iI;mF(h3,c3,dy);(dy?x:y)=h3;}}V dJ;aa rL(B k3 bh){gw of=l8,fh,dg,ob;B oa=k3<2?13:22;X ir=k3&1;cd aX of[G];ob[E]=ir?J+1-G:G;y[E]=aM;x[E]=aE;aM=f(aM,G-oa);aE=i(aE,G+oa);}T au;H gR=eZ;
H ay=ir&&ds>bk(0.99)?i(la(),5*a3):a3 fy=lE(gR,2e-6,ay,k3<2?480:300,h,fh bD,au,k,nullptr,ac 0,ir,nullptr,ob bD,hD*(k3<2?0.12:0.23));b3{aM=y[E];aE=x[E]o a5)i4(fh bD,of bD,gR);aa rF(fl,H c,X bt,dn&aF w bt&&aQ dD<ck*0.65)rH(cx*0.68,0.065));A(bt)i8(aQ?eZ:c);
B dX=(!aD c8&&aD[0].f4)?aD[0].cb:0;bi<gw>gM eD)gM.a0(l8);fp aH:aD w!aH.f4&&aQ)z fy=n;fp K:gM){B g=0;cd g+=(K[G]!=aH.be);A(g<f(4,J/10)){a5=h;aU;aS a5){gM.a0(aH.S);A(gM bI>=4)aU;aS gM c8)gM.a0(aD[0].S);bi<pair<bg,gw>>bl;t kD=bS v bX w ao>a7)V;H F=d1(dH);fp l:bl)i4(P.S,l.ei bD,F);
bg at=dw(hH;B h3=f(6,J/15),f2=-1,d6=J+1,ev=-1;b(C,q(bl)){B g=0;cd g+=(bl[fI[G]!=dE);A(g<d6){d6=g;f2=C o ev<0||bl[C].dL<bl[ev].dL)ev=C;}t dm=bS){gw Y;cP(Y bD,P.S);V make_pair(at,Y);};A(d6<h3 w f2>=0&&at>bl[f2].dL+1e-12L)bl[f2]=dm();
bU q(bl)<6)bl.a0(dm())ft ev>=0&&at>bl[ev].dL+1e-12L)bl[ev]=dm();};H k=cx*0.54,0.24);ce<q(gM)aK;++C){H K=el(k,C?0.045:0.12);l5 gM[C]bD);e2){he(P,h,aZ()+(K-aZ())*0.55,h);iv(P,h,K,aF,h);kD(P);aS aQ&&bt)i8(eZ);X lL=((dX>=20&&dX<60)||(dX>=120&&dX<180))&&ae&&!aj&&e0<=0.70;
X mO=(eP>=bk(0.997))||(gu>J/2)eD&&((!lL&&!db&&!mO)||e0>0.65)dD<ck*0.72){X a9=(e0>0.65);H E=a9?i(1.57,(ck-aZ())*0.75):i(2.38,(ck-aZ())*0.81);A(E>0.04){l5 d0);mM(P,aZ()+E,aF,a9?0.65:0.55,a9?0.15:1.5);A(ao>a7&&ao<=bk(1.04)){kB(P.S);P.mG();}e2 dD<ck-0.05){he(P,h,cx-0.04,0.08),h);
kD(P)o bt)i8(eZ av H oH=(lL||mO)?0.06:(db?0.16:0.22),ca=(lL||mO)?0.12:(db?0.28:0.45);k=ck-0.01;iP ab;hX aQ?d0:aD[0].S bD);T fd=fO;bg ju=cO;B a4=0,dz=0;H mw[]={0.25,0.25,0.25};B iW[]={0,0,0};bT(aZ()<k){++dz;A(bt&&aQ&&J>=40 dD+0.14<k w!ae&&eR>25&&dz%4==2&&dz<16)rL(dz/4,el(k,0.26));
A(fU>=50&&dz%5==1&&dz<18&&(ae||dz>1)){hX d0);qs{ab,eZ,el(k,0.065)}.rP(av H gD=hP;A(gD<0.012)aU;H K=i(0.24,gD),ix=aZ()+K;A(a4>=2&&dz%3==2&&bl bI>=2){aO j;b(C,q(bl))A(!aQ||bl[C].dL>=cO*0.985L)j.a0(C);A(j bI>=2)hX bl[j[bV(q(j))]].ei bD)ft aQ)hX d0);bU aQ)hX d0);
B G=(dz-1)%3,bM=iW[G]+(a4>=3?i(10,a4):0);A(bM>0&&dz>1)rC(ab,aF,i(bM,f(4,i(20,J/8))));H gt=(a4>=3&&dz%3==0)?f(ca,0.42):ca;bg fi=cO;A(gt>0.04)mM(ab,aZ()+K*gt,aF,mw[G],0.25);X oJ=aQ&&cO>fi+1e-12L;fi=cO;A(ab.dh>a7&&ab.dh<=bk(1.04)){kB(ab.S);ab.mG()o ab.dh<=a7 dD<ix){
he(ab,h,aZ()+(ix-aZ())*0.50,a4>=2||dz==1);iv(ab,h,ix,aF,n);kD(ab);bU aQ dD<ix){hX d0);iv(ab,h,ix,aF,n);kD(ab);}X hG=aQ&&cO>fi+1e-12L;A(oJ||(gt>=0.12&&hG&&bM>0))ca=i(0.65,ca*1.25+0.06)ft gt>0.04)ca=f(oH,ca*0.78);A(hG&&!oJ&&!bM)ca=f(oH,ca*0.88)eD&&cO>ju+1e-12L){
ju=cO;a4=0;A(bt&&llabs(fO-fd)>f(2000LL,(en+fd)/50)){fd=fO;i8(eZ);cT{++a4 eD aK){hX d0);he(ab,h,el(k,0.05),a4%2==0);iv(ab,h,el(k,0.06),aF,n);A(cO>ju+1e-12L){ju=cO;a4=0;aS a4>=8)a4=0;}}b4 a8 aL;A(ae&&aQ){cP(a8,d0);lQ(a8);ex(a8)o aQ){hK A(!d8(d0,fx){aQ=h;fp aH:aD)A(ex(aH.S bD))bq}
}}B main(){using namespace rU;o1=lm::now();af qr jb;J=(B)eV;A(J<=0)V 0;iA=eV;a7=eV;hY=(J+63)>>6;a3=1.0/a7;bP{o3[C]=jb.mh();as[C]=eV;b8[C]=eV;hl[C]=eV;en+=o3[C];ll+=b8[C]*iA+hl[C]*as[C];m4+=as[C];iV+=b8[C];}lp=en+100000LL*(J-1);bP b(W,J)bd[eb=jb.mh();bP b(W,J)br[eb=(f6)jb.mh();
j5=(B)eV;m6 .h8(j5);b(C,j5)aX(B)eV-1,O=(B)eV-1;m6[C]={E,O};cB[jW;by[O]fH}bP{mt[C]=aC[C]=(B)eV;m5[C]=a6[C]=(B)eV o J==1){B N[3]={1,0,1};i6(N);V 0 o J==2){B eT[4]={2,0,1,2},bw[4]={2,1,0,2};ex(eT);ex(bw);i6(aQ?d0:eT);V 0;}dn aF(0x2291A20261217ULL^(aP)(J*1000003+j5)^(aP)a7);
bP{kp[C]=aF.hk();n0[C]=aF.hk();}iota(ba,ba+J,0);er(ba,ba+J,iS);T mH=0;{T hp=iA,oc=iA;j2 fz aX ba[C],O=ba[J-1-C];ge=C;j2+=al*hp+hl[E]*aY;hp+=aY;mH+=gf*oc+hl[O]*fu;oc+=fu;}}aj=((mH-j2)*a3>0.002)||(mH>a7);oT(h,i(ck*0.08,0.25));lZ();T pJ fz pJ+=a6[C]-aC[C]+1;
fU=(B)(pJ/J);mW=(fU<=f(12,J/5));eR=0;cd{B D fz A(aC[C]<=G&&a6[C]>=G)++D;eR=f(eR,D);}fC=n;ce<J&&fC;++C)A(mt[C]>1||m5[C]<J)fC=h;ae=!cQ&&fC;H ot=1.0/f(c9(H)(en+50000LL*(J-1)));{H dA=0,dP=0,on=0,fA=1e30,az cf;B dZ=0,jl=J>200?2:1;ce<J;C+=jl)aB(B W=C+1;W<J;W+=jl){
H F=ad(C,W,ot),M=ad(W,C,ot);dA+=F+M;dP+=F*F+M*M;on+=g1(F-M);fA=i({fA,F,M});az=f({az,F,M});dZ+=2 o dZ){H Q=dA/dZ,jj=iR(f(ac dP/dZ-Q*Q));jO=jj>1e-12?jj:(az-fA);e0=jj>1e-12?cr(1.0-(on/(dZ/2))/(1.5*jj),ac 1.0)b5;}}X fZ=(jO>1e-12)s fZ){ce<J&&!fZ;++C)b(W,J)A(C!=W&&(bd[eb||br[eb)){
fZ=n;aU;aS J<=18||eR<=14){rV(qF,i(ck*0.50,1.5))eD&&i7){i6(d0);V 0;aS cQ)ng(cx*0.20,0.35));d2 bP gv[C]=hc[C];bi<gk>aD;B a8 aL;H k=cx*0.22,0.30);i0(hb,cQ?ew bD:ba,fK*J);T aV=1LL<<62;b(C,6)A((C<4||cQ)&&(C<2||aZ()<k)&&j9(a8,!(C&1),nu,&C,C<2?0:64,k)){gW,C+1)s aD c8&&aD.back().D<aV){
aV=aD.back().D;i0(hb,a8+1,fK*J);aS!ae&&aj)nY();A(fZ)qX();T gG fz{js Q=0;b(W,J)A(!dS[eb)Q=f(Q,bd[eb);gG+=Q;}H c=d1(gG);A(fZ){i8(c);H qa[]={ac 0.25,c9 4.0,16.0};ce<(aj?5:2)dD<ck*0.22;++C){nz D{c,qa[C]};A(j9(a8,n,qh,&D,32,ck*0.25))gW,10+C);aS!fZ&&aQ&&ds<=eP){
i6(d0);V 0;}k=cx*0.30,0.50);A(fZ aK)rD(aD,c,k);rE(aD,c,fZ,aF)eD&&i7){i6(d0);V 0;}rF(aD,c,fZ,aF);i6(aQ?d0:aD[0].S bD);V 0;}
