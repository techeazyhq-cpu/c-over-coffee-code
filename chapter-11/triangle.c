#include <stdio.h>

#define HEIGHT 5

int main(void)
{
    for (int row = 1; row <= HEIGHT; row++) {
        for (int star = 1; star <= row; star++) {
            printf("*");
        }
        printf("\n");
    }
    return 0;
}
