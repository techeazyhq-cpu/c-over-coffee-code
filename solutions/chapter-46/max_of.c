#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

/* The biggest of `count` ints. For count <= 0 there is no biggest value:
 * the function returns INT_MIN, which is the "identity" for a maximum, and
 * the caller must check the count before trusting the answer. */
static int max_of(const int count, ...)
{
    va_list values;
    va_start(values, count);

    int biggest = INT_MIN;
    for (int i = 0; i < count; i++) {
        const int value = va_arg(values, int);

        if (value > biggest) {
            biggest = value;
        }
    }
    va_end(values);
    return biggest;
}

int main(void)
{
    printf("max_of(4, 350, 275, 450, 300) = %d\n", max_of(4, 350, 275, 450, 300));
    printf("max_of(2, -5, -9)             = %d\n", max_of(2, -5, -9));
    printf("max_of(1, 7)                  = %d\n", max_of(1, 7));
    printf("max_of(0)                     = %d (INT_MIN: no values)\n", max_of(0));
    return EXIT_SUCCESS;
}
