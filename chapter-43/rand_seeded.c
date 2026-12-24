#include <stdio.h>
#include <stdlib.h>

#define DRAW_COUNT 5
#define DIE_SIDES 6

int main(const int argc, char *const argv[])
{
    const unsigned int seed = argc > 1 ? (unsigned int)atoi(argv[1]) : 1U;

    srand(seed);
    printf("seed %u, dice:", seed);
    for (int i = 0; i < DRAW_COUNT; i++) {
        printf(" %d", rand() % DIE_SIDES + 1);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
