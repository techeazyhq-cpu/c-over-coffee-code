#include <stdio.h>

#define ROW_SIZE 3

int main(void)
{
    const int first[ROW_SIZE] = {1, 2, 3};
    const int second[ROW_SIZE] = {1, 2, 3};

    if (first == second) {
        printf("the rows are equal\n");
    } else {
        printf("the rows are different\n");
    }

    int same = 1;
    for (int i = 0; i < ROW_SIZE; i++) {
        if (first[i] != second[i]) {
            same = 0;
        }
    }
    printf("compared locker by locker: %s\n", same ? "same" : "different");
    return 0;
}
