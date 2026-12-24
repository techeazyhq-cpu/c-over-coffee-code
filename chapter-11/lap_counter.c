#include <stdio.h>

#define TOTAL_LAPS 4

int main(void)
{
    int lap = 1;

    while (lap <= TOTAL_LAPS) {
        printf("Lap %d done\n", lap);
        lap++;
    }
    printf("Finished after %d laps\n", TOTAL_LAPS);
    return 0;
}
