#include <stdio.h>

int total;              /* outside every function */

int main(void)
{
    int local;          /* inside a function */

    printf("global total = %d\n", total);
    printf("local  local = %d\n", local);
    return 0;
}
