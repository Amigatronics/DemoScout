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
int main(void){int w=1000,h=680,i,g;fbw=w;fbh=h;fb=calloc(w*h,4);noclip();ui_init();setlang("español");ui_size(w,h);run();
 for(dlg=1;dlg<4;dlg++)for(g=0;g<2;g++){u32*a=malloc(w*h*4);int d=0;ui_draw();ui_header(5);memcpy(a,fb,w*h*4);if(!g||!ui_over())ui_transport();for(i=0;i<w*h;i++)d+=a[i]!=fb[i];printf("dlg %d guarda %d: %d pixeles pisados\n",dlg,g,d);if(dlg==2)ppm(g?"ov1.ppm":"ov0.ppm");}
 dlg=1;ui_draw();ui_header(5);ppm("ab.ppm");{struct Item*m;rom13=0;rom3=40;mode=M_WINDOW;for(m=lists[2];m;m=m->next){m->kind=K_DISK;scpy(m->plat,"Amiga OCS/ECS",40);}if(!mine(sel->id)){m=clone(sel);m->kind=K_DISK;scpy(m->plat,"Amiga OCS/ECS",40);m->next=lists[2];lists[2]=m;}action=0;play();printf("sin rom: nota %d accion %d\n",notec,action);ui_draw();ui_header(5);ppm("nr.ppm");ui_click(W/2-60,noty+5);printf("ok: nota %d accion %d\n",note!=0,action);action=0;mode=0;rom13=34;}{int q;dlg=2;ui_draw();ui_click(gx_+gw_-34,gy_+52+5*42+15);printf("sin AHI: nota %d ahi %d\n",note!=0,ahi_);ui_draw();ui_header(5);ppm("na.ppm");ui_click(W/2+60,noty+5);printf("cancelar %d %d\n",note!=0,want_ahi);dlg=2;ui_draw();ui_click(gx_+gw_-34,gy_+52+5*42+15);ui_draw();ui_click(W/2-60,noty+5);run();printf("tras bajar: ahi %d estado %s\n",ahi_,stat);ahi_=0;}for(i=0;i<2;i++){dlg=2;ui_draw();if(!i){int x=gx_+gw_-34,y=gy_+52+5*42+15;ui_click(x,y);printf("AHI %d\n",ahi_);ui_click(x,y+42);printf("skin %s\n",skin);ui_click(x,y+84);printf("upd %d\n",want_upd);}}ui_draw();ui_header(5);ppm("pf.ppm");ui_size(800,560);{int z;const char*lg[9]={"english","español","deutsch","italiano","français","polski","català","euskara","galego"};dlg=0;note=0;ui_size(1000,680);emu=running=1;ahion=1;ui_power(100);ui_draw();ui_header(5);ppm("ai1.ppm");ahion=0;ui_draw();ui_header(5);ppm("ai0.ppm");fbw=800;fbh=560;noclip();ui_size(800,560);ahion=1;ui_draw();ppm("ai2.ppm");for(z=0;z<9;z++){setlang(lg[z]);ui_draw();{char nn[9]="al0.ppm";nn[2]+=z;ppm(nn);}}emu=running=0;}dlg=0;note="x";printf("nota: %d\n",ui_over());note=0;printf("nada: %d\n",ui_over());return 0;}
