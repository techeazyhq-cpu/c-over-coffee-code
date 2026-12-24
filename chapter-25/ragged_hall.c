#include <stdio.h>

#define ROW_COUNT 3

int main(void)
{
    int front_row[] = {1, 2, 3};
    int middle_row[] = {4, 5, 6, 7, 8};
    int back_row[] = {9, 10, 11, 12, 13, 14, 15};

    int *const hall[ROW_COUNT] = {front_row, middle_row, back_row};
    const size_t row_length[ROW_COUNT] = {
        sizeof front_row / sizeof front_row[0],
        sizeof middle_row / sizeof middle_row[0],
        sizeof back_row / sizeof back_row[0],
    };

    for (size_t row = 0; row < ROW_COUNT; row++) {
        printf("row %zu (%zu seats):", row, row_length[row]);
        for (size_t seat = 0; seat < row_length[row]; seat++) {
            printf(" %2d", hall[row][seat]);
        }
        printf("\n");
    }
    printf("\nsizeof hall = %zu bytes (three slips only)\n", sizeof hall);
    return 0;
}
