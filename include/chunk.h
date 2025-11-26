#ifndef clox_chunk_h
#define clox_chunk_h

#include "common.h"
#include "value.h"
#include <stdint.h>

typedef enum {
	OP_CONSTANT,
	OP_ADD,
	OP_SUBTRACT,
	OP_MULTIPLY,
	OP_DIVIDE,
	OP_NEGATE,
  OP_RETURN,
} op_code_t;

typedef struct {
	int count;
	int capacity;
  uint8_t* code;
	int* lines;
	value_array_t constants;
} chunk_t;

void initChunk(chunk_t* chunk);
void freeChunk(chunk_t* chunk);
void writeChunk(chunk_t* chunk, uint8_t byte, int line);
int addConstant(chunk_t* chunk, value_t value);

#endif
