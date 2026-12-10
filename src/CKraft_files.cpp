#include "CKraft_files.hpp"

kraft::isize kraft_file_read(int fd, void* buffer, kraft::usize size) {
    return kraft::kraft_syscall3(
        SYS_READ,
        fd,
        (kraft::isize)buffer,
        size
    );
}

kraft::isize kraft_file_write(int fd, const void* buffer, kraft::usize size) {
    return kraft::kraft_syscall3(
        SYS_WRITE,
        fd,
        (kraft::isize)buffer,
        size
    );
}

kraft::isize kraft_read_directory(
    int fd,
    void* buffer,
    kraft::usize size
) {
    return kraft::kraft_syscall3(
        SYS_GETDENTS64,
        fd,
        (kraft::isize)buffer,
        size
    );
}

kraft::isize kraft_file_open(const char *path, int flags, int mode)
{
    return kraft::kraft_syscall3(
        SYS_OPEN,
        (kraft::isize)path,
        flags,
        mode
    );
}

kraft::isize kraft_file_close(int fd) {
    return kraft::kraft_syscall3(SYS_CLOSE, (kraft::isize)fd, 0, 0);
}
