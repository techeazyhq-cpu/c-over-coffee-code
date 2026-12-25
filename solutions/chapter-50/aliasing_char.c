#include <stdio.h>

static int set_both(int *const whole, char *const half)
{
    *whole = 1;
    *half = 2;
    return *whole;
}

int main(void)
{
    int box = 0;

    /* the same memory, reached through two pointers of different types */
    printf("set_both returns %d\n", set_both(&box, (char *)&box));
    printf("box now holds    %d\n", box);
    return 0;
}
