#include <stdio.h>
#include <stdlib.h>

static long sum_first(const int count)
{
    int cups[count];            /* variable length array, on the stack */
    long total = 0;

    for (int i = 0; i < count; i++) {
        cups[i] = 1;
        total += cups[i];
    }
    return total;
}

int main(int argc, char *argv[])
{
    const int count = (argc > 1) ? atoi(argv[1]) : 10;

    printf("sum = %ld\n", sum_first(count));
    return 0;
}
