#include <stdio.h>

int main(void)
{
    int i = 1;

    i = i++ + ++i;
    printf("i = %d\n", i);
    return 0;
}
