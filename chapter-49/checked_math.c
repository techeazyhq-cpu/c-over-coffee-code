#include <limits.h>
#include <stdckdint.h>
#include <stdio.h>

int main(void)
{
    int total = 0;

    if (ckd_add(&total, INT_MAX, 1)) {
        printf("overflow caught; total holds the wrapped value %d\n", total);
    }
    if (!ckd_mul(&total, 1200, 35)) {
        printf("1200 * 35 = %d\n", total);
    }
    return 0;
}
