#include <stdio.h>

static void print_repeated(const char symbol, const int count)
{
    for (int i = 0; i < count; i++) {
        putchar(symbol);
    }
}

static void triangle(const int height)
{
    for (int row = 1; row <= height; row++) {
        print_repeated('*', row);
        printf("\n");
    }
}

static void upside_down(const int height)
{
    for (int row = height; row >= 1; row--) {
        print_repeated('*', row);
        printf("\n");
    }
}

static void pyramid(const int height)
{
    for (int row = 1; row <= height; row++) {
        print_repeated(' ', height - row);      /* the spaces loop */
        print_repeated('*', 2 * row - 1);       /* the stars loop */
        printf("\n");
    }
}

int main(void)
{
    const int height = 4;

    triangle(height);
    printf("\n");
    upside_down(height);
    printf("\n");
    pyramid(height);
    return 0;
}
