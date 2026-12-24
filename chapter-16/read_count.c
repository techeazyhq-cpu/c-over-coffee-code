#include <stdio.h>

/* Asks for a number. Returns 0 on success, -1 if no number was read. */
int read_count(int *count)
{
    printf("How many cups? ");
    if (scanf("%d", count) != 1) {
        return -1;
    }
    return 0;
}

int main(void)
{
    int cups = 0;

    if (read_count(&cups) != 0) {
        printf("That was not a number.\n");
        return 1;
    }
    printf("You asked for %d cups.\n", cups);
    return 0;
}
