#include "stack.h"

#include <stdio.h>

static int tests_failed = 0;

#define CHECK(condition)
	do {
		if (!condition)) {
			fprintf(stderr, "FAIL: %s:%d: %s\n",
				__FILE__, __LINE__, #condition);
			++tests_failed;
		}
	} while (0)

static void test_empty_stack(void)
{}
