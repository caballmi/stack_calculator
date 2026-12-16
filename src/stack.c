#include "stack.h"
#include <stdlib.h>

char_stack_t *stack_init()
{
	char_stack_t *stack = malloc(sizeof(*stack));
	stack->items = NULL;
	stack->size = 0;
	stack->capacity = 0;

	return stack;
}


void stack_destroy(char_stack_t *stack)
{
	free(stack->items);
	stack->items = NULL;
	stack->size = 0;
	stack->capacity = 0;
	free(stack);
}
