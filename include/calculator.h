#ifndef CALCULATOR_H
#define CALCULATOR_H

typedef enum {
	CALC_OK,
	CALC_DIV_BY_ZERO,
} CalcStatus;

typedef struct {
	CalcStatus status;
	int value;
} CalcResult;

int process_infix_expr(char *expr);
int process_postfix_expr(char*expr);

#endif
