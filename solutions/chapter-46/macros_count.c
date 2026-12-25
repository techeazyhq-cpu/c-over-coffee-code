#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int max_of_array(const size_t count, const int values[])
{
    int biggest = values[0];                /* the macro gives at least one */

    for (size_t i = 1; i < count; i++) {
        if (values[i] > biggest) {
            biggest = values[i];
        }
    }
    return biggest;
}

/* Builds a temporary array (a compound literal) from the arguments, so the
 * compiler counts them. At least one value is required. */
#define MAX_OF(...)                                                      \
    max_of_array(sizeof((const int[]){ __VA_ARGS__ }) / sizeof(int),     \
                 (const int[]){ __VA_ARGS__ })

/* Counts 1 to 8 arguments. The list is padded with 8, 7, ... 1, so the
 * number that lands in the "N" place is the count. */
#define COUNT_ARGS_PICK(a1, a2, a3, a4, a5, a6, a7, a8, N, ...) N
#define COUNT_ARGS(...) \
    COUNT_ARGS_PICK(__VA_ARGS__, 8, 7, 6, 5, 4, 3, 2, 1, 0)

int main(void)
{
    printf("MAX_OF(350, 275, 450, 300) = %d\n", MAX_OF(350, 275, 450, 300));
    printf("MAX_OF(-5)                 = %d\n", MAX_OF(-5));
    printf("MAX_OF(-5, -9, -1)         = %d\n", MAX_OF(-5, -9, -1));

    printf("COUNT_ARGS(a)              = %d\n", COUNT_ARGS(a));
    printf("COUNT_ARGS(a, b, c)        = %d\n", COUNT_ARGS(a, b, c));
    printf("COUNT_ARGS(1,2,3,4,5,6,7,8)= %d\n", COUNT_ARGS(1, 2, 3, 4, 5, 6, 7, 8));
    return EXIT_SUCCESS;
}
