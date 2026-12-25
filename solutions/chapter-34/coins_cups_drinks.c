#include <stdio.h>
#include <stdlib.h>

#define DRINK_COUNT 5

typedef enum coin {
    COIN_ONE = 1,
    COIN_TWO = 2,
    COIN_FIVE = 5,
    COIN_TEN = 10
} coin_t;

static void give_change(const int amount)
{
    static const coin_t coins[] = {COIN_TEN, COIN_FIVE, COIN_TWO, COIN_ONE};
    int left = amount;

    printf("change for %d:", amount);
    for (size_t index = 0; index < sizeof coins / sizeof coins[0]; index++) {
        while (left >= (int)coins[index]) {
            printf(" %d", (int)coins[index]);
            left -= (int)coins[index];
        }
    }
    printf("\n");
}

typedef enum cup_size {
    CUP_SMALL_ML = 150,
    CUP_MEDIUM_ML = 250,
    CUP_LARGE_ML = 350
} cup_size_t;

static int price_for(const cup_size_t size)
{
    switch (size) {
    case CUP_SMALL_ML:
        return 30;
    case CUP_MEDIUM_ML:
        return 45;
    case CUP_LARGE_ML:
        return 60;
    }
    return 0; /* add a new size above and -Wswitch lists every switch to fix */
}

typedef enum extra {
    EXTRA_NONE = 0,
    EXTRA_MILK = 1 << 0,
    EXTRA_SUGAR = 1 << 1,
    EXTRA_SHOT = 1 << 2
} extra_t;

typedef struct drink {
    const char *name;
    cup_size_t size;
    int extras;
} drink_t;

static void print_drink(const drink_t *const drink)
{
    printf("%-10s %d ml", drink->name, (int)drink->size);
    if (drink->extras & EXTRA_MILK) {
        printf(" + milk");
    }
    if (drink->extras & EXTRA_SUGAR) {
        printf(" + sugar");
    }
    if (drink->extras & EXTRA_SHOT) {
        printf(" + shot");
    }
    printf("  (price %d)\n", price_for(drink->size));
}

/* The comparison is written with the enum type inside, not with int. */
static int compare_drinks(const void *const first, const void *const second)
{
    const drink_t *const left = first;
    const drink_t *const right = second;

    return ((int)left->size > (int)right->size)
         - ((int)left->size < (int)right->size);
}

typedef enum error {
    ERROR_NONE,
    ERROR_NOT_FOUND,
    ERROR_FULL
} error_t;

static const char *error_text(const error_t error)
{
    switch (error) {
    case ERROR_NONE:
        return "no error";
    case ERROR_NOT_FOUND:
        return "not found";
    case ERROR_FULL:
        return "full";
    }
    return "unknown error"; /* a number outside the enum */
}

int main(void)
{
    give_change(28);
    give_change(0);

    drink_t drinks[DRINK_COUNT] = {
        {"latte", CUP_LARGE_ML, EXTRA_MILK | EXTRA_SUGAR},
        {"espresso", CUP_SMALL_ML, EXTRA_SHOT},
        {"mocha", CUP_MEDIUM_ML, EXTRA_MILK},
        {"tea", CUP_SMALL_ML, EXTRA_NONE},
        {"cappuccino", CUP_MEDIUM_ML, EXTRA_MILK | EXTRA_SHOT},
    };

    qsort(drinks, DRINK_COUNT, sizeof drinks[0], compare_drinks);
    for (size_t index = 0; index < DRINK_COUNT; index++) {
        print_drink(&drinks[index]);
    }
    printf("%s, %s, %s, %s\n", error_text(ERROR_NONE),
           error_text(ERROR_NOT_FOUND), error_text(ERROR_FULL),
           error_text((error_t)99));
    return 0;
}
