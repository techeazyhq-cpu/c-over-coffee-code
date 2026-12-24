#include <stdio.h>

int main(void)
{
    int cups = 3;
    int *slip = &cups;

    printf("cups holds                 %d\n", cups);
    printf("cups lives at              %p\n", (void *)&cups);
    printf("slip holds                 %p\n", (void *)slip);
    printf("slip itself lives at       %p\n", (void *)&slip);
    printf("the house slip points to   %d\n", *slip);
    return 0;
}
