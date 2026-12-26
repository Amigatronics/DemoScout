#include "core.h"
/* Disco duro virtual para el emulador: una imagen AmigaDOS (OFS, sirve desde Kickstart 1.3) con el cajon de la demo entero y una
   startup-sequence que la lanza. Se queda en memoria: lo que escriba la demo no llega a los ficheros de verdad. */
struct Nd{struct Nd*next,*sub;s32 size;char name[32],real[108];}; /* size -1 = cajon */
static u8*D;static u32 N,nb,rt,bm0,nbm;static struct Nd*cur;static int cnt,aux;static u32 need;static int curlvl;
static void w4(u8*p,u32 v){*p=v>>24;p[1]=v>>16;p[2]=v>>8;p[3]=v;}static u32 r4(const u8*p){return (u32)p[0]<<24|p[1]<<16|p[2]<<8|p[3];}
static u8*blk(u32 n){return D+n*512;}static void sum(u8*b,int at){u32 s=0;int i;w4(b+at,0);for(i=0;i<512;i+=4)s+=r4(b+i);w4(b+at,-s);}
static int low(int c){return c>='A'&&c<='Z'?c+32:c;}static int same(const char*a,const char*b){while(*a&&low((u8)*a)==low((u8)*b))a++,b++;return low((u8)*a)==low((u8)*b);}
static u32 take(void){while(nb==rt||(nb>=bm0&&nb<bm0+nbm))nb++;return nb<N?nb++:0;}
static int hash(const char*n){u32 h=slen(n);while(*n){int c=(u8)*n++;if(c>='a'&&c<='z')c-=32;h=(h*13+c)&0x7ff;}return h%72;}
static void name(u8*b,const char*n){int l=slen(n);b[432]=l;copy(b+433,n,l);}
/* las listas de cada casilla van ordenadas de menor a mayor numero de bloque; como se reservan en orden, basta con anadir al final */
static void link_(u32 dir,u32 k,const char*n){u8*p=blk(dir)+24+hash(n)*4;while(r4(p))p=blk(r4(p))+496;w4(p,k);}
static u32 mkdir_(u32 dir,const char*n){u32 k=take();u8*b;if(!k)return 0;b=blk(k);w4(b,2);w4(b+4,k);name(b,n);w4(b+500,dir);w4(b+508,2);link_(dir,k,n);return k;}
static u32 file(u32 dir,const char*n,const u8*s,s32 l){u32 k=take(),h=k,last=0,e,d;int c=0,q=1;s32 o=0;u8*b,*p;if(!k)return 0;b=blk(k);w4(b,2);w4(b+4,k);w4(b+324,l);name(b,n);w4(b+500,dir);w4(b+508,-3);link_(dir,k,n);
	while(o<l){int m=l-o>488?488:l-o;if(c==72){if(!(e=take()))return 0;w4(blk(h)+504,e);w4(blk(h)+8,c);h=e;b=blk(e);w4(b,16);w4(b+4,e);w4(b+500,k);w4(b+508,-3);c=0;}
		if(!(d=take()))return 0;p=blk(d);w4(p,8);w4(p+4,k);w4(p+8,q++);w4(p+12,m);copy(p+24,s+o,m);w4(blk(last?last:k)+16,d);last=d;w4(blk(h)+24+(71-c)*4,d);c++;o+=m;}
	w4(blk(h)+8,c);return k;}
static u32 blocks(s32 l){u32 d=(l+487)/488;return 1+d+(d?(d-1)/72:0);}
static int ends(const char*n,const char*e){int a=slen(n),b=slen(e);return a>b&&same(n+a-b,e);}
/* lo que no es de la demo o no puede necesitar: lo que anade DemoScout, iconos, textos, capturas, videos y paquetes */
static int ours(const char*n){return same(n,"DemoScout.txt");}
static int extra(const char*n){static const char*const x[]={".info",".txt",".nfo",".diz",".readme",".me",".guide",".jpg",".jpeg",".png",".gif",".pdf",".html",".url",0};int i;for(i=0;x[i];i++)if(ends(n,x[i]))return 1;return ours(n)||same(n,"readme")||same(n,"s")||same(n,".DS_Store");}
static int never(const char*n){static const char*const x[]={".mp4",".avi",".mkv",".mov",".wmv",".webm",".zip",".lha",".lzx",".rar",".7z",".adf",".dms",0};int i;for(i=0;x[i];i++)if(ends(n,x[i]))return 1;return 0;}
static struct Nd*lst;static void add(const char*n,s32 z){struct Nd*e;int l=slen(n);if(ours(n)||(z>=0&&never(n))||l>107||cnt>4000||!(e=memz(sizeof*e)))return;scpy(e->real,n,108);scpy(e->name,n,31);e->size=z;e->next=lst;lst=e;cnt++;}
static void kill(struct Nd*e){while(e){struct Nd*n=e->next;kill(e->sub);unmem(e);e=n;}}
static struct Nd*tree(const char*dir,int lv){struct Nd*l,*e;char p[400];lst=0;walk(dir,add);l=lst;for(e=l;e;e=e->next){if(e->size<0){if(lv<8){scpy(p,dir,400);if(p[slen(p)-1]!=':')scat(p,"/",400);scat(p,e->real,400);e->sub=tree(p,lv+1);}need++;}else need+=blocks(e->size);if(!extra(e->real))aux++;}return l;}
static int fill(u32 at,const char*dir,struct Nd*l){struct Nd*e,*o;char p[400];for(e=l;e;e=e->next){u32 k;for(o=l;o!=e&&!same(o->name,e->name);o=o->next);if(o!=e)continue;scpy(p,dir,400);if(p[slen(p)-1]!=':')scat(p,"/",400);scat(p,e->real,400);
		if(e->size<0){if(!(k=mkdir_(at,e->name))||!fill(k,p,e->sub))return 0;}else{s32 z=0;char*b=e->size?loadfile(p,&z):0;if(e->size&&!b)return 0;k=file(at,e->name,(u8*)b,z);unmem(b);if(!k)return 0;}}return 1;}
#include "dsset.h"
/* Assign: muchas demos con varios ficheros los buscan en discos con nombre (Demo1:, Demo2:...) y traen un guion que los crea. Se leen los
   Assign de los textos pequenos que haya junto al programa y se repiten al arrancar: a la ruta que digan, si existe, o a la raiz */
static char as[1600];static int nas;
static int std(const char*n){static const char*const x[]={"sys","c","s","l","t","libs","devs","fonts","env","envarc","ram","nil","con","raw","ser","par","prt","df0","df1","df2","df3","dh0","dh1","rad","cd0","work","clips","locale","keymaps","printers","progdir","workbench",0};int i;for(i=0;x[i];i++)if(same(n,x[i]))return 1;return 0;}
static const char*word(const char*p,char*o,int m){int n=0,q=0;while(*p==' '||*p==9)p++;if(*p=='"'){q=1;p++;}while(*p&&*p!=10&&*p!=13&&*p!=';'&&(q?*p!='"':*p!=' '&&*p!=9)){if(n<m-1)o[n++]=*p;p++;}if(q&&*p=='"')p++;o[n]=0;return p;}
static struct Nd*inroot(struct Nd*l,const char*p){char a[34];int n;for(;;){for(n=0;p[n]&&p[n]!='/';n++)if(n<31)a[n]=p[n];a[n>31?31:n]=0;for(;l;l=l->next)if(l->size<0&&same(l->name,a))break;if(!l)return 0;p+=n;if(!*p||!p[1])return l;p++;l=l->sub;}}
static void assigns(const char*b,struct Nd*l){while(*b){const char*p=b;char w[64],n[64];while(*p==' '||*p==9)p++;p=word(p,w,64);if(same(w,"assign")||ends(w,":assign")||ends(w,"/assign")){p=word(p,n,64);while(n[0]){int k=slen(n),i,ok=k>1&&k<32&&n[k-1]==':';for(i=0;i<k-1;i++)if(n[i]==':'||n[i]=='/'||n[i]=='='||n[i]=='>'||n[i]=='<')ok=0;w[0]=0;p=word(p,w,64);if(ok&&nas<20&&(n[k-1]=0,!std(n))){const char*r=w;int e=slen(w);scat(as,"S:ds-set ",1600);scat(as,n,1600);scat(as,"=SYS:",1600);
				for(i=0;w[i];i++)if(w[i]==':')r=w+i+1;if(e&&w[e-1]!=':'&&*r&&inroot(l,r))scat(as,r,1600);scat(as,"\n",1600);nas++;}scpy(n,w,64);}}
		while(*b&&*b!=10)b++;if(*b)b++;}}
static void scripts(const char*d,struct Nd*l){struct Nd*e;as[0]=0;nas=0;for(e=l;e;e=e->next)if(e->size>5&&e->size<4000&&!ends(e->real,".info")&&!ours(e->real)){char p[400];s32 z,i;char*b;scpy(p,d,400);if(p[slen(p)-1]!=':')scat(p,"/",400);scat(p,e->real,400);if(!(b=loadfile(p,&z)))continue;for(i=0;i<z&&((u8)b[i]>=32||b[i]==9||b[i]==10||b[i]==13);i++);if(i==z&&(b[z]=0,1))assigns(b,l);unmem(b);}
	for(e=l;e;e=e->next)if(e->size<0&&same(e->name,"s")){struct Nd*k;for(k=e->sub;k;k=k->next)if(k->size>5&&k->size<4000){char p[400];s32 z;char*b;scpy(p,d,400);scat(p,"/",400);scat(p,e->real,400);scat(p,"/",400);scat(p,k->real,400);if((b=loadfile(p,&z))){b[z]=0;assigns(b,l);unmem(b);}}}}
static const char*const libs[]={"mathieeedoubbas.library","mathieeedoubtrans.library","mathieeesingtrans.library","mathtrans.library","diskfont.library","asl.library","lowlevel.library","iffparse.library","version.library","xpkmaster.library",0};
int hdmiss; /* 1: la demo usa XPK y este Amiga no lo tiene */
static struct Nd*xp;static void addx(const char*n,s32 z){if(z>0&&z<200000)add(n,z);}
/* carpeta donde esta el programa y su nombre, a partir de la ruta completa */
static void split(const char*p,char*d,char*f){int i,k=-1;for(i=0;p[i];i++)if(p[i]=='/'||p[i]==':')k=i;scpy(d,p,340);if(k>=0){d[p[k]==':'?k+1:k]=0;}else d[0]=0;scpy(f,p+k+1,120);}
/* cuantos ficheros o cajones hay junto al programa que puedan hacerle falta (sin contarlo a el) */
int hdextras(const char*exe){char d[340],f[120];struct Nd*l;int n;split(exe,d,f);aux=cnt=0;need=0;l=tree(d,7);n=aux;kill(l);return n-1;}
u8*mkhd(const char*exe,int model,u32*bl){char d[340],f[120],*ss=0;struct Nd*l,*e,*s;u32 i,sd=0,ld=0,ext;int ok=0,k,j;char p[60];
	split(exe,d,f);f[30]=0;*bl=0;aux=cnt=0;need=0;l=tree(d,0);if(!cnt)return 0;
	if(model)for(k=0;libs[k];k++){s32 z;scpy(p,"LIBS:",60);scat(p,libs[k],60);if((z=filesize(p))>0)need+=blocks(z);}
	/* XPK: los descompresores de LIBS:compressors, si estan, van detras de la libreria */
	xp=0;hdmiss=0;if(xpkuses(exe)){if(model&&filesize("LIBS:xpkmaster.library")>0){lst=0;walk("LIBS:compressors",addx);xp=lst;for(e=xp;e;e=e->next)need+=blocks(e->size);need++;}else hdmiss=1;}
	N=need+need/8+600;nbm=(N+4063)/4064;ext=nbm>25?(nbm-25+126)/127:0;N+=nbm+ext;N=(N+31)&~31;if((model?400000:100000)<N){kill(l);kill(xp);return 0;}nbm=(N-2+4063)/4064;ext=nbm>25?(nbm-25+126)/127:0;
	if(!(D=memz(N*512))){kill(l);kill(xp);return 0;}rt=(N+1)/2;bm0=rt+1;{u32 only=nbm;nbm+=ext;nb=2;
	{u8*r=blk(rt);w4(r,2);w4(r+12,72);w4(r+312,-1);name(r,"DemoScout");w4(r+508,1);for(i=0;i<only&&i<25;i++)w4(r+316+i*4,bm0+i);if(ext)w4(r+416,bm0+only);for(i=25;i<only;i++)w4(blk(bm0+only+(i-25)/127)+(i-25)%127*4,bm0+i);for(i=0;i+1<ext;i++)w4(blk(bm0+only+i)+508,bm0+only+i+1);}
	/* s y libs: si la demo trae los suyos se anade dentro, pero la startup-sequence es siempre la nuestra */
	for(e=l;e;e=e->next)if(e->size<0&&same(e->name,"s"))for(s=e->sub;s;s=s->next)if(same(s->name,"startup-sequence"))scpy(s->name,"startup-demo",32);
	if(!fill(rt,d,l))goto out;
	{u32 q;for(j=0;j<2;j++){const char*w=j?"libs":"s";u32 at=0;for(q=r4(blk(rt)+24+hash(w)*4);q;q=r4(blk(q)+496)){char t[32];copy(t,blk(q)+433,31);t[blk(q)[432]]=0;if(same(t,w)&&r4(blk(q)+508)==2)at=q;}if(!at&&!(at=mkdir_(rt,w)))goto out;if(j)ld=at;else sd=at;}}
	if(model)for(k=0;libs[k];k++){s32 z;char*b;u32 q;int has=0;for(q=r4(blk(ld)+24+hash(libs[k])*4);q;q=r4(blk(q)+496)){char t[32];copy(t,blk(q)+433,31);t[blk(q)[432]]=0;if(same(t,libs[k]))has=1;}if(has)continue;scpy(p,"LIBS:",60);scat(p,libs[k],60);if(filesize(p)>0&&(b=loadfile(p,&z))){file(ld,libs[k],(u8*)b,z);unmem(b);}}
	if(xp){u32 q,at=0;for(q=r4(blk(ld)+24+hash("compressors")*4);q;q=r4(blk(q)+496)){char t[32];copy(t,blk(q)+433,31);t[blk(q)[432]]=0;if(same(t,"compressors")&&r4(blk(q)+508)==2)at=q;}if(!at&&(at=mkdir_(ld,"compressors"))&&!fill(at,"LIBS:compressors",xp))goto out;}
	if(!(ss=memz(2100)))goto out;if(model){if(!file(sd,"ds-set",dsset,sizeof dsset)||!mkdir_(rt,"ds-t")||!mkdir_(rt,"ds-env"))goto out;scpy(ss,"FailAt 21\nS:ds-set\nS:ds-set T=SYS:ds-t\nS:ds-set ENV=SYS:ds-env\nStack 60000\n",2000);scripts(d,l);scat(ss,as,2000);}scat(ss,"\"",2000);scat(ss,f,2000);scat(ss,"\"\n",2000);if(!file(sd,"startup-sequence",(u8*)ss,slen(ss)))goto out;
	{u8 b0[1024];static const u8 dos[4]={'D','O','S',0};copy(D,dos,4);}
	for(i=2;i<N;i++){u32 t;if(i>=nb&&i!=rt&&!(i>=bm0&&i<bm0+nbm)){u8*q=blk(bm0+(i-2)/4064)+4+((i-2)%4064>>5)*4;w4(q,r4(q)|1u<<((i-2)%4064&31));}else if(i!=rt&&!(i>=bm0&&i<bm0+nbm)&&((t=r4(blk(i)))==2||t==8||t==16))sum(blk(i),20);}
	for(i=0;i<only;i++)sum(blk(bm0+i),0);sum(blk(rt),20);ok=1;}
out:	kill(l);kill(xp);unmem(ss);if(!ok){unmem(D);return 0;}*bl=N;return D;}
