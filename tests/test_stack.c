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
	fflush(stdout);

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
	if (stack == NULL) {
		return;
	}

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

int main(void)
{
	run_test("new stack is empty", test_new_stack_empty);
	run_test("pop and peek operations on empty stack", test_pop_and_peek_on_empty_stack);

	if (failures != 0) {
		fprintf(stderr, "%d check(s) failed\n", failures);
		return 1;
	}

	fprintf(stdout, "All tests passed!\n");
	return 0;
}
