#include <stdio.h>

#include "money.h"

int main(void)
{
    char buffer[16];
    int cents = 0;
    FILE *const input = fopen("menu.txt", "r");

    parse_cents("2.50", &cents);
    if (input != NULL) {
        fread(buffer, 1, sizeof buffer, input);
        fclose(input);
    }
    printf("price: %d\n", cents);
    return 0;
}
