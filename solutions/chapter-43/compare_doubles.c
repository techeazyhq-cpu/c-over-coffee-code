/* Exercise 34: ascending order for doubles, with every nan at the end. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define VALUE_COUNT 9

static int compare_doubles(const void *const first, const void *const second)
{
    const double left = *(const double *)first;
    const double right = *(const double *)second;
    const int left_is_nan = isnan(left);
    const int right_is_nan = isnan(right);

    if (left_is_nan || right_is_nan) {
        return left_is_nan - right_is_nan;     /* a nan is bigger than all */
    }
    return (left > right) - (left < right);
}

int main(void)
{
    double values[VALUE_COUNT] = { 3.5, NAN, 1.25, 9.0, NAN, -2.0, 7.75, 0.5, -0.0 };

    qsort(values, VALUE_COUNT, sizeof values[0], compare_doubles);
    for (size_t i = 0; i < VALUE_COUNT; i++) {
        printf("%g ", values[i]);
    }
    putchar('\n');

    /* Check: every number is <= the next, and all nans come last. */
    int sorted = 1;
    int seen_nan = 0;

    for (size_t i = 0; i < VALUE_COUNT; i++) {
        if (isnan(values[i])) {
            seen_nan = 1;
        } else if (seen_nan || (i > 0 && values[i - 1] > values[i])) {
            sorted = 0;
        }
    }
    printf("sorted with nans last: %s\n", sorted ? "yes" : "NO");
    return sorted ? EXIT_SUCCESS : EXIT_FAILURE;
}
