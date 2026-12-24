#include <stdio.h>

int main(void)
{
    int cups = 0;
    char size = '?';

    printf("Cups: ");
    scanf("%d", &cups);
    printf("Size (S, M or L): ");
    scanf("%c", &size);
    printf("You asked for %d cups, size code %d\n", cups, size);
    return 0;
}
