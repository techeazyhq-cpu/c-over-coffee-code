#include <stdio.h>

int main(void)
{
    int *slip;

    printf("The slip holds %p\n", (void *)slip);
    printf("The value is %d\n", *slip);
    return 0;
}
