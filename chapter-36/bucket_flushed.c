#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    printf("Order 1 is ready\n");
    printf("Order 2 is ready\n");
    fflush(stdout);
    abort();
}
