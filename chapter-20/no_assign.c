#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    int backup[CLASS_SIZE];

    backup = marks;

    printf("%d\n", backup[0]);
    return 0;
}
