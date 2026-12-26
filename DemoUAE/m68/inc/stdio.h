#ifndef _STDIO_H
#define _STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef struct _F{long fh;int eof,err;unsigned char*b;long bp,bl,pos,size;}FILE;
#define EOF (-1)
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define L_tmpnam 32
extern FILE*stdout,*stderr,*stdin;
FILE*fopen(const char*,const char*);int fclose(FILE*);size_t fread(void*,size_t,size_t,FILE*);size_t fwrite(const void*,size_t,size_t,FILE*);int fseek(FILE*,long,int);long ftell(FILE*);char*fgets(char*,int,FILE*);int fgetc(FILE*);int getc(FILE*);int feof(FILE*);int ferror(FILE*);int fflush(FILE*);int fputs(const char*,FILE*);int fputc(int,FILE*);
int printf(const char*,...);int fprintf(FILE*,const char*,...);int sprintf(char*,const char*,...);int snprintf(char*,size_t,const char*,...);int vsnprintf(char*,size_t,const char*,va_list);int vsprintf(char*,const char*,va_list);int vfprintf(FILE*,const char*,va_list);int sscanf(const char*,const char*,...);
int remove(const char*);int rename(const char*,const char*);FILE*popen(const char*,const char*);int pclose(FILE*);char*tmpnam(char*);FILE*fdopen(int,const char*);int puts(const char*);void perror(const char*);int fileno(FILE*);
#endif
