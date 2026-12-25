#include <stdio.h>

#define LIMIT 10000000L

static long sum_loop(const long n)
{
    long total = 0;

    for (long i = 1; i <= n; i++) {
        total += i;
    }
    return total;
}

int main(void)
{
    printf("sum = %ld\n", sum_loop(LIMIT));
    return 0;
}
