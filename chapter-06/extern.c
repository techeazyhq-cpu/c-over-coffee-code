#include <stdio.h>

extern int cups;        /* declaration: "a jar called cups exists somewhere" */

int main(void)
{
    printf("cups = %d\n", cups);
    return 0;
}
