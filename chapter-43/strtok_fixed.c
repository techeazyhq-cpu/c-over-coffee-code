#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 64

static void print_prices(const char list[])
{
    char copy[LINE_SIZE];
    char *place = NULL;                 /* this call's own bookmark */

    snprintf(copy, sizeof copy, "%s", list);
    for (const char *piece = strtok_r(copy, ",", &place); piece != NULL;
         piece = strtok_r(NULL, ",", &place)) {
        printf("  price: %s\n", piece);
    }
}

int main(void)
{
    char orders[] = "latte:3.50,mocha:4.25,tea:2.00";
    char *place = NULL;

    for (const char *order = strtok_r(orders, ",", &place); order != NULL;
         order = strtok_r(NULL, ",", &place)) {
        printf("order: %s\n", order);
        print_prices("3.50,3.00");
    }
    return EXIT_SUCCESS;
}
