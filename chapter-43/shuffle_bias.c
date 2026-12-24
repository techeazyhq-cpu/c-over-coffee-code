#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CARD_COUNT 3
#define TRIAL_COUNT 600000
#define ORDER_COUNT 6

static size_t random_below(const size_t limit)
{
    const unsigned long range = (unsigned long)RAND_MAX + 1UL;
    const unsigned long fair_end = range - range % limit;
    unsigned long draw;

    do {
        draw = (unsigned long)rand();
    } while (draw >= fair_end);
    return (size_t)(draw % limit);
}

static void swap_cards(char cards[], const size_t a, const size_t b)
{
    const char held = cards[a];

    cards[a] = cards[b];
    cards[b] = held;
}

/* WRONG: every position swaps with ANY position, 3 * 3 * 3 = 27 paths. */
static void shuffle_naive(char cards[], const size_t count)
{
    for (size_t i = 0; i < count; i++) {
        swap_cards(cards, i, random_below(count));
    }
}

/* RIGHT: position i swaps with a position from i to the end. */
static void shuffle_fair(char cards[], const size_t count)
{
    for (size_t i = 0; i + 1 < count; i++) {
        swap_cards(cards, i, i + random_below(count - i));
    }
}

static size_t order_index(const char cards[], const char *const orders[])
{
    for (size_t i = 0; i < ORDER_COUNT; i++) {
        if (strncmp(cards, orders[i], CARD_COUNT) == 0) {
            return i;
        }
    }
    return ORDER_COUNT;
}

static void run_trials(const char name[], const int use_fair_shuffle)
{
    const char *const orders[ORDER_COUNT] = {
        "ABC", "ACB", "BAC", "BCA", "CAB", "CBA",
    };
    long counts[ORDER_COUNT + 1] = { 0 };

    for (int trial = 0; trial < TRIAL_COUNT; trial++) {
        char cards[CARD_COUNT + 1] = "ABC";

        if (use_fair_shuffle) {
            shuffle_fair(cards, CARD_COUNT);
        } else {
            shuffle_naive(cards, CARD_COUNT);
        }
        counts[order_index(cards, orders)]++;
    }
    printf("%s\n", name);
    for (size_t i = 0; i < ORDER_COUNT; i++) {
        printf("  %s  %6ld  %5.2f%%\n", orders[i], counts[i],
               100.0 * (double)counts[i] / TRIAL_COUNT);
    }
}

int main(void)
{
    srand(2026);
    run_trials("naive shuffle (27 paths)", 0);
    run_trials("fair shuffle (6 paths)", 1);
    return EXIT_SUCCESS;
}
