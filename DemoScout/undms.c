/* Descompresor de DMS (xDMS 1.3, dominio publico) sobre memoria, para grabar en un disquete de verdad los discos que vienen asi. */
#include "core.h"
struct zfile{u8*d;u32 n,p;};
#define INLINE static
typedef unsigned long size_t_;
#define size_t size_t_
#define time_t long
#define text dms_text
#define ULONG unsigned long
static u32 zfile_fread(void*b,u32 s,u32 n,struct zfile*f){n*=s;if(n>f->n-f->p)n=f->n-f->p;copy(b,f->d+f->p,n);f->p+=n;return n;}
static u32 zfile_fwrite(const void*b,u32 s,u32 n,struct zfile*f){n*=s;if(n>f->n-f->p)return 0;copy(f->d+f->p,b,n);f->p+=n;return n;}
#define NULL ((void*)0)
#define calloc(a,b) memz((a)*(b))
#define free unmem
static void*mcp(void*d,const void*s,unsigned long n){copy(d,s,n);return d;}
#define memcpy mcp
#define copy dms_copy
#define write_log(...) ((void)0)
#include "dms/crc_csum.c"
#include "dms/getbits.c"
#include "dms/maketbl.c"
#include "dms/tables.c"
#include "dms/u_init.c"
#include "dms/u_rle.c"
#include "dms/u_quick.c"
#include "dms/u_medium.c"
#include "dms/u_deep.c"
#include "dms/u_heavy.c"
#include "dms/pfile.c"
int undms(u8*in,u32 n,u8*out,u32 max){struct zfile a={in,n,0},b={out,max,0};return DMS_Process_File(&a,&b,CMD_UNPACK,OPT_QUIET,0,0)==NO_PROBLEM?(int)b.p:-1;}
