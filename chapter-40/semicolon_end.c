#include <stdio.h>

#define CUP_LIMIT 10;

int main(void)
{
    const int cups = 12;

    if (cups > CUP_LIMIT) {
        printf("too many cups\n");
    }
    return 0;
}
