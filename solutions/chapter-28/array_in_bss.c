#include <stdio.h>

#define COUNT 1000000

static int numbers[COUNT];

static long sum_static(void)
{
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
    printf("total = %ld\n", sum_static());
    return 0;
}
