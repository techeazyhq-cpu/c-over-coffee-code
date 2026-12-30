#include <stdio.h>
#include <time.h>

#define SIZE 8192

static int big_grid[SIZE][SIZE];

static double seconds_since(const clock_t start)
{
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

int main(void)
{
    long long total = 0;

    for (size_t row = 0; row < SIZE; row++) {
        for (size_t column = 0; column < SIZE; column++) {
            big_grid[row][column] = (int)(row + column) % 7;
        }
    }

    const clock_t row_start = clock();
    for (size_t row = 0; row < SIZE; row++) {
        for (size_t column = 0; column < SIZE; column++) {
            total += big_grid[row][column];
        }
    }
    const double row_time = seconds_since(row_start);

    const clock_t column_start = clock();
    for (size_t column = 0; column < SIZE; column++) {
        for (size_t row = 0; row < SIZE; row++) {
            total += big_grid[row][column];
        }
    }
    const double column_time = seconds_since(column_start);

    printf("row by row       : %.3f seconds\n", row_time);
    printf("column by column : %.3f seconds\n", column_time);
    printf("(total %lld, printed so the compiler cannot skip the work)\n",
           total);
    return 0;
}
