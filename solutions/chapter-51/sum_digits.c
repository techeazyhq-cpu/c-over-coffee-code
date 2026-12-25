/* Exercise 31: digit_sum has a deliberate bug. Hand it to a friend and let
   them find it with GDB only.  Build: gcc -std=c11 -Wall -Wextra -g -O0 */
#include <stdio.h>

static int digit_sum(const int number)
{
    int rest = number;
    int total = 0;

    while (rest > 0) {                 /* BUG: a negative number never enters */
        total += rest % 10;
        rest /= 10;
    }
    return total;
}

int main(void)
{
    printf("digit_sum(1234) = %d\n", digit_sum(1234));
    printf("digit_sum(-567) = %d\n", digit_sum(-567));
    return 0;
}
