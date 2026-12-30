#include <stdio.h>

static int average_whole(const int first, const int second)
{
    return (first + second) / 2;
}

static double average_exact(const int first, const int second)
{
    return (first + second) / 2.0;
}

int main(void)
{
    printf("average of 7 and 8, whole: %d\n", average_whole(7, 8));
    printf("average of 7 and 8, exact: %.1f\n", average_exact(7, 8));
    return 0;
}
