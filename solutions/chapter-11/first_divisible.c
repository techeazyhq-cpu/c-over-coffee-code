#include <stdio.h>

/* With break. The divisor must not be 0 (see Chapter 9). */
static int first_divisible_with_break(const int start, const int divisor)
{
    int number = start;

    for (;;) {
        if (number % divisor == 0) {
            break;
        }
        number++;
    }
    return number;
}

/* Without break: the loop condition does the stopping. */
static int first_divisible_no_break(const int start, const int divisor)
{
    int number = start;

    while (number % divisor != 0) {
        number++;
    }
    return number;
}

int main(void)
{
    printf("%d %d\n", first_divisible_with_break(100, 7),
           first_divisible_no_break(100, 7));
    printf("%d %d\n", first_divisible_with_break(98, 7),
           first_divisible_no_break(98, 7));
    return 0;
}
