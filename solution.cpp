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
#define be __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define be __attribute__((noinline))
#else
#define be
#endif
#define A if
#define C int
#define K double
#define T return
#define b false
#define Y bool
#define m true
#define i min
#define aG for
#define j max
#define w const
#define r auto
#define bu else
#define z push_back
#define ah static
#define bV void
#define ab break
#define a0 continue
#define eU inline
#define nN clear
#define pe data
#define an emplace_back
#define d3 second
#define bk vector
#define iR long
#define pg size
#define bL swap
#define bM while
#define fx sizeof
#define pf empty
#define nO begin
#define cS int16_t
#define ea reserve
#define ph move
#define cy clamp
#define dh memset
#define dQ first
#define dM struct
#define eY fabs
#define dl sort
#define eg fill
#define fl resize
#define gI __builtin_popcountll
#define gF reverse
#define h0 int8_t
#define i7 __builtin_ctzll
#define hv memcpy
#define ig nth_element
#define iY uint8_t
#define kD __builtin_ctz
#define kO constexpr
#define e(i,n) for(int i=0;i<(n);++i)
#define aI(i,a,b) for(int i=(a);i<=(b);++i)
#define aD(i,v) for(int i:v)
#define eW(i,n) for(int i=1;i<=(n);++i)
#define cB(i,a,b) for(int i=(a);i<(b);++i)
#define dO(v) v.begin(),v.end()
#define eA(i,a,b) for(int i=(a);i>=(b);--i)
#define am bJ,cY,bt
#define b4 &&at()<n
#define dp &&at()
#define en d,aN,cl
#define cU C E,C N
#define aV W,h,D
#define eG Z=cL(P.fU);
#define cV aG(C B=0;B
#define aq }be bV
#define ay e(B,J)
#define v )T b;
#define ac ap[F]
#define al P.eT
#define aE .nN();
#define aw b1[F]
#define a4 [p+2]
#define eF ;d;d&=d-1)
#define bm P.X[G
#define ax aF.pd(
#define c3 X[G]
#define b5 }be Y
#define ci std::ph
#define ba e(F,J)
#define eq aG(C a=0;a<
#define fq e(g,hN)aG(aA
#define aO a3[F]
#define gO P.fU,P.da,al
#define aK {C F=
#define ks w C*X=P.X,*bW=P.bW;Y fw=b
#define aX X[E]
#define as aF.gd
#define cI .pe()
#define aY a8[F]
#define bb [&](C
#define eH A(al<=a6
#define ai [p+1]
#define hE S bJ,S cY,S bt
#define bB ;}eU
#define bS .g[g]
#define dD X[E-1]
#define jN K&Z,K n,e0&aF,Y c2)
#define gP S W,S h,S D
#define aL }}A(
#define fL aI(G,E,N)
#define dV eW(G,J)
#define kp D,en);S am;jX(P,en,am)
#define cW ;}bu A(
#define ar ab;}
#define dU X[N+1]
#define bR ge&P
#define fp bk<gg>&aC
#define az ah C
#define bA .pg()
#define iD {C M=bW
#define q ;}A(
#define iE bY,au))T m;A(
#define cg fw=m;
#define b7 X[N]
#define dr ax 1,J
#define n4 S aV;Y a2;dg(aR,aV,a2);A(!a2
#define eo E,N,am)
#define ep eV.pi()
#define dC B].d3
#define ch bW[g]
#define n5 F]bS;Q;Q&=Q-1){C O=gi(g,Q)
#define kq aG(C E=1;E<J b4;++E)
#define n6 (fW&&as(100)<72&&(d4[F]||cZ
#define fK *(J+2))
#define n7 aI(F,0,J)aI(O,0,J)
#define kr ac*b1[O]-ap[O]*aw
#define aW [B]]
#define n3 {A(D<1||D>J||(D>=E&&D<=N)
#define bn iR K
#define dA 1ULL<<
#define dq e(B,G)
#define iC aD(O,dz[F])
#define dB D<=a6
#define gM lB(aC,a7
#define gN ,W,h);ey
#define hD C en;pn(E,
#define c4 .pf()
#define eM .dx(F);
#define fs cN.nO()
#define nD S&W,S&h,S&G){w C*X=H.X
#define dt pk(P);
#define dX N-E+1
#define dY K Z,K
#define kx a7[0]=a7[J+1]=J
#define nE aD(O,(cv?cM[F]:c8[F]))
#define c5 B+1]
#define bD :0.0
#define fN .z(F);
#define bE T m;
#define fO at()>=n
#define du gf(dL
#define nF ((!as(2)&&d4[F])||!cZ
#define ky S&cw,S&jZ,S&bl
#define kz ;A(nQ(P,am,Z)&&
#define l0 ;A(aM)cm=cL(dT)
#define iG sqrt(t*s)
#define bc ;aG(C
#define cX G-1]
#define nG P,Z,i(n,at()+(n-at())
#define aP [B])
#define dH ,hN)
#define eu E][N]
#define eN B][V]
#define kv aD(g,cM[X[G]])
#define fr =nullptr
#define kw pr(P,E,N,fV,Z
#define er ;using
#define dF c[1]
#define eJ B][D]
#define gR e(B,x)
#define n8 X[D+1],X[D],X[D+1]
#define ds .pj();
#define cj }}bu
#define n9 =-g;g0=j(g0,eY(g))
#define nA ;bM(D>='0'&&D<='9'){
#define bC [&](
#define nB dh(fV+E,0,fx(char)*
#define fM .ez(F)
#define eK jW[G]
#define es =-1e30
#define cz b4;++
#define et F][O]
#define gS A(!aU&&
#define iF P.po(en)
#define y ;A(!
#define dG ;++B)
#define eL ,0,fx
#define ck ;A(D
#define nC cc[F].hP(cC[O]dH)
#define cJ ;}bu
#define jO X+E,X+N+1
#define dE E,N)
#define jP aI(B,0,J)
#define kt H.W,H.h,H.D
#define ku .fz(cC[F]dH;
#define gQ end())
#define cK [V]]
#define eI c[0]
#define dW P.fU
#define gb D=hO()
#define l3 cC[F].ez(O)
#define nL aF.jY()*j(1e-4,ja*
#define l4 aG(C V=0;V<i
#define iK .ez(g)&&
#define l5 P.lC(en,am);
#define l6 a7[c++]=bm];
#define bF C M=
#define d1 {C E
#define dw ;Y a2
#define iL B]=0.5*(
#define bG 0.0,
#define ft ap[O]
#define pS (ca>t&&ca<s)?ca:((t>0.0&&s<1e8)
#define fu fy[B]
#define jS F].z(O)
#define bH i(J,
#define fv aG(w r&
#define jT aI(G,t,s)
#define l7 aD(g,cM[F])
#define bT P.X[
#define bU ,K n
#define bd w C*
#define eS c[2]
#define fP H.cb
#define pT (fP[D]-fP[N]);ey(dD,dU,dD,aX gN
#define pN ;K af;S bZ;C bx;A(pt(M,af,bZ,bx)
#define pO aD(O,(cv?cM[b8]:c8[b8]))--bJ[O
#define pP eI>dF){bL(eI,dF);bL(b0[0],b0[1
#define gT eZ*0.5
#define pQ j(0LL,aB(F,o)-b2[F])+j(0LL,aB
#define nH ag(bm],bm+1],Z)
#define iH bR,w dK&
#define eO H.bo
#define hF -2.0e-6*
#define gU e(O,J)
#define gV .ea(J)
#define nI bS eF lD(gi(g,d))
#define eP ,Y aU
#define gW hR[F]
#define gX b1[O]
#define gY dy[h]
#define gZ cD[B]
#define hG aV,a2)
#define nJ ;S W=0,h=0,D=0
#define d0 bI&&
#define iI e(g,hN)
#define ga }T fw;
#define nK ;A(O>af){af=O;
#define pR C hU=-1,jb=-1,jc=-1;S c9=0,di
#define iJ 1;b8=m
#define eR cU,C D
#define dI bB bV
#define dZ nP cI
#define pL *expl(-(bn)D/(bn)a6)*expl(-2.0e-6L*(bn
#define jQ n)){cg eG}
#define pM a cI+a bA,iS);aD(F,a)gq[F]=cO++
#define jR ,aF,c2))cg
#define l1 ;ay aK gh[B];
#define l2 ){hV=m;ar A(
#define dv ;}aL
#define bs b4){
#define ev [E-1]
#define pW aE ba d1=k?g:F,N=k?F:g y em[eu
#define pX aI(G,N+1,D)A(G-iT<a8[c3]v fL
#define pY n7 A(a2(F,O)){K g=hT(F,O,g0)
#define pZ a1 aE cB(G,E,E+x)a1 .an(G,G);
#define iM at()<n)
#define iN ;A(aM&&
#define gc (f0+W
#define iO aG(aA d=
#define fQ .nO()
#define d2 1.0,
#define ew G+1]
#define fR a8[O]
#define pa {e2[aQ[dC]=P;pu[D++]=aQ[dC;
#define pb &&!aJ;++D)aJ=hQ(E+1,M-1,D)
#define iP (w ge&H
#define l9 ].hP(eX dH)
#define iQ Y fw=b;
#define fS M+1)
#define lA aI(M,H,h)
#define dJ ;A(M
#define ex ;++a)
#define fT a3[O]
#define hL [p];ah
#define hM (C F,C
#define pc au&&ad>a9*1.15&&al<cA(0.995)&&
#define jU ps,pq,pp
#define pU (i3>0&&fH>0)?j4[as(fH)]:dr
#define pV ;A(c>=M&&c<E)aJ=hQ(M,c,E)
#define nM aD(O,cM[F])A(
#define jV e(a,x)
#define hH iD[hS[
#define hI pm(aC,
#define l8 A(hQ(t,s,
#define hJ b1[E]
#define hK pl[G]
namespace ru{using namespace std er S=iR iR er aA=unsigned iR iR er rC=uint32_t er kX=int32_t er lp=chrono::steady_clock er aH=bk<C>er cP=bk<K>er dK=bk<pair<C,C>>er e3=bk<pair<K,C>>er d5=bk<bk<C>>;kO C p=500,qc=8,lq=64 er j5=array<C,p+2>;template<class fX>eU C l(w fX&O){
T(C)O bA dI dn(e3&O,C G,Y H=b){C br=l(O);A(G<br)ig(O fQ,O fQ+G,O.gQ;A(H)dl(O fQ,O fQ+i(G,br));}lp::time_point o4;kO K dL=(K)TIME_LIMIT_SEC;eU K at(){T chrono::duration<K>(lp::now()-o4).count()bB K gf(K D,K k){T i(D,at()+k);}dM qa{ah kO size_t o7=1<<20;char N[o7];
size_t B=0,br=0;eU char hO(){A(B>=br){br=fread(N,1,o7,stdin);B=0 y br)T 0;}T N[B++]bB S pi(){char gb;bM(D&&D<=' ')gb;S O=0 nA O=O*10+(D-'0');gb;}T O bB kX mo(){char gb;bM(D&&D<=' ')gb;kX O=0,aB=0;C k=0 nA O=O*10+(D-'0');gb q D=='.'){gb nA A(k<3){aB=aB*10+(D-'0');
++k;}gb;}}bM(k<3){aB*=10;++k;}T O*1000+aB;}};dM e0{aA H[4];explicit e0(aA rs=0x9e3779b97f4a7c15ULL){r f7=[](aA&d){aA cl=(d+=0x9e3779b97f4a7c15ULL);cl=(cl^(cl>>30))*0xbf58476d1ce4e5b9ULL;cl=(cl^(cl>>27))*0x94d049bb133111ebULL;T cl^(cl>>31);};e(B,4)H[B]=f7(rs);
}ah eU aA oe(aA d,C G){T(d<<G)|(d>>(64-G))bB aA kg(){w aA f=oe(H[1]*5,7)*9,a=H[1]<<17;H[2]^=H[0];H[3]^=H[1];H[1]^=H[2];H[0]^=H[3];H[2]^=a;H[3]=oe(H[3],45);T f bB C gd(C br){T(C)(((rC)kg()*(aA)br)>>32)bB C pd(C t,C s){T t+gd(s-t+1)bB K jY(){
T(kg()>>11)*(1.0/9007199254740992.0)bB K ob(){K F=jY();T log(F<1e-18?1e-18:F)bB C pF(C cQ){C f=gd(100);A(f<25)T gd(cQ<3?cQ:3);A(f<60)T gd(cQ<12?cQ:12);A(f<85)T gd(cQ<30?cQ:30);T gd(cQ);}};dM ae{aA g[qc];eU bV pj(){dh(g eL(g))dI dx(C B){g[B>>6]|=dA(B&63)dI hf(C B){
g[B>>6]&=~(dA(B&63))bB Y ez(C B)w{T(g[B>>6]>>(B&63))&1ULL dI fz(w ae&ak,C dj){e(B,dj)g[B]|=ak.g[B]bB Y hP(w ae&ak,C dj)w{e(B,dj)A(g[B]&ak.g aP bE T b bB Y qu(w ae&ak,C dj)w{aA E=0;e(B,dj)E|=g[B]&~ak.g[B];T E==0 bB C rz(C dj)w{C D=0;e(B,dj)D+=gI(g aP;T D;}
};C J,j6,hN;S i4,a6,lo,ke,iU,ix=0,fE=0,f0=0,lt=0;K a9=bG ei=0.0;eU K lj(){T(1.0+ei)*a9;}kX o6 ai,bg ai ai;cS by ai ai;S ap ai,b1 ai,i5 ai,lK[p];C mA[p],mB[p],a8[p],a3[p];dK mC;ae cC[p],cc[p];Y em[p][p],dR[p],k2 a4;aH cM[p],c8[p],el,j4;dK my;C bj[p],hR[p],gq[p],g3[p],gh[p];
K k0[p];Y cq=b;S jg ai,jh ai;float h4[p][p];aA ko[p],n2[p];K dm=bG kn=bG ja=0.0;Y cp=b,me=b,ao=b,gD=b,kW=b,ee=b,bI=b,hZ=b;C fZ=0,f2=0,i3=0;C cZ[p],d4[p];C hS[p][lq],e6[p][lq];Y aM=b;j5 nP;S dT=-1,lY=0,ec=numeric_limits<S>::j();bn cd=-1.0L;K nb es;C kM=0,kL=0,kK=0;
be bn e8(gP){A(lt==0)T 100.0L pL)h);A gc<=0)T 0.0L;T 100.0L*((bn)gc)/(bn)lt)pL)h)bB K hm(gP){S oV=f0+W;T(oV>0?log((K)oV):-30.0)-a9*D hF h;b5 j9(S lL,S nu,S c7,S gp,S nt,S lg){bn ej=e8(lL,nu,c7),fk=e8(gp,nt,lg);A(ej>fk+1e-18L)bE A(ej+1e-18L<fk v A(lL!=gp)T lL>gp;
A(c7!=lg)T c7<lg;T nu<nt;b5 la(gP){T dB&&(!aM||j9(aV,dT,lY,ec))bB S cA(K aB){T(S)((bn)a6*(bn)aB)bB Y jH(){T kn>1e-12||ja>1e-9 bB K cL(S W){T 1.0/j(d2(K)gc))bB K ag hM O,K fB){T fB*bg[et hF by[et bB Y o9(gP,S c9,S di,S aS eP){
T aU?(D<aS):(dB&&(aS>a6||j9(aV,c9,di,aS)))dI cn(C*k,bd H){k[0]=k[J+1]=J;hv(k+1,H+1,fx(C)*J)dI pn(eR,C&d,C&aN,C&cl){d=D>N?E:D;aN=D>N?N:E-1;cl=D>N?D:N bB C gi(C g,aA Q){T(g<<6)|i7(Q)dI kT(bd X,ky){S d=i4,D=0,W=0,h=0;dV d1=c3;D+=hJ*d+i5[E]*ap[E];d+=ap[E];A(G<J){
W+=bg[E][X[ew];h+=by[E][X[ew];}}cw=W;jZ=h;bl=D;b5 dg(bd X,ky,Y&ii){az oj[p],ce[p],P=0;++P;ii=m;dV d1=c3;A(E<0||E>=J||oj[E]==P){ii=b;T b;}oj[E]=P;ce[E]=G;A(G<mA[E]||G>mB[E])ii=b;}aG(r[F,O]:mC)A(ce[F]>=ce[O])ii=b;kT(X,cw,jZ,bl);T ii&&bl<=a6;aq ot(bd X,gP){A(!la(aV))T;
S jU dw y dg(X,jU,a2)||!la(jU))T;aM=m;cn(dZ,X);dT=ps;lY=pq;ec=pp;cd=e8(jU);nb=hm(jU)dI kf(bd X,gP){A(D>a6)T y aM||cd<=0.0L||hm(aV)>=nb-1e-6)ot(X,aV);b5 fI(bd X){S aV dw y dg(X,hG v Y ow=la(aV);A(ow)ot(X,aV);T ow bB Y iS(cU){S o=ap[E]*b1[N],f=ap[N]*hJ;A(o!=f)T o<f;
T hJ!=b1[N]?hJ>b1[N]:E<N;aq ld(w d5&dz,Y&a2){a2=m;aH md(J,0);ba iC++md[O];el aE aH c;c gV;ba A(!md[F])c fN e(aJ,l(c))aK c[aJ];el fN iC A(!--md[O])c.z(O)q l(el)!=J){a2=b;T;}ba{cC[F]ds cc[F]ds}aD(F,el)iC{cC[O]eM cC[O]ku}eA(B,J-1,0)aK el[B];iC{cc[F].dx(O);cc[F].fz(cc[O]dH;
}}aq rl(){ba{cM[F]aE c8[F]aE dR[F]=(aY==aO);}dh(k2 eL(Y)fK;cp=b;i3=0;ba{A(dR[F]){++i3;A(aY>=1&&aY<=J)k2[aY]=m;}fq Q=cc[n5 y nC{cM[jS;c8[O]fN cp=m;}}}kW=(i3>0);ee=(i3>=j(8,J/20));j4 aE my aE aG(C G=1;G<=J;){A(k2[G]){++G;a0;}C H=G;bM(G<=J&&!k2[G]){j4 .z(G);
++G;}my.an(H,G-1);}ba gU em[et=(F==O||l3||aY+1>fT||aO+1<fR||(cc[F].ez(O)&&nC);dh(g3 eL(C)*J);aD(F,el)nM g3[O]<g3[F]+1)g3[O]=g3[F]+1;aq li(){fE=ix;ba{S lG=0;fq Q=cc[n5;A(hR[O]<gW)lG+=kr;}lK[F]=lG;fE+=lG;}aq pH(Y q5 bU){d5 dz(J);ba dz[F]=cM[F]bc h1=0;h1<16&&(h1==0||iM;
++h1){Y a2=m;ld(dz,a2)y a2)ab;Y b8=b;aD(F,el)iC A(fR<aY+1){fR=aY+iJ;}eA(B,J-1,0)aK el[B];iC A(aO>fT-1){aO=fT-iJ;}}az pl a4;e(k,2)gU{C o=J+1,f=0;w ae&H=k?cc[O]:cC[O];bd M=k?a3:a8;fq Q=H bS;Q;Q&=Q-1){C G=M[gi(g,Q)];++hK;o=i(o,G);f=j(f,G)q f>=o){A(!k){C D=0;
aI(G,o,f)A(hK){D=j(D,G-1)+hK;hK=0 q fR<D+1){fR=D+iJ;cj{C D=J+1;eA(G,f,o)A(hK){D=i(D,G+1)-hK;hK=0 q fT>D-1){fT=D-iJ;}}}}az c1 a4 a4;eW(E,J+1)dh(c1[E]eL(C)fK;ay++c1[a8 aW[a3 aW;eA(E,J,1)eW(N,J)c1[eu+=c1[E+1][N]+c1[E][N-1]-c1[E+1][N-1];eW(E,J)aI(N,E,J){
C D=c1[eu ck==dX&&D<J&&(c1[1][N]-c1[1]ev>D||c1[E][J]-c1[N+1][J]>D))e(V,J)A(a8[V]<E||a3[V]>N){A(a8[V]>=E&&a8[V]<=N){a8[V]=N+iJ q a3[V]>=E&&a3[V]<=N){a3[V]=E-iJ;}}}Y dc=b;ba gU A(F!=O&&aO<=fR&&!cC[O]fM){dz[jS;cC[O]eM cC[O]ku dc=m q!dc){S p0=lo;
ba cB(O,F+1,J)p0+=cC[O]fM?ac*gX:(l3?ft*aw:i(ac*gX,ft*aw));S d9=a6-p0;A(d9>=0){ba cB(O,F+1,J)A(!cC[O]fM&&!l3){S k=kr;A(k>d9){dz[O]fN dc=m cW-k>d9){dz[jS;dc=m;aL!dc&&(q5||d9<=a6/200)&&d9<a6/5+1){aG(C F=0;F<J cz F){ae cx=cC[F];cx eM gU A(F!=O&&!cC[O]fM&&!l3){
ae nz=cc[O];nz.dx(O);S h=0;Y bz=b;cV<hN&&!bz dG aG(aA Q=cx.g[B];Q&&!bz;Q&=Q-1)d1=gi(B,Q);e(V,hN)iO nz.g[V]&~cc[E].g[V]&~cC[E].g[V]eF{C N=gi(V,d);S k=ap[E]*b1[N]-ap[N]*hJ;A(k>0&&(h+=k)>d9){bz=m;ar aL bz){dz[O]fN dc=m;}}}}aL dc){b8=m;ld(dz,a2)y a2)ab;
ba dz[F]aE ba fq Q=cc[n5 y nC dz[jS;aL!b8)ar Y a2=m;ld(dz,a2);rl();aq qn(){az ak[p],f[p];ay{ak[B]=ao?bj[B]:gh[B];f[ak aW=B;}jg[0]=jh[0]=0;ay aK ak[B];jg[c5=jg[B]+ac;jh[c5=jh[B]+aw;}r aB=bb F,C G)->S{T aw*jg[G]+ac*(iU-jh[G]);};ah S b2[p];ba b2[F]=aB(F,cy(f[F],aY-1,aO-1));
ba{h4[F][F]=0.0f;gU A(F!=O)d1=j(aY,fR-1)-1,N=i(aO,fT-1)-1;S bz;A(ao){S d=ac+ft,aN=aw+gX;C o=0,aJ=J;bM(o<aJ){C Q=(o+aJ)>>1;A(d*b1[ak[Q]]<=aN*ap[ak[Q]])aJ=Q;bu o=Q+1;}bz=pQ(O,o)-b2[O])cJ{C he[5]={f[F],f[O],(f[F]+f[O])>>1,E,N};bz=1LL<<62;aD(o,he){o=E<=N?cy(o,j(0,E),bH N)):cy(o,0,J);
bz=i(bz,pQ(O,o)-b2[O]));}}h4[et=(float)((bz+j(0LL,kr)/2)*a9);}}}dM o0{dM da{C f9,rn;S de;};bk<bk<da>>W;aH f1,h1,c;explicit o0(C br):W(br),f1(br),h1(br){c.ea(br);}bV lw hM O,S D){W[F].z({O,l(W[O]),D});W[O].z({F,l(W[F])-1,0});b5 qg(C H,C a){eg(dO(f1),-1);c aE f1[H]=0;
c.z(H);e(aJ,l(c))aK c[aJ];aG(r&h:W[F])A(h.de>0&&f1[h.f9]<0){f1[h.f9]=f1[F]+1;c.z(h.f9);}}T f1[a]>=0;}be S nn hM a,S aB){A(F==a||!aB)T aB bc&B=h1[F];B<l(W[F])dG{r&h=W[F][B];A(h.de>0&&f1[h.f9]==f1[F]+1)A(S M=nn(h.f9,a,i(aB,h.de))){h.de-=M;W[h.f9][h.rn].de+=M;
T M;}}T 0;}be S qC(C H,C a){S aB=0;bM(qg(H,a)){eg(dO(h1),0);bM(S M=nn(H,a,1LL<<60))aB+=M;}T aB;}};be bV mV(w aH&b6,aH&gA,C&cO bU){C G=l(b6)y G)T;A(G==1||at()>n){r a=b6;dl(a cI,pM;T;}S js=0,pJ=0;dq{gA[b6 aW=B;js+=ap[b6 aW;pJ+=b1[b6 aW;}aH g9,mM;{o0 k(G+2);
C gH=G,fX=G+1;S bO=0;dq aK b6[B];S E=aw*js-ac*pJ;A(E>0){k.lw(gH,B,E);bO+=E cW E<0)k.lw(B,fX,-E);nM gA[O]>=0)k.lw(gA[O],B,10000000000000000LL);}S id=k.qC(gH,fX);A(bO-id>0)dq(k.f1[B]>=0?g9:mM).z(b6 aP;}aD(F,b6)gA[F]=-1;A(g9 c4||mM c4){r a=b6;dl(a cI,pM;T;}mV(g9,gA,cO,n);
mV(mM,gA,cO,n);aq nk(K n){C cO=0;aH gA(J,-1),fY(J);iota(dO(fY),0);mV(fY,gA,cO,n);b5 q7(C qM,Y cv,w ae&oK,bd qr){az lm[p],dd[p];C gr=0;ay A(!oK.ez(B)){lm[B]=qr[B]y lm aP dd[gr++]=B;}aG(C G=qM;cv?(G<=J):(G>=1);G+=cv?1:-1){C bZ=-1,af=cv?(J+1):0;e(B,gr)aK dd[B];
A(cv?(aY<=G&&aO<af):(aO>=G&&aY>af)){af=cv?aO:aY;bZ=B;aL bZ<0||(cv?(af<G):(af>G))v C F=dd[bZ];dd[bZ]=dd[--gr];nE A(!oK.ez(O)&&!--lm[O])dd[gr++]=O;}bE}using qW=K(*)(C,C,C,bV*);be Y jA(C*X,Y cv,qW qD,bV*hg,C eh=48 bU=1e9){ae bQ;bQ ds az bJ[p];ba bJ[F]=(C)(cv?c8[F]bA:cM[F]bA);
X[0]=X[J+1]=J;e3 bi;bi gV;Y jf=ao||gD;e(H,J){C G=cv?(H+1):(J-H),co=-1,ro=cv?X[cX:X[ew;bi aE ba A(!bQ fM&&!bJ[F]&&(cv?aY<=G:aO>=G)){bi.an(-qD(F,ro,G,hg),F);A(co<0||(cv?(aO<a3[co]||(aO==a3[co]&&iS(F,co))):(aY>a8[co]||(aY==a8[co]&&iS(co,F)))))co=F q co<0 v C b8=-1;
A(eh>0&&l(bi)>1){A(jf){b8=min_element(dO(bi))->d3;bQ.dx(b8);pO]cJ{dl(dO(bi));C nj=0;aG(r[j3,F]:bi){(bV)j3;A(F==co){b8=F;ar A((nj&3)==0 dp>n){eh=0;ar A(nj++>=eh)ab;bQ eM nE--bJ[O];A(q7(G+(cv?1:-1),cv,bQ,bJ)){b8=F;ar nE++bJ[O];bQ.hf(F)dv b8<0||(b8==co&&!jf)){
b8=co;bQ.dx(b8);pO];}c3=b8;}bE b5 jK(C cO,C aj,w cP&dc,aH&k3 bU=1e9,cP*bh fr,cP*d8 fr){A(cO<=0||aj<cO v K f3=1e30,bN es;aG(K d:dc)A(d<1e16){f3=i(f3,d);bN=j(bN,d)q f3>bN v K aZ=j(1e-12,bN-f3);kO S lr=10000000000LL,qX=100000000000000LL,o5=1LL<<60;
bk<S>E(cO*aj),F(cO+1,0),O(aj+1,0),cF(aj+1);e(B,l(dc))E[B]=(dc[B]>=1e16)?qX:(S)llround((dc[B]-f3)/aZ*lr);aH M(aj+1,0),oN(aj+1,0);bk<char>bQ(aj+1);eW(B,cO){A((B&31)==0 dp>n v M[0]=B;C fg=0;eg(dO(cF),o5);eg(dO(bQ),0);do{bQ[fg]=1;C ou=M[fg],ht=0;S jE=o5,rD=F[ou];
w S*f6=&E[(ou-1)*aj];eW(V,aj)A(!bQ[V]){S D=f6[V-1]-rD-O[V]ck<cF[V]){cF[V]=D;oN[V]=fg q cF[V]<jE){jE=cF[V];ht=V;aL!ht v aI(V,0,aj){A(bQ[V]){F[M cK+=jE;O[V]-=jE cJ cF[V]-=jE;}fg=ht;}bM(M[fg]);do{C ht=oN[fg];M[fg]=M[ht];fg=ht;}bM(fg);}k3 .assign(cO,-1);
eW(V,aj)A(M[V]>=1&&M[V]<=cO)k3[M[V]-1]=V-1;e(B,cO)A(k3[B]<0||dc[B*aj+k3 aW>=1e16 v A(bh){bh->fl(cO);e(B,cO)(*bh)[B]=f3+(K)F[c5/lr*aZ q d8){d8->fl(aj);e(V,aj)(*d8)[V]=(K)O[V+1]/lr*aZ;}bE aq hb(K Z){K e7=j(fE,aM?ec:fE)*a9;
K ed=(e7>0.65)?i(3.5,0.85*sqrt(1.0+j(ei,e7>0.85?6.0 bD))):((e7>0.10)?0.35:0.02);C qK=i(J-1,40),oy=i(J-1,24);e3 aQ;aQ gV;cP cN;cN gV;az e2[p],P=0;K a1=0;C gK=0;e(k,2)ba{++P;C D=0;aQ aE cN aE gU d1=k?O:F,N=k?F:O;A(E==N||em[eu)a0;K g=ag(E,N,Z)-ed*h4[eu;
aQ.an(-g,O)y k)cN.z(g)q!k&&!cN c4){C Q=l(cN)/2;ig(fs,fs+Q,cN.gQ;a1+=*max_element(fs+Q,cN.gQ-cN[Q];++gK;}C*pu=k?e6[F]:hS[F];C h9=i(qK,l(aQ));A(h9>0){dn(aQ,h9,m);e(B,h9)pa aL oy>0&&l(aQ)>h9&&ed>0.01){aG(r&oz:aQ){C O=oz.d3;oz.dQ=-ag(k?O:F,k?F:O,Z);}C ic=i(l(aQ),h9+oy);
dn(aQ,ic,m);cV<ic&&D<lq dG A(e2[aQ[dC]!=P)pa}}(k?d4[F]:cZ[F])=D q gK>0)ja=a1/gK;}dM ge{C X a4,bW ai;S bo a4,cb a4,ik a4,ij a4,i1 a4,i0 a4;S fU=0,da=0,eT=0;Y k8=b;be bV cE(bd E){cn(X,E);mJ();aq mJ(){bo[0]=cb[0]=ik[0]=ij[0]=i1[0]=i1[1]=i0[0]=i0[1]=0;kT(X,fU,da,eT);
mK(1);aq mK(C t){aI(G,j(1,t),J)d1=c3;bW[E]=G;S m8=ap[E],jx=hJ;ik[G]=ik[cX+m8*cb[cX;ij[G]=ij[cX+m8*jx;bo[G]=bo[cX+m8;cb[G]=cb[cX+jx;A(G>1){bF X[cX;i1[G]=i1[cX+bg[E][M]-bg[M][E];i0[G]=i0[cX+by[E][M]-by[M][E];}}k8=b dI kS(){A(k8)mK(1);aq rk(C t,C s){A(dm>0.35){
mK(t);T;}aG(C G=j(1,t),h=bH s);G<=h;++G)d1=c3;bW[E]=G;bo[G]=bo[cX+ap[E];cb[G]=cb[cX+hJ;}k8=m dI k9(cU,S&bJ,S&cY,S&bt)w{A(!k8){bJ=i1[N]-i1[E];cY=i0[N]-i0[E];bt=2*(ik[N]-ik ev)+(ij[N]-ij ev)-(cb ev+cb[N])*(bo[N]-bo ev);T;}bJ=cY=0;S bl=0,aj=0,od=0,oc=0;fL aK c3,O=X[E+N-G];
bl+=od*aw;od+=ac;aj+=oc*gX;oc+=ft;A(G<N){C g=X[ew;bJ+=bg[g][F]-bg[F][g];cY+=by[g][F]-by[F][g];}}bt=aj-bl bB Y lh(cU)w aK aX,O=b7;A(N<aY||N>aO||E<fR||E>fT v l7 A(ch<=N v aD(g,c8[O])A(ch>=E v bE b5 po(eR)w{C iT=dX,qU=D-N;fL A(G+qU>a3[c3]v pX kv{C oT=ch;A(oT>N&&oT<=D v}
bE b5 kJ(cU)w{fL{C dS=E+N-G;A(dS<a8[c3]||dS>a3[c3]v}fL kv A(ch<=N v bE b5 qm(eR)w{C iT=dX,p8=D>N?D-iT+1:D;e(a,iT)aK X[N-a];A(p8+a<aY||p8+a>aO v}A(D>N){pX kv A(ch<=D v}bu{cB(G,D,E)A(G+iT>a3[c3]v fL{kv A(ch<=N v aD(g,c8[X[G]])A(ch>=D&&ch<E v}}T m dI g1(hE,C t,C s){
fU+=bJ;da+=cY;eT+=bt;rk(t,s);aq lS(cU,hE){bL(aX,b7);g1(am,dE;aq lC(eR,hE){rotate(jO,X+D+1);g1(am,E,D);aq oD(cU,hE){gF(jO);g1(am,dE;aq qf(eR,hE){gF(jO)ck>N)rotate(jO,X+D+1);bu rotate(X+D,jO);g1(am,i(E,D),j(N,D));}};eU bV ey(eR,C k,S&W,S&h){W+=bg[eu-bg[D][k];
h+=by[eu-by[D][k]dI lF iP,cU,S&W,S&h,S&D){bd X=H.X;C F=aX,O=b7;D=(ft-ac)*(fP[N-1]-fP[E])+(aw-gX)*(eO[N-1]-eO[E])+ft*aw-ac*gX;W=h=0;ey(dD,O,dD,F gN(F,dU,O,dU,W,h);A(E+1==N)ey(O,F,F,O,W,h);bu{ey(O,X[E+1],F,X[E+1]gN(X[N-1],F,X[N-1],O,W,h);}}eU bV jX iP,eR,nD;
W=h=0;G=(eO[D]-eO[N])*(fP[N]-fP ev)-(eO[N]-eO ev)*pT(X[D],aX,b7,dU gN(b7,n8,W,h)dI nx iP,cU,nD;H.k9(E,N,W,h,G);ey(dD,b7,dD,aX gN(aX,dU,b7,dU,W,h)dI qB iP,eR,nD;H.k9(E,N,W,h,G);S d=eO[N]-eO ev,aN=fP[N]-fP ev ck>N){G+=(eO[D]-eO[N])*aN-d*pT(X[D],b7,b7,dU gN(aX,n8,W,h)cJ{
G+=d*(fP ev-fP[D-1])-(eO ev-eO[D-1])*aN;ey(X[D-1],b7,X[D-1],X[D]gN(aX,X[D],dD,aX gN(dD,dU,b7,dU,W,h);}}eU bV pk iP){A(H.eT<=a6)kf(H.X,H.fU,H.da,H.eT)bB Y nQ iP,gP,K fB){T H.eT+dB&&(f0+H.fU<=0||fB*W hF h-a9*D>1e-13)&&j9(H.fU+W,H.da+h,H.eT+D,H.fU,H.da,H.eT);
}ah K mQ ai ai,lQ ai,lP ai;ah float nq ai ai;ah Y lO=b,oC=b;be bV qi(dY fa,K g0=bG C kE=0 bU=1e9,Y fd=b){ah K fy ai,c7 ai,gE ai,e5 ai,kA ai,kP ai;jP fu=c7[B]=gE[B]=e5[B]=-1e18;r hT=bb F,C O,K Q){T(F==J||O==J)?0.0:(Z*bg[et-fa*by[et-Q*h4[et);};r a2=bb F,C O){
T F==J?(O<J&&fR<=1):(O==J?(F<J&&aO>=J):!em[et);};pY;fy[F]=j(fy[F],g);e5[O]=j(e5[O],g);}jP{A(fu<-1e17)fu=0.0;A(e5[B]<-1e17)e5[B]=0.0;}pY;c7[O]=j(c7[O],g-fy[F]);gE[F]=j(gE[F],g-e5[O]);}jP{kA[iL fu+(gE[B]<-1e17?0.0:gE aP);kP[iL(c7[B]<-1e17?0.0:c7 aP+e5 aP q kE==1&&J>=6 bs lO=b;
C H=J+1;cP eB(H*H,1e18),hu(H*H,1e18),hi,hj,lk,ll;aH f;n7 A(a2(F,O))eB[F*H+O]=hu[O*H+F]=-hT(F,O,g0);A(jK(H,H,eB,f,n,&hi,&hj)&&jK(H,H,hu,f,n,&lk,&ll)){Y e1=m;e(B,H)A(j({eY(hi aP,eY(hj aP,eY(lk aP,eY(ll aP})>1e6){e1=b;ar A(e1){lO=m;oC=fd;jP{lQ[B]=-0.5*(hi[B]+ll aP;
lP[B]=-0.5*(hj[B]+lk aP;}}aL kE>0&&lO){Y a=(fd!=oC);jP{kA[iL kA[B]+(a?lP[B]:lQ aP);kP[iL kP[B]+(a?lQ[B]:lP aP);}}n7{K g=hT(F,O,0.0)-kA[F]-kP[O];mQ[et=g;nq[O][F]=(float)g;}}ah aH iu[p],kB hL ae it[p],iv hL float iy[p],iz[p];S mU=0;be Y qj(dY fa){C bi=0;cP cN;
aH aa;cN gV;aa gV;e(g,J){it[g]ds iv[g]ds iu[g]aE kB[g]aE iy[g]=iz[g]=0.0f;}e(g,J){Y aZ=b;e(k,2){A(k?a3[g]>=J:a8[g]<=1)a0;cN pW)cN.z(Z*bg[eu-fa*by[eu);}C br=l(cN);A(br<12)a0;bF br/2,c=(4*br)/5;ig(fs,fs+c,cN.gQ;K mG=cN[c],bN=*max_element(fs+c,cN.gQ;ig(fs,fs+M,fs+c);
K oU=cN[M],fn=bN-mG;A(fn<=1e-6||fn<=2.1*j(1e-9,mG-oU))a0;K qw=mG+0.15*fn;aa pW&&Z*bg[eu-fa*by[eu>=qw)aa.z(F)q!aa c4&&l(aa)<=i(16,br/5)){ae&Q=k?iv[g]:it[g];aD(F,aa){Q eM(k?kB[F]:iu[F]).z(g);}(k?iz[g]:iy[g])=(float)(0.95*(bN-oU));aZ=m;}}bi+=aZ;}T bi>=j(8,J/4);
aq nd(){S io=0,bi=lo l1 bi+=aw*io;io+=ac;}mU=bi;az aT[p],e4 hL K c6[p],bp[p];C cT=0 l1 aT[cT]=e4[cT]=B;c6[cT]=ac;bp[cT]=aw;++cT;bM(cT>=2&&c6[cT-2]*bp[cT-1]>c6[cT-1]*bp[cT-2]){e4[cT-2]=e4[cT-1];c6[cT-2]+=c6[cT-1];bp[cT-2]+=bp[cT-1];--cT;}}Y no=b;e(a,cT){
K ri=bp[a]>0.0?c6[a]/bp[a]bD;aI(B,aT[a],e4[a])aK gh[B];k0[F]=bp[a]>0.0?ri*aw:(K)ac;A(eY(k0[F]-ac)>1e-6*j(d2(K)ac))no=m;}}cq=no&&(bi>fE+j(1LL,a6/30));aq lI(){ay{C q4=J+1-a3[B],cO=J+1-a8[B];a8[B]=q4;a3[B]=cO;bL(cC[B],cc aP;bL(c8[B],cM aP;bL(ap[B],b1 aP;}ay cB(V,B+1,J){
bL(bg[eN,bg[V]aP;bL(by[eN,by[V]aP;bL(em[eN,em[V]aP;bL(h4[eN,h4[V]aP;}gF(bj,bj+J);ay hR[bj aW=B;li();gF(gh,gh+J)y ao&&bI)nd();}dM o8{C f8=0,P=0,cQ=0;bk<aA>jJ;aH jL,hr;eU C nZ(aA G)w{T(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(f8-1));}bV oB(C H){f8=H;jJ.assign(f8,0);
jL.assign(f8,0);hr.assign(f8,0);P=1;}bV cE(C de){C H=1;bM(H<de)H<<=1;oB(H);cQ=0;}bV nN(){++P;cQ=0;}bV qF(){r a2=ci(jJ);r h6=ci(jL),js=ci(hr);C rJ=f8,rI=P;oB(f8<<1);e(B,rJ)A(js[B]==rI){bF nZ(a2 aP;bM(hr[M]==1)M=(fS&(f8-1);hr[M]=1;jJ[M]=a2[B];jL[M]=h6[B];}}
C lN(aA mh,C rG){A(cQ*2+4>=f8)qF();bF nZ(mh);bM(hr[M]==P){A(jJ[M]==mh)T jL[M];M=(fS&(f8-1);}hr[M]=P;jJ[M]=mh;jL[M]=rG;++cQ;T-1;}};be Y nU(dY fa,K ad,C bf,Y hq,C*m9,ky bU,Y*kk fr,K g0=bG C kE=0,Y fd=b,K*oH fr){A(kk)*kk=b;dM qY{Y N;~qY(){A(N)lI();}}nT{fd};A(fd)lI();
d5 jW(J+2),lV,gJ;C ml=0;dV{ay aK bj[B];A(aY<=G&&aO>=G)eK fN}ml=j(ml,l(eK));}Y bK=(ml>64),bQ=hq&&qj(Z,fa);qi(Z,fa,g0,bQ?0:kE,n,fd);K fn=at();Y dN=hq&&d0 cq,fH=bK||bQ||dN,i9=hq&&d0(a6>=fE);S jq=(a6-fE)+(dN?a6/30:0);ah ae eh a4,lv a4,m3[p],lX a4,lW a4;ah Y mn a4;
az aZ[p],e2[p],hw=0;ah S mW[p],mX[p],on[p],mS[p],kC hL K mT hL aH f9 ai;ae j7{},oW{};A(fH){dh(eh eL(ae)fK;dh(lv eL(ae)fK;dh(mn eL(Y)fK;dh(lX eL(ae)fK;ba{j7 eM mn[aO]=m;C f=gW;mW[f]=ac;mX[f]=aw;on[f]=lK[F];aI(G,a3[F],J)eh[G]eM aI(G,a8[F],a3[F]){lv[G]eM lX[G].dx(f)dv bK){
gJ.fl(J+2);ba{m3[F]ds aD(g,c8[F])m3[F].dx(g);A(c8[F]c4)oW eM}dV{gJ[G]=eK;dl(gJ[G]fQ,gJ[G].end(),[](cU){T a3[E]<a3[N];});}e3 aQ;aQ gV;aI(F,0,J){aQ aE f9[F]aE gU A(F==J?fR<=1:(F!=O&&!em[et))aQ.an(-mQ[et,O);C a=i(32,l(aQ));dn(aQ,a,m);e(B,a)f9[F].z(aQ[dC);aL dN){
dh(lW eL(ae)fK;A(bK)lV.fl(J+2)l1 aZ[F]=B;mS[B]=ac;kC[B]=aw;mT[B]=k0[F];aI(G,a8[F],a3[F]){lW[G].dx(B);A(bK)lV[G]fN}}}dM qZ{aA Q,aJ;K b2;C ak,D,M;cS E;};dM o3{K H;S O;cS o;C br,M;};ae pK{};bk<qZ>gL={{0ULL,0ULL,bG 0,1,-1,(cS)-1}},b9;bk<ae>hh,mw,fD,mu,aa,mv,kN,mt,he,ms;
Y kl=bK&&d0(!dN||i9);A(fH)hh.z(pK);A(bK)fD.z(oW);A(bQ)aa.z(pK);A(kl)kN.z(j7);A(dN)he.z(j7);bk<o3>c0={{bG 0,(cS)J,-1,-1}},dy;bk<bk<cS>>hW(J+2);d5 hX(J+2);o8 eB,hu;eB.cE(j(512,bf*4));hu.cE(j(1024,bf*8));az mF[p],ng[p],oA hL S il ai,im ai,c6[p],bp[p],gl[p],nf[p],jv ai,in ai;
ah K jw ai,nm[p],nh[p],go[64];C qL=bK?4:(bf>=2500?6:8),p3=bK?12:64;Y de=bK;e3 gj,fj,bq;gj gV;dV{A((G&7)==0 dp>n v C gs=l(eK),eb=(C)jW[ew bA y gs v aA lJ=(!bK&&gs==64)?~0ULL:(!bK?((dA gs)-1ULL):0ULL);aA jG=0,nR=0,nS=0,ly[64];C bX[64]y bK){aD(F,jW[G])mF[F]=-1;
e(V,eb)mF[jW[ew cK=V;e(B,gs)aK eK[B];bX[B]=mF[F];A(aO==G)jG|=dA B;A(aO==G+1)nR|=dA B;A(aO<=G+2)nS|=dA B;aA E=0;e(V,gs)A(cC[F].ez(eK[V]))E|=dA V;ly[B]=E;cj e(B,gs)oA[eK aW=B;A(bI){il[0]=im[0]=0;ay aK bj[B];Y W=aY>G;il[c5=il[B]+(W?ac:0);im[c5=im[B]+(W?aw:0)q!bK)e(B,gs){
C f=hR[eK aW;c6[B]=il[f];bp[B]=im[f]q dN){jv[0]=in[0]=0;jw[0]=0.0 l1 Y W=aY>G;jv[c5=jv[B]+(W?ac:0);in[c5=in[B]+(W?aw:0);jw[c5=jw[B]+(W?k0[F]bD);}}}hW[cX.fl(c0 bA);hX[cX.fl(c0 bA);e(B,l(c0)){hW[cX[B]=c0[B].o;hX[cX[B]=c0[B].M;}b9 aE dy aE eB aE hu aE C qs=i(bK?12:3,J-G);
e(g6,l(gL)){w r&au=gL[g6];C g4=au.D y g4)a0;ae eX,e7;A(fH)iI eX bS=j7 bS&~hh[g6]bS;aA Q=au.Q,bw=0,jD=0,nc=0;Y hV=b;C ma=0 y bK){bw=lJ^Q;aA iB=jG&bw;A(iB&(iB-1))a0;jD=iB?iB:bw y iB&&G<J){aA oP=nR&bw;C e5=gI(oP);A(e5>2)a0;A(e5==2)jD&=oP q!iB&&G+1<J){aA oQ=nS&bw;
C jB=gI(oQ);A(jB>3)a0;A(jB==3)jD&=oQ q!jD)a0;iO Q eF{C B=i7(d);A(bX[B]>=0)nc|=dA bX[B];cj{iI e7 bS=lv[G]bS&eX bS;aI(k,0,qs)A(k==0||((k<=3||!(k&1))&&mn[G+k])){C D=0;iI D+=gI(eh[G+k]bS&eX bS)ck>k+1 l2 D==k+1){iI e7 bS&=eh[G+k]bS;ma=k+1;ab;aL hV)a0;C ip=0;iI{
e7 bS&=fD[g6]bS;ip+=gI(e7 bS)q!ip)a0 q bI){A(!dN||i9){S gw=0,gx=0 y bK){iO bw eF{C B=i7(d),F=eK[B];gl[B]=ac*(bp[B]+gx)-aw*(c6[B]+gw)-lK[F];gw+=ac;gx+=aw;cj{fq d=kN[g6]bS&lX[G]bS eF{C f=gi(g,d);gl[f]=mW[f]*(im[f]+gx)-mX[f]*(il[f]+gw)-on[f];gw+=mW[f];gx+=mX[f]dv dN){
S io=0,mH=0;K oX=0.0;fq d=he[g6]bS&lW[G]bS eF{C f=gi(g,d);nm[f]=0.55*(mS[f]*(in[f]+mH)-kC[f]*(jv[f]+io))+0.45*(mT[f]*(in[f]+mH)-kC[f]*(jw[f]+oX));io+=mS[f];mH+=kC[f];oX+=mT[f];}}}w o3*e9=&c0[au.ak];e(a,g4){K H=e9[a].H;A(bQ&&e9[a].o<J)aD(g,iu[e9[a].o])A(eX iK!it[g l9 H-=iy[g];
go[a]=H;}r pt=bb M,K&af,S&bZ,C&bx)->Y aK eK[M];S bh=(d0(!dN||i9))?gl[bK?gW:M]:0;K ed=bI?ad*(dN?nm[aZ[F]]:(K)bh)bD,kQ=0.0;A(bQ){A(aa[g6]fM){A(iy[F]>0.0f&&!it[F l9 kQ+=iy[F];A(iz[F]>0.0f&&!iv[F l9 kQ+=iz[F];}eX.hf(F);aD(g,kB[F])A(eX iK!iv[g l9 kQ-=iz[g];eX eM}
K ef=(G==J?mQ[F][J]bD)-ed+kQ;w float*gm=nq[F];af es;bZ=0;bx=-1;e(a,g4){A(i9&&e9[a].O+bh>jq)a0;K O=go[a]+gm[e9[a].o]+ef nK bZ=e9[a].O+bh;bx=au.ak+a;}}T bx>=0;};r pI=bb M,K af,S bZ,C bx)aK eK[M];aA ie=!bK?(nc|(bX[M]>=0?(dA bX[M]):0ULL)):0ULL,p7=au.aJ^ko[F];
C B=eB.lN(!bK?ie:p7,l(b9));A(B<0){B=l(b9);b9 .z({ie,p7,af,-1,0,g6,(cS)F});}C h=hu.lN(((aA)B<<10)|(aA)F,l(dy));A(h<0){h=l(dy);dy.z({af,bZ,(cS)F,b9[B].ak,bx});b9[B].ak=h;++b9[B].D cW af>gY.H){gY.H=af;gY.O=bZ;gY.M=bx q af>b9[B].b2)b9[B].b2=af;}y bK){iO jD eF{
bF i7(d);A((Q&ly[M])!=ly[M])a0 pN)pI(M,af,bZ,bx);cj{gj aE++hw;r lD=bb F)->Y{A(!e7 fM||e2[F]==hw v e2[F]=hw;bF oA[F]pN){nh[M]=af;nf[M]=bZ;ng[M]=bx;gj.an(-af,M);bE}T b;};A(ma>0&&ma<=14){fq d=e7 nI cJ{C rc=bQ?3:(g4<=2?14:9);r lx=bC w aH&O,C o){C W=0;aD(F,O)A(lD(F)&&++W>=o)ar;
e(a,g4){C o=e9[a].o;A(bQ&&o<J)aD(F,iu[o])lD(F);lx(f9[o],rc)q bQ)fq d=e7 bS&aa[g6]nI;lx(gJ[G],6);A(bI)lx(dN?lV[G]:eK,8);A(l(gj)<p3)fq d=e7 nI;}C fm=i(p3,l(gj));dn(gj,fm);e(B,fm){bF gj[dC;pI(M,nh[M],nf[M],ng[M])dv b9 c4 v Y h6=(l(b9)>bf);A(h6)de=m;C mi=h6?bf:l(b9);
fj aE A(h6){e(B,l(b9))fj.an(-b9[B].b2,B);dn(fj,bf);}gL aE c0 aE gL.ea(mi);r ir=bC Y aB,bk<ae>&O){A(aB){O aE O.ea(mi);}};ir(fH,mw);ir(bK,mu);ir(bQ,mv);ir(kl,mt);ir(dN,ms);e(a,mi){w r&H=b9[h6?fj[a].d3:a];C ih=l(c0)y h6&&!bK){aG(C h=H.ak;h>=0;h=gY.br)c0 .z(gY)cJ{
bq aE aG(C h=H.ak;h>=0;h=gY.br)bq.an(-gY.H,h);C fm=i(l(bq),qL);dn(bq,fm);e(V,fm)c0 .z(dy[bq[V].d3]);}gL.z({H.Q,H.aJ,H.b2,ih,l(c0)-ih,-1,(cS)-1});A(fH){ae E=hh[H.M];E.dx(H.E);mw.z(E);A(bK){ae f=fD[H.M];f.hf(H.E);aD(O,cM[H.E])A(m3[O].qu(E dH)f.dx(O);mu.z(f)q bQ){
ae N=aa[H.M],f;N.hf(H.E);iI f bS=j7 bS&~E bS;aD(g,iu[H.E])A(f iK!N iK!it[g].hP(f dH)N.dx(g);aD(g,kB[H.E])A(f iK!N iK!iv[g].hP(f dH)N.dx(g);mv.z(N)q kl){ae f=kN[H.M];f.hf(hR[H.E]);mt.z(f)q dN){ae f=he[H.M];f.hf(aZ[H.E]);ms.z(f)dv fH)hh.bL(mw);A(bK)fD.bL(mu);
A(bQ)aa.bL(mv);A(kl)kN.bL(mt);A(dN)he.bL(ms)q oH)*oH=at()-fn;A(c0 c4 v A(kk)*kk=!de;fj aE e(B,l(c0))fj.an(-c0[B].H,B);dl(dO(fj));A(nT.N){lI();nT.N=b;}Y ef=!hq&&!de,kV=b;C aj=i(l(fj),ef?8:24);bn bx=-1.0L;S aS=1LL<<62;az ce a4;e(a,aj){C B=fj[a].d3,M=c0[B].M;
ce[0]=ce[J+1]=J;ce[J]=c0[B].o;eA(G,J-1,1){ce[G]=hW[G][M];M=hX[G][M]q fd)gF(ce+1,ce+J+1);S aV dw;dg(ce,hG y a2)a0;A(dB)kf(ce,aV);A((ef&&!a)||(!ef&&(dB?(!kV||bx<0||e8(aV)>bx):(!kV&&D<aS)))){A(dB)bx=e8(aV);bu aS=D;kV=m;cn(m9,ce);cw=W;jZ=h;bl=D;}}T kV;b5 qE(dY fa,K ad,C*m9,ky bU){
Y ef=b;T nU(Z,fa,ad,J<=18?30000:4096,b,m9,cw,jZ,bl,n,&ef,bG 0,b)&&ef;}using qV=Y(*)(K,K,K,C*,S&,S&,S&,K);be Y rv(qV kR bU){C X a4 nJ;iQ A(kR(bG bG a9,X,aV,n)){fI(X);cg}K Z=cL(aM?dT:50000LL*(J-1)),t=bG s=1e9;cV<9 cz B){A(!kR(Z,2.0e-6,a9,X,aV,n))ab;cg A(dB){
fI(X);A gc>0){K ca=cL(W);A(eY(ca-Z)<=Z*1e-9){hZ=m;ar(Z*gc)<1.0?t:s)=Z;Z=pS?iG:ca);A(t>0.0&&s<=t*(1.0+1e-6))ab;a0;cj{K mk=a9,eB=a9*2.0 dw=b bc H=0;H<28 cz H){A(!kR(Z,2.0e-6,eB,X,aV,n))ab;A(dB){fI(X);a2=m;ar mk=eB;eB*=2.5 q a2)aG(C H=0;H<12 cz H){
K Q=0.5*(mk+eB)y kR(Z,2.0e-6,Q,X,aV,n))ab;A(dB){fI(X);eB=Q cJ mk=Q;}}K ca=cL(aM?dT:W);A(eY(ca-Z)<=Z*1e-5)ab;Z=pS?iG:ca);ga b5 lc(w aH&b6,dY fi,aH&eE bU,C co=-1,C mz=-1,cP*bh fr,cP*d8 fr){C G=l(b6)y G){eE aE T m q G==1){eE=b6;bE}C H=G+1;K g0=1e-6;cP Q(H*H,0.0);
A(co>=0&&co<J)dq{K g=ag(co,b6[B],Z);Q[G*H+B]n9 q mz>=0&&mz<J)dq{K g=ag(b6[B],mz,Z);Q[B*H+G]n9;}dq aK b6[B];e(V,G)A(B!=V&&!em[F][b6 cK){K g=ag(F,b6[V],Z)-fi*h4[F][b6 cK;Q[B*H+V]n9;}}K hn=g0*40.0;dq{Q[B*H+B]=1e18;e(V,G)A(B!=V&&em[b6 aW[b6 cK)Q[B*H+V]=hn;}Q[G*H+G]=1e18;
aH b0 y jK(H,H,Q,b0,n,bh,d8)v aH au(H,-1);d5 dP;e(B,H)A(au[B]<0){aH D bc d=B;au[d]<0;d=b0[d]){au[d]=1;D.z(d);}dP.z(ci(D));}aG(C E=l(dP);E>1 b4;--E){bF-1,c=-1,d=-1,aN=-1;K af=1e30;e(B,l(dP))A(!dP[B]c4&&(M<0||dP[B]bA<dP[M]bA))M=B;w r&aa=dP[M];C gB=l(aa);
e(ak,l(dP))A(ak!=M&&!dP[ak]c4){w r&gk=dP[ak];C t=l(gk);e(B,gB)aK aa[B],bw=aa[(B+1)%gB];K hh=Q[F*H+bw];e(V,t){C O=gk[V],oL=gk[(V+1)%t];K k=Q[F*H+oL]+Q[O*H+bw]-hh-Q[O*H+oL];A(k<af){af=k;c=ak;d=B;aN=V;}}aL c<0)ab;w r&gk=dP[c];C t=l(gk);aH gC;gC.ea(t+gB);aI(a,0,aN)gC.z(gk[a]);
eW(a,gB)gC.z(aa[(d+a)%gB]);cB(a,aN+1,t)gC.z(gk[a]);dP[c]=ci(gC);dP[M]aE}eE aE eE.ea(G);e(k,2)fv D:dP)A(!D c4){bF-1;e(B,l(D))A(D[B]==G)M=B;A((M>=0)!=(k==0))a0;cB(a,(M>=0?1:0),l(D)){C O=D[((M>=0?M:0)+a)%D bA];A(O<G)eE.z(b6[O]);}}T l(eE)==G;aq lZ(C*X){A(!ao||J<=2)T;
S aV;kT(X,aV);C e4=0;Y kI=(dB);bn b2=kI?e8(aV):-1.0L;S aS=D;cB(f,1,J){C aB=X[f],H=X[f+1],o=X[f==1?J:f-1];W+=bg[o][aB]-bg[aB][H];h+=by[o][aB]-by[aB][H];D+=(ke-ap[aB])*b1[aB]-ap[aB]*(iU-b1[aB]);A(dB){bn M=e8(aV)y kI||M>b2){kI=m;b2=M;e4=f;aS=D;cj A(!kI&&D<aS){
aS=D;e4=f;aL e4>0)rotate(X+1,X+1+e4,X+J+1);}Y jl(iH jd,K Z eP,C bf=0 bU=1e9);Y mb(iH rw,dY ad eP,K ry bU);be bV k5(C*X){ge P;P.cE(X);eH||al>cA(1.035))T;K eG eq 35&&al>a6 ex{pR=0,aS=0;K e4 es;eW(E,J)aK P.aX,t=aY,s=aO;aD(g,c8[F])t=j(t,P.ch+1);l7 s=i(s,P.ch-1);
aI(D,t,s)A(D!=E){hD E,D,en);S W,h,G;jX(P,en,W,h,G);A(G>=0)a0;K f=(Z*W hF h-a9*G)/(-G*a9);A(f>e4&&iF){e4=f;hU=d;jb=aN;jc=cl;c9=W;di=h;aS=G dv hU<0)ab;P.lC(hU,jb,jc,c9,di,aS);eG}eH){cn(X,P.X);dt}b5 jk(iH a1,dY ad eP,C bf bU,Y&bY,Y&au){bY=au=b;C x=l(a1);
A(x<2||x>(bf?56:13)||fO v C E=a1 .front().dQ,N=a1 .back().d3,kZ=P.dD,k4=P.dU;Y mg=(dX==x);C cr[56],jF[56],ef[56],d9[56],cG[56];S cf[56],cD[56];ah ae e1[56],hd[56];aA eb[56]={},lE[56]={};gR{C d=a1[B].dQ,aN=a1[dC;cr[B]=aN-d+1;jF[B]=bT d];ef[B]=bT aN];cf[B]=P.bo[aN]-P.bo[d-1];
gZ=P.cb[aN]-P.cb[d-1];C o=E,f=N-cr[B]+1;e1[B]ds hd[B]ds e(a,cr[B])aK bT d+a];o=j(o,aY-a);f=i(f,aO-a);e1[B]eM hd[B]ku}d9[B]=o;cG[B]=f;}gR e(V,B)A(e1[V].hP(hd[B]dH){eb[B]|=dA V;lE[V]|=dA B q mg)gR{d9[B]=j(d9[B],E+gI(eb aP);cG[B]=i(cG[B],N-gI(lE aP);A(d9[B]>cG[B]v}
az aR a4,fb a4;S c9=dW,di=P.da,aS=al;Y fG=b;r cH=bC bd c){Y f7=m;jV A(c[a]!=a){f7=b;ar A(f7){au=m;T;}cn(aR,P.X);bF E;jV aI(G,a1[c[a]].dQ,a1[c[a]].d3)aR[M++]=bm];n4)T ck>a6)bY=m;A(o9(aV,c9,di,aS,aU)){c9=W;di=h;aS=D;fG=m;cn(fb,aR);}};r hp=bb B,C V)->K{
T aU?0.0:ag(B==x?kZ:ef[B],V==x+1?k4:jF[V],Z);}y bf){K hT[14][14],oM[14],fJ[14];gR{oM[B]=hp(x,B);fJ[B]=hp(B,x+1);e(V,x)hT[eN=B==V?-1e18:hp(B,V);}C gH=1<<x;w K eZ es;ah K av[(1<<13)*13];ah iY bv[(1<<13)*13];az jo[1<<13];ah S jp[1<<13];eg(av,av+gH*x,eZ);jo[0]=0;
jp[0]=0;cB(Q,1,gH){C o=Q&-Q,B=kD(o);jo[Q]=jo[Q^o]+cr[B];jp[Q]=jp[Q^o]+cf[B];}gR A(!eb[B]&&E>=d9[B]&&E<=cG aP av[(1<<B)*x+B]=oM[B];cB(Q,1,gH-1){bF E+jo[Q],eX=(gH-1)^Q;Y hV=b bc d=eX eF A(M>cG[kD(d)]l2 hV)a0;w K*f6=&av[Q*x];C gr[14],D=0 bc d=Q eF{C o=kD(d);
A(f6[o]>gT)gr[D++]=o q!D)a0;S q0=jp[Q]bc d=eX eF aK kD(d)dJ<d9[F]||M>cG[F]||(Q&(C)eb[F])!=(C)eb[F])a0;K ed=-ad*q0*cD[F],af=eZ;C aT=-1;e(a,D){C o=gr[a];K O=f6[o]+hT[o][F]nK aT=o;aL aT>=0){C B=(Q|(1<<F))*x+F;A(af+ed>av aP{av[B]=af+ed;bv[B]=(iY)aT;}}}}C aB=gH-1,o=-1;
K af=eZ;gR A(av[aB*x+B]>gT&&av[aB*x+B]+fJ[B]>af){af=av[aB*x+B]+fJ[B];o=B q o<0 v C c[14]bc a=x-1,D=aB;a>=0;--a){c[a]=o;bF bv[D*x+o];D^=1<<o;o=M;}cH(c)cJ{aA eh[58],dd[58];A(mg)jV{aA d=0,aN=0;gR{A(cG[B]<=E+a)d|=dA B;A(d9[B]<=E+a)aN|=dA B;}eh[a]=d;dd[a]=aN;}
C ak[56];iota(ak,ak+x,0);dl(ak,ak+x,bb B,C V){S k=cf[B]*cD[V]-cf[V]*gZ;T k?k<0:(gZ!=cD[V]?gZ>cD[V]:B<V);});S gB=0,bl=0,f=0;jV{gB+=f*cD[ak[a]];f+=cf[ak[a]];}f=0;gR{bl+=f*gZ;f+=cf[B];}S jq=a6-(al-bl+gB);Y i9=!aU&&d0 jq>=0;ah K f6[57][58];K fy[57],c7[58];eg(fy,fy+x+1,-1e18);
eg(c7,c7+x+2,-1e18);r a2=bb B,C V){T V!=x&&(B==x?(V<x&&!eb[V]):(V==x+1?!lE[B]:(B!=V&&!((eb[B]>>V)&1ULL))));};aI(B,0,x){aI(V,0,x+1)A(a2(B,V))fu=j(fu,hp(B,V));A(fu<-1e17)fu=0.0;}aI(V,0,x+1){aI(B,0,x)A(a2(B,V))c7[V]=j(c7[V],hp(B,V)-fy aP;A(c7[V]<-1e17)c7[V]=0.0;
}aI(B,0,x)aI(V,0,x+1)A(V!=x)f6[eN=hp(B,V)-fu-c7[V];dM qb{aA Q;S O;K H;cS aZ,M;h0 o;};bf=i(bf,96);ah h0 hW[58][96];ah cS hX[58][96];bk<qb>a5={{0ULL,0,bG(cS)E,(cS)-1,(h0)-1}},dk;o8 mq;mq.cE(2048);aA lJ=(dA x)-1ULL;Y pC=b;S gl[56];e3 aQ;jV{A((a&7)==0 dp>=n v dk aE mq aE e(bZ,l(a5)){
w r&H=a5[bZ];hW[a][bZ]=H.o;hX[a][bZ]=H.M;aA Q=H.Q,bw=lJ^Q,fB=bw;bF H.aZ;Y hV=b;A(mg){fB&=dd[a]bc k=0;k<=3&&a+k<x;++k){aA aB=bw&eh[a+k];C D=gI(aB)ck>k+1 l2 D==k+1){fB&=aB;ar cj iO bw eF A(M>cG[i7(d)]l2 hV||!fB)a0;A(bI){S gw=0,gx=0;e(G,x){C B=ak[G];A((bw>>B)&1ULL){
gl[B]=cf[B]*gx-gZ*gw;gw+=cf[B];gx+=gZ;}}}aQ aE iO fB eF aK i7(d);A((Q&eb[F])!=eb[F]||M<d9[F]||M>cG[F])a0;S bh=bI?gl[F]:0;A(i9&&H.O+bh>jq){pC=m;a0;}aQ.an(-(H.H+f6[H.o<0?x:(C)H.o][F]+(a==x-1?f6[F][x+1]bD)-ad*bh),F);}C hA=i(6,l(aQ));dn(aQ,hA);e(cl,hA)aK aQ[cl].d3;
K hy=-aQ[cl].dQ;S b9=H.O+(bI?gl[F]:0);aA ie=Q|(dA F);C B=mq.lN((ie<<6)|(aA)F,l(dk));A(B<0)dk.z({ie,b9,hy,(cS)(M+cr[F]),(cS)bZ,(h0)F});bu A(hy>dk[B].H){dk[B].H=hy;dk[B].O=b9;dk[B].M=(cS)bZ dv dk c4){A(pC)bY=m;T b q l(dk)>bf){aQ aE e(B,l(dk))aQ.an(-dk[B].H,B);
dn(aQ,bf);a5 aE e(B,bf)a5 .z(dk[aQ[dC])cJ a5 .bL(dk);}aQ aE e(B,l(a5))aQ.an(-a5[B].H,B);dl(dO(aQ));C c[56];e(a,i(l(aQ),8)){C bZ=aQ[a].d3;h0 o=a5[bZ].o;cS M=a5[bZ].M;eA(G,x-1,0){c[G]=(C)o;o=hW[G][M];M=hX[G][M];}cH(c);aL!fG v hv(P.X+E,fb+E,fx(C)*(dX));P.g1(c9-dW,di-P.da,aS-al,dE;
dt bE b5 jl(iH a1,K Z eP,C bf bU){Y bY=b,au=b;A(aU)T jk(P,a1,bG a9,m,bf,n,bY,au);K ad=al>=cA(0.96)?lj():a9;A(jk(P,a1,Z,ad,b,bf,n,iE!bf&&pc jk(P,a1,Z,j(a9,ad*0.35),b,0,n,iE(!bf&&au)||!bY v aG(K Q:{2.5,8.0,25.0,90.0}){A(fO)ab;A(jk(P,a1,Z,ad*Q,b,bf,n,iE(!bf&&au)||!bY)ar T b;
}be dK op(cU,aH bP){dl(dO(bP));bP.erase(unique(dO(bP)),bP.gQ;dK jd;C D=E;aD(d,bP)A(d>=D&&d<N){jd.an(D,d);D=d+1;}jd.an(D,N);T jd;}be dK j2(w bR,cU,C x,K Z eP,e0&aF,C mp){C g8=dX;x=i(x,g8);e3 fe;fe.ea(g8-1);cB(G,E,N)aK bm],O=bm+1];K H=aU?0.0:(ag(F,O,Z));
A(mp!=0&&ac*gX>ft*aw)H-=(kr)*a9*20.0;A(mp==2)H+=nL 0.6);fe.an(H,G);}aH bP;A(mp==3&&l(fe)>x-1){C mD=i(l(fe),3*(x-1));dn(fe,mD);e(B,mD)bL(fe[B],fe[ax B,mD-1)])cJ dn(fe,x-1);e(B,x-1)bP.z(fe[dC);T op(E,N,ci(bP));}be C rt(w iH rj,dK&eE,Y*df){dh(df eL(Y)fK;eE aE ae mx,bw;
mx ds bw ds C iq=0;aG(r[H,h]:rj){A(l(eE)>=130)ab;A(H<1||h>J||H>h||df[H-1]||df[h+1])a0;C g8=h-H+1;A(l(eE)+1>J-(iq+g8)+1)a0;Y d6=b;lA aK bT M];A(df[M]||dR[F]||mx fM){d6=m;ab;aL d6)a0;ae lb,bz;lb ds bz ds lA aK bT M];lb eM bz ku bz.fz(cc[F]dH q bz.hP(bw dH)a0;
eE.an(H,h);bw.fz(lb dH;mx.fz(bz dH;iq+=g8;lA df[M]=m;}dl(dO(eE));T iq;b5 mb(iH f6,dY ad eP,K bN bU){ah Y df a4;dK aT;C iq=rt(P,f6,aT,df),G=l(aT);A(G<2 v A(kW)aI(M,aT.front().dQ,aT.back().d3)A(dR[bT M]]v az ct a4,m2 ai,cw[p],oE[p],oF[p],fA a4,lz a4,eV a4;
ah S c6[p],bp[p],cf a4,cD a4,kh a4,ki a4;C Q=0;eW(M,J)A(!df[M]){m2[bT M]]=Q;ct[Q++]=bT M];}C cs=Q+1;A(G>cs v eg(fA,fA+cs,-1)bc M=1,B=0,W=0;M<=J;++M){A(B<G&&M==aT[B].dQ){cw[B]=W;fA[W]=B++q!df[M])++W;}C t=0,s=Q;A(kW){eA(W,cw[0]-1,0)A(dR[ct[W]]){t=W+1;ar cB(W,cw[G-1],Q)A(dR[ct[W]]){
s=W;ar}C aj=s-t+1;A(aj<G v dq{r[H,h]=aT[B];c6[B]=P.bo[h]-P.bo[H-1];bp[B]=P.cb[h]-P.cb[H-1];C o=t,f=s;lA{aD(g,c8[P.X[M]])A(P.ch<H)o=j(o,m2[g]+1);aD(g,cM[P.X[M]])A(P.ch>h)f=i(f,m2[g]);}oE[B]=o;oF[B]=f;}cf[0]=kh[0]=cD[Q]=ki[Q]=0;e(B,Q){cf[c5=cf[B]+ap[ct aW;
kh[c5=kh[B]+(fA[B]>=0?c6[fA aW:0);}eA(B,Q-1,0){gZ=cD[c5+b1[ct aW;ki[B]=ki[c5+(fA[c5>=0?bp[fA[c5]:0);}aG(C W=0,E=0;W<cs;++W){lz[W]=W+1+E;A(fA[W]>=0)E+=aT[fA[W]].d3-aT[fA[W]].dQ+1;}cP hw(G*aj,1e18);C pD=i(iq,10);dq{r[H,h]=aT[B];C qh=bT H],d7=bT h];aI(W,oE[B],oF[B]){
A(!ao&&W!=cw aP{Y a2=m;aI(a,0,h-H)aK bT H+a];A(lz[W]+a+pD<aY||lz[W]+a-pD>aO){a2=b;ab;aL!a2)a0;}C pG=W?ct[W-1]:J,bv=W<Q?ct[W]:J;K bi=aU?0.0:(ag(pG,qh,Z)+ag(d7,bv,Z)-ag(pG,bv,Z));K bY=cf[W]+bN*(kh[W]-(cw[B]<W?c6[B]:0));K jx=cD[W]+bN*(ki[W]-(cw[B]>W?bp[B]:0));
hw[B*aj+(W-t)]=-(bi-ad*(bp[B]*bY+c6[B]*jx));}}aH lU y jK(G,aj,hw,lU,n)v Y f7=m;dq A(lU[B]+t!=cw aP f7=b;A(f7 v eg(eV,eV+cs,-1);dq eV[lU[B]+t]=B;az aR a4;aR[0]=aR[J+1]=J;bF 1;e(W,cs){A(eV[W]>=0)aI(d,aT[eV[W]].dQ,aT[eV[W]].d3)aR[M++]=bT d];
A(W<Q)aR[M++]=ct[W]q M!=J+1 v n4||!o9(aV,gO,aU)v P.cE(aR);dt bE}aH gy(w bR,K Z,C rx);be Y pr(bR,cU,w char*fV,dY ad,Y&bY,Y&au){bY=au=b;C cr=dX;A(cr<3 v az cx[p],db[p],bX[p],ca hL S jt ai,ju ai;bF 0,c=0;fL(fV[G]?cx[M++]:db[c++])=bm]y M||!c||(fS*(c+1)>32768 v jt[0]=ju[0]=0;
e(B,M){jt[c5=jt[B]+ap[cx aW;bX[B]=0;}e(V,c){ju[V+1]=ju[V]+ap[db cK;ca[V]=0 q cp)e(B,M)e(V,c){A(cC[cx aW.ez(db[V]))bX[B]=V+1;bu A(cC[db cK.ez(cx aP)ca[V]=j(ca[V],B+1);}C ct=c+1,m6=(fS*ct*2;w K eZ es;ah K av[65536];ah iY bv[65536];eg(av,av+m6,eZ);
C kZ=P.dD,k4=P.dU y bX[0]&&a8[cx[0]]<=E&&E<=a3[cx[0]])av[ct*2]=ag(kZ,cx[0],Z)y ca[0]&&a8[db[0]]<=E&&E<=a3[db[0]])av[3]=ag(kZ,db[0],Z);aI(B,0,M)aI(V,0,c){A((!B&&!V)||(B==M&&V==c))a0;C b2=(B*ct+V)*2;K iZ=B?av[b2]:eZ,ia=V?av[b2+1]:eZ;Y ih=iZ>gT,eC=ia>gT y ih&&!eC)a0;
C bO=E+B+V,rA=B?cx[B-1]:J,rB=V?db[V-1]:J;S bt=jt[B]+ju[V];r oa=bb g,C b9){K af=ih?iZ+ag(rA,g,Z):eZ;iY d7=0;A(eC){K O=ia+ag(rB,g,Z)nK d7=1;}}K hy=af-ad*(b1[g]*bt);A(hy>av[b9]){av[b9]=hy;bv[b9]=d7;}};A(B<M&&V>=bX[B]&&a8[cx aW<=bO&&bO<=a3[cx aW)oa(cx[B],((B+1)*ct+V)*2);
A(V<c&&B>=ca[V]&&a8[db cK<=bO&&bO<=a3[db cK)oa(db[V],(B*ct+V+1)*2+1);}C hn=(M*ct+c)*2;K hl=av[hn]>gT?av[hn]+ag(cx[M-1],k4,Z):eZ;K jG=av[hn+1]>gT?av[hn+1]+ag(db[c-1],k4,Z):eZ;A(hl<gT&&jG<gT v C H=jG>hl,gL=M,ni=c;az aR a4;cn(aR,P.X);Y f7=m;eA(G,N,E){iY bO=bv[(gL*ct+ni)*2+H];
C O=H?db[--ni]:cx[--gL];A(O!=bm])f7=b;aR[G]=O;H=(C)bO q f7){au=m;T b;}n4 v A(D>a6){bY=m;T b;}eH&&!j9(aV,gO)v hv(P.X+E,aR+E,fx(C)*cr);P.g1(W-dW,h-P.da,D-al,dE;dt bE b5 px(bR,cU,w char*fV,dY n){K ad=al>=cA(0.99)?lj():a9;Y bY=b,au=b;
A(kw,ad,iE pc kw,j(a9,ad*0.35),iE au||!bY v K t=ad,s=ad*2.5 bc H=0;H<5 cz H){A(kw,s,iE!bY)ab;t=s;s*=3.0 q!bY)aG(C H=0;H<4 cz H){K h3=iG;A(kw,h3,bY,au))bE(bY?t:s)=h3;}T b;b5 qS(bR,jN{A(J<6||fO v ks;ah char fV a4;r mO=bC cU){A(!px(P,E,N,fV,Z,n)v cg eG bE};r m5=bC cU,C d,C aN){
E=j(1,E);N=bH N);C o=dX,M=aN-d+1,c=o-M;A(o<4||M<1||c<1||(fS*(c+1)>32000 v nB o);aI(G,d,aN)fV[G]=1;T mO(dE;};C x=(ao||fZ>=80)?i(75,j(16,J/4)):i(48,j(12,fZ/2));eq(c2?10:6)b4 ex{r fo=gy(P,Z,16)dw=b;cV<i(l(fo),a?4:(c2?8:5))&&!a2 cz B){C Q=fo[B],E=j(1,Q-x+1),N=bH Q+x),F=X[Q],O=X[Q+1];
e(V,i(3,cZ[F]))hH F]cK dJ>Q&&M-Q<=125)N=j(N,bH M+6));}e(V,i(3,d4[O]))iD[e6[O]cK dJ<=Q&&Q-M<=125)E=i(E,j(1,M-6));}bM((Q-E+2)*(N-Q+1)>32000){A(Q-E>N-Q)++E;bu--N q m5(E,N,E,Q)){a2=m;ar l4(2,cZ[F])&&!a2 cz V)hH F]cK dJ<Q&&Q-M<=85){C c=31000/(Q-fS-2,d=j(1,M-12);
a2=m5(d,bH Q+i(x,j(8,c-(M-d)))),M,Q-1);}}l4(2,d4[O])&&!a2 cz V)iD[e6[O]cK dJ>Q+1&&M-Q-1<=85){C c=31000/(M-Q)-2,aN=bH M+12);a2=m5(j(1,Q-i(x,j(8,c-(aN-fS))+1),aN,Q+1,M-1)dv!a2)ar A(cp&&!ee)eq(c2?4:2)b4 ex aK X[dr)],D=F;aH b8={F};bM(l(b8)<36&&!c8[D]c4){D=c8[D][as(l(c8[D]))];
b8 .z(D);}D=F;bM(l(b8)<36&&!cM[D]c4){D=cM[D][as(l(cM[D]))];b8 .z(D);}bF l(b8)dJ<3)a0;C t=J,s=1;aD(d,b8){t=i(t,bW[d]);s=j(s,bW[d]);}C Q=bH M+30000/(fS),E=j(1,t-j(0,Q-(s-t+1))/2),N=bH E+Q-1);E=j(1,N-Q+1);nB(dX));aD(d,b8)A(bW[d]>=E&&bW[d]<=N)fV[bW[d]]=1;mO(dE q iM{
bF i(24,j(6,J/20)),Q=bH M+28000/(fS),E=Q>=J?1:dr-Q+1),N=bH E+Q-1);e3 O;O.ea(dX);fL O.an(ag(X[cX,c3,Z)+ag(c3,X[ew,Z)+nL 0.5),G);C G=i(M,l(O)/2);A(G>=2){dn(O,G);nB(dX));dq fV[O[dC]=1;mO(dE;}ga b5 oG(bR,cU,dY q1 bU){C Q=dX;A(Q<8||Q>180||fO v A(!ao){fL A(a8[bm]]>E||a3[bm]]<N v ae k;
k ds fL aK bm];A(k fM v k.fz(cc[F]dH;}}aH b6(P.X+E,P.X+N+1),aZ y lc(b6,Z,q1,aZ,n,P.dD,P.dU)v az aR a4;cn(aR,P.X);e(B,Q)aR[E+B]=aZ[B];S aV dw y dg(aR,hG v eH&&!j9(aV,gO)v P.cE(aR);dt bE}be aH gy(w bR,K Z,C qP){A(J<2)T{};e3 O;O.ea(J-1);cB(G,1,J)A(!(dR[bm]]&&dR[bm+1]]))O.an(nH,G);
A(O c4)cB(G,1,J)O.an(nH,G);C fm=i(qP,l(O));dn(O,fm,m);aH f;f.ea(fm);e(B,fm)f.z(O[dC);T f;b5 qz(bR,K&Z,Y gm,eR)n3 v bd X=P.X;r lH=bC){dt eG bE};S am;hD N,D,en)ck>N?(D<=a3[b7]):(D>=a8[aX])){jX(P,en,am)kz iF){l5 T lH();aL gm&&N>E&&(D>N?(D<=a3[aX]):(D>=a8[b7]))){
qB(P,E,N,D,am)kz P.qm(E,N,D)){P.qf(E,N,D,am);T lH();aL gm&&D>N+1&&N>E){S W,h,G;P.k9(eo;P.k9(N+1,D,W,h,G);bJ+=W;cY+=h;bt+=G;ey(dD,b7,dD,aX,bJ,cY);ey(aX,X[D],b7,dU,bJ,cY);ey(dU,n8,bJ,cY)kz P.kJ(dE&&P.kJ(N+1,D)){gF(P.X+E,P.X+N+1);gF(P.X+N+1,P.X+D+1);P.g1(am,E,D);
P.kS();T lH();}}T b;b5 rp(bR bU,C b3=18){A(J<4 v ks,gm=(dm>0.35);A(gm)P.kS();K eG r d6=gy(P,Z,16);r hQ=bC eR){T qz(P,Z,gm,E,N,D);};r cH=bb t,C s,Y hB)aK X[t],O=X[s];e(V,i(b3,d4[F])){C c=bW[e6[F]cK;l8 c>s?c:c+1))bE}e(V,i(b3,cZ[O])){C c=bW[hS[O]cK;l8 c<t?c:c-1))T m q hB){
aD(D,d6)l8 D>s?D:D+1))bE l8 1)||hQ(t,s,J))bE}T b;};kq{C d=aX;e(B,i(b3,cZ[d]))hH d]aW;Y aJ=b dJ>E+1)aJ=cH(E+1,M-1,m);bu A(M<E&&B<i(b3,8)){aD(D,d6)A(!aJ&&D>=M&&D<E)aJ=hQ(M,D,E)y aJ&&M>1)l4(b3,cZ[X[M-1]])&&!aJ;++V){C c=bW[hS[X[M-1]]cK-1 pV q!aJ&&E<J)l4(b3,d4[X[E+1]])&&!aJ;
++V){C c=bW[e6[X[E+1]]cK pV;aL aJ){cg ar}}eq i(l(d6),18)b4 ex d1=d6[a];A(E<1||E>=J)a0;C d=aX;e(B,i(8,cZ[d]))hH d]aW;Y aJ=b dJ>E+1){aG(C D=M;D<=J pb bc D=1;D<=E pb cW M<E)aG(C c=M;c<E&&!aJ;++c)aJ=hQ(M,c,E);A(aJ){cg ar}}aG(C N=2;N<=J cz N){C O=b7;
e(B,i(b3,d4[O]))iD[e6[O]aW dJ<N-1&&cH(M+1,N-1,b)){cg ar}}T fw dI qA(w bR,eR,C c[3],C b0[3],S&bJ,S&cY,S&bt){eI=E;dF=N;eS=D;b0[0]=bT D];b0[1]=P.aX;b0[2]=P.b7;A(pP])q dF>eS){bL(dF,eS);bL(b0[1],b0[2])q pP]);}r kU=bb B){T B==eI?b0[0]:(B==dF?b0[1]:(B==eS?b0[2]:P.X aP);
};C au[6]={eI-1,eI,dF-1,dF,eS-1,eS};C bw=(C)(unique(au,au+6)-au);bJ=cY=0;e(a,bw){C G=au[a];bJ+=bg[kU(G)][kU(G+1)]-bg[bm]][bm+1]];cY+=by[kU(G)][kU(G+1)]-by[bm]][bm+1]];}S eC=P.bo[dF-1]-P.bo[eI],ej=P.cb[dF-1]-P.cb[eI],h5=P.bo[eS-1]-P.bo[dF],c1=P.cb[eS-1]-P.cb[dF];
r ne=bb rF,C n0,C n1){T ap[rF]*(ej+c1+b1[n0]+b1[n1])+ap[n0]*(c1+b1[n1])+b1[n0]*eC+b1[n1]*(eC+h5);};bt=ne(b0[0],b0[1],b0[2])-ne(bT eI],bT dF],bT eS])bB Y ql(w bR,w C c[3],w C b0[3]){A(!cp)bE r dS=bb g){T g==b0[0]?eI:(g==b0[1]?dF:(g==b0[2]?eS:P.ch));};e(a,3){
aD(g,cM[b0[a]])A(dS(g)<=c[a]v aD(g,c8[b0[a]])A(dS(g)>=c[a]v}bE b5 rq(bR bU,C b3=14){A(J<3 v ks;K eG aG(C E=1;E<=J cz E){C iX=aX;A(dR[iX])a0;e(qI,i(b3,d4[iX])){C N=bW[e6[iX][qI]]+1;A(N<1||N>J||N==E||N<a8[iX]||N>a3[iX])a0;C hB=b7;A(dR[hB])a0;e(qJ,i(b3,d4[hB])){
C D=bW[e6[hB][qJ]]+1 ck<1||D>J||D==E||D==N||D<a8[hB]||D>a3[hB])a0;C fW=X[D];A(E<a8[fW]||E>a3[fW]||dR[fW])a0;C c[3],b0[3];S am;qA(P,E,N,D,c,b0,am)kz ql(P,c,b0)){bT eI]=b0[0];bT dF]=b0[1];bT eS]=b0[2];P.g1(am,eI,eS);dt eG cg goto q3;}}}q3:;ga b5 hc(bR eP bU,Y g5=b){
ks;K eG r iA=bC){eH){dt eG}};r kH=bC hE)->Y{A(aU)T bt<0;A(al+bt>a6 v T al>a6||nQ(P,am,Z);}bc bO=0;bO<4 cz bO){Y fG=b;C pz=(aU||g5)?i(J-1,20):i(J-1,6)bc E=1;E<=J cz E)aK aX;gS jH()){pR=0,aS=0;K b2 es;r iW=bb D){A(D<1||D>J||D==E||D<aY||D>aO)T;hD E,kp y kH(am))T;
K H=Z*bJ hF cY-a9*bt;A(H>b2&&iF){b2=H;hU=d;jb=aN;jc=cl;c9=bJ;di=cY;aS=bt;}};e(B,d4[F])iD[e6[F]aW;iW(M<E?M+1:M);}e(B,cZ[F])hH F]aW;iW(M>E?M-1:M)q hU>0){P.lC(hU,jb,jc,c9,di,aS);iA();fG=cg a0;}}aG(C cr=(aU||g5?1:2);cr<=pz&&E+cr-1<=J;++cr){C N=E+cr-1,O=b7;Y cF=b;
r hA=bb D)->Y n3||(D>N?D>fT:D<aY)v hD N,kp y kH(am)||!iF v l5 iA();bE};A(aU||g5){C aZ=(J>250&&cr>5)?2:1,h2=bH fT),ib=j(1,aY);cB(G,E,N)h2=i(h2,a3[c3]+N-G);aI(G,N+1,h2)A(G-cr<a8[c3]){h2=G-1;ar aG(C D=N+1;D<=h2&&!cF;D+=aZ)cF=hA(D);aI(G,E+1,N)ib=j(ib,a8[c3]-(G-E));
eA(G,E-1,ib)A(G+cr>a3[c3]){ib=G+1;ar aG(C D=E-1;D>=ib&&!cF;D-=aZ)cF=hA(D)cJ{cV<i(d4[F],24)&&!cF dG iD[e6[F]aW;cF=hA(M>N?M:fS;}cV<i(cZ[O],24)&&!cF dG hH O]aW;cF=hA(M<E?M:M-1);aL cF){fG=cg ar}}kq aK aX,ic=bH aO);aI(N,E+1,ic)A(a8[b7]<=E){S am;lF(P,eo;A(kH(am)&&P.lh(dE){
P.lS(eo;iA();fG=cg F=aX;ic=bH aO)dv!aU&&jH()&&(!ee||g5||kK<=0)bs Y aJ=rp(P,n,ee?10:(g5?20:14));A(aJ){fG=cg iA();}kK=aJ?0:2 cW kK>0)--kK;A((dm>0.45||aU||g5||kM<=0)bs P.kS();Y aJ=b;r m4=bC cU){A(N<=E+1||N>a3[aX]||E<a8[b7]v S am;nx(P,eo;A(kH(am)&&P.kJ(dE){P.oD(eo;
P.kS();iA();aJ=fG=cg bE}T b;};gS dm>0.45){kq aK aX;e(B,i(24,cZ[F]))hH F]aW dJ>E+1&&m4(E+1,M))ab dJ<E-1&&m4(M+1,E))ar aL!aJ||g5||aU)kq aI(N,E+2,J){A(N>a3[aX])ab;m4(dE;}kM=aJ?0:5 cW kM>0)--kM;gS jH()&&(ee||me||g5||kL<=0)bs Y aJ=rq(P,n,(ee||me)?16:10);A(aJ){
fG=cg iA();}kL=aJ?0:5 cW kL>0)--kL y fG)ar T fw;b5 qQ(bR,jN{iQ A(ao){ah w C rr[]={2,3,4,6,8};eq(c2?22:10)b4 ex{C aZ=ax bH 22),bH c2?160:95)),E;A(d0 a<6&&J>=30){C b3=rr[as(5)],py=ax 1,b3-1)*J/b3;E=cy(py-aZ/2+ax-8,8),1,J-aZ+1)cJ E=dr-aZ+1);K fi=(d0(a&1))?(a%4==1?0.35:1.5)bD;
A(oG(P,E,E+aZ-1,Z,fi,jQ cj{dK jj bc H=1;H<=J;){ae k{};C h=H;bM(h<=J&&!k.ez(bT h])&&!dR[bT h]]){k.fz(cc[bT h]]dH;++h q h-1>=H+1)jj.an(H,h-1);H=(h==H)?H+1:h;}eq i(l(jj),c2?16:6)b4 ex{r[E,N]=jj[as(l(jj))];A(dX<8)a0;A(dX>100){E=ax E,N-80);N=E+80;}
K fi=bI?(a%3==0?0.0:(a%3==1?0.35:1.2))bD;A(oG(P,E,N,Z,fi,jQ}ga b5 qR(bR eP,jN{iQ K ad=al>=cA(0.99)?lj():a9;r os=bC w dK&aT,K bN){A(aT bA<2)T;A(mb(P,aT,Z,aU?a9:ad,aU,bN,n)||(!aU&&al>=cA(0.90)b4&&mb(P,aT,Z,j(a9*4.0,ad*3.5),b,bN,n))){cg eG}};C t=1,s=J;A(kW){
C Q=0;aG(r[H,h]:my)A(h-H+1>Q){Q=h-H+1;t=H;s=h q Q<10 v}C e1=s-t+1,jM=i(e1/3,ao?(c2?120:70):i(40,j(6,fZ/2)));A(jM<2 v r dj=bb G){T ag(bm-1],bm],Z)+nH;};dK aT;e3 O;r m7=bC e3&c,C G,K bN){dn(c,G);aT aE dq aT.an(c[dC,c[dC);os(aT,bN);};A(d0!aU){
jT O.an((ap[bm]]*(K)iU+b1[bm]]*(K)ke)*(1.0+0.05*aF.jY()),G);dl(dO(O))y as(2))m7(O,i(e1,jM*2),0.5);bu{bF j(4,e1/3);e3 H;e(B,M)H.an(dj(O[dC),O[dC);m7(H,i(M,ax 10,28)),1.0);aL!aU bs O aE jT O.an(dj(G)+nL 0.4),G);m7(O,i(e1,jM*2),1.0)q iM{C N=!as(3)&&e1>=24?2:1;
aT aE aG(C G=t;G+N-1<=s;G+=N+1)aT.an(G,G+N-1)bc B=l(aT)-1;B>0;--B)bL(aT[B],aT[as(B+1)]);A(l(aT)>jM)aT.fl(jM);os(aT,as(2)?1.0 bD);ga b5 qT(bR eP,jN{iQ r cH=bC w dK&a1,C le=0){A(at()<n&&jl(P,a1,Z,aU,le,jQ};A(J>=3 bs C x=bH c2?12:10),ji=j(2,x/2);dK a1 bc E=1;
E<=J-x+1 b4;E+=ji){pZ cH(a1)q J>x){a1 aE aI(G,J-x+1,J)a1 .an(G,G);cH(a1);aL J>12 bs cH(j2(P,1,J,c2?13:12,Z,aU,aF,0));cH(j2(P,1,J,12,Z,aU,aF,1));gS c2)cH(j2(P,1,J,bH 20),Z,b,aF,0),48);r fo=gy(P,Z,24);eq i(l(fo),c2?10:4)b4 ex{C kY=fo[a],d=bT kY],aN=bT kY+1];
aH bP={kY};e(B,i(4,cZ[d])){bF P.bW[hS[d]aW dJ>1)bP.z(M-1);}e(B,i(4,d4[aN])){bF P.bW[e6[aN]aW dJ<J)bP.z(M);}aD(a2,fo){A(l(bP)>=12)ab;A(abs(a2-kY)<=180)bP.z(a2)q l(bP)>12)bP.fl(12);r a1=op(1,J,ci(bP));A(l(a1)>=3&&l(a1)<=13)cH(a1);}eq(c2?16:8)b4 ex{C aZ=ax bH 18),J),E=dr-aZ+1);
cH(j2(P,E,E+aZ-1,c2?ax 11,13):11,Z,aU,aF,a%4));}ga b5 p2(bR,jN{A(J<14||fO v Y fw=b y ao){r fo=gy(P,Z,20);C bX=i(l(fo),c2?6:3),qy=bX+(c2?4:2);dK a1;a1 .ea(48);cV<qy cz B){C x=bH ax 22,c2?44:34));C E=B<bX?cy(fo[B]-x/2+ax-4,4),1,J-x+1):dr-x+1);
pZ A(jl(P,a1,Z,b,48,jQ aL J>20 b4)cV<(c2?2:1)b4 dG{C aZ=B?ax bH 40),J):J,E=B?dr-aZ+1):1;A(jl(P,j2(P,E,E+aZ-1,i(aZ,ax 18,30)),Z,b,aF,B),Z,b,56,jQ ga b5 is(bR eP bU,e0&aF,Y c2){
iQ K eG gS jH()&&J>=6 bs A(qS(nG*0.55)jR A(!ao&&J>=14 b4&&p2(nG*0.45)jR A((ao||fZ>=60)b4&&qQ(nG*0.45)jR A(ao&&J>=20 b4&&p2(P,Z,n,aF,c2))fw=m q!ee&&J>=10 b4&&(ao||fZ>=20)&&qR(P,aU,Z,n jR A(qT(P,aU,Z,n jR T fw;aq oo(bR bU,e0&aF){az a5 a4,ed[p];cn(a5,P.X);r ny=bb&g7,C&ek,S&D){
g7=ek=0;S W,h;dV d1=a5[G];ed[E]=G;g7+=j(0,a8[E]-G)+j(0,G-a3[E]);}ba nM ed[F]>=ed[O])++ek;kT(a5,aV);};C g7,ek;S D;ny(g7,ek,D);r jF=bb B,C M,S d){T(d>a6?(d-a6)*a9*100.0 bD)+B*5.0+M*20.0;};K c0=jF(g7,ek,D),cH=at()bc B=0;!aM dG{A((B&255)==0 dp>=n)ab;
K fX=2.0*pow(2.5e-4,i(d2(at()-cH)/j(1e-4,n-cH)));C E=dr),N=dr);A((g7||ek)&&as(4)){eq 8&&E>=a8[a5[E]]&&E<=a3[a5[E]]ex{C G=dr);A(G<a8[a5[G]]||G>a3[a5[G]])E=G;}N=cy(ax a8[a5[E]],a3[a5[E]]),1,J)q E==N)a0;bL(a5[E],a5[N]);C b9,dS;S aj;ny(b9,dS,aj);K dy=jF(b9,dS,aj);
A(dy<=c0||aF.ob()*fX<c0-dy){g7=b9;ek=dS;D=aj;c0=dy y g7&&!ek&&dB&&fI(a5)){P.cE(a5);T;cj bL(a5[E],a5[N]);}aq mP(bR bU,e0&aF,K jm=d2 K h9=1.0 eP=b){K cH=at(),ns=n-cH;A(ns<=0.002||J<=2)T;bd X=P.X,*bW=P.bW;r k1=bb F){T bW[e6[F][aF.pF(d4[F])]];};r i2=bb F){T bW[hS[F][aF.pF(cZ[F])]];
};K i6,ls;A(aU){i6=j(d2 0.02*a6/j(1,J));ls=1e-4 cJ{K d7=j(ja*0.55,kn*0.7),hl=hm(gO);cP cs;eq 350&&cs bA<180 ex d1=dr),F=aX,D;A(d4[F]&&(a&1)){D=k1(F)ck<E)++D cW cZ[F]){D=i2(F)ck>E)--D cJ D=ax aY,aO)ck==E||D<aY||D>aO)a0;hD E,kp;K hk=hm(dW+bJ,P.da+cY,al+bt)-hl;
A(hk<-1e-9&&hk>-0.2)cs.z(-hk)q cs bA>=16){C c=l(cs)/2;ig(cs fQ,cs fQ+c,cs.gQ;d7=cs[c]*0.55;}d7=cy(d7,8e-5,0.04);i6=d7*jm;ls=i(i6*0.4,j(1.5e-7,d7*0.002*h9));}K ka=ei,h8=al>a6?j(50.0,ei*4.0):j(18.0,ei*2.0),fh=bG mf=0.0;r om=bC){S c=f0+dW;fh=c>0?log((K)c):-30.0;
mf=c>0?1.0/c bD;};om();r e9=bC gP)->K{A(aU)T-(K)D;K d=(W-dW)*mf,g9=(mf>0.0&&eY(d)<0.04)?(fh+d*(1.0-d*(0.5-d/3.0))):gc>0?log((K)gc)):-30.0);K a=ka+h8*((D-a6)*a9);T g9-a9*D hF h-(a>0.0?0.5*a*a/h8 bD);};K jC=e9(gO),fX=i6,h2=log(ls/i6),mY=0.0;C hO=0;S aS=al;az cm a4;
A(aU)cn(cm,X);r lu=bC hE)->Y{K hx=e9(dW+bJ,P.da+cY,al+bt);T hx>=jC||aF.ob()*fX<hx-jC;};r ln=bC){A(aU){jC=-(K)al;A(al<aS){aS=al;cn(cm,X);cj{om();jC=e9(gO);}dt};r oJ=bC eR)n3||(D>N?D>a3[b7]:D<a8[aX]))T;hD N,kp;A(lu(am)&&iF){l5 ln();}};
C c7=350,e5=600,jB=860,rE=jB+(dm>0.65?240:(dm>0.35?80:20));Y fW=!aU&&jH();S cw=dW;C fH=l(j4);r mE=bC){T pU);};r np=bb F,C&t,C&s){t=aY;s=aO;A(cp){aD(g,c8[F])t=j(t,ch+1);l7 s=i(s,ch-1);}};aH d6=fW?gy(P,cL(dW),44):aH{};aG(aA B=0;dG{A(aU&&al<=a6)ab;gS(B&63)==0){
mY+=(al-a6)*a9;++hO q(B&4095)==0){K dj=at();A(dj>=n)ab;K bv=(dj-cH)/ns;fX=i6*exp(h2*bv);gS hO>0){K lM=mY/hO;mY=0.0;hO=0;ka=cy(ka+0.35*h8*lM,bG 500.0);A(lM>0.0||(bv>0.88&&al>a6))h8=i(1e7,h8*(bv>0.88?2.8:1.7));bu A(lM<-0.015)h8=j(8.0,h8*0.82);
jC=e9(gO)q fW&&(B&16383)==0)d6=gy(P,cL(dW),44);gS(B&65535)==0&&llabs(dW-cw)>j(5000LL,(f0+cw)/25)){cw=dW;hb(cL(dW));}}C Q=as(rE);A(Q<c7)d1=mE(),F=aX,t,s,D;np(F,t,s);A(t>=s)a0;A n6[F])){A nF[F]){D=k1(F)ck<E)++D cJ{D=i2(F)ck>E)--D q D<t||D>s)D=ax t,s)cJ{C k=as(2)?J:bH j(8,fZ/2));
D=ax j(t,E-k),i(s,E+k));}oJ(E,E,D)cW Q<e5)d1,N,D=-1,f=as(100),H=l(d6);A(fW&&H&&f<28){C G=d6[as(i(H,18))],d=c3 y cZ[d])a0;bF i2(d)dJ>G+1){E=G+1;N=M-1 cW M<G){C c=H>=2&&!as(2)?d6[as(H)]:ax M,G-1);E=M;N=(c>=M&&c<G)?c:ax M,G-1);D=G cJ a0 cW H>=3&&f<60){
C o=as(100)<70?i(H,18):H,d=d6[as(o)],aN=d6[as(o)];A(d==aN)a0;A(d>aN)bL(d,aN);E=d+1;N=aN cJ{C d=as(100),o=ax 2,j(2,i(J-1,d<45?5:(d<78?20:j(2,J/3)))));E=dr-o+1);N=E+o-1;}C F=aX,O=b7 ck<1){A n6[O])){A nF[O]){bF k1(F);D=M>N?M:M+1 cJ{bF i2(O);D=M<E?M:M-1;
cj D=(H&&!as(2))?d6[as(H)]:ax aY,fT);}oJ(E,N,D)cW Q<jB)d1=mE(),F=aX,t,s;np(F,t,s);A(t>=s)a0;C N=(!as(5)&&E<s)?E+1:(n6[F]))?(nF[F])?k1(F)+1:i2(F)-1):ax t,s));A(N<t||N>s||N==E)a0;A(E>N)bL(dE;A(N>a3[aX]||E<a8[b7])a0;S am;lF(P,eo;A(lu(am)&&P.lh(dE){P.lS(eo;ln();
cj d1=mE();A(E>=J)a0;C o=bH a3[aX]);A(o<=E)a0;C N=(fW&&dm>0.45&&as(100)<70&&E>1&&cZ[dD])?i2(dD):ax E+1,as(2)?i(o,E+j(4,i(60,fZ))):o);A(N<=E||N>o||E<a8[b7])a0;S am;nx(P,eo;A(lu(am)&&P.kJ(dE){P.oD(eo;ln()dv aU){A(al>aS)P.cE(cm)cW aM&&ec>=cA(0.94))ei=cy(0.5*ei+0.5*ka,bG 200.0);
bu ei*=0.5;aq rm(bR bU,e0&aF){eH)T;hc(P,m,gf(n,0.14),m);eH)T;is(P,m,gf(n,0.14),aF,m);eH)T;mP(P,n,aF,d2 d2 m);eH){dt T q iM hc(P,m,n,m);aq rd(bR,e0&aF,C m1){A(J<8||m1<=0)T;A(ao&&dm>0.5&&J>=16&&as(3)!=0){C ej=ax 2,J/3),c1=ax ej+2,2*J/3),pA=ax c1+2,J-2);az a7 a4;
kx;C c=1;eW(G,ej)l6 aI(G,pA+1,J)l6 aI(G,c1+1,pA)l6 aI(G,ej+1,c1)l6 S cs,dy,aj dw;dg(a7,cs,dy,aj,a2);A(a2&&aj<=cA(1.04)){P.cE(a7);dt T;}}C lR=0,fH=l(j4);S p1=cA(1.04);eq m1*14&&lR<m1 ex{S am y ee&&!as(2)){
C g8=ax 1,i(j(1,J/6),30)),E=dr-g8+1),N=E+g8-1,D=ax a8[P.aX],a3[P.b7])ck>=E&&D<=N)a0;hD N,D,en);A(iF){jX(P,en,am);A(al+bt<=p1){l5 dt++lR;}cj d1=pU-1);C F=P.aX,s=bH aO);A(cp)l7 A(P.ch-1<s)s=P.ch-1;A(E>=J||dR[F]||s<=E)a0;C N=ax E+1,s);A(dR[P.b7])a0;A(P.lh(dE){
lF(P,eo;A(al+bt<=p1){P.lS(eo;dt++lR;}}}}aq hY(bd X){ah char bY[1<<16];char*M=bY;dV{A(G>1)*M++ =' ';C O=c3+1,iV=0;char a[8];bM(O){a[iV++]=(char)('0'+O%10);O/=10;}bM(iV)*M++ =a[--iV];}*M++ ='\n';fwrite(bY,1,(size_t)(M-bY),stdout);}dM gg{j5 X nJ dw=b,fF=b;bn bP=-1;
C cu=0;};dM o2{K dd,qp;};dM o1{K dd;bd q2;};K nw hM,C,bV*M){C Q=*(bd)M;T Q==0?-(K)aO*1e6-gW:Q==1?(K)aY*1e6+gW:Q==2?-(K)gW:Q==3?(K)gW:Q==4?-(K)gq[F]:(K)gq[F];}K q8 hM bv,C G,bV*M){w r&D=*(w o2*)M;T(bv<J?ag(bv,F,D.dd)bD)-D.qp*0.002*gq[F]/J+(aO-G<5?1e-4/j(1,aO-G+1)bD);
}K q6 hM bv,C,bV*M){w r&D=*(w o1*)M;T((bv<J&&D.q2[bv]==F)?10.0 bD)+(bv<J?ag(bv,F,D.dd)bD)-0.0004*(bI?(K)gq[F]:0.5*(aY+aO))/J;}K q9 hM,C,bV*M){T-gq[F]+((e0*)M)->jY()*100.0;aq lB(fp,bd E,C cu){gg H;cn(H.X cI,E);H.cu=cu;dg(H.X cI,kt,H.a2)y H.a2)T;H.fF=H.dB;A(H.fF){
H.bP=e8(kt);kf(H.X cI,kt);}aC.z(ci(H))bB Y qo(w gg&E,w gg&N){T E.fF!=N.fF?E.fF>N.fF:(E.fF?E.bP>N.bP:E.D<N.D);aq m0(fp){cB(B,1,l(aC)){gg G=ci(aC aP;C V=B;bM(V>0&&qo(G,aC[V-1])){aC[V]=ci(aC[V-1]);--V;}aC[V]=ci(G);}aq oZ(fp,bd a7,dY n,C cu,C g4,Y qG){S aV dw;
dg(a7,hG;A(a2){gM,cu);T;}az aR a4,bO[p],dS[p];A(cp){K ad=bI?(qG?a9*3.0:a9)bD;e(k,2){cn(aR,a7);dV bO[aR[G]]=G;C H=k?-1:1;ay aK el[k?J-1-B:B],Q=k?J+1:0,M=bO[F];aD(g,(k?cM[F]:c8[F]))Q=k?i(Q,bO[g]):j(Q,bO[g]);A(k?(M>Q):(M<Q)){C N=Q,f=k?j(1,aY):bH aO);K b2 es;
S cf=0,cD=0 bc c=M+H;k?(c>=f):(c<=f);c+=H){C g=aR[c];cf+=ap[g];cD+=b1[g];A(k?(c<=Q):(c>=Q)){C d=k?aR[c-1]:g,aN=k?g:aR[c+1];S bt=k?(ac*cD-aw*cf):(aw*cf-ac*cD);K bi=ag(d,F,Z)+ag(F,aN,Z)-ag(d,aN,Z)-ad*bt;A(bi>b2){b2=bi;N=c;}}}aG(C G=M;G!=N;G+=H){aR[G]=aR[G+H];
bO[aR[G]]=G;}aR[N]=F;bO[F]=N;}}dg(aR,hG;A(a2){A(D>a6&&bI)k5(aR);lB(aC,aR,cu)dv g4>0){eg(dS,dS+J,-1);cB(G,1,J)A(!em[a7[G]][a7[ew])dS[a7[G]]=a7[ew;o1 hg{Z,dS};A(jA(aR,m,q6,&hg,g4,n))lB(aC,aR,cu);}}be S mN(fp,w aH&fY,K Z,C cu bU,cP*ra fr,cP*rb fr){A(fO)T-1;
aH jz y lc(fY,Z,bG jz,n,-1,-1,ra,rb))T-1;S W=0;cV+1<J dG W+=bg[jz aW[jz[c5];az a7 a4;kx;ay a7[c5=jz[B];A(ao){lZ(a7);gM,cu);A(dm>0.7){gF(a7+1,a7+J+1);lZ(a7);gM,cu+100);cj oZ(aC,a7,Z,n,cu,40,b);T W;aq pm(fp,w d5&ho,dY n,C cu,K fi){A(fO)T;az a7 a4;kx;bF 1;fv W:ho){
aH H;C h=M>1?a7[M-1]:-1;A(l(W)<=1||!lc(W,Z,fi,H,n,h,-1))H=W;aD(F,H)a7[M++]=F q M==J+1)oZ(aC,a7,Z,n,cu,(!gD||!cp)?32:0,m);aq pE(fp,dY n,w cP&bh,w cP&d8){Y nX=(l(bh)>=J&&l(d8)>=J);ah Y df[p];C hx=0;ay{df[B]=((b1[B]*ke+ap[B]*iU)*a9<0.02);hx+=df[B];}cP oI=bh,na=d8;
r k6=bC d5 gt,K ad,C cu,K fi,Y qx=b){A(!nX||gt bA<2||fO)T;az i8[p];S c6[32],bp[32],bo[32],cD[32];K gz[32],hs[32],eC[32],h5[32]bc cR=0;cR<4 cz cR){C bX=l(gt);A(bX<2||bX>32)ab;e(D,bX){c6[D]=bp[D]=0;aD(F,gt[D]){i8[F]=D;c6[D]+=ac;bp[D]+=aw;}}bo[0]=cD[bX-1]=0;
cB(D,1,bX)bo[D]=bo[D-1]+c6[D-1];eA(D,bX-2,0)cD[D]=cD[D+1]+bp[D+1];Y jf=(cR==0&&hx>0&&hx<J/2);d5 p6(bX);C cF=0;ba{e(D,bX)gz[D]=hs[D]=eC[D]=h5[D]es;gU A(O!=F&&(!jf||!df[O])){C D=i8[O];K hC=ag(O,F,Z)+oI[O],km=ag(F,O,Z)+na[O];A(hC>gz[D]){hs[D]=gz[D];gz[D]=hC cW hC>hs[D])hs[D]=hC;
A(km>eC[D]){h5[D]=eC[D];eC[D]=km cW km>h5[D])h5[D]=km;}C aS=i8[F];K b2 es;e(D,bX)A(gz[D]>-1e29){S rH=c6[D]-(i8[F]==D?ac:0),X=bp[D]-(i8[F]==D?aw:0);K qd=(qx&&hs[D]>-1e29)?(0.5*(gz[D]+hs[D]+eC[D]+h5[D])):(gz[D]+eC[D]);K bi=qd-ad*a9*(aw*(bo[D]+(rH>>1))+ac*(cD[D]+(X>>1)));
A(bi>b2){b2=bi;aS=D;}}cF+=(aS!=i8[F]);p6[aS]fN}gt aE aG(r&W:p6)A(!W c4)gt.z(ci(W))y cF)ar A(gt bA>=2)hI gt,Z,n,cu,fi);};d5 a1;cV<J;){C V=B+1;bM(V<J&&ap[bj aW*b1[bj cK==ap[bj cK*b1[bj aW)++V;a1 .an(bj+B,bj+V);B=V q a1 bA>=2&&a1 bA<=32){hI a1,Z,n,31,0.0);A(a1 bA<=16){
A(nX bs C H=J+1;cP Q(H*H,0.0),hi,hj;aH f;ay{Q[B*H+B]=1e18;e(V,J)A(B!=V)Q[V*H+B]=-ag(B,V,Z);}Q[J*H+J]=1e18;A(jK(H,H,Q,f,n,&hi,&hj))ay{oI[iL bh[B]+hj aP;na[iL d8[B]+hi aP;}}k6(a1,d2 30,bG b);k6(a1,d2 130,bG m);}}aG(C b3:{2,3,4,6,8,12,16})A(b3*3<=J bs d5 c9;
e(B,b3)c9 .an(bj+B*J/b3,bj+(B+1)*J/b3);hI c9,Z,n,32+b3,0.25);A(b3<=3 b4)hI c9,Z,n,160+b3,1.8);A((b3==2&&ix<cA(0.75))||(b3>=3&&b3<=8)){k6(c9,d2 140+b3,0.35,b);A(b3<=6)k6(c9,2.2,150+b3,0.6,b)q b3==8)aG(C aB=0;aB<3 cz aB){K de=(aB==0?0.005:(aB==1?0.02:0.06))*a6;
d5 gK;cV<J;){aH W;S nV=0,nW=0,ip=0;bM(B<J)aK bj[B];S gJ=ac*nW-aw*nV y W c4&&ip+gJ>de)ab;ip+=gJ;nV+=ac;nW+=aw;W fN++B;}gK.z(ci(W))q gK bA>=2&&gK bA<=40)hI gK,Z,n,170+aB,0.4);}}aq re(fp,K&Z bU){aH fY(J);iota(dO(fY),0);cP bh,d8,kc,kd;S gp=mN(aC,fY,Z,20,n,&bh,&d8);
A(gp>=0&&Z*(f0+gp)<0.94 bs K t=Z,s=i(Z*25.0,cL(gp));bn bx=aM?cd:-1.0L;cV<(ao?7:4)&&s>t*(ao?1.015:1.05)b4 dG{K Q=iG;S W=mN(aC,fY,Q,29,n,&kc,&kd);A(W<0)ab;(Q*gc)<1.0?t:s)=Q iN cd>bx){bx=cd;bh=kc;d8=kd;}}Z=iG;A(ao b4&&mN(aC,fY,Z,29,n,&kc,&kd)>=0){bh=ci(kc);d8=ci(kd);
aL ao&&d0 J>=20)pE(aC,Z,n,bh,d8)y ao bs r iW=bC w d5&ho,C jm){A(ho bA<2||fO)T;bF 1,bN=0;fv W:ho){C H=l(W),s=M+H-1;bN=j(bN,H);aD(F,W)A(aY>s||aO<M)T;M=s+1 q M!=J+1||bN<4)T;hI ho,Z,n,jm,bI?0.25 bD);A(d0 bN>=24 bs d5 a1;Y aZ=b;fv W:ho){C H=l(W);Y mc=(H>=24);A(mc&&cp){
ae k{};aD(F,W)k.fz(cc[F]dH;aD(F,W)A(k fM){mc=b;ab;aL!mc){a1 .z(W);a0;}aZ=m;r E=W;dl(E cI,E cI+H,iS);a1 .an(E fQ,E fQ+H/2);a1 .an(E fQ+H/2,E.gQ q aZ)hI a1,Z,n,jm+2,0.35);}};C nY=0 y gD){az fC a4,fD a4;dh(fC eL(C)fK;dh(fD eL(C)fK;ay{++fC[a8 aW;++fD[a3 aW;}dV{
fC[G]+=fC[cX;fD[G]+=fD[cX;}d5 jI;C ek=0;dV A(fC[G]==G&&fD[G]==G){aH N;ay A(a8[B]>ek&&a3[B]<=G)N.z(B);jI.z(ci(N));ek=G q jI bA>=2&&jI bA<=40){nY=l(jI);iW(jI,50);aL cp bs C Q=*max_element(g3,g3+J);A(Q>=1&&Q<=30&&Q+1!=nY){d5 fh(Q+1);ay fh[g3 aW.z(B);iW(fh,56);
aL d0 J>=20&&j6<=J&&gD&&!cq b4)pE(aC,Z,gf(n,0.22),bh,d8);}}Y jy(bd h7,bd hz,K Z);be bV rf(fp,K Z,Y cR,e0&aF){az a7 a4,fb a4;K n=du*0.56,f2<=64?i(0.95,dL*0.25):i(1.32,dL*0.34));Y qt=(!ao&&(cR||(d0 f2<=64)))||(ao&&cR&&bI);A(qt bs K cm=aM?cL(dT):Z,mj=0.02 nJ;
Y kj=b;C qk=j(512,96000000/j(1,J*36));r f5=bC K fB,K ad,C le,Y hq,C qv,K pw,C qe,Y fd,C*p9 fr){A(fO v Y F=b;K nr=0.0 y nU(fB,2.0e-6,ad,i(le,qk),hq,a7,aV,n,&F,pw,qe,fd,&nr)v mj=j(0.008,nr)ck>a6&&bI){k5(a7)dw;dg(a7,hG;}gM,qv);kj=F;A(p9)cn(p9,a7);bE};A(f2<=64){
C gv=cy(450000/j(1,J*j(8,f2)),220,900);K mm=(cR&&bI)?0.5 bD,mr=bI?a9 bD;C j8=cR?2:0;r kF=bC K E){T cR?E bD;};Y f4=f5(kF(cm),mr,gv,m,70,mm,cR?1:0,b,fb);K gn=mj l0;C fc=gv y kj bs fc=cy((C)(gv*((n-at())*0.45/gn)),gv+120,f2<=40?18000:4000);
f4=f5(kF(cm),mr,fc,m,71,mm,j8,b,fb)||f4 l0 q f4&&kj&&dB bs K kG=cL(W);Y qH=(a6==fE);cV<(cR?3:1)b4 dG{A(!f5(kF(kG),a9,j(3000,fc),qH,73+B,bG 0,b)||!kj||D>a6)ab y cR){hZ=m;ar K ca=cL(W);A(eY(ca-kG)<=kG*1e-7){hZ=m;ar kG=ca;aL!hZ bs C lf=cy((C)(gv*((n-at())*0.85/gn)),220,i(fc,2400));
A(f5(kF(cm),mr,lf,m,72,mm,j8,m)&&f4)jy(fb,a7,cm);A(d0 cR bs f5(cm,a9*3.0,i(1100,gv*2),m,76,d2 2,b)iN ec>=cA(0.96)b4)f5(cm,a9*10.0,i(900,gv*2),m,77,d2 2,b);}cj{C gu=ao?180:(cq?320:(f2<=120?640:380));K rh=mU>cA(0.95)?5.0:(mU>cA(0.85)?2.0:1.0);
K jr=bI?(cq?a9*rh:a9)bD,pv=bI?(cq?0.0:0.75)bD;bn ce=aM?cd:-1.0L;Y f4=f5(cm,jr,gu,m,70,pv,cq?0:1,b,fb);K gn=mj;S qO=D;Y qN=f4&&ce>0.0L&&(ao?(D>a6||e8(aV)<ce*0.992L):(!cq&&dB&&e8(aV)<ce*0.975L))l0 y qN bs K f=n-at();C nv=(C)(gu*(f*0.45/gn)),id=(C)(gu*(f*0.80/gn)),fc=gu,j8=cq?0:2;
K p5=cq?((!f4||qO>a6)?jr*1.8:j(a9,jr*0.65)):jr,p4=bI?(cq?0.0:1.0)bD;A(nv>=gu+60||(cq&&id>=220)){fc=cy(nv,i(id,cq?220:gu+60),i(id,cq?1400:2200));f4=f5(cm,p5,fc,m,71,p4,j8,b,fb)||f4 l0;}K gE=n-at();A(gE>=gn*0.40){C lf=cy((C)(gu*(gE*0.85/gn)),180,i(fc,cq?1100:1600));
A(f5(cm,p5,lf,m,72,p4,j8,m)&&f4)jy(fb,a7,cm)q d0!cq&&aM&&ec>=cA(0.96)b4)f5(cm,a9*3.5,i(1000,fc),m,76,d2 2,b)dv aC c4){gg H;H.X[0]=H.X[J+1]=J;ay H.X[c5=el[B];dg(H.X cI,kt,H.a2);aC.z(ci(H));}m0(aC)y aM){pH(m,du*0.52,0.15));li();A(cp)nk(du*0.56,0.12));K fk=du*0.62,0.22)bc c=0;
c<3 dp<fk;++c){C Q=c==0?4:(c==1?2:5);A(jA(a7,c<2,nw,&Q,128,fk))gM,80+c);}m0(aC)bc f=0;!aM dp<dL*0.90;++f){C ov=i(f,l(aC)-1);ge P;P.cE(aC[ov].X cI)y aC[ov].a2)oo(P,du*0.94,0.6),aF);bu{rm(P,du*0.90,0.45),aF);eH&&fI(P.X))ab;
A(f>=2&&!aM)oo(P,du*0.94,0.6),aF)q f>=6&&!aM dp<dL*0.88&&jA(a7,m,q9,&aF,32,du*0.90,0.08))){gM,85+f);m0(aC)dv aM&&d0 ec>=cA(0.988)){K b2=bG hl=hm(dT,lY,0);fv aa:aC)A(!aa.fF&&aa.a2&&aa.D>ec){K nl=(aa.D-ec)*a9,hk=hm(aa.W,aa.h,0)-hl;A(nl>1e-4&&hk>0.0)b2=j(b2,hk/nl);
}ei=cy(b2-d2 bG 40.0);A(ec>=cA(0.995))ei=j(ei,3.0);}b5 jy(bd h7,bd hz,K Z){az g2 a4,mZ[p][2],fn[p][2],a7 a4;ah S c9[p][2],di[p][2],aS[p][2];ah h0 pB[p][2],b8[p];C Q=0,k=0;g2[0]=0;aA oR=0,oS=0,hd=0,oh=0;dV{oR^=ko[h7[G]];oS^=ko[hz[G]];hd+=n2[h7[G]];oh+=n2[hz[G]];
A(oR==oS&&hd==oh)g2[++Q]=G q Q<2 v S oO=i4;e(B,Q){C t=g2[B]+1,s=g2[c5;jT A(h7[G]!=hz[G]){++k;ar e(D,2){bd c=D?hz:h7;S d=oO,aa=0,W=0,h=0;jT aK c[G];aa+=aw*d+i5[F]*ac;d+=ac;A(G<s){W+=bg[F][c[ew];h+=by[F][c[ew];}}c9[eJ=W;di[eJ=h;aS[eJ=aa;mZ[eJ=c[t];fn[eJ=c[s];
}jT oO+=ap[h7[G]]q k<2 v kx;iQ bn bx=aM?cd:-1.0L;r mI=bC K ad,S&bl,Y&eD)->Y{r j3=bb B,C D){T Z*c9[eJ hF di[eJ-ad*aS[eJ;};K av[2]={j3(0,0),j3(0,1)};cB(B,1,Q){K b6[2];e(D,2){K iZ=av[0]+ag(fn[B-1][0],mZ[eJ,Z),ia=av[1]+ag(fn[B-1][1],mZ[eJ,Z);pB[eJ=ia>iZ;b6[D]=j(iZ,ia)+j3(B,D);
}av[0]=b6[0];av[1]=b6[1];}C D=av[1]>av[0],e2=0;eA(B,Q-1,0){b8[B]=(h0)D;e2|=1<<D;A(B)D=pB[eJ q e2!=3){bl=0;eD=b;T b;}e(B,Q)hv(a7+g2[B]+1,(b8[B]?hz:h7)+g2[B]+1,fx(C)*(g2[c5-g2 aP);S W,h dw;dg(a7,W,h,bl,a2);eD=a2&&bl<=a6;A(eD){kf(a7,W,h,bl);bn M=e8(W,h,bl)dJ>bx){
bx=M;cg}}T a2;};S bl=0;Y eD=b;A(mI(a9,bl,eD)&&!eD&&bl>a6){K t=a9,s=a9*2.5 bc H=0;H<10&&!eD;++H){mI(s,bl,eD)y eD){t=s;s*=3.0;aL eD)e(H,6){K h3=iG;mI(h3,bl,eD);(eD?s:t)=h3;}ga aq rg(fp,K Z,Y cR,e0&aF){A(cR)hb(aM?cL(dT):Z);C d7=(!aC c4&&aC[0].fF)?aC[0].cu:0;
bk<j5>gG;A(aM)gG.z(nP);fv aa:aC){A(!aa.fF&&aM)a0 dw=m;fv H:gG){C k=0;dV k+=(H[G]!=aa.c3);A(k<j(4,J/10)){a2=b;ab;aL a2){gG.z(aa.X);A(gG bA>=4)ab;aL gG c4)gG.z(aC[0].X);bk<pair<bn,j5>>bq;r k7=bC w bR){A(al>a6)T;K E=cL(dW);fv h:bq)jy(P.X,h.d3 cI,E);bn bP=e8(gO);
C h3=j(6,J/15),fC=-1,bz=J+1,fJ=-1;e(B,l(bq)){C k=0;dV k+=(bq[dC[G]!=bm]);A(k<bz){bz=k;fC=B q fJ<0||bq[B].dQ<bq[fJ].dQ)fJ=B;}r e2=bC){j5 d;cn(d cI,P.X);T make_pair(bP,d);};A(bz<h3){A(fC>=0&&bP>bq[fC].dQ+1e-12L)bq[fC]=e2()cW l(bq)<6)bq.z(e2());
bu A(fJ>=0&&bP>bq[fJ].dQ+1e-12L)bq[fJ]=e2();};K n=du*0.54,0.24);cV<l(gG)b4 dG{K H=gf(n,B?0.045:0.12);ge P;P.cE(gG[B]cI);eH){hc(P,b,at()+(H-at())*0.55,b);is(P,b,H,aF,b);k7(P);aL aM&&cR)hb(cL(dT));Y lT=((d7>=20&&d7<60)||(d7>=120&&d7<180))&&ao&&!d0 dm<=0.70;
Y mR=(fE>=cA(0.997))||(i3>J/2)iN((!lT&&!ee&&!mR)||dm>0.65)dp<dL*0.72){Y aJ=(dm>0.65);K F=aJ?i(0.56,(dL-at())*0.34):i(0.42,(dL-at())*0.28);A(F>0.04){ge P;P.cE(dZ);mP(P,at()+F,aF,aJ?0.65:0.55,aJ?0.15:0.30);A(al>a6&&al<=cA(1.04)){k5(P.X);P.mJ();}eH dp<dL-0.05){
hc(P,b,du-0.04,0.08),b);k7(P)q cR)hb(cL(dT));}}K ok=(lT||mR)?0.06:(ee?0.16:0.22),cG=(lT||mR)?0.12:(ee?0.28:0.45);n=dL-0.01;ge a5;a5 .cE(aM?dZ:aC[0].X cI);S fh=dT;bn kb=cd;C a1=0,ha=0;K m6[]={0.30,0.70,1.35};C iV[]={0,3,7};bM(iM{++ha;K g9=n-at();A(g9<0.012)ab;
K H=i(0.24,g9),iw=at()+H;A(a1>=2&&ha%3==2&&bq bA>=2){aH W;e(B,l(bq))A(!aM||bq[B].dQ>=cd*0.985L)W.z(B);A(W bA>=2)a5 .cE(bq[W[as(l(W))]].d3 cI);bu A(aM)a5 .cE(dZ)cW aM)a5 .cE(dZ);C G=(ha-1)%3,bO=iV[G]+(a1>=3?i(10,a1):0);A(bO>0&&ha>1)rd(a5,aF,i(bO,j(4,i(20,J/8))));
K go=(a1>=3&&ha%3==0)?j(cG,0.42):cG;bn fk=cd;A(go>0.04)mP(a5,at()+H*go,aF,m6[G],0.25);Y ol=aM&&cd>fk+1e-12L;fk=cd;A(a5 .eT>a6&&a5 .eT<=cA(1.04)){k5(a5 .X);a5 .mJ()q a5 .eT<=a6 dp<iw){hc(a5,b,at()+(iw-at())*0.50,a1>=2||ha==1);is(a5,b,iw,aF,m);k7(a5)cW aM dp<iw){
a5 .cE(dZ);is(a5,b,iw,aF,m);k7(a5);}Y hC=aM&&cd>fk+1e-12L;A(ol||(go>=0.12&&hC&&bO>0))cG=i(0.65,cG*1.25+0.06);bu A(go>0.04)cG=j(ok,cG*0.78);A(hC&&!ol&&!bO)cG=j(ok,cG*0.88)iN cd>kb+1e-12L){kb=cd;a1=0;A(cR&&llabs(dT-fh)>j(2000LL,(f0+fh)/50)){fh=dT;hb(cL(dT));
cj{++a1;A(aM bs a5 .cE(dZ);hc(a5,b,gf(n,0.05),a1%2==0);is(a5,b,gf(n,0.06),aF,m);A(cd>kb+1e-12L){kb=cd;a1=0;aL a1>=8)a1=0;}}az a7 a4;A(ao&&aM){cn(a7,dZ);lZ(a7);fI(a7)q aM){S aV dw y dg(dZ,hG){aM=b;fv aa:aC)A(fI(aa.X cI))ar}}}C main(){using namespace ru;o4=lp::now();
ah qa eV;J=(C)ep;A(J<=0)T 0;i4=ep;a6=ep;hN=(J+63)>>6;a9=1.0/a6;ay{o6[B]=eV.mo();ap[B]=ep;b1[B]=ep;i5[B]=ep;f0+=o6[B];lo+=b1[B]*i4+i5[B]*ap[B];ke+=ap[B];iU+=b1[B];}lt=f0+100000LL*(J-1);ay e(V,J)bg[eN=eV.mo();ay e(V,J)by[eN=(cS)eV.mo();j6=(C)ep;mC.fl(j6);e(B,j6)aK(C)ep-1,O=(C)ep-1;
mC[B]={F,O};cM[jS;c8[O]fN}ay{mA[B]=a8[B]=(C)ep;mB[B]=a3[B]=(C)ep q J==1){C M[3]={1,0,1};hY(M);T 0 q J==2){C ej[4]={2,0,1,2},c1[4]={2,1,0,2};fI(ej);fI(c1);hY(aM?dZ:ej);T 0;}e0 aF(0x2291A20261217ULL^(aA)(J*1000003+j6)^(aA)a6);ay{ko[B]=aF.kg();n2[B]=aF.kg();
}iota(bj,bj+J,0);dl(bj,bj+J,iS);S mL=0;{S hg=i4,oY=i4;ix=0;ay aK bj[B],O=bj[J-1-B];gW=B;ix+=aw*hg+i5[F]*ac;hg+=ac;mL+=gX*oY+i5[O]*ft;oY+=ft;}}bI=((mL-ix)*a9>0.002)||(mL>a6);pH(b,i(dL*0.08,0.25));li();S oq=0;ay oq+=a3[B]-a8[B]+1;fZ=(C)(oq/J);me=(fZ<=j(12,J/5));
f2=0;dV{C D=0;ay A(a8[B]<=G&&a3[B]>=G)++D;f2=j(f2,D);}gD=m;cV<J&&gD dG A(mA[B]>1||mB[B]<J)gD=b;ao=!cp&&gD;K ox=1.0/j(d2(K)(f0+50000LL*(J-1)));{K of=0,og=0,oi=0,f3=1e30,bN es;C cQ=0,ji=J>200?2:1;cV<J;B+=ji)aG(C V=B+1;V<J;V+=ji){K E=ag(B,V,ox),N=ag(V,B,ox);
of+=E+N;og+=E*E+N*N;oi+=eY(E-N);f3=i({f3,E,N});bN=j({bN,E,N});cQ+=2 q cQ){K Q=of/cQ,je=sqrt(j(bG og/cQ-Q*Q));kn=je>1e-12?je:(bN-f3);dm=je>1e-12?cy(1.0-(oi/(cQ/2))/(1.5*je),bG 1.0)bD;}}Y ff=(kn>1e-12)y ff){cV<J&&!ff dG e(V,J)A(B!=V&&(bg[eN||by[eN)){ff=m;ab;
aL J<=18||f2<=14){rv(qE,i(dL*0.50,1.5))iN hZ){hY(dZ);T 0;aL cp)nk(du*0.20,0.35));bu ay gq[B]=hR[B];bk<gg>aC;C a7 a4;K n=du*0.22,0.30);hv(gh,cp?el cI:bj,fx(C)*J);S aS=1LL<<62;e(B,6)A((B<4||cp)&&(B<2||iM&&jA(a7,!(B&1),nw,&B,B<2?0:64,n)){gM,B+1)y aC c4&&aC.back().D<aS){
aS=aC.back().D;hv(gh,a7+1,fx(C)*J);aL!ao&&bI)nd();A(ff)qn();S gC=0;ay{kX Q=0;e(V,J)A(!em[eN)Q=j(Q,bg[eN);gC+=Q;}K Z=cL(gC);A(ff){hb(Z);K qq[]={bG 0.25,d2 4.0,16.0};cV<(bI?5:2)dp<dL*0.22 dG{o2 D{Z,qq[B]};A(jA(a7,m,q8,&D,32,dL*0.25))gM,10+B);aL!ff&&aM&&ec<=fE){
hY(dZ);T 0;}n=du*0.30,0.50);A(ff b4)re(aC,Z,n);rf(aC,Z,ff,aF)iN hZ){hY(dZ);T 0;}rg(aC,Z,ff,aF);hY(aM?dZ:aC[0].X cI);T 0;}
