#include <stddef.h>
#include <stdio.h>

#define CLASS_SIZE 5

double average(const int *const marks, const size_t count)
{
    if (count == 0) {
        return 0.0;
    }

    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += marks[i];
    }
    return (double)total / (double)count;
}

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    const size_t count = sizeof marks / sizeof marks[0];

    printf("all %zu marks    : %.1f\n", count, average(marks, count));
    printf("middle three    : %.1f\n", average(marks + 1, 3));
    printf("no marks at all : %.1f\n", average(marks, 0));
    return 0;
}
