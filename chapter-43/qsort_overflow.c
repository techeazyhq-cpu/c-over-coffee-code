#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define VALUE_COUNT 5

/* overflow risk: "left minus right" can exceed int. */
static int compare_by_subtraction(const void *const first,
                                  const void *const second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    return left - right;
}

int main(void)
{
    int values[VALUE_COUNT] = { INT_MAX, -5, 3, INT_MIN, 0 };

    qsort(values, VALUE_COUNT, sizeof values[0], compare_by_subtraction);
    for (size_t i = 0; i < VALUE_COUNT; i++) {
        printf("%d\n", values[i]);
    }
    return EXIT_SUCCESS;
}
