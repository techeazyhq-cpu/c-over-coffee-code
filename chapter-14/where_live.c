#include <stdio.h>

int global_total = 0;                 /* file scope, static lifetime */

void show_addresses(void)
{
    int automatic_cups = 1;           /* block scope, automatic lifetime */
    static int static_cups = 1;       /* block scope, static lifetime */

    printf("automatic_cups: %p\n", (void *)&automatic_cups);
    printf("static_cups:    %p\n", (void *)&static_cups);
    printf("global_total:   %p\n", (void *)&global_total);
}

int main(void)
{
    show_addresses();
    return 0;
}
