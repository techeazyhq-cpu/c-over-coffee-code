#include <stdio.h>

int main(void)
{
    // cups sold on each of five days
    const int cups[5] = {12, 7, 9, 15, 11};

    printf("Week report\n");
    int total = 0;
    for (int day = 0; day < 5; day++) {
        total += cups[day];
    }
    printf("Total cups: %d\n", total);
    return 0;
}
