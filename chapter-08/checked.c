#include <stdio.h>

int main(void)
{
    int cups = 0;

    printf("How many cups? ");
    const int items_read = scanf("%d", &cups);

    if (items_read != 1) {
        printf("That was not a whole number.\n");
        return 1;
    }
    printf("Coming up: %d cups\n", cups);
    return 0;
}
