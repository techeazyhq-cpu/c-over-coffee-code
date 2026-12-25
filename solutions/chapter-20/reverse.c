#include <stdio.h>

#define LENGTH 6

int main(void)
{
    const int original[LENGTH] = {10, 20, 30, 40, 50, 60};
    int reversed[LENGTH];

    for (int i = 0; i < LENGTH; i++) {
        reversed[i] = original[LENGTH - 1 - i];
    }

    for (int i = 0; i < LENGTH; i++) {
        printf("%d ", original[i]);
    }
    printf("\n");
    for (int i = 0; i < LENGTH; i++) {
        printf("%d ", reversed[i]);
    }
    printf("\n");
    return 0;
}
