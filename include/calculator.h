#ifndef CALCULATOR_H
#define CALCULATOR_H

typedef enum {
	CALC_OK,
	CALC_DIV_BY_ZERO,
	CALC_ERR
} CalcStatus;

typedef struct {
	CalcStatus status;
	int value;
} CalcResult;

void process_infix_expr(CalcResult *calc, char *expr);
void process_postfix_expr(CalcResult *calc, char*expr);

#endif
