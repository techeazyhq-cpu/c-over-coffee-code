/* Exercise 34. Build: gcc -std=c11 -Wall -Wextra -g -O0 */
#include <stdio.h>
#include <stdlib.h>

#define SLOT_COUNT 4

int main(void)
{
    int *const slots = malloc(SLOT_COUNT * sizeof *slots);

    if (slots == NULL) {
        return 1;
    }
    slots[0] = 7;
    printf("slot 0 is %d\n", slots[0]);
    free(slots);
    free(slots);                       /* BUG: second free */
    return 0;
}
