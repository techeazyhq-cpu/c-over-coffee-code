#include <stdarg.h>
#include <stdio.h>

static int sum_ints(const int count, ...)
{
    va_list dishes;
    va_start(dishes, count);

    int total = 0;
    for (int i = 0; i < count; i++) {
        const int value = va_arg(dishes, int);
        printf("  read dish %d: %d\n", i + 1, value);
        total += value;
    }

    va_end(dishes);
    return total;
}

int main(void)
{
    printf("Said 5, passed 3:\n");
    const int total = sum_ints(5, 10, 20, 30);
    printf("total = %d (should be 60)\n", total);
    return 0;
}
