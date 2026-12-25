#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define SUIT_COUNT 4
#define RANK_COUNT 13
#define DECK_SIZE (SUIT_COUNT * RANK_COUNT)
#define HAND_SIZE 5
#define DEFAULT_PLAYER_COUNT 4
#define MAX_PLAYERS (DECK_SIZE / HAND_SIZE)
#define LOWEST_RANK 2
#define HIGHEST_RANK 14        /* jack 11, queen 12, king 13, ace 14 */
#define PLAYER_NAME_SIZE 32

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

/* How many cards of each suit are in the hand? Returns the biggest number. */
static int suit_counts(const card_t hand[], int out_counts[SUIT_COUNT])
{
    int biggest = 0;

    for (int suit = 0; suit < SUIT_COUNT; suit++) {
        out_counts[suit] = 0;
    }
    for (size_t i = 0; i < HAND_SIZE; i++) {
        const int now = ++out_counts[hand[i].suit];

        if (now > biggest) {
            biggest = now;
        }
    }
    return biggest;
}

static int parse_number(const char text[], const unsigned long smallest,
                        const unsigned long largest, unsigned long *const out_value)
{
    char *end = NULL;

    errno = 0;
    const unsigned long value = strtoul(text, &end, 10);

    if (end == text || *end != '\0' || errno == ERANGE || value < smallest || value > largest) {
        return 0;
    }
    *out_value = value;
    return 1;
}

int main(const int argc, char *const argv[])
{
    unsigned long seed = (unsigned long)time(NULL);
    unsigned long player_count = DEFAULT_PLAYER_COUNT;
    int option = 0;

    while ((option = getopt(argc, argv, "s:p:")) != -1) {
        if (option == 's' && parse_number(optarg, 0, 4294967295UL, &seed)) {
            continue;
        }
        if (option == 'p' && parse_number(optarg, 1, MAX_PLAYERS, &player_count)) {
            continue;
        }
        fprintf(stderr, "usage: %s [-s SEED] [-p PLAYERS (1 to %d)]\n", argv[0], MAX_PLAYERS);
        return EXIT_FAILURE;
    }

    card_t deck[DECK_SIZE];
    card_t hands[MAX_PLAYERS][HAND_SIZE];

    printf("seed %lu, %lu players\n", seed, player_count);
    srand((unsigned int)seed);
    fill_deck(deck);
    shuffle(deck, DECK_SIZE);

    size_t best_player = 0;
    int best_count = 0;

    for (size_t player = 0; player < player_count; player++) {
        char name[PLAYER_NAME_SIZE];
        int counts[SUIT_COUNT];

        memcpy(hands[player], &deck[player * HAND_SIZE], sizeof hands[player]);
        qsort(hands[player], HAND_SIZE, sizeof hands[player][0], compare_cards);
        snprintf(name, sizeof name, "Player %zu", player + 1);
        print_hand(name, hands[player]);

        const int biggest = suit_counts(hands[player], counts);

        if (biggest > best_count) {          /* the first player wins a tie */
            best_count = biggest;
            best_player = player;
        }
        if (biggest == HAND_SIZE) {
            printf("  -> %s has a flush!\n", name);
        }
    }

    int counts[SUIT_COUNT];

    (void)suit_counts(hands[best_player], counts);
    for (int suit = 0; suit < SUIT_COUNT; suit++) {
        if (counts[suit] == best_count) {
            printf("Player %zu has the most cards of one suit: %d of %c.\n",
                   best_player + 1, best_count, suit_letters[suit]);
        }
    }
    return EXIT_SUCCESS;
}
