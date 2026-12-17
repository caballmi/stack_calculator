#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"
#include "stack.h"

bool is_operator(char c)
{
	return (c == '+' ||
			c == '-' ||
			c == '/' ||
		 	c == '*' ||
		 	c == '%' ||
		 	c == '^');
}

/**
 *
 * @brief Evaluates a character representing an operator within an
 * infix expression and determines its precedence.
 *
 * @param c The character being evaluated for precedence.
 * @return The character's precedence; lowest precedence is 1, highest is 3.
 * Returns -1 if the character is not an operator.
 */
int operator_precedence(char c)
{
	if (c == '^') return 3;
	if (c == '/' || c == '*') return 2;
	if (c == '+' || c == '-') return 1;
	return -1;
}

bool is_valid_infix(const char *expr)
{
	// Empty or NULL string is invalid.
	if (expr == NULL || *expr == '\0') return false;

	int paren_balance = 0;

	/** 
	 * State tracking:
	 * true = expecting an operand (number, variable) or an opening '('
	 * false = expecting a binary operator or a closing ')'
	 */
	bool expecting_operand = true;

	for (int i = 0; expr[i] != '\0'; ++i) {
		char c = expr[i];

		// Ignore whitespace
		if (isspace(c)) continue;

		// Hanlde digit operands
		if (isdigit(c)) {
			// Two operands in a row is invalid.
			if (!expecting_operand) return false;
			// Consume the entire multi-digit number
			while (isdigit(expr[i+1])) ++i;
			expecting_operand = false;
		}
		// Handle opening parenthesis
		else if (c == '(') {
			// Missing operator before '('
			if (!expecting_operand) return false;
			paren_balance++;
			// Inside '(', we expect an operand next
			expecting_operand = true; 
		}
		// Handle closing parenthesis
		else if (c == ')') {
			// Empty "()" or operator right before ')' is invalid
			// (e.g., "3(4)" or ")(")
			if (expecting_operand) return false;
			paren_balance--;
			// Unmatched closing parenthesis
			if (paren_balance < 0) return false;
			expecting_operand = false;
		}
		// Handle binary operators
		else if (is_operator(c)) {
			// Leading operator or two operators in a row is invalid
			if (expecting_operand) return false;
			expecting_operand = true;
		}
		// Handle invalid characters
		else {
			return false;
		}
	}
	// Valid if only all parentheses are closed AND the expression doesn't
	// end on an operator.
	return (paren_balance == 0 && !expecting_operand);
}

bool is_valid_postfix(const char *expr) {
	if (expr == NULL || *expr == '\0') return false;

	int stack_depth = 0;

	for (int i = 0; expr[i] != '\0'; ++i) {
		char c = expr[i];

		// Skip empty space
		if (isspace(c)) continue;

		// Postfix expressions do not use parentheses
		if (c == '(' || c == ')') return false;

		if (isdigit(c)) {
			// Consume entire number
			while (isdigit(expr[i + 1])) ++i;
			stack_depth++;
		} 
		else if (is_operator(c)) {
			if (stack_depth < 2) return false;
			// Consumes 2 operands and pushes 1 result (net change: -1)
			stack_depth--;
		}
		else {
			return false;
		}
	}
	// Valid only if all operands were reduced to a single final result
	return (stack_depth == 1);
}

int is_right_associative(char c) {
	return c == '^';
}

char *infix_to_postfix(char *infix) {
	// Handle NULL input
	if (infix == NULL) return NULL;
	// Determine length of output; accounting for the worst case where
	// each number is followed by a space
	size_t len = strlen(infix) * 2 + 2;
	// Allocate memory for the result and initialize the stack;
	char *result = (char *)malloc(sizeof(char) * len);
	char_stack_t *stack = stack_init();
	if (result == NULL || stack == NULL) {
		free(result);
		stack_destroy(&stack);
		return NULL;
	}

	int result_idx = 0;
	char top_char;

	for (int i = 0; i < len; ++i) {
		char c = infix[i];
		
		// Skip empty space
		if (isspace(c)) continue;
		// Consume the entire digit
		if (isdigit(c)) {
			while (i < len && isdigit(infix[i]))
				result[result_idx++] = infix[i++];
			result[result_idx] = ' ';
			--i;
		}
		else if (c == '(')
			stack_push(stack, c);
		else if (c == ')')
			while (!stack_is_empty(stack)) {
				stack_pop(stack, &top_char);
				if (top_char == '(') break;
				result[result_idx++] = top_char;
				result[result_idx++] = ' ';
			}
		else {
			int p_curr = operator_precedence(c);
			while (!stack_is_empty(stack)) {
				stack_peek(stack, &top_char);
				if (top_char == '(') break;
				int p_top = operator_precedence(top_char);
				if ((c != '^' && p_curr <= p_top) ||
					(c == '^' && p_curr < p_top)) {
					stack_pop(stack, &top_char);
					result[result_idx++] = top_char;
					result[result_idx++] = ' ';
				}
				else {
					break;
				}
			}
			stack_push(stack, c);
		}
	}

	while (!stack_is_empty(stack)) {
		stack_pop(stack, &top_char);
		result[result_idx++] = top_char;
		result[result_idx++] = ' ';
	}

	// Remove traling space
	if (result_idx > 0) result_idx--;
	// Add null terminator to end of result
	result[result_idx] = '\0';
	stack_destroy(&stack);

	return result;
}


expr_t classify_expression(const char *expr) {
	if (is_valid_infix(expr)) return EXPR_INFIX;
	if (is_valid_postfix(expr)) return EXPR_POSTFIX;
	return EXPR_ERR_INVALID;
}
