CC=             g++
NASM=            nasm

CFLAGS=         -c -ffreestanding -fno-stack-protector -fno-pie \
				-fno-asynchronous-unwind-tables -nostdlib


linux: c
	@ld build/CKraft_files.o build/CKraft_io.o build/CKraft_main.o -o build/kraft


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