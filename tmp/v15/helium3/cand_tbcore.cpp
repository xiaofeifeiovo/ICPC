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
#define bV __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define bV __attribute__((noinline))
#else
#define bV
#endif
#define A if
#define C int
#define J double
#define V return
#define i false
#define X bool
#define m true
#define h min
#define aB for
#define k max
#define w const
#define r auto
#define bn else
#define bM void
#define z push_back
#define ap static
#define aK break
#define f8 continue
#define dc inline
#define px data
#define nS clear
#define eZ sizeof
#define iQ long
#define bt vector
#define df second
#define b7 emplace_back
#define q0 size
#define bN while
#define bX swap
#define nU begin
#define pz empty
#define cb first
#define fB reserve
#define q1 move
#define dn memset
#define dT clamp
#define e6 fabs
#define dQ memcpy
#define dS struct
#define e8 sort
#define fH int16_t
#define fq fill
#define gZ __builtin_popcountll
#define gS resize
#define gT reverse
#define il nth_element
#define ia uint8_t
#define kF __builtin_ctz
#define kG __builtin_ctzll
#define kS constexpr
#define d(i,n) for(int i=0;i<(n);++i)
#define aO(i,a,b) for(int i=(a);i<=(b);++i)
#define aA(i,v) for(int i:v)
#define e2(i,n) for(int i=1;i<=(n);++i)
#define br(i,a,b) for(int i=(a);i<(b);++i)
#define d0(v) v.begin(),v.end()
#define eH(i,a,b) for(int i=(a);i>=(b);--i)
#define bL &&b4()<l
#define ar b5,cK,ay
#define du &&b4()
#define ex Y,a3,bo
#define cQ C D,C M
#define aS Z,j,E
#define al }bV bM
#define q )V i;
#define eO V i;
#define bS d(B,H)
#define dW b=dN(P.ea);
#define ag ao[F]
#define cp aB(C B=0;B
#define aU P.db
#define ax b1[F]
#define a8 [p+2]
#define bZ T[G]
#define bJ d(F,H)
#define iF P.T[G
#define aI a7[F]
#define bE .px()
#define aV .nS();
#define aM aC[F]
#define fX ;Y;Y&=Y-1)
#define bk }bV X
#define cq std::q1
#define ew aB(C f=0;f<
#define bK aE.py(
#define fy d(c,hY)aB(aF
#define aP {C F=
#define ku w C*T=P.T,*bH=P.bH;X fg=i
#define ad T[D]
#define aq aE.nT
#define ba }bn A(
#define dD e2(G,H)
#define eN A(aU<=a0
#define aj [p+1]
#define dE ;}dc bM
#define bQ ;}dc
#define dC T[D-1]
#define gb S Z,S j,S E
#define ev aO(G,D,M)
#define bR .c[c]
#define hL P.ea,P.de,aU
#define kt E,ex);S ar;jZ(P,ex,ar)
#define aL }}A(
#define n ;}A(
#define dt [D-1]
#define hN S b5,S cK,S ay
#define as ap C
#define bF .q0()
#define c3 [&](C
#define ky J l,e5&aE,X cX){X fg=i
#define dZ T[M+1]
#define g1 bt<go>&aG
#define f0 {C N=bH
#define bA T[M]
#define bB g7&P
#define kz bW,b6))V m;A(b6
#define nE S aS;X a4;dm(aZ,aS,a4);A(!a4
#define f1 D,M,ar)
#define cs eZ(C)*
#define f2 eb.q2()
#define nF F]bR;Q;Q&=Q-1){C O=gp(c,Q)
#define l0 aB(C D=1;D<H bL;++D)
#define eQ bK 1,H
#define nG (fM&&aq(100)<72&&(cx[F]||c1
#define l1 *(H+2))
#define da B].df
#define ct bH[c]
#define nH aO(F,0,H)aO(O,0,H)
#define l2 ag*b1[O]-ao[O]*ax
#define ah [B]]
#define ak V m;
#define nB {A(E<1||E>H||(E>=D&&E<=M)
#define dv .e3(F);
#define dw d(B,G)
#define dF M-D+1
#define bl fg=m
#define iG aA(O,e7[F])
#define dG E<=a0
#define gc lG(aG,a9
#define gd ,Z,j);fA
#define bc 0.0)
#define bm iQ J
#define fY =nullptr
#define hM C ex;q8(D
#define cr P.bZ
#define g0 cL.nU()
#define nC S&Z,S&j,S&G){w C*T=K.T
#define cT ,hY)
#define cH .pz()
#define dx q4(P);
#define ez dN(fh)
#define dX J b,J
#define kx a9[0]=a9[H+1]=H
#define dY f9(dO
#define nD aA(O,(cg?c0[F]:cA[F]))
#define c2 B+1]
#define fZ .z(F);
#define nA ((!aq(2)&&cx[F])||!c1
#define kv S&cl,S&ja,S&c9
#define kw ;A(nV(P,ar,b)&&
#define bb ;aB(C
#define cR G-1]
#define fz |=1ULL<<
#define ey D][M]
#define cS }}bn
#define jO sqrt(t*s)
#define eP =-1e30
#define l9 aA(c,c0[T[G]])
#define lA qA(P,D,M,fi,b
#define aW [B])
#define dK a[1]
#define eU B][E]
#define g3 b4()>=l
#define nJ T[E+1],T[E],T[E+1]
#define g4 aB(w r&
#define g5 end())
#define bG [&](
#define f3 ;using
#define nK =-c;g9=k(g9,e6(c))
#define nL ;bN(E>='0'&&E<='9'){
#define bd aK;}
#define dy .q3();
#define fa .e1(F)
#define f4 B][W]
#define eV iR[G]
#define cw K.af
#define dL ;X a4
#define at 0.0,
#define f5 F][O]
#define nM dn(fi+D,0,eZ(char)*
#define iJ P.q6(ex)
#define nN cV[F].fC(cE[O]cT)
#define c4 [W]]
#define dH P.ea
#define jR T+D,T+M+1
#define v ;A(!
#define dI bL;++
#define dJ D,M)
#define eR ;A(aQ
#define jS aO(B,0,H)
#define l4 K.Z,K.j,K.E
#define l5 .g8(cE[F]cT;
#define l6 cE[F].e1(O)
#define cU ;}bn
#define eS a[0]
#define eT K.aw
#define cu {C D
#define ge E=hZ()
#define gf -2.0e-6*
#define l7 aB(C W=0;W<h(
#define l8 P.lH(ex,ar);
#define y ){A(
#define cv ;A(E
#define pi &&cW<s)?cW:((t>0.0&&s<1e8)?jO:cW
#define nI aE.jY()*k(1e-4,hd*
#define jT ].fC(dV cT
#define iH B]=0.5*(
#define iI .e1(c)&&
#define bU C N=
#define g2 ao[O]
#define jP F].z(O)
#define bT w C*
#define jQ aO(G,t,s)
#define hO ,X aH,J
#define l3 ,0,eZ(au)l1
#define pe (eT[E]-eT[M]);fA(dC,dZ,dC,ad gd
#define pf k(0LL,a6(F,x)-b0[F])+k(0LL,a6
#define pg eS>dK){bX(eS,dK);bX(az[0],az[1
#define ph aA(O,(cg?c0[bC]:cA[bC]))--b5[O
#define eW a[2]
#define iN d(B,aN)
#define be h(H,
#define bf P.T[
#define cI 0.0;
#define cJ 1.0,
#define dz G+1]
#define gh d(O,H)
#define ps ;J an;S dl;C cB;A(qF(N,an,dl,cB)
#define gi ed*0.5
#define gj fB(H)
#define gk hb[F]
#define gl b1[O]
#define gm p];ap
#define hV aS,a4)
#define gn ha(cy,
#define iO d(c,hY)
#define jW Z=0,j=0
#define nQ bR fX jb(gp(c,Y))
#define nR ;A(O>an){an=O;
#define pt C he=-1,jc=-1,jd=-1;S cD=0,dp
#define eY cQ,C E
#define dM lF bE
#define pu *expl(-(bm)E/(bm)a0)*expl(-2.0e-6L*(bm
#define iP }V fg;bk
#define pv f bE+f bF,iS);aA(F,f)gy[F]=cN++
#define lD a9[a++]=cr;
#define bu ,J l
#define iL b4()<l)
#define f6 C x=
#define gg (e0+Z
#define c5 bL){
#define fb .nU()
#define pm aV bJ cu=g?c:F,M=g?F:c v eu[ey
#define pn nH A(a4(F,O)){J c=iB(F,O,g9)
#define jU aP hf[B];
#define fc aC[O]
#define fd N+1)
#define hS l-b4()
#define a2 )f8;
#define f7 ;++f)
#define g6 =0;bS
#define fe a7[O]
#define hT hc[f].
#define hU cM[B].
#define po ,kz&&ae>a1*1.15&&aU<bY(0.995)&&
#define nP aT(cr,iF+1],b)
#define pp {eA[cC[da]=P;qE[E++]=cC[da;
#define jV qD,qC,qB
#define pq aB(C j=K.bg;j>=0;j=dg[j].aR)
#define pr &&!aD;++E)aD=ec(D+1,N-1,E)
#define iM 1;bC=m
#define iK (w g7&K
#define nO aA(O,c0[F])A(
#define lB aO(N,K,j)
#define lC >0?log((J)
#define hP (C F,C
#define pj aO(G,M+1,E)A(G-dB<aC[bZ]q
#define pk f0[e4[Y]ah;X aD=i;A(N>D+1)
#define pl ;A(a>=N&&a<D)aD=ec(N,a,D)
#define hQ q7(aG,
#define hR ai.dd(
#define ff ;}aL
#define lE A(ec(t,s,
#define jX aH&&q9()
#define pw (gx>0&&fQ>0)?j5[aq(fQ)]:eQ
#define hW b1[D]
#define hX q5[G]
namespace qy{using namespace std f3 S=iQ iQ f3 aF=unsigned iQ iQ f3 hH=uint32_t f3 jq=int32_t f3 lt=chrono::steady_clock f3 aJ=bt<C>f3 cO=bt<J>f3 cY=bt<pair<C,C>>f3 ef=bt<pair<J,C>>f3 cz=bt<bt<C>>;kS C p=500,qV=8,lu=64 f3 gq=array<C,p+2>;template<class ee>dc C o(w ee&O){
V(C)O bF dE er(ef&O,C G,X K=i){C aR=o(O);A(G<aR)il(O fb,O fb+G,O.g5;A(K)e8(O fb,O fb+h(G,aR));}lt::time_point o9;kS J dO=(J)TIME_LIMIT_SEC;dc J b4(){V chrono::duration<J>(lt::now()-o9).count()bQ J f9(J E,J g){V h(E,b4()+g);}dS qS{ap kS size_t oC=1<<20;char M[oC];
size_t B=0,aR=0;dc char hZ(y B>=aR){aR=fread(M,1,oC,stdin);B=0 v aR)V 0;}V M[B++]bQ S q2(){char ge;bN(E&&E<=' ')ge;S O=0 nL O=O*10+(E-'0');ge;}V O bQ jq mq(){char ge;bN(E&&E<=' ')ge;jq O=0,a6=0;C g=0 nL O=O*10+(E-'0');ge n E=='.'){ge nL A(g<3){a6=a6*10+(E-'0');
++g;}ge;}}bN(g<3){a6*=10;++g;}V O*1000+a6;}};dS e5{aF K[4];explicit e5(aF qw=0x9e3779b97f4a7c15ULL){r fS=[](aF&Y){aF bo=(Y+=0x9e3779b97f4a7c15ULL);bo=(bo^(bo>>30))*0xbf58476d1ce4e5b9ULL;bo=(bo^(bo>>27))*0x94d049bb133111ebULL;V bo^(bo>>31);};d(B,4)K[B]=fS(qw);
}ap dc aF oK(aF Y,C G){V(Y<<G)|(Y>>(64-G))bQ aF hI(){w aF e=oK(K[1]*5,7)*9,f=K[1]<<17;K[2]^=K[0];K[3]^=K[1];K[1]^=K[2];K[0]^=K[3];K[2]^=f;K[3]=oK(K[3],45);V e bQ C nT(C aR){V(C)(((hH)hI()*(aF)aR)>>32)bQ C py(C t,C s){V t+nT(s-t+1)bQ J jY(){
V(hI()>>11)*(1.0/9007199254740992.0)bQ J rR(){J F=jY();V log(F<1e-18?1e-18:F)bQ C ob(C dk){aF Y=hI();hH e=(hH)(((Y>>32)*100)>>32);V(C)(((Y&0xFFFFFFFFULL)*(hH)h(e<25?3:(e<60?12:(e<85?30:dk)),dk))>>32);}};dS au{aF c[qV];dc bM q3(){dn(c,0,eZ(c))dE e3(C B){c[B>>6]fz(B&63)dE gw(C B){
c[B>>6]&=~(1ULL<<(B&63))bQ X e1(C B)w{V(c[B>>6]>>(B&63))&1ULL dE g8(w au&bg,C dr){d(B,dr)c[B]|=bg.c[B]bQ X fC(w au&bg,C dr)w{d(B,dr)A(c[B]&bg.c aW ak eO}dc X pQ(w au&bg,C dr)w{aF D=0;d(B,dr)D|=c[B]&~bg.c[B];V D==0 bQ C se(C dr)w{C E=0;d(B,dr)E+=gZ(c aW;V E;
}};C H,j6,hY;S ho,a0,ls,kh,iW,iT=0,ek=0,e0=0,lw=0;J a1=at fL=cI dc J kT(){V(1.0+fL)*a1;}jq oB aj,bh aj aj;fH bv aj aj;S ao aj,b1 aj,hp aj,lR[p];C mC[p],mD[p],aC[p],a7[p];cY mE;au cE[p],cV[p];X eu[p][p],dP[p],k6 a8;aJ c0[p],cA[p],es,j5;cY n5;C bj[p],hb[p],gy[p],gG[p],hf[p];
J k4[p];X co=i;S jh aj,ji aj;float hB[p][p];aF ks[p],n9[p];J e9=at kq=at hd=cI X d6=i,mg=i,aY=i,gO=i,jp=i,dq=i,am=i,hg=i;C eg=0,en=0,gx=0;C c1[p],cx[p];C e4[p][lu],eE[p][lu];X aQ=i;gq lF;S fh=-1,lg=0,eB=numeric_limits<S>::k();bm cZ=-1.0L;J nn eP;C kQ=0,kP=0,kO=0;
bV bm eG(gb y lw==0)V 100.0L pu)j);A gg<=0)V 0.0L;V 100.0L*((bm)gg)/(bm)lw)pu)j)bQ J hy(gb){S oh=e0+Z;V(oh lC oh):-30.0)-a1*E gf j;bk jA(S mY,S nZ,S ei,S h5,S nY,S ln){bm eo=eG(mY,nZ,ei),fv=eG(h5,nY,ln);A(eo>fv+1e-18L)ak A(eo+1e-18L<fv q A(mY!=h5)V mY>h5;
A(ei!=ln)V ei<ln;V nZ<nY;bk li(gb){V dG&&(!aQ||jA(aS,fh,lg,eB))bQ S bY(J a6){V(S)((bm)a0*(bm)a6)bQ X q9(){V kq>1e-12||hd>1e-9 bQ J dN(S Z){V 1.0/k(cJ(J)gg))bQ J aT hP O,J ga){V ga*bh[f5 gf bv[f5 bQ X oD(gb,S cD,S dp,S aa,X aH){
V aH?(E<aa):(dG&&(aa>a0||jA(aS,cD,dp,aa)))dE ca(C*g,bT K){g[0]=g[H+1]=H;dQ(g+1,K+1,cs H)dE q8(eY,C&Y,C&a3,C&bo){Y=E>M?D:E;a3=E>M?M:D-1;bo=E>M?E:M bQ C gp(C c,aF Q){V(c<<6)|kG(Q)dE kX(bT T,kv){S Y=ho,E=0,jW;dD cu=bZ;E+=hW*Y+hp[D]*ao[D];Y+=ao[D];A(G<H){Z+=bh[D][T[dz];
j+=bv[D][T[dz];}}cl=Z;ja=j;c9=E;bk dm(bT T,kv,X&in){as oP[p],ce[p],P=0;++P;in=m;dD cu=bZ;A(D<0||D>=H||oP[D]==P){in=i;eO}oP[D]=P;ce[D]=G;A(G<mC[D]||G>mD[D])in=i;}aB(r[F,O]:mE)A(ce[F]>=ce[O])in=i;kX(T,cl,ja,c9);V in&&c9<=a0;al pT(bT T,gb y!li(aS))V;S jV dL v dm(T,jV,a4)||!li(jV))V;
aQ=m;ca(dM,T);fh=qD;lg=qC;eB=qB;cZ=eG(jV);nn=hy(jV)dE ki(bT T,gb y E>a0)V v aQ||cZ<=0.0L||hy(aS)>=nn-1e-6)pT(T,aS);bk et(bT T){S aS dL v dm(T,hV q X p0=li(aS);A(p0)pT(T,aS);V p0 bQ X iS(cQ){S x=ao[D]*b1[M],e=ao[M]*hW;A(x!=e)V x<e;V hW!=b1[M]?hW>b1[M]:D<M;
al ll(w cz&e7,X&a4){a4=m;aJ mf(H,0);bJ iG++mf[O];es aV aJ a;a.gj;bJ A(!mf[F])a fZ d(aD,o(a))aP a[aD];es fZ iG A(!--mf[O])a.z(O)n o(es)!=H){a4=i;V;}bJ{cE[F]dy cV[F]dy}aA(F,es)iG{cE[O]dv cE[O]l5}eH(B,H-1,0)aP es[B];iG{cV[F].e3(O);cV[F].g8(cV[O]cT;}}al rN(){
bJ{c0[F]aV cA[F]aV dP[F]=(aM==aI);}dn(k6,0,eZ(X)l1;d6=i;gx=0;bJ{A(dP[F]){++gx;A(aM>=1&&aM<=H)k6[aM]=m;}fy Q=cV[nF v nN{c0[jP;cA[O]fZ d6=m;}}}jp=(gx>0);dq=(gx>=k(8,H/20));j5 aV n5 aV aB(C G=1;G<=H;y k6[G]){++G;f8;}C K=G;bN(G<=H&&!k6[G]){j5 .z(G);++G;}n5 .b7(K,G-1);
}bJ gh eu[f5=(F==O||l6||aM+1>fe||aI+1<fc||(cV[F].e1(O)&&nN);dn(gG,0,cs H);aA(F,es)nO gG[O]<gG[F]+1)gG[O]=gG[F]+1;al lp(){ek=iT;bJ{S lN=0;fy Q=cV[nF;A(hb[O]<gk)lN+=l2;}lR[F]=lN;ek+=lN;}al od(X qp bu){cz e7(H);bJ e7[F]=c0[F]bb h9=0;h9<16&&(h9==0||iL;++h9){X a4=m;
ll(e7,a4)v a4)aK;X bC=i;aA(F,es)iG A(fc<aM+1){fc=aM+iM;}eH(B,H-1,0)aP es[B];iG A(aI>fe-1){aI=fe-iM;}}as q5 a8;d(g,2)gh{f6 H+1,e=0;w au&K=g?cV[O]:cE[O];bT N=g?a7:aC;fy Q=K bR;Q;Q&=Q-1){C G=N[gp(c,Q)];++hX;x=h(x,G);e=k(e,G)n e>=x y!g){C E=0;aO(G,x,e)A(hX){E=k(E,G-1)+hX;
hX=0 n fc<E+1){fc=E+iM;cS{C E=H+1;eH(G,e,x)A(hX){E=h(E,G+1)-hX;hX=0 n fe>E-1){fe=E-iM;}}}}as bz a8 a8;e2(D,H+1)dn(bz[D],0,cs(H+2));bS++bz[aC ah[a7 ah;eH(D,H,1)e2(M,H)bz[ey+=bz[D+1][M]+bz[D][M-1]-bz[D+1][M-1];e2(D,H)aO(M,D,H){
C E=bz[ey cv==dF&&E<H&&(bz[1][M]-bz[1]dt>E||bz[D][H]-bz[M+1][H]>E))d(W,H)A(aC[W]<D||a7[W]>M y aC[W]>=D&&aC[W]<=M){aC[W]=M+iM n a7[W]>=D&&a7[W]<=M){a7[W]=D-iM;}}}X di=i;bJ gh A(F!=O&&aI<=fc&&!cE[O]fa){e7[jP;cE[O]dv cE[O]l5 di=m n!di){S p4=ls;
bJ br(O,F+1,H)p4+=cE[O]fa?ag*gl:(l6?g2*ax:h(ag*gl,g2*ax));S ds=a0-p4;A(ds>=0){bJ br(O,F+1,H)A(!cE[O]fa&&!l6){S g=l2;A(g>ds){e7[O]fZ di=m;ba-g>ds){e7[jP;di=m;aL!di&&(qp||ds<=a0/200)&&ds<a0/5+1){aB(C F=0;F<H dI F){au cm=cE[F];cm dv gh A(F!=O&&!cE[O]fa&&!l6){
au o4=cV[O];o4 .e3(O);S j=0;X bw=i;cp<hY&&!bw;++B)aB(aF Q=cm.c[B];Q&&!bw;Q&=Q-1)cu=gp(B,Q);d(W,hY)aB(aF Y=o4 .c[W]&~cV[D].c[W]&~cE[D].c[W]fX{C M=gp(W,Y);S g=ao[D]*b1[M]-ao[M]*hW;A(g>0&&(j+=g)>ds){bw=m;bd aL bw){e7[O]fZ di=m;}}}}aL di){bC=m;ll(e7,a4)v a4)aK;
bJ e7[F]aV bJ fy Q=cV[nF v nN e7[jP;aL!bC)bd X a4=m;ll(e7,a4);rN();al qh(){as bg[p],e[p];bS{bg[B]=aY?bj[B]:hf[B];e[bg ah=B;}jh[0]=ji[0]g6 aP bg[B];jh[c2=jh[B]+ag;ji[c2=ji[B]+ax;}r a6=c3 F,C G)->S{V ax*jh[G]+ag*(iW-ji[G]);};ap S b0[p];bJ b0[F]=a6(F,dT(e[F],aM-1,aI-1));
bJ{hB[F][F]=0.0f;gh A(F!=O)cu=k(aM,fc-1)-1,M=h(aI,fe-1)-1;S bw;A(aY){S Y=ag+g2,a3=ax+gl;f6 0,aD=H;bN(x<aD){C Q=(x+aD)>>1;A(Y*b1[bg[Q]]<=a3*ao[bg[Q]])aD=Q;bn x=Q+1;}bw=pf(O,x)-b0[O])cU{C hr[5]={e[F],e[O],(e[F]+e[O])>>1,D,M};bw=1LL<<62;aA(x,hr){x=D<=M?dT(x,k(0,D),be M)):dT(x,0,H);
bw=h(bw,pf(O,x)-b0[O]));}}hB[f5=(float)((bw+k(0LL,l2)/2)*a1);}}}dS o5{dS de{C fV,iw;S dj;};bt<bt<de>>Z;aJ fJ,h9,a;explicit o5(C aR):Z(aR),fJ(aR),h9(aR){a.fB(aR);}bM lS hP O,S E){Z[F].z({O,o(Z[O]),E});Z[O].z({F,o(Z[F])-1,0});bk qZ(C K,C f){fq(d0(fJ),-1);a aV fJ[K]=0;
a.z(K);d(aD,o(a))aP a[aD];aB(r&j:Z[F])A(j.dj>0&&fJ[j.fV]<0){fJ[j.fV]=fJ[F]+1;a.z(j.fV);}}V fJ[f]>=0;}bV S o1 hP f,S a6 y F==f||!a6)V a6 bb&B=h9[F];B<o(Z[F]);++B){r&j=Z[F][B];A(j.dj>0&&fJ[j.fV]==fJ[F]+1)A(S N=o1(j.fV,f,h(a6,j.dj))){j.dj-=N;Z[j.fV][j.iw].dj+=N;
V N;}}V 0;}bV S qN(C K,C f){S a6=0;bN(qZ(K,f)){fq(d0(h9),0);bN(S N=o1(K,f,1LL<<60))a6+=N;}V a6;}};bV bM m1(w aJ&b8,aJ&gK,C&cN bu){C G=o(b8)v G)V;A(G==1||b4()>l){r f=b8;e8(f bE,pv;V;}S jw=0,of=0;dw{gK[b8 ah=B;jw+=ao[b8 ah;of+=b1[b8 ah;}aJ fI,mP;{o5 g(G+2);
C gY=G,ee=G+1;S bP=0;dw aP b8[B];S D=ax*jw-ag*of;A(D>0){g.lS(gY,B,D);bP+=D;ba D<0)g.lS(B,ee,-D);nO gK[O]>=0)g.lS(gK[O],B,10000000000000000LL);}S ik=g.qN(gY,ee);A(bP-ik>0)dw(g.fJ[B]>=0?fI:mP).z(b8 aW;}aA(F,b8)gK[F]=-1;A(fI cH||mP cH){r f=b8;e8(f bE,pv;V;}m1(fI,gK,cN,l);
m1(mP,gK,cN,l);al ny(J l){C cN=0;aJ gK(H,-1),fj(H);iota(d0(fj),0);m1(fj,gK,cN,l);bk qH(C re,X cg,w au&pU,bT qm){as lJ[p],fP[p];C gr g6 A(!pU.e1(B)){lJ[B]=qm[B]v lJ aW fP[gr++]=B;}aB(C G=re;cg?(G<=H):(G>=1);G+=cg?1:-1){C dl=-1,an=cg?(H+1):0;d(B,gr)aP fP[B];
A(cg?(aM<=G&&aI<an):(aI>=G&&aM>an)){an=cg?aI:aM;dl=B;aL dl<0||(cg?(an<G):(an>G))q C F=fP[dl];fP[dl]=fP[--gr];nD A(!pU.e1(O)&&!--lJ[O])fP[gr++]=O;}ak}using qr=J(*)(C,C,C,bM*);bV X jB(C*T,X cg,qr qP,bM*hs,C gM=48 bu=1e9){au bD;bD dy as b5[p];bJ b5[F]=(C)(cg?cA[F]bF:c0[F]bF);
T[0]=T[H+1]=H;ef bi;bi.gj;X jg=aY||gO;d(K,H){C G=cg?(K+1):(H-K),cn=-1,rQ=cg?T[cR:T[dz;bi aV bJ A(!bD fa&&!b5[F]&&(cg?aM<=G:aI>=G)){bi.b7(-qP(F,rQ,G,hs),F);A(cn<0||(cg?(aI<a7[cn]||(aI==a7[cn]&&iS(F,cn))):(aM>aC[cn]||(aM==aC[cn]&&iS(cn,F)))))cn=F n cn<0 q C bC=-1;
A(gM>0&&o(bi)>1 y jg){bC=min_element(d0(bi))->df;bD.e3(bC);ph]cU{e8(d0(bi));C nx=0;aB(r[iV,F]:bi){(bM)iV;A(F==cn){bC=F;aK n(nx&3)==0 du>l){gM=0;aK n nx++>=gM)aK;bD dv nD--b5[O];A(qH(G+(cg?1:-1),cg,bD,b5)){bC=F;bd nD++b5[O];bD.gw(F)ff bC<0||(bC==cn&&!jg)){
bC=cn;bD.e3(bC);ph];}bZ=bC;}ak bk jM(C cN,C aX,w cO&di,aJ&k7 bu=1e9,cO*c7 fY,cO*d5 fY y cN<=0||aX<cN q J fK=1e30,bO eP;aB(J Y:di)A(Y<1e16){fK=h(fK,Y);bO=k(bO,Y)n fK>bO q J b9=k(1e-12,bO-fK);kS S lv=10000000000LL,qs=100000000000000LL,oA=1LL<<60;
bt<S>D(cN*aX),F(cN+1,0),O(aX+1,0),cF(aX+1);d(B,o(di))D[B]=(di[B]>=1e16)?qs:(S)llround((di[B]-fK)/b9*lv);aJ N(aX+1,0),pX(aX+1,0);bt<char>bD(aX+1);e2(B,cN){A((B&31)==0 du>l q N[0]=B;C fs=0;fq(d0(cF),oA);fq(d0(bD),0);do{bD[fs]=1;C oz=N[fs],i4=0;S jG=oA,rz=F[oz];
w S*hj=&D[(oz-1)*aX];e2(W,aX)A(!bD[W]){S E=hj[W-1]-rz-O[W]cv<cF[W]){cF[W]=E;pX[W]=fs n cF[W]<jG){jG=cF[W];i4=W;aL!i4 q aO(W,0,aX){A(bD[W]){F[N c4+=jG;O[W]-=jG cU cF[W]-=jG;}fs=i4;}bN(N[fs]);do{C i4=pX[fs];N[fs]=N[i4];fs=i4;}bN(fs);}k7 .assign(cN,-1);
e2(W,aX)A(N[W]>=1&&N[W]<=cN)k7[N[W]-1]=W-1;d(B,cN)A(k7[B]<0||di[B*aX+k7 ah>=1e16 q A(c7){c7->gS(cN);d(B,cN)(*c7)[B]=fK+(J)F[c2/lv*b9 n d5){d5->gS(aX);d(W,aX)(*d5)[W]=(J)O[W+1]/lv*b9;}ak al hh(J b){J eF=k(ek,aQ?eB:ek)*a1;
J ej=(eF>0.65)?h(3.5,0.85*sqrt(1.0+k(fL,eF>0.85?6.0:bc)):((eF>0.10)?0.35:0.02);C rc=h(H-1,40),p2=h(H-1,24);ef cC;cC.gj;cO cL;cL.gj;as eA[p],P=0;J a5=0;C gD=0;d(g,2)bJ{++P;C E=0;cC aV cL aV gh cu=g?O:F,M=g?F:O;A(D==M||eu[ey a2 J c=aT(D,M,b)-ej*hB[ey;
cC.b7(-c,O)v g)cL.z(c)n!g&&!cL cH){C Q=o(cL)/2;il(g0,g0+Q,cL.g5;a5+=*max_element(g0+Q,cL.g5-cL[Q];++gD;}C*qE=g?eE[F]:e4[F];C hG=h(rc,o(cC));A(hG>0){er(cC,hG,m);d(B,hG)pp aL p2>0&&o(cC)>hG&&ej>0.01){aB(r&p3:cC){C O=p3 .df;p3 .cb=-aT(g?O:F,g?F:O,b);}C ii=h(o(cC),hG+p2);
er(cC,ii,m);cp<ii&&E<lu;++B)A(eA[cC[da]!=P)pp}}(g?cx[F]:c1[F])=E n gD>0)hd=a5/gD;}dS g7{C T a8,bH aj;S af a8,aw a8,ip a8,io a8,i8 a8,i7 a8;S ea=0,de=0,db=0;X ix=i;bV bM dd(bT D){ca(T,D);mN();al mN(){af[0]=aw[0]=ip[0]=io[0]=i8[0]=i8[1]=i7[0]=i7[1]=0;kX(T,ea,de,db);
on(1);al on(C t){aO(G,k(1,t),H)cu=bZ;bH[D]=G;S mA=ao[D],k1=hW;ip[G]=ip[cR+mA*aw[cR;io[G]=io[cR+mA*k1;af[G]=af[cR+mA;aw[G]=aw[cR+k1;A(G>1){bU T[cR;i8[G]=i8[cR+bh[D][N]-bh[N][D];i7[G]=i7[cR+bv[D][N]-bv[N][D];}}ix=i dE kW(y ix)on(1);al rM(C t,C s){aB(C G=k(1,t),j=be s);
G<=j;++G)cu=bZ;bH[D]=G;af[G]=af[cR+ao[D];aw[G]=aw[cR+hW;}ix=m dE kC(cQ,S&b5,S&cK,S&ay)w{A(!ix){b5=i8[M]-i8[D];cK=i7[M]-i7[D];ay=2*(ip[M]-ip dt)+(io[M]-io dt)-(aw dt+aw[M])*(af[M]-af dt);V;}b5=cK=0;S c9=0,aX=0,oJ=0,oI=0;ev aP bZ,O=T[D+M-G];c9+=oJ*ax;oJ+=ag;
aX+=oI*gl;oI+=g2;A(G<M){C c=T[dz;b5+=bh[c][F]-bh[F][c];cK+=bv[c][F]-bv[F][c];}}ay=aX-c9 bQ X lo(cQ)w aP ad,O=bA;A(M<aM||M>aI||D<fc||D>fe q aA(c,c0[F])A(ct<=M q aA(c,cA[O])A(ct>=D q ak bk q6(eY)w{A(aY)ak C dB=dF,cd=E-M;ev A(G+cd>a7[bZ]q pj A(dB<=cd){ev l9{
C it=ct;A(it>M&&it<=E q cS{aO(G,M+1,E)aA(c,cA[T[G]]){C it=ct;A(it>=D&&it<=M q}}ak bk kN(cQ)w{A(aY)ak ev{C dR=D+M-G;A(dR<aC[bZ]||dR>a7[bZ]q}ev l9 A(ct<=M q ak bk qg(eY)w{C dB=dF,oQ=E>M?E-dB+1:E;d(f,dB)aP T[M-f];A(oQ+f<aM||oQ+f>aI q}A(E>M){pj ev l9 A(ct<=E q}
bn{br(G,E,D)A(G+dB>a7[bZ]q ev{l9 A(ct<=M q aA(c,cA[T[G]])A(ct>=E&&ct<D q}}V m dE h1(hN,C t,C s){ea+=b5;de+=cK;db+=ay;rM(t,s);al la(cQ,hN){bX(ad,bA);h1(ar,dJ;al lH(eY,hN){C dB=dF,cd=E-M;as ec[gm S jo[p],kb[p];S oS=af[M]-af dt,oW=aw[M]-aw dt,oT=af[E]-af[M],oX=aw[E]-aw[M];
A(dB<=cd){dQ(ec,T+D,cs dB);dQ(jo,af+D,eZ(S)*dB);dQ(kb,aw+D,eZ(S)*dB);rn(jR,cs cd);dQ(T+D+cd,ec,cs dB);d(G,cd){af[D+G]=af[M+1+G]-oS;aw[D+G]=aw[M+1+G]-oW;}d(G,dB){af[D+cd+G]=jo[G]+oT;aw[D+cd+G]=kb[G]+oX;cS{dQ(ec,T+M+1,cs cd);dQ(jo,af+M+1,eZ(S)*cd);dQ(kb,aw+M+1,eZ(S)*cd);
rn(T+D+cd,T+D,cs dB);dQ(T+D,ec,cs cd);eH(G,dB-1,0){af[D+cd+G]=af[D+G]+oT;aw[D+cd+G]=aw[D+G]+oX;}d(G,cd){af[D+G]=jo[G]-oS;aw[D+G]=kb[G]-oW;}}aO(G,D,E)bH[bZ]=G;ea+=b5;de+=cK;db+=ay;ix=m;al ng(cQ,hN){gT(jR);h1(ar,dJ;al qY(eY,hN){gT(jR)cv>M)rotate(jR,T+E+1);bn rotate(T+E,jR);
h1(ar,h(D,E),k(M,E));}};dc bM fA(eY,C g,S&Z,S&j){Z+=bh[ey-bh[E][g];j+=bv[ey-bv[E][g]dE lM iK,cQ,S&Z,S&j,S&E){bT T=K.T;C F=ad,O=bA;E=(g2-ag)*(eT[M-1]-eT[D])+(ax-gl)*(cw[M-1]-cw[D])+g2*ax-ag*gl;Z=j=0;fA(dC,O,dC,F gd(F,dZ,O,dZ,Z,j);A(D+1==M)fA(O,F,F,O,Z,j);bn{
fA(O,T[D+1],F,T[D+1]gd(T[M-1],F,T[M-1],O,Z,j);}}dc bM jZ iK,eY,nC;Z=j=0;G=(cw[E]-cw[M])*(eT[M]-eT dt)-(cw[M]-cw dt)*pe(T[E],ad,bA,dZ gd(bA,nJ,Z,j)dE nc iK,cQ,nC;K.kC(D,M,Z,j,G);fA(dC,bA,dC,ad gd(ad,dZ,bA,dZ,Z,j)dE qM iK,eY,nC;K.kC(D,M,Z,j,G);S Y=cw[M]-cw dt,a3=eT[M]-eT dt cv>M){
G+=(cw[E]-cw[M])*a3-Y*pe(T[E],bA,bA,dZ gd(ad,nJ,Z,j)cU{G+=Y*(eT dt-eT[E-1])-(cw dt-cw[E-1])*a3;fA(T[E-1],bA,T[E-1],T[E]gd(ad,T[E],dC,ad gd(dC,dZ,bA,dZ,Z,j);}}dc bM q4 iK y K.db<=a0)ki(K.T,K.ea,K.de,K.db)bQ X nV iK,gb,J ga){
V K.db+dG&&(e0+K.ea<=0||ga*Z gf j-a1*E>1e-13)&&jA(K.ea+Z,K.de+j,K.db+E,K.ea,K.de,K.db);}ap J mT aj aj,lY aj,lX aj;ap float o3 aj aj;ap X lW=i,nf=i;bV bM qb(dX fk,J g9=at C j7=0 bu=1e9,X fm=i){ap J hF aj,ei aj,gR aj,eD aj,kD aj,kU aj;jS hF[B]=ei[B]=gR[B]=eD[B]=-1e18;
r iB=c3 F,C O,J Q){V(F==H||O==H)?0.0:(b*bh[f5-fk*bv[f5-Q*hB[f5);};r a4=c3 F,C O){V F==H?(O<H&&fc<=1):(O==H?(F<H&&aI>=H):!eu[f5);};pn;hF[F]=k(hF[F],c);eD[O]=k(eD[O],c);}jS{A(hF[B]<-1e17)hF[B]=cI A(eD[B]<-1e17)eD[B]=cI}pn;ei[O]=k(ei[O],c-hF[F]);gR[F]=k(gR[F],c-eD[O]);
}jS{kD[iH hF[B]+(gR[B]<-1e17?0.0:gR aW);kU[iH(ei[B]<-1e17?0.0:ei aW+eD aW n j7==1&&H>=6 c5 lW=i;C K=H+1;cO eI(K*K,1e18),p8(K*K,1e18),hu,hv,lq,lr;aJ e;nH A(a4(F,O))eI[F*K+O]=p8[O*K+F]=-iB(F,O,g9);A(jM(K,K,eI,e,l,&hu,&hv)&&jM(K,K,p8,e,l,&lq,&lr)){X eM=m;d(B,K)A(k({
e6(hu aW,e6(hv aW,e6(lq aW,e6(lr aW})>1e6){eM=i;aK n eM){lW=m;nf=fm;jS{lY[B]=-0.5*(hu[B]+lr aW;lX[B]=-0.5*(hv[B]+lq aW;}}aL j7>0&&lW){X f=(fm!=nf);jS{kD[iH kD[B]+(f?lX[B]:lY aW);kU[iH kU[B]+(f?lY[B]:lX aW);}}nH{J c=iB(F,O,bc-kD[F]-kU[O];mT[f5=c;o3[O][F]=(float)c;
}}ap aJ hk[p],j3[gm au fw[p],gU[gm float hm[p],iU[p];S m0=0;bV X qc(dX fk){C bi=0;cO cL;aJ ac;cL.gj;ac.gj;d(c,H){fw[c]dy gU[c]dy hk[c]aV j3[c]aV hm[c]=iU[c]=0.0f;}d(c,H){X b9=i;d(g,2){cL pm)cL.z(b*bh[ey-fk*bv[ey);}C aR=o(cL);A(aR<12 a2 bU aR/2,a=(4*aR)/5;
il(g0,g0+a,cL.g5;J mK=cL[a],bO=*max_element(g0+a,cL.g5;il(g0,g0+N,g0+a);J og=cL[N],fU=bO-mK;A(fU<=1e-6||fU<=2.1*k(1e-9,mK-og)a2 J ru=mK+0.15*fU;ac pm&&b*bh[ey-fk*bv[ey>=ru)ac.z(F)n!ac cH&&o(ac)<=h(16,aR/5)){au&Q=g?gU[c]:fw[c];aA(F,ac){Q dv(g?j3[F]:hk[F]).z(c);
}(g?iU[c]:hm[c])=(float)(0.95*(bO-og));b9=m;}}bi+=b9;}V bi>=k(8,H/4);al np(){S iu=0,bi=ls;bS jU bi+=ax*iu;iu+=ag;}m0=bi;as ab[p],eC[gm J c6[p],bp[p];C cP g6 jU ab[cP]=eC[cP]=B;c6[cP]=ag;bp[cP]=ax;++cP;bN(cP>=2&&c6[cP-2]*bp[cP-1]>c6[cP-1]*bp[cP-2]){eC[cP-2]=eC[cP-1];
c6[cP-2]+=c6[cP-1];bp[cP-2]+=bp[cP-1];--cP;}}X o2=i;d(f,cP){J rK=bp[f]>0.0?c6[f]/bp[f]:cI aO(B,ab[f],eC[f])jU k4[F]=bp[f]>0.0?rK*ax:(J)ag;A(e6(k4[F]-ag)>1e-6*k(cJ(J)ag))o2=m;}}co=o2&&(bi>ek+k(1LL,a0/30));al lP(){bS{C r6=H+1-a7[B],cN=H+1-aC[B];aC[B]=r6;a7[B]=cN;
bX(cE[B],cV aW;bX(cA[B],c0 aW;bX(ao[B],b1 aW;}bS br(W,B+1,H){bX(bh[f4,bh[W]aW;bX(bv[f4,bv[W]aW;bX(eu[f4,eu[W]aW;bX(hB[f4,hB[W]aW;}gT(bj,bj+H);bS hb[bj ah=B;lp();gT(hf,hf+H)v aY&&am)np();}dS qU{C fT=0,P=0,dk=0;bt<aF>jL;aJ jN,i1;dc C oy(aF G)w{
V(C)(((G^(G>>30))*0xbf58476d1ce4e5b9ULL)&(fT-1));}bM ne(C K){fT=K;jL.assign(fT,0);jN.assign(fT,0);i1 .assign(fT,0);P=1;}bM dd(C dj){C K=1;bN(K<dj)K<<=1;ne(K);dk=0;}bM nS(){++P;dk=0;}bM rW(){r a4=cq(jL);r hD=cq(jN),jw=cq(i1);C rA=fT,r9=P;ne(fT<<1);d(B,rA)A(jw[B]==r9){
bU oy(a4 aW;bN(i1[N]==1)N=(fd&(fT-1);i1[N]=1;jL[N]=a4[B];jN[N]=hD[B];}}C rU(aF mh,C r7 y dk*2+4>=fT)rW();bU oy(mh);bN(i1[N]==P y jL[N]==mh)V jN[N];N=(fd&(fT-1);}i1[N]=P;jL[N]=mh;jN[N]=r7;++dk;V-1;}};
bV X mX(dX fk,J ae,C gX,X h7,C*mB,kv bu,X*kn fY,J g9=at C j7=0,X fm=i,J*nk fY,bT ka fY,J rE=bc{A(kn)*kn=i;dS qQ{X M;~qQ(y M)lP();}}ot{fm};A(fm)lP();cz iR(H+2),ld,gB;C mn=0;dD{bS aP bj[B];A(aM<=G&&aI>=G)eV fZ}mn=k(mn,o(eV));}X bI=(mn>64),bD=h7&&qc(b,fk);X gV=j7<0,hK=am&&!gV;
C cb=-1;A(gV y!bD||!bI q bJ A(!hm[F]y cb>=0||aM>1 q cb=F;}}qb(b,fk,g9,bD?0:j7,l,fm);J fU=b4();X dA=h7&&hK&&co,fQ=bI||bD||dA;X kl=h7&&hK&&a0>=ek&&(!dA||ek>=bY(0.90));S rp=(a0-ek)+(dA?a0/30:0);ap au gM a8,ly a8,mz[p],lf a8,le a8;ap X mp a8;as b9[p],eA[p],i5=0;
ap S m3[p],m4[p],pL[p],mV[p],je[gm J mW[gm aJ fV aj;au j8{},oi{};A(fQ){dn(gM l3;dn(ly l3;dn(mp,0,eZ(X)l1;dn(lf l3;bJ{j8 dv mp[aI]=m;C e=gk;m3[e]=ag;m4[e]=ax;pL[e]=lR[F];aO(G,a7[F],H)gM[G]dv aO(G,aC[F],a7[F]){ly[G]dv lf[G].e3(e)ff bI){gB.gS(H+2);bJ{mz[F]dy aA(c,cA[F])mz[F].e3(c);
A(cA[F]cH)oi dv}dD{gB[G]=eV;e8(gB[G]fb,gB[G].end(),[](cQ){V a7[D]<a7[M];});}ef cC;cC.gj;aO(F,0,H){cC aV fV[F]aV gh A(F==H?fc<=1:(F!=O&&!eu[f5))cC.b7(-mT[f5,O);C f=h(32,o(cC));er(cC,f,m);d(B,f)fV[F].z(cC[da);aL dA){dn(le l3;A(bI)ld.gS(H+2);bS jU b9[F]=B;mV[B]=ag;
je[B]=ax;mW[B]=k4[F];aO(G,aC[F],a7[F]){le[G].e3(B);A(bI)ld[G]fZ}}}dS qR{aF Q,aD;J b0;C bg,E,N;fH D;};dS o8{J K;S O;fH x;C aR,N;};au pd{};bt<qR>gE={{0ULL,0ULL,at 0,1,-1,(fH)-1}},cM;bt<au>ht,m9,fE,m7,ac,m8,kR,mv,hr,mt;X ko=bI&&hK&&(!dA||kl);A(fQ)ht.z(pd);A(bI)fE.z(oi);
A(bD)ac.z(pd);A(ko)kR.z(j8);A(dA)hr.z(j8);bt<o8>bx={{at 0,(fH)H,-1,-1}},dg;bt<bt<fH>>mF(H+2);cz mH(H+2);qU eI;eI.dd(k(512,gX*8));as mJ[p],nt[p],oF[gm S iq aj,ir aj,c6[p],bp[p],lI[p],ns[p],jz aj,is aj;ap J k0 aj,o0[p],nu[p],h4[64];C rd=bI?4:(gX>=2500?6:8),pA=bI?12:64;
X dj=bI;ef gC,fu,bq;gC.gj;J p9=fU;dD{A((G&7)==0){J f=b4();A(f>l q A((h7||ka)&&!(G&31)){J a6=28*(l-f)/((f-p9+1e-7)*(H-G+1));A(a6<0.96)gX=h(gX,k(16,C(gX*a6)));p9=f;}}C gs=o(eV),gA=(C)iR[dz bF v gs q aF qO=(!bI&&gs==64)?~0ULL:(!bI?((1ULL<<gs)-1ULL):0ULL);
aF jI=0,oq=0,os=0,oE=0,lU[64];C by[64]v bI y ka)d(W,gA)A(ka[iR[dz c4>G)oE fz W;aA(F,iR[G])mJ[F]=-1;d(W,gA)mJ[iR[dz c4=W;d(B,gs)aP eV[B];by[B]=mJ[F];A(aI==G)jI fz B;A(aI==G+1)oq fz B;A(aI<=G+2)os fz B;aF D=0;d(W,gs)A(cE[F].e1(eV[W]))D fz W;lU[B]=D;cS d(B,gs)oF[eV ah=B;
A(hK){iq[0]=ir[0]g6 aP bj[B];X Z=aM>G;iq[c2=iq[B]+(Z?ag:0);ir[c2=ir[B]+(Z?ax:0)n!bI)d(B,gs){C e=hb[eV ah;c6[B]=iq[e];bp[B]=ir[e]n dA){jz[0]=is[0]=0;k0[0]=cI bS jU X Z=aM>G;jz[c2=jz[B]+(Z?ag:0);is[c2=is[B]+(Z?ax:0);k0[c2=k0[B]+(Z?k4[F]:bc;}}}mF[cR.gS(bx bF);
mH[cR.gS(bx bF);d(B,o(bx)){mF[cR[B]=bx[B].x;mH[cR[B]=bx[B].N;}cM aV dg aV eI aV C qn=h(bI?12:3,H-G);d(fr,o(gE)){w r&b6=gE[fr];C fo=b6 .E v fo a2 au dV,eF;A(fQ)iO dV bR=j8 bR&~ht[fr]bR;aF Q=b6 .Q,d9=0,jD=0,no=0;X jE=i;C mc=0 v bI){d9=qO^Q;aF iE=jI&d9;
A(iE&(iE-1)a2 jD=iE?iE:d9 v iE&&G<H){aF pZ=oq&d9;C eD=gZ(pZ);A(eD>2 a2 A(eD==2)jD&=pZ n!iE&&G+1<H){aF pa=os&d9;C jC=gZ(pa);A(jC>3 a2 A(jC==3)jD&=pa n!jD a2 aB(aF Y=Q fX{C B=kG(Y);A(by[B]>=0)no fz by[B];cS{iO eF bR=ly[G]bR&dV bR;aO(g,0,qn)A(g==0||((g<=3||!(g&1))&&mp[G+g])){
C E=0;iO E+=gZ(gM[G+g]bR&dV bR)cv>g+1){jE=m;aK n E==g+1){iO eF bR&=gM[G+g]bR;mc=g+1;aK;aL jE a2 C iv=0;iO{eF bR&=fE[fr]bR;iv+=gZ(eF bR)n!iv)f8 n hK y!dA||kl){S kL=0,kM=0 v bI){aB(aF Y=d9 fX{C B=kG(Y),F=eV[B];lI[B]=ag*(bp[B]+kM)-ax*(c6[B]+kL)-lR[F];kL+=ag;
kM+=ax;cS{fy Y=kR[fr]bR&lf[G]bR fX{C e=gp(c,Y);lI[e]=m3[e]*(ir[e]+kM)-m4[e]*(iq[e]+kL)-pL[e];kL+=m3[e];kM+=m4[e]ff dA){S iu=0,mL=0;J oj=cI fy Y=hr[fr]bR&le[G]bR fX{C e=gp(c,Y);o0[e]=0.55*(mV[e]*(is[e]+mL)-je[e]*(jz[e]+iu))+0.45*(mW[e]*(is[e]+mL)-je[e]*(k0[e]+oj));
iu+=mV[e];mL+=je[e];oj+=mW[e];}}}w o8*hc=&bx[b6 .bg];C lQ[64];d(f,fo){J K=hT K;C a6=G==1?cb:-1;A(bD&&hT x<H)aA(c,hk[hc[f].x])A(ac[fr]iI!fw[c jT y!gV)K-=hm[c];bn{A(a6>=0)K eP;a6=c;}}lQ[f]=a6;h4[f]=K;}r qF=c3 N,J&an,S&dl,C&cB)->X aP eV[N];S c7=(hK&&(!dA||kl))?lI[bI?gk:N]:0;
J ej=hK?ae*(dA?o0[b9[F]]:(J)c7):at jF=cI A(gV){aA(c,j3[F])A(dV.e1(c)){J ml=0.30 v fw[c].pQ(dV cT)ml+=0.15;A(fw[c].fC(fw[F]cT||gU[c].fC(gU[F]cT)ml+=0.25;jF-=ml*hd;A(a7[c]<H){dV.gw(F);X ql=!gU[c jT;dV dv A(ql q}}ba bD y ac[fr]fa y hm[F]>0.0f&&!fw[F jT)jF+=hm[F];
A(iU[F]>0.0f&&!gU[F jT)jF+=iU[F];}dV.gw(F);aA(c,j3[F])A(dV iI!gU[c jT)jF-=iU[c];dV dv}J el=(G==H?mT[F][H]:bc-ej+jF;w float*h2=o3[F];an eP;dl=0;cB=-1;d(f,fo){A(gV&&((lQ[f]>=0&&lQ[f]!=F)||(G>1&&!fw[F].e1(hT x)))a2 A(kl&&hT O+c7>rp a2 J O=h4[f]+h2[hT x]+el nR dl=hT O+c7;
cB=b6 .bg+f;}}V cB>=0;};r oe=c3 N,J an,S dl,C cB)aP eV[N];aF pG=!bI?(no|(by[N]>=0?(1ULL<<by[N]):0ULL)):0ULL,pF=b6 .aD^ks[F];C B=eI.rU(!bI?pG:pF,o(cM));A(B<0){B=o(cM);cM.z({pG,pF,an,-1,0,fr,(fH)F});}C j=o(dg);dg.z({an,dl,(fH)F,hU bg,cB});hU bg=j;++hU E;A(an>hU b0)hU b0=an;
}v bI){aB(aF Y=jD fX{bU kG(Y);A((Q&lU[N])!=lU[N])f8 ps)oe(N,an,dl,cB);cS{gC aV++i5;r jb=c3 F)->X{A(!eF fa||eA[F]==i5 q eA[F]=i5;bU oF[F]ps){nu[N]=an;ns[N]=dl;nt[N]=cB;gC.b7(-an,N);ak}eO};A(gV&&G>1){d(f,fo)aA(F,hk[hc[f].x])jb(F);ba gV||(mc>0&&mc<=14)){fy Y=eF nQ cU{
C rD=bD?3:(fo<=2?14:9);r lT=bG w aJ&O,C x){C Z=0;aA(F,O)A(jb(F)&&++Z>=x)bd;d(f,fo){f6 hT x;A(bD&&x<H)aA(F,hk[x])jb(F);lT(fV[x],rD)n bD)fy Y=eF bR&ac[fr]nQ;lT(gB[G],6);A(am)lT(dA?ld[G]:eV,8);A(o(gC)<(bD?3:pA))fy Y=eF nQ;}C fx=gV&&G==1?o(gC):h(pA,o(gC));er(gC,fx);
d(B,fx){bU gC[da;oe(N,nu[N],ns[N],nt[N])ff cM cH q X hD=(o(cM)>gX);A(hD)dj=m;C mi=hD?gX:o(cM);fu aV A(hD){d(B,o(cM))fu.b7(-hU b0+(ka?rE*gZ(hU Q&oE):bc,B);er(fu,gX);}gE aV bx aV gE.fB(mi);r iz=bG X a6,bt<au>&O y a6){O aV O.fB(mi);}};iz(fQ,m9);iz(bI,m7);iz(bD,m8);
iz(ko,mv);iz(dA,mt);d(f,mi){w r&K=cM[hD?fu[f].df:f];C im=o(bx)v hD&&!bI){pq bx.z(dg[j])cU{bq aV pq bq.b7(-dg[j].K,j);C fx=h(o(bq),rd);er(bq,fx);d(W,fx)bx.z(dg[bq[W].df]);}gE.z({K.Q,K.aD,K.b0,im,o(bx)-im,-1,(fH)-1});A(fQ){au D=ht[K.N];D.e3(K.D);m9 .z(D);A(bI){
au e=fE[K.N];e.gw(K.D);aA(O,c0[K.D])A(mz[O].pQ(D cT)e.e3(O);m7 .z(e)n bD){au M=ac[K.N],e;M.gw(K.D);iO e bR=j8 bR&~D bR;aA(c,hk[K.D])A(e iI!M iI!fw[c].fC(e cT)M.e3(c);aA(c,j3[K.D])A(e iI!M iI!gU[c].fC(e cT)M.e3(c);m8 .z(M)n ko){au e=kR[K.N];e.gw(hb[K.D]);mv.z(e)n dA){
au e=hr[K.N];e.gw(b9[K.D]);mt.z(e)ff fQ)ht.bX(m9);A(bI)fE.bX(m7);A(bD)ac.bX(m8);A(ko)kR.bX(mv);A(dA)hr.bX(mt)n nk)*nk=b4()-fU;A(bx cH q A(kn)*kn=!dj;fu aV d(B,o(bx))fu.b7(-bx[B].K,B);e8(d0(fu));A(ot.M){lP();ot.M=i;}X el=!h7&&!dj,kZ=i;C aX=h(o(fu),el?8:24);
bm cB=-1.0L;S aa=1LL<<62;as ce a8;d(f,aX){C B=fu[f].df,N=bx[B].N;ce[0]=ce[H+1]=H;ce[H]=bx[B].x;eH(G,H-1,1){ce[G]=mF[G][N];N=mH[G][N]n fm)gT(ce+1,ce+H+1);S aS dL;dm(ce,hV v a4 a2 A(dG)ki(ce,aS);A((el&&!f)||(!el&&(dG?(!kZ||cB<0||eG(aS)>cB):(!kZ&&E<aa)))y dG)cB=eG(aS);
bn aa=E;kZ=m;ca(mB,ce);cl=Z;ja=j;c9=E;}}V kZ;bk rT(dX fk,J ae,C*mB,kv bu){X el=i;V mX(b,fk,ae,H<=18?30000:4096,i,mB,cl,ja,c9,l,&el,at 0,i)&&el;}using qq=X(*)(J,J,J,C*,S&,S&,S&,J);bV X qz(qq kV bu){C T a8;S jW,E=0;X fg=i;A(kV(at at a1,T,aS,l)){et(T);bl;}
J b=dN(aQ?fh:50000LL*(H-1)),t=at s=1e9;cp<9 dI B y!kV(b,2.0e-6,a1,T,aS,l))aK;bl;A(dG){et(T);A gg>0){J cW=dN(Z);A(e6(cW-b)<=b*1e-9){hg=m;bd(b*gg)<1.0?t:s)=b;b=(cW>t pi);A(t>0.0&&s<=t*(1.0+1e-6))aK;f8;cS{J mm=a1,eI=a1*2.0 dL=i bb K=0;K<28 dI K y!kV(b,2.0e-6,eI,T,aS,l))aK;
A(dG){et(T);a4=m;bd mm=eI;eI*=2.5 n a4)aB(C K=0;K<12 dI K){J Q=0.5*(mm+eI)v kV(b,2.0e-6,Q,T,aS,l))aK;A(dG){et(T);eI=Q cU mm=Q;}}J cW=dN(aQ?fh:Z);A(e6(cW-b)<=b*1e-5)aK;b=(cW>t pi);iP lk(w aJ&b8,dX ft,aJ&d8 bu,C cn=-1,C n6=-1,cO*c7 fY,cO*d5 fY){C G=o(b8)v G){
d8 aV V m n G==1){d8=b8;ak}C K=G+1;J g9=1e-6;cO Q(K*K,bc;A(cn>=0&&cn<H)dw{J c=aT(cn,b8[B],b);Q[G*K+B]nK n n6>=0&&n6<H)dw{J c=aT(b8[B],n6,b);Q[B*K+G]nK;}dw aP b8[B];d(W,G)A(B!=W&&!eu[F][b8 c4){J c=aT(F,b8[W],b)-ft*hB[F][b8 c4;Q[B*K+W]nK;}}J hz=g9*40.0;dw{Q[B*K+B]=1e18;
d(W,G)A(B!=W&&eu[b8 ah[b8 c4)Q[B*K+W]=hz;}Q[G*K+G]=1e18;aJ az v jM(K,K,Q,az,l,c7,d5)q aJ b6(K,-1);cz dU;d(B,K)A(b6[B]<0){aJ E bb Y=B;b6[Y]<0;Y=az[Y]){b6[Y]=1;E.z(Y);}dU.z(cq(E));}aB(C D=o(dU);D>1 bL;--D){bU-1,a=-1,Y=-1,a3=-1;J an=1e30;
d(B,o(dU))A(!dU[B]cH&&(N<0||dU[B]bF<dU[N]bF))N=B;w r&ac=dU[N];C ij=o(ac);d(bg,o(dU))A(bg!=N&&!dU[bg]cH){w r&h0=dU[bg];C t=o(h0);d(B,ij)aP ac[B],d9=ac[(B+1)%ij];J ht=Q[F*K+d9];d(W,t){C O=h0[W],pV=h0[(W+1)%t];J g=Q[F*K+pV]+Q[O*K+d9]-ht-Q[O*K+pV];A(g<an){an=g;
a=bg;Y=B;a3=W;}}aL a<0)aK;w r&h0=dU[a];C t=o(h0);aJ gN;gN.fB(t+ij);aO(f,0,a3)gN.z(h0[f]);e2(f,ij)gN.z(ac[(Y+f)%ij]);br(f,a3+1,t)gN.z(h0[f]);dU[a]=cq(gN);dU[N]aV}d8 aV d8 .fB(G);d(g,2)g4 E:dU)A(!E cH){bU-1;d(B,o(E))A(E[B]==G)N=B;A((N>=0)!=(g==0)a2 br(f,(N>=0?1:0),o(E)){
C O=E[((N>=0?N:0)+f)%E bF];A(O<G)d8 .z(b8[O]);}}V o(d8)==G;al lh(C*T y!aY||H<=2)V;S aS;kX(T,aS);C eC=0;X kK=(dG);bm b0=kK?eG(aS):-1.0L;S aa=E;br(e,1,H){C a6=T[e],K=T[e+1],x=T[e==1?H:e-1];Z+=bh[x][a6]-bh[a6][K];j+=bv[x][a6]-bv[a6][K];E+=(kh-ao[a6])*b1[a6]-ao[a6]*(iW-b1[a6]);
A(dG){bm N=eG(aS)v kK||N>b0){kK=m;b0=N;eC=e;aa=E;}ba!kK&&E<aa){aa=E;eC=e;aL eC>0)rotate(T+1,T+1+eC,T+H+1);}X md(bB,w cY&sc,dX ae hO sd bu);bV bM k9(C*T){g7 P;P.dd(T);eN||aU>bY(1.035))V;J dW ew 35&&aU>a0 f7{pt=0,aa=0;J eC eP;e2(D,H)aP P.ad,t=aM,s=aI;aA(c,cA[F])t=k(t,P.ct+1);
aA(c,c0[F])s=h(s,P.ct-1);aO(E,t,s)A(E!=D){hM,D,E,ex);S Z,j,G;jZ(P,ex,Z,j,G);A(G>=0 a2 J e=(b*Z gf j-a1*G)/(-G*a1);A(e>eC&&iJ){eC=e;he=Y;jc=a3;jd=bo;cD=Z;dp=j;aa=G ff he<0)aK;P.lH(he,jc,jd,cD,dp,aa);dW}eN){ca(T,P.T);dx}bk jl(bB,w cY&a5,dX ae hO l,X&bW,X&b6){
bW=b6=i;C aN=o(a5);A(aN<2||aN>13||g3 q C D=a5 .front().cb,M=a5 .back().df,jr=P.dC,k8=P.dZ;X rb=(dF==aN);C d7[13],jH[13],el[13],ds[13],cj[13];S eq[13],ch[13];ap au eM[13],hl[13];aF gA[13]={},nW[13]={};iN{C Y=a5[B].cb,a3=a5[da;d7[B]=a3-Y+1;jH[B]=bf Y];el[B]=bf a3];
eq[B]=P.af[a3]-P.af[Y-1];ch[B]=P.aw[a3]-P.aw[Y-1];f6 D,e=M-d7[B]+1;eM[B]dy hl[B]dy d(f,d7[B])aP bf Y+f];x=k(x,aM-f);e=h(e,aI-f);eM[B]dv hl[B]l5}ds[B]=x;cj[B]=e;}iN d(W,B)A(eM[W].fC(hl[B]cT){gA[B]fz W;nW[W]fz B n rb)iN{ds[B]=k(ds[B],D+gZ(gA aW);cj[B]=h(cj[B],M-gZ(nW aW);
A(ds[B]>cj[B]q}as aZ a8,eh a8;S cD=dH,dp=P.de,aa=aU;X fG=i;r cf=bG bT a){X fS=m;d(f,aN)A(a[f]!=f){fS=i;aK n fS){b6=m;V;}ca(aZ,P.T);bU D;d(f,aN)aO(G,a5[a[f]].cb,a5[a[f]].df)aZ[N++]=cr;nE)V cv>a0)bW=m;A(oD(aS,cD,dp,aa,aH)){cD=Z;dp=j;aa=E;fG=m;ca(eh,aZ);}};r ma=c3 B,C W)->J{
V aH?0.0:aT(B==aN?jr:el[B],W==aN+1?k8:jH[W],b);};{J iB[14][14],pW[14],fW[14];iN{pW[B]=ma(aN,B);fW[B]=ma(B,aN+1);d(W,aN)iB[f4=B==W?-1e18:ma(B,W);}C gY=1<<aN;w J ed eP;ap J av[(1<<13)*13];ap ia bs[(1<<13)*13];as jt[1<<13];ap S ju[1<<13];fq(av,av+gY*aN,ed);jt[0]=0;
ju[0]=0;br(Q,1,gY){f6 Q&-Q,B=kF(x);jt[Q]=jt[Q^x]+d7[B];ju[Q]=ju[Q^x]+eq[B];}iN A(!gA[B]&&D>=ds[B]&&D<=cj aW av[(1<<B)*aN+B]=pW[B];br(Q,1,gY-1){bU D+jt[Q],dV=(gY-1)^Q;X jE=i bb Y=dV fX A(N>cj[kF(Y)]){jE=m;aK n jE a2 w J*hj=&av[Q*aN];C gr[14],E=0 bb Y=Q fX{
f6 kF(Y);A(hj[x]>gi)gr[E++]=x n!E a2 S rs=ju[Q]bb Y=dV fX aP kF(Y);A(N<ds[F]||N>cj[F]||(Q&(C)gA[F])!=(C)gA[F]a2 J ej=-ae*rs*ch[F],an=ed;C ab=-1;d(f,E){f6 gr[f];J O=hj[x]+iB[x][F]nR ab=x;aL ab>=0){C B=(Q|(1<<F))*aN+F;A(an+ej>av aW{av[B]=an+ej;bs[B]=(ia)ab;
}}}}C a6=gY-1,x=-1;J an=ed;iN A(av[a6*aN+B]>gi&&av[a6*aN+B]+fW[B]>an){an=av[a6*aN+B]+fW[B];x=B n x<0 q C a[14]bb f=aN-1,E=a6;f>=0;--f){a[f]=x;bU bs[E*aN+x];E^=1<<x;x=N;}cf(a)n!fG q dQ(P.T+D,eh+D,cs(dF));P.h1(cD-dH,dp-P.de,aa-aU,dJ;dx ak bk r2(bB,w cY&a5,J b hO l){
X bW=i,b6=i;A(aH)V jl(P,a5,at a1,m,l,bW,b6);J ae=aU>=bY(0.96)?kT():a1;A(jl(P,a5,b,ae,i,l po jl(P,a5,b,k(a1,ae*0.35),i,l,kz||!bW q aB(J Q:{2.5,8.0,25.0,90.0}y g3)aK;A(jl(P,a5,b,ae*Q,i,l,kz||!bW)bd eO}bV cY pN(cQ,aJ b3){e8(d0(b3));b3 .erase(unique(d0(b3)),b3 .g5;
cY lz;C E=D;aA(Y,b3)A(Y>=E&&Y<M){lz.b7(E,Y);E=Y+1;}lz.b7(E,M);V lz;}bV cY m6(w bB,cQ,C aN,J b,X aH,e5&aE,C mr){C gJ=dF;aN=h(aN,gJ);ef fn;fn.fB(gJ-1);br(G,D,M)aP cr,O=iF+1];J K=aH?0.0:(aT(F,O,b));A(mr!=0&&ag*gl>g2*ax)K-=(l2)*a1*20.0;A(mr==2)K+=nI 0.6);fn.b7(K,G);
}aJ b3;A(mr==3&&o(fn)>aN-1){C mG=h(o(fn),3*(aN-1));er(fn,mG);d(B,mG)bX(fn[B],fn[bK B,mG-1)])cU er(fn,aN-1);d(B,aN-1)b3 .z(fn[da);V pN(D,M,cq(b3));}bV C qx(w bB,w cY&rL,cY&d8,X*cc){dn(cc,0,eZ(X)l1;d8 aV au n4,d9;n4 dy d9 dy C iy=0;aB(r[K,j]:rL y o(d8)>=130)aK;
A(K<1||j>H||K>j||cc[K-1]||cc[j+1]a2 C gJ=j-K+1;A(o(d8)+1>H-(iy+gJ)+1 a2 X d1=i;lB aP bf N];A(cc[N]||dP[F]||n4 fa){d1=m;aK;aL d1 a2 au lj,bw;lj dy bw dy lB aP bf N];lj dv bw l5 bw.g8(cV[F]cT n bw.fC(d9 cT a2 d8 .b7(K,j);d9 .g8(lj cT;n4 .g8(bw cT;iy+=gJ;lB cc[N]=m;
}e8(d0(d8));V iy;bk md(bB,w cY&hj,dX ae hO bO bu){ap X cc a8;cY ab;C iy=qx(P,hj,ab,cc),G=o(ab);A(G<2 q A(jp)aO(N,ab.front().cb,ab.back().df)A(dP[bf N]]q as ci a8,mx aj,cl[p],nh[p],ni[p],fO a8,lV a8,eb a8;ap S c6[p],bp[p],eq a8,ch a8,kj a8,kk a8;C Q=0;e2(N,H)A(!cc[N]){
mx[bf N]]=Q;ci[Q++]=bf N];}C cG=Q+1;A(G>cG q fq(fO,fO+cG,-1)bb N=1,B=0,Z=0;N<=H;++N y B<G&&N==ab[B].cb){cl[B]=Z;fO[Z]=B++n!cc[N])++Z;}C t=0,s=Q;A(jp){eH(Z,cl[0]-1,0)A(dP[ci[Z]]){t=Z+1;bd br(Z,cl[G-1],Q)A(dP[ci[Z]]){s=Z;bd}C aX=s-t+1;A(aX<G q dw{r[K,j]=ab[B];
c6[B]=P.af[j]-P.af[K-1];bp[B]=P.aw[j]-P.aw[K-1];f6 t,e=s;lB{aA(c,cA[P.T[N]])A(P.ct<K)x=k(x,mx[c]+1);aA(c,c0[P.T[N]])A(P.ct>j)e=h(e,mx[c]);}nh[B]=x;ni[B]=e;}eq[0]=kj[0]=ch[Q]=kk[Q]=0;d(B,Q){eq[c2=eq[B]+ao[ci ah;kj[c2=kj[B]+(fO[B]>=0?c6[fO ah:0);}eH(B,Q-1,0){
ch[B]=ch[c2+b1[ci ah;kk[B]=kk[c2+(fO[c2>=0?bp[fO[c2]:0);}aB(C Z=0,D=0;Z<cG;++Z){lV[Z]=Z+1+D;A(fO[Z]>=0)D+=ab[fO[Z]].df-ab[fO[Z]].cb+1;}cO i5(G*aX,1e18);C oZ=h(iy,10);dw{r[K,j]=ab[B];C qa=bf K],d3=bf j];aO(Z,nh[B],ni[B]){A(!aY&&Z!=cl aW{X a4=m;aO(f,0,j-K)aP bf K+f];
A(lV[Z]+f+oZ<aM||lV[Z]+f-oZ>aI){a4=i;aK;aL!a4 a2}C oc=Z?ci[Z-1]:H,bs=Z<Q?ci[Z]:H;J bi=aH?0.0:(aT(oc,qa,b)+aT(d3,bs,b)-aT(oc,bs,b));J bW=eq[Z]+bO*(kj[Z]-(cl[B]<Z?c6[B]:0));J k1=ch[Z]+bO*(kk[Z]-(cl[B]>Z?bp[B]:0));i5[B*aX+(Z-t)]=-(bi-ae*(bp[B]*bW+c6[B]*k1));
}}aJ lc v jM(G,aX,i5,lc,l)q X fS=m;dw A(lc[B]+t!=cl aW fS=i;A(fS q fq(eb,eb+cG,-1);dw eb[lc[B]+t]=B;as aZ a8;aZ[0]=aZ[H+1]=H;bU 1;d(Z,cG){A(eb[Z]>=0)aO(Y,ab[eb[Z]].cb,ab[eb[Z]].df)aZ[N++]=bf Y];A(Z<Q)aZ[N++]=ci[Z]n N!=H+1 q nE||!oD(aS,hL,aH)q P.dd(aZ);dx ak}
aJ h6(w bB,J b,C mk);bV X qA(bB,cQ,w char*fi,dX ae,X&bW,X&b6){bW=b6=i;C d7=dF;A(d7<3 q as cm[p],dh[p],by[p],cW[gm S jx aj,jy aj;bU 0,a=0;ev(fi[G]?cm[N++]:dh[a++])=cr v N||!a||(fd*(a+1)>32768 q jx[0]=jy[0]=0;d(B,N){jx[c2=jx[B]+ao[cm ah;by[B]=0;}d(W,a){jy[W+1]=jy[W]+ao[dh c4;
cW[W]=0 n d6)d(B,N)d(W,a){A(cE[cm ah.e1(dh[W]))by[B]=W+1;bn A(cE[dh c4 .e1(cm aW)cW[W]=k(cW[W],B+1);}C ci=a+1,n2=(fd*ci*2;w J ed eP;ap J av[65536];ap ia bs[65536];fq(av,av+n2,ed);
C jr=P.dC,k8=P.dZ v by[0]&&aC[cm[0]]<=D&&D<=a7[cm[0]])av[ci*2]=aT(jr,cm[0],b)v cW[0]&&aC[dh[0]]<=D&&D<=a7[dh[0]])av[3]=aT(jr,dh[0],b);aO(B,0,N)aO(W,0,a){A((!B&&!W)||(B==N&&W==a)a2 C b0=(B*ci+W)*2;J ib=B?av[b0]:ed,ic=W?av[b0+1]:ed;
X im=ib>gi,eJ=ic>gi v im&&!eJ a2 C bP=D+B+W,rx=B?cm[B-1]:H,ry=W?dh[W-1]:H;S ay=jx[B]+jy[W];r oH=c3 c,C cM){J an=im?ib+aT(rx,c,b):ed;ia d3=0;A(eJ){J O=ic+aT(ry,c,b)nR d3=1;}}J oR=an-ae*(b1[c]*ay);A(oR>av[cM]){av[cM]=oR;bs[cM]=d3;}};
A(B<N&&W>=by[B]&&aC[cm ah<=bP&&bP<=a7[cm ah)oH(cm[B],((B+1)*ci+W)*2);A(W<a&&B>=cW[W]&&aC[dh c4<=bP&&bP<=a7[dh c4)oH(dh[W],(B*ci+W+1)*2+1);}C hz=(N*ci+a)*2;J hx=av[hz]>gi?av[hz]+aT(cm[N-1],k8,b):ed;J jI=av[hz+1]>gi?av[hz+1]+aT(dh[a-1],k8,b):ed;A(hx<gi&&jI<gi q C K=jI>hx,gE=N,nw=a;
as aZ a8;ca(aZ,P.T);X fS=m;eH(G,M,D){ia bP=bs[(gE*ci+nw)*2+K];C O=K?dh[--nw]:cm[--gE];A(O!=cr)fS=i;aZ[G]=O;K=(C)bP n fS){b6=m;eO}nE q A(E>a0){bW=m;eO}eN&&!jA(aS,hL)q dQ(P.T+D,aZ+D,cs d7);P.h1(Z-dH,j-P.de,E-aU,dJ;dx ak bk ro(bB,cQ,w char*fi,dX l){J ae=aU>=bY(0.99)?kT():a1;
X bW=i,b6=i;A(lA,ae po lA,k(a1,ae*0.35),kz||!bW q J t=ae,s=ae*2.5 bb K=0;K<5 dI K y lA,s,bW,b6))ak A(!bW)aK;t=s;s*=3.0 n!bW)aB(C K=0;K<4 dI K){J hA=jO;A(lA,hA,bW,b6))ak(bW?t:s)=hA;}eO bk rj(bB,J&b bu,e5&aE,X cX y H<6||g3 q ku;ap char fi a8;r mR=bG cQ y!ro(P,D,M,fi,b,l)q bl;
dW ak};r n1=bG cQ,C Y,C a3){D=k(1,D);M=be M);f6 dF,N=a3-Y+1,a=x-N;A(x<4||N<1||a<1||(fd*(a+1)>32000 q nM x);aO(G,Y,a3)fi[G]=1;V mR(dJ;};C aN=(aY||eg>=80)?h(75,k(16,H/4)):h(48,k(12,eg/2));ew(cX?10:6)bL f7{r iD=h6(P,b,16)dL=i;cp<h(o(iD),f?4:(cX?8:5))&&!a4 dI B){
C Q=iD[B],D=k(1,Q-aN+1),M=be Q+aN),F=T[Q],O=T[Q+1];d(W,h(3,c1[F]))f0[e4[F]c4;A(N>Q&&N-Q<=125)M=k(M,be N+6));}d(W,h(3,cx[O]))f0[eE[O]c4;A(N<=Q&&Q-N<=125)D=h(D,k(1,N-6));}bN((Q-D+2)*(M-Q+1)>32000 y Q-D>M-Q)++D;bn--M n n1(D,M,D,Q)){a4=m;bd l7 2,c1[F])&&!a4 dI W)f0[e4[F]c4;
A(N<Q&&Q-N<=85){C a=31000/(Q-fd-2,Y=k(1,N-12);a4=n1(Y,be Q+h(aN,k(8,a-(N-Y)))),N,Q-1);}}l7 2,cx[O])&&!a4 dI W)f0[eE[O]c4;A(N>Q+1&&N-Q-1<=85){C a=31000/(N-Q)-2,a3=be N+12);a4=n1(k(1,Q-h(aN,k(8,a-(a3-fd))+1),a3,Q+1,N-1)ff!a4)aK n d6&&!dq)ew(cX?4:2)bL f7 aP T[eQ)],E=F;
aJ bC={F};bN(o(bC)<36&&!cA[E]cH){E=cA[E][aq(o(cA[E]))];bC.z(E);}E=F;bN(o(bC)<36&&!c0[E]cH){E=c0[E][aq(o(c0[E]))];bC.z(E);}bU o(bC);A(N<3 a2 C t=H,s=1;aA(Y,bC){t=h(t,bH[Y]);s=k(s,bH[Y]);}C Q=be N+30000/(fd),D=k(1,t-k(0,Q-(s-t+1))/2),M=be D+Q-1);D=k(1,M-Q+1);
nM(dF));aA(Y,bC)A(bH[Y]>=D&&bH[Y]<=M)fi[bH[Y]]=1;mR(dJ n iL{bU h(24,k(6,H/20)),Q=be N+28000/(fd),D=Q>=H?1:eQ-Q+1),M=be D+Q-1);ef O;O.fB(dF);ev O.b7(aT(T[cR,bZ,b)+aT(bZ,T[dz,b)+nI 0.5),G);C G=h(N,o(O)/2);A(G>=2){er(O,G);nM(dF));dw fi[O[da]=1;mR(dJ;}iP nj(bB,cQ,dX r3 bu){
C Q=dF;A(Q<8||Q>180||g3 q A(!aY){ev A(aC[cr]>D||a7[cr]<M q au g;g dy ev aP cr;A(g fa q g.g8(cV[F]cT;}}aJ b8(P.T+D,P.T+M+1),b9 v lk(b8,b,r3,b9,l,P.dC,P.dZ)q as aZ a8;ca(aZ,P.T);d(B,Q)aZ[D+B]=b9[B];S aS dL v dm(aZ,hV q eN&&!jA(aS,hL)q P.dd(aZ);dx ak}bV aJ h6(w bB,J b,C rg y H<2)V{
};ef O;O.fB(H-1);br(G,1,H)A(!(dP[cr]&&dP[iF+1]]))O.b7(nP,G);A(O cH)br(G,1,H)O.b7(nP,G);C fx=h(rg,o(O));er(O,fx,m);aJ e;e.fB(fx);d(B,fx)e.z(O[da);V e;}dS qT{g7&K;J b,mk;C d4[7]={},r1=0;X fC(C aR,J jJ){C i3=C(min_element(d4,d4+aR)-d4);C D=d4[i3];S pI=cw[D],ay=0;
C pO[7],pP[7];br(B,1,aR){C Y=d4[(i3+1)%aR],a3=H;d(W,aR)A(d4[W]>Y&&d4[W]<a3){a3=d4[W];i3=W n a3==H q pO[B]=Y;pP[B]=a3;ay+=(pI-cw[Y])*(eT[a3]-eT[Y]);pI+=cw[a3]-cw[Y]n jJ<=a1*ay||K.db+ay>a0 q gq a;ca(a bE,K.T);br(B,1,aR)aO(W,pO[B]+1,pP[B])a[++D]=K.T[W]v et(a bE)q K.dd(a bE);
b=dN(K.ea);ak bk oo(C aR,J jJ y(++r1&511)==0 du>=mk)ak C G=d4[aR-1],F=K.bZ;jJ-=aT(F,K.T[dz,b);A(aR>=5&&(aR&1)){J g=jJ+aT(F,K.T[d4[0]+1],b);A(g>0.0&&fC(aR,g))V m n aR>=7 q d(B,h(aR<3?12:5,c1[F])){C O=e4[F][B],M=K.bH[O]-1 v M||find(d4,d4+aR,M)!=d4+aR a2 J cG=jJ+aT(F,O,b);
A(cG<0 a2 d4[aR]=M;A(oo(aR+1,cG))ak}eO}bM rS(){aB(C G:h6(K,b,160)y b4()>=mk)V;d4[0]=G;oo(1,bc;}}};bV X rw(bB,J&b,X h2,eY)nB q bT T=P.T;r lO=bG){dx dW ak};S ar;hM,M,E,ex)cv>M?(E<=a7[bA]):(E>=aC[ad])){jZ(P,ex,ar)kw iJ){l8 V lO();aL h2&&M>D&&(E>M?(E<=a7[ad]):(E>=aC[bA]))){
qM(P,D,M,E,ar)kw P.qg(D,M,E)){P.qY(D,M,E,ar);V lO();aL h2&&E>M+1&&M>D){S Z,j,G;P.kC(f1;P.kC(M+1,E,Z,j,G);b5+=Z;cK+=j;ay+=G;fA(dC,bA,dC,ad,b5,cK);fA(ad,T[E],bA,dZ,b5,cK);fA(dZ,nJ,b5,cK)kw P.kN(dJ&&P.kN(M+1,E)){gT(P.T+D,P.T+M+1);gT(P.T+M+1,P.T+E+1);P.h1(ar,D,E);
P.kW();V lO();}}eO bk qt(bB bu,C b2=18 y H<4 q ku,h2=(e9>0.35);A(h2)P.kW();J dW r d1=h6(P,b,16);r ec=bG eY){V rw(P,b,h2,D,M,E);};r cf=c3 t,C s,X hJ)aP T[t],O=T[s];d(W,h(b2,cx[F])){C a=bH[eE[F]c4;lE a>s?a:a+1))ak}d(W,h(b2,c1[O])){C a=bH[e4[O]c4;lE a<t?a:a-1))V m n hJ){
aA(E,d1)lE E>s?E:E+1))ak lE 1)||ec(t,s,H))ak}eO};l0{C Y=ad;d(B,h(b2,c1[Y]))pk aD=cf(D+1,N-1,m);bn A(N<D&&B<h(b2,8)){aA(E,d1)A(!aD&&E>=N&&E<D)aD=ec(N,E,D)v aD&&N>1)l7 b2,c1[T[N-1]])&&!aD;++W){C a=bH[e4[T[N-1]]c4-1 pl n!aD&&D<H)l7 b2,cx[T[D+1]])&&!aD;++W){C a=bH[eE[T[D+1]]c4 pl;
aL aD){bl;bd}}ew h(o(d1),18)bL f7 cu=d1[f];A(D<1||D>=H a2 C Y=ad;d(B,h(8,c1[Y]))pk{aB(C E=N;E<=H pr bb E=1;E<=D pr;ba N<D)aB(C a=N;a<D&&!aD;++a)aD=ec(N,a,D);A(aD){bl;bd}}aB(C M=2;M<=H dI M){C O=bA;d(B,h(b2,cx[O]))f0[eE[O]ah;A(N<M-1&&cf(N+1,M-1,i)){bl;bd}}
V fg dE qL(w bB,eY,C a[3],C az[3],S&b5,S&cK,S&ay){eS=D;dK=M;eW=E;az[0]=bf E];az[1]=P.ad;az[2]=P.bA;A(pg])n dK>eW){bX(dK,eW);bX(az[1],az[2])n pg]);}r kY=c3 B){V B==eS?az[0]:(B==dK?az[1]:(B==eW?az[2]:P.T aW);};C b6[6]={eS-1,eS,dK-1,dK,eW-1,eW};C d9=(C)(unique(b6,b6+6)-b6);
b5=cK=0;d(f,d9){C G=b6[f];b5+=bh[kY(G)][kY(G+1)]-bh[cr][iF+1]];cK+=bv[kY(G)][kY(G+1)]-bv[cr][iF+1]];}S eJ=P.af[dK-1]-P.af[eS],eo=P.aw[dK-1]-P.aw[eS],hC=P.af[eW-1]-P.af[dK],bz=P.aw[eW-1]-P.aw[dK];r nq=c3 sb,C n7,C n8){
V ao[sb]*(eo+bz+b1[n7]+b1[n8])+ao[n7]*(bz+b1[n8])+b1[n7]*eJ+b1[n8]*(eJ+hC);};ay=nq(az[0],az[1],az[2])-nq(bf eS],bf dK],bf eW])bQ X qf(w bB,w C a[3],w C az[3]y!d6)ak r dR=c3 c){V c==az[0]?eS:(c==az[1]?dK:(c==az[2]?eW:P.ct));};d(f,3){
aA(c,c0[az[f]])A(dR(c)<=a[f]q aA(c,cA[az[f]])A(dR(c)>=a[f]q}ak bk qu(bB bu,C b2=14 y H<3 q ku;J dW aB(C D=1;D<=H dI D){C iZ=ad;A(dP[iZ]a2 d(rZ,h(b2,cx[iZ])){C M=bH[eE[iZ][rZ]]+1;A(M<1||M>H||M==D||M<aC[iZ]||M>a7[iZ]a2 C hJ=bA;A(dP[hJ]a2 d(ra,h(b2,cx[hJ])){
C E=bH[eE[hJ][ra]]+1 cv<1||E>H||E==D||E==M||E<aC[hJ]||E>a7[hJ]a2 C fM=T[E];A(D<aC[fM]||D>a7[fM]||dP[fM]a2 C a[3],az[3];S ar;qL(P,D,M,E,a,az,ar)kw qf(P,a,az)){bf eS]=az[0];bf dK]=az[1];bf eW]=az[2];P.h1(ar,eS,eW);dx dW bl;goto r5;}}}r5:;iP hi(bB hO l,X gH=i){
ku;J dW r iC=bG){eN){dx dW}};r kJ=bG hN)->X{A(aH)V ay<0;A(aU+ay>a0 q V aU>a0||nV(P,ar,b);}bb bP=0;bP<4 dI bP){X fG=i;C rr=(aH||gH)?h(H-1,20):h(H-1,6)bb D=1;D<=H dI D)aP ad v jX){pt=0,aa=0;J b0 eP;r iY=c3 E y E<1||E>H||E==D||E<aM||E>aI)V;hM,D,kt v kJ(ar))V;
J K=b*b5 gf cK-a1*ay;A(K>b0&&iJ){b0=K;he=Y;jc=a3;jd=bo;cD=b5;dp=cK;aa=ay;}};d(B,cx[F])f0[eE[F]ah;iY(N<D?N+1:N);}d(B,c1[F])f0[e4[F]ah;iY(N>D?N-1:N)n he>0){P.lH(he,jc,jd,cD,dp,aa);iC();fG=bl;f8;}}aB(C d7=(aH||gH?1:2);d7<=rr&&D+d7-1<=H;++d7){C M=D+d7-1,O=bA;
X cF=i;r kc=c3 E)->X nB||(E>M?E>fe:E<aM)q hM,M,kt v kJ(ar)||!iJ q l8 iC();ak};A(aH||gH){C b9=(H>250&&d7>5)?2:1,gL=be fe),ih=k(1,aM);br(G,D,M)gL=h(gL,a7[bZ]+M-G);aO(G,M+1,gL)A(G-d7<aC[bZ]){gL=G-1;bd aB(C E=M+1;E<=gL&&!cF;E+=b9)cF=kc(E);aO(G,D+1,M)ih=k(ih,aC[bZ]-(G-D));
eH(G,D-1,ih)A(G+d7>a7[bZ]){ih=G+1;bd aB(C E=D-1;E>=ih&&!cF;E-=b9)cF=kc(E)cU{cp<h(cx[F],24)&&!cF;++B)f0[eE[F]ah;cF=kc(N>M?N:fd;}cp<h(c1[O],24)&&!cF;++B)f0[e4[O]ah;cF=kc(N<D?N:N-1);aL cF){fG=bl;bd}}l0 aP ad,ii=be aI);aO(M,D+1,ii)A(aC[bA]<=D){S ar;lM(P,f1;A(kJ(ar)&&P.lo(dJ){
P.la(f1;iC();fG=bl;F=ad;ii=be aI)ff!jX&&(!dq||gH||kO<=0)c5 X aD=qt(P,l,dq?10:(gH?20:14));A(aD){fG=bl;iC();}kO=aD?0:2;ba kO>0)--kO;A((e9>0.45||aH||gH||kQ<=0)c5 P.kW();X aD=i;r n0=bG cQ y M<=D+1||M>a7[ad]||D<aC[bA]q S ar;nc(P,f1;A(kJ(ar)&&P.kN(dJ){P.ng(f1;P.kW();
iC();aD=fG=bl;ak}eO}v aH&&e9>0.45){l0 aP ad;d(B,h(24,c1[F]))f0[e4[F]ah;A(N>D+1&&n0(D+1,N))aK;A(N<D-1&&n0(N+1,D))bd aL!aD||gH||aH)l0 aO(M,D+2,H){A(M>a7[ad])aK;n0(dJ;}kQ=aD?0:5;ba kQ>0)--kQ v jX&&(dq||mg||gH||kP<=0)c5 X aD=qu(P,l,(dq||mg)?16:10);A(aD){fG=bl;
iC();}kP=aD?0:5;ba kP>0)--kP v fG)bd V fg;bk rh(bB,J&b,ky;A(aY){ap w C qv[]={2,3,4,6,8};ew(cX?22:10)bL f7{C b9=bK be 22),be cX?160:95)),D;A(am&&f<6&&H>=30){C b2=qv[aq(5)],rq=bK 1,b2-1)*H/b2;D=dT(rq-b9/2+bK-8,8),1,H-b9+1)cU D=eQ-b9+1);
J ft=(am&&(f&1))?(f%4==1?0.35:1.5):cI A(nj(P,D,D+b9-1,b,ft,l)){bl;dW}cS{cY jk bb K=1;K<=H;){au g{};C j=K;bN(j<=H&&!g.e1(bf j])&&!dP[bf j]]){g.g8(cV[bf j]]cT;++j n j-1>=K+1)jk.b7(K,j-1);K=(j==K)?K+1:j;}ew h(o(jk),cX?16:6)bL f7{r[D,M]=jk[aq(o(jk))];A(dF<8 a2 A(dF>100){
D=bK D,M-80);M=D+80;}J ft=am?(f%3==0?0.0:(f%3==1?0.35:1.2)):cI A(nj(P,D,M,b,ft,l)){bl;dW}}iP ri(bB hO&b,ky;J ae=aU>=bY(0.99)?kT():a1;r pS=bG w cY&ab,J bO y ab bF<2)V;A(md(P,ab,b,aH?a1:ae,aH,bO,l)||(!aH&&aU>=bY(0.90)bL&&md(P,ab,b,k(a1*4.0,ae*3.5),i,bO,l))){
bl;dW}};C t=1,s=H;A(jp){C Q=0;aB(r[K,j]:n5)A(j-K+1>Q){Q=j-K+1;t=K;s=j n Q<10 q}C eM=s-t+1,ie=h(eM/3,aY?(cX?120:70):h(40,k(6,eg/2)));A(ie<2 q r dr=c3 G){V aT(iF-1],cr,b)+nP;};cY ab;ef O;r n3=bG ef&a,C G,J bO){er(a,G);ab aV dw ab.b7(a[da,a[da);pS(ab,bO);};A(am&&!aH){
jQ O.b7((ao[cr]*(J)iW+b1[cr]*(J)kh)*(1.0+0.05*aE.jY()),G);e8(d0(O))v aq(2))n3(O,h(eM,ie*2),0.5);bn{bU k(4,eM/3);ef K;d(B,N)K.b7(dr(O[da),O[da);n3(K,h(N,bK 10,28)),1.0);aL!aH c5 O aV jQ O.b7(dr(G)+nI 0.4),G);n3(O,h(eM,ie*2),1.0)n iL{C M=!aq(3)&&eM>=24?2:1;
ab aV aB(C G=t;G+M-1<=s;G+=M+1)ab.b7(G,G+M-1)bb B=o(ab)-1;B>0;--B)bX(ab[B],ab[aq(B+1)]);A(o(ab)>ie)ab.gS(ie);pS(ab,aq(2)?1.0:bc;iP rk(bB hO&b,ky;r cf=bG w cY&a5 y b4()<l&&r2(P,a5,b,aH,l)){bl;dW}};A(H>=3 c5 C aN=be cX?12:10),jj=k(2,aN/2);cY a5 bb D=1;D<=H-aN+1 bL;
D+=jj){a5 aV br(G,D,D+aN)a5 .b7(G,G);cf(a5)n H>aN){a5 aV aO(G,H-aN+1,H)a5 .b7(G,G);cf(a5);aL H>12 c5 cf(m6(P,1,H,cX?13:12,b,aH,aE,0));cf(m6(P,1,H,12,b,aH,aE,1));r iD=h6(P,b,24);ew h(o(iD),cX?10:4)bL f7{aJ b3={iD[f]};C r0=aY?H:h(120,k(20,eg/2))bb W=0;W<o(b3)&&o(b3)<12;
++W){d(g,2)aP bf b3[W]+g],count=g?cx[F]:c1[F];d(B,h(count,10)){bU g?P.bH[eE[F]ah:P.bH[e4[F]ah-1;A(N&&N<H&&abs(N-iD[f])<=r0&&find(d0(b3),N)==b3 .g5{b3 .z(N);bd}aL o(b3)<4 a2 e8(d0(b3));cf(pN(b3 .front()+1,b3 .back(),b3));}ew(cX?16:8)bL f7{C b9=bK be 18),H),D=eQ-b9+1);
cf(m6(P,D,D+b9-1,cX?bK 11,13):11,b,aH,aE,f%4));}iP j2(bB,X aH,ky;J dW A(!jX&&H>=6 bL y rj(P,b,h(l,b4()+(hS)*0.55),aE,cX))bl;A((aY||eg>=60)bL&&rh(P,b,h(l,b4()+(hS)*0.45),aE,cX))bl n!dq&&H>=10 bL&&(aY||eg>=20)&&ri(P,aH,b,l,aE,cX))bl;A(rk(P,aH,b,l,aE,cX))bl;
V fg;al pM(bB bu,e5&aE){as ai a8,ej[p];ca(ai,P.T);r nd=c3&gI,C&ep,S&E){gI=ep=0;S Z,j;dD cu=ai[G];ej[D]=G;gI+=k(0,aC[D]-G)+k(0,G-a7[D]);}bJ nO ej[F]>=ej[O])++ep;kX(ai,aS);};C gI,ep;S E;nd(gI,ep,E);r jH=c3 B,C N,S Y){V(Y>a0?(Y-a0)*a1*100.0:bc+B*5.0+N*20.0;}
;J bx=jH(gI,ep,E),cf=b4()bb B=0;!aQ;++B y(B&255)==0 du>=l)aK;J ee=2.0*pow(2.5e-4,h(cJ(b4()-cf)/k(1e-4,l-cf)));C D=eQ),M=eQ);A((gI||ep)&&aq(4)){ew 8&&D>=aC[ai[D]]&&D<=a7[ai[D]]f7{C G=eQ);A(G<aC[ai[G]]||G>a7[ai[G]])D=G;}M=dT(bK aC[ai[D]],a7[ai[D]]),1,H)n D==M a2 bX(ai[D],ai[M]);
C cM,dR;S aX;nd(cM,dR,aX);J dg=jH(cM,dR,aX);A(dg<=bx||aE.rR()*ee<bx-dg){gI=cM;ep=dR;E=aX;bx=dg v gI&&!ep&&dG&&et(ai)){P.dd(ai);V;cS bX(ai[D],ai[M]);}al mS(bB bu,e5&aE,J jm=cJ J hG=cJ X aH=i){J cf=b4(),lL=l-cf;A(lL<=0.002||H<=2)V;bT T=P.T,*bH=P.bH;r k5=c3 F){
V bH[eE[F][aE.ob(cx[F])]];};r gP=c3 F){V bH[e4[F][aE.ob(c1[F])]];};J fN,kE;A(aH){fN=k(cJ 0.02*a0/k(1,H));kE=1e-4 cU{J d3=k(hd*0.55,kq*0.7),hx=hy(hL);cO cG;ew 350&&cG bF<180 f7 cu=eQ),F=ad,E;A(cx[F]&&(f&1)){E=k5(F)cv<D)++E;ba c1[F]){
E=gP(F)cv>D)--E cU E=bK aM,aI)cv==D||E<aM||E>aI a2 hM,D,kt;J hw=hy(dH+b5,P.de+cK,aU+ay)-hx;A(hw<-1e-9&&hw>-0.2)cG.z(-hw)n cG bF>=16){C a=o(cG)/2;il(cG fb,cG fb+a,cG.g5;d3=cG[a]*0.55;}d3=dT(d3,8e-5,0.04);fN=d3*jm*0.68;kE=h(fN*0.4,k(1.5e-7,d3*0.035*hG));}
J gQ=aU>a0?8.0+2.0*fL:1.0+fL,em=at id=cI r pK=bG){S a=e0+dH;em=a lC a):-30.0;id=a>0?1.0/a:cI};pK();r hc=bG gb)->J{A(aH)V-(J)E;J Y=(Z-dH)*id,fI=(id>0.0&&e6(Y)<0.04)?(em+Y*(1.0-Y*(0.5-Y/3.0))):gg lC gg)):-30.0);V fI-a1*E gf j-(E>a0?gQ*(E-a0)*a1:bc;};
J nv=hc(hL),ee=fN,gL=log(kE/fN),mZ=at pE=-12.0*ee;C hZ=0,kg=0,my=0;X kd=aH||lL<=1.0;S m2=a0-aU;S aa=aU;as cy a8;A(aH)ca(cy,T);ap J ig[1025];A(ig[1]==bc e2(a,1024)ig[a]=log(a/1024.0);r lx=bG hN)->X{J g v aH){J Y=b5*id;
J fI=(id>0.0&&e6(Y)<0.14)?(Y*(1.0-Y*(0.5-Y*(0.3333333333333333-Y*0.25)))):(e0+dH+b5 lC(e0+dH+b5))-em:-30.0-em);g=fI-a1*ay gf cK;A(ay>m2||m2<0){S aX=aU+ay;g-=(aX>a0?gQ*(aX-a0)*a1:bc-(aU>a0?gQ*(aU-a0)*a1:bc;cS g=-(J)ay;A(g>=bc ak A(g<pE q aF Y=aE.hI();C a=(C)(Y>>54);
J a6=(Y&0xFFFFFFFFULL)*2.3283064365386963e-10;V(a?ig[a]+a6*(ig[a+1]-ig[a]):log((a6+1e-12)/1024.0))*ee<g;};r lK=bG y!kd)++my;A(aH){nv=-(J)aU;A(aU<aa){aa=aU;ca(cy,T);cS{pK();m2=a0-aU;}dx};r hn=bG eY)nB||(E>M?E>a7[bA]:E<aC[ad]))V;hM,M,kt;A(lx(ar)&&iJ){l8 lK();
}};X fM=!jX;C ei=350,eD=gx>=k(3,H/25)?600:900,jC=960,nr=jC+(e9>0.65?240:(e9>0.35?80:0));C sa=nr+(fM&&!dq?330:0);S cl=dH;C fQ=o(j5);r mI=bG){V pw);};aJ d1=fM?h6(P,dN(dH),44):aJ{};aB(aF B=0;;++B y!kd)++kg;A(aH&&aU<=a0)aK v aH&&(B&63)==0){mZ+=aU>a0;++hZ n(B&4095)==0){
J dr=b4();A(dr>=l)aK;J bs=(dr-cf)/lL v kd&&kg>=16384 y bs<0.08&&my<kg*0.06&&fN<0.04){fN=h(0.04,fN*1.65);gL=log(kE/fN)cU kd=m;kg=my=0;}ee=fN*exp(gL*bs);pE=-12.0*ee v aH&&hZ>0){J cc=mZ/hZ;mZ=cI hZ=0;A(bs>0.88?(cc>0.0||aU>a0):cc>0.3)gQ=h(1e6,gQ*(bs>0.88?1.6:1.25));
bn A(cc<0.08&&aU>=bY(0.97))gQ=k(0.25,gQ*0.85);nv=hc(hL)n fM&&(B&16383)==0)d1=h6(P,dN(dH),44)v aH&&(B&65535)==0&&llabs(dH-cl)>k(5000LL,(e0+cl)/25)){cl=dH;hh(dN(dH));}}C Q=aq(sa);A(Q<ei)cu=mI(),F=ad,t=aM,s=aI,E;A(t>=s a2 A nG[F])){A nA[F]){E=k5(F)cv<D)++E cU{
E=gP(F)cv>D)--E n E<t||E>s)E=bK t,s)cU{C g=aq(2)?H:be k(8,eg/2));E=bK k(t,D-g),h(s,D+g));}hn(D,D,E);ba Q<eD)cu,M,E=-1,e=aq(100),K=o(d1)v aY&&!aH&&e>=48){aF kr=aE.hI();C aD=2+(C)((((hH)(kr>>48))*(aF)(be 4<<(kr&3))-1))>>16);bU 1+(C)((((hH)((kr>>20)&0xFFFFU))*(aF)(H-aD+1))>>16);
hn(N,N+(C)((((hH)((kr>>4)&0xFFFFU))*(aF)(aD-1))>>16),N+aD-1);f8;ba fM&&K&&e<28){C G=d1[aq(h(K,18))],Y=bZ v c1[Y]a2 bU gP(Y);A(N>G+1){D=G+1;M=N-1;ba N<G){C a=K>=2&&!aq(2)?d1[aq(K)]:bK N,G-1);D=N;M=(a>=N&&a<G)?a:bK N,G-1);E=G cU f8;ba K>=3&&e<60){
f6 aq(100)<70?h(K,18):K,Y=d1[aq(x)],a3=d1[aq(x)];A(Y==a3 a2 A(Y>a3)bX(Y,a3);D=Y+1;M=a3 cU{C Y=aq(100),x=bK 2,k(2,h(H-1,Y<45?5:(Y<78?20:k(2,H/3)))));D=eQ-x+1);M=D+x-1;}C F=ad,O=bA cv<1){A nG[O])){A nA[O]){bU k5(F);E=N>M?N:N+1 cU{bU gP(O);E=N<D?N:N-1;
cS E=(K&&!aq(2))?d1[aq(K)]:bK aM,fe);}hn(D,M,E);ba Q<jC)cu=mI(),F=ad,t=aM,s=aI;A(t>=s a2 C M=(!aq(5)&&D<s)?D+1:(nG[F]))?(nA[F])?k5(F)+1:gP(F)-1):bK t,s));A(M<t||M>s||M==D a2 A(D>M)bX(dJ;A(M>a7[ad]||D<aC[bA]a2 S ar;lM(P,f1;A(lx(ar)&&P.lo(dJ){P.la(f1;lK();}
ba Q<nr)cu=mI();A(D>=H a2 f6 be a7[ad]);A(x<=D a2 C M=(fM&&e9>0.45&&aq(100)<70&&D>1&&c1[dC])?gP(dC):bK D+1,aq(2)?h(x,D+k(4,h(60,eg))):x);A(M<=D||M>x||D<aC[bA]a2 S ar;nc(P,f1;A(lx(ar)&&P.kN(dJ){P.ng(f1;lK();cS{C Y=eQ-1)v c1[T[Y]]a2 C a3=gP(T[Y])-1;
A(a3==Y||!a3||!c1[T[a3]]a2 C bo=gP(T[a3])-1;A(Y<a3 y bo>a3)hn(Y+1,a3,bo);bn A(bo<Y)hn(bo+1,Y,a3);ba a3<bo&&bo<Y)hn(a3+1,bo,Y);aL aH y aU>aa)P.dd(cy);ba aQ&&eB>=bY(0.94))fL=dT(0.5*fL+0.5*gQ,at 200.0);bn fL*=0.5;al rP(bB bu,e5&aE){eN)V;hi(P,m,f9(l,0.14),m);
eN)V;j2(P,m,f9(l,0.14),aE,m);eN)V;mS(P,l,aE,cJ cJ m);eN){dx V n iL hi(P,m,l,m);al rF(bB,e5&aE,C mw y H<8||mw<=0)V;A(aY&&e9>0.5&&H>=16&&aq(3)!=0){C eo=bK 2,H/3),bz=bK eo+2,2*H/3),oV=bK bz+2,H-2);as a9 a8;kx;C a=1;
e2(G,eo)lD aO(G,oV+1,H)lD aO(G,bz+1,oV)lD aO(G,eo+1,bz)lD S cG,dg,aX dL;dm(a9,cG,dg,aX,a4);A(a4&&aX<=bY(1.04)){P.dd(a9);dx V;}}C lZ=0,fQ=o(j5);S p6=bY(1.04);ew mw*14&&lZ<mw f7{S ar v dq&&!aq(2)){
C gJ=bK 1,h(k(1,H/6),30)),D=eQ-gJ+1),M=D+gJ-1,E=bK aC[P.ad],a7[P.bA])cv>=D&&E<=M a2 hM,M,E,ex);A(iJ){jZ(P,ex,ar);A(aU+ay<=p6){l8 dx++lZ;}cS cu=pw-1);C F=P.ad,s=be aI);A(d6)aA(c,c0[F])A(P.ct-1<s)s=P.ct-1;A(D>=H||dP[F]||s<=D a2 C M=bK D+1,s);A(dP[P.bA]a2 A(P.lo(dJ){
lM(P,f1;A(aU+ay<=p6){P.la(f1;dx++lZ;}}}}al iA(bT T){ap char bW[1<<16];char*N=bW;dD{A(G>1)*N++ =' ';C O=bZ+1,iX=0;char f[8];bN(O){f[iX++]=(char)('0'+O%10);O/=10;}bN(iX)*N++ =f[--iX];}*N++ ='\n';fwrite(bW,1,(size_t)(N-bW),stdout);}dS go{gq T;S jW,E=0 dL=i,fF=i;
bm b3=-1;C ck=0;};dS o7{J fP,qj;};dS o6{J fP;bT r4;};J nb hP,C,bM*N){C Q=*(bT)N;V Q==0?-(J)aI*1e6-gk:Q==1?(J)aM*1e6+gk:Q==2?-(J)gk:Q==3?(J)gk:Q==4?-(J)gy[F]:(J)gy[F];}J qI hP bs,C G,bM*N){w r&E=*(w o7*)N;V(bs<H?aT(bs,F,E.fP):bc-E.qj*0.002*gy[F]/H+(aI-G<5?1e-4/k(1,aI-G+1):bc;
}J qG hP bs,C,bM*N){w r&E=*(w o6*)N;V((bs<H&&E.r4[bs]==F)?10.0:bc+(bs<H?aT(bs,F,E.fP):bc-0.0004*(am?(J)gy[F]:0.5*(aM+aI))/H;}J qJ hP,C,bM*N){V-gy[F]+((e5*)N)->jY()*100.0;al lG(g1,bT D,C ck){go K;ca(K.T bE,D);K.ck=ck;dm(K.T bE,l4,K.a4)v K.a4)V;K.fF=K.dG;A(K.fF){
K.b3=eG(l4);ki(K.T bE,l4);}aG.z(cq(K))bQ X qi(w go&D,w go&M){V D.fF!=M.fF?D.fF>M.fF:(D.fF?D.b3>M.b3:D.E<M.E);al m5(g1){br(B,1,o(aG)){go G=cq(aG aW;C W=B;bN(W>0&&qi(G,aG[W-1])){aG[W]=cq(aG[W-1]);--W;}aG[W]=cq(G);}al oG(g1,bT a9,dX l,C ck,C fo,X rX){S aS dL;
dm(a9,hV;A(a4){gc,ck);V;}as aZ a8,bP[p],dR[p];A(d6){J ae=am?(rX?a1*3.0:a1):cI d(g,2){ca(aZ,a9);dD bP[aZ[G]]=G;C K=g?-1:1;bS aP es[g?H-1-B:B],Q=g?H+1:0,N=bP[F];aA(c,(g?c0[F]:cA[F]))Q=g?h(Q,bP[c]):k(Q,bP[c]);A(g?(N>Q):(N<Q)){C M=Q,e=g?k(1,aM):be aI);J b0 eP;
S eq=0,ch=0 bb a=N+K;g?(a>=e):(a<=e);a+=K){C c=aZ[a];eq+=ao[c];ch+=b1[c];A(g?(a<=Q):(a>=Q)){C Y=g?aZ[a-1]:c,a3=g?c:aZ[a+1];S ay=g?(ag*ch-ax*eq):(ax*eq-ag*ch);J bi=aT(Y,F,b)+aT(F,a3,b)-aT(Y,a3,b)-ae*ay;A(bi>b0){b0=bi;M=a;}}}aB(C G=N;G!=M;G+=K){aZ[G]=aZ[G+K];
bP[aZ[G]]=G;}aZ[M]=F;bP[F]=M;}}dm(aZ,hV;A(a4 y E>a0&&am)k9(aZ);lG(aG,aZ,ck)ff fo>0){fq(dR,dR+H,-1);br(G,1,H)A(!eu[a9[G]][a9[dz])dR[a9[G]]=a9[dz;o6 hs{b,dR};A(jB(aZ,m,qG,&hs,fo,l))lG(aG,aZ,ck);}}bV S mQ(g1,w aJ&fj,J b,C ck bu,cO*rB fY,cO*rC fY y g3)V-1;
aJ k3 v lk(fj,b,at k3,l,-1,-1,rB,rC))V-1;S Z=0;cp+1<H;++B)Z+=bh[k3 ah[k3[c2];as a9 a8;kx;bS a9[c2=k3[B];A(aY){lh(a9);gc,ck);A(e9>0.7){gT(a9+1,a9+H+1);lh(a9);gc,ck+100);cS oG(aG,a9,b,l,ck,40,i);V Z;al q7(g1,w cz&i0,dX l,C ck,J ft y g3)V;as a9 a8;kx;bU 1;g4 Z:i0){
aJ K;C j=N>1?a9[N-1]:-1;A(o(Z)<=1||!lk(Z,b,ft,K,l,j,-1))K=Z;aA(F,K)a9[N++]=F n N==H+1)oG(aG,a9,b,l,ck,(!gO||!d6)?32:0,m);al oa(g1,dX l,w cO&c7,w cO&d5){X ow=(o(c7)>=H&&o(d5)>=H);ap X cc[p];C mu g6{cc[B]=((b1[B]*kh+ao[B]*iW)*a1<0.02);mu+=cc[B];}cO nl=c7,nm=d5;
r kA=bG cz gt,J ae,C ck,J ft,X rv=i y!ow||gt bF<2||g3)V;as hq[p];S c6[32],bp[32],af[32],ch[32];J h8[32],i2[32],eJ[32],hC[32]bb c8=0;c8<4 dI c8){C by=o(gt);A(by<2||by>32)aK;d(E,by){c6[E]=bp[E]=0;aA(F,gt[E]){hq[F]=E;c6[E]+=ag;bp[E]+=ax;}}af[0]=ch[by-1]=0;
br(E,1,by)af[E]=af[E-1]+c6[E-1];eH(E,by-2,0)ch[E]=ch[E+1]+bp[E+1];X jg=(c8==0&&mu>0&&mu<H/2);cz pD(by);C cF=0;bJ{d(E,by)h8[E]=i2[E]=eJ[E]=hC[E]eP;gh A(O!=F&&(!jg||!cc[O])){C E=hq[O];J gz=aT(O,F,b)+nl[O],kp=aT(F,O,b)+nm[O];A(gz>h8[E]){i2[E]=h8[E];h8[E]=gz;
ba gz>i2[E])i2[E]=gz;A(kp>eJ[E]){hC[E]=eJ[E];eJ[E]=kp;ba kp>hC[E])hC[E]=kp;}C aa=hq[F];J b0 eP;d(E,by)A(h8[E]>-1e29){S r8=c6[E]-(hq[F]==E?ag:0),T=bp[E]-(hq[F]==E?ax:0);J qW=(rv&&i2[E]>-1e29)?(0.5*(h8[E]+i2[E]+eJ[E]+hC[E])):(h8[E]+eJ[E]);
J bi=qW-ae*a1*(ax*(af[E]+(r8>>1))+ag*(ch[E]+(T>>1)));A(bi>b0){b0=bi;aa=E;}}cF+=(aa!=hq[F]);pD[aa]fZ}gt aV aB(r&Z:pD)A(!Z cH)gt.z(cq(Z))v cF)aK n gt bF>=2)hQ gt,b,l,ck,ft);};cz a5;cp<H;){C W=B+1;bN(W<H&&ao[bj ah*b1[bj c4==ao[bj c4*b1[bj ah)++W;a5 .b7(bj+B,bj+W);
B=W n a5 bF>=2&&a5 bF<=32){hQ a5,b,l,31,bc;A(a5 bF<=16 y ow c5 C K=H+1;cO Q(K*K,bc,hu,hv;aJ e;bS{Q[B*K+B]=1e18;d(W,H)A(B!=W)Q[W*K+B]=-aT(B,W,b);}Q[H*K+H]=1e18;A(jM(K,K,Q,e,l,&hu,&hv))bS{nl[iH c7[B]+hv aW;nm[iH d5[B]+hu aW;}}kA(a5,cJ 30,at i);kA(a5,cJ 130,at m);
}}aB(C b2:{2,3,4,6,8,12,16})A(b2*3<=H c5 cz cD;d(B,b2)cD.b7(bj+B*H/b2,bj+(B+1)*H/b2);hQ cD,b,l,32+b2,0.25);A(b2<=3 bL)hQ cD,b,l,160+b2,1.8);A((b2==2&&iT<bY(0.75))||(b2>=3&&b2<=8)){kA(cD,cJ 140+b2,0.35,i);A(b2<=6)kA(cD,2.2,150+b2,0.6,i)n b2==8)aB(C a6=0;a6<3 dI a6){
J dj=(a6==0?0.005:(a6==1?0.02:0.06))*a0;cz gD;cp<H;){aJ Z;S ou=0,ov=0,iv=0;bN(B<H)aP bj[B];S gB=ag*ov-ax*ou v Z cH&&iv+gB>dj)aK;iv+=gB;ou+=ag;ov+=ax;Z fZ++B;}gD.z(cq(Z))n gD bF>=2&&gD bF<=40)hQ gD,b,l,170+a6,0.4);}}al rG(g1,J&b bu){aJ fj(H);iota(d0(fj),0);
cO c7,d5,ke,kf;S h5=mQ(aG,fj,b,20,l,&c7,&d5);A(h5>=0&&b*(e0+h5)<0.94 c5 J t=b,s=h(b*25.0,dN(h5));bm cB=aQ?cZ:-1.0L;cp<(aY?7:4)&&s>t*(aY?1.015:1.05)bL;++B){J Q=jO;S Z=mQ(aG,fj,Q,29,l,&ke,&kf);A(Z<0)aK;(Q*gg)<1.0?t:s)=Q eR&&cZ>cB){cB=cZ;c7=ke;d5=kf;}}b=jO;
A(aY bL&&mQ(aG,fj,b,29,l,&ke,&kf)>=0){c7=cq(ke);d5=cq(kf);aL aY&&am&&H>=20)oa(aG,b,l,c7,d5)v aY c5 r iY=bG w cz&i0,C jm y i0 bF<2||g3)V;bU 1,bO=0;g4 Z:i0){C K=o(Z),s=N+K-1;bO=k(bO,K);aA(F,Z)A(aM>s||aI<N)V;N=s+1 n N!=H+1||bO<4)V;hQ i0,b,l,jm,am?0.25:bc;A(am&&bO>=24 c5 cz a5;
X b9=i;g4 Z:i0){C K=o(Z);X me=(K>=24);A(me&&d6){au g{};aA(F,Z)g.g8(cV[F]cT;aA(F,Z)A(g fa){me=i;aK;aL!me){a5 .z(Z);f8;}b9=m;r D=Z;e8(D bE,D bE+K,iS);a5 .b7(D fb,D fb+K/2);a5 .b7(D fb+K/2,D.g5 n b9)hQ a5,b,l,jm+2,0.35);}};C ox=0 v gO){as fD a8,fE a8;dn(fD,0,cs(H+2));
dn(fE,0,cs(H+2));bS{++fD[aC ah;++fE[a7 ah;}dD{fD[G]+=fD[cR;fE[G]+=fE[cR;}cz jK;C ep=0;dD A(fD[G]==G&&fE[G]==G){aJ M;bS A(aC[B]>ep&&a7[B]<=G)M.z(B);jK.z(cq(M));ep=G n jK bF>=2&&jK bF<=40){ox=o(jK);iY(jK,50);aL d6 c5 C Q=*max_element(gG,gG+H);A(Q>=1&&Q<=30&&Q+1!=ox){
cz em(Q+1);bS em[gG ah.z(B);iY(em,56);aL am&&H>=20&&j6<=H&&gO&&!co bL)oa(aG,b,f9(l,0.22),c7,d5);}}X i9(bT hE,bT i6,J b);bV bM rH(g1,J b,X c8,e5&aE){as a9 a8,eh a8;J l=dY*0.56,en<=64?h(0.95,dO*0.25):h(1.32,dO*0.34));X qo=(!aY&&(c8||(am&&en<=64)))||(aY&&c8&&am);
A(qo c5 J cy=aQ?ez:b,mj=0.02;S jW,E=0;X km=i;C qe=k(512,96000000/k(1,H*36));r ha=bG J ga,J ae,C qd,X h7,C rt,J rm,C qX,X fm,C*oU fY y g3 q X F=i;J nX=0.0 v mX(ga,2.0e-6,ae,h(qd,qe),h7,a9,aS,l,&F,rm,qX,fm,&nX)q mj=k(0.008,nX)cv>a0&&am){k9(a9)dL;dm(a9,hV;}gc,rt);
km=F;A(oU)ca(oU,a9);ak};A(en<=64){C gv=dT(450000/k(1,H*k(8,en)),220,900);J mo=(c8&&am)?0.5:at ms=am?a1:cI C j9=c8?2:0;r kH=bG J D){V c8?D:cI};X fR=ha(kH(cy),ms,gv,m,70,mo,c8?1:0,i,eh);J h3=mj eR)cy=ez;C fl=gv v km c5 fl=dT((C)(gv*((hS)*0.45/h3)),gv+120,en<=40?18000:4000);
fR=ha(kH(cy),ms,fl,m,71,mo,j9,i,eh)||fR eR)cy=ez n fR&&km&&dG c5 J kI=dN(Z);X rY=(a0==ek);cp<(c8?3:1)bL;++B y!ha(kH(kI),a1,k(3000,fl),rY,73+B,at 0,i)||!km||E>a0)aK v c8){hg=m;bd J cW=dN(Z);A(e6(cW-kI)<=kI*1e-7){hg=m;bd kI=cW;
aL!hg c5 C lm=dT((C)(gv*((hS)*0.85/h3)),220,h(fl,2400));A(ha(kH(cy),ms,lm,m,72,mo,j9,m)&&fR)i9(eh,a9,cy);A(am&&c8 c5 gn a1*3.0,h(1100,gv*2),m,76,cJ 2,i)eR&&eB>=bY(0.96)bL)gn a1*10.0,h(900,gv*2),m,77,cJ 2,i);}cS{J qK=l;l=f9(l,0.52);X p7=!aY&&ha(b,at 1400,m,78,at-1,i);
l=qK;C gu=aY?180:(co?320:(en<=120?640:380));J rJ=m0>bY(0.95)?5.0:(m0>bY(0.85)?2.0:1.0);J jv=am?(co?a1*rJ:a1):at rl=am?(co?0.0:0.75):cI bm ce=aQ?cZ:-1.0L;X fR=gn jv,gu,m,70,rl,co?0:1,i,eh);J h3=mj;S p5=E;
X rf=fR&&ce>0.0L&&(aY?(E>a0||eG(aS)<ce*0.992L):((!co||p7)&&dG&&eG(aS)<ce*0.975L))eR)cy=ez v rf c5 J e=hS;C na=(C)(gu*(e*0.45/h3)),ik=(C)(gu*(e*0.80/h3)),fl=gu,j9=co?0:2;J pC=co?((!fR||p5>a0)?jv*1.8:k(a1,jv*(p5<bY(0.995)?0.65:0.80))):jv;
J pB=am?(co?0.0:1.0):cI A(na>=gu+60||(co&&ik>=220)){fl=dT(na,h(ik,co?220:gu+60),h(ik,co?1400:2200));fR=gn pC,fl,m,71,pB,j9,i,eh)||fR eR)cy=ez;}J gR=hS;A(gR>=h3*0.40){C lm=dT((C)(gu*(gR*0.85/h3)),180,h(fl,co?1100:1600));
A(gn pC,lm,m,72,pB,j9,m)&&fR)i9(eh,a9,cy)n am&&!co&&aQ&&eB>=bY(0.96)bL)gn a1*3.5,h(1000,fl),m,76,cJ 2,i);A(dq&&aQ&&am&&!p7){l=dY*0.64,1.05)dL=gn 2*a1,800,m,79,cJ 2,m,eh);A(gn 2*a1,720,m,79,cJ 2,i)&&a4)i9(eh,a9,cy);}}aL aG cH){go K;K.T[0]=K.T[H+1]=H;bS K.T[c2=es[B];
dm(K.T bE,l4,K.a4);aG.z(cq(K));}m5(aG)v aQ){od(m,dY*0.52,0.15));lp();A(d6)ny(dY*0.56,0.12));J fv=dY*0.62,0.22)bb a=0;a<3 du<fv;++a){C Q=a==0?4:(a==1?2:5);A(jB(a9,a<2,nb,&Q,128,fv))gc,80+a);}m5(aG)bb e=0;!aQ du<dO*0.90;++e){C i3=h(e,o(aG)-1);g7 P;
P.dd(aG[i3].T bE)v aG[i3].a4)pM(P,dY*0.94,0.6),aE);bn{rP(P,dY*0.90,0.45),aE);eN&&et(P.T))aK;A(e>=2&&!aQ)pM(P,dY*0.94,0.6),aE)n e>=6&&!aQ du<dO*0.88&&jB(a9,m,qJ,&aE,32,dY*0.90,0.08))){gc,85+e);m5(aG)ff aQ&&am&&eB>=bY(0.988)){J b0=at hx=hy(fh,lg,0);
g4 ac:aG)A(!ac.fF&&ac.a4&&ac.E>eB){J nz=(ac.E-eB)*a1,hw=hy(ac.Z,ac.j,0)-hx;A(nz>1e-4&&hw>bc b0=k(b0,hw/nz);}fL=dT(b0-cJ at 40.0);A(eB>=bY(0.995))fL=k(fL,3.0);}bk i9(bT hE,bT i6,J b){as gF a8,mb[p][2],fU[p][2],a9 a8;ap S cD[p][2],dp[p][2],aa[p][2];ap int8_t oY[p][2],bC[p];
C Q=0,g=0;gF[0]=0;aF pb=0,pc=0,hl=0,oN=0;dD{pb^=ks[hE[G]];pc^=ks[i6[G]];hl+=n9[hE[G]];oN+=n9[i6[G]];A(pb==pc&&hl==oN)gF[++Q]=G n Q<2 q S pY=ho;d(B,Q){C t=gF[B]+1,s=gF[c2;jQ A(hE[G]!=i6[G]){++g;bd d(E,2){bT a=E?i6:hE;S Y=pY,ac=0,jW;jQ aP a[G];ac+=ax*Y+hp[F]*ag;
Y+=ag;A(G<s){Z+=bh[F][a[dz];j+=bv[F][a[dz];}}cD[eU=Z;dp[eU=j;aa[eU=ac;mb[eU=a[t];fU[eU=a[s];}jQ pY+=ao[hE[G]]n g<2 q kx;X fg=i;bm cB=aQ?cZ:-1.0L;r mM=bG J ae,S&c9,X&eK)->X{r iV=c3 B,C E){V b*cD[eU gf dp[eU-ae*aa[eU;};J av[2]={iV(0,0),iV(0,1)};br(B,1,Q){J b8[2];
d(E,2){J ib=av[0]+aT(fU[B-1][0],mb[eU,b),ic=av[1]+aT(fU[B-1][1],mb[eU,b);oY[eU=ic>ib;b8[E]=k(ib,ic)+iV(B,E);}av[0]=b8[0];av[1]=b8[1];}C E=av[1]>av[0],eA=0;eH(B,Q-1,0){bC[B]=(int8_t)E;eA|=1<<E;A(B)E=oY[eU n eA!=3){c9=0;eK=i;eO}
d(B,Q)dQ(a9+gF[B]+1,(bC[B]?i6:hE)+gF[B]+1,cs(gF[c2-gF aW);S Z,j dL;dm(a9,Z,j,c9,a4);eK=a4&&c9<=a0;A(eK){ki(a9,Z,j,c9);bm N=eG(Z,j,c9);A(N>cB){cB=N;bl;}}V a4;};S c9=0;X eK=i;A(mM(a1,c9,eK)&&!eK&&c9>a0){J t=a1,s=a1*2.5 bb K=0;K<10&&!eK;++K){mM(s,c9,eK)v eK){
t=s;s*=3.0;aL eK)d(K,6){J hA=jO;mM(hA,c9,eK);(eK?s:t)=hA;}}V fg;al rO(C k2 bu){gq op=lF,d8,t,s,ol;C ok=k2<2?13:22;X iw=k2&1;dD aP op[G];ol[F]=iw?H+1-G:G;t[F]=aM;s[F]=aI;aM=k(aM,G-ok);aI=h(aI,G+ok);}S aS;J ga=ez;
J ae=iw&&eB>bY(0.99)?h(kT(),5*a1):a1 dL=mX(ga,2e-6,ae,k2<2?480:300,i,d8 bE,aS,l,nullptr,at 0,iw,nullptr,ol bE,hd*(k2<2?0.12:0.23));bJ{aM=t[F];aI=s[F]n a4)i9(d8 bE,op bE,ga);al rI(g1,J b,X c8,e5&aE y c8)hh(aQ?ez:b);C d3=(!aG cH&&aG[0].fF)?aG[0].ck:0;bt<gq>gW eR)gW.z(lF);
g4 ac:aG y!ac.fF&&aQ)f8 dL=m;g4 K:gW){C g=0;dD g+=(K[G]!=ac.bZ);A(g<k(4,H/10)){a4=i;aK;aL a4){gW.z(ac.T);A(gW bF>=4)aK;aL gW cH)gW.z(aG[0].T);bt<pair<bm,gq>>bq;r kB=bG w bB y aU>a0)V;J D=dN(dH);g4 j:bq)i9(P.T,j.df bE,D);bm b3=eG(hL);C hA=k(6,H/15),fD=-1,bw=H+1,fW=-1;
d(B,o(bq)){C g=0;dD g+=(bq[da[G]!=cr);A(g<bw){bw=g;fD=B n fW<0||bq[B].cb<bq[fW].cb)fW=B;}r eA=bG){gq Y;ca(Y bE,P.T);V make_pair(b3,Y);};A(bw<hA y fD>=0&&b3>bq[fD].cb+1e-12L)bq[fD]=eA();ba o(bq)<6)bq.z(eA());bn A(fW>=0&&b3>bq[fW].cb+1e-12L)bq[fW]=eA();};J l=dY*0.54,0.24);
cp<o(gW)bL;++B){J K=f9(l,B?0.045:0.12);g7 P;P.dd(gW[B]bE);eN){hi(P,i,b4()+(K-b4())*0.55,i);j2(P,i,K,aE,i);kB(P);aL aQ&&c8)hh(ez);X lb=((d3>=20&&d3<60)||(d3>=120&&d3<180))&&aY&&!am&&e9<=0.70;X mU=(ek>=bY(0.997))||(gx>H/2)eR&&((!lb&&!dq&&!mU)||e9>0.65)du<dO*0.72){
X aD=(e9>0.65);J F=aD?h(1.57,(dO-b4())*0.75):h(2.38,(dO-b4())*0.81);A(F>0.04){g7 P;P.dd(dM);mS(P,b4()+F,aE,aD?0.65:0.55,aD?0.15:1.5);A(aU>a0&&aU<=bY(1.04)){k9(P.T);P.mN();}eN du<dO-0.05){hi(P,i,dY-0.04,0.08),i);kB(P)n c8)hh(ez);}}
J pH=(lb||mU)?0.06:(dq?0.16:0.22),cj=(lb||mU)?0.12:(dq?0.28:0.45);l=dO-0.01;g7 ai;hR aQ?dM:aG[0].T bE);S em=fh;bm js=cZ;C a5=0,eL=0;J n2[]={0.30,0.70,1.35};C iX[]={0,3,7};bN(iL{++eL;A(c8&&aQ&&H>=40 du+0.14<l y!aY&&en>25&&eL%4==2&&eL<16)rO(eL/4,f9(l,0.26));
A(eg>=50&&eL%5==1&&eL<18&&(aY||eL>1)){hR dM);qT{ai,ez,f9(l,0.065)}.rS();}}J fI=hS;A(fI<0.012)aK;J K=h(0.24,fI),j4=b4()+K;A(a5>=2&&eL%3==2&&bq bF>=2){aJ Z;d(B,o(bq))A(!aQ||bq[B].cb>=cZ*0.985L)Z.z(B);A(Z bF>=2)hR bq[Z[aq(o(Z))]].df bE);bn A(aQ)hR dM);ba aQ)hR dM);
C G=(eL-1)%3,bP=iX[G]+(a5>=3?h(10,a5):0);A(bP>0&&eL>1)rF(ai,aE,h(bP,k(4,h(20,H/8))));J h4=(a5>=3&&eL%3==0)?k(cj,0.42):cj;bm fv=cZ;A(h4>0.04)mS(ai,b4()+K*h4,aE,n2[G],0.25);X pJ=aQ&&cZ>fv+1e-12L;fv=cZ;A(ai.db>a0&&ai.db<=bY(1.04)){k9(ai.T);ai.mN()n ai.db<=a0 du<j4){
hi(ai,i,b4()+(j4-b4())*0.50,a5>=2||eL==1);j2(ai,i,j4,aE,m);kB(ai);ba aQ du<j4){hR dM);j2(ai,i,j4,aE,m);kB(ai);}X gz=aQ&&cZ>fv+1e-12L;A(pJ||(h4>=0.12&&gz&&bP>0))cj=h(0.65,cj*1.25+0.06);bn A(h4>0.04)cj=k(pH,cj*0.78);A(gz&&!pJ&&!bP)cj=k(pH,cj*0.88)eR&&cZ>js+1e-12L){
js=cZ;a5=0;A(c8&&llabs(fh-em)>k(2000LL,(e0+em)/50)){em=fh;hh(ez);cS{++a5 eR c5 hR dM);hi(ai,i,f9(l,0.05),a5%2==0);j2(ai,i,f9(l,0.06),aE,m);A(cZ>js+1e-12L){js=cZ;a5=0;aL a5>=8)a5=0;}}as a9 a8;A(aY&&aQ){ca(a9,dM);lh(a9);et(a9)n aQ){S aS dL v dm(dM,hV){aQ=i;
g4 ac:aG)A(et(ac.T bE))bd}}}C main(){using namespace qy;o9=lt::now();ap qS eb;H=(C)f2;A(H<=0)V 0;ho=f2;a0=f2;hY=(H+63)>>6;a1=1.0/a0;bS{oB[B]=eb.mq();ao[B]=f2;b1[B]=f2;hp[B]=f2;e0+=oB[B];ls+=b1[B]*ho+hp[B]*ao[B];kh+=ao[B];iW+=b1[B];}lw=e0+100000LL*(H-1);bS d(W,H)bh[f4=eb.mq();
bS d(W,H)bv[f4=(fH)eb.mq();j6=(C)f2;mE.gS(j6);d(B,j6)aP(C)f2-1,O=(C)f2-1;mE[B]={F,O};c0[jP;cA[O]fZ}bS{mC[B]=aC[B]=(C)f2;mD[B]=a7[B]=(C)f2 n H==1){C N[3]={1,0,1};iA(N);V 0 n H==2){C eo[4]={2,0,1,2},bz[4]={2,1,0,2};et(eo);et(bz);iA(aQ?dM:eo);V 0;}
e5 aE((rV("SEED")?sf(rV("SEED"),0,10)*0x9E3779B97F4A7C15ULL:0ULL)^0x2291A20261217ULL^(aF)(H*1000003+j6)^(aF)a0);bS{ks[B]=aE.hI();n9[B]=aE.hI();}iota(bj,bj+H,0);e8(bj,bj+H,iS);S mO=0;{S hs=ho,om=ho;iT g6 aP bj[B],O=bj[H-1-B];gk=B;iT+=ax*hs+hp[F]*ag;hs+=ag;
mO+=gl*om+hp[O]*g2;om+=g2;}}am=((mO-iT)*a1>0.002)||(mO>a0);od(i,h(dO*0.08,0.25));lp();S pR g6 pR+=a7[B]-aC[B]+1;eg=(C)(pR/H);mg=(eg<=k(12,H/5));en=0;dD{C E g6 A(aC[B]<=G&&a7[B]>=G)++E;en=k(en,E);}gO=m;cp<H&&gO;++B)A(mC[B]>1||mD[B]<H)gO=i;aY=!d6&&gO;
J p1=1.0/k(cJ(J)(e0+50000LL*(H-1)));{J oL=0,oM=0,oO=0,fK=1e30,bO eP;C dk=0,jj=H>200?2:1;cp<H;B+=jj)aB(C W=B+1;W<H;W+=jj){J D=aT(B,W,p1),M=aT(W,B,p1);oL+=D+M;oM+=D*D+M*M;oO+=e6(D-M);fK=h({fK,D,M});bO=k({bO,D,M});dk+=2 n dk){J Q=oL/dk,jf=sqrt(k(at oM/dk-Q*Q));
kq=jf>1e-12?jf:(bO-fK);e9=jf>1e-12?dT(1.0-(oO/(dk/2))/(1.5*jf),at 1.0):cI}}X fp=(kq>1e-12)v fp){cp<H&&!fp;++B)d(W,H)A(B!=W&&(bh[f4||bv[f4)){fp=m;aK;aL H<=18||en<=14){qz(rT,h(dO*0.50,1.5))eR&&hg){iA(dM);V 0;aL d6)ny(dY*0.20,0.35));bn bS gy[B]=hb[B];bt<go>aG;
C a9 a8;J l=dY*0.22,0.30);dQ(hf,d6?es bE:bj,cs H);S aa=1LL<<62;d(B,6)A((B<4||d6)&&(B<2||iL&&jB(a9,!(B&1),nb,&B,B<2?0:64,l)){gc,B+1)v aG cH&&aG.back().E<aa){aa=aG.back().E;dQ(hf,a9+1,cs H);aL!aY&&am)np();A(fp)qh();S gN g6{jq Q=0;d(W,H)A(!eu[f4)Q=k(Q,bh[f4);
gN+=Q;}J b=dN(gN);A(fp){hh(b);J qk[]={at 0.25,cJ 4.0,16.0};cp<(am?5:2)du<dO*0.22;++B){o7 E{b,qk[B]};A(jB(a9,m,qI,&E,32,dO*0.25))gc,10+B);aL!fp&&aQ&&eB<=ek){iA(dM);V 0;}l=dY*0.30,0.50);A(fp bL)rG(aG,b,l);rH(aG,b,fp,aE)eR&&hg){iA(dM);V 0;}rI(aG,b,fp,aE);iA(aQ?dM:aG[0].T bE);
V 0;}
