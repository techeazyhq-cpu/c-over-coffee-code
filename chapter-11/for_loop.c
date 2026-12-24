#include <stdio.h>

#define TOTAL_LAPS 4

int main(void)
{
    for (int lap = 1; lap <= TOTAL_LAPS; lap++) {
        printf("Lap %d done\n", lap);
    }

    for (int cups_left = 10; cups_left > 0; cups_left -= 3) {
        printf("Cups on the shelf: %d\n", cups_left);
    }
    return 0;
}
