#ifndef _UNISTD_H
#define _UNISTD_H
#define _SC_CLK_TCK 1
static __inline long sysconf(int name) { (void)name; return 100; }
#endif
