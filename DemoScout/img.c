#include "core.h"
static void*reall(void*p,u32 o,u32 n){void*q=mem(n);if(q&&p){copy(q,p,o<n?o:n);unmem(p);}return q;}
#define STBI_NO_STDIO
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#define STBI_NO_SIMD
#define STBI_NO_THREAD_LOCALS
#define STBI_NO_FAILURE_STRINGS
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_ONLY_GIF
#define STBI_ONLY_BMP
#define STBI_MAX_DIMENSIONS 4096
#define STBI_ASSERT(x) ((void)0)
#define STBI_MALLOC(n) mem(n)
#define STBI_FREE(p) unmem(p)
#define STBI_REALLOC(p,n) 0
#define STBI_REALLOC_SIZED(p,o,n) reall(p,o,n)
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#include "stb_image.h"
int inflate_(u8*o,s32 ol,const u8*in,s32 il){return stbi_zlib_decode_noheader_buffer((char*)o,ol,(const char*)in,il);}
u32*decode(const u8*d,s32 len,int*w,int*h){int c;u8*p=stbi_load_from_memory(d,len,w,h,&c,3);u32*o,n,i;if(!p)return 0;n=(u32)*w**h;if((o=mem(n*4)))for(i=0;i<n;i++)o[i]=p[i*3]<<16|p[i*3+1]<<8|p[i*3+2];unmem(p);return o;}
