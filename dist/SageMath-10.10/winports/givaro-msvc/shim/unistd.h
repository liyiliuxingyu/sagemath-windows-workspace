#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <process.h>
#include <direct.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
typedef long ssize_t;
#ifdef _WIN64
typedef __int64 pid_t;
#else
typedef int pid_t;
#endif
typedef unsigned short mode_t;
#ifndef _OFF_T_DEFINED
typedef long off_t;
#define _OFF_T_DEFINED
#endif
#define S_IRUSR _S_IREAD
#define S_IWUSR _S_IWRITE
#define S_IRGRP 0
#define S_IWGRP 0
#define S_IROTH 0
#define S_IWOTH 0
#define S_IXUSR 0
#define S_IXGRP 0
#define S_IXOTH 0
#define F_OK 0
#define R_OK 4
#define W_OK 2
#define X_OK 1
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

#ifdef __cplusplus
extern "C" {
#endif
int read(int, void *, unsigned int);
int write(int, const void *, unsigned int);
int close(int);
long lseek(int, long, int);
int unlink(const char *);
int rmdir(const char *);
char *getcwd(char *, int);
int chdir(const char *);
int access(const char *, int);
int isatty(int);
int dup(int);
int dup2(int, int);
int fileno(FILE *);
int getpid(void);
unsigned int sleep(unsigned int);
int usleep(unsigned int);
int pipe(int *);
long sysconf(int);
void *sbrk(long);
pid_t fork(void);
int getuid(void);
int geteuid(void);
int fsync(int);
int ftruncate(int, long);
long pread(int, void *, unsigned long, long);
long pwrite(int, const void *, unsigned long, long);
int readlink(const char *, char *, size_t);
int symlink(const char *, const char *);
int link(const char *, const char *);
int putenv_s(const char *, const char *);
int mkstemp(char *);
char *mkdtemp(char *);
FILE *popen(const char *, const char *);
int pclose(FILE *);
int kill(int, int);
int fcntl(int, int, ...);
char *realpath(const char *, char *);
char *ttyname(int);
#ifdef __cplusplus
}
#endif
#define alarm(x) 0
#define F_SETFD 2
#define F_GETFD 1
#define FD_CLOEXEC 0
#define F_SETFL 4
#define F_GETFL 3
#define O_NONBLOCK 0x4000
#define pause() 0
#define _SC_PAGESIZE 30
#define _SC_NPROCESSORS_ONLN 84
#define _SC_PHYS_PAGES 85
