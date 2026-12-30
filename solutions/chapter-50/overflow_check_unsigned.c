#include <limits.h>
#include <stdio.h>

static int will_overflow_after_add(const unsigned int value)
{
    return value + 1 < value;
}

static int will_overflow_before_add(const unsigned int value)
{
    return value == UINT_MAX;
}

int main(void)
{
    printf("after-add check for UINT_MAX:  %d\n",
           will_overflow_after_add(UINT_MAX));
    printf("before-add check for UINT_MAX: %d\n",
           will_overflow_before_add(UINT_MAX));
    printf("after-add check for 5:        %d\n", will_overflow_after_add(5u));
    return 0;
}
