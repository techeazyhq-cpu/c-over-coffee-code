#include <stddef.h>
#include <stdio.h>

#define CLASS_SIZE 5

/* Two spellings of the same parameter. The compiler treats them alike. */
size_t bytes_seen(const int marks[]);
size_t bytes_seen(const int *const marks);

size_t bytes_seen(const int *const marks)
{
    return sizeof marks;
}

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    const int short_row[2] = {10, 20};

    printf("row of %d, function sees a slip of %zu bytes\n",
           CLASS_SIZE, bytes_seen(marks));
    printf("row of 2, function sees a slip of %zu bytes\n",
           bytes_seen(short_row));
    return 0;
}
