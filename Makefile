CC=gcc
CFLAGS=-I include
RM=rm -f

run:
	echo "Runing bin code"
	./bin/build

all: build

build: main.o chunk.o memory.o debug.o value.o vm.o compiler.o scanner.o
	echo "Building final code"
	clang $(CFLAGS) build/main.o build/chunk.o build/memory.o build/value.o build/debug.o build/vm.o build/compiler.o build/scanner.o -o bin/build 
	chmod +x bin/build

test: 
	echo "Building test bin"
	clang $(CFLAGS) src/main.c src/chunk.c src/memory.c src/value.c src/debug.c -o bin/test -gdwarf-4 
	chmod +x bin/test

main.o: src/main.c
	echo "Compiling the main file"
	clang $(CFLAGS) -c src/main.c -o build/main.o

chunk.o: src/chunk.c
	echo "Compiling chunk.c file"
	clang $(CFLAGS) -c src/chunk.c -o build/chunk.o

memory.o: src/memory.c
	echo "Compiling memory.c file"
	clang $(CFLAGS) -c src/memory.c -o build/memory.o

value.o: src/value.c
	echo "Compiling value.c file"
	clang $(CFLAGS) -c src/value.c -o build/value.o

debug.o: src/debug.c
	echo "Compiling debug.c file"
	clang $(CFLAGS) -c src/debug.c -o build/debug.o

vm.o: src/vm.c
	echo "Compiling vm.c file"
	clang $(CFLAGS) -c src/vm.c -o build/vm.o

scanner.o: src/scanner.c
	echo "Compiling scanner.c file"
	clang $(CFLAGS) -c src/scanner.c -o build/scanner.o

compiler.o: src/compiler.c
	echo "Compiling compiler.c file"
	clang $(CFLAGS) -c src/compiler.c -o build/compiler.o

clean:
	echo "Cleaning"
	rm build/main.o build/chunk.o build/debug.o build/memory.o build/vm.o build/compiler.o build/scanner.o bin/build
