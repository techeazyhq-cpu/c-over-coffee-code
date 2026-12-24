#include <limits.h>
#include <stdio.h>

static int will_overflow_naive(const int value)
{
    return value + 1 < value;
}

static int will_overflow_safe(const int value)
{
    return value == INT_MAX;
}

int main(void)
{
    printf("naive check for INT_MAX: %d\n", will_overflow_naive(INT_MAX));
    printf("safe  check for INT_MAX: %d\n", will_overflow_safe(INT_MAX));
    printf("naive check for 5:       %d\n", will_overflow_naive(5));
    return 0;
}
