#include <stdio.h>
#include <stdlib.h>

#define DRAW_COUNT 5
#define DIE_SIDES 6

int main(void)
{
    printf("RAND_MAX on this machine: %d\n", RAND_MAX);
    printf("dice:");
    for (int i = 0; i < DRAW_COUNT; i++) {
        printf(" %d", rand() % DIE_SIDES + 1);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
