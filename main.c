#include <stdio.h>
#include "calculator.h"

int main(void) {
    float num1 = 0.0f;
    float num2 = 0.0f;
    char operator = '\0';
    float answer = 0.0f;
    calcExecutionState state = CALC_STATE_INIT;

    state = CALC_STATE_AWAITING_OPERAND1;
    printf("What is the first number??: ");
    if (scanf("%f", &num1) != 1) {
        printf("[-] Error: Invalid input for first number.\n");
        return 1;
    }

    state = CALC_STATE_AWAITING_OPERATOR;
    printf("What is the operator:\n'+' for addition\n'-' for subtraction\n'/' for division\n'*' for multiplication\n'^' for power\n??: ");
    if (scanf(" %c", &operator) != 1) {
        printf("[-] Error: Failed to read operator.\n");
        return 1;
    }

    state = CALC_STATE_AWAITING_OPERAND2;
    printf("What is the second number??: ");
    if (scanf("%f", &num2) != 1) {
        printf("[-] Error: Invalid input for second number.\n");
        return 1;
    }

    state = CALC_STATE_COMPUTING;
    calcStatus status = calc(num1, operator, num2, &answer);

    if (status == CALC_SUCCESS) {
        state = CALC_STATE_DONE;
        printf("Result: %g %c %g = %g\n", num1, operator, num2, answer);
    } else if (status == CALC_ERR_DIV_BY_ZERO) {
        state = CALC_STATE_ERROR;
        printf("You can't divide by Zero!\n");
    } else if (status == CALC_ERR_INVALID_OPERATOR) {
        state = CALC_STATE_ERROR;
        printf("Invalid operator!: %c\n", operator);
    } else {
        state = CALC_STATE_ERROR;
        printf("[-] Internal computation error.\n");
    }

    return (state == CALC_STATE_DONE) ? 0 : 1;
}
