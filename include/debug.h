#ifndef clox_debug_h
#define clox_debug_h

#include "chunk.h"

void disassembleChunk(chunk_t* chunk, const char* name);
int disassembleInstruction(chunk_t* chunk, int offset);

#endif
