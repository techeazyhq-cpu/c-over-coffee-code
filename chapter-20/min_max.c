#include <stdio.h>

#define CLASS_SIZE 10

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78, 55, 99, 83, 67, 90};
    int largest = marks[0];
    int smallest = marks[0];

    for (int i = 1; i < CLASS_SIZE; i++) {
        if (marks[i] > largest) {
            largest = marks[i];
        }
        if (marks[i] < smallest) {
            smallest = marks[i];
        }
    }

    printf("largest  = %d\n", largest);
    printf("smallest = %d\n", smallest);
    return 0;
}
