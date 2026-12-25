#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PRICE_COUNT 5
#define LATTE 1
#define MOCHA 2

/* both consts are fine. The slip is a copy, and the prices are
   only read. */
static void print_menu(const int *const prices, const size_t count)
{
    for (size_t i = 0; i < count; i++) {
        printf("%d\n", prices[i]);
    }
}

/* trying prices[0] = 0; here gives
   "assignment of read-only location". */
static int largest_price(const int *const prices, const size_t count)
{
    int largest = prices[0];

    for (size_t i = 1; i < count; i++) {
        if (prices[i] > largest) {
            largest = prices[i];
        }
    }
    return largest;
}

/* a void * parcel has no label, so we look at it byte by byte. */
static void swap_bytes(void *const first, void *const second, const size_t size)
{
    unsigned char *const first_bytes = first;
    unsigned char *const second_bytes = second;

    for (size_t i = 0; i < size; i++) {
        const unsigned char held = first_bytes[i];

        first_bytes[i] = second_bytes[i];
        second_bytes[i] = held;
    }
}

/* most expensive first. The smallest change: swap the -1 and 1
   (or swap left and right in the comparison). */
static int compare_prices_dearest_first(const void *const left,
                                        const void *const right)
{
    const int *const left_price = left;
    const int *const right_price = right;

    if (*left_price < *right_price) {
        return 1;
    }
    if (*left_price > *right_price) {
        return -1;
    }
    return 0;
}

/* the parcels hold doubles, so we open them as const double. */
static int compare_doubles(const void *const left, const void *const right)
{
    const double *const left_price = left;
    const double *const right_price = right;

    if (*left_price < *right_price) {
        return -1;
    }
    if (*left_price > *right_price) {
        return 1;
    }
    return 0;
}

/* a string in quotes lives for the whole run (read-only data),
   so returning its address is safe. It is const, because we may not write. */
static const char *drink_label(const int drink_code)
{
    if (drink_code == LATTE) {
        return "Latte";
    }
    if (drink_code == MOCHA) {
        return "Mocha";
    }
    return "Unknown";
}

int main(void)
{
    int prices[PRICE_COUNT] = {6, 3, 5, 2, 4};

    print_menu(prices, PRICE_COUNT);
    printf("largest: %d\n", largest_price(prices, PRICE_COUNT));

    int first_int = 1;
    int second_int = 2;
    double first_double = 1.5;
    double second_double = 2.5;
    swap_bytes(&first_int, &second_int, sizeof first_int);
    swap_bytes(&first_double, &second_double, sizeof first_double);
    printf("ints: %d %d, doubles: %.1f %.1f\n", first_int, second_int,
           first_double, second_double);

    qsort(prices, PRICE_COUNT, sizeof prices[0], compare_prices_dearest_first);
    for (int i = 0; i < PRICE_COUNT; i++) {
        printf("%d ", prices[i]);
    }
    printf("\n");

    double rates[PRICE_COUNT] = {4.75, 3.5, 9.0, 1.25, 4.5};
    qsort(rates, PRICE_COUNT, sizeof rates[0], compare_doubles);
    for (int i = 0; i < PRICE_COUNT; i++) {
        printf("%.2f ", rates[i]);
    }
    printf("\n");

    /* a char array is a notepad: we may write to it. */
    char drink_name[] = "Latte";
    drink_name[0] = (char)tolower((unsigned char)drink_name[0]);
    printf("%s\n", drink_name);
    /* const char *plaque = "Latte"; plaque[0] = 'l';  would not compile:
       "assignment of read-only location". */

    printf("%s %s %s\n", drink_label(LATTE), drink_label(MOCHA), drink_label(9));
    return 0;
}
