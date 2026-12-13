// layered ink landscape and perspective ripples
void coast(){
 bool start=t<18,end=t>=110;
 double b=start?s(0,18,t):s(96,109,t),u=t-96;
 double H=start?640-231*s(12,18,t):end?668:796;
 double X=start?1150-90*b:end?1290-122*s(110,124,t):665+566*s(96,104,t);
 double Y=start?318+347*b:end?431-86*s(110,124,t):777-559*s(96,101,t)+115*s(101,110,t);
 double r=start?153+45*b:end?173:93+76*s(100,110,t);
 box(0,0,1920,1080);P p=grad(0,90,0,H,0x103552,0xffcd85);
 stop(p,.53,0xb07169);fill(p);
 R g{645};
 for(int i=0;i<660;i++){
 double x=g(2630)-555+t*2,y=115+g(493);
 line(x,y,x+g(306),y,g(3),paper,.19*g());}
 sun(X,Y,r);
 for(int l=0;l<4;l++){
 double D=t*(l+1)*1.4;
 auto mountain=[&](double x){double a=x+D+900*l;return H-(24+165*sq((x-960)/978)+80*noise(.004*a)+26*noise(.014*a)+8*noise(.067*a)+3*noise(.31*a))*(1-l*.09)+l*26;};
 for(int x=0;x<=1920;x+=2)L(x,mountain(x));
 L(1920,H+40);L(0,H+40);
 fill(grad(0,H-166,0,H,ink,0xd48c6b,.4+l*.2,.4+l*.19));
 for(int j=0;j<470;j++){
 double x=g(2040)-D;
 line(x,mountain(x),x-19,H,1,ink,.24);}
 }
 for(int i=0;i<13;i++){
 double x=240+98*(start?t:t-102)-i*56,y=332+62*sin(i*12+t*.37)-i*6,A=24*cos(i+t*4.6);
 M(x-36,y+A);C(x-29,y+A-5,x-3,y-10,x,y);C(x+5,y-11,x+25,y+A-4,x+33,y+A);C(x+19,y+A,x+5,y,x,y+5);L(x-36,y+A);F(ink);}
 box(0,H,1920,1080-H);fill(grad(0,H,0,984,0x367488,ink));
 for(int i=0;i<3400;i++){
 double d=g(),x=g(2170)-180+52*sin(i+t*1.6)*d,y=H+d*d*(1060-H)+sin(i+t*3)*6*d;
 double a=abs(x-X)/(110+r+180*d);
 line(x,y,x+5+g(167)*d,y,1+g(5)*d,a<g(1.25)?(i%3?0xff7131:paper):(i%3?ink:cyan),g(.87));}
 if(!start&&!end){
 double x=665+805*s(96,108,t),y=910-516*s(96,101,t)+710*s(101,108,t);
 whale(x,y,-1.24+2.34*s(97,108,t),.94,u*1.05);
 for(int i=0;i<970;i++){
 double a=u-g(3.7)-(i%2?0:7),dx=(g()-g())*246,dy=120+g(328),width=1+g(4);
 if(a<0)continue;
 double j=(i%2?681:1384)+a*dx,h=H-a*dy+121*a*a;
 if(h>H+33)continue;
 line(j,h,j-dx*.04,h+(dy-242*a)*.055,width,paper,.8);}
 }
 if(end){
 double d=t-110;
 whale(600+53*d,705-78*sin(d*.45),-.1,.58,1.5*t);
 whale(844+56*d,642-51*sin(d*.91),-.29,.22,2*t);}
 for(int i=0;i<10;i++){
 double d=i/9.,A=H+(start?100:20)+sq(d)*(978-H);
 auto wave=[&](double x){return A+(9+35*d)*(sin(x*.008+i+t*1.15)+.41*sin(x*.021-i+t*2)+.12*noise(.079*x+t));};
 for(int x=0;x<=1920;x+=4)L(x,wave(x));
 L(1920,A+110);L(0,A+110);fill(grad(0,A-26,0,A+57,0x226075,ink,.86,.88));
 for(int j=0;j<9;j++){
 for(int x=0;x<=1920;x+=8)L(x,wave(x+j*3)+j*5);
 S(j?1:2,j?cyan:paper,j?.24:.77);}
 }
 if(start||end){
 double alpha=start?s(0,2,t)*s(9,6,t):s(112,115,t);
 save();tr(start?419:514,431);cairo_select_font_face(c,"Noto Serif CJK SC",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_BOLD);
 color(paper,alpha);cairo_set_font_size(c,129);M(-172,0);cairo_show_text(c,"衔 日");
 cairo_set_font_size(c,23);M(-162,64);cairo_show_text(c,start?"S U N B E A R E R":"PROJECT   GENESIS");pop();
 box(0,0,1920,1080);F(ink,start?s(2,0,t):s(120,124,t));}
 else{box(0,0,1920,1080);F(paper,s(96.73,96,t));}
}
