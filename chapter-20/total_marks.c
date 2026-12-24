#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    int total = 0;

    for (int i = 0; i < CLASS_SIZE; i++) {
        total += marks[i];
    }

    const double average = (double)total / CLASS_SIZE;

    printf("total   = %d\n", total);
    printf("average = %.1f\n", average);
    return 0;
}
