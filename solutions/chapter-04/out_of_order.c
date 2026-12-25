#include <stdio.h>

void three(void)
{
    printf("three\n");
}

void one(void)
{
    printf("one\n");
}

void two(void)
{
    printf("two\n");
}

int main(void)
{
    two();
    three();
    one();
    return 0;
}
