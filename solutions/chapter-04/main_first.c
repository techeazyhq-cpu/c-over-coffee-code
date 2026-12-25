#include <stdio.h>

void one(void);
void two(void);
void three(void);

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
