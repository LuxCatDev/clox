#include "../include/chunk.h"
#include "../include/common.h"
#include "../include/debug.h"

int main(int argc, const char *argv[]) {
  chunk_t chunk;
  initChunk(&chunk);
  int constant = addConstant(&chunk, 1.2);
  writeChunk(&chunk, OP_CONSTANT);
  writeChunk(&chunk, constant);
  writeChunk(&chunk, OP_RETURN);

  disassembleChunk(&chunk, "test chunk");
  freeChunk(&chunk);
  return 0;
}
