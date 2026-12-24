#include <stdio.h>
#include <stdlib.h>

#define UNIT_COUNT 5

int main(void)
{
    int *const units = malloc(UNIT_COUNT * sizeof *units);

    if (units == NULL) {
        fprintf(stderr, "No room at the front desk.\n");
        return 1;
    }

    for (int index = 0; index < UNIT_COUNT; index++) {
        units[index] = (index + 1) * 10;
    }
    for (int index = 0; index < UNIT_COUNT; index++) {
        printf("unit %d holds %d\n", index, units[index]);
    }

    free(units);
    return 0;
}
