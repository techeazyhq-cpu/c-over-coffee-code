#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};
    const int *walker = marks + CLASS_SIZE;

    while (walker != marks) {
        walker--;
        printf("locker %td holds %d\n", walker - marks, *walker);
    }
    return 0;
}
