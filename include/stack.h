#ifndef STACK_H
#define STACK_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct {
	char *items;
	size_t size;
	size_t capacity;
} char_stack_t;

char_stack_t *stack_init(void);
void stack_destroy(char_stack_t **stack);
int stack_push(char_stack_t *stack, char value);
int stack_pop(char_stack_t *stack, char *value);
int stack_peek(const char_stack_t *stack, char *value);
int stack_is_empty(const char_stack_t *stack);

#endif
