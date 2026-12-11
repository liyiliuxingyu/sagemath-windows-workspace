
#include <windows.h>
#include <winsock2.h>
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
#define GAP_MSVC_SHIM_IMPL 1
#include "unistd.h"
#include "sys/time.h"
#include "sys/resource.h"
#include "sys/wait.h"
#include "sys/mman.h"
#include "sys/select.h"
#include "sys/ioctl.h"
#include "termios.h"
#include "dirent.h"
#include "dlfcn.h"
#include "pty.h"
#include "spawn.h"
#include "poll.h"
#include "sys/utsname.h"

int gap_shim_read(int fd, void *buf, unsigned int n) { return _read(fd, buf, n); }
int gap_shim_write(int fd, const void *buf, unsigned int n) { return _write(fd, buf, n); }
int gap_shim_close(int fd) { return _close(fd); }
long gap_shim_lseek(int fd, long off, int whence) { return _lseek(fd, off, whence); }
int gap_shim_unlink(const char *p) { return _unlink(p); }
int gap_shim_rmdir(const char *p) { return _rmdir(p); }
char *gap_shim_getcwd(char *buf, int n) { return _getcwd(buf, n); }
int gap_shim_chdir(const char *p) { return _chdir(p); }
int gap_shim_access(const char *p, int m) { return _access(p, m); }
int gap_shim_isatty(int fd) { return _isatty(fd); }
int gap_shim_dup(int fd) { return _dup(fd); }
int gap_shim_dup2(int a, int b) { return _dup2(a, b); }
int gap_shim_fileno(FILE *f) { return _fileno(f); }
int gap_shim_getpid(void) { return _getpid(); }
unsigned int gap_shim_sleep(unsigned int s) { Sleep(s * 1000); return 0; }
int gap_shim_usleep(unsigned int us) { Sleep((us + 999) / 1000); return 0; }
int gap_shim_pipe(int *fds) { return _pipe(fds, 4096, _O_BINARY); }
long gap_shim_sysconf(int name) {
    if (name == _SC_PAGESIZE) { SYSTEM_INFO si; GetSystemInfo(&si); return (long)si.dwPageSize; }
    if (name == _SC_NPROCESSORS_ONLN) { SYSTEM_INFO si; GetSystemInfo(&si); return (long)si.dwNumberOfProcessors; }
    if (name == _SC_PHYS_PAGES) return 1024L * 1024L * 1024L;
    return -1;
}
void *gap_shim_sbrk(long inc) { (void)inc; return (void *)-1; }
pid_t gap_shim_fork(void) { return -1; }
int gap_shim_execv(const char *p, char *const a[]) { (void)p; (void)a; return -1; }
int gap_shim_execvp(const char *p, char *const a[]) { (void)p; (void)a; return -1; }
int gap_shim_getuid(void) { return 0; }
int gap_shim_geteuid(void) { return 0; }
int gap_shim_gethostname(char *name, size_t len) { const char *h = "localhost"; if (len) { strncpy(name, h, len - 1); name[len - 1] = 0; } return 0; }
int gap_shim_fsync(int fd) { return _commit(fd); }
int gap_shim_ftruncate(int fd, long len) { return _chsize(fd, len); }
long gap_shim_pread(int fd, void *buf, unsigned long n, long off) {
    long old = _lseek(fd, 0, SEEK_CUR);
    long r;
    if (_lseek(fd, off, SEEK_SET) != off) return -1;
    r = _read(fd, buf, (unsigned int)n);
    _lseek(fd, old, SEEK_SET);
    return r;
}
long gap_shim_pwrite(int fd, const void *buf, unsigned long n, long off) {
    long old = _lseek(fd, 0, SEEK_CUR);
    long r;
    if (_lseek(fd, off, SEEK_SET) != off) return -1;
    r = _write(fd, buf, (unsigned int)n);
    _lseek(fd, old, SEEK_SET);
    return r;
}
int gap_shim_readlink(const char *p, char *b, size_t n) { (void)p; (void)b; (void)n; return -1; }
int gap_shim_symlink(const char *a, const char *b) { (void)a; (void)b; return -1; }
int gap_shim_link(const char *a, const char *b) { (void)a; (void)b; return -1; }
int gap_shim_putenv_s(const char *a, const char *b) { return _putenv_s(a, b); }

int gap_shim_gettimeofday(struct timeval *tv, void *tz) {
    (void)tz;
    if (tv) { LARGE_INTEGER f, c; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&c); tv->tv_sec = (long)(c.QuadPart / f.QuadPart); tv->tv_usec = (long)((c.QuadPart % f.QuadPart) * 1000000 / f.QuadPart); }
    return 0;
}
int gap_shim_setitimer(int which, const struct itimerval *n, struct itimerval *o) { (void)which; (void)n; (void)o; return -1; }
int gap_shim_getrusage(int who, struct rusage *usage) { (void)who; if (usage) memset(usage, 0, sizeof(*usage)); return 0; }
pid_t gap_shim_waitpid(pid_t p, int *st, int opt) { (void)p; (void)st; (void)opt; return -1; }
void *gap_shim_mmap(void *addr, size_t length, int prot, int flags, int fd, long offset) {
    (void)addr; (void)prot; (void)fd; (void)offset;
    if (flags & MAP_ANONYMOUS) {
        void *p = VirtualAlloc(NULL, length, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        return p ? p : MAP_FAILED;
    }
    return MAP_FAILED;
}
int gap_shim_munmap(void *addr, size_t length) { (void)length; return VirtualFree(addr, 0, MEM_RELEASE) ? 0 : -1; }
int gap_shim_madvise(void *addr, size_t length, int advice) { (void)addr; (void)length; (void)advice; return 0; }
int gap_shim_msync(void *addr, size_t length, int flags) { (void)addr; (void)length; (void)flags; return 0; }
int gap_shim_select(int n, fd_set *r, fd_set *w, fd_set *e, struct timeval *t) { (void)n; (void)r; (void)w; (void)e; (void)t; return -1; }
int gap_shim_ioctl(int fd, unsigned long req, ...) { (void)fd; (void)req; return -1; }
int gap_shim_tcgetattr(int fd, struct termios *t) { (void)fd; if (t) memset(t, 0, sizeof(*t)); return 0; }
int gap_shim_tcsetattr(int fd, int a, const struct termios *t) { (void)fd; (void)a; (void)t; return 0; }
int gap_shim_cfgetispeed(const struct termios *t) { (void)t; return 0; }
int gap_shim_cfsetispeed(struct termios *t, speed_t s) { (void)t; (void)s; return 0; }
int gap_shim_cfgetospeed(const struct termios *t) { (void)t; return 0; }
int gap_shim_cfsetospeed(struct termios *t, speed_t s) { (void)t; (void)s; return 0; }

struct gap_shim_DIR {
    HANDLE h;
    WIN32_FIND_DATAA data;
    int first;
    struct dirent ent;
};

DIR *gap_shim_opendir(const char *name) {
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
struct dirent *gap_shim_readdir(DIR *d) {
    if (!d) return NULL;
    if (d->first) d->first = 0;
    else if (!FindNextFileA(d->h, &d->data)) return NULL;
    strncpy(d->ent.d_name, d->data.cFileName, sizeof(d->ent.d_name) - 1);
    d->ent.d_name[sizeof(d->ent.d_name) - 1] = 0;
    d->ent.d_type = (d->data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? DT_DIR : DT_REG;
    return &d->ent;
}
int gap_shim_closedir(DIR *d) { if (d) { if (d->h != INVALID_HANDLE_VALUE) FindClose(d->h); free(d); } return 0; }
int gap_shim_dirfd(DIR *d) { (void)d; return -1; }
void gap_shim_rewinddir(DIR *d) { (void)d; }

void *gap_shim_dlopen(const char *filename, int flags) { (void)flags; return (void *)LoadLibraryA(filename); }
void *gap_shim_dlsym(void *handle, const char *symbol) { return (void *)(uintptr_t)GetProcAddress((HMODULE)handle, symbol); }
int gap_shim_dlclose(void *handle) { return FreeLibrary((HMODULE)handle) ? 0 : -1; }
char *gap_shim_dlerror(void) { return (char *)0; }

int gap_shim_openpty(int *a, int *b, char *n, const void *t, const void *w) { (void)a; (void)b; (void)n; (void)t; (void)w; return -1; }
int gap_shim_forkpty(int *a, char *n, const void *t, const void *w) { (void)a; (void)n; (void)t; (void)w; return -1; }

int gap_shim_posix_spawn(pid_t *pid, const char *path, const void *fa, const void *attr, char *const argv[], char *const envp[]) {
    (void)pid; (void)path; (void)fa; (void)attr; (void)argv; (void)envp; return -1;
}
int gap_shim_posix_spawn_file_actions_init(void *a) { (void)a; return 0; }
int gap_shim_posix_spawn_file_actions_destroy(void *a) { (void)a; return 0; }
int gap_shim_posix_spawn_file_actions_addchdir_np(void *a, const char *p) { (void)a; (void)p; return 0; }
int gap_shim_posix_spawn_file_actions_addopen(void *a, int fd, const char *p, int of, mode_t m) { (void)a; (void)fd; (void)p; (void)of; (void)m; return 0; }
int gap_shim_posix_spawn_file_actions_adddup2(void *a, int fd, int n) { (void)a; (void)fd; (void)n; return 0; }
int gap_shim_posix_spawn_file_actions_addclose(void *a, int fd) { (void)a; (void)fd; return 0; }

int gap_shim_poll(struct pollfd *fds, unsigned long n, int timeout) { (void)fds; (void)n; (void)timeout; return -1; }

int gap_shim_uname(struct utsname *b) {
    if (!b) return -1;
    strncpy(b->sysname, "Windows", sizeof(b->sysname) - 1);
    strncpy(b->nodename, "localhost", sizeof(b->nodename) - 1);
    strncpy(b->release, "10", sizeof(b->release) - 1);
    strncpy(b->version, "native-msvc", sizeof(b->version) - 1);
    strncpy(b->machine, "x86_64", sizeof(b->machine) - 1);
    return 0;
}
