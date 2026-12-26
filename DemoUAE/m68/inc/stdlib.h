#ifndef _STDLIB_H
#define _STDLIB_H
#include <stddef.h>
#include <sys/types.h>
void*malloc(size_t);void*calloc(size_t,size_t);void*realloc(void*,size_t);void free(void*);void exit(int);int atoi(const char*);long atol(const char*);long strtol(const char*,char**,int);unsigned long strtoul(const char*,char**,int);double atof(const char*);int abs(int);long labs(long);char*getenv(const char*);int rand(void);void srand(unsigned);
#define RAND_MAX 32767
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
void qsort(void*,size_t,size_t,int(*)(const void*,const void*));int system(const char*);
#endif
