CC=             g++
NASM=            nasm

CFLAGS=         -c -ffreestanding -fno-stack-protector -fno-pie \
				-fno-asynchronous-unwind-tables -nostdlib


linux: asm c
	@ld build/entry.o build/write.o build/syscall.o build/CKraft_files.o build/CKraft_io.o build/CKraft_main.o -o build/kraft

# Assemble all .lnasm64 files to object files
asm:
	@mkdir -p build
	@$(NASM) -f elf64 src/entry.lnasm64 -o build/entry.o
	@$(NASM) -f elf64 src/write.lnasm64 -o build/write.o
	@$(NASM) -f elf64 src/syscall.lnasm64 -o build/syscall.o

# Compile all C files to object files
c:
	@mkdir -p build
	@$(CC) $(CFLAGS) src/CKraft_main.cpp -o build/CKraft_main.o
	@$(CC) $(CFLAGS) src/CKraft_io.cpp -o build/CKraft_io.o
	@$(CC) $(CFLAGS) src/CKraft_files.cpp -o build/CKraft_files.o

install: linux
	@install -m 755 build/kraft /usr/local/bin/kraft

clean:
	@rm -rf build