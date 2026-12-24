#include <stdio.h>

#define LIMIT 10000000L

static long sum_to(const long n, const long total)
{
    if (n == 0) {
        return total;
    }
    return sum_to(n - 1, total + n);
}

int main(void)
{
    printf("sum = %ld\n", sum_to(LIMIT, 0));
    return 0;
}
