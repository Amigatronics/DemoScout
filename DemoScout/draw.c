#include "core.h"
u32*fb;int fbw,fbh;int cx0,cy0,cx1,cy1;
void clip(int x,int y,int w,int h){cx0=x<0?0:x;cy0=y<0?0:y;cx1=x+w>fbw?fbw:x+w;cy1=y+h>fbh?fbh:y+h;}
void noclip(void){clip(0,0,fbw,fbh);}
u32 mix(u32 a,u32 b,int t){u32 rb=((a&0xff00ff)*(256-t)+(b&0xff00ff)*t)>>8&0xff00ff,g=((a&0xff00)*(256-t)+(b&0xff00)*t)>>8&0xff00;return rb|g;}
#define CL int x1=x+w,y1=y+h;if(x<cx0)x=cx0;if(y<cy0)y=cy0;if(x1>cx1)x1=cx1;if(y1>cy1)y1=cy1;if(x>=x1||y>=y1)return;
void rect(int x,int y,int w,int h,u32 c){CL for(;y<y1;y++){u32*p=fb+y*fbw+x;int n=x1-x;while(n--)*p++=c;}}
void arect(int x,int y,int w,int h,u32 c,int a){CL for(;y<y1;y++){u32*p=fb+y*fbw+x;int n=x1-x;while(n--){*p=mix(*p,c,a);p++;}}}
void grad(int x,int y,int w,int h,u32 a,u32 b){int i;for(i=0;i<h;i++)rect(x,y+i,w,1,mix(a,b,i*256/h));}
static void px(int x,int y,u32 c,int a){if(x>=cx0&&x<cx1&&y>=cy0&&y<cy1&&a>0){u32*p=fb+y*fbw+x;*p=a>=256?c:mix(*p,c,a);}}
static int cov(int dx,int dy,int r){int s=0,i,j;/* dx,dy en 1/4 */for(j=0;j<4;j++)for(i=0;i<4;i++){int a=dx*8+i*2+1,b=dy*8+j*2+1;if(a*a+b*b<=r*r*64)s+=16;}return s;}
void rrect(int x,int y,int w,int h,int r,u32 c){int i,j;rect(x+r,y,w-2*r,h,c);rect(x,y+r,r,h-2*r,c);rect(x+w-r,y+r,r,h-2*r,c);
	for(j=0;j<r;j++)for(i=0;i<r;i++){int a=cov(i,j,r);px(x+w-r+i,y+h-r+j,c,a);px(x+r-1-i,y+h-r+j,c,a);px(x+w-r+i,y+r-1-j,c,a);px(x+r-1-i,y+r-1-j,c,a);}}
/* redondea las esquinas de algo ya pintado, con el color de fondo */
void rmask(int x,int y,int w,int h,int r,u32 c){int i,j;for(j=0;j<r;j++)for(i=0;i<r;i++){int a=256-cov(i,j,r);px(x+w-r+i,y+h-r+j,c,a);px(x+r-1-i,y+h-r+j,c,a);px(x+w-r+i,y+r-1-j,c,a);px(x+r-1-i,y+r-1-j,c,a);}}
void disc(int cx,int cy,int r,u32 c){rrect(cx-r,cy-r,2*r,2*r,r,c);}
/* triangulo: w>0 apunta a la derecha, w<0 a la izquierda */
void tri(int x,int y,int w,int h,u32 c){int i,j,k,l,aw=w<0?-w:w;for(j=0;j<h;j++)for(i=0;i<aw;i++){int s=0;for(l=0;l<4;l++)for(k=0;k<4;k++){int a=i*4+k,b=(j*4+l)*2+1-h*4;if(b<0)b=-b;if(b*aw<=(aw*4-a)*h)s+=16;}px(w>0?x+i:x+aw-1-i,y+j,c,s);}}
static const struct Glyph*gl(const struct Font*f,int c){c&=255;if(c<32||c>f->last)c='?';return f->g+c-32;}
int tw(const struct Font*f,const char*s){int w=0;while(*s)w+=gl(f,*s++)->adv;return w;}
int text(const struct Font*f,int x,int y,const char*s,u32 c){for(;*s;s++){const struct Glyph*g=gl(f,*s);int gx=x+g->ox,gy=y+g->oy,i,j,st=(g->w+1)>>1;
		if(gx<cx1&&gx+g->w>cx0)for(j=0;j<g->h;j++){const u8*d=f->d+g->off+j*st;u32*p;if(gy+j<cy0||gy+j>=cy1)continue;p=fb+(gy+j)*fbw+gx;
			for(i=0;i<g->w;i++){int a=i&1?d[i>>1]&15:d[i>>1]>>4;if(a&&gx+i>=cx0&&gx+i<cx1)p[i]=a==15?c:mix(p[i],c,a*17);}}
		x+=g->adv;}return x;}
int textw(const struct Font*f,int x,int y,const char*s,u32 c,int m){char b[200];int w=0,n=0,e;if(tw(f,s)<=m)return text(f,x,y,s,c);e=tw(f,"...");
	while(s[n]&&n<190&&w+gl(f,s[n])->adv+e<=m){w+=gl(f,s[n])->adv;b[n]=s[n];n++;}while(n&&b[n-1]==' ')n--;b[n]=0;scat(b,"...",200);return text(f,x,y,b,c);}
void image(int x,int y,const u32*p,int w,int h){int i,j;for(j=0;j<h;j++){if(y+j<cy0||y+j>=cy1)continue;for(i=0;i<w;i++)if(x+i>=cx0&&x+i<cx1)fb[(y+j)*fbw+x+i]=p[j*w+i];}}
/* media de area al reducir, bilineal al ampliar */
u32*rescale(const u32*s,int sw,int sh,int dw,int dh,int crop){u32*d;int x,y,ox=0,oy=0,cw=sw,ch=sh;if(!s||dw<1||dh<1||!(d=mem((u32)dw*dh*4)))return 0;
	if(crop){if(sw*dh>sh*dw){cw=sh*dw/dh;ox=(sw-cw)/2;}else{ch=sw*dh/dw;oy=(sh-ch)/2;}if(cw<1)cw=1;if(ch<1)ch=1;}
	for(y=0;y<dh;y++)for(x=0;x<dw;x++){
		if(cw>=dw&&ch>=dh){int a=ox+x*cw/dw,b=ox+(x+1)*cw/dw,e=oy+y*ch/dh,f=oy+(y+1)*ch/dh,i,j;u32 r=0,g=0,bl=0,n=0;if(b<=a)b=a+1;if(f<=e)f=e+1;
			for(j=e;j<f;j++)for(i=a;i<b;i++){u32 c=s[j*sw+i];r+=c>>16&255;g+=c>>8&255;bl+=c&255;n++;}d[y*dw+x]=(r/n)<<16|(g/n)<<8|(bl/n);}
		else{int fx=dw>1?x*(cw-1)*256/(dw-1):0,fy=dh>1?y*(ch-1)*256/(dh-1):0,a=ox+(fx>>8),e=oy+(fy>>8),b=a+1<ox+cw?a+1:a,f=e+1<oy+ch?e+1:e;
			d[y*dw+x]=mix(mix(s[e*sw+a],s[e*sw+b],fx&255),mix(s[f*sw+a],s[f*sw+b],fx&255),fy&255);}}
	return d;}
