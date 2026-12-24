#include <stdio.h>

#define LAST_NUMBER 5

static void print_row(const int row)
{
    for (int column = 1; column <= LAST_NUMBER; column++) {
        printf("%4d", row * column);
    }
    printf("\n");
}

int main(void)
{
    for (int row = 1; row <= LAST_NUMBER; row++) {
        print_row(row);
    }
    return 0;
}
