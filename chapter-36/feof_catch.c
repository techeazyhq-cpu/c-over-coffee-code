#include <stdio.h>

#define ORDERS_PATH "orders.txt"
#define LINE_SIZE 64

int main(void)
{
    FILE *const file = fopen(ORDERS_PATH, "r");

    if (file == NULL) {
        perror(ORDERS_PATH);
        return 1;
    }

    char line[LINE_SIZE] = "";

    printf("--- while (!feof(file)) ---\n");
    while (!feof(file)) {
        fgets(line, sizeof line, file);
        printf("got: %s", line);
    }
    fclose(file);
    return 0;
}
