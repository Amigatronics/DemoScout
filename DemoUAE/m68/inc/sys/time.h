#ifndef _STIME_H
#define _STIME_H
struct timeval{long tv_sec,tv_usec;};int gettimeofday(struct timeval*,void*);
#endif
