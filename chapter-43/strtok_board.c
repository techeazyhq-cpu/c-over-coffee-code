#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 64

static void print_prices(const char list[])
{
    char copy[LINE_SIZE];

    snprintf(copy, sizeof copy, "%s", list);
    for (const char *piece = strtok(copy, ","); piece != NULL;
         piece = strtok(NULL, ",")) {
        printf("  price: %s\n", piece);
    }
}

int main(void)
{
    char orders[] = "latte:3.50,mocha:4.25,tea:2.00";

    for (const char *order = strtok(orders, ","); order != NULL;
         order = strtok(NULL, ",")) {
        printf("order: %s\n", order);
        print_prices("3.50,3.00");   /* a helper that also uses strtok */
    }
    return EXIT_SUCCESS;
}
