/* Exercise 32: a loop that never ends. Run it in GDB, press Ctrl-C, then use
   bt and print. Build: gcc -std=c11 -Wall -Wextra -g -O0 */
#include <stdio.h>

#define LAST_CUP 5

int main(void)
{
    int cup = 1;
    int poured = 0;

    while (cup <= LAST_CUP) {
        poured += 10;                  /* BUG: cup is never increased */
    }
    printf("poured %d\n", poured);
    return 0;
}
