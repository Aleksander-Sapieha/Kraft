#define MAX_OBJECTS 256
#define MAX_PATH 512

#define SYS_READ 0
#define O_DIRECTORY 0200000
#define SYS_WRITE 1
#define SYS_OPEN 2
#define SYS_CLOSE 3
#define SYS_clone 56
#define SYS_execve 59
#define SYS_EXIT 60
#define SYS_wait4 61
#define SIGCHLD 17
#define SYS_GETDENTS64 217

#define O_RDONLY 0

static char object_files[MAX_OBJECTS][MAX_PATH];
static int object_count = 0;
static int has_cpp = 0;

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

    long kraft_syscall3(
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

    long kraft_syscall4(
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

    long kraft_syscall5(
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

    isize kraft_file_write(int fd, const void* buffer, usize size) {
        return kraft_syscall3(
            SYS_WRITE,
            fd,
            (isize)buffer,
            size
        );
    }

    isize kraft_file_read(int fd, void* buffer, usize size) {
        return kraft_syscall3(
            SYS_READ,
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
            (isize)path,
            flags,
            mode
        );
    }

    isize kraft_file_close(int fd) {
        return kraft_syscall3(SYS_CLOSE, (isize)fd, 0, 0);
    }

    void kraft_write_char(char c) {
        kraft_file_write(1, &c, 1);
    }

    void kraft_print(const char *str) {
        while(*str) {
            kraft_write_char(*str++);
        }

    }

    void kraft_write(const char *str){
        kraft_print(str);
    }


}

int string_length(const char *str)
{
    int i = 0;
    while (str[i])
        i++;
    return i;
}

void string_copy(char *dest, const char *src)
{
    int i = 0;

    while (src[i]) {
        dest[i] = src[i];
        i++;
    }

    dest[i] = 0;
}

void string_append(char *dest, const char *src)
{
    int i = string_length(dest);
    int j = 0;

    while (src[j])
        dest[i++] = src[j++];

    dest[i] = 0;
}

int has_extension(char *name, const char *ext)
{
    int a = string_length(name);
    int b = string_length(ext);

    if (a < b)
        return 0;

    for (int i = 0; i < b; i++) {
        if (name[a - b + i] != ext[i])
            return 0;
    }

    return 1;
}

int run_command(const char *const *args, const char *program, char **envp)
{
    long pid = kraft::kraft_syscall5(
        SYS_clone,
        SIGCHLD,
        0,
        0,
        0,
        0
    );

    if (pid < 0)
        return 1;

    if (pid == 0) {
        kraft::kraft_syscall3(
            SYS_execve,
            (long)program,
            (long)args,
            (long)envp
        );

        kraft::kraft_syscall3(SYS_EXIT, 127, 0, 0);
        __builtin_unreachable();
    }

    int status = 0;

    if (kraft::kraft_syscall4(
        SYS_wait4,
        pid,
        (long)&status,
        0,
        0
    ) < 0)
        return 1;

    if ((status & 0x7f) != 0)
        return 1;

    return ((status >> 8) & 0xff) != 0;
}

int compile_file(char *source, char *object, char **envp)
{
    const char *args[8];
    const char *program;

    if (has_extension(source, ".c")) {
        program = "/usr/bin/gcc";

        args[0] = "gcc";
        args[1] = "-c";
        args[2] = source;
        args[3] = "-o";
        args[4] = object;
        args[5] = "-fno-stack-protector";
        args[6] = 0;

    }
    else if (has_extension(source, ".cpp")) {
        has_cpp = 1;

        program = "/usr/bin/g++";

        args[0] = "g++";
        args[1] = "-c";
        args[2] = source;
        args[3] = "-o";
        args[4] = object;
        args[5] = "-fno-stack-protector";
        args[6] = 0;
    }
    else if (has_extension(source, ".asm") || has_extension(source, ".lnasm64")) {
        program = "/usr/bin/nasm";

        args[0] = "nasm";
        args[1] = "-f";
        args[2] = "elf64";
        args[3] = source;
        args[4] = "-o";
        args[5] = object;
        args[6] = 0;
    }
    else if (has_extension(source, ".s")) {
        program = "/usr/bin/as";

        args[0] = "as";
        args[1] = "--64";
        args[2] = "-o";
        args[3] = object;
        args[4] = source;
        args[5] = 0;
    }
    else if (has_extension(source, ".pya")) {
        program = "/usr/local/bin/pya";

        int object_len = string_length(object);
        if (!has_extension(object, ".o") ||
            object_len > MAX_PATH - 3)
            return 1;

        char assembly[MAX_PATH];
        string_copy(assembly, object);
        assembly[object_len - 2] = 0;
        string_append(assembly, ".asm");

        args[0] = "pya";
        args[1] = source;
        args[2] = assembly;
        args[3] = 0;

    }
    else {
        return 0;
    }

    return run_command(args, program, envp);
}

extern "C" int kraft_main(int argc, char **argv, char **envp)
{
    if (argc < 2) {
        kraft::kraft_print("Usage: kraft <directory>\n");
        return 1;
    }

    object_count = 0;
    has_cpp = 0;

    char path[MAX_PATH];

    if (string_length(argv[1]) >= MAX_PATH) {
        kraft::kraft_print("Directory path too long.\n");
        return 1;
    }

    string_copy(path, argv[1]);

    int fd = kraft::kraft_file_open(
        path,
        O_RDONLY | O_DIRECTORY,
        0
    );

    if (fd < 0) {
        kraft::kraft_print("Failed to open directory.\n");
        return 1;
    }

    char buffer[4096];
    kraft::isize bytes;

    while ((bytes = kraft::kraft_read_directory(
        fd, buffer, sizeof(buffer)
    )) > 0) {

        kraft::isize position = 0;

        while (position < bytes) {
            struct kraft::LinuxDirent64 *entry =
                (struct kraft::LinuxDirent64 *)(buffer + position);

            if (entry->reclen == 0 ||
                entry->reclen > bytes - position) {
                kraft::kraft_file_close(fd);
                kraft::kraft_print("Invalid directory entry.\n");
                return 1;
            }

            position += entry->reclen;

            if (entry->type == 4)
                continue;

            char source[MAX_PATH];
            char object[MAX_PATH];

            int path_len = string_length(path);
            int name_len = string_length(entry->name);

            if (path_len + name_len + 2 > MAX_PATH) {
                kraft::kraft_print("Path too long.\n");
                continue;
            }

            string_copy(source, path);

            if (path_len > 0 && source[path_len - 1] != '/')
                string_append(source, "/");

            string_append(source, entry->name);

            if (
                !has_extension(source, ".c") &&
                !has_extension(source, ".cpp") &&
                !has_extension(source, ".asm") &&
                !has_extension(source, ".lnasm64") &&
                !has_extension(source, ".s") &&
                !has_extension(source, ".pya")
            )
                continue;

            if (object_count >= MAX_OBJECTS) {
                kraft::kraft_file_close(fd);
                kraft::kraft_print("Too many source files.\n");
                return 1;
            }

            string_copy(object, source);

            int object_len = string_length(object);

            while (object_len > 0 &&
                   object[object_len - 1] != '.')
                object_len--;

            if (object_len == 0) {
                continue;
            }

            object[object_len - 1] = 0;
            string_append(object, ".o");

            if (string_length(object) >= MAX_PATH) {
                kraft::kraft_file_close(fd);
                kraft::kraft_print("Object path too long.\n");
                return 1;
            }

            string_copy(object_files[object_count], object);

            kraft::kraft_print("Compiling: ");
            kraft::kraft_print(source);
            kraft::kraft_print("\n");

            if (compile_file(source, object, envp)) {
                kraft::kraft_print("Compilation failed.\n");
                kraft::kraft_file_close(fd);
                return 1;
            }

            object_count++;
        }
    }

    kraft::kraft_file_close(fd);

    if (bytes < 0) {
        kraft::kraft_print("Directory reading failed.\n");
        return 1;
    }

    if (object_count == 0) {
        kraft::kraft_print("No source files found.\n");
        return 1;
    }

    kraft::kraft_print("Linking...\n");

    const char *args[MAX_OBJECTS + 4];

    args[0] = "ld";

    for (int i = 0; i < object_count; i++)
        args[i + 1] = object_files[i];

    args[object_count + 1] = "-o";
    args[object_count + 2] = "app";
    args[object_count + 3] = 0;

    if (run_command(args, "/usr/bin/ld", envp)) {
        kraft::kraft_print("Linking failed.\n");
        return 1;
    }

    kraft:: kraft_print("Build successful: a.out\n");

    return 0;
}

asm (
    ".text\n"
    ".global _start\n"
    ".type _start, @function\n"
    "_start:\n"
    "xor %ebp, %ebp\n"
    "mov (%rsp), %rdi\n"
    "lea 8(%rsp), %rsi\n"
    "lea 8(%rsi,%rdi,8), %rdx\n"
    "and $-16, %rsp\n"
    "call kraft_main\n"
    "mov %eax, %edi\n"
    "mov $60, %eax\n"
    "syscall\n"
    "ud2\n"
    ".size _start, .-_start\n"
);