#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Returns rows * columns ints, all zero, or NULL. The caller frees it. */
static int *create_matrix(const size_t rows, const size_t columns)
{
    if (rows == 0 || columns == 0) {
        return NULL;
    }
    if (rows > SIZE_MAX / columns) {
        return NULL;
    }
    return calloc(rows * columns, sizeof(int));
}

static int matrix_at(const int matrix[], const size_t columns,
                     const size_t row, const size_t column)
{
    return matrix[row * columns + column];
}

int main(void)
{
    const size_t rows = 3;
    const size_t columns = 4;
    int *const matrix = create_matrix(rows, columns);

    if (matrix == NULL) {
        fprintf(stderr, "No matrix.\n");
        return 1;
    }
    matrix[1 * columns + 2] = 42;
    printf("element (1,2) = %d\n", matrix_at(matrix, columns, 1, 2));
    printf("element (0,0) = %d\n", matrix_at(matrix, columns, 0, 0));

    int *const too_big = create_matrix(SIZE_MAX / 2, 3);

    printf("a wrapping request gives %s\n",
           too_big == NULL ? "NULL" : "a block");
    free(too_big);
    free(matrix);
    return 0;
}
