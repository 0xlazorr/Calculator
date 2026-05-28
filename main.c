#include <stdio.h>
#include "calculator.h"

int main(void){
float num1, num2, result; char operator;
float answer = 0;

printf("What is the first number??: ");
scanf("%f", &num1);
printf("What is the operator:\n'+' for addition\n'-' for subtraction\n'/' for division\n'*'for multiplication\n'^' for power\n??: ");
scanf(" %c", &operator);
printf("What is the second number??: ");
scanf("%f", &num2);

calcStatus status = calc(num1, operator, num2, &answer);

if(status == CALC_SUCCESS){
    printf("Result: %g %c %g = %g\n", num1, operator, num2, answer);
}
else if(status == CALC_ERR_DIV_BY_ZERO){
    printf("You can't divide by Zero!\n");
}
else if(status == CALC_ERR_INVALID_OPERATOR){
    printf("Invalid operator!: %c\n", operator);
}

return 0;

}