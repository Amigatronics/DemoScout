/* ayudante del instalador: "DemoScout CHECK" devuelve lo que falta; "DemoScout GETAMISSL" baja AmiSSL de Aminet y abre su instalador */
#define AMISSL "http://aminet.net/util/libs/AmiSSL-v6-OS3.lha"
#define ADIR "RAM:DemoScout-AmiSSL/"
/* 1 sin RTG de 15 bits o mas, 2 sin TCP/IP, 4 sin AmiSSL 6.1, 8 sin AHI (opcional), 16 sin XPK (opcional) */
static LONG check(void){LONG r=0;struct Screen*sc;struct Library*b;
	CyberGfxBase=OpenLibrary("cybergraphics.library",40);if((sc=LockPubScreen(0))){if(rtgdepth(sc)<15)r|=1;UnlockPubScreen(0,sc);}else r|=1;
	if((b=OpenLibrary("bsdsocket.library",4)))CloseLibrary(b);else r|=2;
	if((b=OpenLibrary("amisslmaster.library",5))){if(b->lib_Version<6||(b->lib_Version==6&&b->lib_Revision<1))r|=4;CloseLibrary(b);}else r|=4;
	if(!ahihave())r|=8;
	if(!xpkhave())r|=16;
	return r;}
static LONG shown;
static void showk(void){if(pgot-shown>=65536||pgot<shown){ULONG v[2]={(ULONG)pgot>>10,(ULONG)ptotal>>10};shown=pgot;VPrintf("\r  %ld / %ld KB ",v);Flush(Output());}}
static int nput;
static int aput(const char*n,u8*d,s32 l){char p[300];scpy(p,ADIR,300);scat(p,n,300);mkdirp(p);if(!savefile(p,d,l)){scpy(err,"Cannot write ",256);scat(err,p,256);return 0;}nput++;return 1;}
static LONG getamissl(void){static const char*const ins[4]={"C:Installer","SYS:Utilities/Installer","SYS:System/Installer","SYS:Tools/Installer"};s32 len;char*b,c[200];int k;BPTR l,old;LONG rc=20;
	PutStr("AmiSSL: aminet.net/util/libs/AmiSSL-v6-OS3.lha\n");ontick=showk;b=fetch(AMISSL,&len);ontick=0;netexit();SocketBase=0;
	if(!b){PutStr("\n");PutStr(err);PutStr("\n");Delay(150);return 20;}
	PutStr("\n  LHA -> " ADIR "\n");k=unarc((u8*)b,len,"",aput);unmem(b);if(k<=0){PutStr(err);PutStr("\n");Delay(150);return 20;}
	for(k=0;k<4;k++)if((l=Lock((STRPTR)ins[k],ACCESS_READ))){UnLock(l);break;}
	if((l=Lock(ADIR "AmiSSL",ACCESS_READ))){ULONG t[]={TAG_DONE};old=CurrentDir(l);scpy(c,k<4?ins[k]:"Installer",200);scat(c," SCRIPT Install-AmiSSL APPNAME AmiSSL MINUSER NOVICE DEFUSER AVERAGE",200);rc=SystemTagList(c,(APTR)t);CurrentDir(old);UnLock(l);SystemTagList("Delete >NIL: RAM:DemoScout-AmiSSL ALL QUIET FORCE",(APTR)t);}
	return rc;}
static LONG getahi(void){int ok;PutStr("AHI 6: aminet.net/driver/audio/m68k-amigaos-ahiusr.lha\n");ontick=showk;ok=ahiinstall();ontick=0;netexit();SocketBase=0;PutStr("\n");if(!ok){PutStr(err);PutStr("\n");Delay(200);return 20;}return 0;}
static LONG getxpk(void){int ok;PutStr("XPK: aminet.net/util/pack/xpk_User.lha\n");ontick=showk;ok=xpkinstall();ontick=0;netexit();SocketBase=0;PutStr("\n");if(!ok){PutStr(err);PutStr("\n");Delay(200);return 20;}return 0;}
