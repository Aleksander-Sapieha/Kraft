// Standard includes
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>

// Custom includes
#include "print.hpp"

extern char **environ;

namespace fs = std::filesystem;

static std::vector<std::string> object_files;
static bool has_cpp = false;

int run_command(const char *const *args, const char *program)
{
    pid_t pid = fork();

    if (pid < 0)
        return 1;

    if (pid == 0) {
        execve(program, (char * const *)args, environ);
        exit(127);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0)
        return 1;

    if ((status & 0x7f) != 0)
        return 1;

    return ((status >> 8) & 0xff) != 0;
}

int compile_file(const std::string &source, const std::string &object)
{
    const char *args[8];
    const char *program;

    auto has_ext = [](const std::string &file, const std::string &ext) {
        return file.length() >= ext.length() && 
               file.compare(file.length() - ext.length(), ext.length(), ext) == 0;
    };

    if (has_ext(source, ".c")) {
        program = "/usr/bin/gcc";
        args[0] = "gcc";
        args[1] = "-c";
        args[2] = source.c_str();
        args[3] = "-o";
        args[4] = object.c_str();
        args[5] = "-fno-stack-protector";
        args[6] = 0;
    }
    else if (has_ext(source, ".cpp")) {
        has_cpp = true;
        program = "/usr/bin/g++";
        args[0] = "g++";
        args[1] = "-c";
        args[2] = source.c_str();
        args[3] = "-o";
        args[4] = object.c_str();
        args[5] = "-fno-stack-protector";
        args[6] = 0;
    }
    else if (has_ext(source, ".asm") || has_ext(source, ".lnasm64")) {
        program = "/usr/bin/nasm";
        args[0] = "nasm";
        args[1] = "-f";
        args[2] = "elf64";
        args[3] = source.c_str();
        args[4] = "-o";
        args[5] = object.c_str();
        args[6] = 0;
    }
    else if (has_ext(source, ".s")) {
        program = "/usr/bin/as";
        args[0] = "as";
        args[1] = "--64";
        args[2] = "-o";
        args[3] = object.c_str();
        args[4] = source.c_str();
        args[5] = 0;
    }
    else if (has_ext(source, ".pya")) {
        program = "/usr/local/bin/pya";
        
        std::string assembly = object.substr(0, object.rfind('.')) + ".asm";
        
        args[0] = "pya";
        args[1] = source.c_str();
        args[2] = assembly.c_str();
        args[3] = 0;
        args[4] = 0;
        args[5] = 0;
        args[6] = 0;
    }
    else {
        return 0;
    }

    return run_command(args, program); 
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        std::cerr << "Usage: kraft <directory>\n";
        return 1;
    }

    object_files.clear();
    has_cpp = false;

    try {
        fs::path dir_path(argv[1]);

        if (!fs::exists(dir_path)) {
            print::errorln("Failed to open directory.");
            return 1;
        }

        if (!fs::is_directory(dir_path)) {
            print::errorln("Path is not a directory.");
            return 1;
        }

        for (const auto &entry : fs::directory_iterator(dir_path)) {
            if (!entry.is_regular_file())
                continue;

            std::string source = entry.path().string();
            
            auto has_ext = [](const std::string &file, const std::string &ext) {
                return file.length() >= ext.length() && 
                       file.compare(file.length() - ext.length(), ext.length(), ext) == 0;
            };

            if (!has_ext(source, ".c") &&
                !has_ext(source, ".cpp") &&
                !has_ext(source, ".asm") &&
                !has_ext(source, ".lnasm64") &&
                !has_ext(source, ".s") &&
                !has_ext(source, ".pya"))
                continue;

            std::string object = source;
            size_t dot_pos = object.rfind('.');
            if (dot_pos != std::string::npos) {
                object = object.substr(0, dot_pos) + ".o";
            } else {
                continue;
            }

            object_files.push_back(object);

            print::println("Compiling: ", source);

            if (compile_file(source, object)) {
                print::errorln("Compilation failed.");
                return 1;
            }
        }
    }
    catch (const std::exception &e) {
        print::errorln("Directory reading failed.");
        return 1;
    }

    if (object_files.empty()) {
        print::errorln("No source files found.");
        return 1;
    }

    print::println("Linking...");

    std::vector<const char *> args;
    const char *linker;
    const char *linker_name;
    
    if (has_cpp) {
        linker = "/usr/bin/g++";
        linker_name = "g++";
    } else {
        linker = "/usr/bin/gcc";
        linker_name = "gcc";
    }
    
    args.push_back(linker_name);

    for (const auto &obj : object_files)
        args.push_back(obj.c_str());

    args.push_back("-o");
    args.push_back("app");
    args.push_back(nullptr);

    if (run_command(args.data(), linker)) {
        print::errorln("Linking failed.");
        return 1;
    }

    print::println("Build successful: ", "app");

    return 0;
}
