/* DemoScout - actualizador: mira la ultima version publicada en GitHub y la instala encima, sin tocar demos, ROMs ni ajustes */
#include "core.h"
char upver[16];static char upurl[600];
static int vcmp(const char*a,const char*b){while(*a||*b){int x=num(a),y=num(b);if(x!=y)return x-y;while(*a>='0'&&*a<='9')a++;while(*b>='0'&&*b<='9')b++;while(*a&&(*a<'0'||*a>'9'))a++;while(*b&&(*b<'0'||*b>'9'))b++;}return 0;}
static void jstr(const char*p,char*o,int m){int i=0;while(*p&&*p!=':')p++;while(*p&&*p!='"')p++;if(*p)p++;while(*p&&*p!='"'&&i<m-1){if(*p=='\\'&&p[1])p++;o[i++]=*p++;}o[i]=0;}
/* 1: hay version nueva; 0: al dia; -1: aun no hay ninguna publicada; -2: error */
int upcheck(void){s32 l;char*b=fetch(UPDATES,&l),*q,v[24];const char*w;upurl[0]=0;if(!b)return shas(err,"error 404")?-1:-2;
	if(!(q=sfind(b,"\"tag_name\""))){unmem(b);scpy(err,"Something went wrong",256);return-2;}
	jstr(q,v,24);for(w=v;*w&&(*w<'0'||*w>'9');w++);scpy(upver,w,16);
	for(q=b;(q=sfind(q,"\"browser_download_url\""));q++){char u[600];jstr(q,u,600);if(shas(u,".lha")&&seq(u,"https://",8)){scpy(upurl,u,600);break;}}
	unmem(b);return upurl[0]&&vcmp(upver,VERSION)>0;}
static int dry,seen;static char upd_[340];
/* nombre dentro del paquete -> fichero del programa; lo demas se ignora */
static const char*want(const char*n,int*exe){if(seq(n,"DemoScout/",10))n+=10;*exe=seq(n,"DemoScout",10)?1:seq(n,"DemoUAE",8)?2:0;if(*exe)return n;
	if(seq(n,"Languages/",10)||seq(n,"Skins/",6)){const char*q=n;int s=0;while(*q)if(*q++=='/')s++;return s==1&&q[-1]!='/'?n:0;}
	if(seq(n,"README",7)||seq(n,"README.txt",11)||seq(n,"DemoScout.readme",17))return n;return 0;}
static int upput(const char*nm,u8*d,s32 len){int x;const char*n=want(nm,&x);if(!n)return 1;
	if(x){if(len<10000||d[0]||d[1]||d[2]!=3||d[3]!=0xf3){scpy(err,"The update is damaged: nothing was changed",256);return 0;}seen|=x;}
	if(dry)return 1;scpy(upd_,"PROGDIR:",340);scat(upd_,n,340);if(x)scat(upd_,".new",340);mkdirp(upd_);
	if(!savefile(upd_,d,len)){scpy(err,"Cannot write ",256);scat(err,upd_,256);return 0;}return 1;}
static int swap_(const char*n){char a[60],b[60],c[60];scpy(a,"PROGDIR:",60);scat(a,n,60);scpy(b,a,60);scat(b,".new",60);scpy(c,a,60);scat(c,".old",60);delfile(c);if(!renfile(a,c))return 0;if(!renfile(b,a)){renfile(c,a);return 0;}return 1;}
int upinstall(void){s32 l;char*b;int r;if(!upurl[0])return 0;pstage=1;if(!(b=fetch(upurl,&l)))return 0;pstage=2;
#ifdef UPTEST
	{char*z=loadfile("PROGDIR:up.lha",&l);if(z){unmem(b);b=z;}}
#endif

	dry=1;seen=0;r=unarc((u8*)b,l,"",upput);if(r<=0||seen!=3){unmem(b);if(r>=0||!err[0])scpy(err,"The update is damaged: nothing was changed",256);return 0;}
	dry=0;r=unarc((u8*)b,l,"",upput);unmem(b);
	if(r<=0||!swap_("DemoUAE")){delfile("PROGDIR:DemoScout.new");delfile("PROGDIR:DemoUAE.new");if(!err[0])scpy(err,"Something went wrong",256);return 0;}
	if(!swap_("DemoScout")){delfile("PROGDIR:DemoUAE");renfile("PROGDIR:DemoUAE.old","PROGDIR:DemoUAE");delfile("PROGDIR:DemoScout.new");scpy(err,"Something went wrong",256);return 0;}
	delfile("PROGDIR:DemoUAE.old");delfile("PROGDIR:DemoScout.old");return 1;}
