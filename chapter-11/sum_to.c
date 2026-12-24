#include <stdio.h>

static int sum_to(const int limit)
{
    int total = 0;

    for (int number = 1; number <= limit; number++) {
        total += number;
    }
    return total;
}

static int sum_by_formula(const int limit)
{
    return limit * (limit + 1) / 2;
}

int main(void)
{
    printf("Loop:    1 + 2 + ... + 100 = %d\n", sum_to(100));
    printf("Formula: 1 + 2 + ... + 100 = %d\n", sum_by_formula(100));
    return 0;
}
