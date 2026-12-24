#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_SIZE 64
#define NUMBER_COUNT 6
#define WORD_COUNT 5

typedef int (*compare_fn_t)(const void *, const void *);

static bool my_sort(void *const base, const size_t count,
                    const size_t item_size, const compare_fn_t compare)
{
    unsigned char held[MAX_ITEM_SIZE];
    unsigned char *const bytes = base;

    if (item_size == 0 || item_size > sizeof held) {
        return false;
    }
    for (size_t next = 1; next < count; next++) {
        size_t place = next;

        memcpy(held, bytes + next * item_size, item_size);
        while (place > 0
               && compare(bytes + (place - 1) * item_size, held) > 0) {
            memcpy(bytes + place * item_size,
                   bytes + (place - 1) * item_size, item_size);
            place--;
        }
        memcpy(bytes + place * item_size, held, item_size);
    }
    return true;
}

static int compare_ascending(const void *const first, const void *const second)
{
    const int left = *(const int *)first;
    const int right = *(const int *)second;

    return (left > right) - (left < right);
}

static int compare_descending(const void *const first,
                              const void *const second)
{
    return compare_ascending(second, first);
}

static int compare_by_length(const void *const first, const void *const second)
{
    const char *const left = *(const char *const *)first;
    const char *const right = *(const char *const *)second;
    const size_t left_length = strlen(left);
    const size_t right_length = strlen(right);

    return (left_length > right_length) - (left_length < right_length);
}

static void print_numbers(const char label[], const int numbers[],
                          const size_t count)
{
    printf("%-12s", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", numbers[i]);
    }
    putchar('\n');
}

int main(void)
{
    int numbers[NUMBER_COUNT] = { 450, 275, 600, 125, 300, 525 };
    const char *words[WORD_COUNT] = { "espresso", "tea", "latte", "mocha",
                                      "cappuccino" };

    print_numbers("start:", numbers, NUMBER_COUNT);
    my_sort(numbers, NUMBER_COUNT, sizeof numbers[0], compare_ascending);
    print_numbers("ascending:", numbers, NUMBER_COUNT);
    my_sort(numbers, NUMBER_COUNT, sizeof numbers[0], compare_descending);
    print_numbers("descending:", numbers, NUMBER_COUNT);

    my_sort(words, WORD_COUNT, sizeof words[0], compare_by_length);
    printf("%-12s", "by length:");
    for (size_t i = 0; i < WORD_COUNT; i++) {
        printf(" %s", words[i]);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
