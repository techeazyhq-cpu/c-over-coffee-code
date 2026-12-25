/* Exercise 33: average that cannot overflow and cannot divide by zero.
   The sum is a long long (at most about 4 billion ints of 2^31 fit before
   it could wrap) and an empty array has its own answer.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -fsanitize=undefined */
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

static bool average(const int values[const], const size_t count, double *const result)
{
    if (count == 0) {
        return false;                         /* no average of nothing */
    }
    long long sum = 0;

    for (size_t index = 0; index < count; index++) {
        sum += values[index];
    }
    *result = (double)sum / (double)count;
    return true;
}

static void show(const char label[const], const int values[const], const size_t count)
{
    double result = 0.0;

    if (average(values, count, &result)) {
        printf("%-12s %.1f\n", label, result);
    } else {
        printf("%-12s no values\n", label);
    }
}

int main(void)
{
    const int cups[] = {12, 7, 9, 15, 11};
    const int big[] = {INT_MAX, INT_MAX, INT_MAX, INT_MAX};
    const int none[1] = {0};

    show("cups", cups, sizeof cups / sizeof cups[0]);
    show("four INT_MAX", big, sizeof big / sizeof big[0]);
    show("empty", none, 0);
    return 0;
}
