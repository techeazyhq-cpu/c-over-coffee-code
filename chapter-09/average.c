#include <stdio.h>

static int average_wrong(const int first, const int second)
{
    return (first + second) / 2;
}

static double average_right(const int first, const int second)
{
    return (first + second) / 2.0;
}

int main(void)
{
    printf("average of 7 and 8, wrong: %d\n", average_wrong(7, 8));
    printf("average of 7 and 8, right: %.1f\n", average_right(7, 8));
    return 0;
}
