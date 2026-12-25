/* Exercise 21: multiply_checked in the style of add_checked.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion */
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

/* Returns true and stores the product when it fits; false otherwise.
   Every test happens BEFORE the multiplication. */
static bool multiply_checked(const int left, const int right, int *const product)
{
    if (left > 0) {
        if (right > 0) {
            if (left > INT_MAX / right) {
                return false;
            }
        } else if (right < INT_MIN / left) {
            return false;
        }
    } else if (right > 0) {
        if (left < INT_MIN / right) {
            return false;
        }
    } else if (left != 0 && right < INT_MAX / left) {
        return false;
    }
    *product = left * right;
    return true;
}

static void report(const int left, const int right)
{
    int product = 0;

    if (multiply_checked(left, right, &product)) {
        printf("%d * %d = %d\n", left, right, product);
    } else {
        printf("%d * %d does not fit in an int\n", left, right);
    }
}

int main(void)
{
    report(6, 7);
    report(INT_MAX, 2);
    report(INT_MIN, -1);
    report(0, INT_MAX);
    report(INT_MIN, 1);
    report(INT_MAX, -1);
    report(-3, -4);
    report(65536, 32768);
    return 0;
}
