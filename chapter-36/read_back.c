#include <stdio.h>

#define ORDERS_PATH "orders.txt"
#define LINE_SIZE 64

int main(void)
{
    FILE *const file = fopen(ORDERS_PATH, "r");

    if (file == NULL) {
        perror("cannot open " ORDERS_PATH);
        return 1;
    }

    char line[LINE_SIZE];
    int line_number = 0;

    while (fgets(line, sizeof line, file) != NULL) {
        line_number++;
        printf("%d: %s", line_number, line);
    }
    fclose(file);
    return 0;
}
