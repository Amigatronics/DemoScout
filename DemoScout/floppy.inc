/* ---- arranque nativo de los discos: se graba la imagen en un disquete de verdad en DF0: y se reinicia el Amiga ---- */
#include <devices/trackdisk.h>
#define CYL (11*512*2)
#define DISKLEN (80*CYL)
static struct IOExtTD*td;static u8*tbuf;
static int tdo(int c,ULONG off,ULONG len){td->iotd_Req.io_Command=c;td->iotd_Req.io_Flags=0;td->iotd_Req.io_Data=(APTR)tbuf;td->iotd_Req.io_Offset=off;td->iotd_Req.io_Length=len;return DoIO((APTR)td)==0;}
static int samecyl(const u8*d,int c){const ULONG*a=(const ULONG*)tbuf,*b=(const ULONG*)(d+c*CYL);int k;if(!tdo(CMD_READ,c*CYL,CYL))return 0;for(k=0;k<CYL/4;k++)if(a[k]!=b[k])return 0;return 1;}
static int bootdisk(const char*dir,int save){char p[340];s32 n;u8*f,*d=0;struct MsgPort*mp=0;struct DriveGeometry g;int c,k,ok=0,open=0,inh=0;static const u8 look[8]={0,1,2,20,40,60,78,79};
	td=0;tbuf=0;pgot=0;ptotal=80;pstage=1;pcancel=0;
	if(!finddisk(dir,p,340)||!(f=(u8*)loadfile(p,&n))){scpy(err,"The disk of this demo could not be read",256);return 0;}
	if(n>4&&f[0]=='D'&&f[1]=='M'&&f[2]=='S'&&f[3]=='!'){if((d=mem(DISKLEN+CYL)))n=undms(f,n,d,DISKLEN+CYL);unmem(f);if(!d){scpy(err,"Out of memory",256);return 0;}}else d=f;
	if(n!=DISKLEN){scpy(err,"This disk has a special format: it can only be seen in Emulation",256);goto out;}
	if(save){k=slen(p);if(d!=f){scpy(p+k-4,".adf",5);ok=savefile(p,d,n);if(!ok)scpy(err,"The ADF could not be saved: is the disk full?",256);}else ok=1;goto out;}
	scpy(err,"There is no floppy drive DF0: on this Amiga",256);
	if(!(mp=CreateMsgPort())||!(td=(APTR)CreateIORequest(mp,sizeof*td))||!(tbuf=AllocVec(CYL,MEMF_CHIP))||OpenDevice("trackdisk.device",0,(APTR)td,0))goto out;
	open=1;tdo(TD_CHANGENUM,0,0);if(!tdo(TD_CHANGESTATE,0,0)||td->iotd_Req.io_Actual){scpy(err,"There is no floppy in DF0:\nPut one in and try again.",256);goto out;}
	if(tdo(TD_PROTSTATUS,0,0)&&td->iotd_Req.io_Actual){scpy(err,"The floppy in DF0: is write protected.\nClose its tab and try again.",256);goto out;}
	td->iotd_Req.io_Command=TD_GETGEOMETRY;td->iotd_Req.io_Flags=0;td->iotd_Req.io_Data=(APTR)&g;td->iotd_Req.io_Length=sizeof g;if(!DoIO((APTR)td)&&g.dg_TotalSectors!=1760){scpy(err,"The floppy in DF0: is high density.\nUse a normal one, of 880 KB.",256);goto out;}
	inh=Inhibit("DF0:",DOSTRUE)!=0;
	/* si ya lleva esta demo, no hace falta volver a grabarla */
	for(k=0;k<8&&samecyl(d,look[k]);k++);
	if(k==8)ok=1;
	else{for(c=0;c<80;c++){int t;pgot=c;if(pcancel){scpy(err,"Cancelled: the floppy is half recorded",256);break;}
			for(t=0;t<3;t++){CopyMem(d+c*CYL,tbuf,CYL);if(!tdo(TD_FORMAT,c*CYL,CYL))continue;tdo(CMD_CLEAR,0,0);if(samecyl(d,c))break;}
			if(t==3){scpy(err,"The floppy could not be recorded: it seems damaged.\nTry another one.",256);break;}}
		ok=c==80;}
	pgot=80;
out:	if(open){tdo(CMD_UPDATE,0,0);tdo(TD_MOTOR,0,0);if(inh)Inhibit("DF0:",DOSFALSE);CloseDevice((APTR)td);}
	FreeVec(tbuf);if(td)DeleteIORequest((APTR)td);if(mp)DeleteMsgPort(mp);unmem(d);pstage=0;return ok;}
/* el disco duro puede tener mas prioridad que DF0:. Un modulo que sobrevive al reinicio pone DF0: el primero, solo por esa vez */
#ifndef MEMF_KICK
#define MEMF_KICK (1L<<10)
#endif
extern UBYTE bootmod[],bootend[],bootres[],bootname[],bootinit[];
static void bootfirst(void){ULONG n=bootend-bootmod,sz=32+n,*b;UBYTE*c,*r;struct MemList*ml;ULONG*tags;ULONG*x=(ULONG*)((UBYTE*)SysBase+546);
	if(!(b=AllocMem(sz,(SysBase->LibNode.lib_Version>=39?MEMF_KICK:MEMF_CHIP)|MEMF_PUBLIC|MEMF_CLEAR|MEMF_REVERSE)))return;
	ml=(APTR)b;tags=b+6;c=(UBYTE*)(b+8);CopyMem(bootmod,c,n);r=c+(bootres-bootmod);
	ml->ml_Node.ln_Type=NT_KICKMEM;ml->ml_NumEntries=1;ml->ml_ME[0].me_Un.meu_Addr=b;ml->ml_ME[0].me_Length=sz;
	*(ULONG*)(r+2)=S(r);*(ULONG*)(r+6)=S(c+n);*(ULONG*)(r+14)=*(ULONG*)(r+18)=S(c+(bootname-bootmod));*(ULONG*)(r+22)=S(c+(bootinit-bootmod));
	Forbid();((ULONG*)c)[0]=x[1];((ULONG*)c)[1]=x[0];tags[0]=S(r);tags[1]=x[1]?x[1]|0x80000000:0;ml->ml_Node.ln_Succ=(APTR)x[0];x[0]=S(ml);x[1]=S(tags);x[2]=(ULONG)SumKickData();CacheClearU();Permit();}
