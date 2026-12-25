#include <stdio.h>

#define CLASS_SIZE 10

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 99, 64, 78, 55, 99, 83, 67, 90};
    int largest_index = 0;
    int smallest_index = 0;

    for (int i = 1; i < CLASS_SIZE; i++) {
        if (marks[i] > marks[largest_index]) {
            largest_index = i;
        }
        if (marks[i] < marks[smallest_index]) {
            smallest_index = i;
        }
    }

    printf("largest  = %d at index %d\n", marks[largest_index], largest_index);
    printf("smallest = %d at index %d\n", marks[smallest_index], smallest_index);
    return 0;
}
