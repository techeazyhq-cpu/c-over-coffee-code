#include <stdio.h>

static int noisy(const char name[], const int value)
{
    printf("  (%s is evaluated)\n", name);
    return value;
}

int main(void)
{
    const int first = 4;
    const int second = 2;

    printf("first = %d, second = %d\n", first, second);
    printf("first &  second = %d\n", first & second);
    printf("first && second = %d\n", first && second);
    printf("first |  second = %d\n", first | second);
    printf("first || second = %d\n", first || second);

    puts("\nWith the bitwise operator:");
    const int bitwise = noisy("left", 0) & noisy("right", 1);
    printf("  result = %d\n", bitwise);

    puts("With the logical operator:");
    const int logical = noisy("left", 0) && noisy("right", 1);
    printf("  result = %d\n", logical);
    return 0;
}
