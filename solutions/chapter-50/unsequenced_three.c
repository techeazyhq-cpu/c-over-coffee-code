#include <stdio.h>
int main(void)
{
    int i = 1;
    i = i++;
    printf("a: i = %d\n", i);
    i = 1;
    i = ++i + 1;
    printf("b: i = %d\n", i);
    i = 1;
    printf("c: %d %d\n", i, i++);
    return 0;
}
