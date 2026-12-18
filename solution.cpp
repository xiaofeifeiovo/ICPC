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
#define ag __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define ag __attribute__((noinline))
#else
#define ag
#endif
#define a int
#define h double
#define m return
#define q false
#define r for
#define t vector
#define x bool
#define B true
#define E size
#define F min
#define T max
#define aa continue
#define ac const
#define ad else
#define al push_back
#define an auto
#define aq break
#define aw begin
#define ay void
#define aB pair
#define aF size_t
#define aI static
#define aS emplace_back
#define aV second
#define aY end
#define bf inline
#define bg sizeof
#define bn reserve
#define bq data
#define bJ long
#define bL swap
#define b4 memcpy
#define ca clear
#define ce empty
#define ch while
#define cp first
#define cx sort
#define dT __builtin_ctz
#define d3 nth_element
#define d8 struct
#define eD memset
#define fl __builtin_ctzll
#define fL resize
#define fZ constexpr
#define go uint8_t
#define hg uint32_t
#define iF __builtin_popcountll
#define p(i,n) for(int i=0;i<(n);++i)
#define aT(i,a,b) for(int i=(a);i<=(b);++i)
#define be(i,n) for(int i=1;i<=(n);++i)
#define b1(i,a,b) for(int i=(a);i<(b);++i)
#define dL(i,a,b) for(int i=(a);i>=(b);--i)
#define oo K>0)?(1.0/(h)(ah+b.K)):1e-2;
#define op b.K,b.ar,b.H)
#define oq ;if(
#define os 1.0/T(1.0,(h)(ah+
#define ot z,A,v)
#define ou z,A,v
#define ov t<aB<a,a>>
#define ow W<=ab)a2(b.j,ax,au,W);
#define ox n ax=b.K+z,au=b.ar+A,W=b.H
#define oy b.j[
#define oz ax,au,W
#define oA ]-2.0e-6*O[
#define oB ot;ox+v;h a3=dt(oz)oq(a3>=bk||s.dj
#define oC &&D()<N
#define oD s.ap(1,f
#define oE a2(b.j,op;G=(ah+b
#define oF a3>=bk||s.dj()*ci<a3-bk)
#define oG ;r(a
#define oH &&D()
#define oI }if(
#define oJ oy i]][oy i+1]
#define oK .E()
#define oL ,bg(a)*(f+2));
#define oM }ad if(
#define oN .aw()
#define oO d,k,g
#define oP )m q
#define oQ oq b.H<=ab
#define oR {if(
#define oS }ag ay
#define oT a d,a k
#define oU b9(af,as
#define oV t<aB<h,a>>
#define oW s.aE(2)==0
#define oX oq b.H
#define oY ;}ag x
#define oZ &&b.ex(oO)){b.cA(g,d-1,k,ot
#define o0 Q[e]
#define o1 {a o=b.aC
#define o2 p(c,f)
#define o3 db(b.K+z,b.ar+A,b.H+v,op
#define o4 oy d
#define o5 ou oq g>d)ck(b,d,d,g,ot;ad ck(b
#define o6 {a e=oy
#define o7 ot;bk=a3 oq ow}
#define o8 (eT>1e-12||dB>1e-9)
#define o9 &&!at;++C){a aD=b.aC
#define pa .aY())
#define pb G*(h)z-2.0e-6*(h)A
#define pc X[e]
#define pd [ak]
#define pe M[e][l oA e][l]
#define pf p(e,f)
#define pg ;be(i,f)
#define ph ot oq(v<=0||s.dj()*ci<-(h)v)
#define pi std::move(
#define pj h N,cK&s,x bY){x az=q
#define pk c].aV
#define pl az=B
#define pm {bL(o[0],o[1]);bL(aZ[0],aZ
#define pn aQ){aQ=b.H;b4(cj,b.j
#define po );K+=z;ar+=A;H+=v;eO
#define pp [Z+2]
#define pq s.ap(
#define pr p(c,i)
#define ps )aa;a
#define pt at=dC(d+1,o-1
#define pu oy i-1]][oy i]]
#define pv cB.bq()
#define pw aT(i,d,k)r(a J:bQ[j[i]])
#define px &&b.ee(oO)){b.cA(oO
#define py t<a>
#define pz V,Y,g
#define pA pd-M[av][bv]-M[bw]
#define pB pd-O[av][bv]-O[bw]
#define pC a8=bR;a a0=-1;p(w,bN){a
#define pD [c]]
#define pE ,ot oq eu(ot
#define pF j[d-1],bv=j[d],bw=j[k]
#define pG a e,a,a,ay*){m
#define pH =-1e30
#define pI g<1||g>f||(g>=d&&g<=k)
#define pJ aZ>bH[b2]){bH[b2]=aZ;b7[b2]=(go
#define pK s.aE(
#define pL n z,n A,n v)
#define pM (S&cz pd)!=cz pd)aa;h cb=-cW*(h)
#define pN cm[(aF
#define pO g+=aj[d]*bc+dS[d]*am[d];bc+=am
#define pP .cn(a4[e],aN);
#define pQ oq l>a8){a8=l
#define pR am[e]
#define pS P;P&=P-1){a
#define pT t<t<a>>
#define pU aj[e]
#define pV f+1]=f
#define pW aO&b
#define pX nullptr,
#define pY )*ci<a3-bk)
#define pZ bE]-M[bi]pd;A=O[av][bE]+O[bi
#define p0 p(ba,aN)r(bD S=cd[e].J[ba];S
#define p1 1;c>0;--c)bL(bh[c],bh[pK c+1
#define p2 cC[e][s.dh(bF[e])]]
#define p3 ck(b,g,d-1,k
#define p4 0.5*(pc+o0)-0.5*(X[l]+Q[l])
#define p5 oy k]
#define p6 0.0,
#define p7 j[i]
#define p8 n&z,n&A,n&v)
#define p9 aI a
#define qa cr.dY()
#define qb )aa;n ou
#define qc {a d=oD
#define qd );oI
#define qe .bW()
#define qf c=0;c
#define qg aC[J]
#define qh t<c2>&af
#define qi (b.H>ab||db(oz,op)
#define qj n V,n Y,n g)
#define qk oC;++
#define ql oq g
#define qm ){ai=q;aq;
#define qn ])-2.0e-6*(O
#define qo )aa oq
#define qp a4[l].a1(e)
#define qq g>d?b.ee(d,d,g):b.ex(d,d
#define qr )),d=oD-bd+1),k=d+bd-1,g
#define qs &&b.iX(oO,ae)){b.iK(oO,ae
#define qt ;}oI
#define qu aq;}
#define qv ac an&
#define qw ca();
#define qx i-1]
#define qy F(bb
#define qz .j.bq()
#define qA bQ[e]
#define qB (ba<<6)|fl
#define qC b.K))
#define qD ez(i)][ez(i+1)]
#define qE M[av][bE]+M[bi]
#define qF c+1]
#define qG cd[e]
#define qH aT(i,d,k)
#define qI {a e=
#define qJ .ce()
#define qK ;}ad
#define qL p(c,aG)
#define qM ][s.dh(bS
#define qN a4[e].a1
#define qO pR*aj[l]
#define qP am[l]*pU
#define qQ ;b1(S,1,bZ){a bA=S&-S
#define qR ;}bf
#define qS oq D()<
#define qT &&b.gG(d,k)){b.fT(d,k
#define qU &&b.iW(d,k)){b.iJ(d,k
#define qV ,h G,h cW,x aA,h dv,h N)
#define qW oy i]
#define qX dd(a5,oz,ai
#define qY gf(af,cM,aP
#define qZ dI(as,B
#define q0 oq cF<X[p7]||cF>Q[p7]
#define q1 n bc=dR,g=0,V=0,Y=0
#define q2 [&](a
#define q3 c][C]
#define q4 b,d,k
#define q5 b.b3(a5)
#define q6 p(l,f)if(e!=l
#define q7 bJ h
#define q8 =-J;fB=T(fB,fabs(J)
#define q9 ,bg(a)*
#define ra a2(b.j
#define rb >bR*0.5)
#define rc +v<=(n)(ab*1.04)){b
#define rd ,aN)
#define re .bn(f)
#define rf w=0;w
#define rg ;x ai
#define rh y.aL
#define ri y.aJ
#define rj T(1e-6,-fv)oq fv>0)fI+=1e6*fv oq fI>ew&&
#define rk ;ch(g>='0'&&g<='9')
#define rl b.aL
#define rm b.aJ
#define rn cL[e]
#define ro dT(P)oq
#define rp oH<aM
#define rq aA?(W<b.H):(W<=ab
#define rr h J=G*
#define rs r(an[e,l]:
#define rt (h)eQ[e]
#define ru )==0 oH>N
#define rv pK 100)
#define rw B,0.002},{bG?0.5:p6
#define rx dA pD[cU[
#define ry D()+
#define rz i+1]
#define rA d][k]
#define rB .al(e);
#define rC m B;}
#define rD j+d,j+k+1
#define rE ,pX 64,ef))oU,
#define rF dH=z;et=A;aQ=v;}}
#define rG if(!
#define rH }oI ai){oy cu]=eH;oy cg]=eI;oy cR]=eJ
#define rI gD(eH,eI,eJ)-gD(oy cu],oy cg],oy cR]
#define rJ a d=aK.front().cp,k=aK.back().aV,de
#define rK ){char g=e3();ch(g&&g<=' ')g=e3()
#define rL ,cg,cR-1,cR};a cy=(a)(unique(c6,c6
#define rM fG[qx+eK*aJ[qx;fF[i]=fF[qx+eK*eo
#define rN e][l]
#define rO y.V,y.Y,y.g
#define rP [bE]-O[bi]pd
#define rQ T(1e-4,dB*
#define rR aO b;b.b3(
#define rS l:(cq?qA:cZ[e]))
#define rT m c==cu?eH:(c==cg?eI:(c==cR?eJ:oy
#define rU 1])oq cV+dw-cb>eV){eV=cV+dw-cb;aQ
#define rV oq k<1||k>f||k==d
#define rW aL[i]=aL[qx+eK;aJ[i]=aJ[qx+eo oq
#define rX -rl[cg],co=rm[cR-1]-rm[cg];an gD
#define rY fR){m am[bE]*(dx+co+aj[bi]+aj[fR
#define rZ m J==eH?cu:(J==eI?cg:(J==eJ?cR:b
#define r0 rl[cu],dx=rm[cg-1]-rm[cu],jK=rl
#define r1 am[bi]*(co+aj[fR])+aj[bi]*g1+aj
#define r2 aP,aM
#define r3 x az=q;h G=(ah+b.
#define r4 .cw(e)
#define r5 a aQ=0;h eV pH;p(g,c9){h cV pH,dw pH
#define r6 ac bx&en,a eG)ac{bD d=0;p(c,eG)d
#define r7 if(fi[C].at(ff[c]rd)S|=1<<C;cz
#define r8 1||g>f||g==d||g==k||g<X[c0]||g
#define r9 ac a*j
#define sa bj[i]
#define sb ]][oy bs+1]]
#define sc oq!aA&&
#define sd <=0)oC){x at
#define se cY)if(hF(b,d,g,aA,q,10.0)){at=
#define sf [d-1]
#define sg ck(b,oO
#define sh j;n g2=rh[k]-rh sf,g5=ri[k]-ri sf
#define si by.a6][e oA by.a6][e]-i2*(h)(pU
#define sj aG-1,ao=cf;w>=0;--w){br[w]=a6
#define sk eH=aZ[0],eI=aZ[1],eJ=aZ[2];an
#define sl J:cZ[aZ[w]])if(ai&&cF(J)>=o[w
#define sm ];++bz[i];cs=F(cs,i);b5=T(b5
#define sn F(aW,bF
#define so at=dC(o
#define sp .J[ba]
#define sq k-d+1
#define sr o++]
#define ss 1;eX=B;
#define st d=p7;aC[d]=i;n eK=am[d],eo=aj
#define su iP,h cW,a*cX,n&fa,n&e9,n&e8,h
#define sv =b;(eL?cN[e]:cC[e])[bz++]=b8
#define sw =rl[cJ]-rl[P-1];fP[c]=rm[cJ]
#define sx ;dM=T(dM,pc-w);di=F(di,o0-w)
#define sy h G,h
#define sz (aF)
#define sA [Z+1]
#define sB 0.0)
#define sC ,dH,et,aQ
#define sD (b,aA,G,N,s,bY)
#define sE pq d+1,F(f,
#define sF aI x c4 pp;eD(c4,0,bg(x)*(f+2))
#define sG f?(g.dm*M[av][e oA av][e]):0.0
#define sH rf<3&&ai;++w){r(a J:bQ[aZ[w]]
#define sI }h cb=aU*(h)(pU*ib[g]+pR*ir[g
#define sJ c=dT(bA);d1[S]=d1[S^bA]+bd[c
#define sK p7;pO[d]oq i<f){V+=M[d][j[rz
#define sL (ri[g]-ri[k]);a av=pF,bE=j[k
#define sM -1?aD:aD+1);}a jv=F(aW,bS[hl]
#define sN l:(cq?bQ[dr]:cZ[dr]))--dX[l]
#define sO ){an w=bm;cx(w.bq(),w.bq()+w
#define sP 1){a
#define sQ ==d||g<pc||g>o0)
#define sR b1(S,1,bZ-1){a bp=d+d1[S],cG
#define sS F(1.0,(D()-eS)/T(1e-4,N-eS))
#define sT {cV=T(cV,aP*M[l][e oA l][e])
#define sU =-(bo-cW*((h)dF[c]*d4+(h)dE
#define sV 0;p(w,cy){a i=c6[w];z+=M[qD
#define sW =rl[Y]-rl[y-1];dF[c]=rm[Y]
#define sX {bL(o[1],o[2]);bL(aZ[1],aZ
#define sY dN.aS(i,i)oq fj(b,dN,G,aA)){
#define sZ ;b.K=ax;b.ar=au;b.H=W;b.eO
#define s0 c]));};a c6[6]={cu-1,cu,cg-
#define s1 -1 oq
#define s2 d=1;d
#define s3 r(aF d5=0;d5<aD
#define s4 }}}}a cf=bZ-1,a6=-1;h a8=bR;
#define s5 ;}a cu=o[0],cg=o[1],cR=o[2
#define s6 hj,hi,hh
#define s7 ;h aZ=a8+cb
#define s8 ]||cl[e]||fQ.a1(e)){a7=B;aq
#define s9 qG.at(a4[l]rd)
#define ta fi[c]qe;ff[c]qe;p(w,bd[c])
#define tb j[k+1];z+=M[av][bw]+M[bv]
#define tc bF[e]
#define td ;b4(a5,b.j
#define te o[0]>o[1]
#define tf pq pc,o0)
#define tg );an aK=iq(1,f,
#define th r(a l
#define ti F((a
#define tj b.aC
#define tk g,d-1,d
#define tl b.H>ab
#define tn [cN[e qM[e])]]
#define to [oy aH
#define tp *by.bc)*aU;b6 .bo+=Y;b6 .hJ=
#define tq bH[c]=bR;d1[0]=0;eC[0]=0
#define tr [bm pD
#define ts aq;oI
#define tt aT(i,k+1,g)if(i-dg<X[p7]
#define tu oq cl[
#define tv at=B;goto i6;}}
#define tw (pW,x aA,h
#define tx ,pX 128,f8))oU,
#define ty N)){pl;G=os qC;
#define tz }m az oY
#define tA rr(M[pu+M[oJ qn[pu+O[oJ])
#define tB oT,a g
#define tC os qC
#define tD (a)aK oK
#define tE ;by r4;dU pP dU.cn(qG,aN qd dU.at(cy rd)aa
#define tF oz rg oq!qX)oP oQ&&!db(oz,op oP;q5;ra,oz
#define tG oE.oo
#define tH oG C=0;C
#define tI s3 oK;++d5)qI aD[d5];
#define tJ qd te)pm[1])s5],sk ez=q2 c){rT s0 1 rL
#define tK *expl(-(q7)g/(q7)ab)*expl(-2.0e-6L*(q7
#define tL (a)bh oK
#define tM oq c5){an cF=q2 J){rZ.qg));}oG sH)if
#define tN oI!bN)aa;n dw=eC[S]oG P=cG;pS ak=ro
#define tO Q[o4]]
#define tP r0[cR-1]rX=q2 bE,a bi,a rY])+r1[fR
#define tQ rV||k<X[cI]||k>Q[cI]ps c0=p5 tu c0
#define tR (os dn)))
#define tS }cX[0]=cX[pV rg;dd(cX,fa,e9,e8,ai
#define tT ot oQ)ra,op;++hq;}
#define tU ot oq v>=0)aa;h fv=pb;h fI=(-(h)v
#define tV (pW,ac ov
#define tW ;eC[S]=eC[S^bA]+fO[c];}qL rG cz
#define tX );p(c,dg)o1[cN[P]pD;x at=q oq o
#define tY ,o7 oM bV<
#define tZ qE[bv]+M[bw]pA[pZ][bv]+O[bw]pB
#define t0 ;qL{a P=aK[c].cp,cJ=aK[pk;bd[c
#define t1 ae>Q[p5]||d<X[oy g]]qb;hK(b,oO
#define t2 X[p5]>d qb;gK(q4
#define t3 oG qf<
#define t4 (a)aR oK
#define t5 ;A+=O[qD-O[oJ];}n g1=rl[cg-1]
#define t6 q1 pg{a d=sK];Y+=O[d][j[rz];}
#define t7 cI,c0}oq te)pm[1]qd o[1]>o[2]
#define t8 s8 qt a7)aa;bx by,dU;by qe;dU qe;
#define t9 sO oK,hb)oG e:w)eQ[e]=bB++;m;
#define ua cm,dl,N)oP;x d6=B;pr if(dl[c]
#define ub ],bN=0 oG P=S;pS bA=ro bO[bA]rb
#define uc ;fO[c]sw-rm[P-1];a dM=1,di=f
#define ud sB{h ae=(p4+1.0)*hW;J-=(ae>0
#define ue o4-1]
#define uf oG bt=0;
#define ug (b8 oN,b8 oN+
#define uh )sT;dw=T(dw,aP*pe);sI+rU=g;}
#define ui ah+b.K>0&&pb-aU*(h)v<=1e-13
#define uj du=pl;
#define uk ;qX)oq ai&&(rq&&qi))){q5 oq ow
#define ul f qk d)
#define um cM(f);iota(cM oN,cM.aY(),0)
#define un dL(c,f-1,0)qI eR[c]oG l:rn)
#define uo cF(J)<=o[w]qm}r(a sl]qm}rH
#define up e=o4]
#define uq oG rf<
#define ur sL+1],bi=j[g],ak=j[g+1];z
#define us qt a0>=0){a b2=(S|(1<<ak))*
#define ut p(w,dV)o6 y+w]
#define uu }qL{a S=0;p(C,c)r7[c]=S;
#define uv (qW)?gq[gr++]:iz[gs++])=qW
#define uw 0 rk{l=l*10+(g-'0');g=e3(
#define ux aT(o,y,Y)o6 o]
#define uy df=F(f-a0+1,Q[p5]-a0+1);
#define uz ql<=ab){d9(j)
#define uA ,G,aA))pl
#define uB .al(l
#define uC (ac aO&y
#define uD ,ot oq jh(ot&&o3
#define uE [qB(S)sm,i qd b5>=cs){a ao=
#define uF de][cU
#define uG ;fo[c]=oy y];fp[c]=oy Y];
#define uH oX<pn oL}}
#define uI +6)-c6);n z=0,A=sV-M[oJ
namespace nV{using namespace std;using n=bJ bJ;using bD=unsigned bJ bJ;using n7=hg;using hV=int32_t;using iB=chrono::steady_clock;fZ a Z=500,mx=8,iC=64;iB::time_point kq;fZ h bb=(h)TIME_LIMIT_SEC;bf h D(){m chrono::duration<h>(iB::now()-kq).count();}d8 ms{aI fZ aF ks=1<<20;char k[ks];aF c=0,el=0;bf char e3()oR c>=el){el=fread(k,1,ks,stdin);c=0 oq!el)m 0;}m k[c++]qR n dY(rK;
n l=uw);}m l qR hV jA(rK;hV l=0,bU=0;a ae=uw qd g=='.'){g=e3()rk oR ae<3){bU=bU*10+(g-'0');++ae;}g=e3();}}ch(ae<3){bU*=10;++ae;}m l*1000+bU;}};d8 cK{bD y[4];explicit cK(bD il=0x9e3779b97f4a7c15ULL){an dy=[](bD&P){bD eb=(P+=0x9e3779b97f4a7c15ULL);eb=(eb^(eb>>30))*0xbf58476d1ce4e5b9ULL;eb=(eb^(eb>>27))*0x94d049bb133111ebULL;m eb^(eb>>31);};p(c,4)y[c]=dy(il);}aI bf bD lW(bD P,a i){
m(P<<i)|(P>>(64-i))qR bD kd(){ac bD bu=lW(y[1]*5,7)*9,w=y[1]<<17;y[2]^=y[0];y[3]^=y[1];y[1]^=y[2];y[0]^=y[3];y[2]^=w;y[3]=lW(y[3],45);m bu qR a aE(a el){m(a)(((n7)kd()*(bD)el)>>32)qR a ap(a aH,a bs){m aH+aE(bs-aH+1)qR h ge(){m(kd()>>11)*(1.0/9007199254740992.0)qR h dj(){h e=ge();m log(e<1e-18?1e-18:e)qR a dh(a bz){a bu=aE(100)oq bu<25)m aE(bz<3?bz:3)oq bu<60)m aE(bz<12?bz:12)oq bu<85)m aE(bz<30?bz
:30);m aE(bz);}};d8 bx{bD J[mx];bf ay bW(){eD(J,0,bg(J))qR ay cw(a c){J[c>>6]|=1ULL<<(c&63)qR ay ft(a c){J[c>>6]&=~(1ULL<<(c&63))qR x a1(a c)ac{m(J[c>>6]>>(c&63))&1ULL qR ay cn(ac bx&en,a eG){p(c,eG)J[c]|=en.J[c]qR x at(r6|=J[c]&en.J[c];m d!=0 qR x bK(r6|=J[c]&~en.J[c];m d==0 qR a on(a eG)ac{a g=0;p(c,eG)g+=iF(J[c]);m g;}};a f,hn,aN;n dR,ab,km,gl,gm,j8=0,ah=0,iE=0;h aU=0.0;
hV iD sA,M sA sA;int16_t O sA sA;n am sA,aj sA,dS sA;a jL[Z],jM[Z],X[Z],Q[Z];ov jN;bx a4[Z],cd[Z];x eh[Z][Z],cl[Z];py bQ[Z],cZ[Z],eR;a bX[Z],er[Z],eQ[Z],e0[Z];n in sA,io sA;float e6[Z][Z];bD iA[Z];h dO=p6 eT=p6 dB=p6 mP=0.0;x c5=q,gM=q,cQ=q,g0=q,cD=q,bG=q,jT=q;a ed=0,h3=0;a bS[Z],bF[Z];a cN[Z][iC],cC[Z][iC];x a9=q;array<a,Z+2>cB;n dn=-1,kB=0,iN=numeric_limits<n>::T();q7 dG=-1.0L;
h kD pH;a hC=0,hz=0,hA=0,hB=0,hy=0;ag q7 eZ(qj oR iE==0)m 100.0L tK)Y)oq ah+V<=0)m 0.0L;m 100.0L*((q7)(ah+V)/(q7)iE)tK)Y)qR h fw(qj{n lO=ah+V;m(lO>0?log((h)lO):-30.0)-aU*(h)g-2.0e-6*(h)Y oY db(n jk,n e1,n fY,n jj,n k7,n iV){q7 dx=eZ(jk,e1,fY),lH=eZ(jj,k7,iV)oq dx>lH+1e-18L)m B oq dx+1e-18L<lH oP oq jk!=jj)m jk>jj oq fY!=iV)m fY<iV;m e1<k7 oY iQ(qj{m g<=ab&&(!a9||db(pz,dn,kB,iN))oY dd(r9,n&fa,n&e9,
n&e8,x&g3){p9 l4[Z],jR[Z],b=0;++b;g3=B pg{a d=p7 oq d<0||d>=f||l4[d]==b){g3=q;m q;}l4[d]=b;jR[d]=i oq i<jL[d]||i>jM[d])g3=q;}rs jN)if(jR[e]>=jR[l])g3=q;t6}fa=V;e9=Y;e8=g;m g3&&g<=ab;oS mi(r9,qj oR!iQ(pz))m;n s6 rg oq!dd(j,s6,ai)||!iQ(s6))m;a9=B;cB[0]=cB[pV;b4(&cB[1],&j[1]q9 f);dn=hj;kB=hi;iN=hh;dG=eZ(s6);kD=fw(s6)qR ay a2(r9,qj oR g>ab)m oq!a9||dG<=0.0L||fw(pz)>=kD-1e-6)mi(j,pz)oY d9(r9){
n pz rg oq!dd(j,pz,ai)oP;x du=iQ(pz)oq du)mi(j,pz);m du qR x hb(oT){n bA=am[d]*aj[k],bu=am[k]*aj[d]oq bA!=bu)m bA<bu;m aj[d]!=aj[k]?aj[d]>aj[k]:d<k;oS iT(ac pT&cL,x&ai){ai=B;py ej(f,0);pf th:rn)++ej[l];eR.qw py aD;aD re;pf rG ej[e])aD rB tI eR.al(e)oG l:rn)rG--ej[l])aD uB qd(a)eR oK!=f){ai=q;m;}pf{a4[e]qe;qG qe;}r(a e:eR)th:rn){a4[l]r4;a4[l]pP}un{qG.cw(l);qG.cn(cd[l]rd;}}oS nO(){
pf{qA.qw cZ[e].qw cl[e]=(pc==o0);}c5=q;cD=q;pf oR cl[e])cD=B;p0;S&=S-sP l=qB(S)oq!s9{qA uB);cZ[l]rB c5=B;}}}pf p(l,f)eh[rN=(e==l||qN(l)||pc+1>Q[l]||(qG.a1(l)&&s9);eD(e0,0 q9 f)oG e:eR)th:qA)if(e0[l]<e0[e]+1)e0[l]=e0[e]+1;oS lM(x mU,h N){pT cL(f);pf rn=qA uf bt<16&&(bt==0||D()<N);++bt){x ai=B;iT(cL,ai)oq!ai)aq;x eX=q oG e:eR)th:rn)if(X[l]<pc+1){X[l]=pc+ss}un if(o0>Q[l]-1){o0=Q[l]-ss}
}p9 bz pp;p(l,f){a cs=f+1,b5=0;p(ba,aN)r(bD S=a4[l]sp;S;S&=S-sP i=X uE 0;aT(i,cs,b5)if(bz[i]){ao=T(ao,i-1)+bz[i];bz[i]=0;oI X[l]<ao+1){X[l]=ao+ss}}}pf{a cs=f+1,b5=0;p0;S&=S-sP i=Q uE f+1;dL(i,b5,cs)if(bz[i]){ao=F(ao,i+1)-bz[i];bz[i]=0;oI o0>ao-1){o0=ao-ss}}}p9 co pp pp;be(d,f)eD(co[d]+1,0 q9 f);o2++co[X pD[Q pD;dL(d,f,1)be(k,f){a l=co[rA oq d<f)l+=co[d+1][k]oq k>1)l+=co[d][k-1]oq d<f&&k>1)l-=co[d+
1][k-1];co[rA=l;}ov ll;be(d,f)aT(k,d,f){a cr=co[rA oq cr==sq&&cr<f)oR co[1][k]-(d>1?co[1]sf:0)-cr>0||co[d][f]-(k<f?co[k+1][f]:0)-cr>0)ll.aS(d,k);}}r(an[d,k]:ll)p(C,f)oR X[C]>=d&&Q[C]<=k qo X[C]>=d&&X[C]<=k){X[C]=k+ss oI Q[C]>=d&&Q[C]<=k){Q[C]=d-ss}}x fm=q;pf q6&&o0<=X[l]&&!qp){rn uB);a4[l]r4;a4[l]pP fm=B;oI!fm){n h0=km;pf b1(l,e+1,f)h0+=qp?qO:(qN(l)?qP:F(qO,qP));n cH=ab-h0 oq cH>=0){
pf b1(l,e+1,f)oR qp||qN(l))aa;n ae=qO-qP oq ae>cH){cL[l]rB fm=B;oM-ae>cH){rn uB);fm=B qt!fm&&(mU||cH<=ab/200)&&cH<ab/5+1){r(a e=0;e<f qk e){bx kk=a4[e];kk r4;p(l,f)oR e==l||qp||qN(l))aa;bx dQ=cd[l];dQ.cw(l);n f1=0;x a7=q oG ba=0;ba<aN&&!a7;++ba)r(bD e5=kk sp;e5&&!a7;e5&=e5-sP d=qB(e5);p(iy,aN)r(bD h4=dQ.J[iy]&~cd[d].J[iy]&~a4[d].J[iy];h4;h4&=h4-sP k=(iy<<6)|fl(h4);n ae=am[d]*aj[k]-am[k]*aj[d]oq ae
>0&&(f1+=ae)>cH){a7=B;qu}oI a7){cL[l]rB fm=B;}}}}}oI fm){eX=B;iT(cL,ai)oq!ai)aq;pf rn.qw pf p0;S&=S-sP l=qB(S)oq!s9 rn uB)qt!eX)qu x ai=B;iT(cL,ai);nO();oS mM(){in[0]=io[0]=0;o2 qI bX[c];in[qF=in[c]+pR;io[qF=io[c]+pU;}an iY=q2 e,a i)->n{m pU*in[i]+pR*(gm-io[i]);};aI n iM[Z];pf iM[e]=iY(e,er[e]);pf{e6[e][e]=0.0f;q6){n g4=pR+am[l],id=pU+aj[l];a aH=0,bs=f;ch(aH<bs){a cE=(aH+bs)>>1;
a P=bX[cE]oq g4*aj[P]<=id*am[P])bs=cE;ad aH=cE+1;}a lv=T(pc,X[l]-1)-1,lY=F(o0,Q[l]-1)s1 lv<=lY)aH=clamp(aH,T(0,lv),F(f,lY));n mV=T(0LL,iY(e,aH)-iM[e]),mW=T(0LL,iY(l,aH)-iM[l]);e6[rN=(float)((h)(mV+mW+T(0LL,qO-qP)/2)*aU);}}}d8 kn{d8 ar{a gk,nR;n eW;};t<t<ar>>V;py d0,bt,aD;explicit kn(a el):V(el),d0(el),bt(el){aD.bn(el);}ay iG(a e,a l,n g){V[e].al({l,(a)V[l]oK,g});V[l].al({e,(a)V[e]oK-1,0}
)oY mG(a y,a w){fill(d0 oN,d0 .aY(),-1);aD.qw d0[y]=0;aD.al(y);tI r(an&Y:V[e])if(Y.eW>0&&d0[Y.gk]<0){d0[Y.gk]=d0[e]+1;aD.al(Y.gk);}}m d0[w]>=0;}ag n k1(a e,a w,n bU)oR e==w||!bU)m bU oG&c=bt[e];c<(a)V[e]oK;++c){an&Y=V[e][c]oq Y.eW>0&&d0[Y.gk]==d0[e]+1)if(n o=k1(Y.gk,w,F(bU,Y.eW))){Y.eW-=o;V[Y.gk][Y.nR].eW+=o;m o;}}m 0;}ag n m6(a y,a w){n bU=0;ch(mG(y,w)){fill(bt oN,bt.aY(),0);
ch(n o=k1(y,w,1LL<<60))bU+=o;}m bU;}};ag ay j6(ac py&bm,py&c8,a&bB,h N){a i=(a)bm oK oq!i)m oq i==1||D()>N t9}n lG=0,lN=0;pr{c8 tr=c;lG+=am tr;lN+=aj tr;}py ju,jZ;{kn ae(i+2);a bZ=i,ci=i+1;n id=0;pr qI bm[c];n d=pU*lG-pR*lN oq d>0){ae.iG(bZ,c,d);id+=d;oM d<0)ae.iG(c,ci,-d)oG l:qA)if(c8[l]>=0)ae.iG(c8[l],c,10000000000000000LL);}n nr=ae.m6(bZ,ci)oq id-nr>0)pr(ae.d0[c]>=0?ju:jZ).al(bm[c]);
}r(a e:bm)c8[e]=s1 ju qJ||jZ qJ t9}j6(ju,c8,bB,N);j6(jZ,c8,bB,N);oS kY(h N){a bB=0;py c8(f,-1),um;j6(cM,c8,bB,N)oY mY(a ne,x cq,ac bx&bM,ac a*mS){p9 dX[Z],dm[Z];a bN=0;o2 rG bM.a1(c)){dX[c]=mS[c]oq!dX[c])dm[bN++]=c;}r(a i=ne;cq?(i<=f):(i>=1);i+=cq?1:-sP aX=-1,a8=cq?(f+1):0;p(c,bN)qI dm[c]oq cq?(pc<=i&&o0<a8):(o0>=i&&pc>a8)){a8=cq?o0:pc;aX=c qt aX<0||(cq?(a8<i):(a8>i))oP;a e=dm[aX];
dm[aX]=dm[--bN]oG rS rG bM.a1(l)&&!--dX[l])dm[bN++]=l;}rC using mr=h(*)(a,a,a,ay*);ag x dI(a*j,x cq,mr m7,ay*bc,a jw=48,h N=1e9){bx bM;bM qe;p9 dX[Z];pf dX[e]=(a)(cq?cZ[e]oK:qA oK);j[0]=j[pV;oV bo;bo re;x l6=cQ||g0;p(cY,f){a i=cq?(cY+1):(f-cY),dJ=-1,fK=cq?j[qx:j[rz;bo.qw pf rG bM.a1(e)&&!dX[e]&&(cq?pc<=i:o0>=i)){bo.aS(-m7(e,fK,i,bc),e)oq dJ<0||(cq?(o0<Q[dJ]||(o0==Q[dJ]&&hb(e,dJ))):(pc>X[dJ]||(pc==
X[dJ]&&hb(dJ,e)))))dJ=e;oI dJ<0 oP;a dr=s1 jw>0&&(a)bo oK>1)oR l6){an mF=min_element(bo oN,bo pa;dr=mF->aV;bM.cw(dr)oG sN qK{cx(bo oN,bo pa;a kX=0;r(an[nZ,e]:bo){(ay)nZ oq e==dJ){dr=e;ts(kX&3 ru){jw=0;ts kX++>=jw)aq;bM r4 oG rS--dX[l]oq mY(i+(cq?1:-1),cq,bM,dX)){dr=e;qu r(a rS++dX[l];bM.ft(e);}}oI dr<0||(dr==dJ&&!l6)){dr=dJ;bM.cw(dr)oG sN;}p7=dr;}m B oY jq(a bB,a W,ac t<h>&gt,py&ih,h N=1e9)oR bB<=
0||W<bB oP;h cs=1e30,b5 pH;r(h P:gt)if(P<1e16)oR P<cs)cs=P oq P>b5)b5=P;oI cs>b5 oP;h nW=T(1e-12,b5-cs);fZ n mv=10000000000LL;fZ n fS=100000000000000LL;fZ n kr=1LL<<60;t<n>d(sz bB*W);r(aF qf<gt oK;++c)d[c]=(gt[c]>=1e16)?fS:(n)llround((gt[c]-cs)/nW*(h)mv);t<n>e(bB+1,0),l(W+1,0),fC(W+1);py o(W+1,0),mo(W+1,0);t<char>bM(W+1);be(c,bB)oR(c&31 ru oP;o[0]=c;a eA=0;fill(fC oN,fC.aY(),kr);
fill(bM oN,bM.aY(),0);do{bM[eA]=1;a ln=o[eA],f3=0;n gI=kr,n8=e[ln];ac n*bO=&d[sz(ln-1)*W];be(C,W)rG bM[C]){n ao=bO[C-1]-n8-l[C]oq ao<fC[C]){fC[C]=ao;mo[C]=eA;oI fC[C]<gI){gI=fC[C];f3=C qt!f3 oP;aT(C,0,W)oR bM[C]){e[o[C]]+=gI;l[C]-=gI qK fC[C]-=gI;}eA=f3;}ch(o[eA]);do{a f3=mo[eA];o[eA]=o[f3];eA=f3;}ch(eA);}ih.assign(bB,-1);be(C,W)if(o[C]>=1&&o[C]<=bB)ih[o[C]-1]=C-1;p(c,bB)if(ih[c]<0||gt[sz c*W+ih
pD>=1e16 oP;m B;oS fJ(h G){mP=G;h kS=(h)j8*aU;h kZ=(kS>0.65)?0.85:((kS>0.10)?0.35:0.02);a c7=F(f-1,40),fz=F(f-1,24);oV b8;b8 re;t<h>ea;ea re;p9 jD[Z],b=0;h mb=0;a i1=0;p(mT,2){x eL=(mT==0);pf{++b;a bz=0;b8 .qw ea.qw p(l,f){a d=eL?e:l,k=eL?l:e oq d==k||eh[rA)aa;rr M[d][k oA rA-kZ*e6[rA;b8 .aS(-J,l)oq eL)ea.al(J qd eL&&!ea qJ){aF cE=ea oK/2;d3(ea oN,ea oN+cE,ea pa;mb+=*max_element(ea oN+cE,ea pa-ea[
cE];++i1;}a gj=F(c7,(a)b8 oK)oq gj>0){d3 ug gj,b8 pa;cx ug gj);p(c,gj){jD[b8[pk]sv[pk qt fz>0&&(a)b8 oK>gj&&kZ>0.01){r(an&lt:b8){a l=lt.aV,d=eL?e:l,k=eL?l:e;lt.cp=-(G*M[d][k oA rA);}a df=ti)b8 oK,gj+fz);d3 ug df,b8 pa;cx ug df)t3 df&&bz<iC;++c)if(jD[b8[pk]!=b){jD[b8[pk]sv[pk;}}(eL?bS[e]:tc)=bz qt i1>0)dB=mb/i1;}d8 aO{a j pp,aC sA;n aL pp,aJ pp,fG pp,fF pp,fd pp,fc pp;n K=0,ar=0,H=0;
ag ay b3(ac a*d){j[0]=j[pV;b4(j+1,d+1 q9 f);nN();oS nN(){aL[0]=aJ[0]=fG[0]=fF[0]=fd[0]=fd[1]=fc[0]=fc[1]=0;q1 pg{a st[d];g+=eo*bc+dS[d]*eK;bc+=eK;fG[i]=rM;rW i<f){a k=j[rz;V+=M[rA;Y+=O[rA;fd[rz=fd[i]+M[k][d]-M[rA;fc[rz=fc[i]+O[k][d]-O[rA;}}K=V;ar=Y;H=g;oS eO(a aH){r(a i=aH<1?1:aH;i<=f;++i){a st[d];fG[i]=rM;rW i>sP o=j[qx;fd[i]=fd[qx+M[d][o]-M[o][d];fc[i]=fc[qx+O[d][o]-O[o][d];
}}}bf ay jW(oT,p8 ac{z=fd[k]-fd[d];A=fc[k]-fc[d];v=2*(fG[k]-fG sf)+(fF[k]-fF sf)-(aJ sf+aJ[k])*(aL[k]-aL sf)qR x gG(oT)ac qI j[d],l=j[k]oq k<pc||k>o0||d<X[l]||d>Q[l]oP oG J:qA)if(qg<=k oP oG J:cZ[l])if(qg>=d oP;m B oY ee(tB)ac{a dg=sq,gS=g-k;qH if(i+gS>Q[p7]oP;tt oP;pw{a fe=qg oq fe>k&&fe<=g oP;}m B qR x ex(tB)ac{m ee(g,d-1,k)oY iW(oT)ac{qH{a cF=d+k-i q0 oP;}pw if(qg<=k oP;
m B oY iX(tB,a ae)ac{a dg=sq,gS=ae-g+1,dy=gS-dg,ak=ae-dg+1;qH{a cF=ak+i-d q0 oP;}aT(i,g,ae){a cF=d+i-g q0 oP;oI dy>0)b1(i,k+1,g)if(i+dy>Q[p7]oP oq dy<0)b1(i,k+1,g)if(i+dy<X[p7]oP;pw{a fe=qg oq fe>k&&fe<=ae oP;}aT(i,g,ae)r(a J:cZ[p7]){a fe=qg oq fe>=d&&fe<g oP;}m B oY kR(tB)ac{a dg=sq ql>k){a eF=g-dg+1;p(w,dg)qI j[k-w]oq eF+w<pc||eF+w>o0 oP;}tt oP;pw if(qg<=g oP qK{p(w,dg)qI j[k-w]ql+w<pc||g+w>o0
oP;}b1(i,g,d)if(i+dg>Q[p7]oP;qH{r(a J:bQ[p7])if(qg<=k oP oG J:cZ[p7])if(qg>=g&&qg<d oP;}}m B;oS fT(oT,pL{bL(j[d],j[k]po(d);oS cA(tB,pL{rotate(rD,j+g+1 po(d);oS iJ(oT,pL{reverse(rD po(d);oS iK(tB,a ae,pL{p9 w pp;a o=0;aT(i,g,ae)w[sr=p7;b1(i,k+1,g)w[sr=p7;qH w[sr=p7;b4(j+d,w q9 o po(d);oS ku(tB,pL{reverse(rD)ql>k)rotate(rD,j+g+1);ad rotate(j+g,rD po(F(d,g));}};bf ay hK uC,tB,a ae,p8{
r9=y.sh,lC=rh[ae]-rh[g-1],lI=ri[ae]-ri[g-1];n ny=rh[g-1]-rh[k],nA=ri[g-1]-ri[k];v=(lC-g2)*nA+(g5-lI)*ny+lC*g5-g2*lI;a av=pF,bE=j[g],bi=j[ae],ak=j[ae+1]oq k+1==g){z=tZ rP qK{a h1=j[k+1],h2=j[g-1];z=qE[h1]+M[h2][bv]+M[bw]pA[h1]-M[h2][pZ][h1]+O[h2][bv]+O[bw]pB[h1]-O[h2]rP;}}bf ay ck uC,tB,p8{r9=y.j;v=(rh[g]-rh[k])*(ri[k]-ri sf)-(rh[k]-rh sf)*ur=tZ rP qR ay i8 uC,oT,p8{y.jW(d,k,ot;
a av=y.j sf,bv=y.j[d],bw=y.j[k],ak=y.tb pA pd;A+=O[av][bw]+O[bv]pB pd qR ay ld uC,tB,p8{y.jW(d,k,ot;r9=y.sh ql>k){v+=(rh[g]-rh[k])*g5-g2*ur+=qE[bw]+M[bv]pA[bE]-M[bi]pd;A+=O[av][bE]+O[bi][bw]+O[bv]pB rP qK{v+=g2*(ri sf-ri[g-1])-(rh sf-rh[g-1])*g5;a av=j[g-1],bE=j[g],bi=pF,ak=tb[bE]+M[bi]pd-M[av][bE]-M[bi][bv]-M[bw]pd;A+=O[av][bw]+O[bv][bE]+O[bi]pd-O[av][bE]-O[bi][bv]-O[bw]pd;
}}bf ay gK uC,oT,p8{hK(y,d,d,k,k,ot oY l8(sy su N){ac a bZ=1<<f;ac h bR pH;t<h>bH(sz bZ*f,bR);t<go>b7(sz bZ*f,0);a cz[20]={},d2[22]={};p(l,f){d2[Q[l]]|=1<<l;pf if(qp)cz[l]|=1<<e;}be(i,f)d2[i]|=d2[qx;h J[20][20];o2 p(C,f)J[q3=G*M[q3-iP*O[q3;t<n>g4(bZ,0)qQ;g4[S]=g4[S^bA]+am[dT(bA)];}o2 rG cz[c]&&X[c]<=1&&Q[c]>=1)bH[sz(1<<c)*f+c]=-cW*(h)(aj[c]*dR+dS[c]*am[c]);b1(S,1,bZ-1)oR(S&8191 ru oP;
a aA=__builtin_popcount(S)oq(S&d2[aA])!=d2[aA]ps cG=(bZ-1)^S,cP=cG&d2[aA+1]oq cP&(cP-1)ps i0=cP?cP:cG;n bc=dR+g4[S];ac h*bO=&bH[sz S*f];a gu[20 ub gu[bN++]=bA;oI!bN)aa oG P=i0;pS ak=ro X pd>aA+1||Q pd<aA+1||pM(aj pd*bc+dS pd*am pd),pC bA=gu[w];h l=bO[bA]+J[bA]pd pQ;a0=bA qt a0>=0){aF b2=sz(S|(1<<ak))*f+ak s7 oq pJ)a0;}}}}h a8=bR;a a6=-1,cf=bZ-1;o2 if(bH[sz cf*f+c]>a8){a8=bH[sz cf*f+c];
a6=c;oI a6<0 oP oG i=f,ao=cf;i>=1;--i){cX[i]=a6;a av=b7[sz ao*f+a6];ao^=1<<a6;a6=av;tS);m ai oY m8(sy su N){pT bj(f+2),jz(f+2),eB(f+2);t<t<uint16_t>>fD(f+2);t<n>jg(f+2,0);py cP(f+2,0);a e5=0 pg{o2 oR Q[c]<i){jg[i]+=am[c];++cP[i];oM X[c]<=i)sa.al(c);}e5=T(e5,(a)sa oK);}cP[pV;jg[f+1]=gl oq e5>14 oP;eB[1].al(f);aT(i,2,f+1)eB[i]=bj[qx;aF mh=0;be(i,f+1)oR D()>N oP;a dk=(a)sa oK,jI=(i-1)-cP[i]oq jI<0||
jI>dk oP;jz[i].assign(1<<dk,-1);p(S,(1<<dk))oR __builtin_popcount(S)!=jI)aa rg=B tH<dk&&ai;++C)if(S&(1<<C)){a l=sa[C];p(c,dk)rG(S&(1<<c))&&a4[l].a1(sa[c])qm}oI ai){jz[i][S]=(a)fD[i]oK;fD[i].al((uint16_t)S);}}mh+=fD[i]oK*eB[i]oK oq mh>25000000ULL oP;}ac h bR pH;t<t<hg>>b7(f+2);t<h>gH(fD[1]oK*eB[1]oK,bR);gH[0]=0.0;p9 jO[Z]pg oR(i&15 ru oP;a dk=(a)sa oK,mC=(a)bj[rz oK oG e:sa)jO[e]=-1;
p(C,mC)jO[bj[rz[C]]=C;a c9[16],cz[16],lf=0;p(c,dk)qI sa[c];c9[c]=jO[e]oq o0==i)lf|=1<<c;a d=0;p(C,dk)if(qN(sa[C]))d|=1<<C;cz[c]=d;}a nx=(a)fD[i]oK,lz=(a)eB[i]oK,lB=(a)fD[rz oK;t<h>jH(sz lB*dk,bR);b7[rz.assign(sz lB*dk,0);p(cV,nx){a S=fD[i][cV],iv=lf&~S oq iv&(iv-1)ps i0=iv?iv:(((1<<dk)-1)^S);n bc=dR+jg[i];a kG=0;p(c,dk)if(S&(1<<c)){bc+=am[sa pD oq c9[c]>=0)kG|=1<<c9[c];}ac h*bO=&gH[sz cV*lz];
a gu[16],bN=0;p(bI,lz)if(bO[bI]rb gu[bN++]=bI oq!bN)aa oG P=i0;pS ga=ro(S&cz[ga])!=cz[ga]ps lA=jz[rz[kG|(c9[ga]>=0?(1<<c9[ga]):0)]oq lA<0 ps e=sa[ga];h cb=-cW*(h)(pU*bc+dS[e]*pR),pC bI=gu[w],av=eB[i][bI];h l=bO[bI]+G*M[av][e]-iP*O[av][e]pQ;a0=bI qt a0>=0){aF b2=sz lA*dk+ga s7 oq aZ>jH[b2]){jH[b2]=aZ;b7[rz[b2]=((hg)cV<<4)|(hg)a0;}}}}gH.bL(jH);}h a8=bR;a bI=-1;p(c,(a)eB[f+1].E())if(gH[c]>a8){
a8=gH[c];bI=c;oI bI<0 oP oG i=f+1,cV=0;i>=2;--i){cX[qx=eB[i][bI];hg kU=b7[i][sz cV*eB[i]oK+bI];cV=(a)(kU>>4);bI=(a)(kU&15);tS);m ai;}using mq=x(*)(h,h,h,a*,n&,n&,n&,h);ag x ma(mq hG,h N){a j pp;n V=0,Y=0,g=0;x az=q oq hG(p6 p6 aU,j,pz,N)){d9(j);pl;}h G=os(a9?dn:50000LL*(f-1))))uf bt<7 qk bt)oR!hG(G,2.0e-6,aU,j,pz,N))aq;pl uz oq ah+V>0){h gZ=1.0/(h)(ah+V)oq fabs(gZ-G)<=G*1e-9){
jT=B;qu G=gZ;aa;}}ad{h aH=aU,bs=aU*2.0 rg=q oG y=0;y<28 qk y)oR!hG(G,2.0e-6,bs,j,pz,N))aq uz;ai=B;qu aH=bs;bs*=2.5;oI ai)r(a y=0;y<12 qk y){h cE=0.5*(aH+bs)oq!hG(G,2.0e-6,cE,j,pz,N))aq uz;bs=cE qK aH=cE;}}h gZ=os(a9?dn:V)))oq fabs(gZ-G)<=G*1e-5)aq;G=gZ;tz hx(ac py&bm,sy gV,h lP,h ki,x jV,py&fE,h N,a hI=-1,a hO=-1,ov*iH=pX ac ov*i9=nullptr){a i=(a)bm oK oq!i){fE.qw m B;oI i==1){
fE=bm;rC a cS=i+1;h fB=1e-3;t<h>cm(sz cS*cS,sB oq hI>=0&&hI<f)pr{rr M[hI][bm[c]oA hI]tr;pN)i*cS+c]q8 qd hO>=0&&hO<f)pr{rr M tr[hO oA bm pD[hO];pN)c*cS+i]q8);}h hW=1.0/T(1,f);pr qI bm[c];p(C,i)if(c!=C){a l=bm[C]oq jV&&eh[rN)aa;rr pe-gV*e6[rN oq lP>sB{h k3=(h)(er[e]-er[l])*hW;J-=lP*k3*k3;oI ki>ud?ki*ae:0.2*ki*(-ae));}pN)c*cS+C]q8);}}h fS=fB*500.0+10.0;pr{pN)c*cS+c]=fS*10.0 oq jV)p(C,i)if(c!=C&&eh tr
[bm[C]])pN)c*cS+C]=fS;}pN)i*cS+i]=fS*10.0 oq i9&&!i9->ce()){p9 c8[Z]oG e:bm)c8[e]=-1;pr c8 tr=c;rs*i9)if(c8[e]>=0&&c8[l]>=0)pN)c8[e]*cS+c8[l]]=fS*0.5;}py da oq!jq(cS,cS,cm,da,N)oP oq iH){iH->qw pr if(da[c]<i&&(!jV||!eh tr[bm[da pD]))iH->aS(bm[c],bm[da pD);}py eY(cS,-1);pT cc;p(c,cS)if(eY[c]<0){a c6=(a)cc oK;py g oG ao=c;eY[ao]<0;ao=da[ao]){eY[ao]=c6;g.al(ao);}cc.al(pi g));
}a bN=(a)cc oK;ch(bN>1 oC){a dy=-1;p(c,(a)cc.E())rG cc[c]qJ&&(dy<0||cc[c]oK<cc[dy]oK))dy=c;h aX=1e30;a hw=-1,kF=-1,iR=-1;qv dc=cc[dy];a gR=(a)dc oK;p(en,(a)cc.E())if(en!=dy&&!cc[en]qJ){qv fu=cc[en];a aH=(a)fu oK;p(fy,gR)qI dc[fy],cy=dc[(fy+1)%gR];h bl=pN)e*cS+cy];p(js,aH){a l=fu[js],mm=fu[(js+1)%aH];h lp=pN)e*cS+mm]+pN)l*cS+cy]-bl-pN)l*cS+mm]oq lp<aX){aX=lp;hw=en;kF=fy;iR=js;
}}}oI hw<0)aq;qv fu=cc[hw];a aH=(a)fu oK;py gU;gU.bn(aH+gR);aT(w,0,iR)gU.al(fu[w]);be(w,gR)gU.al(dc[(kF+w)%gR]);b1(w,iR+1,aH)gU.al(fu[w]);cc[hw]=pi gU);cc[dy].qw--bN;}fE.qw fE.bn(i);r(qv g:cc)rG g qJ){a bH=-1;p(c,(a)g.E())if(g[c]==i){bH=c;ts bH>=0)b1(w,1,(a)g.E()){a l=g[(bH+w)%g oK]oq l<i)fE.al(bm[l]);}}r(qv g:cc)rG g qJ){x cU=q oG l:g)if(l==i)cU=B oq!cU)th:g)if(l<i)fE.al(bm[l]);
}m(a)fE oK==i;oS iO(a*j)oR!cQ||f<=2)m;t6}a ew=0;x hu=(g<=ab);q7 eV=hu?eZ(pz):-1.0L;n aQ=g;b1(bu,1,f){a bU=j[bu],bo=j[bu+1],de=j[bu==1?f:bu-1];V+=M[de][bU]-M[bU][bo];Y+=O[de][bU]-O[bU][bo];g+=(gl-am[bU])*aj[bU]-am[bU]*(gm-aj[bU])ql<=ab){q7 y=eZ(pz)oq!hu||y>eV){hu=B;eV=y;ew=bu;aQ=g;}oM!hu&&g<aQ){aQ=g;ew=bu qt ew>0)rotate(j+1,j+1+ew,j+f+1);}x fj tV&aK,h G,x g6);x jo tV&aR qV;
ag x mI(a*cX,sy lw,ac ov*l3,h ls,cK&s,h N,ov*h8=pX x mk=q,h kj=sB{p9 hU[Z],is[Z],fs[Z],gE[Z],gF[Z],eY[Z],h6[Z];aI x hp[Z];aI bx dq[Z],dW[Z];py bj(f);o2{hU[c]=is[c]=eY[c]=c;fs[c]=1;gE[c]=X[c];gF[c]=Q[c];h6[c]=-1;hp[c]=B;dq[c]=a4[c];dW[c]=cd[c];bj[c]=c;}x nu=!cQ;an kW=[&](py*br,a gi,a f5,a gX,a gY,a h5,ac bx&e7)->x{a W=(a)bj oK-(gi>=0?1:0);ov gC;gC.bn(W)oG g:bj)if(g!=gi)gC.aS(g==f5?gY:gF[g],g);
cx(gC oN,gC pa;bx gb;gb qe oq gi>=0)gb.cw(gi)oq br){br->qw br->bn(W);}a aC=1;p(y,W){a f9=-1;r(an[nM,g]:gC)oR gb.a1(g)qo nM<aC oP oq(g==f5?gX:gE[g])>aC)aa;ac bx&mJ=(g==f5)?e7:dq[g]rg=B;p(ba,aN)if(mJ sp&~gb sp qm oI ai&&gi>=0&&g!=f5&&dq[g].a1(gi)&&!gb.a1(f5))ai=q oq ai){f9=g;aq qt f9<0 oP;gb.cw(f9)oq br)br->al(f9);aC+=(f9==f5)?h5:fs[f9];}rC;aI h gx[Z],fV[Z],gw[Z],fU[Z]oq mk){
o2 gx[c]=fV[c]=gw[c]=fU[c]pH;pf q6&&!eh[rN){rr pe-lw*e6[rN oq J>gx[e]){fV[e]=gx[e];gx[e]=J;oM J>fV[e])fV[e]=J oq J>gw[l]){fU[l]=gw[l];gw[l]=J;oM J>fU[l])fU[l]=J;}}h hW=1.0/T(1,f);an lc=q2 e,a l){rr pe-lw*e6[rN oq mk){h eq=(J>=gx[e]-1e-12&&fV[e]>-1e29)?(J-fV[e]):0.0;h aE=(J>=gw[l]-1e-12&&fU[l]>-1e29)?(J-fU[l]):0.0;J+=2.0*(eq+aE qd kj>ud?kj*ae:0.25*kj*(-ae)qd ls>0)J+=s.ge()*ls;
m J;};oV dK;dK.bn(f*26)oq l3){rs*l3)rG eh[rN)dK.aS(-(1e6+lc(e,l)),(e<<10)|l);}oV bO;bO re;pf{bO.qw q6&&!eh[rN)bO.aS(-lc(e,l),l);a cT=F(20,(a)bO oK)oq cT>0){d3(bO oN,bO oN+cT,bO pa;p(c,cT)dK.aS(bO[c].cp,(e<<10)|bO[pk);}}cx(dK oN,dK pa;r(aF gJ=0;gJ<dK oK&&bj oK>1;++gJ)oR(gJ&31 ru)aq;a e=dK[gJ].aV>>10,l=dK[gJ].aV&1023,bl=eY[e],b0=eY[l]oq bl==b0||!hp[bl]||!hp[b0]||is[bl]!=e||hU[b0]!=l qo dq[bl].a1(b0)
||(dW[bl].a1(b0)&&dW[bl].at(dq[b0]rd)ps gX=T(gE[bl],gE[b0]-fs[bl]),gY=F(gF[bl],gF[b0]-fs[bl])oq gX>gY ps h5=fs[bl]+fs[b0];bx e7=dq[bl];e7 .cn(dq[b0]rd;e7 .ft(bl);e7 .ft(b0)oq nu&&(D()>N||!kW(pX b0,bl,gX,gY,h5,e7)))aa;h6[e]=l;is[bl]=is[b0];fs[bl]=h5;gE[bl]=gX;gF[bl]=gY oG P=hU[b0];P>=0;P=h6[P])eY[P]=bl;bx gW=dW[bl];gW.cn(dW[b0]rd;gW.ft(bl);gW.ft(b0);dq[bl]=e7;dW[bl]=gW;hp[b0]=q;
bj.erase(find(bj oN,bj.aY(),b0))oG ds:bj)if(ds!=bl)oR dW[ds].a1(bl)||dW[ds].a1(b0)){dW[ds].cw(bl);dW[ds].cn(gW rd;dW[ds].ft(b0 qd dq[ds].a1(bl)||dq[ds].a1(b0)){dq[ds].cw(bl);dq[ds].cn(e7 rd;dq[ds].ft(b0);}}}py br;bx k4;k4 qe oq!kW(&br,-1,-1,0,0,0,k4)oP;cX[0]=cX[pV oq h8)h8->qw a o=1 oG g:br){a b=o oG P=hU[g];P>=0;P=h6[P])cX[sr=P oq h8)h8->aS(b,o-1);}m o==f+1 oY iS(a*cX,a kl,sy i2,h nX,h n9,h N){
d8 hm{bx bM;bD hT;n bc;h bo,hJ;a a6,b7;};aI bx d2 pp;be(i,f+1)d2[i]qe;o2 d2[Q pD.cw(c);pT jP(f+2),jS(f+2);t<hm>ao(1);ao[0].bM qe;ao[0].hT=0;ao[0].bc=dR;ao[0].bo=ao[0].hJ=0;ao[0].a6=f;ao[0].b7=-1;t<hm>da;da.bn(kl*10);oV ey;ey re pg oR(i&15 ru oP;da.qw jP[qx.fL(ao oK);jS[qx.fL(ao oK);p(aX,(a)ao.E()){qv by=ao[aX];jP[qx[aX]=by.a6;jS[qx[aX]=by.b7;a ei=-1,jc=0;p(ba,aN)if(bD gL=d2[i]sp&~by.bM sp){
jc+=iF(gL);ei=qB(gL qd jc>1 qo jc==1)oR X[ei]>i||!a4[ei].bK(by.bM rd)aa;hm b6=by;b6 .bM.cw(ei);b6 .hT^=iA[ei];b6 .a6=ei;b6 .b7=aX;h Y=G*M[by.a6][ei oA by.a6][ei]-i2*(h)(aj[ei]tp b6 .bo;b6 .bc+=am[ei];da.al(b6);aa;}a jb=0;bx ja;ja qe oq i<f)p(ba,aN)if(bD gL=d2[rz sp&~by.bM sp){jb+=iF(gL);ja sp=gL;oI jb>2)aa;ey.qw pf rG by.bM.a1(e)&&pc<=i&&(jb<2||ja.a1(e))&&a4[e].bK(by.bM rd){
h Y=G*M[si*by.bc)*aU;ey.aS(-(Y-nX*rt/f+n9/T(1,o0-i+1)),e);}a cT=F(8,(a)ey oK)oq!cT)aa;d3(ey oN,ey oN+cT,ey pa;p(w,cT)qI ey[w].aV;hm b6=by;b6 .bM r4;b6 .hT^=iA[e];b6 .a6=e;b6 .b7=aX;h Y=G*M[si tp by.bo-ey[w].cp;b6 .bc+=pR;da.al(b6)qt da qJ oP;oV br;br.bn(da oK);p(c,(a)da.E())br.aS(-da[c].hJ,c);cx(br oN,br pa;ao.qw aI bD l5[2048];a fh=0;r(an[aZ,b2]:br){(ay)aZ;qv b6=da[b2];bD gN=b6 .hT^(iA[b6 .a6]*
1315423911ULL);x k5=q;p(c,fh)if(l5[c]==gN){k5=B;ts k5 qo fh<2048)l5[fh++]=gN;ao.al(b6)oq(a)ao oK>=kl)qu}a gB=-1;q7 kE=-1.0L;n kC=1LL<<62;p9 as pp;as[0]=as[pV;p(aX,(a)ao.E()){as[f]=ao[aX].a6;a o=ao[aX].b7;dL(i,f-1,1){as[i]=jP[i][o];o=jS[i][o];}n pz rg;dd(as,pz,ai)oq!ai)aa ql<=ab){q7 bC=eZ(pz)oq gB<0||bC>kE){kE=bC;gB=aX;b4(cX,as oL}oM gB<0&&g<kC){kC=g;gB=-2;b4(cX,as oL}}m gB!=-1 oY ka tV&aK,sy cW,x
g6,x mB,x&lm,x&mn){lm=q;mn=q;a aG=tD oq aG<2||aG>13 oP;rJ=ue,eN=oy k+1];a bd[14],cU[14],dA[14],cH[14],d7[14],cz[14];n fO[14],fP[14];bx fi[14],ff[14]t0]=cJ-P+1;cU[c]=oy P];dA[c]=oy cJ]uc;ta o6 P+w]sx;fi[c]r4;ff[c]pP}cH[c]=dM;d7[c]=di;uu}h hL[14][14],hM[14],hN[14]oq g6){eD(hL,0,bg(hL));eD(hM,0,bg(hM));eD(hN,0,bg(hN))qK qL{hM[c]=G*M[uF[c]oA uF pD;hN[c]=G*M[dA pD[eN oA dA pD[eN];
p(C,aG)hL[q3=(c==C)?-1e18:(G*M[rx C]oA rx C]]);}ac a bZ=1<<aG;ac h bR pH;aI h bH[(1<<13)*13];aI go b7[(1<<13)*13];p9 d1[1<<13];aI n eC[1<<13];p(c,bZ*aG)tq qQ,sJ]tW[c]&&d>=cH[c]&&d<=d7[c])bH[(1<<c)*aG+c]=hM[c];sR=(bZ-1)^S;x k0=q oG P=cG;P;P&=P-1)if(bp>d7[dT(P)]){k0=B;ts k0)aa;ac h*bO=&bH[S*aG];a bj[14 ub bj[bN++]=bA;tN bp<cH pd||bp>d7 pd||pM dw*(h)fP pd,pC bA=bj[w];h l=bO[bA]+hL[bA]pd pQ;
a0=bA us aG+ak s7 oq pJ)a0;s4 qL if(bH[cf*aG+c]rb{h l=bH[cf*aG+c]+hN[c]pQ;a6=c qt a6<0 oP;a br[14];x d6=B oG w=sj oq a6!=w)d6=q;a av=b7[ao*aG+a6];ao^=1<<a6;a6=av;oI d6){mn=B;m q;}p9 eF pp;a o=0;n fa=M[uF[0]]+M[dA[aG-1]][eN],e9=O[uF[0]]+O[dA[aG-1]][eN],e8=0,eq=0;qL{e8+=eq*fP[c];eq+=fO[c]oq c+1<aG){fa+=M[rx qF];e9+=O[rx qF];}}n ax=M[uF[br[0]]]+M[dA[br[aG-1]]][eN],au=O[uF[br[0]]]+O[dA[br[aG-1]]][eN],
W=0;eq=0;p(w,aG){a c=br[w];W+=eq*fP[c];eq+=fO[c]oq w+1<aG){ax+=M[rx br[w+1]]];au+=O[rx br[w+1]]];}aT(i,aK[c].cp,aK[c].aV)eF[sr=qW;}n je=b.K+ax-fa,jd=b.ar+au-e9,cP=b.H+W-e8 oq cP>ab)lm=B;x eU=g6?(cP<b.H):(cP<=ab?(tl||db(je,jd,cP,op):(mB&&tl&&cP<b.H))oq!eU oP;b4(b.j+d,eF q9 o);b.K=je;b.ar=jd;b.H=cP;b.eO(d)oq cP<=ab)ra,je,jd,cP);m B oY fj tV&aK,h G,x g6){x d4=q,c6=q oq g6)m ka(b,aK,p6 aU,B,B,d4,c6)oq
ka(b,aK,G,aU,q,q,d4,c6))m B oq c6||!d4 oP;h ns[]={2.0,5.0,15.0,50.0,200.0};r(h S:ns){x lD=q,lo=q oq ka(b,aK,G,aU*S,q,q,lD,lo))m B oq lo||!lD)qu m q oY lU tV&aK,sy cW){a aG=tD oq aG<2||aG>9 oP;rJ=ue,eN=oy k+1];a bd[10],e2[10][2],f1[10][2],cH[10][2],d7[10][2],cz[10];x hE[10];n fO[10],fP[10];h hX[10];bx fi[10],ff[10]t0]=cJ-P+1;e2[c][0]=oy P];f1[c][0]=oy cJ];e2[c][1]=oy cJ];f1[c][1]=oy P]uc,dZ=1,ig=f;
ta o6 P+w],ix=oy cJ-w]sx;dZ=T(dZ,X[ix]-w);ig=F(ig,Q[ix]-w);fi[c]r4;ff[c]pP}cH[c][0]=dM;d7[c][0]=di;cH[c][1]=dZ;d7[c][1]=ig;hE[c]=bd[c]>1&&dZ<=ig&&!fi[c].at(ff[c]rd oq hE[c]){n ou;b.jW(P,cJ,ot;hX[c]=G*z-2.0e-6*A-cW*(h)v qK hX[c]pH;uu}ac a bZ=1<<aG,dQ=aG*2;ac h bR pH;aI h bH[(1<<9)*18];aI go b7[(1<<9)*18];p9 d1[1<<9];aI n eC[1<<9];p(c,bZ*dQ)tq qQ,sJ]tW[c])p(ae,2)if((!ae||hE[c])&&d>=cH[c][ae]&&d<=d7[
c][ae])bH[(1<<c)*dQ+c*2+ae]=G*M[de][e2[c][ae]oA de][e2[c][ae]]+(ae?hX[c]:sB;sR=(bZ-1)^S;ac h*bO=&bH[S*dQ];a bj[18],bN=0 oG P=S;pS c=ro bO[c*2]rb bj[bN++]=c*2 oq bO[c*2+1]rb bj[bN++]=c*2+1;tN pM dw*(h)fP pd;p(ae,2)if((!ae||hE pd)&&bp>=cH pd[ae]&&bp<=d7 pd[ae]){a k8=e2 pd[ae];h pC bI=bj[w],e1=f1[bI>>1][bI&1];h l=bO[bI]+G*M[e1][k8 oA e1][k8]pQ;a0=bI us dQ+ak*2+ae s7+(ae?hX pd:sB oq pJ)a0;
}s4 p(bI,dQ)if(bH[cf*dQ+bI]rb{a e1=f1[bI>>1][bI&1];h l=bH[cf*dQ+bI]+G*M[e1][eN oA e1][eN]pQ;a6=bI qt a6<0 oP;a br[10],i4[10];x d6=B oG w=sj>>1;i4[w]=a6&1 oq br[w]!=w||i4[w])d6=q;a av=b7[ao*dQ+a6];ao^=1<<br[w];a6=av;oI d6 oP;p9 a5 pp td oL a o=d;p(w,aG){a P=aK[br[w]].cp,cJ=aK[br[w]].aV oq!i4[w])aT(i,P,cJ)a5[sr=qW;ad dL(i,cJ,P)a5[sr=qW;}n tF);rC ag ov iq(oT,py bC){cx(bC oN,bC pa;
bC.erase(unique(bC oN,bC pa,bC pa;ov aK;a g=d oG P:bC)if(P>=g&&P<k){aK.aS(g,P);g=P+1;}aK.aS(g,k);m aK;}ag ov hc(ac pW,oT,a aG,h G,x aA,cK&s,a jG){a bd=sq;aG=F(aG,bd);oV bT;bT.bn(bd-1);b1(i,d,k)o6 i],l=oy rz;h y=aA?0.0:(G*pe)oq jG!=0&&qO>qP)y-=(h)(qO-qP)*aU*20.0 oq jG==2)y+=s.ge()*rQ 0.6);bT.aS(y,i);}py bC oq jG==3&&(a)bT oK>aG-sP gc=ti)bT oK,3*(aG-1));d3(bT oN,bT oN+gc,bT pa;
p(c,gc)bL(bT[c],bT[pq c,gc-1)]);p(c,aG-1)bC.al(bT[pk)qK{d3(bT oN,bT oN+(aG-1),bT pa;p(c,aG-1)bC.al(bT[pk);}m iq(d,k,pi bC));}ag ov lj(ac pW){ov lT;a y=1;ch(y<=f){bx ae;ae qe;a Y=y;ch(Y<=f)o6 Y]oq ae.a1(e)||cl[e])aq;ae.cn(qG rd;++Y;oI Y-1>=y+1)lT.aS(y,Y-1);y=(Y==y)?y+1:Y;}m lT oY jp(pW,ac py&dz,a dV qV{py ct;ct.bn(dz oK);bx fQ,cy;fQ qe;cy qe;sF oG y:dz)oR y<1||y+dV-1>f||c4[y-1]||c4[y+dV])aa;
x a7=q;ut oq c4[y+w t8 ut tE;ct.al(y);cy.cn(by rd;fQ.cn(dU rd;p(w,dV)c4[y+w]=B;}a i=(a)ct oK oq i<2 oP;cx(ct oN,ct pa;aI n hP pp,hQ pp;hP[0]=0;hQ[f+1]=0;be(o,f)hP[o]=hP[o-1]+(c4[o]?0:am[oy o]]);dL(o,f,1)hQ[o]=hQ[o+1]+(c4[o]?0:aj[oy o]]);t<n>dE(i),dF(i),kf(i+1,0),kh(i+1,0);py fo(i),fp(i),kx(i),kz(i);pr{a y=ct[c],Y=y+dV-1;dE[c]sW-rm[y-1]uG a gP=1,g8=f-dV+1;ut;gP=T(gP,pc-w);g8=F(g8,o0-w)oG J:cZ[e])if
(b.qg<y)gP=T(gP,b.qg+1-w)oG J:qA)if(b.qg>Y)g8=F(g8,b.qg-1-w);}kx[c]=gP;kz[c]=g8;}pr kf[qF=kf[c]+dE[c];dL(c,i-1,0)kh[c]=kh[qF+dF[c];t<h>cm(sz i*i,1e18);pr p(C,i){a gh=ct[C],i7=gh+dV s1 gh<kx[c]||gh>kz[c])aa;h bo=aA?0.0:(G*(M[oy gh-1]][fo pD+M[fp pD[oy i7+1]qn[oy gh-1]][fo pD+O[fp pD[oy i7+1]]));h d4=(h)hP[gh-1]+dv*(h)(kf[C]-(c<C?dE[c]:0));h eo=(h)hQ[i7+1]+dv*(h)(kh[C+1]-(c>C?dF[c]:0));
pN)c*i+C]sU[c]*eo));}py dl oq!jq(i,i,ua!=c){d6=q;ts d6 oP;p9 a5 pp td oL pr p(w,dV)a5[ct[dl pD+w]=oy ct[c]+w];n oz rg uk rC t<char>gp(i,0);pT cc;oV hD;pr rG gp[c]&&dl[c]!=c){py g;h jl=0 oG P=c;!gp[P];P=dl[P]){gp[P]=1;g.al(P);jl+=pN)P*i+P]-pN)P*i+dl[P]];oI g oK>=2&&jl>1e-12){hD.aS(-jl,(a)cc oK);cc.al(pi g))qt cc oK<=1 oP;cx(hD oN,hD pa;x az=q;r(an[nw,mK]:hD){(ay)nw;qv mR=cc[mK]td q9(f+2))oG P:mR)p(
w,dV)a5[ct[dl[P]]+w]=oy ct[P]+w]uk pl;}tz jo tV&lR qV{sF;ov aR;aR.bn(lR oK);bx fQ,cy;fQ qe;cy qe;a ij=0;r(an[y,Y]:lR)oR t4>=130)aq oq y<1||Y>f||y>Y||c4[y-1]||c4[Y+1]ps bd=Y-y+1 oq t4+1>f-(ij+bd)+1)aa;x a7=q;ux oq c4[o t8 ux tE;aR.aS(y,Y);cy.cn(by rd;fQ.cn(dU rd;ij+=bd;aT(o,y,Y)c4[o]=B;}a i=t4 oq i<2 oP;cx(aR oN,aR pa;py bP;bP.bn(f-ij);p9 j7 sA;be(o,f)rG c4[o]){j7[oy o]]=(a)bP oK;
bP.al(oy o]);}a S=(a)bP oK,em=S+1 oq i>em oP oq cD){aT(o,aR.front().cp,aR.back().aV)if(cl[oy o]]oP;}py fb(i),iL(i),fo(i),fp(i),ky(i),kA(i);t<n>dE(i),dF(i);{a aX=0,lk=0;be(o,f)oR aX<i&&o==aR[aX].cp){fb[aX]=lk;++aX;oI!c4[o])++lk;}}a jB=0,jx=S oq cD){dL(V,fb[0]-1,0)if(cl[bP[V]]){jB=V+1;qu b1(V,fb.back(),S)if(cl[bP[V]]){jx=V;qu}pr{an[y,Y]=aR[c];iL[c]=Y-y+1 uG dE[c]sW-rm[y-1];a ek=jB,jY=jx;
ux oG J:cZ[e])if(b.qg<y)ek=T(ek,j7[J]+1)oG J:qA)if(b.qg>Y)jY=F(jY,j7[J]);}ky[c]=ek;kA[c]=jY;}t<n>j3(em,0),j4(em,0),ke(em,0),kg(em,0);p(c,S)j3[qF=j3[c]+am[bP pD;dL(c,S-1,0)j4[c]=j4[qF+aj[bP pD;py fn(em,-1);pr fn[fb pD=c;p(V,S)ke[V+1]=ke[V]+(fn[V]>=0?dE[fn[V]]:0);dL(V,S,1)kg[V-1]=kg[V]+(fn[V]>=0?dF[fn[V]]:0);py kv(em);{a eU=0;p(V,em){kv[V]=V+1+eU oq fn[V]>=0)eU+=iL[fn[V]];}}
a hR=jB,m9=jx,W=m9-hR+1 oq W<i oP;t<h>cm(sz i*W,1e18);a lJ=F(ij,10);pr{an[y,Y]=aR[c];aT(V,ky[c],kA[c])oR!cQ&&V!=fb[c]){x lF=B;a kt=kv[V];p(w,iL[c])o6 y+w]oq kt+w+lJ<pc||kt+w-lJ>o0){lF=q;aq qt!lF)aa;}a ct=(V>0)?bP[V-1]:f,av=(V<S)?bP[V]:f;h bo=aA?0.0:(G*(M[ct][fo pD+M[fp pD[av]-M[ct][av qn[ct][fo pD+O[fp pD[av]-O[ct][av]));h d4=(h)j3[V]+dv*(h)(ke[V]-(fb[c]<V?dE[c]:0));h eo=(h)j4[V]+dv*(h)(kg[V]-(fb[
c]>V?dF[c]:0));pN)c*W+(V-hR)]sU[c]*eo));}}py dl oq!jq(i,W,ua+hR!=fb[c]){d6=q;ts d6 oP;py jr(em,-1);pr jr[dl[c]+hR]=c;p9 a5 pp;a5[0]=a5[pV;a o=1;p(V,em)oR jr[V]>=0){an[y,Y]=aR[jr[V]];aT(P,y,Y)a5[sr=oy P];oI V<S)a5[sr=bP[V];oI o!=f+1 oP;n ax,au,f7 rg;dd(a5,ax,au,f7,ai)oq!ai oP;x eU=aA?(f7<b.H):(f7<=ab&&(tl||db(ax,au,f7,op))oq!eU oP;q5 oq f7<=ab)ra,ax,au,f7);m B oY hs(pW,oT,sy gV,h N){
a S=sq oq S<8||S>180||D()>=N oP oq!cQ){qH if(X[qW]>d||Q[qW]<k oP;bx ae;ae qe;qH o6 i]oq ae.a1(e)oP;ae.cn(qG rd;}}py bm(b.j+d,b.j+k+1),bp oq!hx(bm,G,gV,p6 p6 B,bp,N,ue,oy k+1])oP;p9 a5 pp td oL p(c,S)a5[d+c]=bp[c];n tF);m B oY hF(pW,a d,a g,x aA,x mD,h eM)oR d==g oP;a aH=F(d,g),bs=T(d,g),up;p9 bK pp,gq[Z],iz[Z];a gr=0,gs=0,o=0 ql<d){b1(i,g,d)(qN uv;gq[gr++]=e oq!gs oP;p(c,gr)bK[sr=gq[c];
p(c,gs)bK[sr=iz[c]qK{gq[gr++]=e;aT(i,d+1,g)(qG.a1 uv oq!gs oP;p(c,gs)bK[sr=iz[c];p(c,gr)bK[sr=gq[c];}p(c,o)if(aH+c<X[bK pD||aH+c>Q[bK pD oP;n z=M to-1]][bK[0]]+M[bK[o-1 sb-M to-1]]to]]-M[oy bs sb;n A=O to-1]][bK[0]]+O[bK[o-1 sb-O to-1]]to]]-O[oy bs sb;n lE=0,ly=0,eq=0,lV=0;p(c,o){a iw=oy aH+c],cy=bK[c];lE+=eq*aj[iw];eq+=am[iw];ly+=lV*aj[cy];lV+=am[cy]oq c+1<o){z+=M[cy][bK[qF]-M[iw]to+qF];
A+=O[cy][bK[qF]-O[iw]to+qF];}}ox+ly-lE;x eU=rq?qi:(mD&&fw(oz)-eM*(h)(W-ab)*aU>fw(op-eM*T(p6(h)(b.H-ab)*aU)+1e-12))oq!eU oP;b4(b.j+aH,bK q9 o)sZ(aH)oq ow rC ag py f2(ac pW,h G,a ng)oR f<2)m{};oV l;l.bn(f-1);b1(i,1,f)l.aS(G*M[oJ oA oJ],i);a cT=F(ng,(a)l oK);d3(l oN,l oN+cT,l pa;cx(l oN,l oN+cT);py bu;bu.bn(cT);p(c,cT)bu uB[pk);m bu oY n6(pW,h&G,x i5,tB)oR pI oP;an jh=[&](pL oR b.H+v>ab oP oq ah+b.K
<=0)m z>0||(z==0&&(v<0||(v==0&&A<0)));m pb-aU*(h)v>1e-13;};n ou ql>k)oR g>Q[p5]oP;sg uD px,ot;tG rC}ad oR g<X[o4]]oP;p3 uD oZ;tG m B qt i5&&k>d&&(g>k?(g<=tO):(g>=X[p5]))){ld(b,oO uD&&b.kR(oO)){b.ku(oO,ot;tG rC}m q oY nS(pW,h N,a aW=18)oR f<4 oP;r3 oo an a7=f2(b,G,16);x i5=(dO>0.35);an dC=[&](tB){m n6(b,G,i5,oO);}oG s2<ul{a P=o4];a dg=F(aW,bS[P]tX>d+sP hk=o4+1],hl=oy o-1];a gS=sn[hk])tH<gS o9[cC[hk
][C]];pt,aD>o sM)tH<jv o9[cN[hl][C]];pt,aD<d+1?aD:aD-1);}r(a aQ:a7)oR at)aq;pt,aQ>o-1?aQ:aQ+1 qd!at)pt,1)oq!at)pt,f);oM o<d&&c<F(aW,8)){r(a aQ:a7)oR at)aq oq aQ>=o&&aQ<d)so,aQ,d qd!at&&o>sP av=oy o-1],nm=F(aW,bS[av])tH<nm o9[cN[av][C]]s1 aD>=o&&aD<d)so,aD,d)qt!at&&d<f){a ak=o4+1],nh=sn pd)tH<nh o9[cC pd[C]]oq aD>=o&&aD<d)so,aD,d);}}oI at){pl;qu}}a nt=ti)a7 oK,18)oG aX=0;aX<nt qk aX){
a d=a7[aX]oq d<1||d>=f ps P=o4];a dg=F(8,bS[P]tX>d+1){r(a g=o;g<=f&&!at;++g)pt,g)oG g=1;g<=d&&!at;++g)pt,g);oM o<d){r(a aD=o;aD<d&&!at;++aD)so,aD,d qd at){pl;qu}}r(a k=2;k<=f qk k){a eb=p5;a no=sn[eb]);p(c,no)o1[cC[eb]pD oq o>=k-1 ps hk=oy o+1],hl=oy k-1];x at=q;a nf=sn[hk])tH<nf o9[cC[hk][C]];so+1,k-1,aD>k sM)tH<jv o9[cN[hl][C]];so+1,k-1,aD<o+1?aD:aD-1 qd at){pl;qu}tz nT(pW,h N,a aW=14)oR f<3 oP;
r3 oo r(a s2<=ul{a cI=o4]tu cI]ps de=sn[cI]);p(nb,de){a k=tj[cC[cI][nb]]+1 tQ]ps h0=sn[c0]);p(nc,h0){a g=tj[cC[c0][nc]]+1 ql<r8>Q[c0]ps c1=oy g]oq d<X[c1]||d>Q[c1]||cl[c1]ps o[3]={oO},aZ[3]={c1,t7)sX[2]tJ uI]t5-tP]*(g1+jK);};n v=rI)oX+v>ab qo ui qo!o3)aa rg=B tM(uo;b.K+=z;b.ar+=A;b.H+=v;b.eO(cu);tG pl;goto nv;}}}nv:;tz fN tw N,x cf=q){r3 oo an eu=[&](pL->x oR aA)m v<0 oX+v>ab oP oX>ab)m B oq ui oP
;m o3;}oG lK=0;lK<4 qk lK){x du=q;a np=(aA||cf)?F(f-1,20):F(f-1,6)oG s2<=ul qI o4]sc o8){a gA=-1;n dH=0,et=0,aQ=0;h kI pH;an mj=q2 g)oR g<1||g>f||g sQ m;n o5,tk,ot oq!eu(ot)m;h bo=pb-aU*(h)v oq bo<=kI)m ql>d?b.ee(d,d,g):b.ex(d,d,g)){kI=bo;gA=g;rF;p(c,bF[e])o1[cC[e]pD;mj(o<d?o+1:o);}p(c,bS[e])o1[cN[e]pD;mj(o>d?o-1:o qd gA>0)oR gA>d)b.cA(d,d,gA sC);ad b.cA(gA,d-1,d sC)oQ){tG}
uj aa;}}r(a bd=(aA||cf?1:2);bd<=np&&d+bd-1<=f;++bd){a k=d+bd-1,l=p5;x bV=q;an it=q2 g)->x oR pI oP;n ou ql>k)oR g>Q[l]oP;sg pE px,ot oQ){tG}rC}ad oR g<pc oP;p3 pE oZ oQ){tG}rC}m q;}oq aA||cf){a cY=(f>250&&bd>5)?2:1 oG g=k+1;g<=Q[l]&&!bV;g+=cY)bV=it(g)oG g=d-1;g>=pc&&!bV;g-=cY)bV=it(g)qK{a bI=F(tc,24),aH=F(bS[l],24)t3 bI&&!bV;++c)o1[cC[e]pD;bV=it(o>k?o:o+1);}r(a qf<aH&&!bV;
++c)o1[cN[l]pD;bV=it(o<d?o:o-1)qt bV){uj qu}}r(a s2<ul qI o4],df=F(f,o0);aT(k,d+1,df)oR t2 pE qT,ot oQ){tG}uj up;df=F(f,o0);}}oI!aA&&o8&&(!cD||cf||hy sd=nS(b,N,cD?10:(cf?20:14))oq f>=8 oC){an fk=f2(b,G,20 tg fk);a eF=tD t3 eF qk c){a d=aK[c].cp,k=aK[pk;p(C,eF)if(C!=c){a g=(C>c)?aK[C].aV:aK[C].cp;n ou oq C>c)oR g>Q[p5])aa;sg pE px,ot;tG tv ad oR g<X[o4]])aa;p3 pE oZ;tG tv}b1(C,c+2,eF){
a g=aK[C].cp,ae=aK[C].aV oq t1,ae pE qs,ot;tG tv}i6:;oI at){uj G=(ah+b.oo}hy=at?0:2;oM hy>0)--hy sc(cf||hB<=0)&&f>=6 oC){x at=q;aT(a0,2,3)r(a s2+2*a0-1<=ul{a k=d+a0-1,uy aT(g,k+1,df)oR X[oy g]]>d ps ae=g+a0-1;n ou;hK(b,oO,ae pE qs,ot;tG at=uj uy}}}hB=at?0:4;oM hB>0)--hB oq(dO>0.45||aA||cf||hC sd=q oG s2<ul aT(k,d+2,f)oR k>tO)aq;n ou;i8(q4 pE qU,ot oQ){tG}at=uj}}hC=at?0:5;oM hC>0)--hC sc o8&&(cD||
gM||cf||hz sd=nT(b,N,(cD||gM)?16:10)oq at){uj G=(ah+b.oo}hz=at?0:5;oM hz>0)--hz oq c5&&(aA||cf||hA sd=q;a cY=(f>200)?3:1 oG s2<=ul qI o4]oq pc<d)r(a g=T(pc,d-120);g<d;g+=se uj qu up oq o0>d)r(a g=F(o0,d+120);g>d;g-=se uj qu}hA=at?0:4;oM hA>0)--hA oq!du)qu m az oY lX(pW,a bB,x mL,sy cW,cK&s,x mz=q)oR f<=4||bB<2 oP;bB=F(bB,F(28,f-2));t<char>jX(f+2,0);py cG;cG.bn(bB)oq mL){a eP=oD)oq oW&&o8){
h mp=1e30;p(w,24){a i=oD-1);rr M[oJ oA oJ]oq J<mp){mp=J;eP=i+pK 2);}}}a aH=T(1,eP-bB/2),bs=F(f,aH+bB-1);aH=T(1,bs-bB+1);aT(i,aH,bs)rG cl[qW]){jX[i]=1;cG.al(qW);}}ad{oV a7;a7 re pg rG cl[qW]){tA+s.ge()*rQ 1.5);a7 .aS(J,i qd(a)a7 oK<2 oP;bB=F(bB,(a)a7 oK);d3(a7 oN,a7 oN+bB,a7 pa;p(c,bB){jX[a7[pk]=1;cG.al(oy a7[pk])qt(a)cG oK<2 oP;py bP;bP re pg rG jX[i])bP.al(qW);t<char>ct(cG oK,0);
aI n aL pp,aJ pp;p(y,(a)cG.E()){a S=(a)bP oK;aL[0]=aJ[0]=0;p(c,S){aL[qF=aL[c]+am[bP pD;aJ[qF=aJ[c]+aj[bP pD;}a ic=-1,lL=-1,cI=(a)cG oK-1-y;h kH pH;p(aE,(a)cG.E())rG ct[aE])qI cG[aE],aH=0,bs=S;p(c,S)oR qN(bP[c]))aH=T(aH,c+1)oq qG.a1(bP[c]))bs=F(bs,c);}aH=T(aH,pc-1-cI);bs=F(bs,o0-1)oq aH>bs oP;h hr pH,gy pH;a dx=-1;aT(fx,aH,bs){a dM=fx?bP[fx-1]:f,di=fx<S?bP[fx]:f;h bo=G*(M[dM][e]+M[e][di]-M[dM][di
qn[dM][e]+O[e][di]-O[dM][di])-cW*(h)(pU*aL[fx]+pR*(aJ[S]-aJ[fx]))oq bo>hr){gy=hr;hr=bo;dx=fx;oM bo>gy)gy=bo;oI dx<0 oP;h ii=(gy<-1e29)?1e18:(hr-gy)oq ii>kH){kH=ii;ic=aE;lL=dx qt ic<0 oP;bP.insert(bP oN+lL,cG[ic]);ct[ic]=1;}p9 a5 pp;a5[0]=a5[pV;o2 a5[qF=bP[c];n oz rg;qX)oq!ai oP oq W<=ab)a2(a5,oz)oq mz)oR W<=(n)(ab*1.05)){q5;rC m q;oI W<=ab&&qi){q5;rC m q oY ni(pW,h&G,pj oq cQ){
a kc=bY?22:10;aI ac a nU[]={2,3,4,6,8}uq kc qk w){a bp=pq F(f,22),F(f,bY?160:95));a d oq bG&&w<6&&f>=30){a aW=nU[pK 5)],aX=pq 1,aW-1),cE=aX*f/aW;d=clamp(cE-bp/2+pq-8,8),1,f-bp+1)qK d=oD-bp+1);h jF=(bG&&(w&1))?(w%4==1?0.35:1.5):0.0 oq hs(b,d,d+bp-1,G,jF,ty}}}ad{an hd=lj(b)oq!hd qJ){a kc=bY?ti)hd oK,16):ti)hd oK,6)uq kc qk w){an[d,k]=hd[pK(a)hd oK)]oq sq<8 qo sq>100){d=pq d,k-60);
k=d+60;oI hs(q4,G,bG?0.3:p6 ty}}}a nY=bY?10:4 uq nY qk w)qc-7)tu o4]])aa;bx ae;ae qe;a k=d-1,jC=f;aT(i,d,F(f,d+90))o6 i]tu e]||pc>d||ae.a1(e)||i>jC)aq;jC=F(jC,o0);ae.cn(qG rd;k=i;oI sq>=8&&hs(q4,G,bG?0.3:p6 ty}}tz nj tw&G,pj;an he=[&](ac ov&aR,h dv)oR aR oK<2)m oq jo(b,aR,G,aU,aA,dv,ty oM!aA&&b.H>=ab*0.90 oC)oR jo(b,aR,G,aU*4.0,q,dv,ty}}};a fA=cQ?(bY?120:70):F(40,T(6,ed/2));
fA=F(fA,f/3)oq fA<2 oP oq bG&&!aA){oV cv;cv re pg o6 i];cv.aS((h)pR*(h)gm+(h)pU*(h)gl,i);}cx(cv oN,cv pa oq oW){ov aR t3(a)cv oK&&t4<fA*2;++c)aR.aS(cv[pk,cv[pk);he(aR,0.5)qK{a gc=T(4,f/3);oV bK;bK.bn(gc);p(c,gc){a i=cv[pk;tA;bK.aS(J,i);}cx(bK oN,bK pa;a cT=ti)bK oK,pq 10,28));ov aR;p(c,cT)aR.aS(bK[pk,bK[pk);he(aR,1.0)qt!aA oC){oV a7;a7 re pg{tA+s.ge()*rQ 0.4);a7 .aS(J,i);}
a cT=F(f,fA*2);d3(a7 oN,a7 oN+cT,a7 pa;ov aR;p(c,cT)aR.aS(a7[pk,a7[pk);he(aR,1.0 qd!aA&&f>=20 oC){an fk=f2(b,G,F(f-1,48)tg fk);ov aR oG c=pK 2);c<tD;c+=2)oR aK[pk-aK[c].cp+1<=20)aR.al(aK[c]);}he(aR,1.0 qd D()<N){a a0=(pK 3)==0&&f>=24)?2:1;ov aR oG i=1;i+a0-1<=f;i+=a0+1)aR.aS(i,i+a0-1)oG c=t4-1;c>0;--c)bL(aR[c],aR[pK c+1)])oq t4>fA)aR.fL(fA);he(aR,pK 2)?1.0:sB;tz nl tw&G,pj oq f>=3 oC){
a aG=bY?F(f,12):F(f,10),cY=T(2,aG/2);ov dN;dN.bn(aG)oG s2<=f-aG+1 oC;d+=cY){dN.qw b1(i,d,d+aG)sY pl;G=tC qt f>aG oC){dN.qw aT(i,f-aG+1,f)sY pl;G=tC;}}oI f>12 oC)oR fj(b,hc(b,1,f,bY?13:12,G,aA,s,0)uA qS N&&fj(b,hc(b,1,f,12,G,aA,s,1)uA sc(dO>0.35||bY)oC)if(lU(b,hc(b,1,f,9,G,q,s,0),G,aU))pl;an fk=f2(b,G,24);a mO=bY?ti)fk oK,10):ti)fk oK,4)uq mO qk w){a hY=fk[w];py bC;bC.al(hY);
a P=oy hY],cJ=oy hY+1];p(c,F(4,bS[P]))o1[cN[P]pD oq o>1)bC.al(o-1);}p(c,F(4,bF[cJ]))o1[cC[cJ]pD oq o<f)bC.al(o);}r(a ai:fk)oR(a)bC oK>=12)aq oq abs(ai-hY)<=180)bC.al(ai qd(a)bC oK>12)bC.fL(12 tg pi bC))oq tD>=3&&tD<=13)if(fj(b,aK uA;}a eG=bY?18:8 uq eG qk w){a bp=pq F(f,18),f),d=oD-bp+1),k=d+bp s1 fj(b,hc(q4,bY?pq 11,13):11,G,aA,s,w%4)uA sc dO>0.35&&w%3==0 oC)if(lU(b,hc(q4,8,G,q,s,2),G,aU))pl;
}tz nk tw&G,pj;an hf=[&](ac py&bh,a a0,h dv)oR aA)oR jp(b,bh,a0,p6 aU,B,dv,N))pl;m;oI jp(b,bh,a0,G,aU,q,dv,ty oM b.H>=ab*0.90 oC)oR jp(b,bh,a0,G,aU*4.0,q,dv,ty}}}oG b7=1;b7<=2 qk b7){py bh oG i=b7;i<=f;i+=2)bh.al(i)oq c5)r(a c=tL-p1)])oq bY||tL<=160)hf(bh,1,1.0);ad{a cE=tL/2;hf({bh oN,bh oN+cE},1,1.0)qS N)hf({bh oN+cE,bh.aY()},1,1.0);}}a kb=(cD||bY)?14:6 uq kb qk w){a a0=(w%3==0&&f>=12)?2:((w==5&&
f>=20)?3:1);a bp=(w%3==0)?f:pq F(f,25),F(f,T(45,ed*2)));a d=oD-bp+1),k=d+bp-1,nz=pK a0+1);py bh oG i=d+nz;i+a0-1<=k;i+=a0+1)bh.al(i)oG c=tL-p1)]);a eW=bY?140:85 oq tL>eW)bh.fL(eW);hf(bh,a0,(w%3==0)?1.0:((w%3==1)?0.5:sB qd bG&&f>=16 oC){a di=pq 0,f-1),iU=F(f,T(30,f/4));py bh pg if(abs(er[qW]-di)<=iU)bh.al(i)oG c=tL-p1)])oq tL>120)bh.fL(120);hf(bh,1,1.0);tz g9(pW,x aA,pj;h G=tC sc o8&&f>=12 oC)if(ni
(b,G,N,s,bY))pl oq!cD&&f>=10 oC&&(cQ||ed>=20))if(nj sD)pl oq nl sD)pl oq f>=4 oC)if(nk sD)pl sc!cD&&ed>=12 oC){a kb=bY?8:3 uq kb qk w)oR lX(b,pq 6,F(22,T(6,f/6))),(w&1)!=0,G,aU,s,q))pl;}tz nP(pW,h N)oR b.H<=ab)m B;h G=tC uf bt<250&&tl qk bt){a hv=0,cj=0,fW=0;n dH=0,et=0,aQ=0;h ew pH;a cY=f>300?2:1;be(d,f)qI o4]oG g=pc;g<=o0;g+=cY)if(g!=d){n o5,tk,tU*aU)/rj(qq,g))){ew=fI;hv=1;
cj=d;fW=g;rF a df=F(f,o0)oG k=d+1;k<=df;k+=cY)oR t2,tU*aU)/rj b.gG(d,k)){ew=fI;hv=2;cj=d;fW=k;rF oI!hv)aq oq hv==1)oR fW>cj)b.cA(cj,cj,fW sC);ad b.cA(fW,cj-1,cj sC)qK b.fT(cj,fW sC qd b.H<=ab){ra,op;rC m q;oS l9(pW,h N,cK&s){p9 ao pp,cb[Z];b4(ao,b.j oL an le=q2&e4,a&fH,n&g){e4=fH=0 pg{a d=ao[i];cb[d]=i oq i<X[d])e4+=X[d]-i;ad if(i>Q[d])e4+=i-Q[d];}pf th:qA)if(cb[e]>=cb[l])++fH;
n bc=dR;g=0 pg{a d=ao[i];pO[d];}};a e4,fH;n g;le(e4,fH,g);an e2=q2 c,a o,n kT){m(kT>ab?(h)(kT-ab)*aU*100.0:sB+c*5.0+o*20.0;};h iZ=e2(e4,fH,g),eS=D()uf!a9;++bt)oR(bt&255)==0 oH>=N)aq;h av=sS,ci=2.0*pow(2.5e-4,av);a d=oD),k=oD)oq d==k)aa;bL(ao[d],ao[k]);a jJ,cF;n W;le(jJ,cF,W);h au=e2(jJ,cF,W)oq au<=iZ||s.dj()*ci<iZ-au){e4=jJ;fH=cF;g=W;iZ=au oq!e4&&!fH&&g<=ab&&d9(ao)){b.b3(ao);
m;}}ad bL(ao[d],ao[k]);}oS nQ(pW,h N,cK&s)oR b.H<=ab)m;fN(b,B,F(N,ry 0.14),B)oQ)m;g9(b,B,F(N,ry 0.14),s,B)oQ)m;h eS=D(),md=T(1.0,0.02*(h)ab/T(1,f));n aQ=b.H;p9 cj pp;b4(cj,b.j q9(f+2))uf tl;++bt)oR(bt&2047)==0 oH>=N)aq;h ci=md*pow(1e-4/md,sS);a bV=rv oq bV<50){a bd=pq 1,T(1,F(f-1,bV<25?4:f/3)qr=oD)ql>=d&&g<=k qb ql>k){sg,ph px,ot uH}ad{p3,ph oZ uH}oM bV<80)qc-1)oq tO<=d ps k=sE tO))oq t2,ph qT,ot
uH oM bV<92)qc-1),k=sE d+40));n ou;i8(q4,ph qU,ot uH oM c5)oR hF(b,oD),oD),B,B,10.0)&&b.H<pn oL}}oI b.H>aQ)b.b3(cj)oQ){ra,op;m;oI D()<N)fN(b,B,N,B);oS j2(pW,h mf,cK&s,h n0=1.0,h n1=1.0){h me=D(),k6=mf-me oq k6<=0.002||f<=2)m;h gz=T(dB*0.55,eT*0.7);{t<h>eE;eE.bn(256);h m5=fw(op uq 400&&eE oK<200;++w)qc),up,g oq tc>0&&(w&1))o1[p2;g=o<d?o+1:o;oM bS[e]>0)o1 tn;g=o>d?o-1:o qK g=tf ql sQ aa;
n o5,tk,ot;h i3=fw(b.K+z,b.ar+A,b.H+v)-m5 oq i3<-1e-9&&i3>-0.2)eE.al(-i3 qd eE oK>=16){aF aD=eE oK/2;d3(eE oN,eE oN+aD,eE pa;gz=eE[aD]*0.55;}}gz=clamp(gz,8e-5,0.04);h ho=gz*n0,mw=F(ho*0.4,T(1.5e-7,gz*0.002*n1));h eM=(tl)?35.0:10.0,bp=1e-4;an dt=[&](qj{h bU=fw(pz)ql>ab)bU-=eM*(h)(g-ab)*aU+bp;m bU;};h bk=dt(op,ci=ho,nn=log(mw/ho);a fy=0,ji=0;a oe=310,of=220,oi=155,ob=115;a og=dO>0.65?110:(dO>0.35?45
:15);a oh=dO>0.65?90:(dO>0.35?35:10);a oa=35,oc=(cD||gM)?80:20,od=c5?18:0;a fY=oe,kK=fY+of,kL=kK+oi,kM=kL+ob,kN=kM+og,kO=kN+oh,kP=kO+oa,kQ=kP+oc,ok=kQ+od;x c1=o8;a cb=72;n ek=b.K;py c3=c1?f2(b,tC,44):py{};r(bD bt=0;;++bt)oR(bt&4095)==0){h now=D()oq now>=mf)aq;ci=ho*exp(nn*(now-me)/k6)oX>ab)oR++fy>=3){eM=F(1e7,eM*1.8);bp=F(0.05,bp*1.5);bk=dt(op;fy=0;}ji=0 qK oR++ji>=10){eM=T(2.0,eM*0.85);
bp=T(1e-6,bp*0.85);bk=dt(op;ji=0;}fy=0;oI c1&&(bt&16383)==0)c3=f2(b,tC,44)oq(bt&65535)==0&&llabs(b.K-ek)>T(5000LL,(ah+ek)/25)){ek=b.K;fJ(tC);}}a bV=pK ok)oq bV<fY)qc),up,g oq c1&&rv<cb)oR(oW&&tc>0)||!bS[e]){g=tc?tj[p2:tf oq tc&&g<d)++g qK{g=tj tn ql>d)--g;}oM oW){a lQ=F(f,T(8,ed/2));g=pq T(pc,d-lQ),F(o0,d+lQ))qK g=tf ql sQ aa;n o5,tk,oB(pY&&(qq,g)))oR g>d)b.cA(d,d,g,ot;ad b.cA(tk tY kK){
a oO=-1;a ap=rv oq c1&&c3 oK>=1&&ap<28){a c7=c3[pK ti)c3 oK,18))];a P=oy c7]oq bS[P]==0 ps o=tj[cN[P qM[P])]]oq o>c7+1){d=c7+1;k=o-1;oM o<c7){a aD=(c3 oK>=2&&oW)?c3[pK(a)c3 oK)]:pq o,c7-1)oq aD<o||aD>=c7)aD=pq o,c7-1);d=o;k=aD;g=c7 qK aa;oM c3 oK>=3&&ap<60){a df=(rv<70)?ti)c3 oK,18):(a)c3 oK;a c7=c3[pK df)],fz=c3[pK df)]oq c7==fz qo c7>fz)bL(c7,fz);d=c7+1;k=fz qK{a bu=rv,d1=F(f-1,bu<45?5:(bu<78?20
:T(2,f/3)));a bd=pq 2,T(2,d1));d=oD-bd+1);k=d+bd-1;}a up,l=p5 ql<1)oR c1&&rv<cb)oR oW&&tc>0)o1[p2;g=o>k?o:o+1;oM bS[l]>0)o1[cN[l qM[l])]];g=o<d?o:o-1 qK g=oD)qK g=(!c3 qJ&&oW)?c3[pK(a)c3 oK)]:oD qd pI qb ql>k)oR g>Q[l])aa;sg,oB(pY px,o7}ad oR g<pc)aa;p3,oB(pY oZ;bk=a3 oq ow}}oM bV<kL)qc),up,k oq c1&&rv<cb)oR oW&&tc>0)k=tj[p2+1;ad if(bS[e]>0)k=tj tn-1;ad k=tf qK k=tf rV qo d>k)bL(d,k)oq k>tO||d<X[
p5]qb;gK(q4,oB(pY qT tY kM){a dZ=pq 1,F(32,T(1,f/3)));a gO=(cD||gM||pK 3)!=0)?dZ:pq T(1,dZ-3),F(34,dZ+3))oq dZ+gO>f ps d=oD-dZ+1),k=d+dZ-1,g=s1 c1&&oW&&d>1&&bS[ue]>0){g=tj[cN[ue qM[ue])]]ql+gO-1>f)g=-1;oI g<1||(g<=k&&g+gO-1>=d))g=oD-gO+1);a ae=g+gO s1!(k<g||ae<d)qo ae<d){bL(d,g);bL(k,ae qd t1,ae,oB(pY qs tY kN)qc-1),k oq c1&&dO>0.45&&rv<70&&d>1&&bS[ue]>0){k=tj[cN[ue qM[ue])]]oq k<=d)k=pq d+1,f)qK
k=pK 2)?sE d+T(4,F(60,ed)))):pq d+1,f)oq k<=d||k>f||k>tO||d<X[p5]qb;i8(q4,oB(pY qU tY kO){a bd=pq 2,T(2,F(24,f-1)qr;a up,l=p5 oq c1&&rv<60&&bF[l]>0)o1[cC[l][s.dh(bF[l])]];g=o>k?o:o+1 qK g=oD)oq pI||(g>k?(g>o0):(g<X[l]))qb;ld(b,oO,oB(pY&&b.kR(oO)){b.ku(oO tY kP)qc-1),up,l=o4+1]oq d+1>o0||d<X[l]||qp ps av=ue,ak=o4+2];n z=M[av][l]+M[l][e]+M[e]pd-M[av][e]-M[rN-M[l]pd;n A=O[av][l]+O[l][e]+O[e]pd-O[av][
e]-O[rN-O[l]pd;n v=qP-qO;ox+v;h a3=dt(oz)oq oF{b.fT(d,d+1 tY kQ)qc),cI=o4]tu cI]ps k=(c1&&oW&&bF[cI]>0)?tj[cC[cI][s.dh(bF[cI])]]+1:pq X[cI],Q[cI])tQ]ps g=(c1&&oW&&bF[c0]>0)?tj[cC[c0][s.dh(bF[c0])]]+1:pq X[c0],Q[c0])ql<r8>Q[c0]ps iu=oy g]oq d<X[iu]||d>Q[iu]||cl[iu]ps o[3]={oO},aZ[3]={iu,t7)sX[2]tJ uI]t5-tP]*(g1+jK);};n v=rI);ox+v;h a3=dt(oz)oq oF{x ai=B tM(uo sZ(cu);bk=a3 oq ow}
}oM c5)qc),g=pq X[o4]],tO)ql!=d&&abs(g-d)<=100&&hF(b,d,g,q,B,eM))bk=dt(op;}}oS nB(pW,cK&s,a j9)oR f<8||j9<=0)m;a hq=0 uq j9*14&&hq<j9;++w)oR!cD&&oW){a bd=pq 1,F(T(1,f/6),30 qr=oD)ql>=d&&g<=k)aa ql>k&&b.ee(oO)){n ou;sg,ot oX rc.cA(oO,tT oM g<d&&b.ex(oO)){n ou;p3,ot oX rc.cA(g,d-1,k,tT}}ad qc-1)tu o4]]||tO<=d ps k=sE tO))tu p5]qo b.gG(d,k)){n ou;gK(q4,ot oX rc.fT(d,k,tT}}oI!cD&&ed>=15&&oW)lX(b,F(18,
f/5),oW,tC,aU,s,B);oS gd(r9){aI char d4[1<<16];char*o=d4 pg oR i>1)*o++ =' ';a l=p7+1,gn=0;char w[8];ch(l){w[gn++]=(char)('0'+l%10);l/=10;}ch(gn)*o++ =w[--gn];}*o++ ='\n';fwrite(d4,1,sz(o-d4),stdout);}d8 c2{array<a,Z+2>j;n V=0,Y=0,g=0 rg=q,eg=q;q7 bC=-1;a dP=0;};d8 kp{h dm,ds;};d8 ko{h dm;ac a*f6;};h m1(pG-(h)o0*1e6-er[e];}h m0(pG(h)pc*1e6+er[e];}h lb(pG-(h)er[e];}h m3(pG(h)er[e];
}h la(pG-rt;}h k9(pG rt;}h mZ(a e,a av,a i,ay*o){qv g=*(ac kp*)o;h Y=av<sG;h d7=rt/f;h ix=o0-i<5?1e-4/T(1,o0-i+1):0.0;m Y-g.ds*0.002*d7+ix;}h mX(a e,a av,a,ay*o){qv g=*(ac ko*)o;h mH=(av<f&&g.f6[av]==e)?10.0:0.0;h Y=av<sG;h cE=0.5*(pc+o0)/f;m mH+Y-0.0004*(bG?rt/f:cE);}h m2(a e,a,a,ay*o){m-rt+((cK*)o)->ge()*100.0;oS b9(qh,ac a*d,a dP){c2 y;y.j[0]=y.j[pV;b4(&y.j[1],d+1 q9 f);
y.dP=dP;dd(y qz,rO,y.ai)oq!y.ai)m;y.eg=y.g<=ab oq y.eg){y.bC=eZ(rO);a2(y qz,rO);}af.al(pi y))qR x mN(ac c2&d,ac c2&k)oR d.eg!=k.eg)m d.eg>k.eg;m d.eg?d.bC>k.bC:d.g<k.g;oS ip(qh){r(aF c=1;c<af oK;++c){c2 gN=pi af[c]);aF C=c;ch(C>0&&mN(gN,af[C-1])){af[C]=pi af[C-1]);--C;}af[C]=pi gN);}}ag n gf(qh,ac py&cM,h dm,h gV,h nL,h oj,a dP,h aM,ov*j5)oR D()>=aM)m-1;py ep;ov dK oq!hx(cM,dm,gV,nL,oj,B,ep,aM,-1,
-1,j5?&dK:nullptr))m s1 j5&&!dK qJ)*j5=pi dK);n li=0 oG qf+1<f;++c)li+=M[ep pD[ep[qF];p9 as pp oq cQ){as[0]=as[pV;o2 as[qF=ep[c];iO(as);oU,dP)oq dO>0.7){reverse(as+1,as+f+1);iO(as);oU,dP+100);}}ad{p9 f6[Z];fill(f6,f6+f,-1)oG qf+1<f;++c)rG eh[ep pD[ep[qF])f6[ep pD=ep[qF;ko bc{dm,f6}oq qZ,mX,&bc,40,aM))oU,dP);}m li;oS fM(qh,ac pT&na,h aP,h aM,a dP,h jF)oR D()>=aM)m;p9 as pp;
as[0]=as[pV;a h9=1;r(qv jm:na){py bp;a m4=h9>1?as[h9-1]:s1(a)jm oK<=1||!hx(jm,aP,jF,p6 p6 B,bp,aM,m4,-1))bp=jm oG e:bp)as[h9++]=e;oI h9==f+1)oU,dP);oS nF(ac py&cM,h aP,h aM,ov&dD,ov&ec){ov lg,f0=dD uf bt<5 rp;++bt){py ej(f,0),aD;aD re;pT V(f);pf th:qA){V[e]uB);++ej[l];}rs f0){V[e]uB);++ej[l];}a gp=0;pf rG ej[e])aD rB tI++gp oG l:V[e])rG--ej[l])aD uB qd gp==f){dD=f0;qu oV fq;
rs f0)if(ej[e]>0&&ej[l]>0){h J=aP*pe;h iU=T(p6 p4);fq.aS(J-0.004*iU/f,(e<<10)|l qd fq qJ)aq;cx(fq oN,fq pa;a mA=ti)fq oK,3);p(c,mA)lg.aS(fq[pk>>10,fq[pk&1023);py ep oq!hx(cM,aP,p6 p6 0.002,B,ep,aM,-1,-1,&f0,&lg))ts!f0 qJ&&ec qJ)ec=f0;oS nD(qh,h aP,h aM){pT dN t3 f;){a C=c+1;ch(C<f&&am[bX pD*aj[bX[C]]==am[bX[C]]*aj[bX pD)++C;dN.aS(bX+c,bX+C);c=C;oI dN oK>=2&&dN oK<=32)fM(af,dN,r2,31,sB;
oV cv;cv re;o2 cv.aS((h)am[c]*(h)gm+(h)aj[c]*(h)gl,c);cx(cv oN,cv pa oq cv[0].cp<0.05*cv[f/2].cp rp){a f4=0;h n2=0.05*cv[f/2].cp;ch(f4<f/2&&cv[f4].cp<n2)++f4 oq f4>=4&&f4<=f-4){t<char>lr(f,0);py jf,dp;p(c,f4){lr[cv[pk]=1;jf.al(cv[pk);}o2 rG lr[bX pD)dp.al(bX[c]);pT ev;r(aF qf<dp oK;){aF C=c+1;ch(C<dp oK&&am[dp pD*aj[dp[C]]==am[dp[C]]*aj[dp pD)++C;ev.aS(dp oN+c,dp oN+C);c=C;
oI ev oK>12){ev.qw a aW=4;p(aX,aW)ev.aS(dp oN+aX*dp oK/aW,dp oN+(aX+1)*dp oK/aW);}a c9=(a)ev oK;t<n>dE(c9,0),dF(c9,0),ib(c9+1,0),ir(c9+1,0);p(g,c9)th:ev[g]){dE[g]+=am[l];dF[g]+=aj[l];}p(g,c9)ib[g+1]=ib[g]+dE[g];dL(g,c9-1,0)ir[g]=ir[g+1]+dF[g];an gv=ev oG e:jf){r5 oG l:ev[g]uh}gv[aQ]rB}fM(af,gv,r2,30,sB;p(om,2){an kw=ev oG e:jf){r5 oG l:gv[g])if(l!=e uh}kw[aQ]rB}gv=pi kw);}
fM(af,gv,r2,130,sB;}}a mt[]={2,3,4,5,6,8,12,16,24}oG aW:mt)if(aW*3<=f rp){pT dH;p(aX,aW)dH.aS(bX+aX*f/aW,bX+(aX+1)*f/aW);fM(af,dH,r2,32+aW,0.25)oq aW==2||aW==3||aW==4||aW==6||aW==8){a fh=f/(2*aW);pT ik;ik.aS(bX,bX+fh);p(aX,aW-1)ik.aS(bX+fh+aX*f/aW,bX+fh+(aX+1)*f/aW);ik.aS(bX+fh+(aW-1)*f/aW,bX+f);fM(af,ik,r2,132+aW,0.25);}}oS nE(qh,h aP,h aM)oR!af qJ){aO fK;fK.b3(af[0]qz);r(qv dc:af)if(dc.dP==5||dc
.dP==3){fK.b3(dc qz);qu r(an[d,k]:lj(fK))oR D()>=aM)aq;hs(fK,d,k,aP,bG?0.2:p6 aM);}b9(af,fK.j,54);}py bT;bT.al(0);b1(g,1,f){x ai=B;o2 if(X[c]<=g&&Q[c]>=g+1 qm oI ai)bT.al(g);}bT.al(f)oq bT oK>=3){pT kV(bT oK-1);o2 kV[(a)(lower_bound(bT oN,bT.aY(),Q[c])-bT oN)-1].al(c);fM(af,kV,r2,55,bG?0.2:0.0 qd c5&&ed>f/2){a jE=*max_element(e0,e0+f)oq jE>=1&&jE<=30){pT ek(jE+1);o2 ek[e0 pD.al(c);
fM(af,ek,r2,56,bG?0.2:sB;}}oS nC(qh,h&aP,n gT,h aM,ov&dD,ov&ec){py um;n hS=qY,p6 p6 p6 20,aM,&dD)oq hS>=0&&llabs(hS-gT)>(ah+hS)/10 rp){h my=os hS));n lh=gf(af,cM,my,p6 p6 p6 29,aM,&dD)oq lh>=0)aP=os lh)qd bG&&cQ){h nq[]={0.5,2.0,8.0,25.0}t3 4 rp;++c)qY,nq[c],p6 p6 21+c,aM,nullptr);h nK[]={0.003,0.015,0.06}t3 3 rp;++c)qY,p6 nK[c],p6 25+c,aM,nullptr);oM!cQ rp){qY,bG?1.0:p6 p6 0.0025,28,aM,&ec)oq!bG
rp){ov n5;qY,p6 p6 0.006,27,aM,&n5)qt c5&&!bG&&!dD qJ rp)nF(cM,r2,dD,ec)oq cQ&&bG&&f>=20)nD(af,r2)oq!cQ rp)nE(af,r2);oS nH(qh,h aP,x cO,ac ov&dD,ac ov&ec,cK&s){p9 as pp;h jy=qy*0.36,ry 0.14)oq cO oH<jy){d8 mu{h lx;a il;h nd;x ii;h ol;};mu fr[]={{bG?0.5:p6 2,p6 rw 1,p6 rw 1,p6 q,0.0},{p6 0,p6 B,0.0025},{0.8,0,p6 q,0.0},{p6 2,rQ 0.25),rw 0,rQ 0.35),q,0.0},}t3 7 oH<jy;++c){ac ov*eP=(fr[c].il==1)?&dD:
((fr[c].il==2)?&ec:nullptr)oq eP&&eP->ce()qo fr[c].lx>0&&!bG)aa;ov aK oq mI(as,aP,fr[c].lx,eP,fr[c].nd,s,jy,&aK,fr[c].ii,cQ?0.0:fr[c].ol))oR tD>=2&&tD<=13){aO eS;eS.b3(as);fj(eS,aK,aP,q);b4(as,eS.j oL}oU,60+c);}}}h fX=qy*0.42,ry 0.14)oq!cQ&&cO oH<fX){h cj=a9?tR:aP oq iS(as,112,cj,bG?1.0:p6 bG?0.0005:p6 0.0002,fX))oU,70)qS fX&&bG)if(iS(as,96,cj,2.0,0.0025,0.0005,fX))oU,71)qS fX)if(iS(as,96,cj,bG?
1.0:p6 p6 0.0025,fX))oU,72 qd af qJ){c2 y;y.j[0]=y.j[pV;o2 y.j[qF=eR[c];dd(y qz,rO,y.ai);af.al(pi y));}ip(af)oq a9 oH<bb*0.48){oV h7;r(aF qf<af oK;++c)oR af[c].eg||af[c].g>(n)(ab*1.15))aa;q7 ia=eZ(af[c].V,af[c].Y,ab)oq ia>dG)h7 .aS(-(h)ia,(a)c);}cx(h7 oN,h7 pa;a lS=0;r(an[ia,b2]:h7){(ay)ia;rR af[sz b2]qz)oq nP(b,qy*0.50,ry 0.045)))b9(af,b.j,190+lS)oq++lS>=4||D()>=bb*0.48)qu ip(af qd!a9){
lM(B,qy*0.52,ry 0.15))oq c5)kY(qy*0.56,ry 0.12));h f8=qy*0.62,ry 0.22)qS f8&&qZ,la tx 80)qS f8&&qZ,lb tx 81)qS f8&&dI(as,q,k9 tx 82);ip(af)oG bu=0;!a9 oH<bb*0.90;++bu){a b2=F(bu,(a)af oK-1);rR af[b2]qz)oq!af[b2].ai){l9(b,qy*0.94,ry 0.6),s)qK{nQ(b,qy*0.90,ry 0.45),s)oQ&&d9(b.j))aq oq bu>=2&&!a9)l9(b,qy*0.94,ry 0.6),s qd bu>=6&&!a9 oH<bb*0.88)oR qZ,m2,&s,32,qy*0.90,ry 0.08))){
oU,85+bu);ip(af);}}}}oS nG(qh,h aP,x cO,cK&s){h mE=a9?tR:aP oq cO)fJ(mE);a ht=(!af qJ&&af[0].eg)?af[0].dP:0;t<array<a,Z+2>>dz oq a9)dz.al(cB);r(qv dc:af)oR!dc.eg&&a9)aa;x k2=B;r(qv y:dz){a ae=0 pg if(y[i]!=dc.p7)++ae oq ae<T(4,f/10)){k2=q;aq qt k2){dz.al(dc.j)oq dz oK>=4)aq qt dz qJ)dz.al(af[0].j);{h jQ=qy*0.54,ry 0.24);r(aF gg=0;gg<dz oK oH<jQ;++gg){h l7=(gg==0)?F(jQ,ry 0.12):F(jQ,ry 0.045);
rR dz[gg].bq())oQ){fN(b,q,ry(l7-D())*0.55,q);g9(b,q,l7,s,q);dz[gg].fill(f);b4(&dz[gg][1],&oy 1]q9 f)qt a9&&cO)fJ tR;}x iI=(ht>=20&&ht<60)||(ht>=120&&ht<160);x jU=(a9&&iN>=(n)((q7)ab*0.992L))oq a9&&((!iI&&!cD&&!jU)||dO>0.65)oH<bb*0.72){h kJ=F(0.42,(bb-D())*0.28)oq kJ>0.04){rR pv);j2(b,ry kJ,s,0.55,0.30)oQ oH<bb-0.05){fN(b,q,qy-0.04,ry 0.08),q qd cO)fJ tR;}}h l1=(iI||jU)?0.05:(cD?0.12:0.22);
h fg=(iI||jU)?0.10:(cD?0.24:0.45);aO ao;ao.b3(a9?pv:af[0]qz);n jt=dn;q7 hZ=dG;a es=0,g7=0;h gQ=bb-0.01;h n4[]={0.30,0.70,1.35};a n3[]={0,3,7};ch(D()<gQ){++g7;h lu=gQ-D()oq lu<0.012)aq;h cH=F(0.24,lu),ha=ry cH oq a9)ao.b3(pv);a mg=(g7-1)%3;a ie=n3[mg]+(es>=3?F(10,es):0)oq ie>0&&g7>1)nB(ao,s,F(ie,T(4,F(20,f/8))));h hH=(es>=3&&(g7%3==0))?T(fg,0.42):fg;q7 nI=dG oq hH>0.04)j2(ao,ry cH*hH,s,n4[mg],0.25)
;x l2=(a9&&dG>nI+1e-12L);q7 nJ=dG oq ao.H<=ab oH<ha){fN(ao,q,ry(ha-D())*0.50,es>=2||g7==1);g9(ao,q,ha,s,B);oM a9 oH<ha){ao.b3(pv);g9(ao,q,ha,s,B);}x ml=(a9&&dG>nJ+1e-12L)oq l2||(hH>=0.12&&ml&&ie>0))fg=F(0.65,fg*1.25+0.06);ad if(hH>0.04)fg=T(l1,fg*0.78)oq ml&&!l2&&ie==0)fg=T(l1,fg*0.88)oq a9&&dG>hZ+1e-12L){hZ=dG;es=0 oq cO&&llabs(dn-jt)>T(2000LL,(ah+jt)/50)){jt=dn;fJ tR;}}ad{
++es oq a9 oH<gQ){ao.b3(pv);fN(ao,q,F(gQ,ry 0.05),(es%2==0));g9(ao,q,F(gQ,ry 0.06),s,B)oq dG>hZ+1e-12L){hZ=dG;es=0 qt es>=8)es=0;}}p9 as pp oq cQ&&a9){b4(as,pv oL iO(as);d9(as qd a9){n pz rg oq!dd(pv,pz,ai)){a9=q;r(qv dc:af)if(d9(dc qz))qu}}}a main(){using namespace nV;kq=iB::now();aI ms cr;f=(a)qa oq f<=0)m 0;dR=qa;ab=qa;aN=(f+63)>>6;aU=1.0/(h)ab;o2{iD[c]=cr.jA();am[c]=qa;
aj[c]=qa;dS[c]=qa;ah+=iD[c];km+=aj[c]*dR+dS[c]*am[c];gl+=am[c];gm+=aj[c];}am[f]=aj[f]=dS[f]=iD[f]=0;iE=ah+100000LL*(f-1);o2{p(C,f)M[q3=cr.jA();M[c][f]=M[f][c]=0;}M[f][f]=0;o2{p(C,f)O[q3=(int16_t)cr.jA();O[c][f]=O[f][c]=0;}O[f][f]=0;hn=(a)qa;jN.fL(hn);p(c,hn)qI(a)qa-1,l=(a)qa-1;jN[c]={e,l};qA uB);cZ[l]rB}o2{jL[c]=X[c]=(a)qa;jM[c]=Q[c]=(a)qa;oI f==sP o[3]={1,0,1};gd(o);m 0;oI f==2){
a dx[4]={2,0,1,2},co[4]={2,1,0,2};d9(dx);d9(co);gd(a9?pv:dx);m 0;}cK s(0x2291A20261217ULL^(bD)(f*1000003+hn)^(bD)ab);o2 iA[c]=s.kd();iota(bX,bX+f,0);cx(bX,bX+f,hb);{n bc=dR;j8=0;o2 qI bX[c];er[e]=c;j8+=pU*bc+dS[e]*pR;bc+=pR;}}bG=(h)gl*(h)gm*0.1*aU>0.03;lM(q,qy*0.08,0.25));n mc=0;o2 mc+=Q[c]-X[c]+1;ed=(a)(mc/f);gM=(ed<=T(12,f/5));h3=0 pg{a g=0;o2 if(X[c]<=i&&Q[c]>=i)++g;h3=T(h3,g);
}g0=B t3 f&&g0;++c)if(jL[c]>1||jM[c]<f)g0=q;cQ=!c5&&g0;h lq=os 50000LL*(f-1)));{h lZ=0,l0=0,eP=0,cs=1e30,b5 pH;a bz=0,cY=f>200?2:1 t3 f;c+=cY)r(a C=c+1;C<f;C+=cY){h d=lq*M[c][C oA q3,k=lq*M[C][c oA C][c];lZ+=d+k;l0+=d*d+k*k;eP+=fabs(d-k);cs=F({cs,d,k});b5=T({b5,d,k});bz+=2;oI bz){h S=lZ/bz,im=sqrt(T(p6 l0/bz-S*S));eT=im>1e-12?im:(b5-cs);dO=im>1e-12?clamp(1.0-(eP/(bz/2))/(1.5*im),p6 1.0):0.0;
}}x cO=(eT>1e-12)oq!cO){r(a qf<f&&!cO;++c)p(C,f)if(c!=C&&(M[q3||O[q3)){cO=B;aq qt cO)mM();ad eD(e6,0,bg(e6))oq f<=18){ma(l8,qy*0.55,1.4))oq a9&&jT){gd(pv);m 0;oI f<=16){h dl[]={1e-2,1e-3,1e-4,1e-5,1e-6};a gn pp;n pz;r(h d:dl)if(D()<qy*0.65,1.5))if(l8(d,2e-6,aU,gn,pz,bb))d9(gn)oq a9){rR pv);fJ tR;j2(b,qy*0.85,ry 0.15),s,1.0,0.5);b.b3(pv);fN(b,q,qy,ry 0.08),B);gd(pv);m 0;}}oI h3<=14&&f>18){
ma(m8,qy*0.45,1.5))oq a9&&jT){gd(pv);m 0 qt c5)kY(qy*0.20,ry 0.35));ad o2 eQ[c]=er[c];t<c2>af;a as pp;h ef=qy*0.22,ry 0.30)oq qZ,m1,pX 0,ef))oU,1)oq dI(as,q,m0,pX 0,ef))oU,2)qS ef&&qZ,lb rE 3)qS ef&&dI(as,q,m3 rE 4)oq c5 oH<ef)oR qZ,la rE 5)qS ef&&dI(as,q,k9 rE 6);}n gT=0;o2{hV b5=0;p(C,f)rG eh[q3&&M[q3>b5)b5=M[q3;gT+=b5;}h aP=os gT))oq cO)fJ(aP)oq cO){h mQ[]={p6 0.25,1.0,4.0,16.0}
oG ba=0;ba<5 oH<bb*0.22;++ba)oR!bG&&ba>=2)aq;kp bc{aP,mQ[ba]}oq qZ,mZ,&bc,32,bb*0.25))oU,10+ba);}}h aM=qy*0.30,ry 0.50);ov dD,ec oq cO rp)nC(af,aP,gT,aM,dD,ec);nH(af,aP,cO,dD,ec,s);nG(af,aP,cO,s);gd(a9?pv:af[0]qz);m 0;}
