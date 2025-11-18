#ifndef clox_value_h
#define clox_value_h

#include "common.h"

typedef double value_t;

typedef struct {
	int capacity;
	int count;
	value_t* values;
} value_array_t;

void initValueArray(value_array_t* array);
void writeValueArray(value_array_t* array, value_t value);
void freeValueArray(value_array_t* array);
void printValue(value_t value);

#endif
