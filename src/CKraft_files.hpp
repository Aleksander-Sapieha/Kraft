#pragma once

#define SYS_READ 0
#define SYS_WRITE 1
#define SYS_OPEN 2
#define SYS_CLOSE 3
#define SYS_GETDENTS64 217
#define SYS_EXIT 60
#define SYS_execve 59
#define SYS_clone 56
#define SYS_wait4 61

#define SIGCHLD 17

#define O_DIRECTORY 65536
#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 64
#define O_TRUNC 512

namespace kraft {


    typedef long isize;
    typedef unsigned long usize;

    struct LinuxDirent64 {
        unsigned long long ino;
        long long off;
        unsigned short reclen;
        unsigned char type;
        char name[];
    };

    extern "C" long kraft_syscall3(
        long number,
        long arg1,
        long arg2,
        long arg3
    );

    extern "C" long kraft_syscall5(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4,
        long arg5
    );

    extern "C" long kraft_syscall4(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4
    );

    isize kraft_file_read(int fd, void* buffer, usize size);
    isize kraft_file_write(int fd, const void* buffer, usize size);
    isize kraft_file_open(const char *path, int flags, int mode);
    isize kraft_file_close(int fd);
    isize kraft_read_directory(
        int fd,
        void* buffer,
        usize size
    );
} // namespace kraft