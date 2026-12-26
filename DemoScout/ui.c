#include "core.h"
#include "font.h"
/* ---------- colores: la skin por defecto; Skins/<nombre> cambia los que quiera ---------- */
enum{C_BG,C_PAN,C_PAN2,C_LINE,C_TXT,C_DIM,C_CYA,C_MAG,C_ORA,C_GRN,C_GOLD,C_BLUE,C_YEL,C_PUR,C_LCDB,C_LCD0,C_LCD1,C_EDGE,C_HEAD,C_BAR1,C_BAR2,C_BAR3,NCOL};
static const char*const colname[NCOL]={"Background","Panel","Raised","Line","Text","Dim","Accent","Pink","Orange","Green","Gold","Blue","Yellow","Purple","LcdBack","LcdOff","LcdOn","Edge","Header","Bar1","Bar2","Bar3"};
static const u32 pal0[NCOL]={0x0E1016,0x13161E,0x1A1E28,0x282D3A,0xDDE2EC,0x7C859A,0x4FC3D9,0xE0568F,0xE0985A,0x5CCB90,0xE6BE5A,0x97A0E8,0xDCC468,0xA98BE0,0x0A110D,0x122118,0x62D896,0x343B4C,0x161A28,0xE0568F,0x4FC3D9,0xE0985A};
static u32 pal[NCOL];
#define BG pal[C_BG]
#define PAN pal[C_PAN]
#define PAN2 pal[C_PAN2]
#define LINE pal[C_LINE]
#define TXT pal[C_TXT]
#define DIM pal[C_DIM]
#define CYA pal[C_CYA]
#define MAG pal[C_MAG]
#define ORA pal[C_ORA]
#define GRN pal[C_GRN]
#define GOLD pal[C_GOLD]
#define PUR pal[C_PUR]
/* derivados */
#define INK mix(BG,0,80)
#define SHD mix(BG,0,150)
#define HOV mix(PAN2,TXT,34)
#define SEL mix(PAN,CYA,30)
#define FAINT mix(PAN,DIM,150)
#define SOFT mix(DIM,TXT,120)
static void box(int x,int y,int w,int h,int r,u32 e,u32 f){rrect(x,y,w,h,r,e);rrect(x+1,y+1,w-2,h-2,r-1,f);}
int tab,filter,want_play,action,busyjob,detok;struct Item*lists[5];struct Item*sel;struct Detail det;char query[64];
int logon,ebusy,esecs,full,mode,emu,ahi_,ahion,romtold,limit,rom13,rom3,emx,emy,emw,emh;static int emt;static char emdisk[340];const char*ui_emudisk(void){return emdisk;}
int trx,try_,trw,trh,lcx,lcy,lcw,lch,running;
static int W,H,PX,PW,LW,sx,sy,sw,sh,top[5],focus,hot,drag,LY,LH,failed[3],spin,want_get,want_list;static char stat[256];
static u32*big;static struct Pic pic;static int bigw,bigh;static char news[1200];static int newsw;static const char*note;static int notec,noty,want_boot,want_ahi,want_xpk,xpkok;static char noteb[260];static int noted,shuffle,party,pst,pn,pp,ptick,misses,ticks;static s32 porder[256];static char runname[200];
#define RH 72
#define CX (LW/2)
#define FG (PW>=340?4:3)
#define FW0 (PW>=340?48:44)
#define FW1 40
#define FW2 62
#define FW3 38
#define FW4 (PW>=340?58:52)
#define FSEP 36
static const char cog[11][12]={"....###....",".##.###.##.",".#########.","..###.###..","###.....###","###.....###","###.....###","..###.###..",".#########.",".##.###.##.","....###...."};
enum{H_NONE,H_TAB0,H_TAB1,H_TAB2,H_F0,H_F1,H_F2,H_SEARCH,H_PREV,H_PLAY,H_NEXT,H_GET,H_DIR,H_BAR,H_TAB3,H_F3,H_ALL,H_SHUF,H_CLR,H_CLOSE,H_DEPTH,H_CRT,H_SAVE,H_OPEN,H_MINI,H_LIM,H_SITE,H_PREFS,H_MNAT,H_MEMU,H_MODE,H_FULL,H_STAR,H_FOLD,H_MCRT,H_SMODE,H_YEAR,H_YCLR,H_Y0,H_Y1,H_Y2,H_Y3,H_Y4,H_Y5,H_Y6,H_Y7,H_TYPE,H_DOK,H_DWEB,H_KOFI,H_MAGA,H_MOCS,H_P0,H_ROW=100,H_ADD=1000,H_PL=2000,H_PDEL=3000,H_FAV=4000};
const u8 inset[RW]={7,5,3,2,2,1,1};
/* listas guardadas */
static char pls[64][32],pname[32],pedit[32];static int npls,browse,naming,ptop,parm=-1,pdirty=1;
#define PH 40
/* ---------- idiomas: Languages/<nombre>, una linea en ingles y debajo su traduccion ---------- */
char lang[32];static char*ltxt,lname[24]="English",langs[24][32];static int nlangs;static struct{u32 h;const char*e,*t;}tr_[400];static int ntr;
static u32 hash(const char*s){u32 h=5381;while(*s)h=h*33+(u8)*s++;return h;}
#ifdef HOST
void miss(const char*);
#else
#define miss(s)
#endif
const char*T(const char*s){int i;u32 h;if(!ntr||!s||!*s)return s;h=hash(s);for(i=0;i<ntr;i++)if(tr_[i].h==h&&seq(tr_[i].e,s,600))return tr_[i].t;miss(s);return s;}
static char*line(char**p){char*s=*p,*r=s,*o=s;if(!*s)return 0;while(*s&&*s!='\n'){if(*s=='\r'){s++;continue;}if(*s=='\\'&&s[1]=='n'){*o++='\n';s+=2;}else *o++=*s++;}if(*s)s++;*p=s;*o=0;return r;}
static int loadlang(const char*n){char p[80],*b,*e,*t;s32 l;ntr=0;if(ltxt){unmem(ltxt);ltxt=0;}scpy(lname,"English",24);lang[0]=0;if(!n[0]||seq(n,"english",8))return 0;scpy(p,"PROGDIR:Languages/",80);scat(p,n,80);if(!(b=loadfile(p,&l)))return 0;ltxt=b;scpy(lang,n,32);scpy(lname,n,24);
	{static const u8 iso[17]={0xA1,0xC6,0xCA,0xA3,0xD1,0xA6,0xAC,0xAF,0xB1,0xE6,0xEA,0xB3,0xF1,0xB6,0xBC,0xBF,0};int l2=0;while(ntr<400&&(e=line(&b))){if(*e=='#'){if(shas(e,"8859-2"))l2=1;if(e[1]==' '&&e[2])scpy(lname,e+2,24);continue;}if(!(t=line(&b)))break;if(!*e||!*t)continue;if(l2){u8*q=(u8*)t;for(;*q;q++)if(*q>=0xa0){int i;for(i=0;i<16;i++)if(iso[i]==*q){*q=0x80+i;break;}}}tr_[ntr].h=hash(e);tr_[ntr].e=e;tr_[ntr++].t=t;}}return 1;}
static void setnews(void);
void setlang(const char*n){char k[32];scpy(k,n,32);loadlang(k);if(lists[0])setnews();stat[0]=0;mkdirp("PROGDIR:Language");savefile("PROGDIR:Language",lang[0]?lang:"english",lang[0]?slen(lang):7);}
static void nextlang(int d){int i;nlangs=listdir("PROGDIR:Languages",langs,24);for(i=0;i<nlangs&&!seq(langs[i],lang,32);i++);if(i>=nlangs)i=lang[0]?0:-1;i+=d;if(i>=nlangs)i=-1;if(i<-1)i=nlangs-1;setlang(i<0?"english":langs[i]);}
static char skin[32];
static int hexv(int c){return c>='0'&&c<='9'?c-'0':(c|32)>='a'&&(c|32)<='f'?(c|32)-'a'+10:-1;}
int hdrnew; /* 1 = pintar la cabecera aunque este parada: ventana nueva u otra skin */
static void loadskin(const char*n){hdrnew=1;char p[80],*b,*q,*l;s32 z;int i;copy(pal,pal0,sizeof pal);skin[0]=0;if(!n[0])return;scpy(p,"PROGDIR:Skins/",80);scat(p,n,80);if(!(b=q=loadfile(p,&z)))return;scpy(skin,n,32);
	while((l=line(&q))){char*e=l;while(*e&&*e!='='&&*e!=' '&&*e!='\t')e++;if(*l=='#'||!*e)continue;*e++=0;while(*e==' '||*e=='='||*e=='\t'||*e=='#')e++;for(i=0;i<NCOL;i++)if(seq(l,colname[i],20)){u32 v=0;int k=0;while(k<6&&hexv(e[k])>=0)v=v<<4|hexv(e[k++]);if(k==6)pal[i]=v;}}unmem(b);}
static void nextskin(int d){static char sk[32][32];int i,n=listdir("PROGDIR:Skins",sk,32);for(i=0;i<n&&!seq(sk[i],skin,32);i++);if(i>=n)i=skin[0]?0:-1;i+=d;if(i>=n)i=-1;if(i<-1)i=n-1;loadskin(i<0?"":sk[i]);mkdirp("PROGDIR:Skin");savefile("PROGDIR:Skin",skin[0]?skin:"-",skin[0]?slen(skin):1);}
static void firstskin(void){s32 l;char*b=loadfile("PROGDIR:Skin",&l),k[32];k[0]=0;if(b){int i;for(i=0;i<31&&(u8)b[i]>=32;i++)k[i]=b[i];k[i]=0;unmem(b);}loadskin(k);}
static void firstlang(void){s32 l;char*b=loadfile("PROGDIR:Language",&l),k[32];k[0]=0;if(b){int i;for(i=0;i<31&&(u8)b[i]>=32;i++)k[i]=b[i];k[i]=0;unmem(b);}else syslang(k,32);loadlang(k);}
void ui_status(const char*s){scpy(stat,T(s),256);}
static int ofav; /* solo favoritas: en Latest y Search, todas las marcadas; en Mine, las descargadas */
#define LST (ofav&&tab<2?lists[TAB_FAV]:lists[tab])
static struct Item*inl(int l,s32 id);
static int smode,yfrom,yto,qsel; /* qsel: al escribir se sustituye el texto anterior; */ /* que se busca y entre que anos */
#define YROW (tab<2&&!ofav)
static int tfil; /* 0 todo, 1 demos, 2 intros, 3 el resto */
static int kindof(const char*t){int n=0;while(t[n]>='0'&&t[n]<='9')n++;if((n&&(t[n]=='k'||t[n]=='b'))||shas(t,"intro")||shas(t,"cracktro"))return 2;return (shas(t,"demo")||shas(t,"dentro"))&&!shas(t,"tool")&&!shas(t,"pack")?1:3;}
static const char*tname(const char*t){static char b[50];int n=0;while(t[n]>='0'&&t[n]<='9')n++;scpy(b,t,50);if(n&&(t[n]=='k'||t[n]=='b')&&!t[n+1])scat(b," intro",50);return b;}
#define TCOL(t) (kindof(t)==1?GRN:kindof(t)==2?pal[C_YEL]:PUR)
static int shown(struct Item*i){if(YROW&&(yfrom||yto)){int y=yearof(i->date);if(!y||(yfrom&&y<yfrom)||(yto&&y>yto))return 0;}if(ofav&&tab==2&&!inl(TAB_FAV,i->id))return 0;if(tab!=3&&tfil&&kindof(i->type)!=tfil)return 0;return !filter||tab==3||(filter==1?shas(i->plat,"AGA"):filter==2?shas(i->plat,"OCS"):shas(i->plat,"PPC"));}
static int count(void){int n=0;struct Item*i;for(i=LST;i;i=i->next)n+=shown(i);return n;}
static struct Item*nth(int n){struct Item*i;for(i=LST;i;i=i->next)if(shown(i)&&!n--)return i;return 0;}
static int idx(struct Item*s){int n=0;struct Item*i;for(i=LST;i;i=i->next)if(shown(i)){if(i==s)return n;n++;}return-1;}
static struct Item*inl(int l,s32 id){struct Item*i;for(i=lists[l];i;i=i->next)if(i->id==id)return i;return 0;}
#define inlist(id) inl(TAB_LIST,id)
int order; /* de Guardadas: 0 recientes, 1 titulo, 2 grupo, 3 fecha */
static int low(int c){c&=255;return (c>='A'&&c<='Z')||(c>=192&&c<=222&&c!=215)?c+32:c;}
static int ncmp(const char*a,const char*b){while(*a&&low(*a)==low(*b))a++,b++;return low(*a)-low(*b);}
static int ordcmp(const struct Item*a,const struct Item*b){int r=0;if(order==1)r=ncmp(a->title,b->title);else if(order==2){r=ncmp(a->group,b->group);if(!r)r=ncmp(a->title,b->title);}else if(order==3)r=ncmp(b->date,a->date);return r?r:(int)b->ord-(int)a->ord;}
void sortmine(void){struct Item*l=lists[TAB_MINE],*o=0,*n,**p;while(l){n=l->next;for(p=&o;*p&&ordcmp(*p,l)<=0;p=&(*p)->next);l->next=*p;*p=l;l=n;}lists[TAB_MINE]=o;}
static void nummine(void){struct Item*i;int n=0;for(i=lists[TAB_MINE];i;i=i->next)n++;for(i=lists[TAB_MINE];i;i=i->next)i->ord=n--;sortmine();}
static const char*const ordn[4]={"Recent","Title","Group","Year"};
static struct Item*mine(s32 id){struct Item*i;for(i=lists[TAB_MINE];i;i=i->next)if(i->id==id)return i;return 0;}
static void fit(void){if(big){unmem(big);big=0;}if(pic.p){int w=sw,h=pic.h*sw/pic.w;if(h>sh){h=sh;w=pic.w*sh/pic.h;}if(w>pic.w*2){w=pic.w*2;h=pic.h*2;}bigw=w;bigh=h;big=rescale(pic.p,pic.w,pic.h,w,h,0);}}
int mini,mpic,mfold;
void ui_size(int w,int h){W=w;H=h;mini=w<=MINIW;mpic=mini&&h>MINIH;hot=0;if(mini){lcx=88;lcy=(MINIH-22)/2;lcw=w-88-108;lch=22;focus=naming=0;return;}PW=w>900?340:300;PX=w-PW;LW=PX;sx=16;sy=HDR+14;sw=LW-32;sh=h-HDR-14-74-58-172;if(sh>sw*3/4)sh=sw*3/4;if(sh<100)sh=100;LY=HDR+118;LH=h-LY-24-14;lcx=sx-1;lcy=sy+sh+10;lcw=sw+2;lch=32;trx=0;try_=lcy+lch;trw=LW;trh=84;fit();}
void ui_init(void){firstlang();firstskin();want_list=1;ui_status("Welcome to DemoScout");lists[TAB_MINE]=getlist(INDEX);nummine();lists[TAB_LIST]=getlist(PLAYLIST);lists[TAB_FAV]=getlist(FAVS);}
static void setsel(struct Item*i){if(i==sel)return;sel=i;detok=0;if(pic.p){unmem(pic.p);pic.p=0;}if(big){unmem(big);big=0;}want_play=want_get=0;failed[2]=0;}
static void see(void){int i=idx(sel),n=LH/RH;if(i<0)return;if(i<top[tab])top[tab]=i;if(i>=top[tab]+n)top[tab]=i-n+1;}
static void clamp(void){int m=count()-LH/RH;if(top[tab]>m)top[tab]=m;if(top[tab]<0)top[tab]=0;}
static void edge(int y,int h){u32 c=pal[C_EDGE];int k;rect(0,y,1,h,c);rect(W-1,y,1,h,c);
	for(k=0;k<RW;k++){int a=inset[k],n=k?inset[k-1]-a:W-2*a;if(n<1)n=1;if(!y){rect(0,k,a,1,0);rect(W-a,k,a,1,0);rect(a,k,n,1,c);rect(W-a-n,k,n,1,c);}if(y+h>=H){rect(0,H-1-k,a,1,0);rect(W-a,H-1-k,a,1,0);rect(a,H-1-k,n,1,c);rect(W-a-n,H-1-k,n,1,c);}}}
/* ---------- cabecera animada ---------- */
static u16 star[70][2];int grab,scan,winactive=1;
void ui_header(int t){int i,k;const u32*bars=pal+C_BAR1;int x,w;if(mini)return;clip(0,0,W,HDR);
	if(!star[0][1]){u32 r=12345;for(i=0;i<70;i++){r=r*1103515245u+12345;star[i][0]=(r>>8)%2000;r=r*1103515245u+12345;star[i][1]=1+(r>>8)%(HDR-3);}}
	grad(0,0,W,HDR,pal[C_HEAD],BG);
	for(i=0;i<3;i++){int y=HDR/2-4+(sintab[(t*2+i*36)&255]*16>>7);for(k=0;k<7;k++){int a=k<4?k:6-k;arect(0,y+k,W,1,bars[i],a==3?120:8+a*14);}}
	for(i=0;i<70;i++){int s=1+i%3;x=(star[i][0]+4000-t*s%2000)%2000;if(x<W)rect(x,star[i][1],s>1?2:1,1,s==3?SOFT:s==2?DIM:FAINT);}
	/* logotipo con degradado */
	{int y=(HDR-FL.h)/2;w=tw(&FL,"DEMOSCOUT");for(k=0;k<HDR-1;k++)arect(0,k,w+34,1,mix(pal[C_HEAD],BG,k*256/HDR),200);for(k=0;k<FL.h;k++){clip(0,y+k,W,1);text(&FL,18,y,"DEMOSCOUT",k<FL.h/2?mix(TXT,CYA,k*512/FL.h):mix(PUR,MAG,(k-FL.h/2)*512/FL.h));}}
	/* scroller con las novedades */
	x=w+42;clip(x,0,W-x-104,HDR);{int p=W+20-(t*2)%(W-x+newsw+40);const char*s=news;while(*s&&p<W){char c[2];const struct Glyph*g=FS.g+((u8)*s<32?0:(u8)*s-32);if(p+g->adv>x){int y=(HDR-FS.h)/2+(sintab[(p+t*3)&255]*9>>7);c[0]=*s;c[1]=0;text(&FS,p+1,y+1,c,SHD);text(&FS,p,y,c,mix(TXT,CYA,128+sintab[(p*2)&255]));}p+=g->adv;s++;}}
	noclip();{int e=W-112,j;for(k=0;k<HDR-1;k++){u32 c=mix(pal[C_HEAD],BG,k*256/HDR);for(j=0;j<12;j++){arect(w+34+j*4,k,4,1,c,220-j*18);arect(e-j*4,k,4,1,c,220-j*18);}rect(e+4,k,W-e-4,1,c);}}
	/* botones propios de la ventana y borde */
	{int bx=W-96,by=9;if(hot==H_MINI)rrect(bx,by,26,22,6,HOV);rect(bx+8,by+14,10,1,TXT);bx+=30;if(hot==H_DEPTH)rrect(bx,by,26,22,6,HOV);rect(bx+10,by+5,9,1,DIM);rect(bx+18,by+5,1,7,DIM);rect(bx+7,by+8,9,1,TXT);rect(bx+7,by+15,9,1,TXT);rect(bx+7,by+8,1,8,TXT);rect(bx+15,by+8,1,8,TXT);
	bx+=30;if(hot==H_CLOSE)rrect(bx,by,26,22,6,MAG);for(i=0;i<9;i++){rect(bx+8+i,by+7+i,2,1,TXT);rect(bx+16-i,by+7+i,2,1,TXT);}rect(0,HDR-1,W,1,LINE);}
	edge(0,HDR);}
static void setnews(void){struct Item*i;int n=0;scpy(news,T("Fresh on the Amiga:   "),1200);for(i=lists[0];i&&n<14;i=i->next,n++){scat(news,i->title,1200);if(i->group[0]){scat(news,T(" by "),1200);scat(news,i->group,1200);}scat(news,"   ***   ",1200);}scat(news,"DemoScout by Amigatronics   ***   Data by pouet.net",1200);newsw=tw(&FS,news);}
/* ---------- piezas ---------- */
static int chip(int x,int y,const char*s,u32 c){int w=tw(&F12,s)+14;box(x,y,w,19,5,mix(PAN,c,80),mix(PAN,c,20));text(&F12,x+7,y+1,s,mix(c,TXT,50));return x+w+6;}
static int chips(int x,int y,const char*pl){if(shas(pl,"AGA"))x=chip(x,y,"AGA",MAG);if(shas(pl,"OCS"))x=chip(x,y,"OCS/ECS",ORA);if(shas(pl,"PPC"))x=chip(x,y,"PPC",pal[C_BLUE]);return x;}
static void drawstar(int x,int y,u32 c){static const u16 sb[11]={0x020,0x020,0x070,0x070,0x7ff,0x3fe,0x1fc,0x0f8,0x1fc,0x1dc,0x306};int a,b;for(b=0;b<11;b++)for(a=0;a<11;a++)if(sb[b]>>a&1)rect(x+a,y+b,1,1,c);}
static void btn(int id,int x,int y,int w,const char*s,int on,int en){int fl=(id>=H_F0&&id<=H_F2)||id==H_F3||id==H_TYPE,h=hot==id&&en;s=T(s);
	if(on)box(x,y,w,28,7,mix(PAN,CYA,130),mix(PAN,CYA,36));else if(!fl||h)box(x,y,w,28,7,h?mix(LINE,CYA,110):en?LINE:mix(PAN,LINE,130),h?PAN2:PAN);text(&F12,x+(w-tw(&F12,s))/2,y+6,s,on?CYA:!en?FAINT:fl&&!h?SOFT:TXT);}
static int launchable(struct Item*m){int k=m->kind&15;return k==K_EXE||(k==K_PPC&&(hasppc()&1))||(k==K_ELF&&(hasppc()&2));}
/* 1 si esta demo se vera con el emulador */
static int canemu(struct Item*m){int k=m->kind&15;return (k==K_EXE||k==K_DISK)&&(rom13||rom3);}
static int useemu(struct Item*m){int k=m->kind&15;if(!canemu(m)||mode==M_NATIVE)return 0;if(mode==M_WINDOW||k==K_DISK)return 1;return rom13&&!shas(m->plat,"AGA")&&!(m->kind>>4);}
static int playable(struct Item*m){return useemu(m)||launchable(m);}
static const char*whynot(struct Item*m){switch(m->kind&15){case K_PPC:if(hasppc()&4)return "This demo needs WarpOS, and it is not installed on this Amiga.\nYour PowerPC card is there: install WarpUP and try again.";return "This demo is for PowerPC (WarpOS), and this Amiga has no PowerPC running WarpOS.\nPiStorm cannot emulate PowerPC yet. WinUAE can, with a PowerPC card set up.";
	case K_ELF:return "This is a PowerPC program for PowerUP, MorphOS or AmigaOS 4.\nIt cannot run on this system.";
	case K_DISK:return "This disk needs the emulator, and there is no Kickstart for it.\nPut a Kickstart 1.3 or 3.1 file in the ROMs drawer of DemoScout.";}return "There is no Amiga program inside this download.\nOpen its drawer to see what it brings.";}
/* medidor de potencia: lo rellena la plataforma mientras el emulador trabaja */
int power;static int pclass=-1,avs,avn;
/* un chip y cinco barritas: la velocidad a la que va el emulador */
static void meter(int x,int y){int v=emu?power:0;u32 c=!v?mix(LINE,DIM,60):pclass==0?GRN:pclass==1?GOLD:MAG,q=v?SOFT:mix(LINE,DIM,110);int k,n=!v?0:power>=98?5:power>=85?4:power>=70?3:power>=50?2:1;char b[20];
	rect(x+2,y+3,9,1,q);rect(x+2,y+11,9,1,q);rect(x+2,y+3,1,9,q);rect(x+10,y+3,1,9,q);rect(x+5,y+6,3,3,c);for(k=0;k<3;k++){rect(x+4+k*2,y+1,1,2,v?DIM:mix(LINE,DIM,60));rect(x+4+k*2,y+12,1,2,v?DIM:mix(LINE,DIM,60));rect(x,y+5+k*2,2,1,v?DIM:mix(LINE,DIM,60));rect(x+11,y+5+k*2,2,1,v?DIM:mix(LINE,DIM,60));}
	for(k=0;k<5;k++)rect(x+19+k*5,y+13-(4+k*2),3,4+k*2,k<n?c:LINE);b[0]=0;scatn(b,v,20);scat(b," %",20);text(&F12,x+49,y-1,b,v?c:FAINT);}
void ui_power(int v){power=v;pclass=!v?-1:v>=98?0:v>=85?1:2;}
/* disquete de arranque: se sabe al descargar o, antes, por el nombre del fichero */
static int isdisk(struct Item*i){struct Item*m=mine(i->id);if(m)return (m->kind&15)==K_DISK;return i==sel&&detok&&(shas(det.dl,".adf")||shas(det.dl,".dms")||shas(det.dl,".adz"));}
static void floppy(int x,int y,u32 c){rect(x,y,13,1,c);rect(x,y+13,14,1,c);rect(x,y,1,14,c);rect(x+13,y+1,1,13,c);rect(x+3,y+1,7,4,c);rect(x+3,y+8,8,1,c);rect(x+3,y+8,1,5,c);rect(x+10,y+8,1,5,c);rect(x+5,y+10,4,1,c);}
static void led(int x,int y,int on){if(on){disc(x,y,5,mix(PAN,GRN,60));disc(x,y,3,GRN);}else disc(x,y,3,mix(LINE,DIM,60));}
/* selector: dos opciones con su piloto y AUTO aparte. Con AUTO, el piloto ensena lo que hara con la demo elegida */
static int mx0[4],mx1[4];
static void modes(int cy,struct Item*m){static const char*const n[4]={"Native","Emulation","Auto","Full screen"};int x=sx+6,y=cy+22,k,on=running?(emu?2:1):mode==M_NATIVE?1:mode==M_WINDOW?2:m&&playable(m)?(useemu(m)?2:1):0;
	for(k=0;k<4;k++){int l=k<2?on==k+1:k==2?mode==M_AUTO:full,h=hot==H_MNAT+k,w;const char*s=T(n[k]);w=tw(&F12,s)+15;if(k==2)rect(x-10,y+3,1,12,LINE);if(k==3)x=sx+sw-w-8;if(h)rrect(x-3,y-1,w+8,19,6,PAN2);led(x+6,y+9,l);text(&F12,x+15,y,s,l||h?TXT:DIM);mx0[k]=x-4;mx1[k]=x+w+5;x+=w+(k==1?28:16);if(k==2){if(x+90<sx+sw-tw(&F12,T(n[3]))-23){rect(x-2,y+3,1,12,LINE);meter(x+10,y+1);if(x+146<sx+sw-tw(&F12,T(n[3]))-23){/* encendido solo mientras la demo suena de verdad por AHI */int o=emu&&ahion;box(x+106,y,32,18,5,o?mix(PAN,GRN,130):LINE,o?mix(PAN,GRN,36):PAN);text(&F12,x+122-tw(&F12,"AHI")/2,y,"AHI",o?GRN:FAINT);}}}}}
static int canplay(void){struct Item*m=sel?mine(sel->id):0;return sel&&(m?playable(m)||(m->kind&15)==K_DISK:(detok&&det.dl[0]));}
void ui_transport(void){spin++;if(!mini){int cy=try_+32,cx=CX,en=party||emu||canplay();struct Item*m=sel?mine(sel->id):0;s32 w=sw;noclip();rect(0,try_,LW,trh,BG);box(sx-1,try_+6,sw+2,trh-6,10,LINE,PAN);
	if(pstage&&(busyjob==J_GET||busyjob==J_BOOT)){s32 g=busyjob==J_BOOT?pgot:pgot>>8,t=busyjob==J_BOOT?ptotal:ptotal>>8;if(pstage==2)rect(sx,try_+7,sw,2,GRN);else if(t>0)rect(sx,try_+7,sw*(g>t?t:g)/t,2,CYA);else rect(sx+(spin*9)%(sw-60),try_+7,60,2,CYA);rmask(sx-1,try_+6,sw+2,trh-6,10,BG);}
	{int f=hot==H_PLAY&&en;disc(cx,cy,19,en?CYA:LINE);if(!f)disc(cx,cy,18,mix(PAN,CYA,en?26:0));{u32 c=f?INK:en?CYA:FAINT;if(party||emu)rect(cx-6,cy-6,12,12,c);else tri(cx-5,cy-8,14,16,c);}}
	{u32 c=hot==H_PREV?TXT:SOFT;tri(cx-54,cy-6,-11,12,c);rect(cx-57,cy-6,2,12,c);c=hot==H_NEXT?TXT:SOFT;tri(cx+43,cy-6,11,12,c);rect(cx+55,cy-6,2,12,c);}
	modes(cy,m);if(sw>=540)btn(H_CRT,sx+sw-176,cy-14,52,"CRT",scan!=0,1);btn(H_GET,sx+4,cy-14,110,busyjob==J_GET||busyjob==J_BOOT?"Cancel":m?"Downloaded":"Download",0,busyjob==J_GET||busyjob==J_BOOT||(!m&&detok&&det.dl[0]));btn(H_DIR,sx+sw-114,cy-14,110,"Open drawer",0,m!=0);}}
static int crtx(void){return sw>=540?sx+sw-176:-999;}
/* que Amiga se emula: con las demos hechas para los dos, las etiquetas AGA y OCS/ECS se pueden pulsar. La que toca, encendida */
#define MACHINE "PROGDIR:Machine"
int emumodel;static s32 agas[200];static int nagas=-1,mcy,ma0,ma1,mo0,mo1;
static int agaidx(s32 id){int k;if(nagas<0){s32 n;char*b=loadfile(MACHINE,&n),*q=b;nagas=0;if(b){while(*q&&nagas<200){s32 v=num(q);if(v)agas[nagas++]=v;while(*q&&*q!='\n')q++;if(*q)q++;}unmem(b);}}for(k=0;k<nagas&&agas[k]!=id;k++);return k;}
int ui_wantaga(struct Item*i){return shas(i->plat,"AGA")&&(!shas(i->plat,"OCS")||agaidx(i->id)<nagas);}
static void setaga(s32 id,int on){int k=agaidx(id);char b[2600];if(on==(k<nagas))return;if(on){if(nagas==200){copy(agas,agas+1,199*4);nagas--;}agas[nagas++]=id;}else agas[k]=agas[--nagas];b[0]=0;for(k=0;k<nagas;k++){scatn(b,agas[k],2600);scat(b,"\n",2600);}savefile(MACHINE,b,slen(b));}
static int mchip(int x,int y,const char*s,u32 c,int on,int h){int w=tw(&F12,s)+14;box(x,y,w,19,5,on?mix(PAN,c,190):h?mix(LINE,c,120):LINE,on?mix(PAN,c,64):PAN);text(&F12,x+7,y+1,s,on?mix(c,TXT,130):h?TXT:DIM);return x+w+6;}
static int mchips(int x,int y,struct Item*i){struct Item*m=mine(i->id);int a;if(!shas(i->plat,"AGA")||!shas(i->plat,"OCS")||mode==M_NATIVE||(running&&!emu)||(m&&!useemu(m)))return chips(x,y,i->plat);a=emu?emumodel:(ui_wantaga(i)&&rom3)||!rom13;
	mcy=y;ma0=x;x=mchip(x,y,"AGA",MAG,a,hot==H_MAGA);ma1=x-6;mo0=x;x=mchip(x,y,"OCS/ECS",ORA,!a,hot==H_MOCS);mo1=x-6;if(shas(i->plat,"PPC"))x=chip(x,y,"PPC",pal[C_BLUE]);return x;}
static void left(void){int y=try_+trh+2,x=sx,i;char b[160];rect(0,HDR,LW,H-HDR,BG);
	rrect(sx-1,sy-1,sw+2,sh+2,10,LINE);rect(sx,sy,sw,sh,0);
	if(emu);else if(big){clip(sx,sy,sw,sh);image(sx+(sw-bigw)/2,sy+(sh-bigh)/2,big,bigw,bigh);if(scan){int k;for(k=1;k<sh;k+=2)arect(sx,sy+k,sw,1,0,scan==1?75:145);}noclip();}
	else{const char*s=!sel?T("Pick a demo from the list"):failed[2]?T("No screenshot"):T("Loading...");int k;for(k=0;k<sh;k+=4)arect(sx,sy+k,sw,1,PAN2,80);text(&F22,sx+(sw-tw(&F22,s))/2,sy+sh/2-14,s,0x8890A4);}
	rmask(sx,sy,sw,sh,9,LINE);rmask(sx-1,sy-1,sw+2,sh+2,10,BG);ui_transport();ma1=0;if(!sel)return;
	{int d=isdisk(sel),q=tw(&F22,sel->title),g=d?35+tw(&F12,"Boot disk"):0;if(q>sw-g)q=sw-g;textw(&F22,x,y,sel->title,TXT,sw-g);if(d){floppy(x+q+14,y+8,CYA);text(&F12,x+q+35,y+7,"Boot disk",CYA);}}y+=29;if(sel->group[0]){x=text(&F14,x,y,T("by "),DIM);textw(&F14,x,y,sel->group,CYA,sx+sw-x);}y+=26;
	x=mchips(sx,y,sel);x=chip(x,y,tname(sel->type),TCOL(sel->type));if(detok&&det.date[0])x=chip(x,y,det.date,DIM);
	if(detok){b[0]=0;scatn(b,det.up,60);scat(b,T(" up   "),60);scatn(b,det.pig,60);scat(b,T(" so-so   "),60);scatn(b,det.down,60);scat(b,T(" down"),60);text(&F12,x+6,y+2,b,DIM);}
	y+=28;clip(0,y,LW,H-y-24);
	if(detok){int cw=sw/3,c=0,y0;for(i=0;i<det.np&&i<2;i++){textw(&F12,sx,y,det.party[i],ORA,sw);y+=18;}if(det.np)y+=4;y0=y;
		if(!det.nc)text(&F12,sx,y,T("No credits on Pouet for this production"),FAINT);
		for(i=0;i<det.nc;i++){if(y+34>H-24){c++;y=y0;if(c>2)break;}textw(&F14,sx+c*cw,y,det.cr[i].name,TXT,cw-10);textw(&F12,sx+c*cw,y+17,det.cr[i].role,DIM,cw-10);y+=36;}}
	noclip();}
static void row(int n,struct Item*i){int y=LY+(n-top[tab])*RH,x=PX+10,w=PW-28;int s=i==sel;rect(x+10,y,w-20,1,mix(PAN,LINE,140));if(s||hot==H_ROW+n)rrect(x,y+3,w,RH-5,8,s?SEL:PAN2);if(s)rect(x,y+14,2,RH-28,CYA);
	if(i->thumb)image(x+10,y+6,i->thumb,TW,TH);else{u32 a=mix(PAN2,i->id&1?CYA:MAG,30);grad(x+10,y+6,TW,TH,a,BG);text(&F12,x+10+(TW-tw(&F12,i->type))/2,y+27,i->type,DIM);}
	rmask(x+10,y+6,TW,TH,7,s?SEL:hot==H_ROW+n?PAN2:PAN);
	{int in=inlist(i->id)!=0,bx=x+w-26,by=y+10,hh=hot==H_ADD+n;u32 c=in?GRN:hh?CYA:SOFT;if(!in)rect(bx+4,by+9,11,1,c);if(!in)rect(bx+9,by+4,1,11,c);else{int k;for(k=0;k<4;k++)rect(bx+4+k,by+9+k,1,2,c);for(k=0;k<7;k++)rect(bx+8+k,by+11-k,1,2,c);}}
	{int in=inl(TAB_FAV,i->id)!=0,bx=x+w-26,by=y+36,hh=hot==H_FAV+n;drawstar(bx+4,by+4,in?GOLD:hh?TXT:FAINT);}
	{int tx=x+TW+20,m=w-TW-26;{int d=isdisk(i),q=tw(&F14,i->title),g=m-28-(d?24:0);if(q>g)q=g;textw(&F14,tx,y+5,i->title,TXT,g);if(d)floppy(tx+q+8,y+8,mix(CYA,DIM,60));}{int v=yearof(i->date),q=0;char b[12];if(v){b[0]=0;scatn(b,v,12);q=tw(&F12,b)+8;}q=textw(&F12,tx,y+24,i->group[0]?i->group:"-",DIM,m-28-q);if(v)text(&F12,q+8,y+24,b,FAINT);}tx=chips(tx,y+45,i->plat);if(tx<x+w-60)textw(&F12,tx+2,y+47,tname(i->type),TCOL(i->type),x+w-tx-34);if(mine(i->id)){disc(x+18,y+14,5,PAN);disc(x+18,y+14,4,GRN);}}}
static void plists(void){int k,x=PX+10,w=PW-28,y;clip(PX+1,LY,PW-7,LH-4);if(!npls){text(&F14,PX+(PW-tw(&F14,T("No saved playlists yet")))/2,LY+60,T("No saved playlists yet"),DIM);}
	for(k=ptop;k<npls&&(k-ptop)*PH<LH;k++){int d=hot==H_PDEL+k;y=LY+(k-ptop)*PH;rrect(x,y+2,w,PH-4,8,seq(pls[k],pname,32)?SEL:hot==H_PL+k?PAN2:PAN);textw(&F14,x+14,y+9,pls[k],TXT,w-90);
		if(parm==H_PDEL+k){rrect(x+w-70,y+8,64,24,7,MAG);text(&F12,x+w-70+(64-tw(&F12,T("Delete?")))/2,y+12,T("Delete?"),TXT);}else{int i;if(d)rrect(x+w-30,y+8,24,24,7,MAG);for(i=0;i<8;i++){rect(x+w-22+i,y+16+i,2,1,d?TXT:DIM);rect(x+w-15-i,y+16+i,2,1,d?TXT:DIM);}}}
	noclip();}
static void list(void){int n=count(),v=LH/RH,k;struct Item*i;rect(PX,HDR,PW,H-HDR,BG);box(PX,HDR+13,PW-10,H-HDR-24-22,10,LINE,PAN);
	{static const char*const n[4]={"Latest","Search","Saved","Playlist"};int w=(PW-24-12)/4,x=PX+10,i;for(i=0;i<4;i++,x+=w+4){int id=i<3?H_TAB0+i:H_TAB3,on=tab==i;{const char*s=T(n[i]);int q=tw(&F12,s);text(&F12,x+(w-q)/2,HDR+20,s,on?TXT:hot==id?TXT:DIM);rect(x,HDR+42,w+4,1,LINE);if(on)rect(x+(w-q)/2-4,HDR+41,q+8,2,CYA);}}}
	if(tab>=2||ofav){int w=(PW-24-18)/4,x=PX+10,y=HDR+52;char l[12];l[0]=0;if(limit){scatn(l,limit,12);scat(l," min",12);}btn(H_ALL,x,y,w,party?"Stop":"Play all",party,n>0);btn(H_SHUF,x+w+6,y,w,"Shuffle",shuffle,1);if(tab==2)btn(H_LIM,x+2*w+12,y,w,ordn[order],0,1);else btn(H_LIM,x+2*w+12,y,w,limit?l:"No limit",limit!=0,1);btn(H_CLR,x+3*w+18,y,w,tab==3?"Clear":"Add all",0,n>0);}
	else{static const char*const sn[3]={"Title","Group","Party"},*const ph[3]={"Find a demo...","Find a group...","Find a party..."};int x=PX+10,y=HDR+52,w=PW-24,on=yfrom||yto,h=hot==H_SMODE;char l[16];const char*s=T(sn[smode]);
		box(x,y,62,28,7,h?mix(LINE,CYA,110):LINE,h?PAN2:PAN);textw(&F12,x+8,y+6,s,TXT,44);{int k;for(k=0;k<4;k++)rect(x+50+k,y+13+k,8-2*k,1,SOFT);}
		l[0]=0;if(yfrom&&yto){scatn(l,yfrom,16);if(yto!=yfrom){scat(l,"-",16);scatn(l,yto%100,16);if(yto%100<10){scpy(l+5,"0",16-5);scatn(l,yto%100,16);}}}else if(yfrom){scatn(l,yfrom,16);scat(l," -",16);}else if(yto){scat(l,"- ",16);scatn(l,yto,16);}btn(H_YEAR,x+w-64,y,64,on?l:"Years",on,1);
		x+=68;w-=68+70;box(x,y,w,28,7,focus?mix(LINE,CYA,150):LINE,BG);clip(x+6,y,w-12,28);if(query[0]||focus){int e;e=tw(&F14,query)>w-22?w-22-tw(&F14,query):0;if(qsel&&focus)rect(x+8,y+5,tw(&F14,query)+2,18,mix(PAN,CYA,90));e=text(&F14,x+9+e,y+4,query,TXT);if(focus)rect(e+1,y+6,1,16,CYA);}else textw(&F14,x+9,y+4,T(ph[smode]),FAINT,w-16);noclip();}
	if(tab==3){int x=PX+10,y=HDR+86,w=PW-20;if(naming){int e;box(x,y,w-4,28,7,mix(LINE,CYA,150),BG);e=text(&F14,x+10,y+4,T("Name: "),DIM);e=text(&F14,e,y+4,pedit,TXT);rect(e+1,y+6,1,16,CYA);}
		else{char b[60];btn(H_SAVE,x,y,60,"Save",0,n>0);btn(H_OPEN,x+66,y,60,"Open",browse,1);scpy(b,pname[0]?pname:n?T("Not saved"):"",60);if(pname[0]&&pdirty)scat(b," *",60);textw(&F12,x+136,y+7,b,DIM,w-136-34);b[0]=0;scatn(b,n,20);text(&F12,PX+PW-20-tw(&F12,b),y+7,b,DIM);}}
	else{int x=PX+10,y=HDR+86;static const char*const tn[4]={"Types","Demos","Intros","Others"};int g=FG;btn(H_F0,x,y,FW0,"All",filter==0,1);x+=FW0+g;btn(H_F1,x,y,FW1,"AGA",filter==1,1);x+=FW1+g;btn(H_F2,x,y,FW2,"OCS/ECS",filter==2,1);x+=FW2+g;btn(H_F3,x,y,FW3,"PPC",filter==3,1);x+=FW3+g;btn(H_TYPE,x,y,FW4,tn[tfil],tfil!=0,1);x+=FW4+g;if(ofav)box(x,y,26,28,7,mix(PAN,GOLD,130),mix(PAN,GOLD,36));else if(hot==H_STAR)box(x,y,26,28,7,LINE,PAN2);drawstar(x+7,y+8,ofav||hot==H_STAR?GOLD:SOFT);if(PW>=340){char b[20];b[0]=0;scatn(b,n,20);text(&F12,PX+PW-20-tw(&F12,b),y+7,b,DIM);}}
	if(tab==3&&browse){plists();goto foot;}
	clamp();clip(PX+1,LY,PW-1,LH);
	if(!n){const char*s=busyjob==J_NEWS||busyjob==J_SEARCH?T("Asking Pouet..."):(filter||tfil)&&LST?T("Nothing with this filter"):tab==3?T("Press + on a demo to add it here"):ofav?T("Click a star to keep a demo here"):tab==2?T("Nothing downloaded yet"):tab==1?T("Type a name and press Return"):failed[0]?T("No connection"):T("Nothing here");text(&F14,PX+(PW-tw(&F14,s))/2,LY+60,s,DIM);}
	for(k=top[tab];k<=top[tab]+v&&(i=nth(k));k++)row(k,i);noclip();
	if(n>v){int h=LH*v/n,y;if(h<24)h=24;y=LY+(LH-h)*top[tab]/(n-v);rrect(PX+PW-17,y+2,4,h-4,2,hot==H_BAR||drag?CYA:mix(LINE,DIM,60));}
foot:	rect(0,H-24,W,24,BG);rect(0,H-24,W,1,LINE);textw(&F12,12,H-20,stat,DIM,W-290);{int a=W-28-tw(&F12,"by Amigatronics"),i,j;u32 c=hot==H_SITE?CYA:mix(ORA,BG,70);text(&F12,a,H-20,"by Amigatronics",c);rect(a-FSEP/2,H-18,1,12,mix(LINE,DIM,110));
		a-=tw(&F12,T("Preferences"))+FSEP;c=hot==H_PREFS?CYA:SOFT;text(&F12,a,H-20,T("Preferences"),c);a-=17;for(j=0;j<11;j++)for(i=0;i<11;i++)if(cog[j][i]=='#')rect(a+i,H-17+j,1,1,c);}{int k;for(k=0;k<3;k++){int q;for(q=0;q<=k;q++)rect(W-7-q*4,H-15+k*4,2,2,DIM);}}edge(HDR,H-HDR);}
static void drawnote(void){const char*s=T(note);int w=0,n=0,x,y,i;char l[10][120];while(*s&&n<10){i=0;while(*s&&*s!='\n'&&i<119)l[n][i++]=*s++;l[n][i]=0;if(*s)s++;i=tw(&F14,l[n]);if(i>w)w=i;n++;}
	noclip();arect(0,HDR,W,H-HDR,SHD,150);w+=48;x=(W-w)/2;y=(H-(n*22+80))/2;box(x-1,y-1,w+2,n*22+82,10,mix(LINE,CYA,120),PAN);for(i=0;i<n;i++)text(&F14,x+24,y+16+i*22,l[i],TXT);noty=y+n*22+34;if(notec>=2){box(W/2-110,noty,100,30,7,mix(PAN,CYA,130),mix(PAN,CYA,36));text(&F14,W/2-60-tw(&F14,"OK")/2,noty+5,"OK",CYA);box(W/2+10,noty,100,30,7,LINE,PAN);text(&F14,W/2+60-tw(&F14,T("Cancel"))/2,noty+5,T("Cancel"),TXT);return;}if(notec){box(W/2-191,noty,100,30,7,mix(PAN,CYA,130),mix(PAN,CYA,36));text(&F14,W/2-141-tw(&F14,"OK")/2,noty+5,"OK",CYA);box(W/2-81,noty,162,30,7,LINE,PAN);text(&F14,W/2-tw(&F14,T("Save ADF"))/2,noty+5,T("Save ADF"),TXT);box(W/2+91,noty,100,30,7,LINE,PAN);text(&F14,W/2+141-tw(&F14,T("Cancel"))/2,noty+5,T("Cancel"),TXT);return;}
	box(W/2-40,noty,80,30,7,mix(PAN,CYA,130),mix(PAN,CYA,36));text(&F14,W/2-tw(&F14,"OK")/2,noty+5,"OK",CYA);}
#define NPQ 10
#define PRH 36 /* alto de cada fila: con diez aun caben en 800x560 */
/* ventanitas propias: 1 presentacion, 2 preferencias */
#include "kofi.h"
#include "logo.h"
#define AY 106 /* lo que baja el texto del About por el dibujo */
static int upst,want_upd=1; /* 0 sin mirar, 1 mirando, 2 al dia, 3 hay nueva, 4 instalando, 5 instalada */
int dlg; static int gx_,gy_,gw_,gh_,gb1,gb2;
#define PRW 210
#define PLW 204
static int lines(const char*s,int x,int y,u32 c,int go){int w=0,i;char l[130];while(*s){for(i=0;*s&&*s!='\n';s++)if(i<129)l[i++]=*s;l[i]=0;if(*s)s++;i=tw(&F14,l);if(i>w)w=i;if(go)text(&F14,x+(go-i)/2,y,l,c);y+=21;}return go?y:w;}
static const char*const ab[3]={"The demoscene on your Amiga, one click away.\nBrowse, download and watch demos without leaving the Workbench.","Amigatronics","Demos, pictures and credits: pouet.net and scene.org\nEmulator based on E-UAE, by Bernd Schmidt, Richard Drummond and others\nFree software, GNU General Public License"};
static const char*const pq[NPQ]={"Language","Run demos in","Emulated demos","Time per demo in playlists","Scanlines","Sound in emulation","Skin","Log, to report problems","XPK, for some old demos","Updates"};
static void dbtn(int id,int x,int y,int w,const char*s,int on){int h=hot==id;box(x,y,w,30,7,h?CYA:on?mix(PAN,CYA,130):LINE,on||h?mix(PAN,CYA,h?70:36):PAN);text(&F14,x+(w-tw(&F14,s))/2,y+5,s,on?CYA:TXT);}
static void drawdlg(void){int k,w=0,y;noclip();arect(0,HDR,W,H-HDR,SHD,150);
	if(dlg==3){w=24+90+20+PRW+24;gh_=52+2*42+58;}else if(dlg==1){for(k=0;k<3;k++){int q=lines(T(ab[k]),0,0,0,0);if(q>w)w=q;}w+=56;gh_=358+AY;}else{w=24+PLW+20+PRW+24; /* ancho fijo: no cambia con el idioma */gh_=52+NPQ*PRH+58;}
	gw_=w;gx_=(W-w)/2;gy_=HDR+(H-HDR-24-gh_)/2;box(gx_-1,gy_-1,w+2,gh_+2,12,mix(LINE,CYA,120),PAN);
	if(dlg==1){int x=gx_+(w-GW)/2,j;static u32 gb[GW*GH];for(j=0;j<GW*GH;j++)gb[j]=mix(PAN,gpal[gpix[j]],galf[j]+(galf[j]>>7));image(x,gy_+12,gb,GW,GH);text(&F14,gx_+(w-tw(&F14,VERSION))/2,gy_+72+AY,VERSION,DIM);
		y=lines(T(ab[0]),gx_,gy_+96+AY,TXT,w);y=lines(ab[1],gx_,y+10,ORA,w);lines(T(ab[2]),gx_,y+10,DIM,w);gb1=tw(&F14,T("Visit our web site"))+32;gb2=90;y=gy_+270+AY;x=gx_+(w-gb1-gb2-12)/2;dbtn(H_DWEB,x,y,gb1,T("Visit our web site"),0);dbtn(H_DOK,x+gb1+12,y,gb2,T("OK"),1);
		x=gx_+(w-KW)/2;y=gy_+314+AY;{int i,j,h=hot==H_KOFI;static u32 kb[KW*KH];for(i=0;i<KW*KH;i++){u32 c=kpal[kpix[i]];kb[i]=h?mix(c,0xffffff,40):c;}image(x,y,kb,KW,KH);rmask(x,y,KW,KH,9,PAN);(void)j;}}
	else if(dlg==3){static const char*const yn[2]={"From","To"};text(&F22,gx_+24,gy_+12,T("Years"),TXT);for(k=0;k<2;k++){char b[12];int v=k?yto:yfrom,x=gx_+w-24-PRW,b0=H_Y0+4*k,i;y=gy_+52+k*42;b[0]=0;scatn(b,v,12);text(&F14,gx_+24,y+5,T(yn[k]),DIM);box(x,y,PRW,30,7,hot>=b0&&hot<b0+4?mix(LINE,CYA,110):LINE,BG);{const char*s=v?b:T("Any");text(&F14,x+(PRW-tw(&F14,s))/2,y+5,s,TXT);}
			for(i=0;i<2;i++){u32 c=hot==b0+i?TXT:CYA,c2=hot==b0+3-i?TXT:CYA;if(!i){tri(x+10,y+10,-6,10,c);tri(x+17,y+10,-6,10,c);tri(x+PRW-23,y+10,6,10,c2);tri(x+PRW-16,y+10,6,10,c2);}else{tri(x+42,y+10,-7,10,c);tri(x+PRW-49,y+10,7,10,c2);}}}
		y=gy_+gh_-46;dbtn(H_YCLR,gx_+w/2-96,y,90,T("Clear"),0);dbtn(H_DOK,gx_+w/2+6,y,90,T("OK"),1);}
	else{static const char*const mn[3]={"Auto","Native","Emulation"},*const sn[3]={"Off","Soft","Strong"};text(&F22,gx_+24,gy_+12,T("Preferences"),TXT);for(k=0;k<NPQ-2;k++){char b[20];const char*s=k==0?lname:k==1?T(mn[mode]):k==2?T(full?"Full screen":"In the window"):k==3?(limit?b:T("No limit")):k==4?T(sn[scan]):k==5?(ahi_?"AHI":"Paula"):k==7?T(logon?"On":"Off"):skin[0]?skin:T("Default");int x=gx_+w-24-PRW,h=hot==H_P0+2*k||hot==H_P0+2*k+1;y=gy_+52+k*PRH;b[0]=0;scatn(b,limit,20);scat(b," min",20);textw(&F14,gx_+24,y+5,T(pq[k]),DIM,PLW);box(x,y,PRW,30,7,h?mix(LINE,CYA,110):LINE,BG);text(&F14,x+(PRW-tw(&F14,s))/2,y+5,s,TXT);tri(x+12,y+10,-8,10,hot==H_P0+2*k?TXT:CYA);tri(x+PRW-20,y+10,8,10,hot==H_P0+2*k+1?TXT:CYA);}
		y=gy_+52+k*PRH;textw(&F14,gx_+24,y+5,T(pq[k]),DIM,PLW);dbtn(H_P0+2*k,gx_+w-24-PRW,y,PRW,T(xpkok?"Installed":"Install"),!xpkok);k++;
		y=gy_+52+k*PRH;textw(&F14,gx_+24,y+5,T(pq[k]),DIM,PLW);{char b[60];scpy(b,T(upst==1?"Checking...":upst==2?"Up to date":upst==3?"Install version ":upst==4?"Installing...":upst==5?"Restart DemoScout":"Check now"),60);if(upst==3)scat(b,upver,60);if(upst==4&&ptotal>0&&pstage==1){scpy(b,T("Downloading..."),60);scat(b," ",60);scatn(b,(pgot>>8)*100/((ptotal>>8)+1),60);scat(b,"%",60);}dbtn(H_P0+2*k,gx_+w-24-PRW,y,PRW,b,upst==3||upst==5);}
		dbtn(H_DOK,gx_+(w-90)/2,gy_+gh_-46,90,T("OK"),1);
#ifdef HOST
	for(k=0;k<NPQ;k++){extern int maxl;int q=tw(&F14,T(pq[k]));if(q>maxl)maxl=q;}
#endif
	}}
static int hitdlg(int x,int y){int k=y-(dlg==1?gy_+270+AY:gy_+gh_-46);if(dlg==1&&k>=44&&k<44+KH&&x>=gx_+(gw_-KW)/2&&x<gx_+(gw_-KW)/2+KW)return H_KOFI;if(dlg==3){int o=gx_+gw_/2;if(k>=0&&k<30)return x>=o-96&&x<o-6?H_YCLR:x>=o+6&&x<o+96?H_DOK:0;k=y-gy_-52;x-=gx_+gw_-24-PRW;if(k>=0&&k<84&&k%42<30&&x>=0&&x<PRW)return H_Y0+4*(k/42)+(x<30?0:x<PRW/2?1:x<PRW-30?2:3);return 0;}if(k>=0&&k<30){if(dlg==1){int o=gx_+(gw_-gb1-gb2-12)/2;return x>=o&&x<o+gb1?H_DWEB:x>=o+gb1+12&&x<o+gb1+12+gb2?H_DOK:0;}k=gx_+(gw_-90)/2;return x>=k&&x<k+90?H_DOK:0;}
	if(dlg==2){k=y-gy_-52;x-=gx_+gw_-24-PRW;if(k>=0&&k<NPQ*PRH&&k%PRH<30&&x>=0&&x<PRW)return H_P0+2*(k/PRH)+(x>=PRW/2);}return 0;}
static int lt;
/* mini reproductor: botones, pantallita LCD, restaurar y cerrar */
static void drawmini(void){int cy=MINIH/2,en=party||emu||canplay(),x,i,f=hot==H_PLAY&&en;u32 c,q=f?INK:en?CYA:FAINT;noclip();grad(0,0,W,H,PAN2,BG);
	disc(47,cy,11,en?CYA:LINE);if(!f)disc(47,cy,10,mix(PAN,CYA,en?26:0));if(party||emu)rect(44,cy-3,7,7,q);else tri(45,cy-4,7,9,q);
	c=hot==H_PREV?TXT:SOFT;tri(20,cy-4,-7,8,c);rect(18,cy-4,1,8,c);c=hot==H_NEXT?TXT:SOFT;tri(67,cy-4,7,8,c);rect(75,cy-4,1,8,c);
	if(mpic){rect(8,MINIH,384,288,0);if(pic.p&&!emu){int w=384,h=pic.h*384/pic.w;u32*b;if(h>288){h=288;w=pic.w*288/pic.h;}if((b=rescale(pic.p,pic.w,pic.h,w,h,0))){image(8+(384-w)/2,MINIH+(288-h)/2,b,w,h);unmem(b);}}}
	x=W-100;c=hot==H_MCRT?TXT:scan?CYA:mix(DIM,BG,90);for(i=0;i<4;i++)rect(x+5,cy-5+i*3,11,1,c); /* scanlines */
	x=W-76;c=hot==H_FOLD?TXT:SOFT;for(i=0;i<6;i++){int y=mpic?cy+2-i:cy-3+i;rect(x+5+i,y,1,2,c);rect(x+15-i,y,1,2,c);}
	x=W-52;c=hot==H_MINI?TXT:SOFT;rect(x+5,cy-5,10,2,c);rect(x+5,cy+4,10,1,c);rect(x+5,cy-5,1,10,c);rect(x+14,cy-5,1,10,c);
	x+=24;c=hot==H_CLOSE?MAG:SOFT;for(i=0;i<8;i++){rect(x+6+i,cy-4+i,2,1,c);rect(x+13-i,cy-4+i,2,1,c);}
	ui_lcd(lt);edge(0,H);}
void ui_draw(void){if(mini){dlg=0;if(note)action=A_MINI;drawmini();return;}noclip();left();list();{const char*n=note;note=0;ui_lcd(lt);note=n;}if(note)drawnote();else if(dlg)drawdlg();}
/* imagen del emulador, a 4:3 dentro de la pantalla del reproductor */
void ui_scale(const u32*src,int w,int h,u32*dst,int mod,int dw,int dh){static u16 xm[2050];static int ow,osw;int x,y;if(dw>2050)dw=2050;if(ow!=dw||osw!=w){ow=dw;osw=w;for(x=0;x<dw;x++)xm[x]=x*w/dw;}
	for(y=0;y<dh;y++){const u32*s=src+(y*h/dh)*w;u32*d=dst+y*mod;const u16*m=xm;int n=dw;
		if(!scan||!(y&1)){if(dw==2*w){n=w;while(n--){u32 c=*s++;*d++=c;*d++=c;}}else while(n--)*d++=s[*m++];}else if(scan==1)while(n--){u32 c=s[*m++];*d++=c-(c>>2&0x3f3f3f);}else while(n--){u32 c=s[*m++];*d++=c>>1&0x7f7f7f;}}}
void ui_frame(const u32*src,int w,int h){if(mini){emx=8;emy=MINIH;emw=384;emh=288;}else{emh=sh-4;emw=emh*4/3;if(emw>sw){emw=sw;emh=emw*3/4;}emx=sx+(sw-emw)/2;emy=sy+(sh-emh)/2;}if(note||dlg||(mini&&!mpic)||!src)return;ui_scale(src,w,h,fb+emy*fbw+emx,fbw,emw,emh);}
int ui_over(void){return note||dlg;} /* hay un aviso o un dialogo encima: no repintar trozos sueltos */
int ui_inscreen(int x,int y){if(!emu||note||dlg)return 0;if(mini)return mpic&&x>=8&&x<392&&y>=MINIH&&y<MINIH+288;return x>=sx&&x<sx+sw&&y>=sy&&y<sy+sh;}
/* ---------- pantalla LCD de puntos ---------- */
static int lcdch(int c){c&=255;if(c>=0x80&&c<0x90)c="ACELNSZZ"[c&7];if(c>='a'&&c<='z')c-=32;if(c>=0xe0&&c!=0xf7)c-=32;if(c>=0xc0){static const char m[]="AAAAAAACEEEEIIIIDNOOOOO*OUUUUY S";c=m[c-0xc0];}if(c<32||c>90)c=c=='|'?'!':c=='_'?'-':c=='['?'(':c==']'?')':' ';return c-32;}
static int spin2;static char lastl[300];
void ui_lcd(int t){char s[300],r[20];int cols,x,y,n,i,j,o,rw;struct Item*i2=sel;if(note||(dlg&&t!=lt)||lcw<60)return;lt=t;s[0]=r[0]=0;clip(lcx,lcy,lcw,lch);
	if(running&&emu&&ebusy){/* corto, para que quede fijo y se lea de un vistazo */scpy(s,T(ebusy==2?"UNPACKING ":"LOADING "),300);for(n=slen(s);n&&s[n-1]==' ';)s[--n]=0;scat(s,"...",300);scatn(r,esecs,20);scat(r,"s",20);}
	else if(running){scpy(s,emu?T("PLAYING: "):T("NOW PLAYING: "),300);scat(s,runname,300);}
	else if(busyjob==J_BOOT){scpy(s,T("RECORDING DISK"),300);scatn(r,pgot*100/80,20);scat(r,"%",20);}
	else if(busyjob==J_XPK)scpy(s,pstage==2?T("INSTALLING XPK"):T("LOADING XPK"),300);
	else if(busyjob==J_AHI){s32 g=pgot>>10,k=ptotal>>10;scpy(s,pstage==2?T("INSTALLING AHI"):T("LOADING AHI"),300);if(pstage!=2&&k>0){scatn(r,g>=k?100:g*100/k,20);scat(r,"%",20);}}
	else if(busyjob==J_GET){s32 g=pgot>>10,k=ptotal>>10;scpy(s,pstage==2?T("UNPACKING "):T("LOADING "),300);if(sel)scat(s,sel->title,300);if(pstage!=2){if(k>0){scatn(r,g>=k?100:g*100/k,20);scat(r,"%",20);}else{scatn(r,g,20);scat(r,"K",20);}}}
	else if(party&&pst==5){scpy(s,T("NEXT DEMO IN "),300);scatn(s,1+(100-ptick)/25,300);}
	else if(i2){{struct Item*m=mine(i2->id);scpy(s,m&&playable(m)?(useemu(m)?T("READY: "):T("READY (NATIVE): ")):"",300);}scat(s,i2->title,300);if(i2->group[0]){scat(s,T(" BY "),300);scat(s,i2->group,300);}if(detok&&det.np){scat(s," - ",300);scat(s,det.party[0],300);}}
	else scpy(s,T("DEMOSCOUT - PICK A DEMO"),300);
	if(party&&!r[0]){scatn(r,pp+1,20);scat(r,"/",20);scatn(r,pn,20);}
	if(!seq(s,lastl,14)){spin2=t;scpy(lastl,s,300);}
	if(!mini)rect(lcx,lcy,lcw,lch,BG);box(lcx,lcy,lcw,lch,mini?6:8,LINE,pal[C_LCDB]);
	cols=(lcw-14)/(mini?2:3);x=lcx+7;y=lcy+(mini?4:6);rw=r[0]?(int)slen(r)*6+9:0;n=slen(s)*6;o=0;if(n>cols-rw){int d=t-spin2;o=d<40?0:(d-40)%(n+18);n+=18;}
	{u32 lh=(pal[C_LCDB]&0xff00)>0x8000?pal[C_LCD1]:mix(pal[C_LCD1],0xffffff,70);for(i=0;i<cols;i++){int b=0,k;if(i<cols-rw){k=i+o;if(n>cols-rw)k%=n;if(k/6<(int)slen(s)&&k%6<5)b=lcdf[lcdch(s[k/6])][k%6];}else{k=i-(cols-rw)-9;if(k<-2)continue;if(k>=0&&k/6<(int)slen(r)&&k%6<5)b=lcdf[lcdch(r[k/6])][k%6];}
		if(mini){for(j=0;j<7;j++)if(b>>j&1){rect(x+i*2,y+j*2,2,2,mix(pal[C_LCDB],pal[C_LCD1],150));rect(x+i*2,y+j*2,1,1,lh);}}else for(j=0;j<7;j++)rect(x+i*3,y+j*3,2,2,b>>j&1?(j<3?lh:pal[C_LCD1]):pal[C_LCD0]);}}
	noclip();}
/* ---------- raton y teclado ---------- */
static int filthit(int x){static const int id[6]={H_F0,H_F1,H_F2,H_F3,H_TYPE,H_STAR};int w[6]={FW0,FW1,FW2,FW3,FW4,26},k;for(k=0;k<6;k++){if(x<w[k])return id[k];x-=w[k]+FG;if(x<0)return 0;}return 0;}
static int hit(int x,int y){int w=(PW-24-12)/4,cy=try_+32,cx=CX;if(dlg&&!mini&&y>=HDR)return hitdlg(x,y);
	if(mini)return y<3||y>=MINIH-3?0:x>=8&&x<32?H_PREV:x>=33&&x<61?H_PLAY:x>=62&&x<84?H_NEXT:x>=W-102&&x<W-78?H_MCRT:x>=W-78&&x<W-54?H_FOLD:x>=W-54&&x<W-29?H_MINI:x>=W-29&&x<W-4?H_CLOSE:0;
	if(y>=H-24&&x<W-24){int a=W-28-tw(&F12,"by Amigatronics"),b=a-tw(&F12,T("Preferences"))-FSEP-17;return x>=a-8?H_SITE:x>=b-6&&x<a-16?H_PREFS:0;}if(y<HDR&&x<220&&y>6)return H_SITE;
	if(y<HDR){if(y>=6&&y<36){if(x>=W-98&&x<W-68)return H_MINI;if(x>=W-68&&x<W-38)return H_DEPTH;if(x>=W-38&&x<W-6)return H_CLOSE;}return 0;}if(x<LW){if(y>=cy+21&&y<cy+42){int k;for(k=0;k<4;k++)if(x>=mx0[k]&&x<mx1[k])return H_MNAT+k;return 0;}if(ma1&&y>=mcy&&y<mcy+19)return x>=ma0&&x<ma1?H_MAGA:x>=mo0&&x<mo1?H_MOCS:0;if(y<cy-20||y>cy+20)return 0;if(x>=crtx()&&x<crtx()+52)return H_CRT;if(x>cx-20&&x<cx+20)return H_PLAY;if(x>cx-76&&x<cx-40)return H_PREV;if(x>cx+40&&x<cx+76)return H_NEXT;if(x>=sx+4&&x<sx+114)return H_GET;if(x>=sx+sw-114&&x<sx+sw-4)return H_DIR;return 0;}
	x-=PX+10;y-=HDR;if(y>=14&&y<44&&x>=0){int t=x/(w+4);return t<3?H_TAB0+t:t==3?H_TAB3:0;}if(y>=52&&y<80){if(x<0)return 0;if(YROW)return x<62?H_SMODE:x>=PW-24-64&&x<PW-24?H_YEAR:x>=68&&x<PW-24-70?H_SEARCH:0;w=(PW-24-18)/4;x/=w+6;return x==0?H_ALL:x==1?H_SHUF:x==2?H_LIM:x==3?H_CLR:0;}if(y>=86&&y<114)if(tab==3)return naming||x<0?0:x<60?H_SAVE:x>=66&&x<126?H_OPEN:0;else return x<0?0:filthit(x);
	y+=HDR;if(tab==3&&browse){int n=ptop+(y-LY)/PH;if(y<LY||y>=LY+LH||n>=npls||x<0||x>PW-28)return 0;return x>=PW-28-(parm==H_PDEL+n?72:32)?H_PDEL+n:H_PL+n;}if(y>=LY&&y<LY+LH){if(x>=PW-26)return H_BAR;{int n=top[tab]+(y-LY)/RH;if(!nth(n))return 0;return x>=PW-28-30?((y-LY)%RH<34?H_ADD+n:H_FAV+n):H_ROW+n;}}return 0;}
static void bar(int y){int n=count(),v=LH/RH;if(n>v){top[tab]=((y-LY)*(n-v)+LH/2)/LH;clamp();}}
static void step(int d){int i=idx(sel);struct Item*n=nth(i<0?0:i+d<0?0:i+d);if(n){setsel(n);see();}}
static void stop(void){if(emu)action=A_EMUSTOP;if(party){party=0;pst=0;want_play=want_get=0;ui_status(running&&!emu?"Playlist stopped. The demo on screen has to be ended by hand":"Playlist stopped");}}
/* sin Kickstart 1.3 las demos de A500 se emulan en un A1200: se explica una vez, antes de la primera */
static void askxpk(int q){note=q==1?"XPK is a set of free libraries that some old demos use to unpack their files.\n\nDownload it from Aminet (about 220 KB) and install it now?":"This demo needs XPK, a set of free libraries to unpack its files,\nand it is not installed on this Amiga.\n\nDownload it from Aminet (about 220 KB) and install it now?";notec=q==1?4:5;}
static void launch(struct Item*m){if(!party&&!mini&&(m->kind&15)==K_EXE&&!xpkhave()){char p[340];scpy(p,m->dir,340);scat(p,"/",340);scat(p,m->exe,340);if(xpkuses(p)){askxpk(2);return;}}if(useemu(m)&&!rom13&&!ui_wantaga(m)&&!romtold&&!party&&!mini){romtold=1;note="There is no Kickstart 1.3 in the ROMs drawer of DemoScout.\nWithout it, this Amiga 500 demo will be emulated on an Amiga 1200,\nwhich is quite a lot slower and may look wrong.\n\nCopy the file there with any name when you can. Watch the demo anyway?";notec=3;return;}action=useemu(m)?A_EMU:A_LAUNCH;}
/* un disco en modo nativo: hay que grabarlo y reiniciar, asi que primero se pregunta */
static void cant(struct Item*m){if((m->kind&15)==K_DISK&&mode==M_NATIVE){note="This disk will be recorded on the floppy in DF0:, which will be erased,\nand then the Amiga will restart. Unsaved work will be lost.\n\nPut in an 880 KB floppy without write protection.\nTo come back, take the floppy out and restart.\n\nWith a Gotek, choose a writable image, or save the ADF for its USB stick.";notec=1;}else note=whynot(m);}
static void play(void){if(busyjob==J_BOOT)return;if(emu){if(party)party=pst=0;action=A_EMUSTOP;return;}struct Item*m=sel?mine(sel->id):0;if(party){stop();return;}if(!sel)return;if(running){ui_status("A demo is already running");return;}if(m){if(playable(m))launch(m);else cant(m);}else if(detok&&det.dl[0]&&busyjob!=J_GET){want_get=1;want_play=1;}else if(detok&&!det.dl[0])ui_status("This production has no download link");}
static struct Item*clone(struct Item*i){struct Item*n=mem(sizeof*n);if(n){*n=*i;n->next=0;n->thumb=0;n->tstate=0;if(i->thumb&&(n->thumb=mem(TW*TH*4))){copy(n->thumb,i->thumb,TW*TH*4);n->tstate=2;}}return n;}
static void addto(int l,struct Item*i){struct Item**p=&lists[l],*n;while(*p)p=&(*p)->next;if(!inl(l,i->id)&&(n=clone(i)))*p=n;}
#define addlist(i) addto(TAB_LIST,i)
#define dellist(id) delfrom(TAB_LIST,id)
static void delfrom(int l,s32 id){struct Item**p=&lists[l],*o;while(*p&&(*p)->id!=id)p=&(*p)->next;if((o=*p)){if(o==sel)setsel(0);*p=o->next;o->next=0;freeitems(o);}}
static void mixorder(void){int i;static u32 r=1;r+=ticks*7919u+1;if(shuffle)for(i=pn-1;i>0;i--){int j;s32 t;r=r*1103515245u+12345;j=(r>>12)%(i+1);t=porder[i];porder[i]=porder[j];porder[j]=t;}}
static void startparty(void){struct Item*i;int k;if(running){ui_status("A demo is already running");return;}pn=0;for(k=0;(i=nth(k))&&pn<256;k++)porder[pn++]=i->id;if(!pn)return;party=1;pst=1;pp=misses=0;mixorder();ui_status("Playlist started");}
static void nextup(void){s32 last=porder[pp];pp++;if(pp>=pn){pp=0;mixorder();if(shuffle&&pn>1&&porder[0]==last){porder[0]=porder[pn-1];porder[pn-1]=last;}}pst=5;ptick=0;}
static void skipit(const char*s){ui_status(s);if(++misses>=pn){party=0;pst=0;ui_status("The playlist stopped: none of its demos can be launched here");}else nextup();}
void ui_started(int ok){if(ok){running=1;misses=0;runname[0]=0;if(sel){scpy(runname,sel->title,200);if(sel->group[0]){scat(runname,T(" BY "),200);scat(runname,sel->group,200);}if(detok&&det.np){scat(runname," - ",200);scat(runname,det.party[0],200);}}if(party)pst=4;}else if(party)skipit("Could not start the demo");}
/* al terminar se dice la velocidad media; durante la demo ya la ensenan las barritas */
void ui_ended(void){char b[200];int n=emu&&avn>250?avs/avn:0;b[0]=0;if(n){scpy(b,T("The demo has finished. Average speed: "),200);scatn(b,n,200);scat(b," %",200);if(n<90)scat(b,T(emumodel&&!rom13?". It would run faster with a Kickstart 1.3 in the ROMs drawer":". It would run smoother on a Pi 4 or CM4"),200);}ui_status(n?b:"The demo has finished");running=emu=ahion=ebusy=0;avs=avn=0;ui_power(0);emt=0;if(party)nextup();}
int ui_tick(void){int k;struct Item*i=0;ticks++;if(emu&&power){avs+=power;avn++;}if(emu&&party&&limit&&++emt>=limit*60*25){emt=0;ui_status("Time is up: next demo");action=A_EMUSTOP;}if(!party)return 0;
	switch(pst){case 1:for(k=4;k>=0&&!i;k--)for(i=lists[k];i;i=i->next)if(i->id==porder[pp])break;if(!i){skipit("Skipped: not in the lists any more");return 1;}setsel(i);pst=2;return 1;
	case 2:if(!sel||sel->id!=porder[pp]){pst=1;return 0;}i=mine(sel->id);if(i){if(playable(i)){if(detok||failed[2]){launch(i);pst=3;}}else{skipit("Skipped: this demo cannot be launched here");return 1;}}
		else if(detok){if(!det.dl[0]){skipit("Skipped: no download link");return 1;}want_get=want_play=1;pst=3;}else if(failed[2]){skipit("Skipped: no connection");return 1;}return 0;
	case 5:if(++ptick>=100)pst=1;return 0;}return 0;}
static void droplist(void){struct Item*i;for(i=lists[3];i;i=i->next)if(i==sel){setsel(0);break;}freeitems(lists[3]);lists[3]=0;}
static void rescan(void){npls=listdir(PLDIR,pls,64);if(ptop>=npls)ptop=0;}
static void plpath(char*b,const char*n){scpy(b,PLDIR,80);scat(b,n,80);}
static void savelist(void){char p[80],b[100];int l=slen(pedit);while(l&&pedit[l-1]==' ')pedit[--l]=0;naming=0;if(!l)return;plpath(p,pedit);
	{int k,ex=0;rescan();for(k=0;k<npls;k++)if(seq(pls[k],pedit,32))ex=1;if(ex&&!seq(pname,pedit,32)&&parm!=H_SAVE){parm=H_SAVE;naming=1;ui_status("That name is already used. Press Return again to replace it");return;}}
	parm=-1;mkdirp(p);delfile(p);putlist(p,lists[3]);{s32 n;char*t=loadfile(p,&n);if(!t){ui_status("The playlist could not be saved");return;}unmem(t);}scpy(pname,pedit,32);pdirty=0;scpy(b,T("Playlist saved: "),100);scat(b,pname,100);ui_status(b);rescan();}
static void plclick(int h){char p[80],b[100];int k=h>=H_PDEL?h-H_PDEL:h-H_PL;if(k>=npls)return;plpath(p,pls[k]);
	if(h>=H_PDEL){if(parm!=h){parm=h;return;}parm=-1;delfile(p);if(seq(pls[k],pname,32)){pname[0]=0;pdirty=1;}rescan();ui_status("Playlist deleted");return;}
	if(party){parm=-1;ui_status("Stop the playlist first");return;}
	if(lists[3]&&pdirty&&parm!=h){parm=h;ui_status("The current list is not saved. Click again to open this one anyway");return;}
	parm=-1;droplist();lists[3]=getlist(p);scpy(pname,pls[k],32);pdirty=0;browse=0;top[3]=0;putlist(PLAYLIST,lists[3]);scpy(b,T("Playlist opened: "),100);scat(b,pname,100);ui_status(b);}
static void cyclim(int d){static const u8 v[5]={0,2,3,5,10};int i;for(i=0;i<5&&v[i]!=limit;i++);limit=v[(i+d+5)%5];}
int ui_click(int x,int y){int h;struct Item*i;if(note&&y>=HDR){if(!notec)note=0;else if(notec>=2){if(y>=noty&&y<noty+30&&x>=W/2-110&&x<W/2+110&&(x<W/2-10||x>=W/2+10)){int q=notec;note=0;notec=0;if(x<W/2){if(q==2)want_ahi=1;else if(q>=4)want_xpk=q-3;else{struct Item*m=sel?mine(sel->id):0;if(m&&!running)launch(m);}}}}else if(y>=noty&&y<noty+30&&x>=W/2-191&&x<W/2+191){if(x<W/2-91){note=0;notec=0;want_boot=1;}else if(x>=W/2+91)note=0,notec=0;else if(x>=W/2-81&&x<W/2+81){note=0;notec=0;want_boot=2;}}return 1;}h=hit(x,y);focus=0;if(dlg&&y>=HDR&&!h){if(x<gx_||x>=gx_+gw_||y<gy_||y>=gy_+gh_)dlg=0;return 1;}if(naming&&y>=HDR){naming=0;parm=-1;}if(h!=parm&&h<H_PL)parm=-1;if((mini||y<HDR)&&!h){grab=1;return 0;}if(!mini&&x>=W-20&&y>=H-20){grab=2;return 0;}if(h>=H_FAV){i=nth(h-H_FAV);if(i){char b[100];scpy(b,i->title,100);if(inl(TAB_FAV,i->id)){delfrom(TAB_FAV,i->id);scat(b,T(": out of your favorites"),100);}else{addto(TAB_FAV,i);scat(b,T(": in your favorites"),100);}ui_status(b);putlist(FAVS,lists[TAB_FAV]);}return 1;}if(h>=H_PL){plclick(h);return 1;}if(h>=H_ADD){pdirty=1;i=nth(h-H_ADD);if(!i)return 1;if(inlist(i->id)){char b[100];scpy(b,i->title,100);dellist(i->id);scat(b,T(": out of the playlist"),100);ui_status(b);}else{addlist(i);ui_status("Added to the playlist");}putlist(PLAYLIST,lists[TAB_LIST]);return 1;}if(h>=H_ROW){setsel(nth(h-H_ROW));return 1;}
	switch(h){case H_TAB0:case H_TAB1:case H_TAB2:if(tab==h-H_TAB0&&tab==0)want_list=1;tab=h-H_TAB0;if(tab==1){focus=1;ofav=0;}break;case H_F0:case H_F1:case H_F2:filter=h-H_F0;break;case H_CLOSE:action=A_CLOSE;return 0;case H_DEPTH:action=A_DEPTH;return 0;case H_MINI:action=A_MINI;return 0;case H_MCRT:{static int last=1;if(scan){last=scan;scan=0;}else scan=last;ui_status(scan==0?"Scanlines off":scan==1?"Scanlines: soft":"Scanlines: strong");return 1;}case H_FOLD:mfold=!mfold;action=A_FOLD;return 0;case H_CRT:scan=(scan+1)%3;ui_status(scan==0?"Scanlines off":scan==1?"Scanlines: soft":"Scanlines: strong");break;case H_TAB3:tab=3;browse=0;break;case H_FULL:full=!full;if(emu)action=A_FULL;ui_status(full?"Emulation: full screen. Esc or F goes back to the window":"Emulation: demos run here, inside the player");break;case H_STAR:ofav=!ofav;top[tab]=0;break;case H_MODE:case H_MNAT:case H_MEMU:mode=h==H_MODE?M_AUTO:h==H_MNAT?M_NATIVE:M_WINDOW;ui_status(mode==M_AUTO?"Auto: old demos and boot disks in the emulator, the rest native":mode==M_NATIVE?"Native: demos take over the whole Amiga":"Emulation: demos run here, inside the player");break;
	case H_LIM:if(tab==2){char b[60];order=(order+1)&3;sortmine();top[2]=0;scpy(b,T("Sorted by: "),60);scat(b,T(ordn[order]),60);ui_status(b);break;}cyclim(1);ui_status(limit?"Playlist: time limit for the emulated demos":"Playlist: no time limit");break;case H_SITE:dlg=1;break;case H_PREFS:dlg=2;xpkok=xpkhave();break;case H_DOK:dlg=0;break;case H_DWEB:dlg=0;action=A_SITE;break;case H_KOFI:dlg=0;action=A_KOFI;break;case H_P0+14:case H_P0+15:logon=!logon;if(logon){dlg=0;notec=0;note="From now on DemoScout writes down how each demo you watch in Emulation runs.\n\nPlay the demo that fails, stop it, and send the file with its name,\nfrom the Logs drawer of DemoScout, to amigatronics@amigatronics.com\n\nNothing personal is written, and nothing is sent by itself.\nWhen you finish you can turn it off here, in Preferences.";}break;case H_P0+16:case H_P0+17:if(xpkok)ui_status("XPK is already installed");else if(running)ui_status("End the demo on screen first");else{dlg=0;askxpk(1);}break;case H_P0+18:case H_P0+19:if(upst==5)action=A_RESTART;else if(upst==3){if(running)ui_status("End the demo on screen first");else want_upd=3;}else if(upst!=1&&upst!=4)want_upd=2;break;case H_TYPE:tfil=(tfil+1)&3;top[tab]=0;break;
	case H_MAGA:case H_MOCS:if(running)ui_status("End the demo on screen first");else if(h==H_MAGA&&!rom3)ui_status("There is no Kickstart 3.x in the ROMs drawer");else if(h==H_MOCS&&!rom13)ui_status("There is no Kickstart 1.3 in the ROMs drawer");else if(sel){setaga(sel->id,h==H_MAGA);ui_status(h==H_MAGA?"This demo will be emulated on an Amiga 1200 (AGA)":"This demo will be emulated on an Amiga 500 (OCS)");}break;
	case H_P0:case H_P0+1:nextlang(h==H_P0?-1:1);break;case H_P0+2:case H_P0+3:mode=(mode+(h&1^H_P0&1?1:2))%3;break;case H_P0+4:case H_P0+5:full=!full;if(emu)action=A_FULL;break;case H_P0+6:case H_P0+7:cyclim(h==H_P0+6?-1:1);break;case H_P0+12:case H_P0+13:nextskin(h==H_P0+12?-1:1);break;case H_P0+10:case H_P0+11:if(!ahi_&&!ahihave()){dlg=0;note="AHI is not installed on this Amiga.\nIt is only needed to play the demos through a sound card or another AHI output.\n\nDownload it from Aminet (about 800 KB) and install it now?";notec=2;break;}ahi_=!ahi_;ui_status(emu?"The new sound output will be used in the next demo":ahi_?"Emulated demos will sound through AHI":"Emulated demos will sound through Paula");break;case H_P0+8:case H_P0+9:scan=(scan+(h==H_P0+8?2:1))%3;break;
	case H_SAVE:if(lists[3]){naming=1;browse=0;scpy(pedit,pname,32);ui_status("Type a name for the playlist and press Return");}break;case H_OPEN:browse=!browse;if(browse)rescan();break;case H_F3:filter=3;if(!(hasppc()&3)&&!noted){noted=1;note=hasppc()&4?"PowerPC card found, but WarpOS is not installed yet.\nInstall WarpUP to run the PowerPC demos.":"No PowerPC found on this Amiga.\nPiStorm cannot emulate it yet, so real PowerPC demos will not run here.\nYou can still browse them, and the ones for 68k with a graphics card do work.";}break;
	case H_ALL:if(party)stop();else startparty();break;case H_SHUF:shuffle=!shuffle;ui_status(shuffle?"Shuffle on":"Shuffle off");break;case H_CLR:pdirty=1;if(tab==3){droplist();pname[0]=0;ui_status("Playlist cleared");}else{int k;for(k=0;(i=nth(k));k++)addlist(i);ui_status("All added to the playlist");}putlist(PLAYLIST,lists[TAB_LIST]);break;
	case H_SMODE:smode=(smode+1)%3;qsel=query[0]!=0;focus=1;tab=1;ui_status(smode==2?"Party and, if you like, the year: Revision 2019":smode?"Type the name of a group and press Return":"Type a name and press Return");break;case H_YEAR:dlg=3;break;case H_YCLR:yfrom=yto=0;top[tab]=0;break;
	case H_Y0:case H_Y1:case H_Y2:case H_Y3:case H_Y4:case H_Y5:case H_Y6:case H_Y7:{static const signed char d[4]={-5,-1,1,5};int k=(h-H_Y0)&3,*v=h<H_Y4?&yfrom:&yto,z=thisyear();if(!*v)*v=v==&yto&&yfrom?yfrom:v==&yfrom&&yto?yto:d[k]>0?1985:z;else{*v+=d[k];if(*v<1985||*v>z)*v=d[k]==1||d[k]==-1?0:d[k]<0?1985:z;}if(yfrom&&yto&&yfrom>yto){if(v==&yfrom)yfrom=yto;else yto=yfrom;}top[tab]=0;break;}
	case H_SEARCH:focus=1;tab=1;ofav=0;break;
	case H_PREV:case H_NEXT:if(running&&!emu){ui_status("End the demo on screen first");break;}if(emu){action=A_EMUSTOP;if(party){if(h==H_PREV)pp=(pp+pn-2)%pn;break;}}if(party){if(busyjob==J_GET)pcancel=1;pp=(pp+(h==H_NEXT?1:pn-1))%pn;want_play=want_get=0;pst=1;}else step(h==H_NEXT?1:-1);break;case H_PLAY:play();break;case H_GET:if(busyjob==J_GET||busyjob==J_BOOT){pcancel=1;ui_status("Cancelling...");}else if(sel&&!mine(sel->id)&&detok&&det.dl[0]&&busyjob!=J_GET)want_get=1;break;case H_DIR:if(sel&&mine(sel->id))action=A_FOLDER;break;case H_BAR:drag=1;bar(y);break;}
	return 1;}
int ui_move(int x,int y){int h;if(grab)return 0;if(drag){bar(y);return 1;}h=hit(x,y);if(h==hot)return 0;hot=h;return 1;}
void ui_release(void){drag=0;grab=0;}
int ui_wheel(int d,int x,int y){if(mini)return 0;(void)x;(void)y;if(tab==3&&browse){ptop+=d;if(ptop>npls-LH/PH)ptop=npls-LH/PH;if(ptop<0)ptop=0;return 1;}top[tab]+=d;clamp();return 1;}
/* 13 return, 8 borrar, 27 esc, 256 arriba, 257 abajo */
int ui_key(int c){int l=slen(query);if(note){if(!notec||c==27)note=0,notec=0;return 1;}if(dlg){dlg=0;return 1;}if(naming){int n=slen(pedit);if(c==13)savelist();else if(c==27){naming=0;parm=-1;}else if(c==8){if(n)pedit[n-1]=0;parm=-1;}else if(c>=32&&c<256&&c!=':'&&c!='/'&&c!='"'&&c!='*'&&c!='#'&&c!='?'&&n<28){pedit[n]=c;pedit[n+1]=0;parm=-1;}return 1;}if(c==256||c==257){step(c==256?-1:1);return 1;}
	if(focus){if(c==13){qsel=0;if(query[0]){want_list=2;tab=1;focus=0;filter=tfil=0;}}else if(c==27)focus=0;else if(c==8){if(qsel)query[0]=qsel=0;else if(l)query[l-1]=0;}else if(c>=32&&c<256&&l<60){if(qsel)l=qsel=0;query[l]=c;query[l+1]=0;}else return 0;return 1;}
	if(emu&&(c=='f'||c=='F')){full=!full;action=A_FULL;return 1;}if(c==27&&emu){play();return 1;}if((c=='n'||c=='N')&&(emu||party)){ui_click(CX+58,try_+32);return 1;}if(c==13||c==' '){play();return 1;}return 0;}
/* ---------- trabajos de red ---------- */
int ui_nextjob(struct Job*j){struct Item*i;int k,v=LH/RH;j->type=0;j->pic.p=0;j->items=0;j->err[0]=0;j->shot[0]=0;
	if(want_boot){struct Item*m=sel?mine(sel->id):0;int sv=want_boot==2;want_boot=0;if(m&&!running){j->type=J_BOOT;j->item=*m;pcancel=0;j->mode=sv;pgot=0;ptotal=80;ui_status(sv?"Saving the ADF...":"Recording the floppy: do not take it out");}}
	else if(want_ahi&&!running){want_ahi=0;j->type=J_AHI;pcancel=0;pgot=ptotal=0;ui_status("Downloading AHI...");}
	else if(want_xpk&&!running){j->type=J_XPK;j->mode=want_xpk;want_xpk=0;pcancel=0;pgot=ptotal=0;ui_status("Downloading XPK...");}
	else if(want_upd>1&&!running){j->type=want_upd==3?J_UPD:J_CHECK;j->mode=1;upst=want_upd==3?4:1;pcancel=0;pgot=ptotal=0;want_upd=0;ui_status(upst==4?"Downloading...":"Checking...");}
	else if(want_get&&sel&&detok){want_get=0;pcancel=0;j->type=J_GET;j->id=sel->id;j->item=*sel;j->det=det;ui_status("Downloading...");}
	else if(want_list){j->type=want_list==2?J_SEARCH:J_NEWS;scpy(j->arg,query,120);j->mode=smode;j->y0=yfrom;j->y1=yto;ui_status(want_list==2?"Searching...":"Getting the latest Amiga demos...");want_list=0;}
	else if(sel&&!detok&&!failed[2]){j->type=J_DETAIL;j->id=sel->id;scpy(j->shot,sel->shot,120);}
	else for(k=top[tab];k<=top[tab]+v&&(i=nth(k));k++)if(!i->tstate){i->tstate=1;j->type=J_THUMB;j->id=i->id;scpy(j->shot,i->shot,120);break;}
	if(!j->type&&want_upd==1&&lists[0]){want_upd=0;j->type=J_CHECK;j->mode=0;}
	busyjob=j->type;return j->type;}
static struct Item*byid(int l,s32 id){struct Item*i;for(i=lists[l];i;i=i->next)if(i->id==id)return i;return 0;}
static void dropsel(int l){struct Item*i;for(i=lists[l];i;i=i->next)if(i==sel){setsel(0);sel=0;}}
void ui_done(struct Job*j){int k;struct Item*i;char b[300];busyjob=0;pstage=0;pcancel=0;
	switch(j->type){
	case J_NEWS:case J_SEARCH:k=j->type==J_NEWS?0:1;if(!j->ok){ui_status(j->err);if(!k)failed[0]=1;if(k){dropsel(1);freeitems(lists[1]);lists[1]=0;}break;}
		dropsel(k);freeitems(lists[k]);lists[k]=j->items;top[k]=0;b[0]=0;for(k=0,i=j->items;i;i=i->next)k++;scatn(b,k,99);scat(b,j->type==J_NEWS?T(" latest Amiga productions from Pouet"):T(" Amiga productions found"),300);ui_status(b);if(j->type==J_NEWS){failed[0]=0;setnews();}if(!sel&&tab==(j->type==J_NEWS?0:1))setsel(nth(0));break;
	case J_CHECK:k=j->ok;upst=k>0?3:k>-2?2:0;if(k>0){scpy(b,"DemoScout ",300);scat(b,upver,300);scat(b,T(" is out: you can install it in Preferences"),300);ui_status(b);}else if(j->mode)ui_status(k==-2?j->err:k<0?"No version published yet":"DemoScout is up to date");break;
	case J_BOOT:if(j->ok&&j->mode){action=A_FOLDER;ui_status("The ADF is in the drawer of the demo");}else if(j->ok)action=A_REBOOT;else{scpy(noteb,j->err,260);note=noteb;notec=0;ui_status("");}break;
	case J_AHI:if(j->ok){ahi_=1;ui_status("AHI is installed: the emulated demos will sound through it");}else ui_status(j->err);break;
	case J_XPK:xpkok=xpkhave();if(j->ok){struct Item*m=sel?mine(sel->id):0;ui_status("XPK is installed");if(j->mode==2&&m&&!running&&playable(m))launch(m);}else ui_status(j->err);break;
	case J_UPD:upst=j->ok?5:3;ui_status(j->ok?"DemoScout is updated: restart it to use the new version":j->err);break;
	case J_THUMB:if(j->pic.p){u32*t=rescale(j->pic.p,j->pic.w,j->pic.h,TW,TH,1);for(k=0;k<5;k++)if((i=byid(k,j->id))&&!i->thumb&&t){i->tstate=2;if((i->thumb=mem(TW*TH*4)))copy(i->thumb,t,TW*TH*4);}if(t)unmem(t);unmem(j->pic.p);}break;
	case J_DETAIL:if(sel&&sel->id==j->id){if(j->ok){det=j->det;detok=1;if(j->pic.p){pic=j->pic;j->pic.p=0;fit();}else failed[2]=1;if(want_play){want_play=0;}}else{failed[2]=1;ui_status(j->err);}}if(j->pic.p)unmem(j->pic.p);break;
	case J_GET:i=j->items;if(i){struct Item**p=&lists[2];while(*p&&(*p)->id!=j->id)p=&(*p)->next;if(*p){struct Item*o=*p;if(o==sel)setsel(0);*p=o->next;o->next=0;freeitems(o);}{struct Item*k;int m=0;for(k=lists[2];k;k=k->next)if(k->ord>m)m=k->ord;i->ord=m+1;}i->next=lists[2];lists[2]=i;sortmine();}
		if(!j->ok)ui_status(j->err);else{scpy(b,T("Saved in "),300);scat(b,i->dir,300);if(!playable(i)){if(want_play&&!party)cant(i);}ui_status(b);if(want_play&&sel&&sel->id==j->id&&playable(i))launch(i);else if(party&&pst==3)skipit("Skipped: this demo cannot be launched here");}if(!j->ok&&party&&pst==3)skipit(j->err);want_play=0;break;}
}
