/* Mini biblioteca de C para el emulador de DemoScout en AmigaOS 3.x: memoria en un pool y archivos de solo lectura enteros en memoria. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
int errno;FILE*stdout,*stderr,*stdin;
extern void*os_alloc(unsigned long);extern void os_free(void*,unsigned long);extern char*os_load(const char*,long*);extern void os_time(struct timeval*);extern void os_exit(int);extern void os_copy(const void*,void*,unsigned long);
void*malloc(size_t n){unsigned long*p;n=(n+11)&~7;p=os_alloc(n);if(!p)return 0;p[0]=n;return p+1;}
void free(void*v){if(v){unsigned long*p=(unsigned long*)v-1;os_free(p,p[0]);}}
void*calloc(size_t a,size_t b){void*p=malloc(a*b);if(p)memset(p,0,a*b);return p;}
void*realloc(void*v,size_t n){void*p=malloc(n);if(p&&v){unsigned long o=((unsigned long*)v)[-1]-4;memcpy(p,v,o<n?o:n);free(v);}return p;}
void*memcpy(void*d,const void*s,size_t n){if(n>=64)os_copy(s,d,n);else{char*a=d;const char*b=s;while(n>=4&&1){*(long*)a=*(const long*)b;a+=4;b+=4;n-=4;}while(n--)*a++=*b++;}return d;}
void*memmove(void*d,const void*s,size_t n){char*a=d;const char*b=s;if(a<b){while(n--)*a++=*b++;}else while(n--)a[n]=b[n];return d;}
void*memset(void*d,int c,size_t n){char*a=d;unsigned long v=(c&255)*0x01010101ul;while(n&&((long)a&3)){*a++=c;n--;}while(n>=16){((long*)a)[0]=v;((long*)a)[1]=v;((long*)a)[2]=v;((long*)a)[3]=v;a+=16;n-=16;}while(n--)*a++=c;return d;}
int memcmp(const void*x,const void*y,size_t n){const unsigned char*a=x,*b=y;while(n>=4&&*(long*)a==*(long*)b){a+=4;b+=4;n-=4;}while(n--){if(*a!=*b)return *a-*b;a++;b++;}return 0;}
size_t strlen(const char*s){const char*p=s;while(*p)p++;return p-s;}char*strcpy(char*d,const char*s){char*r=d;while((*d++=*s++));return r;}
char*strncpy(char*d,const char*s,size_t n){char*r=d;while(n&&*s){*d++=*s++;n--;}while(n--)*d++=0;return r;}char*strcat(char*d,const char*s){strcpy(d+strlen(d),s);return d;}
int strncmp(const char*a,const char*b,size_t n){while(n--){if(*a!=*b)return(unsigned char)*a-(unsigned char)*b;if(!*a)return 0;a++;b++;}return 0;}int strcmp(const char*a,const char*b){return strncmp(a,b,~0ul);}
int strncasecmp(const char*a,const char*b,size_t n){while(n--){int x=tolower(*a),y=tolower(*b);if(x!=y)return x-y;if(!x)return 0;a++;b++;}return 0;}int strcasecmp(const char*a,const char*b){return strncasecmp(a,b,~0ul);}
char*strchr(const char*s,int c){for(;;s++){if(*s==(char)c)return(char*)s;if(!*s)return 0;}}char*strrchr(const char*s,int c){char*r=0;for(;;s++){if(*s==(char)c)r=(char*)s;if(!*s)return r;}}
char*strstr(const char*h,const char*n){size_t l=strlen(n);for(;*h;h++)if(!strncmp(h,n,l))return(char*)h;return l?0:(char*)h;}char*strdup(const char*s){char*p=malloc(strlen(s)+1);if(p)strcpy(p,s);return p;}
size_t strspn(const char*s,const char*a){size_t n=0;while(s[n]&&strchr(a,s[n]))n++;return n;}size_t strcspn(const char*s,const char*a){size_t n=0;while(s[n]&&!strchr(a,s[n]))n++;return n;}
int isdigit(int c){return c>='0'&&c<='9';}int isspace(int c){return c==' '||(c>=9&&c<=13);}int isupper(int c){return c>='A'&&c<='Z';}int islower(int c){return c>='a'&&c<='z';}int isalpha(int c){return isupper(c)||islower(c);}int isalnum(int c){return isalpha(c)||isdigit(c);}int toupper(int c){return islower(c)?c-32:c;}int tolower(int c){return isupper(c)?c+32:c;}int isprint(int c){return c>=32;}int isxdigit(int c){return isdigit(c)||(tolower(c)>='a'&&tolower(c)<='f');}
unsigned long strtoul(const char*s,char**e,int b){unsigned long v=0;int n=0,d;while(isspace(*s))s++;if(*s=='-'){n=1;s++;}else if(*s=='+')s++;if((b==0||b==16)&&*s=='0'&&tolower(s[1])=='x'){s+=2;b=16;}else if(!b)b=*s=='0'?8:10;for(;;s++){d=isdigit(*s)?*s-'0':isalpha(*s)?tolower(*s)-'a'+10:99;if(d>=b)break;v=v*b+d;}if(e)*e=(char*)s;return n?-v:v;}
long strtol(const char*s,char**e,int b){return strtoul(s,e,b);}long atol(const char*s){return strtoul(s,0,10);}int atoi(const char*s){return strtoul(s,0,10);}
int abs(int a){return a<0?-a:a;}static unsigned long seed=1;int rand(void){seed=seed*1103515245ul+12345;return seed>>16&32767;}void srand(unsigned s){seed=s;}char*getenv(const char*n){return 0;}void exit(int r){os_exit(r);for(;;);}void abort(void){os_exit(20);for(;;);}
int vsnprintf(char*o,size_t m,const char*f,va_list a){size_t n=0;
#define P(c) do{if(n+1<m)o[n]=(c);n++;}while(0)
 for(;*f;f++){char t[16];const char*s;int w=0,z=0,l=0,p=-1,k;unsigned long v;if(*f!='%'){P(*f);continue;}f++;for(;;f++){if(*f=='-')l=1;else if(*f=='0')z=1;else if(*f=='+'||*f==' '||*f=='#');else break;}
  if(*f=='*'){w=va_arg(a,int);f++;}while(isdigit(*f))w=w*10+*f++-'0';if(*f=='.'){f++;p=0;if(*f=='*'){p=va_arg(a,int);f++;}while(isdigit(*f))p=p*10+*f++-'0';}while(*f=='l'||*f=='h'||*f=='z')f++;
  if(*f=='%'){P('%');continue;}if(!*f)break;
  if(*f=='s'){s=va_arg(a,char*);if(!s)s="(null)";k=0;while(s[k]&&(p<0||k<p))k++;}else if(*f=='c'){t[0]=va_arg(a,int);s=t;k=1;}
  else{int ng=0,b=*f=='x'||*f=='X'||*f=='p'?16:*f=='o'?8:10;char*q=t+15;v=va_arg(a,unsigned long);if((*f=='d'||*f=='i')&&(long)v<0){ng=1;v=-v;}*q=0;do{int d=v%b;*--q=d<10?'0'+d:(*f=='x'?'a':'A')+d-10;v/=b;}while(v);if(ng&&z){P('-');w--;ng=0;}if(ng)*--q='-';s=q;k=t+15-q;}
  if(!l)while(w>k){P(z&&*f!='s'?'0':' ');w--;}{int i;for(i=0;i<k;i++)P(s[i]);}while(w>k){P(' ');w--;}}
 if(m)o[n<m?n:m-1]=0;return n;}
int vsprintf(char*o,const char*f,va_list a){return vsnprintf(o,65535,f,a);}int sprintf(char*o,const char*f,...){int r;va_list a;va_start(a,f);r=vsnprintf(o,65535,f,a);va_end(a);return r;}int fprintf(FILE*x,const char*f,...){return 0;}int printf(const char*f,...){return 0;}
FILE*fopen(const char*n,const char*m){FILE*f;long l;char*b;if(m[0]!='r'||strchr(m,'+')||!n[0])return 0;b=os_load(n,&l);if(!b)return 0;f=calloc(1,sizeof*f);if(!f){free(b);return 0;}f->b=(unsigned char*)b;f->size=l;return f;}
int fclose(FILE*f){if(f){free(f->b);free(f);}return 0;}size_t fread(void*d,size_t s,size_t c,FILE*f){size_t n=s*c;if(!f||!s)return 0;if(f->pos+(long)n>f->size){n=f->size-f->pos;f->eof=1;}memcpy(d,f->b+f->pos,n);f->pos+=n;return n/s;}
size_t fwrite(const void*d,size_t s,size_t c,FILE*f){return 0;}int fseek(FILE*f,long o,int w){long p=w==SEEK_SET?o:w==SEEK_CUR?f->pos+o:f->size+o;f->eof=0;if(p<0)return -1;f->pos=p>f->size?f->size:p;return 0;}long ftell(FILE*f){return f->pos;}
char*fgets(char*o,int n,FILE*f){int i=0;while(i<n-1&&f->pos<f->size){char c=f->b[f->pos++];o[i++]=c;if(c=='\n')break;}o[i]=0;return i?o:0;}int feof(FILE*f){return f->eof;}
int unlink(const char*n){return -1;}int rename(const char*a,const char*b){return -1;}int stat(const char*n,struct stat*s){return -1;}
int gettimeofday(struct timeval*t,void*z){os_time(t);return 0;}time_t time(time_t*t){struct timeval v;os_time(&v);if(t)*t=v.tv_sec;return v.tv_sec;}struct tm*localtime(const time_t*t){static struct tm m;unsigned long s=*t%86400;m.tm_hour=s/3600;m.tm_min=s/60%60;m.tm_sec=s%60;m.tm_mday=1;m.tm_year=126;return&m;}
size_t strftime(char*o,size_t n,const char*f,const struct tm*t){o[0]=0;return 0;}char*ctime(const time_t*t){return "";}int usleep(unsigned u){return 0;}
/* aritmetica de 64 bits que gcc pide */
typedef unsigned long long U;typedef long long S;typedef union{U v;struct{unsigned long h,l;}s;}W;
U __ashldi3(U a,int n){W w,r;w.v=a;n&=63;if(n>=32){r.s.h=w.s.l<<(n-32);r.s.l=0;}else if(n){r.s.h=w.s.h<<n|w.s.l>>(32-n);r.s.l=w.s.l<<n;}else return a;return r.v;}
U __lshrdi3(U a,int n){W w,r;w.v=a;n&=63;if(n>=32){r.s.l=w.s.h>>(n-32);r.s.h=0;}else if(n){r.s.l=w.s.l>>n|w.s.h<<(32-n);r.s.h=w.s.h>>n;}else return a;return r.v;}
S __ashrdi3(S a,int n){W w,r;w.v=a;n&=63;if(n>=32){r.s.l=(long)w.s.h>>(n-32);r.s.h=(long)w.s.h>>31;}else if(n){r.s.l=w.s.l>>n|w.s.h<<(32-n);r.s.h=(long)w.s.h>>n;}else return a;return r.v;}
U __udivmoddi4(U n,U d,U*r){U q=0,m=0;int i;W w;w.v=n;for(i=0;i<64;i++){W x;x.v=m;x.s.h=x.s.h<<1|x.s.l>>31;x.s.l=x.s.l<<1|w.s.h>>31;m=x.v;w.s.h=w.s.h<<1|w.s.l>>31;w.s.l<<=1;if(m>=d){m-=d;w.s.l|=1;}}if(r)*r=m;return w.v;}
U __udivdi3(U a,U b){return __udivmoddi4(a,b,0);}U __umoddi3(U a,U b){U r;__udivmoddi4(a,b,&r);return r;}S __divdi3(S a,S b){int n=0;U q;if(a<0){a=-a;n^=1;}if(b<0){b=-b;n^=1;}q=__udivmoddi4(a,b,0);return n?-(S)q:q;}S __moddi3(S a,S b){int n=0;U r;if(a<0){a=-a;n=1;}if(b<0)b=-b;__udivmoddi4(a,b,&r);return n?-(S)r:r;}
