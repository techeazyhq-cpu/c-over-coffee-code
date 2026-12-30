#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    const int *const end = marks + CLASS_SIZE;

    printf("the end marker : %p\n", (const void *)end);
    printf("one step before: %d\n", *(end - 1));

    /* Reading here goes outside the row: end is the first address AFTER it. */
    printf("through the marker: %d\n", *end);
    return 0;
}
