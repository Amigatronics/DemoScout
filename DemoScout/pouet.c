#include "core.h"
static s32 hexn(const char*p){s32 v=0;for(;;p++){int c=*p;if(c>='0'&&c<='9')c-='0';else if(c>='a'&&c<='f')c-='a'-10;else if(c>='A'&&c<='F')c-='A'-10;else break;v=v*16+c;}return v;}
/* Latin-1; las letras de Europa central pierden el acento */
static int l1(u32 c){static const char t[]="AaAaAaCcCcCcCcDdDdEeEeEeEeEeGgGgGgGgHhHhIiIiIiIiIiJjJjKkkLlLlLlLlLlNnNnNnnNnOoOoOoOoRrRrRrSsSsSsSsTtTtTtUuUuUuUuUuUuWwYyYZzZzZzs";
	if(c<256)return c<32?' ':c;if(c<0x180)return t[c-256];switch(c){case 0x2018:case 0x2019:return'\'';case 0x201c:case 0x201d:return'"';case 0x2013:case 0x2014:return'-';case 0x2026:return'.';}return'?';}
static u32 utf(const char**pp){const u8*p=(const u8*)*pp;u32 c=*p++;int n=0;if(c>=0xf0){c&=7;n=3;}else if(c>=0xe0){c&=15;n=2;}else if(c>=0xc0){c&=31;n=1;}while(n--&&(*p&0xc0)==0x80)c=c<<6|(*p++&63);*pp=(const char*)p;return c;}
static void xmlt(const char*p,const char*e,char*d,int m){while(p<e&&m>1){u32 c;
	if(*p=='&'){if(seq(p,"&amp;",5)){c='&';p+=5;}else if(seq(p,"&lt;",4)){c='<';p+=4;}else if(seq(p,"&gt;",4)){c='>';p+=4;}else if(seq(p,"&quot;",6)){c='"';p+=6;}else if(seq(p,"&apos;",6)){c='\'';p+=6;}
		else if(p[1]=='#'){c=(p[2]=='x')?hexn(p+3):num(p+2);while(p<e&&*p!=';')p++;p++;}else{c='&';p++;}}else c=utf(&p);
	*d++=l1(c);m--;}*d=0;}
static const char*ws(const char*p){while(*p==' '||*p=='\n'||*p=='\r'||*p=='\t'||*p==',')p++;return p;}
static const char*skip(const char*p){p=ws(p);if(*p=='"'){p++;while(*p&&*p!='"'){if(*p=='\\'&&p[1])p++;p++;}return*p?p+1:p;}
	if(*p=='{'||*p=='['){int d=0;do{if(*p=='"'){p=skip(p);continue;}if(*p=='{'||*p=='[')d++;if(*p=='}'||*p==']')d--;if(*p)p++;}while(d&&*p);return p;}
	while(*p&&*p!=','&&*p!='}'&&*p!=']'&&*p!='\n')p++;return p;}
static const char*next(const char*c,const char**it){const char*p;if(!c)return 0;p=*it?skip(*it):(c=ws(c),(*c=='{'||*c=='[')?c+1:0);if(!p)return 0;p=ws(p);if(!*p||*p=='}'||*p==']')return 0;{const char*q=ws(skip(p));if(*p=='"'&&*q==':')p=ws(q+1);}return*it=p;}
static const char*get(const char*o,const char*k){int l=slen(k);const char*p;if(!o)return 0;o=ws(o);if(*o!='{')return 0;p=ws(o+1);
	while(*p=='"'){const char*key=p+1,*q=ws(skip(p));if(*q!=':')return 0;q=ws(q+1);if(seq(key,k,l)&&key[l]=='"')return q;p=ws(skip(q));}return 0;}
static void str(const char*v,char*d,int m){*d=0;if(!v)return;v=ws(v);if(*v!='"'){const char*e=skip(v);if(seq(v,"null",4)||*v=='['||*v=='{')return;while(v<e&&(u8)*v>' '&&m>1){*d++=*v++;m--;}*d=0;return;}
	v++;while(*v&&*v!='"'&&m>1){u32 c;if(*v=='\\'){v++;switch(*v){case'u':{char h[5];int i;for(i=0;i<4&&v[1+i];i++)h[i]=v[1+i];h[i]=0;c=hexn(h);v+=1+i;if(c>=0xdc00&&c<0xe000)continue;break;}case'n':case'r':case't':c=' ';v++;break;default:c=*v++;}}else c=utf(&v);*d++=l1(c);m--;}*d=0;}
void freeitems(struct Item*i){while(i){struct Item*n=i->next;if(i->thumb)unmem(i->thumb);unmem(i);i=n;}}
static void add(struct Item**p,struct Item*src,int byid){struct Item*n;if(byid)while(*p&&(*p)->id>src->id)p=&(*p)->next;else while(*p)p=&(*p)->next;if(byid&&*p&&(*p)->id==src->id)return;if((n=mem(sizeof*n))){*n=*src;n->next=*p;*p=n;}}
static const char*tag(const char*p,const char*e,const char*o,const char**end){const char*q=sfind(p,o),*r;if(!q||q>=e)return 0;q+=slen(o);r=sfind(q,"</");if(!r||r>e)return 0;*end=r;return q;}
static void plat(char*d,const char*n){if(!seq(n,"Amiga",5))return;if(*d)scat(d," ",40);scat(d,n[5]?n+6:n,40);}
static void nossl(char*u){if(seq(u,"https://content.pouet.net",25)){int i;for(i=4;u[i];i++)u[i]=u[i+1];}}
static int rss(struct Item**l,const char*pl){static char u[256];s32 len;char*b,*p,*e;static struct Item it;
	scpy(u,"https://www.pouet.net/export/lastprodsreleased.rss.php?howmany=25&platform=",256);scat(u,pl,256);if(!(b=fetch(u,&len)))return 0;
	for(p=b;(p=sfind(p,"<item>"))&&(e=sfind(p,"</item>"));p=e){const char*s,*t;char x[60];u32 i;*e=0;for(i=0;i<sizeof it;i++)((char*)&it)[i]=0;
		if((s=tag(p,e,"<pouet:title>",&t)))xmlt(s,t,it.title,80);
		for(s=p;(s=tag(s,e,"<pouet:group>",&t));s=t){xmlt(s,t,x,60);if(it.group[0])scat(it.group," & ",80);scat(it.group,x,80);}
		if((s=tag(p,e,"<pouet:type>",&t)))xmlt(s,t,it.type,40);
		for(s=p;(s=tag(s,e,"<pouet:platform>",&t));s=t){xmlt(s,t,x,60);plat(it.plat,x);}
		if((s=tag(p,e,"<pubDate>",&t))&&t-s>16){copy(it.date,s+5,11);it.date[11]=0;}
		if((s=sfind(p,"prod.php?which=")))it.id=num(s+15);
		if((s=sfind(p,"<enclosure url=\""))){for(t=s+16;*t&&*t!='"';t++);xmlt(s+16,t,it.shot,120);nossl(it.shot);}
		if(it.id)add(l,&it,1);e++;}
	unmem(b);return 1;}
struct Item*getnews(void){struct Item*l=0;if(!rss(&l,"Amiga%20AGA")||!rss(&l,"Amiga%20OCS/ECS")||!rss(&l,"Amiga%20PPC/RTG")){freeitems(l);return 0;}if(!l)scpy(err,"Pouet sent an empty list",256);return l;}
static void groups(const char*pr,char*d,int m){const char*g=get(pr,"groups"),*it=0,*v;char x[60];*d=0;while((v=next(g,&it))){str(get(v,"name"),x,60);if(*d)scat(d," & ",m);scat(d,x,m);}}
static void enc(char*u,const char*s,int m){static const char h[]="0123456789ABCDEF";char*d=u+slen(u),*e=u+m-10;while(*s&&d<e){int c=*(const u8*)s++;if((c>='0'&&c<='9')||(c>='a'&&c<='z')||(c>='A'&&c<='Z'))*d++=c;else{if(c>127){int a=0xc0|c>>6;*d++='%';*d++=h[a>>4];*d++=h[a&15];c=0x80|(c&63);}*d++='%';*d++=h[c>>4];*d++=h[c&15];}}*d=0;}
/* anade a la lista las producciones de Amiga de un objeto o lista JSON */
static void prods(const char*r,struct Item**l){const char*i=0,*v;static struct Item it;
	while((v=next(r,&i))){const char*pl=get(v,"platforms"),*j=0,*q;char x[60];u32 k;struct Item*o;for(k=0;k<sizeof it;k++)((char*)&it)[k]=0;
		while((q=next(pl,&j))){str(get(q,"name"),x,60);plat(it.plat,x);}if(!it.plat[0])continue;
		str(get(v,"id"),x,60);it.id=num(x);for(o=*l;o&&o->id!=it.id;o=o->next);if(o)continue;str(get(v,"name"),it.title,80);str(get(v,"type"),it.type,40);for(k=0;it.type[k];k++)if(it.type[k]==',')it.type[k]=0;
		str(get(v,"releaseDate"),it.date,8);groups(v,it.group,80);str(get(v,"screenshot"),it.shot,120);nossl(it.shot);add(l,&it,0);}}
int yearof(const char*d){if(slen(d)<4)return 0;return d[4]=='-'||!d[4]?num(d):slen(d)>10?num(d+7):0;}
/* las mas nuevas primero, sin cambiar el orden dentro de cada mes */
static struct Item*bydate(struct Item*l){struct Item*o=0;while(l){struct Item*n=l->next,**q=&o;while(*q){const char*x=(*q)->date,*y=l->date;while(*x&&*x==*y){x++;y++;}if(*x<*y)break;q=&(*q)->next;}l->next=*q;*q=l;l=n;}return o;}
/* compara nombres sin mayusculas, espacios ni signos */
static int same(const char*a,const char*b){for(;;){int x,y;while(*a&&!((*a>='0'&&*a<='9')||(*a|32)>='a'))a++;while(*b&&!((*b>='0'&&*b<='9')||(*b|32)>='a'))b++;x=(u8)*a;y=(u8)*b;if(x>='A'&&x<='Z')x+=32;if(y>='A'&&y<='Z')y+=32;if(x!=y)return 0;if(!x)return 1;a++;b++;}}
static struct Item*bygroup(const char*s){static char u[700];s32 len;char*b,*q,*e;struct{s32 id,n;}g[5];int ng=0,exact=0,i;struct Item*l=0;extern char lasturl[];
	scpy(u,"https://www.pouet.net/search.php?type=group&what=",700);enc(u,s,700);if(!(b=fetch(u,&len)))return 0;
	if((q=sfind(lasturl,"groups.php?which="))){g[0].id=num(q+17);ng=1;} /* si solo hay uno, Pouet salta a su ficha */
	else for(q=b;(q=sfind(q,"<td class='name'><a href='groups.php?which="));q=e){char x[80];s32 id=num(q+43),np=0;int k;const char*t;if(!(e=sfind(q+43,"</tr>")))break;*e++=0;if(!(q=sfind(q+43,"'>")))continue;t=sfind(q,"</a>");if(!t)continue;xmlt(q+2,t,x,80);{char*z=q,*w;while((w=sfind(z+1,"<td>")))z=w;np=num(z+4);}
		if(same(x,s)){if(!exact){exact=1;ng=0;}}else if(exact)continue;for(k=ng;k>0&&g[k-1].n<np;k--)if(k<5)g[k]=g[k-1];if(k<4){g[k].id=id;g[k].n=np;if(ng<4)ng++;}}
	unmem(b);for(i=0;i<ng;i++){scpy(u,"http://api.pouet.net/v1/group/?id=",700);scatn(u,g[i].id,700);if(!(b=fetch(u,&len))){freeitems(l);return 0;}prods(get(get(b,"group"),"prods"),&l);unmem(b);}
	if(!l)scpy(err,"No Amiga productions by that group",256);return bydate(l);}
static struct Item*byparty(const char*s0,int y0,int y1){static char u[700];char s[120],x[80];s32 len,id=0,most=-1;char*b;const char*r,*v,*i=0;int k=slen(s0),yr[4],ny=0,q=0;struct Item*l=0;scpy(s,s0,120);
	while(k&&s[k-1]==' ')s[--k]=0;{int d=0;while(d<k&&s[k-1-d]>='0'&&s[k-1-d]<='9')d++;if((d==4||d==2)&&d<k){int y=num(s+k-d);if(d==2)y+=y>=80?1900:2000;if(y>=1980&&y<2100){yr[0]=y;ny=1;k-=d;while(k&&(s[k-1]==' '||s[k-1]=='\''||s[k-1]=='-'))k--;s[k]=0;}}}
	scpy(u,"http://api.pouet.net/v1/search/party/?q=",700);enc(u,s,700);if(!(b=fetch(u,&len)))return 0;r=get(b,"results");
	while((v=next(r,&i))){s32 np;int e;str(get(v,"prods"),x,12);np=num(x);str(get(v,"name"),x,80);e=same(x,s)||(seq(x,"The ",4)&&same(x+4,s));if(e&&!q){q=1;most=-1;}if(e<q)continue;if(np>most){most=np;str(get(v,"id"),x,12);id=num(x);}}
	unmem(b);if(!id){scpy(err,"No party with that name",256);return 0;}
	if(!ny){const char*z;scpy(u,"https://www.pouet.net/party.php?which=",700);scatn(u,id,700);if(!(b=fetch(u,&len)))return 0;for(z=b;(z=sfind(z,"&amp;when="));z++){int y=num(z+10);if(y<1980||(y0&&y<y0)||(y1&&y>y1))continue;for(k=0;k<ny&&yr[k]!=y;k++);if(k<ny)continue;for(k=ny;k>0&&yr[k-1]<y;k--)if(k<4)yr[k]=yr[k-1];if(k<4){yr[k]=y;if(ny<4)ny++;}}unmem(b);}
	for(k=0;k<ny;k++){scpy(u,"http://api.pouet.net/v1/party/?id=",700);scatn(u,id,700);scat(u,"&year=",700);scatn(u,yr[k],700);if(!(b=fetch(u,&len))){freeitems(l);return 0;}prods(get(get(b,"party"),"prods"),&l);unmem(b);}
	if(!l)scpy(err,"No Amiga productions at that party",256);return l;}
/* mode: 0 titulo, 1 grupo, 2 party */
struct Item*getsearch(const char*s,int mode,int y0,int y1){static char u[700];s32 len;char*b;struct Item*l=0;if(mode==1)return bygroup(s);if(mode==2)return byparty(s,y0,y1);
	scpy(u,"http://api.pouet.net/v1/search/prod/?q=",700);enc(u,s,700);if(!(b=fetch(u,&len)))return 0;prods(get(b,"results"),&l);unmem(b);if(!l)scpy(err,"No Amiga productions with that name",256);return l;}
static void cpath(char*p,s32 id,const char*ext){scpy(p,"PROGDIR:Cache/",60);scatn(p,id,60);scat(p,ext,60);}
int getdetail(s32 id,struct Detail*d){char u[80],x[90];s32 len;char*b;const char*p,*v,*i,*c;u32 k;for(k=0;k<sizeof*d;k++)((char*)d)[k]=0;d->id=id;
	scpy(u,"http://api.pouet.net/v1/prod/?id=",80);scatn(u,id,80);
	{char f[60];cpath(f,id,".json");if((b=fetch(u,&len))){if(sfind(b,"\"prod\"")){mkdirp(f);savefile(f,b,len);}}else if((b=loadfile(f,&len)))err[0]=0;else return 0;}
	if(!(p=get(b,"prod"))){scpy(err,"Production not found on Pouet",256);unmem(b);return 0;}
	str(get(p,"name"),d->title,100);groups(p,d->group,120);str(get(p,"type"),d->type,40);
	i=0;c=get(p,"platforms");while((v=next(c,&i))){str(get(v,"name"),x,60);if(d->plat[0])scat(d->plat,", ",60);scat(d->plat,x,60);}
	str(get(p,"releaseDate"),d->date,8);
	i=0;c=get(p,"placings");while((v=next(c,&i))&&d->np<3){char*t=d->party[d->np++];str(get(get(v,"party"),"name"),t,60);str(get(v,"year"),x,12);scat(t," ",90);scat(t,x,90);str(get(v,"ranking"),x,12);k=num(x);if(k>0&&k<97){scat(t,"  -  #",90);scatn(t,k,90);str(get(v,"compo_name"),x,40);if(x[0]){scat(t," in ",90);scat(t,x,90);}}}
	str(get(p,"voteup"),x,12);d->up=num(x);str(get(p,"votepig"),x,12);d->pig=num(x);str(get(p,"votedown"),x,12);d->down=num(x);
	i=0;c=get(p,"credits");while((v=next(c,&i))&&d->nc<24){struct Credit*r=&d->cr[d->nc++];str(get(get(v,"user"),"nickname"),r->name,40);str(get(v,"role"),r->role,40);}
	i=0;c=get(p,"downloadLinks");while((v=next(c,&i))){str(get(v,"type"),x,30);if(seq(x,"youtube",8)&&!d->tube[0])str(get(v,"link"),d->tube,80);}
	str(get(p,"download"),d->dl,500);str(get(p,"screenshot"),d->shot,120);nossl(d->shot);unmem(b);return 1;}
/* captura: de la cache o de la red */
int getshot(s32 id,char*shot,struct Pic*pic){char f[60];s32 len;char*b;cpath(f,id,".pic");pic->p=0;
	if(!(b=loadfile(f,&len))){static struct Detail d;if(!shot[0]){if(!getdetail(id,&d))return 0;scpy(shot,d.shot,120);}if(!shot[0]){scpy(err,"No screenshot",256);return 0;}
		if(!(b=fetch(shot,&len)))return 0;mkdirp(f);savefile(f,b,len);}
	pic->p=decode((u8*)b,len,&pic->w,&pic->h);unmem(b);if(!pic->p)scpy(err,"Unknown picture format",256);return pic->p!=0;}
/* ---------------- descarga ---------------- */
static char base[300];static char best[120];static s32 bestv;static int nfile,nexe,bestk;static char want[80];
static void part(char*d,const char*s,int m){int o=0;while(*s==' '||*s=='.')s++;for(;*s&&o<m-1;s++){int c=(u8)*s;if(c==':'||c=='/'||c=='"'||c=='*'||c=='?'||c=='#'||c=='\\'||c<32)c='_';d[o++]=c;}while(o&&(d[o-1]==' '||d[o-1]=='.'))o--;d[o]=0;if(!o)scpy(d,"Unknown",m);}
static u32 b4(const u8*p){return p[0]<<24|p[1]<<16|p[2]<<8|p[3];}
/* programa 68k, 68k+PowerPC (WarpOS) o ELF (PowerUP, MorphOS, OS4) */
static int isexe(const u8*d,s32 l);
static int exekind(const u8*d,s32 l){s32 i;if(l>52&&d[0]==0x7f&&d[1]=='E'&&d[2]=='L'&&d[3]=='F'&&d[4]==1&&d[5]==2&&d[19]==20)return K_ELF;if(!isexe(d,l))return 0;for(i=20;i+8<l;i+=4)if(d[i+2]==4&&d[i+3]==0xe9&&!d[i]&&!d[i+1]){u32 n=b4(d+i+4)&0x3fffffff;if(n&&n<(u32)(l-i)/4)return K_PPC;}return K_EXE;}
static int isexe(const u8*d,s32 l){return l>32&&d[0]==0&&d[1]==0&&d[2]==3&&d[3]==0xf3;}
static struct{char n[120];s32 v;int k;}ex[40];static char startup[1500];static int needcpu;int adf(u8*d,int(*cb)(const char*,u8*,s32));
static void notes(const u8*d,s32 l){s32 i;for(i=0;i+3<l&&i<40000;i++)if(d[i]=='0'&&d[i+2]=='0'&&(d[i+1]=='3'||d[i+1]=='4'||d[i+1]=='6')&&(i==0||d[i-1]<'0'||d[i-1]>'9'||(i>1&&d[i-1]=='8'&&d[i-2]=='6'))&&(d[i+3]<'0'||d[i+3]>'9')){int c=d[i+1]-'0';if(!needcpu||c<needcpu)needcpu=c;}}
static int put(const char*nm,u8*d,s32 len){static char p[600];const char*f=nm,*q;for(q=nm;*q;q++)if(*q=='/')f=q+1;scpy(p,base,600);scat(p,nm,600);mkdirp(p);if(!savefile(p,d,len)){scpy(err,"Cannot write ",256);scat(err,p,256);return 0;}nfile++;
	if(seq(f,"startup-sequence",17)&&len<1500){copy(startup,d,len);startup[len]=0;}
	if(len<40000&&(shas(f,".txt")||shas(f,".nfo")||shas(f,".diz")||shas(f,"readme")||shas(f,".doc")))notes(d,len);
	if(len==901120&&d[0]=='D'&&d[1]=='O'&&d[2]=='S'&&nm[0]!=1)return adf(d,put);
	{int xk=exekind(d,len);if(xk&&nexe<40&&slen(nm)<120){s32 v=len>>10;char w[20];int i,o=0;const char*g=seq(nm,"Disk/",5)?nm+5:nm;
		for(i=0;want[i]&&want[i]!=' '&&o<8;i++)w[o++]=want[i];w[o]=0;if(o>2&&shas(f,w))v+=100000;if(shas(f,".exe"))v+=50000;
		if(shas(f,".library")||shas(f,".device")||shas(f,"setup")||shas(f,"install")||shas(f,".datatype")||seq(g,"c/",2)||seq(g,"libs/",5)||seq(g,"l/",2)||seq(g,"devs/",5)||seq(g,"system/",7))v-=300000;
		if(xk==K_PPC)v+=hasppc()&1?120000:-120000;if(xk==K_ELF)v+=hasppc()&2?110000:-150000;if(v<-199999&&xk!=K_EXE)v=-199999;ex[nexe].k=xk;scpy(ex[nexe].n,nm,120);ex[nexe++].v=v;}}
	return 1;}
static void choose(void){int i;const char*q;for(i=0;i<nexe;i++){for(q=ex[i].n;*q;q++);while(q>ex[i].n&&q[-1]!='/')q--;if(startup[0]&&shas(startup,q))ex[i].v+=200000;if(ex[i].v>-200000&&(!best[0]||ex[i].v>bestv)){bestv=ex[i].v;scpy(best,ex[i].n,120);bestk=ex[i].k;}}}
static void line(char*b,const char*k,const char*v,int m){if(*v){scat(b,k,m);scat(b,v,m);scat(b,"\n",m);}}
static void tabf(char*b,const char*v,int m){int l;scat(b,v,m);l=slen(b);if(l<m-1){b[l]='\t';b[l+1]=0;}}
int getdemo(struct Item*it,struct Detail*d){char*b,*n,*q;s32 len;static char u[620],t[200];char g[32],m[32];int r,i;
	if(!d->dl[0]){scpy(err,"This production has no download link",256);return 0;}
	scpy(u,d->dl,600);if((q=sfind(u,"files.scene.org/view/"))){copy(q+16,"get/",4);for(q+=20;(*q=q[1]);q++);}
	pstage=1;b=fetch(u,&len);if(!b)return 0;
	if(seq(b,"<!DOCTYPE",9)||seq(b,"<html",5)){scpy(err,"The link opens a web page, not a file",256);unmem(b);return 0;}
	pstage=2;part(g,d->group[0]?d->group:"No group",28);scpy(t,d->title,80);if((i=slen(t))>22)t[22]=0;scat(t," ",80);{char y[5];scpy(y,d->date,5);scat(t,y,80);}part(m,t,28);
	scpy(base,"PROGDIR:Demos/",300);scat(base,g,300);mkdirp("PROGDIR:Demos/x");scpy(u,base,300);{static char x[300];scpy(x,u,300);scat(x,"/",300);scat(x,m,300);scat(x,"/",300);scpy(base,x,300);}mkdirp(base);drawericon(u);
	scpy(it->dir,base,200);it->dir[slen(it->dir)-1]=0;drawericon(it->dir);
	for(n=q=d->dl;*q&&*q!='?'&&*q!='#';q++)if(*q=='/'&&q[1])n=q+1;{int o=0;for(;*n&&*n!='?'&&*n!='#'&&*n!='/'&&o<98;n++){int c=*n;if(c=='%'&&n[1]&&n[2]){char h[3];h[0]=n[1];h[1]=n[2];h[2]=0;c=hexn(h);n+=2;}t[o++]=c;}t[o]=0;}{char z[100];part(z,t,90);scpy(t,z,100);}
	best[0]=0;bestv=0;nfile=nexe=needcpu=0;startup[0]=0;scpy(want,d->title,80);it->exe[0]=0;
	r=unarc((u8*)b,len,base,put);if(r<0){char e[256];scpy(e,err,256);put(t,(u8*)b,len);unmem(b);scpy(err,"Saved, but not unpacked: ",256);scat(err,e,256);it->kind=K_FILE;r=-1;}
	else{int disk=0;if(r==0){if(!put(t,(u8*)b,len)){unmem(b);return 0;}choose();disk=seq(b,"DMS!",4)||len==901120||shas(t,".adf")||shas(t,".adz");}
		else{choose();disk=1;}
		it->kind=best[0]?bestk|needcpu<<4:disk?K_DISK:K_FILE;scpy(it->exe,best,120);unmem(b);}
	{static char f[4000];char p[260];f[0]=0;line(f,"",d->title,4000);line(f,"by ",d->group,4000);scat(f,"\n",4000);line(f,"Type:      ",d->type,4000);line(f,"Platform:  ",d->plat,4000);line(f,"Released:  ",d->date,4000);for(i=0;i<d->np;i++)line(f,"Party:     ",d->party[i],4000);
		if(d->nc)scat(f,"\nCredits\n",4000);for(i=0;i<d->nc;i++){scat(f,"  ",4000);scat(f,d->cr[i].name,4000);scat(f," - ",4000);line(f,"",d->cr[i].role,4000);}scat(f,"\n",4000);line(f,"Download:  ",d->dl,4000);line(f,"Video:     ",d->tube,4000);scat(f,"Pouet:     https://www.pouet.net/prod.php?which=",4000);scatn(f,d->id,4000);scat(f,"\n",4000);
		scpy(p,base,260);scat(p,"DemoScout.txt",260);savefile(p,f,slen(f));
		cpath(p,d->id,".pic");{s32 l;char*s=loadfile(p,&l);if(s){scpy(p,base,260);scat(p,(u8)s[0]==0x89?"Screenshot.png":(u8)s[0]==0xff?"Screenshot.jpg":s[0]=='G'?"Screenshot.gif":"Screenshot.bmp",260);savefile(p,s,l);unmem(s);}}}
	scpy(it->date,d->date,14);scpy(it->shot,d->shot,120);{struct Item*l=getlist(INDEX),**q=&l,*o;while(*q){if((*q)->id==d->id){o=*q;*q=o->next;o->next=0;freeitems(o);}else q=&(*q)->next;}it->id=d->id;it->next=l;putlist(INDEX,it);it->next=0;freeitems(l);}
	return r<0?0:1;}
void putlist(const char*path,struct Item*l){struct Item*i;int m=64;char*b,*e;for(i=l;i;i=i->next)m+=800;if(!(b=mem(m)))return;b[0]=0;e=b;for(i=l;i;i=i->next){e[0]=0;scatn(e,i->id,800);tabf(e,"",800);tabf(e,i->title,800);tabf(e,i->group,800);tabf(e,i->type,800);tabf(e,i->plat,800);tabf(e,i->date,800);tabf(e,i->shot,800);tabf(e,i->dir,800);tabf(e,i->exe,800);scatn(e,i->kind,800);scat(e,"\n",800);e+=slen(e);}savefile(path,b,e-b);unmem(b);}
struct Item*getlist(const char*path){struct Item*l=0;s32 len;char*b=loadfile(path,&len),*q;if(!b)return 0;
	for(q=b;*q;){static struct Item it;char*f[10];int n=0;u32 k;for(k=0;k<sizeof it;k++)((char*)&it)[k]=0;f[n++]=q;while(*q&&*q!='\n'){if(*q=='\t'&&n<10){*q=0;f[n++]=q+1;}q++;}if(*q)*q++=0;
		if(n==10){it.id=num(f[0]);scpy(it.title,f[1],80);scpy(it.group,f[2],80);scpy(it.type,f[3],40);scpy(it.plat,f[4],40);scpy(it.date,f[5],14);scpy(it.shot,f[6],120);scpy(it.dir,f[7],200);scpy(it.exe,f[8],120);it.kind=num(f[9]);add(&l,&it,0);}}
	unmem(b);return l;}
