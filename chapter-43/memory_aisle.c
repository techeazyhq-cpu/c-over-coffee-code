#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLOT_COUNT 6

static void print_slots(const char label[], const int slots[])
{
    printf("%s", label);
    for (size_t i = 0; i < SLOT_COUNT; i++) {
        printf(" %d", slots[i]);
    }
    putchar('\n');
}

int main(void)
{
    int queue[SLOT_COUNT] = { 10, 20, 30, 40, 50, 0 };

    print_slots("start:   ", queue);

    /* Make room at the front: slide five numbers one slot to the right. */
    memmove(&queue[1], &queue[0], 5 * sizeof queue[0]);
    queue[0] = 5;
    print_slots("memmove: ", queue);

    memset(queue, 0, sizeof queue);
    print_slots("memset 0:", queue);

    memset(queue, 1, sizeof queue);
    print_slots("memset 1:", queue);
    return EXIT_SUCCESS;
}
