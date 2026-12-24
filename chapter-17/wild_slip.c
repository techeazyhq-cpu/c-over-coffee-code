#include <stdio.h>

int main(void)
{
    int *wild_slip = (int *)0x1234;

    printf("The slip holds %p\n", (void *)wild_slip);
    printf("About to follow it...\n");
    printf("The value is %d\n", *wild_slip);
    return 0;
}
