#include <stdio.h>

int main(void)
{
    register int cups = 3;

    printf("address of cups: %p\n", (void *)&cups);
    return 0;
}
