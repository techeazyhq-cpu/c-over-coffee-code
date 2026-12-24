#include <stdio.h>
#include <string.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    int by_loop[CLASS_SIZE];
    int by_memcpy[CLASS_SIZE];

    for (int i = 0; i < CLASS_SIZE; i++) {
        by_loop[i] = marks[i];
    }
    memcpy(by_memcpy, marks, sizeof marks);

    by_loop[0] = 0;

    printf("marks[0]     = %d\n", marks[0]);
    printf("by_loop[0]   = %d\n", by_loop[0]);
    printf("by_memcpy[0] = %d\n", by_memcpy[0]);
    return 0;
}
