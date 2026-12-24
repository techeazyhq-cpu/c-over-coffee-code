#include <stdio.h>

void second(void)
{
    printf("2. Second act\n");
}

void first(void)
{
    printf("1. First act\n");
}

void third(void)
{
    printf("3. Third act\n");
}

int main(void)
{
    first();
    second();
    third();
    return 0;
}
