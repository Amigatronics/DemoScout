/* DemoScout - baja XPK (interfaz de compresion, util/pack/xpk_User en Aminet) e instala solo lo que hace falta para que las demos que lo
   usan puedan leer sus ficheros: la libreria y los compresores. No se pisa nada que ya exista y xpkmaster.library se escribe la ultima. */
#include "core.h"
#define XPKURL "http://aminet.net/util/pack/xpk_User.lha"
static int pass,have;
int xpkhave(void){return fexists("LIBS:xpkmaster.library")&&fexists("LIBS:compressors/xpkNUKE.library");}
static int put(const char*n,u8*d,s32 l){char t[200];const char*q;int last=0,k;while(*n&&*n!='/')n++;if(!*n)return 1;n++;
	if(seq(n,"Libs/xpkmaster.library",40)){last=1;have|=1;scpy(t,"LIBS:xpkmaster.library",200);}
	else if(seq(n,"Libs/compressors/xpk",20)){q=n+17;k=slen(q);if(k!=15||!seq(q+7,".library",9))return 1;have|=2;if(seq(q,"xpkNUKE.",8))have|=4;scpy(t,"LIBS:compressors/",200);scat(t,q,200);}
	else return 1;
	if(!pass||(pass==2)!=last||fexists(t))return 1;if(l<200||d[2]!=3||d[3]!=0xf3)return 0;mkdirp(t);
	if(!savefile(t,d,l)){delfile(t);scpy(err,"Cannot write ",256);scat(err,t,256);return 0;}return 1;}
int xpkinstall(void){s32 l;char*b;int r=0;if(xpkhave())return 1;pstage=1;if(!(b=fetch(XPKURL,&l)))return 0;pstage=2;have=0;err[0]=0;
	for(pass=0;pass<3;pass++){r=unarc((u8*)b,l,"",put);if(r<=0||have!=7){if(r>0||!err[0])scpy(err,"The XPK package is not the expected one: nothing was changed",256);r=0;break;}}
	unmem(b);return r>0&&xpkhave();}
/* si el programa nombra xpkmaster.library */
int xpkuses(const char*exe){s32 z,i;int r=0;char*b=loadfile(exe,&z);if(!b)return 0;for(i=0;i+17<z&&!r;i++)if(b[i]=='x'&&b[i+1]=='p'&&seq(b+i,"xpkmaster.library",17))r=1;unmem(b);return r;}
