#include <math.h>
#include <stddef.h>
#include "calculator.h"

calcStatus calc(float num1, char operator, float num2, float *result) {
    if (result == NULL) {
        return CALC_ERR_NULL_POINTER;
    }

    calcStatus final_status = CALC_ERR_INVALID_OPERATOR;

    switch (operator) {
    case '+':
        *result = num1 + num2;
        final_status = CALC_SUCCESS;
        break;
    case '-':
        *result = num1 - num2;
        final_status = CALC_SUCCESS;
        break;
    case '/':
        if (num2 == 0.0f) {
            final_status = CALC_ERR_DIV_BY_ZERO;
        } else {
            *result = num1 / num2;
            final_status = CALC_SUCCESS;
        }
        break;
    case '*':
        *result = num1 * num2;
        final_status = CALC_SUCCESS;
        break;
    case '^':
        *result = powf(num1, num2);
        final_status = CALC_SUCCESS;
        break;
    default:
        break;
    }

    return final_status;
}
