#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    const int *slip = marks;

    printf("sizeof marks      = %zu bytes (the whole row)\n", sizeof marks);
    printf("sizeof slip       = %zu bytes (one address)\n", sizeof slip);
    printf("slip + 1 is fine  : %p\n", (const void *)(slip + 1));
    return 0;
}
