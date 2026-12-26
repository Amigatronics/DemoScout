#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#define stat ui_stat
#include "ui.c"
#undef stat
#define main omain
#include "host.c"
#undef main
static void shot(const char*n){ui_draw();ui_header(5);ui_lcd(200);ppm(n);}
int main(int c,char**v){int w=atoi(v[1]),h=680;fbw=w;fbh=h;fb=calloc(w*h,4);noclip();ui_init();setlang(v[2]);ui_size(w,h);run();rom13=34;rom3=40;ui_click(w-280,HDR+94);
 {struct Item*m;for(m=lists[2];m;m=m->next){m->kind=K_DISK;scpy(m->plat,"Amiga AGA,Amiga OCS/ECS",40);}for(m=lists[0];m;m=m->next)scpy(m->plat,"Amiga AGA,Amiga OCS/ECS",40);}
 shot("off.ppm");{int k=mcy;ui_click(ma0+5,k+5);shot("aga.ppm");printf("aga %d\n",ui_wantaga(sel));}
 mode=M_NATIVE;shot("k0.ppm");if(!mine(sel->id)){struct Item*n=clone(sel);n->kind=K_DISK;n->next=lists[2];lists[2]=n;}play();shot("ask.ppm");ui_click(w/2+120,noty+5);printf("cancel %d %d\n",note!=0,want_boot);play();ui_draw();ui_click(w/2-120,noty+5);printf("ok %d %d\n",note!=0,want_boot);
 {struct Job j;memset(&j,0,sizeof j);printf("job %d tipo %d\n",ui_nextjob(&j),j.type);pstage=1;pgot=37;shot("rec.ppm");j.ok=0;scpy(j.err,"The floppy in DF0: is write protected.\nClose its tab and try again.",256);ui_done(&j);shot("err.ppm");}
 return 0;}
