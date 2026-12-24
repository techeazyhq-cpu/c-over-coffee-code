#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    printf("marks[3]      = %d\n", marks[3]);
    printf("*(marks + 3)  = %d\n", *(marks + 3));
    printf("3[marks]      = %d\n", 3[marks]);

    printf("&marks[3]     = %p\n", (const void *)&marks[3]);
    printf("marks + 3     = %p\n", (const void *)(marks + 3));
    return 0;
}
