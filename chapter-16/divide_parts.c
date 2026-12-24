#include <stdio.h>

/* Returns 0 on success, -1 if the answer cannot be given. */
int divide_parts(const int dividend, const int divisor, int *quotient, int *remainder)
{
    if (quotient == NULL || remainder == NULL) {
        return -1;
    }
    if (divisor == 0) {
        return -1;
    }
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
    return 0;
}

int main(void)
{
    int whole_cups = 0;
    int left_over = 0;

    if (divide_parts(17, 5, &whole_cups, &left_over) == 0) {
        printf("17 cups into trays of 5: %d full trays, %d cups left\n", whole_cups, left_over);
    }

    if (divide_parts(17, 0, &whole_cups, &left_over) != 0) {
        printf("A tray size of 0 cannot be used.\n");
    }

    if (divide_parts(17, 5, NULL, &left_over) != 0) {
        printf("A blank slip was refused.\n");
    }
    return 0;
}
