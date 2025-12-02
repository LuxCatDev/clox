#include "../include/vm.h"
#include "../include/common.h"
#include "../include/debug.h"
#include "../include/compiler.h"
#include <stdint.h>
#include <stdio.h>

vm_t vm;

static interpret_result_t run() {
#define READ_BYTE() (*vm.ip++)
#define READ_CONSTANT() (vm.chunk->constants.values[READ_BYTE()])
#define BINARY_OP(op)                                                          \
  do {                                                                         \
    double b = pop();                                                          \
    double a = pop();                                                          \
    push(a op b);                                                              \
  } while (false)
  for (;;) {
#ifdef DEBUG_TRACE_EXECUTION
    printf("          ");
    for (value_t *slot = vm.stack; slot < vm.stackTop; slot++) {
      printf("[ ");
      printValue(*slot);
      printf(" ]");
    }
    printf("\n");
    disassembleInstruction(vm.chunk, (int)(vm.ip - vm.chunk->code));
#endif

    uint8_t instruction;

    switch (instruction = READ_BYTE()) {
    case OP_CONSTANT: {
      value_t constant = READ_CONSTANT();
      push(constant);
      break;
    }
    case OP_ADD:
      BINARY_OP(+);
      break;
    case OP_SUBTRACT:
      BINARY_OP(-);
      break;
    case OP_MULTIPLY:
      BINARY_OP(*);
      break;
    case OP_DIVIDE:
      BINARY_OP(/);
      break;

    case OP_NEGATE:
      push(-pop());
      break;
    case OP_RETURN: {
      return INTERPRET_OK;
    }
    }
  }
#undef READ_BYTE
#undef READ_CONSTANT
#undef BINARY_OP
}

static void resetStack() { vm.stackTop = vm.stack; }

void initVM() { resetStack(); }

/* interpret_result_t interpret(chunk_t *chunk) {
  vm.chunk = chunk;
  vm.ip = vm.chunk->code;
  return run();
} */

interpret_result_t interpret(const char* source) {
	chunk_t chunk;
	initChunk(&chunk);

	if (!compile(source, &chunk)) {
		freeChunk(&chunk);
		return INTERPRET_COMPILE_ERROR;
	}

	vm.chunk = &chunk;
		vm.ip = vm.chunk->code;

	interpret_result_t result = run();

	freeChunk(&chunk);
	return result;
}

void freeVM() {}

void push(value_t value) {
  *vm.stackTop = value;
  vm.stackTop++;
}

value_t pop() {
  vm.stackTop--;
  return *vm.stackTop;
}
