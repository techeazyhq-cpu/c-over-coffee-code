#include <stdio.h>
#include <stdlib.h>

static int shop_total = 0;

int main(void)
{
    int local_cups = 3;
    int *const rented = malloc(sizeof *rented);

    if (rented == NULL) {
        return 1;
    }
    *rented = 7;

    printf("code (main)     %p\n", (const void *)main);
    printf("global variable %p\n", (const void *)&shop_total);
    printf("rented (heap)   %p\n", (const void *)rented);
    printf("local variable  %p\n", (const void *)&local_cups);
    printf("value in unit   %d\n", *rented);

    free(rented);
    return 0;
}
