#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int reduce(const int values[], const size_t count, const int start,
                  int (*const combine)(int, int))
{
    int result = start;

    for (size_t i = 0; i < count; i++) {
        result = combine(result, values[i]);
    }
    return result;
}

static int add(const int left, const int right)
{
    return left + right;
}

static int larger(const int left, const int right)
{
    return left > right ? left : right;
}

int main(void)
{
    const int prices[] = { 450, 520, 300, 350, 600 };
    const size_t count = sizeof prices / sizeof prices[0];

    printf("sum     = %d\n", reduce(prices, count, 0, add));
    printf("largest = %d\n", reduce(prices, count, INT_MIN, larger));
    printf("empty   = %d\n", reduce(prices, 0, INT_MIN, larger));
    return EXIT_SUCCESS;
}
