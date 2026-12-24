#include <stdio.h>

int main(void)
{
    const float big_float = 16777216.0f;      /* 2 to the power 24 */
    const double big_double = 16777216.0;

    printf("big_float       = %.1f\n", big_float);
    printf("big_float + 1   = %.1f\n", big_float + 1.0f);
    printf("big_float + 2   = %.1f\n", big_float + 2.0f);
    printf("as double, + 1  = %.1f\n", big_double + 1.0);
    return 0;
}
