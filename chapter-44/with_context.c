#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define PRICE_COUNT 7

typedef bool (*predicate_ctx_t)(int value, const void *context);

struct price_range {
    int low;
    int high;
};

static size_t count_matching(const int values[], const size_t count,
                             const predicate_ctx_t test,
                             const void *const context)
{
    size_t matches = 0;

    for (size_t i = 0; i < count; i++) {
        if (test(values[i], context)) {
            matches++;
        }
    }
    return matches;
}

static bool is_at_least(const int value, const void *const context)
{
    const int *const limit = context;

    return value >= *limit;
}

static bool is_in_range(const int value, const void *const context)
{
    const struct price_range *const range = context;

    return value >= range->low && value <= range->high;
}

int main(void)
{
    const int prices[PRICE_COUNT] = { 450, 275, 600, 125, 300, 525, 350 };
    const int limit = 400;
    const struct price_range lunch = { 300, 500 };

    printf("at least %d: %zu\n", limit,
           count_matching(prices, PRICE_COUNT, is_at_least, &limit));
    printf("between %d and %d: %zu\n", lunch.low, lunch.high,
           count_matching(prices, PRICE_COUNT, is_in_range, &lunch));
    return EXIT_SUCCESS;
}
