#include <math.h>
#include <stddef.h>
#include "calculator.h"

int calc_transition_state(calcExecutionState *current, calcExecutionState next) {
    if (current == NULL) {
        return 0;
    }

    int allowed = 0;
    switch (*current) {
    case CALC_STATE_INIT:
        allowed = (next == CALC_STATE_AWAITING_OPERAND1 || next == CALC_STATE_ERROR);
        break;
    case CALC_STATE_AWAITING_OPERAND1:
        allowed = (next == CALC_STATE_AWAITING_OPERATOR || next == CALC_STATE_ERROR);
        break;
    case CALC_STATE_AWAITING_OPERATOR:
        allowed = (next == CALC_STATE_AWAITING_OPERAND2 || next == CALC_STATE_ERROR);
        break;
    case CALC_STATE_AWAITING_OPERAND2:
        allowed = (next == CALC_STATE_COMPUTING || next == CALC_STATE_ERROR);
        break;
    case CALC_STATE_COMPUTING:
        allowed = (next == CALC_STATE_DONE || next == CALC_STATE_ERROR);
        break;
    case CALC_STATE_DONE:
    case CALC_STATE_ERROR:
    default:
        allowed = 0;
        break;
    }

    if (allowed) {
        *current = next;
        return 1;
    }
    return 0;
}

calcStatus calc(float num1, char operator, float num2, float *result) {
    if (result == NULL) {
        return CALC_ERR_NULL_POINTER;
    }

    if (!isfinite(num1) || !isfinite(num2)) {
        return CALC_ERR_INVALID_OPERAND;
    }

    float computed = 0.0f;

    switch (operator) {
    case '+':
        computed = num1 + num2;
        break;
    case '-':
        computed = num1 - num2;
        break;
    case '/':
        if (num2 == 0.0f) {
            return CALC_ERR_DIV_BY_ZERO;
        }
        computed = num1 / num2;
        break;
    case '*':
        computed = num1 * num2;
        break;
    case '^':
        if (num1 == 0.0f && num2 < 0.0f) {
            return CALC_ERR_DIV_BY_ZERO;
        }
        computed = powf(num1, num2);
        break;
    default:
        return CALC_ERR_INVALID_OPERATOR;
    }

    if (!isfinite(computed)) {
        return CALC_ERR_MATH_OVERFLOW;
    }

    *result = computed;
    return CALC_SUCCESS;
}
