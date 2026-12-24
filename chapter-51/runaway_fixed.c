#include <stdio.h>

static long sum_to(const long n)
{
    if (n <= 0) {
        return 0;
    }
    return n + sum_to(n - 1);
}

int main(void)
{
    printf("sum_to(4)  = %ld\n", sum_to(4));
    printf("sum_to(-1) = %ld\n", sum_to(-1));
    return 0;
}
