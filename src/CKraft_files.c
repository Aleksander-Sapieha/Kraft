#include "CKraft_files.h"

isize kraft_file_read(int fd, void* buffer, usize size){
    return kraft_syscall3(
        SYS_READ,
        fd,
        (isize)buffer,
        size
    );
}

isize kraft_file_write(int fd, const void* buffer, usize size) {
    return kraft_syscall3(
        SYS_WRITE,
        fd,
        (isize)buffer,
        size
    );
}

isize kraft_read_directory(
    int fd,
    void* buffer,
    usize size
) {
    return kraft_syscall3(
        SYS_GETDENTS64,
        fd,
        (isize)buffer,
        size
    );
}

isize kraft_file_open(const char *path, int flags, int mode)
{
    return kraft_syscall3(
        SYS_OPEN,
        (long)path,
        flags,
        mode
    );
}

isize kraft_file_close(int fd) {
    return kraft_syscall3(SYS_CLOSE, fd, 0, 0);
}
