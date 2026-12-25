#include <stdio.h>

int main(void)
{
    double left = 0.0;
    double right = 0.0;
    char operator_char = '?';

    printf("Type: number operator number (for example 6 / 4): ");
    if (scanf("%lf %c %lf", &left, &operator_char, &right) != 3) {
        printf("That was not a calculation.\n");
        return 1;
    }

    switch (operator_char) {
    case '+':
        printf("%g\n", left + right);
        break;
    case '-':
        printf("%g\n", left - right);
        break;
    case '*':
        printf("%g\n", left * right);
        break;
    case '/':
        if (right == 0.0) {
            printf("cannot divide by zero\n");
            return 1;
        }
        printf("%g\n", left / right);
        break;
    default:
        printf("unknown operator '%c'\n", operator_char);
        return 1;
    }
    return 0;
}
