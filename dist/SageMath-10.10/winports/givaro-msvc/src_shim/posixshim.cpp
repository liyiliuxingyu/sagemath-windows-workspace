/* posixshim.cpp -- minimal POSIX emulation layer for the Givaro MSVC port.
 *
 * Implements the handful of POSIX functions that Givaro's kernel actually
 * calls and that the Windows CRT does not provide:
 *   - gettimeofday()   (used by Givaro::RealTimer)
 *   - getrusage()      (used by Givaro::UserTimer)
 *   - clock_gettime()  (fallback; not normally reached because UCRT provides
 *                       timespec_get()/TIME_UTC)
 *
 * All of them are declared in the shim headers under
 *   D:\sn\winports\givaro-msvc\shim\
 * which are placed on the include path of every Givaro translation unit.
 */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <sys/time.h>
#include <sys/resource.h>
#include <time.h>
#include <errno.h>

extern "C" {

int gettimeofday(struct timeval *tv, void * /*tz*/)
{
    if (tv == 0) {
        errno = EINVAL;
        return -1;
    }
    FILETIME ft;
    GetSystemTimePreciseAsFileTime(&ft);
    ULARGE_INTEGER u;
    u.LowPart  = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    /* 100ns intervals since 1601-01-01; shift to the Unix epoch. */
    const unsigned long long EPOCH_DIFF = 116444736000000000ULL;
    unsigned long long t = u.QuadPart - EPOCH_DIFF;
    tv->tv_sec  = (long)(t / 10000000ULL);
    tv->tv_usec = (long)((t % 10000000ULL) / 10ULL);
    return 0;
}

int getrusage(int /*who*/, struct rusage *usage)
{
    if (usage == 0) {
        errno = EINVAL;
        return -1;
    }
    FILETIME creation, exit, kernel, user;
    if (!GetProcessTimes(GetCurrentProcess(), &creation, &exit, &kernel, &user)) {
        errno = EINVAL;
        return -1;
    }
    ULARGE_INTEGER uk, uu;
    uk.LowPart = kernel.dwLowDateTime;  uk.HighPart = kernel.dwHighDateTime;
    uu.LowPart = user.dwLowDateTime;    uu.HighPart = user.dwHighDateTime;
    /* 100ns intervals -> timeval (sec, usec) */
    usage->ru_utime.tv_sec  = (long)(uu.QuadPart / 10000000ULL);
    usage->ru_utime.tv_usec = (long)((uu.QuadPart % 10000000ULL) / 10ULL);
    usage->ru_stime.tv_sec  = (long)(uk.QuadPart / 10000000ULL);
    usage->ru_stime.tv_usec = (long)((uk.QuadPart % 10000000ULL) / 10ULL);
    usage->ru_maxrss = 0;
    usage->ru_ixrss = usage->ru_idrss = usage->ru_isrss = 0;
    usage->ru_minflt = usage->ru_majflt = usage->ru_nswap = 0;
    usage->ru_inblock = usage->ru_oublock = 0;
    usage->ru_msgsnd = usage->ru_msgrcv = usage->ru_nsignals = 0;
    usage->ru_nvcsw = usage->ru_nivcsw = 0;
    return 0;
}

/* Only provided when the CRT lacks it (it does not for VS2019/UCRT). */
#ifndef TIME_UTC
int clock_gettime(int /*clk_id*/, struct timespec *tp)
{
    if (tp == 0) { errno = EINVAL; return -1; }
    FILETIME ft;
    GetSystemTimePreciseAsFileTime(&ft);
    ULARGE_INTEGER u;
    u.LowPart  = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    const unsigned long long EPOCH_DIFF = 116444736000000000ULL;
    unsigned long long t = u.QuadPart - EPOCH_DIFF;
    tp->tv_sec  = (long)(t / 10000000ULL);
    tp->tv_nsec = (long)((t % 10000000ULL) * 100ULL);
    return 0;
}
#endif

} /* extern "C" */
