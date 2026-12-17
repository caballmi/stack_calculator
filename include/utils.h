#ifndef UTIL_H
#define UTIL_H

typedef enum {
	EXPR_ERR_INVALID = 0,
	EXPR_INFIX,
	EXPR_POSTFIX
} expr_t;

bool is_operator(char c);
int operator_precedence(char c);
bool is_valid_infix(const char *expr);
bool is_valid_postfix(const char *expr);
expr_t classify_expression(const char *expr);
char *infix_to_postfix(char *infix) {

#endif
