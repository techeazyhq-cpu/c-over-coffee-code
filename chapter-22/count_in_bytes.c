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

    /* Slip: sizeof marks is 20 bytes, so this asks for 20 lockers, not 5. */
    printf("average: %.1f\n", average(marks, sizeof marks));
    return 0;
}
