/* DemoScout 1.0 - parte de AmigaOS: arranque, ventana, red y lanzador. Isra Ortuno - Amigatronics */
#include "stub/stdlib.h"
#include <exec/types.h>
#include <exec/memory.h>
#include <exec/execbase.h>
#include <dos/dos.h>
#include <dos/dosextens.h>
#include <dos/dostags.h>
#include <workbench/startup.h>
#include <workbench/workbench.h>
#include <intuition/intuition.h>
#include <devices/timer.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/graphics.h>
#include <proto/icon.h>
#include <proto/wb.h>
#include <proto/bsdsocket.h>
#include "core.h"
#include "ssl.h"
#define EMUTYPES
#include "emu.h"
#define S(x) ((ULONG)(x))
#define AGENT "DemoScout/" VERSION " (AmigaOS 3; amigatronics.com)"
static const char ver[] __attribute__((used))="$VER: DemoScout 1.0 (26.12.2026) Amigatronics";
struct ExecBase*SysBase;struct DosLibrary*DOSBase;struct IntuitionBase*IntuitionBase;struct GfxBase*GfxBase;struct Library*IconBase,*WorkbenchBase,*CyberGfxBase;
struct Library*SocketBase,*AmiSSLMasterBase,*AmiSSLBase,*AmiSSLExtBase;static void*ctx;static int sslopen,sslerrno;
static struct WBStartup*wbmsg;static volatile int quitting;
extern LONG callonstack(struct StackSwapStruct*,LONG(*)(void));extern ULONG cwpa(void*,LONG,LONG,LONG,struct RastPort*,LONG,LONG,LONG,LONG,LONG);
void*memcpy(void*d,const void*s,unsigned long n){if(n>32)CopyMem((APTR)s,d,n);else{char*a=d;const char*b=s;while(n--)*a++=*b++;}return d;}
void*memmove(void*d,const void*s,unsigned long n){char*a=d;const char*b=s;if(a<=b||a>=b+n)return memcpy(d,s,n);while(n--)a[n]=b[n];return d;}
void*memset(void*d,int c,unsigned long n){char*a=d;while(n--)*a++=c;return d;}
int abs(int a){return a<0?-a:a;}
void*mem(u32 n){return AllocVec(n,MEMF_ANY);}void unmem(void*p){if(p)FreeVec(p);}void copy(void*d,const void*s,u32 n){memmove(d,s,n);}
char*loadfile(const char*p,s32*l){BPTR f=Open((STRPTR)p,MODE_OLDFILE);char*b=0;LONG n;if(!f)return 0;Seek(f,0,OFFSET_END);n=Seek(f,0,OFFSET_BEGINNING);if(n>=0&&(b=mem(n+1))){if(Read(f,b,n)!=n){unmem(b);b=0;}else{b[n]=0;*l=n;}}Close(f);return b;}
int savefile(const char*p,const void*d,s32 l){BPTR f=Open((STRPTR)p,MODE_NEWFILE);int ok;if(!f)return 0;ok=Write(f,(APTR)d,l)==l;Close(f);if(!ok)DeleteFile((STRPTR)p);return ok;}
void mkdirp(const char*p){char o[620],*q;BPTR l;scpy(o,p,620);for(q=o;*q;q++)if(*q=='/'){*q=0;l=Lock(o,ACCESS_READ);if(!l)l=CreateDir(o);if(l)UnLock(l);*q='/';}}
void drawericon(const char*p){char n[320];BPTR l;struct DiskObject*o;if(!IconBase)return;scpy(n,p,320);scat(n,".info",320);if((l=Lock(n,ACCESS_READ))){UnLock(l);return;}if((o=GetDefDiskObject(WBDRAWER))){o->do_CurrentX=o->do_CurrentY=NO_ICON_POSITION;PutDiskObject((STRPTR)p,o);FreeDiskObject(o);}}
void delfile(const char*p){DeleteFile((STRPTR)p);}
int fexists(const char*p){BPTR l=Lock((STRPTR)p,ACCESS_READ);if(l)UnLock(l);return l!=0;}
int renfile(const char*a,const char*b){return Rename((STRPTR)a,(STRPTR)b)!=0;}
int listdir(const char*d,char(*o)[32],int m){int n=0;BPTR l=Lock((STRPTR)d,ACCESS_READ);struct FileInfoBlock*f;if(!l)return 0;if((f=AllocDosObject(DOS_FIB,0))){if(Examine(l,f))while(n<m&&ExNext(l,f)){int k=slen(f->fib_FileName);if(f->fib_DirEntryType>0||k>31||(k>5&&seq(f->fib_FileName+k-5,".info",6)))continue;for(k=n++;k>0;k--){const char*a=o[k-1],*b=f->fib_FileName;while(*a&&(*a|32)==(*b|32)){a++;b++;}if((*a|32)<=(*b|32))break;copy(o[k],o[k-1],32);}scpy(o[k],f->fib_FileName,32);}FreeDosObject(DOS_FIB,f);}UnLock(l);return n;}
int thisyear(void){struct DateStamp d;int y;DateStamp(&d);y=1978+(d.ds_Days*4+2)/1461;return y<2026?2026:y;}
int syslang(char*b,int m){return GetVar("Language",b,m,0)>0;}
#include "net.inc"
#include "floppy.inc"
/* ---------------------------------------------------------- proceso de red */
struct AJob{struct Message m;struct Job j;};static struct AJob aj;static struct MsgPort*volatile wport,*rport;static volatile int wfail;
static void dojob(struct Job*j){err[0]=0;j->ok=0;switch(j->type){
	case J_NEWS:j->items=getnews();j->ok=j->items!=0;break;case J_SEARCH:j->items=getsearch(j->arg,j->mode,j->y0,j->y1);j->ok=j->items!=0;break;
	case J_CHECK:j->ok=upcheck();break;case J_UPD:j->ok=upinstall();break;case J_BOOT:j->ok=bootdisk(j->item.dir,j->mode);break;case J_AHI:j->ok=ahiinstall();break;case J_XPK:j->ok=xpkinstall();break;
	case J_THUMB:j->ok=getshot(j->id,j->shot,&j->pic);break;
	case J_DETAIL:j->ok=getdetail(j->id,&j->det);if(j->ok)getshot(j->id,j->det.shot[0]?j->det.shot:j->shot,&j->pic);break;
	case J_GET:j->item.thumb=0;j->item.dir[0]=0;j->ok=getdemo(&j->item,&j->det);if(j->item.dir[0]&&(j->items=memz(sizeof(struct Item)))){*j->items=j->item;j->items->next=0;j->items->thumb=0;j->items->tstate=0;}else j->ok=0;break;}
	scpy(j->err,err[0]?err:"Something went wrong",256);}
static void worker(void){struct AJob*a;struct MsgPort*p=CreateMsgPort();if(!p){wfail=1;return;}wport=p;
	for(;;){WaitPort(p);while((a=(APTR)GetMsg(p))){if(a->j.type==J_QUIT){netexit();DeleteMsgPort(p);Forbid();ReplyMsg((APTR)a);return;}dojob(&a->j);ReplyMsg((APTR)a);}}}
int hasppc(void){static int v=-1;struct Library*l;int r=0;if(v>=0)return v;if((l=OpenLibrary("powerpc.library",0))){r|=1;CloseLibrary(l);}if((l=OpenLibrary("ppc.library",0))){r|=2;CloseLibrary(l);}if(FindResident("CyberstormPPC.IDTag")||FindResident("BlizzardPPC.IDTag"))r|=4;return v=r;}
static int lowcmp(const char*a,const char*b){for(;;a++,b++){int x=*a,y=*b;if(x>='A'&&x<='Z')x+=32;if(y>='A'&&y<='Z')y+=32;if(x!=y||!x)return x-y;}}
int finddisk(const char*d,char*o,int m){BPTR l=Lock((STRPTR)d,ACCESS_READ);struct FileInfoBlock*f;char b[110];b[0]=0;if(!l)return 0;if((f=AllocDosObject(DOS_FIB,0))){if(Examine(l,f))while(ExNext(l,f)){const char*n=f->fib_FileName;int k=slen(n);if(f->fib_DirEntryType<0&&k>4&&(seq(n+k-4,".adf",5)||seq(n+k-4,".dms",5))&&(!b[0]||lowcmp(n,b)<0))scpy(b,n,110);}FreeDosObject(DOS_FIB,f);}UnLock(l);if(!b[0])return 0;scpy(o,d,m);scat(o,"/",m);scat(o,b,m);return 1;}
void walk(const char*d,void(*cb)(const char*,s32)){BPTR l=Lock((STRPTR)d,ACCESS_READ);struct FileInfoBlock*f;if(!l)return;if((f=AllocDosObject(DOS_FIB,0))){if(Examine(l,f)&&f->fib_DirEntryType>0)while(ExNext(l,f))cb(f->fib_FileName,f->fib_DirEntryType>0?-1:f->fib_Size);FreeDosObject(DOS_FIB,f);}UnLock(l);}
s32 filesize(const char*p){BPTR l=Lock((STRPTR)p,ACCESS_READ);struct FileInfoBlock*f;s32 r=-1;if(!l)return -1;if((f=AllocDosObject(DOS_FIB,0))){if(Examine(l,f)&&f->fib_DirEntryType<0)r=f->fib_Size;FreeDosObject(DOS_FIB,f);}UnLock(l);return r;}
/* Kickstarts: los de la carpeta ROMs y, si hace falta, el de este mismo Amiga */
static char romf[2][300];
static void fullname(const char*p,char*o,int m){BPTR l=Lock((STRPTR)p,ACCESS_READ);scpy(o,p,m);if(l){NameFromLock(l,o,m);UnLock(l);}}
static void romscan(void){BPTR l;struct FileInfoBlock*f;mkdirp("PROGDIR:ROMs/x");drawericon("PROGDIR:ROMs");
	if((l=Lock("PROGDIR:ROMs",ACCESS_READ))&&(f=AllocDosObject(DOS_FIB,0))){if(Examine(l,f))while(ExNext(l,f))if(f->fib_DirEntryType<0&&(f->fib_Size==262144||f->fib_Size==524288)){char p[160];BPTR h;UWORD w[8];scpy(p,"PROGDIR:ROMs/",160);scat(p,f->fib_FileName,160);if((h=Open(p,MODE_OLDFILE))){if(Read(h,w,16)==16&&(w[0]&0xf000)==0x1000&&w[1]==0x4ef9){int v=w[6];if((v==33||v==34)&&!rom13){rom13=v;fullname(p,romf[0],300);}else if(v>=39&&v<50&&f->fib_Size==524288&&!rom3){rom3=v;fullname(p,romf[1],300);}}Close(h);}}FreeDosObject(DOS_FIB,f);}if(l)UnLock(l);
	if(!rom3){UWORD*r=(UWORD*)0xf80000;if((r[0]&0xf000)==0x1000&&r[1]==0x4ef9&&r[6]>=39&&savefile("PROGDIR:ROMs/MyKickstart.rom",r,524288)){rom3=r[6];fullname("PROGDIR:ROMs/MyKickstart.rom",romf[1],300);}}}
static struct EmuShare*es;static ULONG emusig;static ULONG lastf;static int runstack=131072,runquiet;
static void openurl(const char*u,const char*ok,const char*no){struct Library*b=OpenLibrary("openurl.library",0);if(b){register const char*a0 __asm("a0")=u;ULONG tg[]={TAG_DONE};register ULONG*a1 __asm("a1")=tg;register struct Library*a6 __asm("a6")=b;register ULONG d0 __asm("d0");__asm volatile("jsr %%a6@(-30:W)":"=r"(d0),"+r"(a0),"+r"(a1):"r"(a6):"d1","cc","memory");{volatile ULONG r=d0;CloseLibrary(b);if(r){ui_status(ok);return;}}}ui_status(no);}
/* ------------------------------------------- proceso que espera a la demo */
static struct Task*maint;static BYTE runsig=-1;static BPTR rundir;static char runcmd[140];
static void runner(void){BPTR in,old=CurrentDir(rundir);ULONG t[]={SYS_Input,0,SYS_Output,0,NP_StackSize,runstack,TAG_DONE};if((in=Open(runquiet?"NIL:":"CON:20/40/600/160/DemoScout: messages from the demo/AUTO/CLOSE/WAIT",MODE_NEWFILE))){t[1]=in;SystemTagList(runcmd,(APTR)t);Close(in);}CurrentDir(old);UnLock(rundir);Forbid();Signal(maint,1L<<runsig);}
/* ---------------------------------------------------------------- ventana */
static struct Window*w;static struct Item*cur(void){struct Item*i;if(sel)for(i=lists[TAB_MINE];i;i=i->next)if(i->id==sel->id)return i;return 0;}
/* La forma redondeada son varias ventanas sin marco: la principal y unas tiras de 1 o 2 lineas, cada una mas estrecha, arriba y abajo. */
#define NS 10
static const u8 sy0[5]={0,1,2,3,5},syh[5]={1,1,1,2,2};static struct Window*sw_[NS];
#define TH_ (w->Height+2*RW)
#define TY_ (w->TopEdge-RW)
static int sin_(int i){return inset[sy0[i%5]];}static int sty(int i,int h){int k=i%5;return i<5?sy0[k]:h-sy0[k]-syh[k];}
static void blit(int x,int y,int ww,int h){int a=y,b=y+h,i;if(!fb||ww<=0||h<=0)return;if(a<RW)a=RW;if(b>fbh-RW)b=fbh-RW;if(b>a)cwpa(fb,x,a,fbw*4,w->RPort,x,a-RW,ww,b-a,2);
	if(y<RW||y+h>fbh-RW)for(i=0;i<NS;i++){int q=sty(i,fbh),n=sin_(i),l=x<n?n:x,r=x+ww>fbw-n?fbw-n:x+ww;if(sw_[i]&&r>l&&y<=q&&y+h>=q+syh[i%5])cwpa(fb,l,q,fbw*4,sw_[i]->RPort,l-n,0,r-l,syh[i%5],2);}}
static void strips(int x,int y,int ww,int h){int i;for(i=0;i<NS;i++)if(sw_[i]){int n=sin_(i);if(sw_[i]->LeftEdge!=x+n||sw_[i]->TopEdge!=y+sty(i,h)||sw_[i]->Width!=ww-2*n)ChangeWindowBox(sw_[i],x+n,y+sty(i,h),ww-2*n,syh[i%5]);}}
static void openstrips(struct Screen*sc,const char*t){int i;for(i=0;i<NS;i++){int n=sin_(i);ULONG tg[]={WA_ScreenTitle,S(t),WA_PubScreen,S(sc),WA_Left,w->LeftEdge+n,WA_Top,TY_+sty(i,TH_),WA_Width,w->Width-2*n,WA_Height,syh[i%5],WA_Borderless,TRUE,WA_Activate,FALSE,WA_SmartRefresh,TRUE,WA_NoCareRefresh,TRUE,WA_RMBTrap,TRUE,TAG_DONE};if((sw_[i]=OpenWindowTagList(0,(APTR)tg))){sw_[i]->UserPort=w->UserPort;ModifyIDCMP(sw_[i],IDCMP_MOUSEBUTTONS|IDCMP_ACTIVEWINDOW);}}}
static void closestrips(void){int i;for(i=0;i<NS;i++)if(sw_[i]){struct IntuiMessage*m,*n;Forbid();for(m=(APTR)w->UserPort->mp_MsgList.lh_Head;(n=(APTR)m->ExecMessage.mn_Node.ln_Succ);m=n)if(m->IDCMPWindow==sw_[i]){Remove((APTR)m);ReplyMsg((APTR)m);}sw_[i]->UserPort=0;ModifyIDCMP(sw_[i],0);Permit();CloseWindow(sw_[i]);sw_[i]=0;}}
static int ours(struct Window*a){int i;if(a==w)return 1;for(i=0;i<NS;i++)if(a&&a==sw_[i])return 1;return 0;}
static int covered(void){struct Layer*l;int r=0;Forbid();for(l=w->WLayer->front;l;l=l->front)if(!ours((struct Window*)l->Window)&&l->bounds.MinX<w->LeftEdge+w->Width&&l->bounds.MaxX>=w->LeftEdge&&l->bounds.MinY<TY_+TH_&&l->bounds.MaxY>=TY_){r=1;break;}Permit();return r;}
static void depth(int f){int i;if(f)WindowToFront(w);else WindowToBack(w);for(i=0;i<NS;i++)if(sw_[i]){if(f)WindowToFront(sw_[i]);else WindowToBack(sw_[i]);}}
static int fx,fy,fw_,fh_,mnx=-1,mny; /* sitio de la ventana grande y del mini reproductor */
static void setbox(int x,int y,int ww,int h){struct Screen*c=w->WScreen;if(x+ww>c->Width)x=c->Width-ww;if(y+h>c->Height)y=c->Height-h;if(x<0)x=0;if(y<0)y=0;strips(x,y,ww,h);ChangeWindowBox(w,x,y+RW,ww,h-2*RW);}
static void togglemini(void){if(w->Width>MINIW){fx=w->LeftEdge;fy=TY_;fw_=w->Width;fh_=TH_;setbox(mnx<0?fx+fw_-MINIW:mnx,mnx<0?fy:mny,MINIW,mfold?MINIH:MINIP);}else{mnx=w->LeftEdge;mny=TY_;setbox(fx,fy,fw_,fh_);}}
#ifdef ECOTEST
#define ECO (emu&&es)
#else
#define ECO (emu&&es&&es->idle<35)
#endif

static int resize(void){int a=w->Width,b=TH_;if(a==fbw&&b==fbh&&fb)return 1;unmem(fb);if(!(fb=mem((u32)a*b*4))){fbw=fbh=0;return 0;}fbw=a;fbh=b;hdrnew=1;noclip();ui_size(a,b);return 1;}
static void doaction(int a){struct Item*i=cur();BPTR l,old;char p[340],*n;if(!i)return;scpy(p,i->dir,340);
	if(a==A_FOLDER){if((l=Lock(p,ACCESS_READ))){char f[300];if(NameFromLock(l,f,300)&&WorkbenchBase){ULONG t[]={TAG_DONE};OpenWorkbenchObjectA(f,(APTR)t);}UnLock(l);}else ui_status("The drawer is not there any more");return;}
	scat(p,"/",340);scat(p,i->exe,340);n=(char*)FilePart(p);{char f[130];scpy(f,n,130);*n=0;
		if(running){ui_status("A demo is already running");return;}
		if((l=Lock(p,ACCESS_READ))){ULONG t[]={NP_Entry,S(runner),NP_Name,S("DemoScout launcher"),NP_StackSize,16384,NP_WindowPtr,~0,TAG_DONE};
			scpy(runcmd,"\"",140);scat(runcmd,f,140);scat(runcmd,"\"",140);runstack=131072;runquiet=0;rundir=l;SetSignal(0,1L<<runsig);
			if(!CreateNewProc((APTR)t)){UnLock(l);ui_status("Could not start the demo");ui_started(0);}else{char s[200];int cp=SysBase->AttnFlags&128?6:SysBase->AttnFlags&AFF_68040?4:SysBase->AttnFlags&AFF_68030?3:2,nd=i->kind>>4;scpy(s,T("Running "),200);scat(s,f,200);if(nd>cp){scat(s,"  -  careful: its notes mention a 680",200);scat(s,nd==3?"30":nd==4?"40":"60",200);scat(s,", this Amiga has a 680",200);scat(s,cp==2?"20":cp==3?"30":"40",200);}ui_status(s);ui_started(1);}}
		else{ui_status("The demo is not there any more");ui_started(0);}}}
/* pantalla completa para la demo emulada: una pantalla propia de la tarjeta grafica */
static struct Screen*fs;static struct Window*fwin;static u32*fbuf;static UWORD*nop;static int fdw,fdh;
static void closefull(void){if(fwin){struct IntuiMessage*m,*n;Forbid();for(m=(APTR)w->UserPort->mp_MsgList.lh_Head;(n=(APTR)m->ExecMessage.mn_Node.ln_Succ);m=n)if(m->IDCMPWindow==fwin){Remove((APTR)m);ReplyMsg((APTR)m);}fwin->UserPort=0;ModifyIDCMP(fwin,0);Permit();CloseWindow(fwin);fwin=0;if(es)es->lmb=es->rmb=0;}if(fs){CloseScreen(fs);fs=0;ActivateWindow(w);}unmem(fbuf);fbuf=0;if(nop){FreeVec(nop);nop=0;}}
static ULONG bestmode(int ww,int h,int d){ULONG t[]={0x80050000,d,0x80050001,ww,0x80050002,h,TAG_DONE};register ULONG r __asm("d0");register ULONG*q __asm("a0")=t;register struct Library*b __asm("a6")=CyberGfxBase;__asm volatile("jsr %%a6@(-60:W)":"=r"(r),"+r"(q):"r"(b):"d1","a1","cc","memory");return r;}
static ULONG mapattr(struct BitMap*bm,ULONG at){register ULONG r0 __asm("d0")=at;register struct BitMap*r1 __asm("a0")=bm;register struct Library*r6 __asm("a6")=CyberGfxBase;__asm volatile("jsr %%a6@(-96:W)":"+r"(r0),"+r"(r1):"r"(r6):"d1","a1","cc","memory");return r0;}
static ULONG idattr(ULONG id,ULONG at){register ULONG r0 __asm("d0")=at;register ULONG r1 __asm("d1")=id;register struct Library*r6 __asm("a6")=CyberGfxBase;__asm volatile("jsr %%a6@(-102:W)":"+r"(r0),"+r"(r1):"r"(r6):"a0","a1","cc","memory");return r0;}
static LONG iscyb(ULONG id){register ULONG r0 __asm("d0")=id;register struct Library*r6 __asm("a6")=CyberGfxBase;__asm volatile("jsr %%a6@(-54:W)":"+r"(r0):"r"(r6):"d1","a0","a1","cc","memory");return (WORD)r0;}
/* la pantalla completa ha de tener el mismo formato de pixel que el Workbench, donde los colores salen bien: con otro (BGRA en vez de
   ARGB, por ejemplo) hay controladores que los cambian. De esos modos, el mas pequeno donde quepa la demo al doble */
static ULONG samemode(int*dep){ULONG id=~0,best=~0,ba=~0,wf=mapattr(w->WScreen->RastPort.BitMap,0x80000004);while((id=NextDisplayInfo(id))!=~0)if(iscyb(id)&&idattr(id,0x80000001)==wf&&!ModeNotAvailable(id)){ULONG x=idattr(id,0x80000002),y=idattr(id,0x80000003);if(x>=2*EMU_W&&y>=2*EMU_H_&&x<=1920&&x*y<ba){ba=x*y;best=id;*dep=idattr(id,0x80000004);}}return best;}
static int openfull(void){static const u8 dp[3]={32,24,16};ULONG id=~0;int k,de=0;if(fwin)return 1;id=samemode(&de);for(k=0;k<3&&id==~0;k++){id=bestmode(800,600,dp[k]);de=dp[k];}if(id==~0)return 0;
	{ULONG t[]={SA_DisplayID,id,SA_Depth,de>24?24:de,SA_Type,CUSTOMSCREEN,SA_ShowTitle,FALSE,SA_Quiet,TRUE,SA_Title,S("DemoScout"),TAG_DONE};if(!(fs=OpenScreenTagList(0,(APTR)t)))return 0;}
	{ULONG t[]={WA_CustomScreen,S(fs),WA_Left,0,WA_Top,0,WA_Width,fs->Width,WA_Height,fs->Height,WA_Borderless,TRUE,WA_Backdrop,TRUE,WA_Activate,TRUE,WA_RMBTrap,TRUE,WA_SimpleRefresh,TRUE,WA_NoCareRefresh,TRUE,TAG_DONE};fwin=OpenWindowTagList(0,(APTR)t);}
	fdw=2*EMU_W;fdh=2*EMU_H_;if(fs->Width<fdw||fs->Height<fdh||fs->Height>=fdh*3/2){fdh=fs->Height;fdw=fdh*4/3;if(fdw>fs->Width){fdw=fs->Width;fdh=fdw*3/4;}}fbuf=mem(fdw*fdh*4);if(!fwin||!fbuf){closefull();return 0;}
	memset(fbuf,0,fdw*fdh*4);for(k=0;k<4;k++)cwpa(fbuf,0,0,fdw*4,fwin->RPort,k&1?fs->Width-fdw:0,k&2?fs->Height-fdh:0,fdw,fdh,2);fwin->UserPort=w->UserPort;ModifyIDCMP(fwin,IDCMP_MOUSEBUTTONS|IDCMP_VANILLAKEY);if((nop=AllocVec(16,MEMF_CHIP|MEMF_CLEAR)))SetPointer(fwin,nop,1,16,0,0);return 1;}
static void setfull(void){if(!full)closefull();else if(emu&&!openfull()){full=0;ui_status("The full screen could not be opened");}}
static void endemu(void){closefull();if(es){if(es->state==3)ui_status(es->err[0]?es->err:"The emulator could not start this demo");unmem(es->hd);FreeVec(es->buf);FreeVec(es);es=0;}}
/* Registro para informar de fallos: un fichero por demo y vez, "ARTE 24-12 1715.log", en 30 letras como mucho (FFS) */
static void logdrawer(void){BPTR l=Lock("PROGDIR:Logs.info",ACCESS_READ);struct DiskObject*o;mkdirp("PROGDIR:Logs/x");if(l){UnLock(l);return;}if(!IconBase||!(o=GetDefDiskObject(WBDRAWER)))return;
	o->do_CurrentX=o->do_CurrentY=NO_ICON_POSITION;if(o->do_DrawerData){o->do_Gadget.UserData=(APTR)1;o->do_DrawerData->dd_Flags=3;/* se ven tambien los ficheros sin icono */o->do_DrawerData->dd_ViewModes=2;}PutDiskObject("PROGDIR:Logs",o);FreeDiskObject(o);}
static void startlog(struct Item*i,int hd){char b[900],n[24],d[40],t[40];struct DateTime dt;int k=0;const char*s=i->title;BPTR r;ULONG f=SysBase->AttnFlags;memset(&dt,0,sizeof dt);DateStamp(&dt.dat_Stamp);dt.dat_Format=FORMAT_CDN;dt.dat_StrDate=(STRPTR)d;dt.dat_StrTime=(STRPTR)t;d[0]=t[0]=0;if(!DateToStr(&dt)||slen(d)<5||slen(t)<5)return;
	for(;*s&&k<15;s++){u8 c=*s;if(c>' '&&c!='/'&&c!=':'&&c!='"'&&c!='#'&&c!='?'&&c!='*'&&c!='|'&&c!='\\'&&c!='<'&&c!='>'&&c<127||c==' '&&k&&n[k-1]!=' ')n[k++]=c;}while(k&&n[k-1]==' ')k--;n[k]=0;if(!k)scpy(n,"Demo",24);
	logdrawer();scpy(es->log,"PROGDIR:Logs/",80);scat(es->log,n,80);scat(es->log," ",80);k=slen(es->log);scat(es->log,d,80);es->log[k+5]=0;scat(es->log," ",80);k=slen(es->log);es->log[k]=t[0]==' '?'0':t[0];es->log[k+1]=t[1];es->log[k+2]=t[3];es->log[k+3]=t[4];es->log[k+4]=0;scat(es->log,".log",80);
	scpy(b,"DemoScout " VERSION "\nDemo: ",900);scat(b,i->title,900);scat(b," / ",900);scat(b,i->group,900);scat(b," (pouet ",900);scatn(b,i->id,900);scat(b,")\nDate: ",900);scat(b,d,900);scat(b," ",900);scat(b,t,900);
	scat(b,"\nThis Amiga: ",900);scat(b,f&128?"68060":f&8?"68040":f&4?"68030":"68020",900);if(OpenResource("devicetree.resource"))scat(b," (Emu68, PiStorm)",900);scat(b,", Kickstart ",900);scatn(b,SysBase->LibNode.lib_Version,900);scat(b,", screen ",900);scatn(b,w->WScreen->Width,900);scat(b,"x",900);scatn(b,w->WScreen->Height,900);
	scat(b,"\nEmulated: ",900);scat(b,es->model?"Amiga 1200":"Amiga 500",900);scat(b,hd?", from its drawer":", from floppy",900);scat(b,ahi_?", AHI":", Paula",900);scat(b,full?", full screen":", in the window",900);scat(b,"\n\n",900);
	if(!savefile(es->log,b,slen(b)))es->log[0]=0;(void)r;}
static void startemu(void){struct Item*i=cur();char p[340],full[300],h[12];ULONG a;int k,aga;BPTR l;u8*hd=0;u32 hdn=0;int solo=0;if(!i||running)return;if(!rom13)romscan();aga=ui_wantaga(i)&&rom3;
	if(!finddisk(i->dir,p,340)){char x[340];scpy(x,i->dir,340);scat(x,"/",340);scat(x,i->exe,340);mkdirp("PROGDIR:Cache/x");scpy(p,"PROGDIR:Cache/Boot.adf",340);
		/* el cajon del programa entero, en un disco duro virtual: carga mucho antes que de un disquete emulado */
		if(i->exe[0]){solo=hdextras(x)<=0;/* XPK pide un sistema 2.0 o mas */if(!aga&&rom3&&xpkuses(x))aga=1;SetWindowPointer(w,WA_BusyPointer,TRUE,TAG_DONE);hd=mkhd(x,aga||!rom13,&hdn);SetWindowPointer(w,TAG_DONE);if(!hd)i=0;}
		if(!i||!i->exe[0]){ui_status("This demo does not fit in the disk of the emulator: try it in Native mode");ui_started(0);return;}}
	if(hd)full[0]=0;else fullname(p,full,300);if(slen(full)>250){ui_status("The path of this demo is too long");ui_started(0);return;}
	if(!(es=AllocVec(sizeof*es,MEMF_ANY|MEMF_CLEAR))||!(es->buf=AllocVec(EMU_W*(EMU_H_+4)*4,MEMF_ANY|MEMF_CLEAR))){FreeVec(es);es=0;unmem(hd);ui_status("Not enough memory for the emulator");ui_started(0);return;}
	es->magic=0x44454d55;es->w=EMU_W;es->h=EMU_H_;emumodel=es->model=aga||!rom13;scpy(es->rom,romf[es->model],256);scpy(es->disk,full,256);es->task=maint;es->sig=emusig;es->sound=ahi_;es->hd=hd;es->hdblocks=hdn;es->small=solo;lastf=0;if(logon)startlog(i,hd!=0);
	a=(ULONG)es;for(k=7;k>=0;k--){int d=a&15;h[k]=d<10?'0'+d:'a'+d-10;a>>=4;}h[8]=0;scpy(runcmd,"DemoUAE ",140);scat(runcmd,h,140);runstack=300000;runquiet=1;
	if((l=Lock("PROGDIR:DemoUAE",ACCESS_READ))){UnLock(l);l=Lock("PROGDIR:",ACCESS_READ);}if(l){ULONG t[]={NP_Entry,S(runner),NP_Name,S("DemoScout emulator launcher"),NP_StackSize,16384,NP_WindowPtr,~0,TAG_DONE};rundir=l;SetSignal(0,1L<<runsig);if(CreateNewProc((APTR)t)){emu=1;ui_status(hd&&hdmiss?"This demo needs XPK, and it is not installed on this Amiga":i->kind>>4>2?"This demo asks for a faster processor: if it fails here, try Native mode":"Click the picture for the left button. Esc: stop, N: next, F: full screen");ui_started(1);if(full)setfull();return;}UnLock(l);}
	endemu();ui_status("DemoUAE, the emulator, is missing from the drawer of DemoScout");ui_started(0);}
static void ask(const char*t){struct EasyStruct e={sizeof e,0,"DemoScout",0,"OK"};e.es_TextFormat=(STRPTR)t;EasyRequestArgs(0,&e,0,0);}
static ULONG rtgdepth(struct Screen*sc){ULONG d;
	d=0;if(CyberGfxBase){struct BitMap*bm=sc->RastPort.BitMap;ULONG v;register ULONG r0 __asm("d0")=0x80000008;register struct BitMap*r1 __asm("a0")=bm;register struct Library*r6 __asm("a6")=CyberGfxBase;__asm volatile("jsr %%a6@(-96:W)":"+r"(r0),"+r"(r1):"r"(r6):"d1","a1","cc","memory");v=r0;
		if(v){register ULONG q0 __asm("d0")=0x80000007;register struct BitMap*q1 __asm("a0")=bm;__asm volatile("jsr %%a6@(-96:W)":"+r"(q0),"+r"(q1):"r"(r6):"d1","a1","cc","memory");d=q0;}}
	return d;}
#include "setup.inc"
static int restart,reboot;
static void again(void){char c[340],f[300];BPTR in,out;ULONG t[]={SYS_Input,0,SYS_Output,0,SYS_Asynch,TRUE,NP_StackSize,65536,TAG_DONE};fullname("PROGDIR:DemoScout",f,300);scpy(c,"\"",340);scat(c,f,340);scat(c,"\"",340);in=Open("NIL:",MODE_OLDFILE);out=Open("NIL:",MODE_NEWFILE);t[1]=in;t[3]=out;if(SystemTagList(c,(APTR)t)==-1){if(in)Close(in);if(out)Close(out);}}
/* los ajustes se guardan al cerrar y tambien al salir de Preferencias: si se apaga el Amiga con DemoScout abierto no se pierden */
static void savesettings(void){char b[90];int big_=w->Width>MINIW;b[0]=0;scatn(b,scan,90);scat(b," ",90);scatn(b,big_?w->LeftEdge:fx,90);scat(b," ",90);scatn(b,big_?TY_:fy,90);scat(b," ",90);scatn(b,big_?w->Width:fw_,90);scat(b," ",90);scatn(b,big_?TH_:fh_,90);scat(b," ",90);scatn(b,mode,90);scat(b," ",90);scatn(b,limit,90);scat(b," ",90);scatn(b,full,90);scat(b," ",90);scatn(b,mfold,90);scat(b," ",90);scatn(b,ahi_,90);scat(b," ",90);scatn(b,romtold,90);scat(b," ",90);scatn(b,logon,90);scat(b," ",90);scatn(b,order,90);scat(b,"\n",90);savefile("PROGDIR:Settings",b,slen(b));}
static LONG gui(void){struct Screen*sc;struct MsgPort*tp;struct timerequest*tr;struct Process*pr;int gx=0,gy=0,gm=0,run=1,dirty=1,t=0,out=0,active=1,ton=0,mx=0,my=0,rep=0,pg=0,tx=0,tyy=0,pw=0;LONG rc=20;ULONG d;
	CyberGfxBase=OpenLibrary("cybergraphics.library",40);IconBase=OpenLibrary("icon.library",37);WorkbenchBase=OpenLibrary("workbench.library",44);
	if(!(sc=LockPubScreen(0)))return 20;
	d=rtgdepth(sc);
	if(d<15){UnlockPubScreen(0,sc);ask("DemoScout needs a graphics card (RTG)\nand a Workbench screen of 15 bits or more.");return 20;}
	ui_init();romscan();
	{int ww=sc->Width-40<1000?sc->Width-40:1000,hh=sc->Height-sc->BarHeight-50<680?sc->Height-sc->BarHeight-50:680;int px=(sc->Width-ww)/2,py=(sc->Height-hh)/2;{s32 l;char*b=loadfile("PROGDIR:Settings",&l);if(b){char*q=b;int v[13],k;for(k=0;k<13;k++){v[k]=num(q);while(*q&&*q!=' ')q++;while(*q==' ')q++;}mode=v[5]>0&&v[5]<3?v[5]:0;full=v[7]==1;mfold=v[8]==1;ahi_=v[9]==1;romtold=v[10]==1;logon=v[11]==1;order=v[12]&3;sortmine();limit=v[6]>0&&v[6]<11?v[6]:0;if(v[3]>=800&&v[4]>=560&&v[3]<=sc->Width&&v[4]<=sc->Height){scan=v[0]%3;px=v[1];py=v[2];ww=v[3];hh=v[4];if(px+ww>sc->Width)px=sc->Width-ww;if(py+hh>sc->Height)py=sc->Height-hh;}unmem(b);}}
		{ULONG tg[]={WA_ScreenTitle,S("DemoScout " VERSION " by Amigatronics - data by pouet.net"),WA_PubScreen,S(sc),WA_Width,ww,WA_Height,hh-2*RW,WA_Left,px,WA_Top,py+RW,WA_Borderless,TRUE,WA_Activate,TRUE,WA_SimpleRefresh,TRUE,WA_ReportMouse,TRUE,WA_RMBTrap,TRUE,
		WA_IDCMP,IDCMP_CLOSEWINDOW|IDCMP_NEWSIZE|IDCMP_REFRESHWINDOW|IDCMP_MOUSEBUTTONS|IDCMP_MOUSEMOVE|IDCMP_RAWKEY|IDCMP_VANILLAKEY|IDCMP_ACTIVEWINDOW|IDCMP_INACTIVEWINDOW,TAG_DONE};w=OpenWindowTagList(0,(APTR)tg);}}
	if(w)openstrips(sc,"DemoScout " VERSION " by Amigatronics - data by pouet.net");
	UnlockPubScreen(0,sc);if(!w){ask("The screen is too small for DemoScout.");return 20;}
	maint=FindTask(0);runsig=AllocSignal(-1);{int e=AllocSignal(-1);emusig=e<0?0:1L<<e;}rport=CreateMsgPort();tp=CreateMsgPort();tr=(APTR)CreateIORequest(tp,sizeof*tr);
	{ULONG tg[]={NP_Entry,S(worker),NP_Name,S("DemoScout network"),NP_StackSize,131072,NP_WindowPtr,~0,TAG_DONE};pr=CreateNewProc((APTR)tg);}
	if(runsig<0||!rport||!tr||!pr||OpenDevice("timer.device",UNIT_VBLANK,(APTR)tr,0)||!resize()){ask("Not enough memory.");goto end0;}
	while(!wport&&!wfail)Delay(1);if(wfail)goto end1;
	tr->tr_node.io_Command=TR_ADDREQUEST;rc=0;
	while(run){struct IntuiMessage*im;ULONG sg;
		if(!ton){tr->tr_time.tv_secs=0;tr->tr_time.tv_micro=grab==1?15000:running&&!emu?100000:active||emu?40000:250000;SendIO((APTR)tr);ton=1;}
		sg=Wait(1L<<w->UserPort->mp_SigBit|1L<<tp->mp_SigBit|1L<<rport->mp_SigBit|1L<<runsig|emusig|SIGBREAKF_CTRL_C);if(sg&SIGBREAKF_CTRL_C)run=0;if(sg&1L<<runsig){ui_ended();endemu();dirty=1;}
		if(es){ebusy=es->state==1?es->busy:0;esecs=es->bsecs;}
		if(es&&(es->sound==2)!=ahion){ahion=es->sound==2;dirty=1;}
		if(es&&es->sound==-1){es->sound=0;ui_status("AHI could not be used: this demo sounds through Paula");dirty=1;}
		if(fwin&&es&&es->frame!=lastf){lastf=es->frame;ui_scale((u32*)es->buf,es->w,es->h,fbuf,fdw,fdw,fdh);cwpa(fbuf,0,0,fdw*4,fwin->RPort,(fs->Width-fdw)/2,(fs->Height-fdh)/2,fdw,fdh,2);}else if(emu&&es&&es->frame!=lastf&&(!mini||mpic)&&fb){lastf=es->frame;ui_frame((u32*)es->buf,es->w,es->h);blit(emx,emy,emw,emh);}
		while((im=(APTR)GetMsg(w->UserPort))){ULONG c=im->Class;UWORD k=im->Code;struct Window*iw=im->IDCMPWindow;if(iw==w){mx=im->MouseX;my=im->MouseY+RW;}else if(iw!=fwin&&c==IDCMP_MOUSEBUTTONS){mx=im->MouseX+iw->LeftEdge-w->LeftEdge;my=im->MouseY+iw->TopEdge-TY_;}ReplyMsg((APTR)im);
			if(iw==fwin){if(!es);else if(c==IDCMP_MOUSEBUTTONS){if(k==SELECTDOWN||k==SELECTUP)es->lmb=k==SELECTDOWN;if(k==MENUDOWN||k==MENUUP)es->rmb=k==MENUDOWN;}else if(k==27||k=='f'||k=='F'){full=0;action=A_FULL;}else dirty|=ui_key(k);continue;}
			if(iw!=w&&c!=IDCMP_MOUSEBUTTONS){if(c==IDCMP_ACTIVEWINDOW)ActivateWindow(w);continue;}
			switch(c){case IDCMP_NEWSIZE:if(!resize())run=0;dirty=1;break;case IDCMP_REFRESHWINDOW:BeginRefresh(w);EndRefresh(w,TRUE);dirty=1;if(rep<2)rep=2;break;
			case IDCMP_ACTIVEWINDOW:active=1;break;case IDCMP_INACTIVEWINDOW:active=0;break;
			case IDCMP_MOUSEBUTTONS:if(es&&emu){if(k==SELECTDOWN&&ui_inscreen(mx,my)){es->lmb=1;if(covered())depth(1);break;}if(k==SELECTUP)es->lmb=0;if(k==MENUDOWN&&ui_inscreen(mx,my))es->rmb=1;if(k==MENUUP)es->rmb=0;}if(k==SELECTDOWN){dirty|=ui_click(mx,my);if(action!=A_DEPTH&&action!=A_CLOSE&&covered())depth(1);if(grab){gx=w->WScreen->MouseX;gy=w->WScreen->MouseY;}}else if(k==SELECTUP){ui_release();dirty|=ui_move(mx,my);}break;
			case IDCMP_MOUSEMOVE:dirty|=ui_move(mx,my);break;case IDCMP_VANILLAKEY:dirty|=ui_key(k);break;
			case IDCMP_RAWKEY:if(k==0x4c||k==0x4d)dirty|=ui_key(k==0x4c?256:257);else if(k==0x7a||k==0x7b)dirty|=ui_wheel(k==0x7a?-1:1,mx,my);break;}}
		if(GetMsg(rport)){out=0;ui_done(&aj.j);dirty=1;}
		if(action==A_CLOSE){action=0;run=0;pcancel=1;}else if(action==A_DEPTH){action=0;depth(covered());}else if(action==A_MINI){action=0;togglemini();}else if(action==A_EMU){action=0;savesettings();startemu();dirty=1;}else if(action==A_EMUSTOP){action=0;if(es){es->quit=1;ui_status("Stopping...");dirty=1;}}else if(action==A_FOLD){action=0;setbox(w->LeftEdge,TY_,MINIW,mfold?MINIH:MINIP);}else if(action==A_FULL){action=0;setfull();dirty=1;}else if(action==A_SITE){action=0;openurl(SITE,"Opening en.amigatronics.com in your browser","Our web site: " SITE "  (openurl.library or a browser is missing)");dirty=1;}else if(action==A_KOFI){action=0;openurl(KOFI,"Opening ko-fi.com/amigatronics in your browser. Thank you!","Thank you! " KOFI "  (openurl.library or a browser is missing)");dirty=1;}else if(action==A_REBOOT){action=0;reboot=1;run=0;}else if(action==A_RESTART){action=0;if(running)ui_status("End the demo on screen first");else{restart=1;run=0;}dirty=1;}else if(action){int a=action;action=0;doaction(a);dirty=1;}
		if(!run&&emu&&es){es->quit=1;while(!(Wait(1L<<runsig)&1L<<runsig));ui_ended();endemu();}if(!run&&running){run=1;ui_status("A demo is still running: end it before closing DemoScout");dirty=1;}
		if(run&&!out&&ui_nextjob(&aj.j)){aj.m.mn_ReplyPort=rport;aj.m.mn_Length=sizeof aj;out=1;if(aj.j.type!=J_THUMB)dirty=1;PutMsg(wport,(APTR)&aj);}
		{static int pd,po=-1;if(po<0)po=order;if((pd==2&&dlg!=2)||po!=order)savesettings();pd=dlg;po=order;}
		if(run&&fb&&!mini&&hdrnew){hdrnew=0;ui_header(t);noclip();blit(0,0,fbw,HDR);}
		if(run&&dirty&&fb){ui_draw();if(emu&&es)ui_frame((u32*)es->buf,es->w,es->h);blit(0,mini?0:HDR,fbw,mini?fbh:fbh-HDR);dirty=0;}
		if(grab==1){int nx=w->WScreen->MouseX,ny=w->WScreen->MouseY,dx=nx-gx,dy=ny-gy,x=w->LeftEdge+dx,y=TY_+dy;if(x<0)dx-=x;if(y<0)dy-=y;x=w->LeftEdge+w->Width+dx-w->WScreen->Width;if(x>0)dx-=x;y=TY_+TH_+dy-w->WScreen->Height;if(y>0)dy-=y;if((dx||dy)&&!gm&&(!pw||(w->LeftEdge==tx&&TY_==tyy)||--pw==0)){gm=1;pw=12;tx=w->LeftEdge+dx;tyy=TY_+dy;{int i;for(i=0;i<5;i++)if(sw_[i])MoveWindow(sw_[i],dx,dy);MoveWindow(w,dx,dy);for(;i<NS;i++)if(sw_[i])MoveWindow(sw_[i],dx,dy);}gx+=dx;gy+=dy;}}
		if(ton&&CheckIO((APTR)tr)){gm=0;if(grab==2){int nx=w->WScreen->MouseX,ny=w->WScreen->MouseY,ww=w->Width+nx-gx,hh=TH_+ny-gy;if(ww<800)ww=800;if(hh<560)hh=560;if(ww>w->WScreen->Width-w->LeftEdge)ww=w->WScreen->Width-w->LeftEdge;if(hh>w->WScreen->Height-TY_)hh=w->WScreen->Height-TY_;if(ww!=w->Width||hh!=TH_){gx+=ww-w->Width;gy+=hh-TH_;strips(w->LeftEdge,TY_,ww,hh);ChangeWindowBox(w,w->LeftEdge,w->TopEdge,ww,hh-2*RW);}}else if(!grab)strips(w->LeftEdge,TY_,w->Width,TH_);WaitIO((APTR)tr);ton=0;
			/* al arrastrar se danan trozos de la ventana: mientras tanto se repinta la cabecera y, al soltar, todo, unas cuantas veces */
			if(pg==1&&grab!=1){rep=5;pw=0;}pg=grab;if(fb&&grab==1&&!mini)blit(0,0,fbw,HDR);else if(fb&&rep){rep--;blit(0,0,fbw,fbh);}
			if(run&&fb&&grab!=1){t++;if(ui_tick())dirty=1;{/* con el emulador justo de tiempo, la cabecera se queda quieta y la LCD va mas despacio: gastan mucho */int eco=ECO;if(emu&&es&&es->fps&&es->fps!=power){int o=es->fps>98?100:es->fps;if(o!=power){ui_power(o);dirty=1;}}if(!mini&&!fwin&&!eco){ui_header(t);blit(0,0,fbw,HDR);}else if(!mini&&!fwin&&(t&31)==0)blit(0,0,fbw,HDR);if(!eco||(t&3)==0){ui_lcd(t);blit(lcx,lcy,lcw,lch);}}if(busyjob==J_UPD&&t%8==0)dirty=1;if(!mini&&!ui_over()&&(busyjob==J_GET||busyjob==J_BOOT)&&t%4==0){ui_transport();blit(trx,try_,trw,trh);}}}}
	savesettings();
	if(ton){AbortIO((APTR)tr);WaitIO((APTR)tr);}
	quitting=1;if(out){while(!GetMsg(rport))WaitPort(rport);if(aj.j.items)freeitems(aj.j.items);unmem(aj.j.pic.p);}
	aj.j.type=J_QUIT;aj.m.mn_ReplyPort=rport;PutMsg(wport,(APTR)&aj);WaitPort(rport);GetMsg(rport);pr=0;
end1:	CloseDevice((APTR)tr);
end0:	if(pr&&!wfail){while(!wport&&!wfail)Delay(1);if(wport&&rport){aj.j.type=J_QUIT;aj.m.mn_ReplyPort=rport;PutMsg(wport,(APTR)&aj);WaitPort(rport);GetMsg(rport);}}
	if(tr)DeleteIORequest((APTR)tr);if(tp)DeleteMsgPort(tp);if(rport)DeleteMsgPort(rport);if(runsig>=0)FreeSignal(runsig);closestrips();CloseWindow(w);unmem(fb);{int i;for(i=0;i<5;i++)freeitems(lists[i]);}
	if(reboot){Delay(150);bootfirst();ColdReboot();}if(restart)again();return rc;}
static LONG shell(void){LONG a[7]={0,0,0,0,0,0,0},rc=0;struct RDArgs*r;struct Item*l,*i;if(!(r=ReadArgs("NEWS/S,SEARCH/K,CHECK/S,GETAMISSL/S,GETAHI/S,CHECKROM/S,GETXPK/S",a,0))){PrintFault(IoErr(),"DemoScout");return 20;}
	if(a[2])rc=check();else if(a[3])rc=getamissl();else if(a[4])rc=getahi();else if(a[6])rc=getxpk();else if(a[5]){romscan();rc=rom13?0:5;}else if(!a[0]&&!a[1])rc=gui();else{l=a[1]?getsearch((char*)a[1],0,0,0):getnews();if(!l){PutStr(err);PutStr("\n");rc=10;}for(i=l;i;i=i->next){ULONG v[5]={i->id,S(i->date),S(i->title),S(i->group),S(i->plat)};VPrintf("%ld  %s  %s / %s (%s)\n",v);}freeitems(l);netexit();}FreeArgs(r);return rc;}
static LONG app(void){LONG rc=20;IntuitionBase=(APTR)OpenLibrary("intuition.library",39);GfxBase=(APTR)OpenLibrary("graphics.library",39);if(IntuitionBase&&GfxBase)rc=wbmsg?gui():shell();
	if(WorkbenchBase)CloseLibrary(WorkbenchBase);if(IconBase)CloseLibrary(IconBase);if(CyberGfxBase)CloseLibrary(CyberGfxBase);if(GfxBase)CloseLibrary((APTR)GfxBase);if(IntuitionBase)CloseLibrary((APTR)IntuitionBase);return rc;}
LONG cstart(void){struct StackSwapStruct ss;LONG rc=20;char*st;struct Process*me;SysBase=*(struct ExecBase**)4;me=(struct Process*)FindTask(0);if(!me->pr_CLI){WaitPort(&me->pr_MsgPort);wbmsg=(APTR)GetMsg(&me->pr_MsgPort);}
	if((DOSBase=(APTR)OpenLibrary("dos.library",39))){if((st=AllocVec(65536,MEMF_ANY))){ss.stk_Lower=st;ss.stk_Upper=(ULONG)(st+65536);ss.stk_Pointer=(APTR)(st+65520);rc=callonstack(&ss,app);FreeVec(st);}CloseLibrary((APTR)DOSBase);}
	if(wbmsg){Forbid();ReplyMsg((APTR)wbmsg);}return rc;}
