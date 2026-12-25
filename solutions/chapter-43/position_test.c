/* Exercise 51: shuffle a 10-card deck 100,000 times and count where card 0
   ends up. A fair shuffle puts it in each position about 10% of the time.
   Then the same is done for EVERY card, and the worst result is reported.
   The test is run on the naive shuffle too, to show that it can fail: the naive
   shuffle treats card 0 fairly by luck, and shows its bias on other cards. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CARD_COUNT 10
#define TRIAL_COUNT 100000
#define TOLERANCE_SIGMAS 4.0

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

static void swap_cards(int cards[], const size_t a, const size_t b)
{
    const int held = cards[a];

    cards[a] = cards[b];
    cards[b] = held;
}

static void shuffle_fair(int cards[], const size_t count)
{
    for (size_t i = 0; i + 1 < count; i++) {
        swap_cards(cards, i, i + random_below(count - i));
    }
}

static void shuffle_naive(int cards[], const size_t count)
{
    for (size_t i = 0; i < count; i++) {
        swap_cards(cards, i, random_below(count));
    }
}

typedef void (*shuffle_t)(int cards[], const size_t count);

static int run(const char name[], const shuffle_t shuffle)
{
    static long where[CARD_COUNT][CARD_COUNT];       /* [card][position] */
    const double expected = (double)TRIAL_COUNT / CARD_COUNT;
    /* The count in one cell is nearly binomial: sigma = sqrt(n p (1 - p)). */
    const double sigma = sqrt((double)TRIAL_COUNT * 0.1 * 0.9);
    double worst = 0.0;
    size_t worst_card = 0;
    size_t worst_position = 0;

    for (size_t card = 0; card < CARD_COUNT; card++) {
        for (size_t position = 0; position < CARD_COUNT; position++) {
            where[card][position] = 0;
        }
    }
    for (int trial = 0; trial < TRIAL_COUNT; trial++) {
        int cards[CARD_COUNT];

        for (int i = 0; i < CARD_COUNT; i++) {
            cards[i] = i;
        }
        shuffle(cards, CARD_COUNT);
        for (size_t position = 0; position < CARD_COUNT; position++) {
            where[cards[position]][position]++;
        }
    }
    printf("%s: where does card 0 end up? (expected %.0f each, sigma %.0f)\n", name,
           expected, sigma);
    for (size_t position = 0; position < CARD_COUNT; position++) {
        printf("  position %zu: %6ld  (%+.1f sigma)\n", position, where[0][position],
               ((double)where[0][position] - expected) / sigma);
    }
    for (size_t card = 0; card < CARD_COUNT; card++) {
        for (size_t position = 0; position < CARD_COUNT; position++) {
            const double off = fabs(((double)where[card][position] - expected) / sigma);

            if (off > worst) {
                worst = off;
                worst_card = card;
                worst_position = position;
            }
        }
    }
    printf("  worst of all %d cells: card %zu in position %zu, %.1f sigma -> %s\n\n",
           CARD_COUNT * CARD_COUNT, worst_card, worst_position, worst,
           worst > TOLERANCE_SIGMAS ? "NOT fair" : "looks fair");
    return worst <= TOLERANCE_SIGMAS;
}

int main(void)
{
    srand(2026);

    const int fair_ok = run("Fisher-Yates", shuffle_fair);
    const int naive_ok = run("naive shuffle", shuffle_naive);

    return (fair_ok && !naive_ok) ? EXIT_SUCCESS : EXIT_FAILURE;
}
