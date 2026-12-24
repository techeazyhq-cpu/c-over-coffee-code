#include <stdio.h>

int main(void)
{
    int *cups_slip = NULL;

    {
        int cups = 3;

        cups_slip = &cups;
        printf("inside the block:  *cups_slip = %d\n", *cups_slip);
    }

    printf("after the block:   *cups_slip = %d\n", *cups_slip);
    return 0;
}
