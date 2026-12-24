#include <stdio.h>

int main(void)
{
    int cups = 3;
    int *slip = &cups;

    printf("slip holds %p\n", slip);
    return 0;
}
