#include <limits.h>
#include <stdio.h>

static int will_overflow_after_add(const int value)
{
    return value + 1 < value;
}

static int will_overflow_before_add(const int value)
{
    return value == INT_MAX;
}

int main(void)
{
    printf("after-add check for INT_MAX:  %d\n",
           will_overflow_after_add(INT_MAX));
    printf("before-add check for INT_MAX: %d\n",
           will_overflow_before_add(INT_MAX));
    printf("after-add check for 5:        %d\n", will_overflow_after_add(5));
    return 0;
}
