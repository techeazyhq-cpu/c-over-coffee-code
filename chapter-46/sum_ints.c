#include <stdarg.h>
#include <stdio.h>

/* Adds up `count` ints. The count is the note on the order slip. */
static int sum_ints(const int count, ...)
{
    va_list dishes;
    va_start(dishes, count);

    int total = 0;
    for (int i = 0; i < count; i++) {
        total += va_arg(dishes, int);
    }

    va_end(dishes);
    return total;
}

int main(void)
{
    printf("sum_ints(3, 10, 20, 30)  = %d\n", sum_ints(3, 10, 20, 30));
    printf("sum_ints(1, 99)          = %d\n", sum_ints(1, 99));
    printf("sum_ints(0)              = %d\n", sum_ints(0));
    printf("sum_ints(7, 1 .. 7)      = %d\n", sum_ints(7, 1, 2, 3, 4, 5, 6, 7));
    return 0;
}
