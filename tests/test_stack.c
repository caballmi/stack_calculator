#include "stack.h"

#include <stdio.h>

static int failures = 0;

#define CHECK(condition)                                      \
    do {                                                      \
        if (!(condition)) {                                   \
            fprintf(stderr, "FAIL %s:%d: %s\n",               \
                    __FILE__, __LINE__, #condition);          \
            failures++;                                       \
        }                                                     \
    } while (0)

static void run_test(const char *name, void (*test_fn)(void))
{
	int failures_before = failures;
	
	fprintf(stdout, "[ RUN ] %s\n", name);

	test_fn();

	if (failures == failures_before) {
		fprintf(stdout, "[ PASS ] %s\n", name);
	} else {
		fprintf(stderr, "[ FAIL ] %s\n", name);
	}
}


static void test_new_stack_empty(void)
{
	// Initialize a new stack
	char_stack_t *stack = stack_init();
	// Check that the stack was allocated without issue.
	CHECK(stack != NULL);
	if (stack == NULL) return;

	// Check that the stack is empty
	CHECK(stack_is_empty(stack));

	// Destroy stack
	stack_destroy(&stack);
	// Check that stack points to NULL after destruction
	CHECK(stack == NULL);
}

static void test_pop_and_peek_on_empty_stack(void)
{
	char_stack_t *stack = stack_init();

	CHECK(stack != NULL);
	if (stack == NULL) return;

	char value = '\0';
	CHECK(stack_is_empty(stack));
	CHECK(stack_pop(stack, &value) == STACK_ERR_EMPTY);
	CHECK(stack_peek(stack, &value) == STACK_ERR_EMPTY);

	stack_destroy(&stack);
}

static void test_push_pop_is_lifo(void)
{
	char_stack_t *stack = stack_init();

	CHECK(stack != NULL);
	if (stack == NULL) return;

	CHECK(stack_push(stack, 'a') == STACK_OK);
	CHECK(stack_push(stack, 'b') == STACK_OK);

	char value = '\0';
	CHECK(stack_pop(stack, &value) == STACK_OK);
	CHECK(value == 'b');

	CHECK(stack_pop(stack, &value) == STACK_OK);
	CHECK(value == 'a');

	CHECK(stack_is_empty(stack));

	stack_destroy(&stack);
}

static void test_peek_does_not_remove_item(void)
{
	char_stack_t *stack = stack_init();

	CHECK(stack != NULL);
	if (stack == NULL) return;

	CHECK(stack_push(stack, 'x') == STACK_OK);

	char value = '\0';
	CHECK(stack_peek(stack, &value) == STACK_OK);
	CHECK(value == 'x');
	CHECK(!stack_is_empty(stack));

	stack_destroy(&stack);
}

int main(void)
{
	fprintf(stdout, "Running tests for stack implementation...\n");

	/* Run tests */
	run_test("Test stacks are initialized as empty", 
		  test_new_stack_empty);
	run_test("Test pop and peek operations on an empty stack", 
		  test_pop_and_peek_on_empty_stack);
	run_test("Test that the stack is a LIFO structure", 
		  test_push_pop_is_lifo);
	run_test("Peek operation does not remove the item returned", 
		  test_peek_does_not_remove_item);


	/* Print number of failures encountered (if any) */
	if (failures != 0) {
		fprintf(stderr, "%d check(s) failed\n", failures);
		return -1;
	}

	/* Print notice if all tests passed */
	fprintf(stdout, "All tests passed!\n");
	return 0;
}
