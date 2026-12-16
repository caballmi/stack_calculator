#include "stack.h"
#include <stdlib.h>
#include <err.h>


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


stack_status_t stack_destroy(char_stack_t **stack)
{
	// If the stack is NULL; do nothing.
	if (stack == NULL || *stack == NULL) return STACK_ERR_NULL_PTR;

	free((*stack)->items); // Release the character array
	free(*stack);		   // Release the struct itself
	*stack = NULL;		   // Clear the pointer to avoid accidental use later
	return 0;
}

int stack_push(char_stack_t *stack, char value)
{
	// Check for NULL input
	if (stack == NULL) return STACK_ERR_NULL_PTR;

	if (stack->size == stack->capacity) { // When the stack is at capacity
		// If the stack is empty (capcity == 0), set capacity to 8
		// Otherwise, double the current capacity
		size_t new_capacity = stack->capacity == 0 ? 8 : stack->capacity * 2;

		// Guard against overflow in the capacity calculation and allocation
		if (new_capacity < stack->capacity ||
	  		new_capacity > (size_t)-1 / sizeof(*stack->items)) {
			return STACK_ERR_FULL;
		}

		// Reallocate memory for the items array with the updated capacity
		char *new_items = realloc(
			stack->items,
			new_capacity * sizeof *stack->items
		);

		// Check that new_items was reallocated without issue
		if (new_items == NULL) return STACK_ERR_ALLOC;

		// Assign new values for stack items and capacity
		stack->items = new_items;
		stack->capacity = new_capacity;
	}

	// Add item to stack and update size
	stack->items[stack->size] = value;
	stack->size++;

	return STACK_OK;
}

int stack_pop(char_stack_t *stack, char *value) {
	if (stack == NULL) return STACK_ERR_NULL_PTR;
	if (value == NULL) return STACK_ERR_INVALID;
	if (stack_is_empty(stack)) return STACK_ERR_EMPTY;

	// Update stack size
	stack->size--;
	// Assign popped item to value
	*value = stack->items[stack->size];
	return 0;
}


int stack_peek(const char_stack_t *stack, char *value)
{
	if (stack == NULL) return STACK_ERR_NULL_PTR;
	if (value == NULL) return STACK_ERR_INVALID;
	if (stack_is_empty(stack)) return STACK_ERR_EMPTY;

	// Assign peeked item to value
	*value = stack->items[stack->size-1];
	return 0;
}


int stack_is_empty(const char_stack_t *stack)
{
	return stack->size == 0;
}
