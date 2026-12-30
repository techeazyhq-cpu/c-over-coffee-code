#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLOT_COUNT 6

int main(void)
{
    int queue[SLOT_COUNT] = { 10, 20, 30, 40, 50, 0 };

    /* the source and the destination overlap: memmove is the tool. */
    memcpy(&queue[1], &queue[0], 5 * sizeof queue[0]);
    queue[0] = 5;
    for (size_t i = 0; i < SLOT_COUNT; i++) {
        printf("%d ", queue[i]);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
