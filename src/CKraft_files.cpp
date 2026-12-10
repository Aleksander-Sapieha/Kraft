#include "CKraft_files.hpp"

long kraft::kraft_syscall3(
    long number,
    long arg1,
    long arg2,
    long arg3
) {
    long ret;
    asm volatile (
        "syscall"
        : "=a"(ret)
        : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3)
        : "rcx", "r11", "memory"
    );
    return ret;
}

long kraft::kraft_syscall4(
    long number,
    long arg1,
    long arg2,
    long arg3,
    long arg4
) {
    long ret;
    register long arg4_reg asm("r10") = arg4;
    asm volatile (
        "syscall"
        : "=a"(ret)
        : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3), "r"(arg4_reg)
        : "rcx", "r11", "memory"
    );
    return ret;
}

long kraft::kraft_syscall5(
    long number,
    long arg1,
    long arg2,
    long arg3,
    long arg4,
    long arg5
) {
    long ret;
    register long arg4_reg asm("r10") = arg4;
    register long arg5_reg asm("r8") = arg5;
    asm volatile (
        "syscall"
        : "=a"(ret)
        : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3),
          "r"(arg4_reg), "r"(arg5_reg)
        : "rcx", "r11", "memory"
    );
    return ret;
}

kraft::isize kraft::kraft_file_read(int fd, void* buffer, usize size) {
    return kraft::kraft_syscall3(
        SYS_READ,
        fd,
        (isize)buffer,
        size
    );
}

kraft::isize kraft::kraft_file_write(int fd, const void* buffer, usize size) {
    return kraft::kraft_syscall3(
        SYS_WRITE,
        fd,
        (isize)buffer,
        size
    );
}

kraft::isize kraft::kraft_read_directory(
    int fd,
    void* buffer,
    usize size
) {
    return kraft::kraft_syscall3(
        SYS_GETDENTS64,
        fd,
        (isize)buffer,
        size
    );
}

kraft::isize kraft::kraft_file_open(const char *path, int flags, int mode)
{
    return kraft::kraft_syscall3(
        SYS_OPEN,
        (isize)path,
        flags,
        mode
    );
}

kraft::isize kraft::kraft_file_close(int fd) {
    return kraft::kraft_syscall3(SYS_CLOSE, (isize)fd, 0, 0);
}
