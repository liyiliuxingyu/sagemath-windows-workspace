#ifndef _SYS_TIME_H
#define _SYS_TIME_H
#include <time.h>
struct timeval { long tv_sec; long tv_usec; };
static __inline int gettimeofday(struct timeval *tv, void *tz)
{
    (void)tz;
    if (tv) { tv->tv_sec = (long)time(0); tv->tv_usec = 0; }
    return 0;
}
#endif
