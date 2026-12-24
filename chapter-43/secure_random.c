#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>

#define DRAW_COUNT 5
#define DIE_SIDES 6

int main(void)
{
    printf("dice:");
    for (int i = 0; i < DRAW_COUNT; i++) {
        printf(" %u", arc4random_uniform(DIE_SIDES) + 1);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
