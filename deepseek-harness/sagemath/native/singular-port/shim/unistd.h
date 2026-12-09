/* [MSVC port] minimal unistd.h shim */
#pragma once
#include <stdlib.h>
#include <process.h>
#include <io.h>
#ifndef _SC_PAGE_SIZE
#define _SC_PAGE_SIZE 30
#define _SC_PAGESIZE 30
#endif
#ifdef __cplusplus
extern "C" {
#endif
static __inline long sysconf(int name) { (void)name; return 4096; }
#define getpid _getpid
#define isatty _isatty
#ifdef __cplusplus
}
#endif
