#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* This box does not hold the letters. It holds a slip that points to them. */
struct teacher {
    char *name;
    int room;
};

int main(void)
{
    struct teacher first = {.name = malloc(8), .room = 12};

    if (first.name == NULL) {
        return 1;
    }
    strcpy(first.name, "Mr Rao");

    struct teacher second = first;  /* copies the slip, not the letters */

    printf("first.name  at %p\n", (void *)first.name);
    printf("second.name at %p\n", (void *)second.name);

    second.name[0] = 'D';
    second.name[1] = 'r';
    printf("first.name is now: %s\n", first.name);

    free(first.name);
    /* free(second.name) here would be a double free: one block, two slips */
    return 0;
}
