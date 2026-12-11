#include <winsock2.h>
#include <windows.h>
#define GAP_MSVC_TIMEVAL_DEF 1
#include <io.h>
#include <process.h>
#include <direct.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <stdarg.h>
#include <time.h>
#include "unistd.h"
#include "sys/time.h"
#include "sys/resource.h"
#include "sys/wait.h"
#include "sys/mman.h"
#include "sys/ioctl.h"
#include "termios.h"
#include "dirent.h"
#include "dlfcn.h"
#include "pty.h"
#include "spawn.h"
#include "sys/utsname.h"

int read(int fd, void *buf, unsigned int n) { return _read(fd, buf, n); }
int write(int fd, const void *buf, unsigned int n) { return _write(fd, buf, n); }
int close(int fd) { return _close(fd); }
long lseek(int fd, long off, int whence) { return _lseek(fd, off, whence); }
int unlink(const char *p) { return _unlink(p); }
int rmdir(const char *p) { return _rmdir(p); }
char *getcwd(char *buf, int n) { return _getcwd(buf, n); }
int chdir(const char *p) { return _chdir(p); }
int access(const char *p, int m)
{
    // [local native-Windows port] MSVC's _access() does not accept X_OK (1);
    // passing it triggers the invalid-parameter handler (fastfail 0xC0000409).
    // Windows has no execute permission bit, so drop X_OK and check existence.
    if (m & 1) {
        m &= ~1;
        if (m == 0)
            m = 0; // F_OK
    }
    return _access(p, m);
}
int isatty(int fd) { return _isatty(fd); }
int dup(int fd) { return _dup(fd); }
int dup2(int a, int b) { return _dup2(a, b); }
int fileno(FILE *f) { return _fileno(f); }
int getpid(void) { return _getpid(); }
unsigned int sleep(unsigned int s) { Sleep(s * 1000); return 0; }
int usleep(unsigned int us) { Sleep((us + 999) / 1000); return 0; }
int pipe(int *fds) { return _pipe(fds, 4096, _O_BINARY); }
long sysconf(int name) {
    if (name == _SC_PAGESIZE) { SYSTEM_INFO si; GetSystemInfo(&si); return (long)si.dwPageSize; }
    if (name == _SC_NPROCESSORS_ONLN) { SYSTEM_INFO si; GetSystemInfo(&si); return (long)si.dwNumberOfProcessors; }
    if (name == _SC_PHYS_PAGES) return 1024L * 1024L * 1024L;
    return -1;
}
static char *gap_sbrk_base = NULL;
static SIZE_T gap_sbrk_used = 0;
static SIZE_T gap_sbrk_reserved = 0;

void *sbrk(long inc)
{
    if (!gap_sbrk_base) {
        gap_sbrk_reserved = (SIZE_T)4 * 1024 * 1024 * 1024;
        gap_sbrk_base = (char *)VirtualAlloc(NULL, gap_sbrk_reserved,
                                             MEM_RESERVE, PAGE_NOACCESS);
        if (!gap_sbrk_base) return (void *)-1;
    }
    if (inc <= 0) return (void *)(gap_sbrk_base + gap_sbrk_used);
    if ((SIZE_T)inc > gap_sbrk_reserved - gap_sbrk_used) return (void *)-1;
    {
        char *addr = gap_sbrk_base + gap_sbrk_used;
        SIZE_T commit = ((SIZE_T)inc + 65535u) & ~(SIZE_T)65535u;
        if (!VirtualAlloc(addr, commit, MEM_COMMIT, PAGE_READWRITE))
            return (void *)-1;
        gap_sbrk_used += (SIZE_T)inc;
        return addr;
    }
}
pid_t fork(void) { return -1; }
int getuid(void) { return 0; }
int geteuid(void) { return 0; }
int fsync(int fd) { return _commit(fd); }
int ftruncate(int fd, long len) { return _chsize(fd, len); }
long pread(int fd, void *buf, unsigned long n, long off) {
    long old = _lseek(fd, 0, SEEK_CUR);
    long r;
    if (_lseek(fd, off, SEEK_SET) != off) return -1;
    r = _read(fd, buf, (unsigned int)n);
    _lseek(fd, old, SEEK_SET);
    return r;
}
long pwrite(int fd, const void *buf, unsigned long n, long off) {
    long old = _lseek(fd, 0, SEEK_CUR);
    long r;
    if (_lseek(fd, off, SEEK_SET) != off) return -1;
    r = _write(fd, buf, (unsigned int)n);
    _lseek(fd, old, SEEK_SET);
    return r;
}
int readlink(const char *p, char *b, size_t n) { (void)p; (void)b; (void)n; return -1; }
int symlink(const char *a, const char *b) { (void)a; (void)b; return -1; }
int link(const char *a, const char *b) { (void)a; (void)b; return -1; }
int putenv_s(const char *a, const char *b) { return _putenv_s(a, b); }

int gettimeofday(struct timeval *tv, void *tz) {
    (void)tz;
    if (tv) { LARGE_INTEGER f, c; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&c); tv->tv_sec = (long)(c.QuadPart / f.QuadPart); tv->tv_usec = (long)((c.QuadPart % f.QuadPart) * 1000000 / f.QuadPart); }
    return 0;
}
int setitimer(int which, const struct itimerval *n, struct itimerval *o) { (void)which; (void)n; (void)o; return -1; }
int getrusage(int who, struct rusage *usage) { (void)who; if (usage) memset(usage, 0, sizeof(*usage)); return 0; }
pid_t waitpid(pid_t p, int *st, int opt) { (void)p; (void)st; (void)opt; return -1; }
void *mmap(void *addr, size_t length, int prot, int flags, int fd, long offset) {
    (void)addr; (void)prot; (void)fd; (void)offset;
    if (flags & MAP_ANONYMOUS) {
        void *p = VirtualAlloc(NULL, length, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        return p ? p : MAP_FAILED;
    }
    return MAP_FAILED;
}
int munmap(void *addr, size_t length) { (void)length; return VirtualFree(addr, 0, MEM_RELEASE) ? 0 : -1; }
int madvise(void *addr, size_t length, int advice) { (void)addr; (void)length; (void)advice; return 0; }
int msync(void *addr, size_t length, int flags) { (void)addr; (void)length; (void)flags; return 0; }
int ioctl(int fd, unsigned long req, ...) { (void)fd; (void)req; return -1; }
int tcgetattr(int fd, struct termios *t) { (void)fd; if (t) memset(t, 0, sizeof(*t)); return 0; }
int tcsetattr(int fd, int a, const struct termios *t) { (void)fd; (void)a; (void)t; return 0; }
int cfgetispeed(const struct termios *t) { (void)t; return 0; }
int cfsetispeed(struct termios *t, speed_t s) { (void)t; (void)s; return 0; }
int cfgetospeed(const struct termios *t) { (void)t; return 0; }
int cfsetospeed(struct termios *t, speed_t s) { (void)t; (void)s; return 0; }

struct gap_shim_DIR {
    HANDLE h;
    WIN32_FIND_DATAA data;
    int first;
    struct dirent ent;
};

DIR *opendir(const char *name) {
    DIR *d;
    char pattern[4096];
    size_t n = strlen(name);
    if (n + 3 >= sizeof(pattern)) return NULL;
    strcpy(pattern, name);
    if (n && (name[n-1] == '/' || name[n-1] == '\\')) pattern[n-1] = 0;
    strcat(pattern, "\\*");
    d = (DIR *)calloc(1, sizeof(DIR));
    if (!d) return NULL;
    d->h = FindFirstFileA(pattern, &d->data);
    if (d->h == INVALID_HANDLE_VALUE) { free(d); return NULL; }
    d->first = 1;
    return d;
}
struct dirent *readdir(DIR *d) {
    if (!d) return NULL;
    if (d->first) d->first = 0;
    else if (!FindNextFileA(d->h, &d->data)) return NULL;
    strncpy(d->ent.d_name, d->data.cFileName, sizeof(d->ent.d_name) - 1);
    d->ent.d_name[sizeof(d->ent.d_name) - 1] = 0;
    d->ent.d_type = (d->data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? DT_DIR : DT_REG;
    return &d->ent;
}
int closedir(DIR *d) { if (d) { if (d->h != INVALID_HANDLE_VALUE) FindClose(d->h); free(d); } return 0; }
int dirfd(DIR *d) { (void)d; return -1; }
void rewinddir(DIR *d) { (void)d; }

void *dlopen(const char *filename, int flags) { (void)flags; return (void *)LoadLibraryA(filename); }
void *dlsym(void *handle, const char *symbol) { return (void *)(uintptr_t)GetProcAddress((HMODULE)handle, symbol); }
int dlclose(void *handle) { return FreeLibrary((HMODULE)handle) ? 0 : -1; }
char *dlerror(void) { return (char *)0; }

int openpty(int *a, int *b, char *n, const void *t, const struct winsize *w) { (void)a; (void)b; (void)n; (void)t; (void)w; return -1; }
int forkpty(int *a, char *n, const void *t, const struct winsize *w) { (void)a; (void)n; (void)t; (void)w; return -1; }

int posix_spawn(pid_t *pid, const char *path, const void *fa, const void *attr, char *const argv[], char *const envp[]) {
    (void)pid; (void)path; (void)fa; (void)attr; (void)argv; (void)envp; return -1;
}
int posix_spawn_file_actions_init(void *a) { (void)a; return 0; }
int posix_spawn_file_actions_destroy(void *a) { (void)a; return 0; }
int posix_spawn_file_actions_addchdir_np(void *a, const char *p) { (void)a; (void)p; return 0; }
int posix_spawn_file_actions_addopen(void *a, int fd, const char *p, int of, unsigned short m) { (void)a; (void)fd; (void)p; (void)of; (void)m; return 0; }
int posix_spawn_file_actions_adddup2(void *a, int fd, int n) { (void)a; (void)fd; (void)n; return 0; }
int posix_spawn_file_actions_addclose(void *a, int fd) { (void)a; (void)fd; return 0; }

int poll(void *fds, unsigned long n, int timeout) { (void)fds; (void)n; (void)timeout; return -1; }

int uname(struct utsname *b) {
    if (!b) return -1;
    strncpy(b->sysname, "Windows", sizeof(b->sysname) - 1);
    strncpy(b->nodename, "localhost", sizeof(b->nodename) - 1);
    strncpy(b->release, "10", sizeof(b->release) - 1);
    strncpy(b->version, "native-msvc", sizeof(b->version) - 1);
    strncpy(b->machine, "x86_64", sizeof(b->machine) - 1);
    return 0;
}

int mkstemp(char *tmpl) {
    char *p = _mktemp(tmpl);
    if (!p) return -1;
    return _open(p, _O_CREAT | _O_RDWR | _O_BINARY, _S_IREAD | _S_IWRITE);
}
char *mkdtemp(char *tmpl) {
    if (!_mktemp(tmpl)) return NULL;
    if (_mkdir(tmpl) != 0) return NULL;
    return tmpl;
}

FILE *popen(const char *cmd, const char *mode) { return _popen(cmd, mode); }
int pclose(FILE *f) { return _pclose(f); }

int kill(int pid, int sig) { (void)pid; (void)sig; return -1; }
char *realpath(const char *path, char *resolved) { return _fullpath(resolved, path, 4096); }

int fcntl(int fd, int cmd, ...) { (void)fd; (void)cmd; return 0; }

char *ttyname(int fd) { (void)fd; return (char *)0; }

