#include <stdio.h>

#define ORDERS_PATH "orders.txt"

int main(void)
{
    FILE *const file = fopen(ORDERS_PATH, "w");

    if (file == NULL) {
        perror("cannot open " ORDERS_PATH);
        return 1;
    }
    fprintf(file, "latte 2\n");
    fprintf(file, "mocha 1\n");
    fprintf(file, "espresso 3\n");
    fclose(file);
    printf("Saved three orders to %s\n", ORDERS_PATH);
    return 0;
}
