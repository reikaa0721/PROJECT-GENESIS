// SUNBEARER | time in seconds, stage in 1920 x 1080 units
#include <cairo/cairo.h>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using U=unsigned;
constexpr double tau=M_PI*2;
double sat(double x){return clamp(x,0.,1.);}
double s(double a,double b,double x){double u=sat((x-a)/(b-a));return u*u*(3-2*u);}
double mix(double x,double y,double a){return x+(y-x)*a;}
double sq(double x){return x*x;}
U hash32(U x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
struct R{U seed; double operator()(double m=1){return hash32(seed++)*2.3283064365386963e-10*m;}};
double fract(double f){return f-floor(f);}
double noise(double x){int n=floor(x);return mix(hash32(n),hash32(n+1),s(n,n+1,x))/2147483648.-1;}
int w,h,v; double t,z;
cairo_t*c; cairo_surface_t*film;U*px;
void save(){cairo_save(c);}
void pop(){cairo_restore(c);}
void tr(double x,double y,double a=0,double k=1){cairo_translate(c,x,y);cairo_rotate(c,a);cairo_scale(c,k,k);}
void scale(double x,double y){cairo_scale(c,x,y);}
void M(double x,double y){cairo_move_to(c,x,y);}
void L(double x,double y){cairo_line_to(c,x,y);}
void C(double a,double b,double d,double e,double x,double y){cairo_curve_to(c,a,b,d,e,x,y);}
void color(U q,double a=1){cairo_set_source_rgba(c,(q>>16)/255.,((q>>8)&255)/255.,(q&255)/255.,sat(a));}
void F(U q,double a=1){color(q,a);cairo_fill(c);}
void S(double d,U q,double a=1){color(q,a);cairo_set_line_width(c,d);cairo_stroke(c);}
void line(double x,double y,double u,double b,double d,U q,double a=1){M(x,y);L(u,b);S(d,q,a);}
void box(double x,double y,double u,double b){cairo_rectangle(c,x,y,u,b);}
void O(double x,double y,double r){cairo_new_sub_path(c);cairo_arc(c,x,y,r,0,tau);}
void dot(double x,double y,double r,U q,double a=1){O(x,y,r);F(q,a);}
void ellipse(double x,double y,double r,double b){save();tr(x,y);scale(r,b);O(0,0,1);pop();}
using P=cairo_pattern_t*;
void stop(P p,double f,U q,double a=1){cairo_pattern_add_color_stop_rgba(p,f,(q>>16)/255.,((q>>8)&255)/255.,(q&255)/255.,sat(a));}
void fill(P p){cairo_set_source(c,p);cairo_fill(c);cairo_pattern_destroy(p);}
P grad(double x,double y,double u,double b,U q,U e,double a=1,double j=1){P p=cairo_pattern_create_linear(x,y,u,b);stop(p,0,q,a);stop(p,1,e,j);return p;}
void glow(double x,double y,double r,U q,double a){
 if(a<=0||r<=0)return;
 box(x-r,y-r,r*2,r*2);P p=cairo_pattern_create_radial(x,y,0,x,y,r);
 stop(p,0,q,a);stop(p,.36,q,a*.44);stop(p,.7,q,a*.1);stop(p,1,q,0);fill(p);
}
const U ink=0x041021,cyan=0x6fcac5, gold=0xffc57a,paper=0xffedc2;
void sun(double x,double y,double r,double flare=0){
 save();tr(x,y,0,r/100);
 glow(0,0,530,0xf73919,.23+flare*.2);glow(0,0,195,0xff6622,.48);
 O(0,0,100);P p=grad(0,-100,0,100,0xffcd77,0xef2322);
 stop(p,.42,0xff6323);fill(p);
 save();O(0,0,100);cairo_clip(c);R g{77};
 for(int i=0;i<490;i++){
 double Y=g(200)-100,X=fmod(g(300)+t*(1+g(1)),300.)-150;
 line(X,Y,X+g(60),Y,.2+g(1.3),i%3?paper:0xba1625,g(.24));}
 pop();
 O(0,0,100);S(1.5,paper,.88);
 if(v)for(int i=0;i<5;i++){O(0,0,106+5*i*i+3*sin(t+i));S(.77,gold,.48-.07*i);}
 glow(0,0,134,paper,flare);pop();
}
// Flukes and shoulders are animated separately from the travelling spine wave.
double tail(double x,double f){return s(380,990,x)*136*sin(f-x*.0058);}
void flipper(double a,double l,bool far){
 save();tr(-271,34,a,l);
 M(0,-24);C(-83,-13,-135,53,-266,65);C(-325,72,-337,90,-278,94);
 C(-193,107,-76,77,-10,35);C(24,10,25,-12,0,-24);
 cairo_path_t*path=cairo_copy_path(c);
 fill(grad(0,0,7,97,ink,far?0x143248:0x78a5a2));
 save();cairo_append_path(c,path);cairo_clip(c);
 for(int i=0;i<34;i++){
 double d=i/34.;
 M(-15,-26+d*53);C(-95,12+d*55,-197,71+d*29,-308,82+d*9);
 S(.4+.8*sin(d*3),i%2?ink:paper,far?.08:.38);}
 R g{725};for(int i=0;i<200;i++){double X=-g(310),Y=g(104);dot(X,Y,.3+g(2),i%2?ink:cyan,g(.75));}
 pop();cairo_append_path(c,path);cairo_path_destroy(path);S(1.2,far?ink:cyan,.75);pop();
}
void eye(double blink,double shine){
 save();tr(-163,17,.05);
 for(int i=0;i<10;i++){
 M(-37-i*2,-3+i*.5);C(-19,-15-i,9,-8-i,31+i*1.3,-1+i*.17);
 S(.65,i%2?cyan:ink,.5);
 M(-26-i,1);C(-4,11+i*.8,9,7+i,25+i*1.6,-1);S(.5,cyan,.45);}
 M(-21,1);C(-10,-11*blink,6,-13*blink,17,-1);C(9,10*blink,-9,12*blink,-21,1);
 save();cairo_clip(c);box(-24,-15,45,33);F(0x010711);
 dot(0,0,8.5,0xc26631);R g{13};
 for(int i=0;i<132;i++){double a=tau*i/132;line(cos(a)*4,sin(a)*4,cos(a)*8.5,sin(a)*8.5,.19,paper,g(.8));}
 dot(.5,0,5.8,ink);dot(1,-1,5,0x010310);
 glow(2,-2,7,0xf84110,.5);dot(2,-2,1.4+shine*2,0xff6d27);dot(1.4,-2.4,.78,paper);dot(-3,-3,.56,paper);
 M(-14,-1);C(-7,-6,4,-7,14,-2);S(.34,0xffffff,.83);pop();
 M(-22,1);C(-8,-12*blink,7,-12*blink,19,-1);S(1.12,0x010613);
 M(-22,1);C(-6,10*blink,7,10*blink,19,-1);S(.6,gold,.93);pop();
}
void whale(double x,double y,double a,double k,double phase,double light=1,double blink=1){
 save();tr(x,y,a,k);
 double f=phase;auto B=[&](double X){return tail(X,f);};
 flipper(v?(.86+.25*sin(f-.7)):(1.05+.33*sin(f-.7)),.83,true);
 save();tr(-898,B(898),atan((B(870)-B(927))/57),1);scale(1,.75+.22*cos(f));
 for(int j:{1,-1}){
 save();scale(1,j);tr(0,0,j*.18);
 M(26,-10);C(-51,-23,-134,38,-163,118);C(-110,65,-68,97,-14,32);L(-5,17);L(14,10);
 fill(grad(-30,0,-60,100,ink,0x24546a));
 for(int i=0;i<23;i++){double u=i/23.;M(-3,1+u*16);C(-45,-20+u*86,-128,50+u*14,-159,113);S(.9,cyan,.33);}
 pop();}pop();
 M(0,0);C(7,-29,-75,-51,-152,-58);C(-239,-87,-393,-72,-495,-49);
 C(-568,-37,-544,-63,-599,-54);C(-578,-30,-615,-32,-640,B(640)-24);
 for(int i=645;i<=900;i+=5)L(-i,B(i)-mix(24,8,(i-640)/260.));
 for(int i=900;i>=640;i-=5)L(-i,B(i)+mix(38,9,(i-640)/260.));
 C(-489,53,-409,91,-249,88);C(-134,88,-11,71,0,0);
 auto path=cairo_copy_path(c);
 P p=grad(0,-71,0,88,0x33637a,0x203c54);stop(p,.29,0x071729);stop(p,.64,0x061120);fill(p);
 save();cairo_append_path(c,path);cairo_clip(c);
 // ventral pleats
 M(3,-6);C(-31,68,-109,-2,-150,33);C(-220,76,-308,34,-493,82);L(-373,131);L(6,108);
 fill(grad(0,16,0,97,0xe7c8a2,0x24536a));
 for(int i=0;i<33;i++){
 double d=i/32.;M(-2,8+d*23);C(-44,64+54*d,-111,4+96*d,-176,49+49*d);C(-254,83+33*d,-300,41+71*d,-507,86);
 S(.77+1.23*d,ink,.89);}
 for(int i=0;i<52;i++){double b=i/52.;M(-4,-12+45*b);C(-69,-49+77*b,-84,-53+81*b,-148,-56+58*b);C(-322,-93+151*b,-425,-51+102*b,-630,-22+54*b+B(630));S(.32+.54*b,cyan,.12+.26*sq(cos(b*5)));}
 for(int i=0;i<18;i++){double d=v?i/17.:i/17;for(int j=620;j<904;j+=12)L(-j,B(j)+(-21+53*d)*(1-.0025*(j-620)));S(.72,cyan,.35);}
 R g{457};for(int i=0;i<(k>3?5400:1500);i++){
 double X=g(k>3?350:815),Y=g(180)-80+B(X);double r=.14+pow(g(),5)*1.6;
 if(X>190||Y<2||Y>29)dot(-X,Y,r,i%4?0xadd8c8:ink,.07+g(.5));}
 for(int i=0;i<38;i++){double X=-g(480)-80,Y=g(90)-60;
 for(int j=0;j<4;j++){M(X+j*2,Y);L(X-17+j*2,Y+g(26));S(.41,paper,.35);}}
 glow(-15,-30,235,0xf84b17,.69*light);
 M(1,-1);C(-24,64,-107,-15,-154,24);S(4,ink);
 M(1,-1);C(-24,64,-107,-15,-154,24);S(.86,0xffcf8d,light);
 pop();cairo_append_path(c,path);cairo_path_destroy(path);S(1.4,0x7bb7b8,.79);
 M(0,0);C(7,-29,-75,-51,-152,-58);C(-239,-87,-393,-72,-495,-49);
 S(2.6,gold,light*.86);
 for(int i=0;i<27;i++){
 double X=g(130)+9,Y=-sqrt(X)*4.55+g(17),r=1.1+g(1.66);
 dot(-X,Y,r,ink);M(-X-r,Y);C(-X-r,Y-r,-X,Y-r*1.6,-X+r,Y-.5);S(.83,gold,.9);}
 eye(blink,light);flipper(-.25+.55*sin(f-.85),1,false);
 pop();
}
void deep(double rise=0,double power=0){
 box(0,0,1920,1080);fill(grad(0,70,0,1050,0x167282,0x020819));
 glow(1200,79,1140,0x6dd5cc,.44+power*.5);
 R g{165};
 for(int i=0;i<92;i++){
 double X=g(2400)+65*sin(t*.26+g(200)),D=(X-1300)*.5-190,W=6+pow(g(),3)*135;
 M(X,-10);L(X+W,-10);L(X+W*1.8+D,1060);L(X+D,1060);
 fill(grad(X,62,X,910,paper,cyan,(.02+power*.06+g(.053))*(1+.44*sin(t*.8+i)),0));}
 for(int i=0;i<670;i++){
 double l=g(),Y=100+fract(g()+rise*(.2+l)-t*.017*l)*890,X=fract(g()+t*.006*l)*1930;
 dot(X,Y,.28+1.85*pow(l,5),i%6?0xabfcdf:paper,g(.5)*(.7+.3*sin(t+i)));}
}
void fish(double x,double y,double a,double k,U q,double alpha,double u){
 save();tr(x,y,a,k);double d=sin(u)*3;
 M(1,0);C(-3,-3,-6,-2,-10,d*.3);L(-14,d-2);L(-13,d);L(-14,d+2);L(-10,d*.3);C(-5,2,-2,2,1,0);F(q,alpha);
 if(k>1.6){M(-1,-.3);L(-6,-1);L(-9,d*.3);S(.47,paper,alpha*.7);dot(-2,0,.46,cyan,alpha);}
 pop();
}
void school(double x,double y,double a,double k,int count,U q=ink){
 R g{U(15+count)};
 save();tr(x,y,a,k);
 for(int i=0;i<count;i++){
 double d=g(1),X=-d*940,U=2.1*t+d*7;
 double Y=sin(6*d+t)*61+(g()+g()-1)*175*sin(M_PI*d);
 fish(X+21*sin(t+g(6)),Y,.17-.43*cos(6*d+t)+g(.31),.53+g(1.8),q,.44+g(.52),4*U+i);}
 pop();
}
void frond(double x,double y,double k,double phase,U q){
 save();tr(x,y,0,k);
 auto wave=[&](double u){return u*(62*sin(phase+t*.82+u*5)+90*sin(phase*9));};
 for(int i=0;i<32;i++){
 double u=i/32.,X=wave(u),Y=-u*519,d=(i%2?1:-1)*(41+23*sin(i*16))*(1.25-u);
 double m=sin(i+t)*26-63;
 M(X,Y);C(X+d,Y-5,X+d*.5,Y+m,X+d*1.35,Y+m-23);
 C(X+d,Y+m,X+d*.92,Y-29,X,Y);F(q);
 line(X,Y,wave(u+1./32),Y-17,4-3*u,q);}
 pop();
}
void forest(double offset,double up=0){
 for(int i=0;i<2;i++){R g{U(320+i*7)};
 for(int j=0;j<16;j++){
 double k=(.21+g(1.2)),X=g(520)-120;
 frond((i?1920-X:X)+offset*k,1070+up*k,k*(1-X/600),j*3.8+i,j<7?0x093044:0x030e1b);}}
}
void core(){
 double b=s(57,66,t),j=s(66,72,t);
 deep(.18*j);
 if(v){
 school(2110-132*(t-57),484,-2.82,.85,208,0x175062);
 school(1805-132*(t-57),295,-2.92,.53,121,0x185264);
 }
 double X=1280+60*j,Y=234+216*b-375*j,r=91+27*b-15*j;
 double wx=190+1090*b+60*j,wy=805-245*b-375*j;
 double a=-.17-.28*b-.43*j;
 if(v){
 double u=max(0.,t-66);
 double dip=80*exp(-u*1.68)*sin(3.1*u);
 X+=82*j;Y+=dip;
 wy=Y+r+12+449*(1-s(57,66.5,t))+12*max(0.,66-t)-240*(1-b)+27*sin(t)* (1-b);
 wx=X-1090*(1-b)+16*b;
 a+=.109*sin(u*3)*exp(-u);
 }
 sun(X,Y,r);whale(wx,wy,a,1.48-.28*b+.16*j,1.25*t+(v?.89*j:0),.2+.8*b);
 glow(X,Y+r,252,0xff7927,s(63,66,t)*.4);
 if(v){
 for(int i=0;i<9;i++){double u=t-65.85-.13*i;if(u<0)continue;ellipse(X,560+36*u,411*u+1,110*u+1);S(2,gold,.86*s(3,0,u));}
 school(-450+178*(t-57),1050,-.16,1.72,53);
 forest(84-15*(t-57),-30+170*j);
 glow(X,Y+r,426,0xffbb67,.54*exp(-sq(5*(t-66.12))));}
}
void finish(){
 cairo_surface_flush(film);
 for(int y=int(105*z);y<h-int(105*z);y++){
 U *row=px+w*y;double by=1-sq((y-h*.5)/h)*.71;
 for(int x=0;x<w;x++){
 U q=row[x];double m=by-sq((x-w*.5)/w)*.67;
 int n=((int)(hash32((y*1920+x)^U(t*11)*1621)&255)-127)/34;
 auto A=[&](int i){return clamp(int(((q>>i)&255)*m)+n,0,255);};
 row[x]=(A(16)<<16)|(A(8)<<8)|A(0);
 }}
 cairo_surface_mark_dirty(film);
}
#include "sea.h"
#include "coast.h"
void render(){
 box(0,0,1920,1080);F(0x01030a);save();box(0,105,1920,870);cairo_clip(c);
 if(t<18||t>=96)coast();else abyss();
 pop();finish();
}
int main(int argc,char**argv){
 if(argc<6)return 1;
 w=atoi(argv[1]);h=w*9/16;z=w/1920.;v=atoi(argv[5]);film=cairo_image_surface_create(CAIRO_FORMAT_RGB24,w,h);px=(U*)cairo_image_surface_get_data(film);
 c=cairo_create(film);scale(z,z);cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);
 double start=atof(argv[2]);
 for(int i=0;i<atoi(argv[3]);i++){
 t=start+i/atof(argv[4]);render();
 if(argc>6){char buf[128];sprintf(buf,"build/%04d.png",i);cairo_surface_write_to_png(film,buf);}
 else fwrite(px,4,w*h,stdout);
 }
}
