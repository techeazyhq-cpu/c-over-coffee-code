#include <stdio.h>

#define COUNT 1000000

static long sum_local(void)
{
    int numbers[COUNT];
    long total = 0;

    for (int i = 0; i < COUNT; i++) {
        numbers[i] = 1;
    }
    for (int i = 0; i < COUNT; i++) {
        total += numbers[i];
    }
    return total;
}

int main(void)
{
    printf("total = %ld\n", sum_local());
    return 0;
}
