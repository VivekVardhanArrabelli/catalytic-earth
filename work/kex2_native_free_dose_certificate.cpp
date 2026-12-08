/* Standalone finite interval certificate for common Kex2 reporter endpoints.
   Compile: g++ -O3 -std=c++17 ce27_lead_exact.cpp -o ce27-check
   Run: ./ce27-check center, or ./ce27-check rounded
   Unsupported fast-math optimizations must not be used. */
#include <cstdio>
#include <cmath>
#include <vector>
#include <array>
#include <algorithm>
#include <cstdlib>
#include <cstdint>
#include <limits>
#include <string>
#include <cassert>
using namespace std;
using R=double;using I=long long;using H=__int128_t;
constexpr double inf=numeric_limits<double>::infinity();
struct W{R l,h;}; R dn(R z){return nextafter(z,-inf);}R up(R z){return nextafter(z,inf);}
R pm(R a,R b){return (a==0||b==0)?0:a*b;}R lo_mul(R a,R b){return max(0.,dn(pm(a,b)));}R hi_mul(R a,R b){return up(pm(a,b));}
R lo_div(R a,R b){return max(0.,dn(a/b));}R hi_div(R a,R b){return up(a/b);}
W add(W a,W b){return {max(0.,dn(a.l+b.l)),up(a.h+b.h)};} W mul(W a,W b){return {lo_mul(a.l,b.l),hi_mul(a.h,b.h)};}W divp(W a,W b){return {lo_div(a.l,b.h),hi_div(a.h,b.l)};}W con(I n){return {double(n),double(n)};}W frac(I n,I d){return divp(con(n),con(d));}
// -log(m) for 1/2 <= m <= 1, evaluated by positive atanh series.
W neglog(R m){if(m==1)return {0,0};W z=divp({dn(1-m),up(1-m)},{dn(1+m),up(1+m)}),z2=mul(z,z),s{0,0},t=z;for(int n=0;n<22;n++){s=add(s,divp(t,con(2*n+1)));t=mul(t,z2);}R rem=hi_div(t.h,lo_mul(45.,dn(1-z2.h)));s.h=up(s.h+rem);return mul(con(2),s);}
constexpr int G0=2048, G1=512;W H0[G0/2+1],H1[56][G1+1];
void tables(){W l2=neglog(.5);for(int i=0;i<=G0/2;i++){W x={R(i)/G0,R(i)/G0},a=con(1),s={0,0};for(int n=0;n<65;n++){s=add(s,divp(a,con(n+1)));a=mul(a,x);}s.h=up(s.h+hi_div(a.h,lo_mul(66.,dn(1-x.h))));H0[i]=s;}
 for(int e=0;e<=55;e++)for(int j=G1/2;j<=G1;j++){R m=R(j)/G1,y=ldexp(m,-e);if(y==1){H1[e][j]=con(1);continue;}H1[e][j]=divp(add(neglog(m),mul(l2,con(e))),{dn(1-y),up(1-y)});}}
R gg(R x,bool upper){if(x<=0)return 1.;if(x>=1)return inf;if(x<=.5){int j=int(x*G0);if(upper&&R(j)/G0<x)j++;return upper?H0[j].h:H0[j].l;}int exponent;R m=frexp(1-x,&exponent);int n=int(m*G1);assert(-exponent>=0&&-exponent<=55&&n>=G1/2&&n<G1);return upper?H1[-exponent][n].h:H1[-exponent][n+1].l;}
constexpr I CS=10000000,LS=100000000; constexpr int NW=13;constexpr I weights[NW]={0,120,250,400,500,600,700,800,850,900,940,975,1000};
struct L{I a,b,c;};struct V{I u,v,d;L prev;};struct P{V vs[28];int n;bool center;};
I norm(I a){return a<0?-a:a;} H side(const V &v,L l){return H(l.a)*v.u+H(l.b)*v.v-H(l.c)*v.d;}
V meet(L m,L l){H d=H(m.a)*l.b-H(l.a)*m.b, u=H(m.c)*l.b-H(l.c)*m.b, v=H(m.a)*l.c-H(l.a)*m.c;assert(d!=0);if(d<0)d=-d,u=-u,v=-v;assert(d<=INT64_MAX && u<INT64_MAX && u>INT64_MIN && v<INT64_MAX && v>INT64_MIN);return {I(u),I(v),I(d),m};}
void exactclip(P &p,L l){if(!p.n)return;P r;r.n=0;r.center=p.center&&(l.a+l.b<=l.c);V a=p.vs[p.n-1];H da=side(a,l);for(int j=0;j<p.n;j++){V b=p.vs[j];H db=side(b,l);if((da>0)!=(db>0)){V v=meet(b.prev,l);if(da>0)v.prev=l;r.vs[r.n++]=v;}if(db<=0)r.vs[r.n++]=b;a=b;da=db;}assert(r.n<27);p=r;}
// A,B are already lower bounds, C an upper. u,v are nonnegative. Componentwise
// outward quantization makes the integer half-plane a superset.
void boundclip(P &p,R A,R B,R C){if(!p.n)return;R s=max({1.,fabs(A),fabs(B),fabs(C)});I ai=I(floor(dn(dn(A/s)*LS))),bi=I(floor(dn(dn(B/s)*LS))),ci=I(ceil(up(up(C/s)*LS)));exactclip(p,{ai,bi,ci});}
P original;void shapes(){original.n=4;original.center=true;original.vs[0]={0,0,1,{-1,0,0}};original.vs[1]={2,0,1,{0,-1,0}};original.vs[2]={2,3,1,{1,0,2}};original.vs[3]={0,3,1,{0,1,3}};exactclip(original,{-5,0,-1});exactclip(original,{5,0,9});for(auto [num,den]:array<pair<int,int>,2>{{{1,8},{8,1}}}){exactclip(original,{20*(den+num),-87*den,87*num});exactclip(original,{-87*(den+num),20*den,-20*num});}}
struct Costs{I c[NW];bool ok;};
void cpoint(Costs &t,const V &v){I a=norm(v.u-v.d),b=norm(v.v-v.d);for(int j=0;j<NW;j++){H w=(H(a)*weights[j]+H(b)*(1000-weights[j]))*CS/(H(1000)*v.d);if(w<t.c[j])t.c[j]=I(w);}}
void pcost(P &p,Costs &t){if(!p.n)return;t.ok=true;if(p.center){fill(t.c,t.c+NW,0);return;}V a=p.vs[p.n-1];for(int j=0;j<p.n;j++){auto b=p.vs[j];cpoint(t,b);I au=a.u-a.d,bu=b.u-b.d,av=a.v-a.d,bv=b.v-b.d;if((au>0&&bu<0)||(au<0&&bu>0))cpoint(t,meet(b.prev,{1,0,1}));if((av>0&&bv<0)||(av<0&&bv>0))cpoint(t,meet(b.prev,{0,1,1}));a=b;}}
struct Box{W a[6];int depth;};W k[6],K[6],rp[4],rm[4],rk[4],mk[4];W blank,censor,ec,kt;int nbin=5;bool rounded=false;double extra=1;
void initmodel(){k[0]=con(21);k[1]=con(45);k[2]=con(23);k[3]=con(31);k[4]=frac(19,100);k[5]=con(18);K[0]=con(13);K[1]=con(17);K[2]=frac(39,10);K[3]=con(150);K[4]=con(55);K[5]=con(800);int pa[4]={1000,1000,820,360},ma[4]={10000,11620,9280,3810};for(int i=0;i<4;i++){int ep=rounded&&i?5:0,em=rounded&&i?5:0;rp[i]={frac(pa[i]-ep,1000).l,frac(pa[i]+ep,1000).h};rm[i]={frac(ma[i]-em,10000).l,frac(ma[i]+em,10000).h};if(i&&extra!=1){rp[i]={lo_div(rp[i].l,extra),hi_mul(rp[i].h,extra)};rm[i]={lo_div(rm[i].l,extra),hi_mul(rm[i].h,extra)};}rk[i]=divp(rp[i],k[i]);mk[i]=divp(rm[i],k[i]);}blank=frac(31,50);censor=divp(frac(1,500),blank);ec=divp(censor,k[4]);kt=frac(351,18400);}
Costs row(int i,const Box &b,I ud,I vd,int bins){Costs t;t.ok=false;fill(t.c,t.c+NW,INT64_MAX/100);auto [x,y,p,q,h,a]=b.a;P base=original;exactclip(base,{-CS,0,ud-CS});exactclip(base,{CS,0,CS+ud});exactclip(base,{0,-CS,vd-CS});exactclip(base,{0,CS,CS+vd});
 if(i==2){boundclip(base,a.l,-1,0);boundclip(base,-a.h,1,0);}if(i==5){boundclip(base,-hi_mul(kt.h,a.h),1,0);pcost(base,t);return t;}
 if(i==4){R g=gg(hi_mul(censor.h,x.h),true);R slope=hi_mul(hi_mul(hi_mul(ec.h,K[i].h),q.h),g);boundclip(base,1,-slope,hi_mul(ec.h,p.h));pcost(base,t);return t;}
 R xpmin=lo_mul(rp[i].l,x.l),xpmax=hi_mul(rp[i].h,x.h),xmmin=lo_mul(rm[i].l,y.l),xmmax=hi_mul(rm[i].h,y.h);R fbase=max({blank.l,xpmin,xmmin});if(fbase>1)return t;R fl=fbase;for(int j=0;j<bins;j++){R fh=j+1==bins?1.:fbase+(1.-fbase)*R(j+1)/bins;assert(fh>=fl);R g0=gg(lo_div(xpmin,fh),false),g1=gg(hi_div(xpmax,fl),true),m0=gg(lo_div(xmmin,fh),false),m1=gg(hi_div(xmmax,fl),true);if(isinf(g0)||isinf(m0)){fl=fh;continue;}R pc=lo_div(rk[i].l,fh),mc=lo_mul(lo_div(mk[i].l,fh),h.l);P r=base;
 boundclip(r,-1,lo_mul(lo_mul(lo_mul(pc,K[i].l),q.l),g0),-lo_mul(pc,p.l));if(isfinite(g1)){pc=hi_div(rk[i].h,fl);boundclip(r,1,-hi_mul(hi_mul(hi_mul(pc,K[i].h),q.h),g1),hi_mul(pc,p.h));}
 boundclip(r,-1,lo_mul(lo_mul(mc,K[i].l),m0),-lo_mul(mc,80));if(isfinite(m1)){mc=hi_mul(hi_div(mk[i].h,fl),h.h);boundclip(r,1,-hi_mul(hi_mul(mc,K[i].h),m1),hi_mul(mc,80));}pcost(r,t);fl=fh;if(*max_element(t.c,t.c+NW)==0)break;}return t;
}
uint64_t pr[3]={};int prune(const Box &b){I uw[6],vw[6];fill(uw,uw+6,CS*4/5);fill(vw,vw+6,2*CS);int bin=nbin*(1+(b.depth>13?1:0)+(b.depth>25?2:0)+(b.depth>37?4:0)+(b.depth>50?8:0)+(b.depth>60?16:0));for(int it=0;it<2;it++){I tot[NW]={};Costs rows[6];for(int i:{5,4,2,0,3,1}){rows[i]=row(i,b,uw[i],vw[i],bin);if(!rows[i].ok)return 1;for(int j=0;j<NW;j++){tot[j]+=rows[i].c[j];if(H(tot[j])*1000>H(CS)*(2000-weights[j]*12/10))return 2;}}for(int i=0;i<6;i++){uw[i]=min(uw[i],CS*4/5-(tot[NW-1]-rows[i].c[NW-1]));vw[i]=min(vw[i],2*CS-(tot[0]-rows[i].c[0]));}}return 0;}
int main(int argc,char**argv){rounded=argc>1&&string(argv[1])=="rounded";if(argc>2)extra=atof(argv[2]);if(argc>3)nbin=atoi(argv[3]);tables();shapes();initmodel();Box root={{{0,1},{0,1},{0,38},{0,16},{0,.5},{0,5}},0};vector<Box> stack{root};uint64_t nodes=0;int depth=0;while(!stack.empty()){Box b=stack.back();stack.pop_back();nodes++;depth=max(depth,b.depth);int res=prune(b);pr[res]++;if(res)continue;const R ww[]={1,1,1./18.,.5,4.,.45};int k=0;R win=-1;for(int i=0;i<6;i++){R w=ww[i]*(b.a[i].h-b.a[i].l);if(i==3)w=2*log((1+b.a[i].h)/(1+b.a[i].l));if(w>win){win=w;k=i;}}if(win<1e-6){printf("OPEN after %llu boxes",(unsigned long long)nodes);for(auto z:b.a)printf(" [%.9g,%.9g]",z.l,z.h);puts("");return 2;}R mid=(b.a[k].h+b.a[k].l)*.5;assert(b.a[k].l<mid&&mid<b.a[k].h);Box r=b;b.a[k].h=mid;r.a[k].l=mid;b.depth++;r.depth++;stack.push_back(r);stack.push_back(b);if(nodes%100000==0){printf("%llu depth %d stack %zu\n",(unsigned long long)nodes,depth,stack.size());fflush(stdout);}}
 printf("EXCLUDED %s ratio expansion = %.12g, nodes %llu, branches %llu, no row %llu, pool %llu, max depth %d, retained-fraction bins base %d\n",rounded?"rounded":"center",extra,(unsigned long long)nodes,(unsigned long long)pr[0],(unsigned long long)pr[1],(unsigned long long)pr[2],depth,nbin);}
