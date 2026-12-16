#ifndef STACK_H
#define STACK_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct {
	char *items;
	size_t size;
	size_t capacity;
} stack_t;

bool stack_init(stack_t *stack);
void stack_destroy(stack_t *stack);
bool stack_push(stack_t *stack, char value);
bool stack_pop(stack_t *stack, char *value);
bool stack_peek(const stack_t *stack, char *value);
bool is_empty(const stack_t *stack);

#endif
