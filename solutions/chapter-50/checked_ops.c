/* Exercise 24: subtract_checked, negate_checked and abs_checked for int.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion */
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

static bool subtract_checked(const int left, const int right, int *const difference)
{
    if (right > 0 && left < INT_MIN + right) {
        return false;
    }
    if (right < 0 && left > INT_MAX + right) {
        return false;
    }
    *difference = left - right;
    return true;
}

/* -INT_MIN does not fit, because the range has one more negative value. */
static bool negate_checked(const int value, int *const negated)
{
    if (value == INT_MIN) {
        return false;
    }
    *negated = -value;
    return true;
}

static bool abs_checked(const int value, int *const magnitude)
{
    if (value >= 0) {
        *magnitude = value;
        return true;
    }
    return negate_checked(value, magnitude);
}

static void test_subtract(const int left, const int right)
{
    int result = 0;

    if (subtract_checked(left, right, &result)) {
        printf("%d - %d = %d\n", left, right, result);
    } else {
        printf("%d - %d does not fit\n", left, right);
    }
}

static void test_unary(const char name[const], const int value,
                       bool (*const function)(const int, int *const))
{
    int result = 0;

    if (function(value, &result)) {
        printf("%s(%d) = %d\n", name, value, result);
    } else {
        printf("%s(%d) does not fit\n", name, value);
    }
}

int main(void)
{
    test_subtract(10, 3);
    test_subtract(INT_MIN, 1);
    test_subtract(INT_MAX, -1);
    test_subtract(-1, INT_MIN);
    test_subtract(0, INT_MIN);
    test_subtract(INT_MIN, INT_MIN);
    test_unary("negate", INT_MAX, negate_checked);
    test_unary("negate", INT_MIN, negate_checked);
    test_unary("negate", INT_MIN + 1, negate_checked);
    test_unary("abs", -5, abs_checked);
    test_unary("abs", INT_MIN, abs_checked);
    test_unary("abs", INT_MIN + 1, abs_checked);
    return 0;
}
