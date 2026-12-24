#include <stdio.h>

static int add_cups();

int main(void)
{
    printf("%d\n", add_cups(2, 3));
    return 0;
}

static int add_cups(first, second)
int first;
int second;
{
    return first + second;
}
