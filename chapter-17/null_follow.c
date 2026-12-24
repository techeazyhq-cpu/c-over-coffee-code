#include <stdio.h>

int main(void)
{
    int *order_slip = NULL;

    printf("The slip holds %p\n", (void *)order_slip);
    printf("About to follow it...\n");
    printf("The order is %d\n", *order_slip);
    printf("This line is never reached.\n");
    return 0;
}
