#include <stdio.h>

#define TABLE_COUNT 4

int main(void)
{
    const int free_seats[TABLE_COUNT] = {0, 0, 0, 0};

    for (const int *table = free_seats; table != free_seats + TABLE_COUNT;
         table++) {
        if (*table > 0) {
            break;
        }
    }

    /* The loop variable died with the loop, so the same mistake no
       longer compiles. */
    printf("free seats at the table we found: %d\n", *table);
    return 0;
}
