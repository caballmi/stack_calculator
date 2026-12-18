#ifndef UTIL_H
#define UTIL_H

typedef enum {
	EXPR_ERR_INVALID = 0,
	EXPR_INFIX,
	EXPR_POSTFIX
} expr_t;

bool is_operator(char c);
int operator_precedence(char c);
bool is_valid_infix(char *expr);
bool is_valid_postfix(char *expr);
char *infix_to_postfix(char *infix);
expr_t classify_expression(char *expr);

#endif
