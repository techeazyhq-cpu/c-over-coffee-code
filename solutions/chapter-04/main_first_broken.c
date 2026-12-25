#include <stdio.h>


int main(void)
{
    two();
    three();
    one();
    return 0;
}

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
