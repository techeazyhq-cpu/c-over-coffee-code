#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define PRICE_COUNT 5
#define CHEAP_LIMIT_CENTS 400
#define TAX_PERCENT 8

typedef int (*transform_t)(int);
typedef bool (*predicate_t)(int);
typedef void (*visit_t)(int);

static void apply_to_all(int values[], const size_t count,
                         const transform_t transform)
{
    for (size_t i = 0; i < count; i++) {
        values[i] = transform(values[i]);
    }
}

static size_t count_if(const int values[], const size_t count,
                       const predicate_t test)
{
    size_t matches = 0;

    for (size_t i = 0; i < count; i++) {
        if (test(values[i])) {
            matches++;
        }
    }
    return matches;
}

static void for_each(const int values[], const size_t count,
                     const visit_t visit)
{
    for (size_t i = 0; i < count; i++) {
        visit(values[i]);
    }
}

static int add_tax(const int cents)
{
    return cents + cents * TAX_PERCENT / 100;
}

static int half_price(const int cents)
{
    return cents / 2;
}

static bool is_cheap(const int cents)
{
    return cents < CHEAP_LIMIT_CENTS;
}

static void print_price(const int cents)
{
    printf("  $%d.%02d\n", cents / 100, cents % 100);
}

int main(void)
{
    int prices[PRICE_COUNT] = { 450, 520, 300, 350, 600 };

    puts("shelf prices:");
    for_each(prices, PRICE_COUNT, print_price);
    printf("cheap ones: %zu\n", count_if(prices, PRICE_COUNT, is_cheap));

    apply_to_all(prices, PRICE_COUNT, add_tax);
    puts("with tax:");
    for_each(prices, PRICE_COUNT, print_price);

    apply_to_all(prices, PRICE_COUNT, half_price);
    puts("happy hour (half of the taxed price):");
    for_each(prices, PRICE_COUNT, print_price);
    printf("cheap ones: %zu\n", count_if(prices, PRICE_COUNT, is_cheap));
    return EXIT_SUCCESS;
}
