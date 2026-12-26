#include "core.h"
/* Crea un disco OFS de arranque (sirve desde Kickstart 1.2) con un programa y su startup-sequence. */
static u8*D;static int nb;static void w4(u8*p,u32 v){p[0]=v>>24;p[1]=v>>16;p[2]=v>>8;p[3]=v;}static u32 r4(const u8*p){return p[0]<<24|p[1]<<16|p[2]<<8|p[3];}
static u8*blk(int n){return D+n*512;}static void sum(u8*b,int at){u32 s=0;int i;w4(b+at,0);for(i=0;i<512;i+=4)s+=r4(b+i);w4(b+at,-s);}
static int take(void){if(nb==880)nb+=2;return nb<1760?nb++:0;}
static int hash(const char*n){u32 h=slen(n);while(*n){int c=*n++;if(c>='a'&&c<='z')c-=32;h=(h*13+c)&0x7ff;}return h%72;}
static void name(u8*b,const char*n){int l=slen(n);b[432]=l;copy(b+433,n,l);}
static void link_(int dir,int k,const char*n){u8*d=blk(dir);int h=24+hash(n)*4;w4(blk(k)+496,r4(d+h));w4(d+h,k);}
static int file(int dir,const char*n,const u8*s,s32 l){int k=take(),h=k,c=0,seq_=1,last=0;s32 o=0;u8*b;if(!k)return 0;b=blk(k);w4(b,2);w4(b+4,k);w4(b+324,l);name(b,n);w4(b+500,dir);w4(b+508,-3);link_(dir,k,n);
	while(o<l){int d,m=l-o>488?488:l-o;u8*p;if(c==72){int e=take();if(!e)return 0;w4(blk(h)+504,e);w4(blk(h)+8,c);h=e;b=blk(e);w4(b,16);w4(b+4,e);w4(b+500,k);w4(b+508,-3);c=0;}
		if(!(d=take()))return 0;p=blk(d);w4(p,8);w4(p+4,k);w4(p+8,seq_++);w4(p+12,m);copy(p+24,s+o,m);if(last)w4(blk(last)+16,d);else w4(blk(k)+16,d);last=d;w4(blk(h)+24+(71-c)*4,d);c++;o+=m;}
	w4(blk(h)+8,c);return k;}
int mkadf(const char*exe,const char*out){static const u8 boot[]={'D','O','S',0,0,0,0,0,0,0,3,0x70,0x43,0xfa,0,0x18,0x4e,0xae,0xff,0xa0,0x4a,0x80,0x67,0x0a,0x20,0x40,0x20,0x68,0,0x16,0x70,0,0x4e,0x75,0x70,0xff,0x60,0xfa,'d','o','s','.','l','i','b','r','a','r','y',0};
	s32 l;char*e=loadfile(exe,&l);int i,ok=0,s;u8*r;if(!e)return 0;if(l>830000||!(D=memz(901120))){unmem(e);return 0;}
	copy(D,boot,sizeof boot);{u32 c=0,p;for(i=0;i<1024;i+=4){p=c;c+=r4(D+i);if(c<p)c++;}w4(D+4,~c);}
	nb=2;r=blk(880);w4(r,2);w4(r+12,72);w4(r+312,-1);w4(r+316,881);name(r,"DemoScout");w4(r+508,1);
	s=take();{u8*b=blk(s);w4(b,2);w4(b+4,s);name(b,"s");w4(b+500,880);w4(b+508,2);link_(880,s,"s");}
	if(file(s,"startup-sequence",(const u8*)"demo\n",5)&&file(880,"demo",(u8*)e,l)){u8*m=blk(881);
		for(i=2;i<1760;i++)if(i>=nb&&i!=880&&i!=881){u8*q=m+4+((i-2)>>5)*4;w4(q,r4(q)|1u<<((i-2)&31));}sum(m,0);sum(r,20);
		for(i=2;i<nb;i++)if(i!=880&&i!=881){u32 t=r4(blk(i));if(t==2||t==8||t==16)sum(blk(i),20);}ok=savefile(out,D,901120);}
	unmem(D);unmem(e);return ok;}
