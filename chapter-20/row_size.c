#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    const size_t row_bytes = sizeof marks;
    const size_t locker_bytes = sizeof marks[0];
    const size_t locker_count = row_bytes / locker_bytes;

    printf("whole row   : %zu bytes\n", row_bytes);
    printf("one locker  : %zu bytes\n", locker_bytes);
    printf("lockers     : %zu\n", locker_count);
    return 0;
}
