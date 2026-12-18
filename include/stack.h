#ifndef STACK_H
#define STACK_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef enum {
	STACK_OK = 0,
	STACK_ERR_NULL_PTR = -1,
	STACK_ERR_EMPTY = -2,
	STACK_ERR_FULL = -3,
	STACK_ERR_ALLOC = -4,
	STACK_ERR_INVALID = -5
} StackStatus;

typedef struct {
	int *items;
	size_t size;
	size_t capacity;
} Stack;

Stack *stack_init(void);
StackStatus stack_destroy(Stack **stack);
StackStatus stack_push(Stack *stack, char value);
StackStatus stack_pop(Stack *stack, char *value);
StackStatus stack_peek(const Stack *stack, char *value);
bool stack_is_empty(const Stack *stack);

#endif
