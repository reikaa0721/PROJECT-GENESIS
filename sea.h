void tide(double d){
 for(int i=0;i<67;i++){
 for(int j=-10;j<=1940;j+=12)L(j,d-i*3+12*sin(j*.018+i*.16+t)+6*noise(j*.06+t+i*.14));
 S(1+i%3,i%3?cyan:paper,.32);}
}
void bubbles(double X,double Y){
 R g{99};for(int i=0;i<320;i++){
 double d=fract(g()+t*.13*(1+g())),x=X+(g()-g())*576*(d+.2)+11*sin(t*3+i),y=Y-d*1100,r=.6+pow(g(),4)*7;
 ellipse(x,y,r,r*.85);S(.9,cyan,.6);dot(x-r*.34,y-r*.48,.27*r,paper,.77);}
}
void abyss(){
 if(t<27){
 double u=(t-18)/9;deep(-u,.64-u);tide(362-630*u);
 double x=1060-180*u,y=220+600*u;
 sun(x,y,189-94*u);bubbles(x,y);school(2420-2870*u,566,-2.95,1.4,310);
 }else if(t<34){
 double u=(t-27)/7;deep(-u*.3);box(0,0,1920,1080);F(0x010720,.53);
 sun(905+90*u,142+513*u,63-17*u);
 for(int l=0;l<4;l++){
 save();if(l%2){tr(1920,0);scale(-1,1);}
 for(int j=0;j<14;j++){
 double x=755-j*49-l*78,y=830-j*36+144*noise(j+l*412)+(l/2)*300-u*(198+l*46);
 M(x-158,y+95);for(int i=0;i<=23;i++)L(x-i*2+12*noise(i+j),y+22*noise(i*.34+j)+i*i*1.31);
 L(x-76,1200);L(x-190,1200);F(l<2?0x0a273d:ink);
 line(x-9,y+25,x-55,y+558,1,cyan,.18);}
 pop();}
 forest(-32*u,-137*u);school(340+890*u,688,-.4,.67,180);
 }else if(t<47){
 double u=(t-34)/13;deep(0,-.12);
 sun(1500+500*u,426+40*u,62+99*u);
 school(1900-1500*u,535,3,.96,292);
 whale(-270+2140*u,796-362*u+47*sin(6*u),-.096,2.1+2*u,1.08*t,.45,0);
 box(0,0,1920,1080);F(0x063048,.78*s(43,34,t));
 school(2550-2970*u,841,3.25,2.53,95);
 }else if(t<57){
 double u=s(47,57,t),k=10+28*u;
 deep();whale(812+395*u+163*k,551-236*u-17*k,0,k,t,.1+.64*u,s(48.8,51,t));
 glow(1280,239,577,0xff642e,.52*u);
 }else if(t<70)core();
 else if(t<80){
 double u=(t-70)/10;deep(u*2,.38);double x=738+440*u,y=632-378*u;
 school(1484-580*u,180+893*u,-2.83,1.34,286);
 bubbles(x-215,y+1030);sun(x,y-69,69);whale(x,y,-.81-.48*u,.78,t*1.74);
 forest(-300*u,970*u);
 }else if(t<91){
 double u=(t-80)/11;deep(3*u,.64);double x=960+132*sin(6*u),y=580-262*u;
 auto spiral=[&](bool front){
 R g{112};for(int i=0;i<1050;i++){
 double b=g(),a=b*13+t*1.36+g(.52),k=1.52+sin(a),r=532+g(341),dy=g(111);
 if((sin(a)>0)!=front)continue;
 fish(960+r*cos(a),1450-b*1900+137*sin(a)+dy+u*470,atan2(137*cos(a)-214,-r*sin(a)),k,i%6?ink:gold,.81,t*9+i);}
 };
 spiral(false);bubbles(x,y+1130);
 sun(x,y-104,107);whale(x,y,-1.33+.16*sin(6*u),1.38,t*2);
 spiral(true);tide(-110+390*u);
 }else{
 double u=(t-91)/5;deep(1.2*u,1);tide(427+130*u);sun(960,967-842*u*u,190);
 whale(960,1157-842*u*u,-1.49,2.28,t*1.33);bubbles(960,1260);
 box(0,0,1920,1080);F(paper,s(95.35,96,t));}
}
