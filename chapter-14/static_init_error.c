#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    static int lucky_number = rand();

    printf("lucky_number = %d\n", lucky_number);
    return 0;
}
