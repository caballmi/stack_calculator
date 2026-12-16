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
} stack_status_t;

typedef struct {
	char *items;
	size_t size;
	size_t capacity;
} char_stack_t;

char_stack_t *stack_init(void);
stack_status_t stack_destroy(char_stack_t **stack);
stack_status_t stack_push(char_stack_t *stack, char value);
stack_status_t stack_pop(char_stack_t *stack, char *value);
stack_status_t stack_peek(const char_stack_t *stack, char *value);
stack_status_t stack_is_empty(const char_stack_t *stack);

#endif
