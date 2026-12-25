#include <stdio.h>

#define MAX_TRIES 3

/* Throws away everything up to and including the end of the line. */
static void discard_line(void)
{
    int letter = getchar();

    while (letter != '\n' && letter != EOF) {
        letter = getchar();
    }
}

int main(void)
{
    int cups = 0;

    for (int attempt = 1; attempt <= MAX_TRIES; attempt++) {
        printf("How many cups? ");
        if (scanf("%d", &cups) == 1) {
            printf("Coming up: %d cups\n", cups);
            return 0;
        }
        if (feof(stdin)) {
            break;
        }
        printf("That was not a whole number.\n");
        discard_line();
    }
    printf("Too many tries. Goodbye.\n");
    return 1;
}
