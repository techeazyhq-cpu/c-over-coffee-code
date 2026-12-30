#include <stdio.h>
#include <string.h>

int main(void)
{
    const char drink[] = "Cappuccino";
    const char same_drink[] = "Cappuccino";
    const char other_drink[] = "Americano";
    const char order[] = "2 x Latte, 1 x Mocha";

    printf("strlen(drink)  = %zu\n", strlen(drink));
    printf("sizeof drink   = %zu\n", sizeof drink);

    printf("same text?      %s\n",
           strcmp(drink, same_drink) == 0 ? "yes" : "no");
    printf("other text?     %s\n",
           strcmp(drink, other_drink) == 0 ? "yes" : "no");
    printf("strcmp sign     %s\n",
           strcmp(other_drink, drink) < 0 ? "Americano comes first"
                                          : "Cappuccino comes first");

    const char *const first_x = strchr(order, 'x');
    const char *const mocha = strstr(order, "Mocha");

    if (first_x != NULL) {
        printf("first 'x' is at position %td\n", first_x - order);
    }
    if (mocha != NULL) {
        printf("\"Mocha\" starts at position %td\n", mocha - order);
    }
    if (strstr(order, "Tea") == NULL) {
        printf("no \"Tea\" in this order\n");
    }
    return 0;
}
