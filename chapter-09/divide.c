#include <stdio.h>

int main(void)
{
    const double half_wrong = 7 / 2;

    printf("7 / 2          = %d\n", 7 / 2);
    printf("7 %% 2          = %d\n", 7 % 2);
    printf("7 / 2.0        = %.1f\n", 7 / 2.0);
    printf("(double)7 / 2  = %.1f\n", (double)7 / 2);
    printf("(double)(7 / 2)= %.1f\n", (double)(7 / 2));
    printf("half_wrong     = %.1f\n", half_wrong);
    printf("-7 / 2         = %d\n", -7 / 2);
    printf("-7 %% 2         = %d\n", -7 % 2);
    return 0;
}
