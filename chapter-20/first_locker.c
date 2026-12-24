#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    printf("the name marks      : %p\n", (const void *)marks);
    printf("the first locker    : %p\n", (const void *)&marks[0]);
    printf("the second locker   : %p\n", (const void *)&marks[1]);
    return 0;
}
