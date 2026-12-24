#include <stdio.h>

#define SLOT_COUNT 4

int main(void)
{
    int orders[SLOT_COUNT];

    for (int i = 0; i <= SLOT_COUNT; i++) {
        orders[i] = i * 10;
    }

    printf("last slot = %d\n", orders[SLOT_COUNT - 1]);
    return 0;
}
