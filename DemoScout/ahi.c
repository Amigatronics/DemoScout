/* DemoScout - baja AHI 6 (Martin Blom, LGPL/GPL) de Aminet y lo instala. El paquete no trae instalador: se copian los ficheros donde dice
   su readme. Nunca se pisa nada que ya exista, y ahi.device se escribe el ultimo: si algo falla antes, AHI no queda a medias. */
#include "core.h"
/* el sistema va en un paquete y los controladores (Paula, Toccata, Delfina...) en otro */
#define AHIURL "http://aminet.net/driver/audio/m68k-amigaos-ahiusr.lha"
#define AHIDRV "http://aminet.net/driver/audio/m68k-amigaos-ahidrv.lha"
static int pass,have,put_;static char to_[300];
int ahihave(void){return fexists("DEVS:ahi.device");}
/* nombre dentro del paquete -> destino, o 0 si no hace falta. *dev: es ahi.device. Solo se activa el modo de Paula: los de las tarjetas
   quedan en SYS:Storage/AudioModes, como pide la costumbre, para que cada uno mueva el suyo a DEVS:AudioModes */
static const char*dest(const char*n,int*dev){static const struct{const char*from,*to;int whole,bit;}m[]={
	{"User/C/AddAudioModes","C:AddAudioModes",1,0},{"User/L/AHI-Handler","L:AHI-Handler",1,0},{"User/Prefs/AHI","SYS:Prefs/AHI",1,2},{"User/Prefs/AHI.info","SYS:Prefs/AHI.info",1,0},
	{"User/Devs/ahi.device","DEVS:ahi.device",1,1},{"User/Devs/DOSDrivers/AUDIO","SYS:Storage/DOSDrivers/AUDIO",1,0},{"User/Devs/DOSDrivers/AUDIO.info","SYS:Storage/DOSDrivers/AUDIO.info",1,0},
	{"Drivers/AudioModes/PAULA","DEVS:AudioModes/PAULA",1,4},{"Drivers/AHI/paula.audio","DEVS:AHI/paula.audio",1,8},
	{"User/Devs/AHI/","DEVS:AHI/",2,0},{"Drivers/AHI/","DEVS:AHI/",2,0},{"User/Devs/AudioModes/","SYS:Storage/AudioModes/",0,0},{"Drivers/AudioModes/","SYS:Storage/AudioModes/",0,0},{"User/Catalogs/","LOCALE:Catalogs/",0,0}};
	const char*q;int i,l;*dev=0;while(*n&&!seq(n,"User/",5)&&!seq(n,"Drivers/",8)){while(*n&&*n!='/')n++;if(*n)n++;}if(!*n)return 0;for(q=n;*q;q++)if(*q==':')return 0;if(q[-1]=='/'||shas(n,".."))return 0;l=q-n;
	for(i=0;i<14;i++){int k=slen(m[i].from);if(m[i].whole==1?seq(n,m[i].from,300):seq(n,m[i].from,k)&&(!m[i].whole||(l>6&&seq(q-6,".audio",7)))){
		scpy(to_,m[i].to,300);if(m[i].whole!=1)scat(to_,n+k,300);have|=m[i].bit;*dev=m[i].bit==1;return to_;}}return 0;}
static int put(const char*n,u8*d,s32 l){int dev;const char*t=dest(n,&dev);if(!t||pass==0)return 1;if((pass==2)!=dev||fexists(t))return 1;
	if(seq(t,"LOCALE:",7)){char p[300];int k;scpy(p,t,300);for(k=slen(p);k&&p[k-1]!='/';k--);if(k)p[k-1]=0;if(!fexists(p))return 1;}else mkdirp(t); /* catalogos: solo de los idiomas que haya en el sistema */
	if(!savefile(t,d,l)){delfile(t);scpy(err,"Cannot write ",256);scat(err,t,256);return 0;}put_++;return 1;}
int ahiinstall(void){s32 l,l2;char*b,*c;int r=0;if(ahihave())return 1;pstage=1;if(!(b=fetch(AHIURL,&l)))return 0;pgot=ptotal=0;if(!(c=fetch(AHIDRV,&l2))){unmem(b);return 0;}pstage=2;have=put_=0;
	for(pass=0;pass<3;pass++){r=unarc((u8*)b,l,"",put);if(r>0)r=unarc((u8*)c,l2,"",put);if(r<=0||have!=15){if(r>0||!err[0])scpy(err,"The AHI package is not the expected one: nothing was changed",256);r=0;break;}}
	unmem(b);unmem(c);return r>0&&ahihave();}
