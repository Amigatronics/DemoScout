#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "emu.h"
#include "plat.h"
void real_main(int,char**);static struct EmuShare S;static int fr,every,last;static const char*pre;static FILE*wav;
void plat_log(const char*s){fputs(s,stderr);}
void plat_tick(void){fr++;if(fr%every==0){char n[200];int i;FILE*f;sprintf(n,"%s%04d.ppm",pre,fr);f=fopen(n,"wb");fprintf(f,"P6 %ld %ld 255\n",S.w,S.h);for(i=0;i<S.w*S.h;i++){unsigned c=S.buf[i];fputc(c>>16,f);fputc(c>>8,f);fputc(c,f);}fclose(f);}if(fr>=last)S.quit=1;}
int plat_openaudio(int f){wav=fopen("snd.raw","wb");return 1;}void plat_audio(short*s,int n){fwrite(s,2,n,wav);}void plat_closeaudio(void){if(wav)fclose(wav);wav=0;}
int main(int c,char**v){clock_t t=clock();es=&S;S.w=EMU_W;S.h=EMU_H_;S.buf=malloc(S.w*S.h*4+4096);S.model=atoi(v[1]);strcpy(S.rom,v[2]);strcpy(S.disk,v[3]);last=atoi(v[4]);every=atoi(v[5]);pre=v[6];real_main(1,v);printf("%d frames in %.2f s\n",fr,(double)(clock()-t)/CLOCKS_PER_SEC);return 0;}

void plat_wait(int v){}int plat_skip(void){static int k;int m=getenv("SK")?atoi(getenv("SK")):0;if(k<m){k++;return k;}k=0;return 0;}
void plat_frame(void){S.frame++;}
