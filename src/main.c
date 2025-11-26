#include "../include/chunk.h"
#include "../include/common.h"
#include "../include/vm.h"
#include <stdio.h>

int main(int argc, const char *argv[]) {
	initVM();

  chunk_t* chunk;
  initChunk(chunk);
  int constant = addConstant(chunk, 1.2);
  writeChunk(chunk, OP_CONSTANT, 123);
  writeChunk(chunk, constant, 123);

		constant = addConstant(chunk, 5.6);
	writeChunk(chunk, OP_CONSTANT, 123);
	writeChunk(chunk, constant, 123);

	writeChunk(chunk, OP_ADD, 123);

	constant = addConstant(chunk, 5.6);
  writeChunk(chunk, OP_CONSTANT, 123);
  writeChunk(chunk, constant, 123);

  writeChunk(chunk, OP_DIVIDE, 123);

	writeChunk(chunk, OP_NEGATE, 123);

	writeChunk(chunk, OP_RETURN, 123);

	interpret(chunk);
	freeVM();
  freeChunk(chunk);
  return 0;
}
