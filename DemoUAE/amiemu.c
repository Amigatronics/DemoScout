/* DemoUAE - el emulador de DemoScout. Parte de AmigaOS: tiempo, sonido por audio.device o ahi.device y arranque.
   Uso interno: DemoUAE <direccion de EmuShare en hexadecimal>. GPL v2. */
#include <exec/types.h>
#include <exec/memory.h>
#include <exec/execbase.h>
#include <dos/dos.h>
#include <devices/timer.h>
#include <devices/audio.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include "emu.h"
/* de devices/ahi.h (AHI V4): solo lo que hace falta para CMD_WRITE */
struct AHIRequest{struct IOStdReq ahir_Std;UWORD ahir_Version,ahir_Pad1;ULONG ahir_Private[2],ahir_Type,ahir_Frequency;LONG ahir_Volume,ahir_Position;struct AHIRequest*ahir_Link;};
#define AHIST_S16S 3
#define TV_ struct{long s,u;}
struct ExecBase*SysBase;struct DosLibrary*DOSBase;struct Library*TimerBase;struct EmuShare*es;
static const char ver[] __attribute__((used))="$VER: DemoUAE 0.12 (24.12.2026) DemoScout, Amigatronics. Based on E-UAE, GPL";
extern void real_main(int,char**);extern void ustime(void*),jumpout(int);extern int catchexit(void(*)(void));
static APTR pool;static struct MsgPort*tp;static struct timerequest*tr;static BPTR logf;
void*os_alloc(unsigned long n){return AllocPooled(pool,n);}void os_free(void*p,unsigned long n){FreePooled(pool,p,n);}void os_copy(const void*s,void*d,unsigned long n){CopyMem((APTR)s,d,n);}
extern void*malloc(unsigned long);extern void free(void*);
char*os_load(const char*p,long*l){BPTR f=Open((STRPTR)p,MODE_OLDFILE);char*b=0;long n;if(!f)return 0;Seek(f,0,OFFSET_END);n=Seek(f,0,OFFSET_BEGINNING);if(n>0&&(b=malloc(n))){if(Read(f,b,n)!=n){free(b);b=0;}else*l=n;}Close(f);return b;}
void os_time(long*t){ustime(t);}void os_exit(int r){jumpout(r?r:1);}
void plat_log(const char*s){if(logf)FPuts(logf,(STRPTR)s);}
/* se cierra y se vuelve a abrir cada medio minuto: si la maquina se cuelga, lo apuntado hasta ahi esta en el disco */
static void relog(void){if(logf)Close(logf);logf=0;if(es->log[0]&&(logf=Open((STRPTR)es->log,MODE_READWRITE)))Seek(logf,0,OFFSET_END);}
/* ---- velocidad: a tiempo real; si no llega, se salta dibujos ---- */
/* medidor: cada 100 imagenes, el tanto por ciento de la velocidad real, cuantas se dibujaron y el tiempo sobrante.
   Si se queda corto dos veces seguidas, el sonido pasa a la mezcla sencilla, que gasta bastante menos, y vuelve cuando sobra tiempo. */
#define MF 100
static long nxs,nxu,ms,mu,mf,md,mw;static int late,skipped,bad,good,cheap;extern void write_log(const char*,...),emu_cheapsound(int);static int audiofix(void),level(void);static void reap(void),feed(void);static int cuts,drops,nch,period,base,opened,hold,ahi;
static void medir(long*t,int v){if(!mf++){ms=t[0];mu=t[1];md=es->frame;mw=0;return;}if(mf>MF){long e=(t[0]-ms)*1000+(t[1]-mu)/1000;if(e<1)e=1;es->idle=mw/10/e;es->fps=v/10*MF/e;if(logf){static int nl;write_log("speed %d%%, idle %d%%, drawn %d of %d, sound cuts %d, waits %d, %s %d, period %d/%d%s\n",(int)es->fps,(int)es->idle,(int)(es->frame-md),MF,cuts,drops,ahi?"AHI, blocks":"channels",ahi?level():nch,period,base,cheap?", simple mix":"");if(nl++%15==0)relog();}
 bad=es->fps<94?bad+1:0;good=es->fps>97&&es->idle>20?good+1:0;if(bad>1&&!cheap){cheap=1;emu_cheapsound(1);}else if(good>4&&cheap){cheap=0;emu_cheapsound(0);}mf=0;}}
void plat_wait(int v){long t[2],d;ustime(t);medir(t,v);if(!nxs){nxs=t[0];nxu=t[1];}nxu+=v+audiofix();while(nxu>=1000000){nxu-=1000000;nxs++;}
 d=(nxs-t[0])*1000000+(nxu-t[1]);if(nxs-t[0]>2||t[0]-nxs>2)d=-2000000;
 if(d>1500){tr->tr_node.io_Command=TR_ADDREQUEST;tr->tr_time.tv_secs=0;tr->tr_time.tv_micro=d>60000?60000:d;mw+=tr->tr_time.tv_micro;DoIO((APTR)tr);}if(opened&&ahi){reap();feed();}
 late=-d>v||(opened&&!hold&&level()<(ahi?7:4)&&-d>v/4);if(d<-250000){nxs=t[0];nxu=t[1];late=0;}}
int plat_skip(void){if((late&&skipped<6)||skipped<es->skip){skipped++;return skipped;}skipped=0;return 0;}
void plat_frame(void){es->frame++;if(es->task)Signal(es->task,es->sig);}
void plat_tick(void){if(SetSignal(0,SIGBREAKF_CTRL_C)&SIGBREAKF_CTRL_C)es->quit=1;}
/* ---- sonido: audio.device a 14 bits (dos canales por lado: la parte alta a volumen 64 y la baja a volumen 1; si no hay cuatro
   canales libres, uno por lado a 8 bits). Se empieza a sonar con unos bloques de reserva y plat_wait se ajusta a lo que queda en cola. ---- */
#define NB 12
#define BL 512
#define PRE 5
static struct MsgPort*ap;static struct IOAudio*ctl,*io[NB][4];static BYTE*snd;static ULONG mixb[BL];static long ema,lts,ltu;static UBYTE busy[16];static int nb,pos;static UBYTE all4[]={15},maps[]={3,5,10,12};
/* AHI: solo admite una peticion sonando y otra enlazada esperando (si se encadenan mas, se quedan colgadas), asi que los bloques de 512
   muestras se juntan: cada peticion lleva hasta cuatro, y se manda una nueva cuando vuelve la que sonaba. Una sola por imagen, para que
   la primera arranque antes de enlazarle la segunda. */
#define NA 16
#define BA 512
#define PREA 9
#define NQ 3
static struct AHIRequest*ar[NQ],*alast;static UBYTE st[NQ],cn[NQ];static int aerr,aok,qh,nf,no;
static void actl(int c){ctl->ioa_Request.io_Command=c;ctl->ioa_Request.io_Flags=0;DoIO((APTR)ctl);}
static int level(void){int i,n=0;for(i=0;i<16;i++)n+=busy[i]!=0;return n;}
static void reapahi(void){struct AHIRequest*m;int i,k;while((m=(APTR)GetMsg(ap)))for(i=0;i<NQ;i++)if(ar[i]==m&&cn[i]){for(k=0;k<cn[i];k++)busy[(st[i]+k)%NA]=0;cn[i]=0;no--;if(m==alast)alast=0;if(m->ahir_Std.io_Error)aerr++;else{aok++;if(es->sound==1)es->sound=2;}}}
static void reap(void){struct IOAudio*m;int i,j;if(ahi){reapahi();return;}while((m=(APTR)GetMsg(ap)))for(i=0;i<NB;i++)for(j=0;j<nch;j++)if(io[i][j]==m)busy[i]&=~(1<<j);}
static void closeahi(void){int i;for(i=0;i<NQ;i++)if(ar[i]&&cn[i]&&ar[i]==alast)AbortIO((APTR)ar[i]);for(i=0;i<NQ;i++)if(ar[i]&&cn[i]&&ar[i]!=alast)AbortIO((APTR)ar[i]);for(i=0;i<NQ;i++)if(ar[i]&&cn[i])WaitIO((APTR)ar[i]);
 for(i=0;i<16;i++)busy[i]=0;for(i=0;i<NQ;i++)cn[i]=0;if(opened&&ar[0])CloseDevice((APTR)ar[0]);for(i=0;i<NQ;i++)if(ar[i]){DeleteIORequest((APTR)ar[i]);ar[i]=0;}
 if(ap){DeleteMsgPort(ap);ap=0;}if(snd){FreeVec(snd);snd=0;}alast=0;opened=ahi=qh=nf=no=0;}
static int openahi(int f){int i;extern unsigned int obtainedfreq;ap=CreateMsgPort();snd=AllocVec((NA+4)*BA*4,MEMF_PUBLIC|MEMF_CLEAR);
 if(ap&&snd&&(ar[0]=(APTR)CreateIORequest(ap,sizeof(struct AHIRequest)))){ar[0]->ahir_Version=4;if(!OpenDevice("ahi.device",0,(APTR)ar[0],0)){opened=ahi=1;
  for(i=1;i<NQ;i++){if(!(ar[i]=(APTR)CreateIORequest(ap,sizeof(struct AHIRequest))))break;CopyMem(ar[0],ar[i],sizeof(struct AHIRequest));ar[i]->ahir_Std.io_Message.mn_ReplyPort=ap;}
  if(i==NQ){base=period=3546895/f;obtainedfreq=3546895/base;hold=1;nb=pos=qh=nf=no=0;aerr=aok=0;return 1;}}}
 closeahi();return 0;}
int plat_openaudio(int f){int i,j;extern unsigned int obtainedfreq;static const UBYTE um4[4]={1,8,2,4};if(es->sound>0){es->sound=1;if(openahi(f))return 1;es->sound=-1;plat_log("AHI could not be opened, using Paula\n");}ap=CreateMsgPort();ctl=(APTR)CreateIORequest(ap,sizeof*ctl);snd=AllocVec(NB*4*BL,MEMF_CHIP|MEMF_CLEAR);if(!ctl||!snd)return 0;
 ctl->ioa_Request.io_Message.mn_Node.ln_Pri=60;ctl->ioa_Data=all4;ctl->ioa_Length=1;nch=4;if(OpenDevice("audio.device",0,(APTR)ctl,0)){nch=2;ctl->ioa_Data=maps;ctl->ioa_Length=4;if(OpenDevice("audio.device",0,(APTR)ctl,0))return 0;}
 opened=1;base=period=3546895/f;obtainedfreq=3546895/base;
 for(i=0;i<NB;i++)for(j=0;j<nch;j++){ULONG u=(ULONG)ctl->ioa_Request.io_Unit;if(!(io[i][j]=(APTR)CreateIORequest(ap,sizeof*ctl)))return 0;CopyMem(ctl,io[i][j],sizeof*ctl);io[i][j]->ioa_Request.io_Message.mn_ReplyPort=ap;io[i][j]->ioa_Request.io_Unit=(APTR)(u&(nch==4?um4[j]:j?6:9));}
 actl(CMD_STOP);hold=1;nb=pos=0;return 1;}
/* si el emulador no llega a tiempo, el sonido se estira en la misma proporcion (baja el tono) en vez de cortarse. Se mide cuanto
   tarda de media en llegar cada bloque y se corrige un poco segun lo que quede en cola; los cambios son suaves para que no se note */
static void pace(int l){long t[2],e,u=(long)BL*base*1000/3547,p;ustime(t);if(lts){e=(t[0]-lts)*1000000+t[1]-ltu;if(e<0||e>200000)e=ema;ema+=(e-ema)/16;}else ema=u;lts=t[0];ltu=t[1];if(hold)return;if(ahi)l=l>4?l-4:0;
 p=ema*100<u*(ahi?106:102)?base:base*(ema>>4)/(u>>4);if(l<3&&(late||p>base))p+=p*(3-l)/16;else if(l>7&&p>base)p-=p*(l-7)/32;if(p>base*8/5)p=base*8/5;if(p<base)p=base;
 e=1+period/64;period=p>period+e?period+e:p<period-e?period-e:p;}
static void sendblock(void){int j,l=level();BYTE*b=snd+nb*4*BL;ULONG*a=mixb,*d=(ULONG*)(snd+nb*4*BL);pace(l);
 /* la chip es lenta: se le escribe de cuatro en cuatro bytes y de una vez */
 for(j=0;j<BL/4;j++){d[0]=a[0];d[1]=a[1];d[2]=a[2];d[3]=a[3];d+=4;a+=4;}
 for(j=0;j<nch;j++){struct IOAudio*m=io[nb][j];int side=nch==4?j>>1:j,low=nch==4&&(j&1);m->ioa_Request.io_Command=CMD_WRITE;m->ioa_Request.io_Flags=ADIOF_PERVOL;m->ioa_Data=b+(side*2+low)*BL;m->ioa_Length=BL;m->ioa_Period=period;m->ioa_Volume=low?1:64;m->ioa_Cycles=1;busy[nb]|=1<<j;{register void*d __asm("a6")=m->ioa_Request.io_Device;register void*q __asm("a1")=m;__asm volatile("jsr %%a6@(-30:W)":"+r"(q):"r"(d):"d0","d1","a0","cc","memory");}}
 nb=(nb+1)%NB;if(hold&&level()>=PRE){actl(CMD_START);hold=0;}}
static void feed(void){struct AHIRequest*m;int i,k,c;if(hold||!nf||no>=2)return;for(i=0;cn[i];i++);c=nf>4?4:nf;
 /* un trozo que da la vuelta al bufer se completa detras del final */
 k=qh+c-NA;if(k>0)CopyMem(snd,snd+NA*BA*4,k*BA*4);
 m=ar[i];m->ahir_Std.io_Command=CMD_WRITE;m->ahir_Std.io_Data=snd+qh*BA*4;m->ahir_Std.io_Length=c*BA*4;m->ahir_Std.io_Offset=0;m->ahir_Type=AHIST_S16S;m->ahir_Frequency=3546895/period;m->ahir_Volume=0x10000;m->ahir_Position=0x8000;m->ahir_Link=alast;
 alast=m;st[i]=qh;cn[i]=c;no++;nf-=c;qh=(qh+c)%NA;SendIO((APTR)m);}
static void playahi(short*s,int n){reap();
 /* si AHI devuelve error sin haber llegado a sonar (modo sin configurar, por ejemplo), se pasa a Paula */
 if(aerr&&!aok){closeahi();es->sound=-1;plat_log("AHI gave an error, using Paula\n");plat_openaudio(27710);return;}
 if(!no&&!hold){hold=1;cuts++;}
 for(n>>=1;n>0;){int c=BA-pos,k;ULONG*d,*q=(ULONG*)s;
  if(!pos&&busy[nb]){drops++;for(k=0;busy[nb];k++){if(es->quit)return;if(k>200){closeahi();es->sound=-1;plat_log("AHI does not answer, using Paula\n");plat_openaudio(27710);return;}tr->tr_node.io_Command=TR_ADDREQUEST;tr->tr_time.tv_secs=0;tr->tr_time.tv_micro=5000;DoIO((APTR)tr);reap();feed();}nxs=0;}
  if(c>n)c=n;d=(ULONG*)snd+nb*BA+pos;if(es->mute)for(k=0;k<c;k++)d[k]=0;else CopyMem(q,d,c*4);s+=c*2;n-=c;pos+=c;if(pos==BA){pos=0;pace(level());busy[nb]=1;nf++;nb=(nb+1)%NA;if(level()>=PREA)hold=0;}}
 feed();}
void plat_audio(short*s,int n){int l;if(!opened)return;if(ahi){playahi(s,n);return;}reap();l=level();if(!l&&!hold){actl(CMD_STOP);hold=1;cuts++;}
 for(n>>=1;n>0;n--,s+=2){BYTE*b;int a=s[0],c=s[1];if(!pos&&busy[nb]){drops++;if(hold)return;while(busy[nb]){WaitPort(ap);reap();}nxs=0;}if(es->mute)a=c=0;b=(BYTE*)mixb+pos;b[0]=a>>8;b[BL]=(a>>2)&63;b[2*BL]=c>>8;b[3*BL]=(c>>2)&63;if(++pos==BL){pos=0;sendblock();}}}
/* microsegundos que hay que alargar o acortar cada imagen para que la cola siga a media altura */
static int audiofix(void){int l;if(!opened||hold)return 0;l=level();if(ahi)return l>12?150:l<9?-150:0;return l>6?150:l<4?-150:0;}
void plat_closeaudio(void){int i,j;if(ahi){closeahi();return;}if(opened){for(i=0;i<NB;i++)for(j=0;j<nch;j++)if(io[i][j]&&busy[i]&(1<<j)){AbortIO((APTR)io[i][j]);WaitIO((APTR)io[i][j]);}for(i=0;i<NB;i++)busy[i]=0;actl(CMD_START);CloseDevice((APTR)ctl);opened=0;}
 for(i=0;i<NB;i++)for(j=0;j<4;j++)if(io[i][j]){DeleteIORequest((APTR)io[i][j]);io[i][j]=0;}if(ctl){DeleteIORequest((APTR)ctl);ctl=0;}if(ap){DeleteMsgPort(ap);ap=0;}if(snd){FreeVec(snd);snd=0;}}
static void go(void){char*v[2]={"DemoUAE",0};real_main(1,v);}
LONG cstart(void){LONG rc=20;char*a;ULONG x=0;SysBase=*(struct ExecBase**)4;if(!(DOSBase=(APTR)OpenLibrary("dos.library",39)))return 20;a=(char*)GetArgStr();
 while(a&&*a){int c=*a++;if(c>='0'&&c<='9')c-='0';else if(c>='a'&&c<='f')c-='a'-10;else if(c>='A'&&c<='F')c-='A'-10;else continue;x=x<<4|c;}
 es=(APTR)x;if(!x||x&3||es->magic!=0x44454d55){PutStr("DemoUAE is the emulator inside DemoScout. Start DemoScout instead.\n");CloseLibrary((APTR)DOSBase);return 10;}
 SetTaskPri(FindTask(0),-1);tp=CreateMsgPort();tr=(APTR)CreateIORequest(tp,sizeof*tr);
 if(tr&&!OpenDevice("timer.device",UNIT_MICROHZ,(APTR)tr,0)){TimerBase=(APTR)tr->tr_node.io_Device;if((pool=CreatePool(MEMF_ANY,65536,32768))){
  relog();rc=catchexit(go);plat_closeaudio();if(logf)Close(logf);DeletePool(pool);}CloseDevice((APTR)tr);}
 if(tr)DeleteIORequest((APTR)tr);if(tp)DeleteMsgPort(tp);CloseLibrary((APTR)DOSBase);Forbid();es->state=rc?3:2;if(es->task)Signal(es->task,es->sig);return rc;}
