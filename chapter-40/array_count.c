#include <stdio.h>

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

static void print_count(const int prices[])
{
    printf("inside function: %zu\n", ARRAY_COUNT(prices));
}

int main(void)
{
    const int prices[] = { 120, 180, 200, 250, 90 };

    printf("in main: %zu\n", ARRAY_COUNT(prices));
    print_count(prices);
    return 0;
}
