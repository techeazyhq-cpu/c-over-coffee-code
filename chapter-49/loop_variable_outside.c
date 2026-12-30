#include <stdio.h>

#define TABLE_COUNT 4

int main(void)
{
    const int free_seats[TABLE_COUNT] = {0, 0, 0, 0};   /* everything is full */
    const int *table;

    for (table = free_seats; table != free_seats + TABLE_COUNT; table++) {
        if (*table > 0) {
            break;
        }
    }

    /* Catch: if no table matched, "table" is one past the end. It still
       exists after the loop, so this line compiles. */
    printf("free seats at the table we found: %d\n", *table);
    return 0;
}
