#include <stdio.h>

static void print_grid(const size_t rows, const size_t columns,
                       const int grid[rows][columns])
{
    for (size_t row = 0; row < rows; row++) {
        for (size_t column = 0; column < columns; column++) {
            printf("%3d", grid[row][column]);
        }
        printf("\n");
    }
}

int main(void)
{
    const int small_hall[2][3] = {{1, 2, 3}, {4, 5, 6}};
    const int wide_hall[2][5] = {{1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}};

    print_grid(2, 3, small_hall);
    printf("\n");
    print_grid(2, 5, wide_hall);
    return 0;
}
