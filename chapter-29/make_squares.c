#include <stdio.h>
#include <stdlib.h>

#define SQUARE_COUNT 6

/* The caller owns the returned block and must free it. */
static int *create_squares(const size_t count)
{
    int *const squares = malloc(count * sizeof *squares);

    if (squares == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < count; index++) {
        squares[index] = (int)(index * index);
    }
    return squares;
}

static void print_squares(const int squares[], const size_t count)
{
    for (size_t index = 0; index < count; index++) {
        printf("%d ", squares[index]);
    }
    printf("\n");
}

int main(void)
{
    int *const squares = create_squares(SQUARE_COUNT);

    if (squares == NULL) {
        return 1;
    }
    print_squares(squares, SQUARE_COUNT);
    free(squares);
    return 0;
}
