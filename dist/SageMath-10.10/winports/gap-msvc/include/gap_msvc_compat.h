#pragma once
#pragma once
#ifndef __attribute__
#define __attribute__(x)
#endif
#ifndef __builtin_expect
#define __builtin_expect(expr, val) (expr)
#endif
#ifndef __builtin_unreachable
#define __builtin_unreachable() __assume(0)
#endif
#ifndef __ORDER_LITTLE_ENDIAN__
#define __ORDER_LITTLE_ENDIAN__ 1234
#endif
#ifndef __ORDER_BIG_ENDIAN__
#define __ORDER_BIG_ENDIAN__ 4321
#endif
#ifndef __BYTE_ORDER__
#define __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__
#endif

#include <math.h>
static __inline double gap_shim_exp10(double x) { return pow(10.0, x); }
#define exp10 gap_shim_exp10
/* [local native-Windows port] Use the MSVC CRT setjmp/longjmp pair.
   Do not override them: MSVC setjmp.h maps setjmp to _setjmp and
   longjmp is the matching UCRT function. */

#ifndef SIGKILL
#define SIGKILL 9
#endif
#ifndef SIGTERM
#define SIGTERM 15
#endif
#ifndef SIGHUP
#define SIGHUP 1
#endif
#ifndef SIGQUIT
#define SIGQUIT 3
#endif
#ifndef SIGPIPE
#define SIGPIPE 13
#endif
#ifndef SIGALRM
#define SIGALRM 14
#endif
#ifndef SIGBUS
#define SIGBUS 7
#endif
#ifndef SIGCHLD
#define SIGCHLD 17
#endif
#ifndef SIGCONT
#define SIGCONT 18
#endif
#ifndef SIGSTOP
#define SIGSTOP 19
#endif


#ifndef GAP_MSVC_SIGACTION
#define GAP_MSVC_SIGACTION 1
struct sigaction {
    void (*sa_handler)(int);
    unsigned int sa_mask;
    int sa_flags;
};
typedef unsigned int sigset_t;
static __inline int sigemptyset(sigset_t *s) { if (s) *s = 0; return 0; }
static __inline int sigfillset(sigset_t *s) { if (s) *s = ~0u; return 0; }
static __inline int sigaddset(sigset_t *s, int sig) { (void)s; (void)sig; return 0; }
static __inline int sigdelset(sigset_t *s, int sig) { (void)s; (void)sig; return 0; }
static __inline int sigaction(int sig, const struct sigaction *act, struct sigaction *old) { (void)sig; (void)act; (void)old; return 0; }
static __inline int sigprocmask(int how, const sigset_t *set, sigset_t *old) { (void)how; (void)set; (void)old; return 0; }
#define SA_RESTART 0x10000000
#define SA_NOCLDSTOP 1
#endif

#ifndef GAP_DISABLE_SUBPROCESS_CODE
#define GAP_DISABLE_SUBPROCESS_CODE 1
#endif

#ifndef S_ISDIR
#define S_ISDIR(m) (((m) & _S_IFMT) == _S_IFDIR)
#define S_ISREG(m) (((m) & _S_IFMT) == _S_IFREG)
#define S_ISLNK(m) 0
#define S_ISCHR(m) (((m) & _S_IFMT) == _S_IFCHR)
#define S_ISBLK(m) 0
#define S_ISFIFO(m) 0
#define S_ISSOCK(m) 0
#endif

#ifndef __clang__
#include <intrin.h>
#define __builtin_clz(x) ((int)(sizeof(unsigned int) * 8 - 1 - _lzcnt_u32((unsigned int)(x))))
#define __builtin_clzl(x) ((int)(sizeof(unsigned long) * 8 - 1 - _lzcnt_u64((unsigned long long)(x))))
#define __builtin_clzll(x) ((int)(sizeof(unsigned long long) * 8 - 1 - _lzcnt_u64((unsigned long long)(x))))
#endif

#define strtok_r strtok_s
