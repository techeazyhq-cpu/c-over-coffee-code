#include <stdio.h>

int main(void)
{
    const int cups = 2;

    {
        const int cups = 5;
        printf("Inside the block:  cups = %d\n", cups);
    }

    printf("Outside the block: cups = %d\n", cups);
    return 0;
}
