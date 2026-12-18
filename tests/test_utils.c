#include <stdio.h>

#include "utils.h"
#include "stack.h"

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

static void test_operators()
{
	CHECK(is_operator('+'));
	CHECK(is_operator('-'));
	CHECK(is_operator('/'));
	CHECK(is_operator('*'));
	CHECK(is_operator('%'));
	CHECK(is_operator('^'));
}


int main(void)
{
	fprintf(stdout, "Running tests for utilities...\n");

	/* Run tests */
	run_test("All operators are recognized", test_operators);


	/* Print number of failures encountered (if any) */
	if (failures != 0) {
		fprintf(stderr, "%d check(s) failed\n", failures);
		return -1;
	}

	/* Print notice if all tests passed */
	fprintf(stdout, "All tests passed!\n");
	return 0;
}
