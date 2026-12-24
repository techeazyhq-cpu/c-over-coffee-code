#include <stdio.h>

int main(void)
{
    unsigned char odometer = 254;

    for (int i = 0; i < 4; i++) {
        printf("odometer: %d\n", odometer);
        odometer = odometer + 1;
    }
    return 0;
}
