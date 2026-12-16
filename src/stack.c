#include "stack.h"
#include <stdlib.h>

char_stack_t *stack_init(void)
{
	// Allocate memory for the stack
	char_stack_t *stack = malloc(sizeof(*stack));
	// Fill struct with initial values
	stack->items = NULL;
	stack->size = 0;
	stack->capacity = 0;

	return stack;
}


void stack_destroy(char_stack_t **stack)
{
	// If the stack is NULL; do nothing.
	if (stack == NULL || *stack == NULL) return;

	free((*stack)->items); // Release the character array
	free(*stack);		   // Release the struct itself
	*stack = NULL;		   // Clear the pointer to avoid accidental use later
}

int stack_push(char_stack_t *stack, char value)
{
	// If stack is NULL, return with error status.
	if (stack == NULL) return -1;

	if (stack->size == stack->capacity) { // When the stack is at capacity
		// If the stack is empty (capcity == 0), set capacity to 8
		// Otherwise, double the current capacity
		size_t new_capacity = stack->capacity == 0 ? 8 : stack->capacity * 2;

		// Guard against overflow in the capacity calculation and allocation
		if (new_capacity < stack->capacity ||
	  		new_capacity > (size_t)-1 / sizeof(*stack->items)) {
			return -1;
		}

		// Reallocate memory for the items array with the updated capacity
		char *new_items = realloc(
			stack->items,
			new_capacity * sizeof *stack->items
		);

		// Check that new_items was reallocated without issue
		if (new_items == NULL) return -1;

		// Assign new values for stack items and capacity
		stack->items = new_items;
		stack->capacity = new_capacity;
	}

	// Add item to stack and update size
	stack->items[stack->size] = value;
	stack->size++;

	return 0;
}

int stack_is_empty(const char_stack_t *stack)
{
	return stack->size == 0;
}
