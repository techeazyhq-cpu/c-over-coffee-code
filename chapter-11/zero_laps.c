#include <stdio.h>

int main(void)
{
    const int total_laps = 0;
    int lap = 1;

    while (lap <= total_laps) {
        printf("Lap %d done\n", lap);
        lap++;
    }
    printf("The body ran %d times\n", lap - 1);
    return 0;
}
