#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SUIT_COUNT 4
#define RANK_COUNT 13
#define DECK_SIZE (SUIT_COUNT * RANK_COUNT)
#define HAND_SIZE 5
#define PLAYER_COUNT 4
#define LOWEST_RANK 2
#define HIGHEST_RANK 14        /* jack 11, queen 12, king 13, ace 14 */
#define TEXT_SIZE 8

typedef enum {
    SUIT_CLUBS,
    SUIT_DIAMONDS,
    SUIT_HEARTS,
    SUIT_SPADES
} suit_t;

typedef struct {
    int rank;
    suit_t suit;
} card_t;

static const char suit_letters[SUIT_COUNT] = {
    [SUIT_CLUBS] = 'C', [SUIT_DIAMONDS] = 'D',
    [SUIT_HEARTS] = 'H', [SUIT_SPADES] = 'S',
};

static const char *const rank_names[HIGHEST_RANK + 1] = {
    [2] = "2", [3] = "3", [4] = "4", [5] = "5", [6] = "6", [7] = "7",
    [8] = "8", [9] = "9", [10] = "10", [11] = "J", [12] = "Q", [13] = "K",
    [14] = "A",
};

static void fill_deck(card_t deck[])
{
    size_t next = 0;

    for (int suit = 0; suit < SUIT_COUNT; suit++) {
        for (int rank = LOWEST_RANK; rank <= HIGHEST_RANK; rank++) {
            deck[next].rank = rank;
            deck[next].suit = (suit_t)suit;
            next++;
        }
    }
}

/* A fair number from 0 to limit - 1: throw away the draws that favour
   the small numbers. */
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

static void shuffle(card_t cards[], const size_t count)
{
    for (size_t i = 0; i + 1 < count; i++) {
        const size_t pick = i + random_below(count - i);
        const card_t held = cards[i];

        cards[i] = cards[pick];
        cards[pick] = held;
    }
}

/* Clubs first, spades last; inside a suit, low ranks first. */
static int compare_cards(const void *const first, const void *const second)
{
    const card_t *const left = first;
    const card_t *const right = second;

    if (left->suit != right->suit) {
        return (left->suit > right->suit) - (left->suit < right->suit);
    }
    return (left->rank > right->rank) - (left->rank < right->rank);
}

static void print_hand(const char owner[], const card_t hand[])
{
    printf("%-9s", owner);
    for (size_t i = 0; i < HAND_SIZE; i++) {
        printf(" %2s%c", rank_names[hand[i].rank], suit_letters[hand[i].suit]);
    }
    putchar('\n');
}

static int holds_card(const card_t sorted_hand[], const card_t wanted)
{
    return bsearch(&wanted, sorted_hand, HAND_SIZE, sizeof sorted_hand[0],
                   compare_cards) != NULL;
}

static int deck_is_complete(const card_t deck[])
{
    card_t fresh[DECK_SIZE];
    card_t sorted[DECK_SIZE];

    fill_deck(fresh);
    memcpy(sorted, deck, sizeof sorted);
    qsort(sorted, DECK_SIZE, sizeof sorted[0], compare_cards);
    /* card_t has no padding bytes, so comparing the raw bytes is safe. */
    return memcmp(sorted, fresh, sizeof sorted) == 0;
}

int main(const int argc, char *const argv[])
{
    const unsigned int seed =
        argc > 1 ? (unsigned int)strtoul(argv[1], NULL, 10)
                 : (unsigned int)time(NULL);
    card_t deck[DECK_SIZE];
    const char *const players[PLAYER_COUNT] = { "Narmadha", "Vasanth", "Ravi",
                                                "Meera" };

    printf("seed %u\n", seed);
    srand(seed);
    fill_deck(deck);
    shuffle(deck, DECK_SIZE);
    printf("shuffled deck holds all 52 cards once: %s\n",
           deck_is_complete(deck) ? "yes" : "NO");

    card_t hands[PLAYER_COUNT][HAND_SIZE];

    for (size_t player = 0; player < PLAYER_COUNT; player++) {
        memcpy(hands[player], &deck[player * HAND_SIZE], sizeof hands[player]);
        qsort(hands[player], HAND_SIZE, sizeof hands[player][0],
              compare_cards);
        print_hand(players[player], hands[player]);
    }

    const card_t ace_of_spades = { .rank = 14, .suit = SUIT_SPADES };

    int somebody_has_it = 0;

    for (size_t player = 0; player < PLAYER_COUNT; player++) {
        if (holds_card(hands[player], ace_of_spades)) {
            printf("%s holds the ace of spades.\n", players[player]);
            somebody_has_it = 1;
        }
    }
    if (!somebody_has_it) {
        puts("The ace of spades is still in the deck.");
    }
    return EXIT_SUCCESS;
}
