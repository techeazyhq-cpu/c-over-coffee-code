/* Exercises 38, 39, 40: dice, a fair shuffle, and weighted choice.
   random_below is the fair "throw away the unfair draws" version. */
#include <stdio.h>
#include <stdlib.h>

#define ROLL_COUNT 100000
#define SHUFFLE_TRIALS 600000
#define ORDER_COUNT 6
#define WEIGHT_DRAWS 100000
#define MOST_SIDES 6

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

static int roll_dice(const int sides, const int count)
{
    int sum = 0;

    for (int i = 0; i < count; i++) {
        sum += (int)random_below((size_t)sides) + 1;
    }
    return sum;
}

static void shuffle_ints(int values[], const size_t count)
{
    for (size_t i = 0; i + 1 < count; i++) {
        const size_t pick = i + random_below(count - i);
        const int held = values[i];

        values[i] = values[pick];
        values[pick] = held;
    }
}

/* Index i is chosen with chance weights[i] / (sum of all weights). */
static int pick_weighted(const int weights[], const size_t count)
{
    long total = 0;

    for (size_t i = 0; i < count; i++) {
        total += weights[i];
    }
    long ticket = (long)random_below((size_t)total);   /* 0 .. total - 1 */

    for (size_t i = 0; i < count; i++) {
        if (ticket < weights[i]) {
            return (int)i;
        }
        ticket -= weights[i];
    }
    return (int)count - 1;                              /* not reached */
}

static size_t order_of_three(const int values[])
{
    /* 0..5 for the six orders of 1, 2, 3 */
    return (size_t)((values[0] - 1) * 2 + (values[1] > values[2] ? 1 : 0));
}

int main(void)
{
    srand(2026);

    long sums[2 * MOST_SIDES + 1] = { 0 };

    for (int i = 0; i < ROLL_COUNT; i++) {
        sums[roll_dice(MOST_SIDES, 2)]++;
    }
    puts("two dice, 100,000 rolls (a fair share of 7 is 16.67%):");
    for (int sum = 2; sum <= 12; sum++) {
        printf("  %2d  %6ld  %5.2f%%\n", sum, sums[sum], 100.0 * (double)sums[sum] / ROLL_COUNT);
    }

    int ten[10] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    shuffle_ints(ten, 10);
    printf("shuffled 1 to 10:");
    for (size_t i = 0; i < 10; i++) {
        printf(" %d", ten[i]);
    }
    putchar('\n');

    long orders[ORDER_COUNT] = { 0 };

    for (int trial = 0; trial < SHUFFLE_TRIALS; trial++) {
        int three[3] = { 1, 2, 3 };

        shuffle_ints(three, 3);
        orders[order_of_three(three)]++;
    }
    puts("600,000 shuffles of 1 2 3 (each order should get 16.67%):");
    for (size_t i = 0; i < ORDER_COUNT; i++) {
        printf("  order %zu  %6ld  %5.2f%%\n", i, orders[i], 100.0 * (double)orders[i] / SHUFFLE_TRIALS);
    }

    const char *const drinks[3] = { "latte", "mocha", "tea" };
    const int weights[3] = { 5, 3, 2 };
    long chosen[3] = { 0 };

    for (int i = 0; i < WEIGHT_DRAWS; i++) {
        chosen[pick_weighted(weights, 3)]++;
    }
    puts("weighted choice, 100,000 draws (expect 50%, 30%, 20%):");
    for (size_t i = 0; i < 3; i++) {
        printf("  %-6s %6ld  %5.2f%%\n", drinks[i], chosen[i], 100.0 * (double)chosen[i] / WEIGHT_DRAWS);
    }
    return EXIT_SUCCESS;
}
