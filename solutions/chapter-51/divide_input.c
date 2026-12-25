/* Exercise 35. Build: gcc -std=c11 -Wall -Wextra -g -O0 */
#include <stdio.h>

#define TOTAL_CUPS 100

int main(void)
{
    int groups = 0;

    if (scanf("%d", &groups) != 1) {
        return 1;
    }
    printf("cups per group: %d\n", TOTAL_CUPS / groups);
    return 0;
}
