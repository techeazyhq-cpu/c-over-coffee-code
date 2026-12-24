#include <stdio.h>

int main(void)
{
    int count = 3;

    printf(" 1: 10 / 3             = %d\n", 10 / 3);
    printf(" 2: 10 %% 3             = %d\n", 10 % 3);
    printf(" 3: 10 / 4.0           = %.2f\n", 10 / 4.0);
    printf(" 4: 2 + 3 * 4 - 1      = %d\n", 2 + 3 * 4 - 1);
    printf(" 5: (2 + 3) * (4 - 1)  = %d\n", (2 + 3) * (4 - 1));
    printf(" 6: -9 / 4             = %d\n", -9 / 4);
    printf(" 7: -9 %% 4             = %d\n", -9 % 4);
    printf(" 8: 5 > 3 && 2 > 4     = %d\n", 5 > 3 && 2 > 4);
    printf(" 9: !0 + !5            = %d\n", !0 + !5);
    printf("10: count++ * 2        = %d\n", count++ * 2);
    printf("    count afterwards   = %d\n", count);
    return 0;
}
