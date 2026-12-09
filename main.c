#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "calculator.h"

#define INPUT_BUF_SIZE 128
#define MAX_FSM_STEPS 16

static int read_line(char *buf, size_t size) {
    if (buf == NULL || size < 2) {
        return 0;
    }
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n' && !feof(stdin)) {
        int ch = 0;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* discard remainder of overlong line */
        }
        return 0;
    }
    return 1;
}

static int parse_float(const char *line, float *out) {
    if (line == NULL || out == NULL) {
        return 0;
    }
    char *endptr = NULL;
    errno = 0;
    float val = strtof(line, &endptr);
    if (endptr == line || errno == ERANGE || !isfinite(val)) {
        return 0;
    }
    while (*endptr != '\0') {
        if (!isspace((unsigned char)*endptr)) {
            return 0;
        }
        endptr++;
    }
    *out = val;
    return 1;
}

static int parse_operator(const char *line, char *out) {
    if (line == NULL || out == NULL) {
        return 0;
    }
    const char *p = line;
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '\0') {
        return 0;
    }
    char op = *p++;
    while (*p != '\0') {
        if (!isspace((unsigned char)*p)) {
            return 0;
        }
        p++;
    }
    *out = op;
    return 1;
}

int main(void) {
    float num1 = 0.0f;
    float num2 = 0.0f;
    char operator = '\0';
    float answer = 0.0f;
    char line[INPUT_BUF_SIZE];
    calcExecutionState state = CALC_STATE_INIT;
    int steps = 0;

    while (state != CALC_STATE_DONE && state != CALC_STATE_ERROR && steps < MAX_FSM_STEPS) {
        steps++;
        switch (state) {
        case CALC_STATE_INIT:
            if (!calc_transition_state(&state, CALC_STATE_AWAITING_OPERAND1)) {
                state = CALC_STATE_ERROR;
            }
            break;

        case CALC_STATE_AWAITING_OPERAND1:
            printf("What is the first number??: ");
            if (!read_line(line, sizeof(line)) || !parse_float(line, &num1)) {
                printf("[-] Error: Invalid input for first number.\n");
                calc_transition_state(&state, CALC_STATE_ERROR);
            } else {
                calc_transition_state(&state, CALC_STATE_AWAITING_OPERATOR);
            }
            break;

        case CALC_STATE_AWAITING_OPERATOR:
            printf("What is the operator:\n'+' for addition\n'-' for subtraction\n'/' for division\n'*' for multiplication\n'^' for power\n??: ");
            if (!read_line(line, sizeof(line)) || !parse_operator(line, &operator)) {
                printf("[-] Error: Failed to read operator.\n");
                calc_transition_state(&state, CALC_STATE_ERROR);
            } else {
                calc_transition_state(&state, CALC_STATE_AWAITING_OPERAND2);
            }
            break;

        case CALC_STATE_AWAITING_OPERAND2:
            printf("What is the second number??: ");
            if (!read_line(line, sizeof(line)) || !parse_float(line, &num2)) {
                printf("[-] Error: Invalid input for second number.\n");
                calc_transition_state(&state, CALC_STATE_ERROR);
            } else {
                calc_transition_state(&state, CALC_STATE_COMPUTING);
            }
            break;

        case CALC_STATE_COMPUTING: {
            calcStatus status = calc(num1, operator, num2, &answer);
            if (status == CALC_SUCCESS) {
                printf("Result: %g %c %g = %g\n", num1, operator, num2, answer);
                calc_transition_state(&state, CALC_STATE_DONE);
            } else if (status == CALC_ERR_DIV_BY_ZERO) {
                printf("You can't divide by Zero!\n");
                calc_transition_state(&state, CALC_STATE_ERROR);
            } else if (status == CALC_ERR_INVALID_OPERATOR) {
                if (isprint((unsigned char)operator)) {
                    printf("Invalid operator!: %c\n", operator);
                } else {
                    printf("Invalid operator!\n");
                }
                calc_transition_state(&state, CALC_STATE_ERROR);
            } else if (status == CALC_ERR_INVALID_OPERAND) {
                printf("[-] Error: Operands must be finite numbers.\n");
                calc_transition_state(&state, CALC_STATE_ERROR);
            } else if (status == CALC_ERR_MATH_OVERFLOW) {
                printf("[-] Error: Calculation overflow or domain error.\n");
                calc_transition_state(&state, CALC_STATE_ERROR);
            } else {
                printf("[-] Internal computation error.\n");
                calc_transition_state(&state, CALC_STATE_ERROR);
            }
            break;
        }

        case CALC_STATE_DONE:
        case CALC_STATE_ERROR:
        default:
            state = CALC_STATE_ERROR;
            break;
        }
    }

    return (state == CALC_STATE_DONE) ? 0 : 1;
}
