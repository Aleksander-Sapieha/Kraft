CC=             g++
NASM=            nasm

MAIN_CFLAGS=    -std=c++26


linux:
	@mkdir -p build
	@g++ src/main.cpp $(MAIN_CFLAGS) -o build/kraft


install: linux
	@install -m 755 build/kraft /usr/local/bin/kraft

clean:
	@rm -rf build