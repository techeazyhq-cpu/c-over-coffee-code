#include <stdio.h>

int main(void)
{
    for (int lap = 1; lap <= 3; lap++) {
        printf("Lap %d\n", lap);
    }
    printf("The loop ended at lap %d\n", lap);
    return 0;
}
