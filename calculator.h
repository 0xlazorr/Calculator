#ifndef CALCULATOR_H
#define CALCULATOR_H

typedef enum{
CALC_SUCCESS,
CALC_ERR_DIV_BY_ZERO,
CALC_ERR_INVALID_OPERATOR
}calcStatus;

calcStatus calc(float num1, char operator, float num2, float *result);

#endif