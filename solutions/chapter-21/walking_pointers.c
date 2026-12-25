#include <stddef.h>
#include <stdio.h>

#define MARK_COUNT 8
#define SEARCH_COUNT 10
#define WORD_LENGTH 6

/* Sum with a walking pointer and an end pointer: no [ ] and no index. */
static int sum_with_walker(const int *const first, const int *const end)
{
    int total = 0;

    for (const int *walker = first; walker < end; walker++) {
        total += *walker;
    }
    return total;
}

/* Reverse in place with two slips moving towards each other. */
static void reverse_in_place(int *const first, int *const end)
{
    int *front = first;
    int *back = end - 1;

    while (front < back) {
        const int held = *front;

        *front = *back;
        *back = held;
        front++;
        back--;
    }
}

/* Returns the index of the first match, or -1. */
static ptrdiff_t find_index(const int *const first, const int *const end,
                            const int wanted)
{
    for (const int *walker = first; walker < end; walker++) {
        if (*walker == wanted) {
            return walker - first;
        }
    }
    return -1;
}

/* Items between two slips, not counting either end: neighbours give 0. */
static ptrdiff_t items_between(const int *const p, const int *const q)
{
    const ptrdiff_t apart = q > p ? q - p : p - q;

    return apart - 1;
}

static void largest_and_smallest(const int *const first, const int *const end,
                                 int *const largest, int *const smallest)
{
    *largest = *first;
    *smallest = *first;
    for (const int *walker = first + 1; walker < end; walker++) {
        if (*walker > *largest) {
            *largest = *walker;
        }
        if (*walker < *smallest) {
            *smallest = *walker;
        }
    }
}

int main(void)
{
    int marks[MARK_COUNT] = {72, 85, 91, 64, 78, 55, 99, 83};

    printf("sum = %d\n", sum_with_walker(marks, marks + MARK_COUNT));

    int largest = 0;
    int smallest = 0;
    largest_and_smallest(marks, marks + MARK_COUNT, &largest, &smallest);
    printf("largest %d, smallest %d\n", largest, smallest);

    reverse_in_place(marks, marks + MARK_COUNT);          /* even count */
    for (int i = 0; i < MARK_COUNT; i++) {
        printf("%d ", marks[i]);
    }
    printf("\n");
    int odd_row[5] = {1, 2, 3, 4, 5};
    reverse_in_place(odd_row, odd_row + 5);               /* odd count */
    for (int i = 0; i < 5; i++) {
        printf("%d ", odd_row[i]);
    }
    printf("\n");

    const int numbers[SEARCH_COUNT] = {4, 8, 15, 16, 23, 42, 8, 1, 2, 3};
    const ptrdiff_t at = find_index(numbers, numbers + SEARCH_COUNT, 23);
    if (at >= 0) {
        printf("23 is at index %td\n", at);
    }
    if (find_index(numbers, numbers + SEARCH_COUNT, 99) < 0) {
        printf("99 is not there\n");
    }

    printf("between numbers[1] and numbers[5]: %td; neighbours: %td\n",
           items_between(&numbers[1], &numbers[5]),
           items_between(&numbers[2], &numbers[3]));

    const char letters[WORD_LENGTH] = {'C', 'O', 'F', 'F', 'E', 'E'};
    for (size_t i = 0; i < WORD_LENGTH; i += 2) {
        const char *const walker = letters + i;     /* built inside the loop */
        putchar(*walker);
    }
    printf("\n");
    return 0;
}
