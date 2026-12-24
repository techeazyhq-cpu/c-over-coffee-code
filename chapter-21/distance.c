#include <stddef.h>
#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    const int *const first = &marks[1];
    const int *const second = &marks[4];

    const ptrdiff_t lockers_apart = second - first;
    const ptrdiff_t bytes_apart = (const char *)second - (const char *)first;

    printf("lockers apart : %td\n", lockers_apart);
    printf("bytes apart   : %td\n", bytes_apart);
    printf("first is before second? %s\n", first < second ? "yes" : "no");
    return 0;
}
