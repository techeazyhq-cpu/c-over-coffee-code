#include <stddef.h>
#include <stdio.h>

#define CLASS_SIZE 5

void curve_marks(const int *const marks, const size_t count)
{
    for (size_t i = 0; i < count; i++) {
        marks[i] += 5;
    }
}

int main(void)
{
    int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    curve_marks(marks, CLASS_SIZE);
    printf("first mark: %d\n", marks[0]);
    return 0;
}
