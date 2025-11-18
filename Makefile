CC=gcc
CFLAGS=-g -I include
RM=rm -f

run:
	echo "Runing bin code"
	./bin/build

all: build

build: main.o chunk.o memory.o debug.o
	echo "Building final code"
	clang $(CFLAGS) build/main.o build/chunk.o build/memory.o build/debug.o  -o bin/build 
	chmod +x build

main.o: src/main.c
	echo "Compiling the main file"
	clang $(CFLAGS) -c src/main.c -o build/main.o

chunk.o: src/chunk.c
	echo "Compiling chunk.c file"
	clang $(CFLAGS) -c src/chunk.c -o build/chunk.o

memory.o: src/memory.c
	echo "Compiling memory.c file"
	clang $(CFLAGS) -c src/memory.c -o build/memory.o

debug.o: src/debug.c
	echo "Compiling debug.c file"
	clang $(CFLAGS) -c src/debug.c -o build/debug.o

clean:
	echo "Cleaning"
	rm build/main.o build/chunk.o build/debug.o build/memory.o bin/build
