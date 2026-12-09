#ifndef _SYS_TIMES_H
#define _SYS_TIMES_H
#include <string.h>
struct tms {
    long tms_utime;
    long tms_stime;
    long tms_cutime;
    long tms_cstime;
};
static __inline long times(struct tms *buf)
{
    if (buf) memset(buf, 0, sizeof(*buf));
    return 0;
}
#endif
