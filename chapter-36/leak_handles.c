#include <errno.h>
#include <stdio.h>
#include <string.h>

#define ORDERS_PATH "orders.txt"

int main(void)
{
    int open_count = 0;

    while (fopen(ORDERS_PATH, "r") != NULL) {
        open_count++;
    }
    printf("opened %d files, then fopen failed: %s\n",
           open_count, strerror(errno));
    return 0;
}
