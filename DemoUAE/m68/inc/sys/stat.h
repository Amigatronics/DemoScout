#ifndef _STS
#define _STS
struct stat{int st_mode;long st_size,st_mtime;};int stat(const char*,struct stat*);
#define S_ISDIR(m) 0
#define S_IRUSR 1
#define S_IWUSR 2
#endif
