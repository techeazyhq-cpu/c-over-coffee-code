#include <stdio.h>

#define CLASS_SIZE 5

void print_row_size(const int marks[])
{
    printf("inside the function : sizeof marks = %zu\n", sizeof marks);
}

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    printf("inside main         : sizeof marks = %zu\n", sizeof marks);
    print_row_size(marks);
    return 0;
}
