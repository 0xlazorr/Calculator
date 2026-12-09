#ifndef CALCULATOR_H
#define CALCULATOR_H

typedef enum {
    CALC_SUCCESS = 0,
    CALC_ERR_DIV_BY_ZERO = 1,
    CALC_ERR_INVALID_OPERATOR = 2,
    CALC_ERR_NULL_POINTER = 3,
    CALC_ERR_INVALID_OPERAND = 4,
    CALC_ERR_MATH_OVERFLOW = 5
} calcStatus;

typedef enum {
    CALC_STATE_INIT = 0,
    CALC_STATE_AWAITING_OPERAND1 = 1,
    CALC_STATE_AWAITING_OPERATOR = 2,
    CALC_STATE_AWAITING_OPERAND2 = 3,
    CALC_STATE_COMPUTING = 4,
    CALC_STATE_DONE = 5,
    CALC_STATE_ERROR = 6
} calcExecutionState;

int calc_transition_state(calcExecutionState *current, calcExecutionState next);
calcStatus calc(float num1, char operator, float num2, float *result);

#endif
