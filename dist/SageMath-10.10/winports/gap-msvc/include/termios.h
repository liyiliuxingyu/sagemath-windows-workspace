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
typedef int pid_t;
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

typedef unsigned char cc_t;
typedef unsigned int speed_t;
typedef unsigned int tcflag_t;
#define NCCS 32
struct termios {
    tcflag_t c_iflag, c_oflag, c_cflag, c_lflag;
    cc_t c_line;
    cc_t c_cc[NCCS];
    speed_t c_ispeed, c_ospeed;
};
#define IGNBRK 1
#define BRKINT 2
#define IGNPAR 4
#define PARMRK 8
#define INPCK 16
#define ISTRIP 32
#define INLCR 64
#define IGNCR 128
#define ICRNL 256
#define IXON 512
#define IXOFF 1024
#define ONLCR 4
#define OCRNL 8
#define ONOCR 16
#define ONLRET 32
#define IXANY 2048
#define IMAXBEL 0x2000
#define OPOST 1
#define ECHO 8
#define ECHONL 64
#define ICANON 2
#define ISIG 1
#define IEXTEN 0x8000
#define CS8 0x30
#define CREAD 0x80
#define CLOCAL 0x800
#define VINTR 0
#define VQUIT 1
#define VERASE 2
#define VKILL 3
#define VEOF 4
#define VMIN 5
#define VTIME 6
#define TCSANOW 0
#define TCSADRAIN 1
#define TCSAFLUSH 2
#ifdef __cplusplus
extern "C" {
#endif
int tcgetattr(int fd, struct termios *t);
int tcsetattr(int fd, int optional_actions, const struct termios *t);
int cfgetispeed(const struct termios *t);
int cfsetispeed(struct termios *t, speed_t speed);
int cfgetospeed(const struct termios *t);
int cfsetospeed(struct termios *t, speed_t speed);
#ifdef __cplusplus
}
#endif
