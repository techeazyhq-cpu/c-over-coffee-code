#include <stdio.h>

int main(void)
{
    const double half_truncated = 7 / 2;

    printf("7 / 2          = %d\n", 7 / 2);
    printf("7 %% 2          = %d\n", 7 % 2);
    printf("7 / 2.0        = %.1f\n", 7 / 2.0);
    printf("(double)7 / 2  = %.1f\n", (double)7 / 2);
    printf("(double)(7 / 2)= %.1f\n", (double)(7 / 2));
    printf("half_truncated = %.1f\n", half_truncated);
    printf("-7 / 2         = %d\n", -7 / 2);
    printf("-7 %% 2         = %d\n", -7 % 2);
    return 0;
}
