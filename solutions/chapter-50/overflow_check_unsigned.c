#include <limits.h>
#include <stdio.h>

static int will_overflow_naive(const unsigned int value)
{
    return value + 1 < value;
}

static int will_overflow_safe(const unsigned int value)
{
    return value == UINT_MAX;
}

int main(void)
{
    printf("naive check for UINT_MAX: %d\n", will_overflow_naive(UINT_MAX));
    printf("safe  check for UINT_MAX: %d\n", will_overflow_safe(UINT_MAX));
    printf("naive check for 5:       %d\n", will_overflow_naive(5u));
    return 0;
}
