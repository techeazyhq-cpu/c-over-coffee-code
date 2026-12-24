#include <stdio.h>

void third_call(const int depth)
{
    printf("third_call:  depth = %d, lives at %p\n", depth, (const void *)&depth);
}

void second_call(const int depth)
{
    printf("second_call: depth = %d, lives at %p\n", depth, (const void *)&depth);
    third_call(depth + 1);
}

void first_call(const int depth)
{
    printf("first_call:  depth = %d, lives at %p\n", depth, (const void *)&depth);
    second_call(depth + 1);
}

int main(void)
{
    first_call(1);
    printf("--- the three calls have finished; now one new call ---\n");
    second_call(2);
    return 0;
}
