#include <stdio.h>

/* The safe way: an ordinary function that takes an array and a count. */
static int sum_array(const size_t count, const int values[])
{
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

/* The macro builds a temporary array from the arguments and lets the
 * compiler count them. No `count` argument for a human to get wrong. */
#define SUM(...)                                                     \
    sum_array(sizeof((const int[]){ __VA_ARGS__ }) / sizeof(int),    \
              (const int[]){ __VA_ARGS__ })

int main(void)
{
    printf("SUM(10, 20, 30)   = %d\n", SUM(10, 20, 30));
    printf("SUM(5)            = %d\n", SUM(5));
    printf("SUM(1, 2, ... 10) = %d\n", SUM(1, 2, 3, 4, 5, 6, 7, 8, 9, 10));
    return 0;
}
