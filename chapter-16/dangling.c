#include <stdio.h>

int *make_cups(void)
{
    int cups = 3;

    return &cups;
}

int main(void)
{
    int *slip = make_cups();

    printf("the slip holds %p\n", (void *)slip);
    return 0;
}
