#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
static int doubling_naive(const int value) { return value * 2 > value; }
int main(int argc, char *argv[])
{
    const int value = (argc > 1) ? atoi(argv[1]) : INT_MAX / 2 + 1;
    printf("value %d: value * 2 > value is %d\n", value, doubling_naive(value));
    return 0;
}
