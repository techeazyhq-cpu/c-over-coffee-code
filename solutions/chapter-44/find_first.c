#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define CHEAP_LIMIT_CENTS 350

static size_t find_first(const int values[], const size_t count,
                         bool (*const test)(int))
{
    for (size_t i = 0; i < count; i++) {
        if (test(values[i])) {
            return i;
        }
    }
    return count;
}

static bool is_cheap(const int cents)
{
    return cents <= CHEAP_LIMIT_CENTS;
}

static bool is_free(const int cents)
{
    return cents == 0;
}

static void report(const char label[], const size_t index, const size_t count)
{
    if (index == count) {
        printf("%s: none\n", label);
    } else {
        printf("%s: index %zu\n", label, index);
    }
}

int main(void)
{
    const int prices[] = { 450, 520, 300, 350, 600 };
    const size_t count = sizeof prices / sizeof prices[0];

    report("first cheap", find_first(prices, count, is_cheap), count);
    report("first free", find_first(prices, count, is_free), count);
    report("empty array", find_first(prices, 0, is_cheap), 0);
    return EXIT_SUCCESS;
}
