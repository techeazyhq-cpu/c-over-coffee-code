#include <stdio.h>

int main(void)
{
    int mine = 10;
    int yours = mine;   /* copy the contents, not the jar */

    mine = 99;
    printf("mine  = %d\n", mine);
    printf("yours = %d\n", yours);
    return 0;
}
