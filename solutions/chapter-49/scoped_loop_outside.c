#include <stdio.h>

#define TABLE_COUNT 4

int main(void)
{
    const int free_seats[TABLE_COUNT] = {0, 0, 0, 0};
    const int *table;

    for (table = free_seats; table != free_seats + TABLE_COUNT; table++) {
        if (*table > 0) {
            break;
        }
    }
    printf("free seats at the table we found: %d\n", *table);
    return 0;
}
