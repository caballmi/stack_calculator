#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "app.h"
#include "utils.h"
#include "calculator.h"

#define MAX_INPUT 50

int app_run(void)
{
	bool running = true;

	// Allocate space for user input.
	char *user_input = malloc(MAX_INPUT * sizeof(char));
	if (user_input == NULL) return -1;

	// Initialize calculator object
	CalcResult *calc = (CalcResult *)malloc(sizeof(CalcResult));

	// Print intro
	fprintf(stdout, "=== Welcome to Stack Calculator! ===\n");
	fprintf(stdout, " -- created by Michael Cabllero  -- \n");

	while (running) {
		// Get user input.
		fprintf(stdout, "Enter a mathematical expression below:\n");
		if (fgets(user_input, MAX_INPUT, stdin) == NULL) {
			break; // Exit cleanly on EOF
		}

		// Strip trailing newline
		user_input[strcspn(user_input, "\n")] = '\0';

		// Print entered input
		printf("Entered expression: %s\n", user_input);

		// Validate the infix expression
		switch (classify_expression(user_input)) {
			case EXPR_INFIX:
				process_infix_expr(calc, user_input);
				break;
			case EXPR_POSTFIX:
				process_postfix_expr(calc, user_input);
				break;
			case EXPR_ERR_INVALID:
			default:
				fprintf(stderr, 
					"Error: Invalid expression. Please try again.\n");
				break;
		}

		// Check for exit command
		if (strcmp(user_input, "exit") == 0) {
			fprintf(stdout, "Exiting program....\n");
			running = false;
			continue;
		}

	}
	free(calc);
	free(user_input);
	return 0;
}
