#include <math.h>
#include "calculator.h"


calcStatus calc(float num1, char operator, float num2, float *result){

    calcStatus final_status = CALC_ERR_INVALID_OPERATOR;

    switch(operator){
    case '+':
        *result = num1 + num2;
        final_status = CALC_SUCCESS;
        break;
    case '-':
        *result = num1 - num2;
        final_status = CALC_SUCCESS;
        break;
    case '/':
        if(num2 == 0){
            final_status = CALC_ERR_DIV_BY_ZERO;
        }
        else{
            *result = num1/num2;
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