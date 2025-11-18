#include <stdio.h>

#include "../include/memory.h"
#include "../include/value.h"
#include <stdio.h>

void initValueArray(value_array_t *array) {
	array->values = NULL;
	array->capacity = 0;
	array->count = 0;
}

void writeValueArray(value_array_t* array, value_t value) {
  if (array->capacity < array->count + 1) {
    int oldCapacity = array->capacity;
    array->capacity = GROW_CAPACITY(oldCapacity);
    array->values = GROW_ARRAY(value_t, array->values,
                               oldCapacity, array->capacity);
  }

  array->values[array->count] = value;
  array->count++;
}

void freeValueArray(value_array_t* array) {
  FREE_ARRAY(value_array_t, array->values, array->capacity);
  initValueArray(array);
}

void printValue(value_t value) {
		printf("%g", value);
}
