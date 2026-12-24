#include <stdio.h>

int cups_sold = 0;                /* global, defined here */

void reset_till(void);            /* defined in the other file */

int main(void)
{
    cups_sold = cups_sold + 5;
    printf("before: %d cups sold\n", cups_sold);
    reset_till();
    printf("after:  %d cups sold\n", cups_sold);
    return 0;
}
