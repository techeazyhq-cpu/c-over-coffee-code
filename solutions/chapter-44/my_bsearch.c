#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*compare_fn_t)(const void *left, const void *right);

/* Returns a pointer to the match, or NULL. The array must be sorted. */
static const void *my_bsearch(const void *const key, const void *const base,
                              const size_t count, const size_t item_size,
                              const compare_fn_t compare)
{
    const char *const bytes = base;
    size_t low = 0;
    size_t high = count;                /* the search area is [low, high) */

    while (low < high) {
        const size_t middle = low + (high - low) / 2;
        const void *const item = bytes + middle * item_size;
        const int order = compare(key, item);

        if (order == 0) {
            return item;
        }
        if (order < 0) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    return NULL;
}

static int compare_ints(const void *const left, const void *const right)
{
    const int a = *(const int *)left;
    const int b = *(const int *)right;

    return (a > b) - (a < b);
}

/* Words are stored as char pointers, so each item is a char *. */
static int compare_words(const void *const left, const void *const right)
{
    return strcmp(*(const char *const *)left, *(const char *const *)right);
}

int main(void)
{
    const int numbers[] = { 3, 8, 15, 20, 42, 77 };
    const size_t number_count = sizeof numbers / sizeof numbers[0];
    const int wanted[] = { 3, 42, 77, 10, 100 };

    for (size_t i = 0; i < sizeof wanted / sizeof wanted[0]; i++) {
        const int *const found = my_bsearch(&wanted[i], numbers, number_count,
                                            sizeof numbers[0], compare_ints);
        if (found != NULL) {
            printf("%3d found at index %td\n", wanted[i], found - numbers);
        } else {
            printf("%3d not found\n", wanted[i]);
        }
    }
    const char *const words[] = { "espresso", "latte", "mocha", "tea" };
    const size_t word_count = sizeof words / sizeof words[0];
    const char *const keys[] = { "mocha", "tea", "water" };

    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; i++) {
        const char *const *const found = my_bsearch(&keys[i], words,
                                                    word_count,
                                                    sizeof words[0],
                                                    compare_words);
        if (found != NULL) {
            printf("%-9s found at index %td\n", keys[i], found - words);
        } else {
            printf("%-9s not found\n", keys[i]);
        }
    }
    const void *const nothing = my_bsearch(&wanted[0], numbers, 0,
                                           sizeof numbers[0], compare_ints);

    printf("empty array: %s\n", nothing == NULL ? "not found" : "found");
    return EXIT_SUCCESS;
}
