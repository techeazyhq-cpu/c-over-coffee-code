#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

/* Returns true and stores the sum when it fits; returns false otherwise. */
static bool add_checked(const int left, const int right, int *const sum)
{
    if (right > 0 && left > INT_MAX - right) {
        return false;
    }
    if (right < 0 && left < INT_MIN - right) {
        return false;
    }
    *sum = left + right;
    return true;
}

/* The same job with the compiler's help (GCC 5+ and Clang 3.8+). */
static bool add_builtin(const int left, const int right, int *const sum)
{
    return !__builtin_add_overflow(left, right, sum);
}

static void report(const int left, const int right)
{
    int sum = 0;

    if (add_checked(left, right, &sum)) {
        printf("%d + %d = %d\n", left, right, sum);
    } else {
        printf("%d + %d does not fit in an int\n", left, right);
    }
}

int main(void)
{
    int sum = 0;

    report(100, 23);
    report(INT_MAX, 1);
    report(INT_MIN, -1);
    report(INT_MIN, INT_MAX);
    printf("builtin agrees: %d %d\n", add_builtin(INT_MAX, 1, &sum),
           add_builtin(1, 2, &sum));
    return 0;
}
