#include <stdio.h>
#include <stdlib.h>

typedef int (*binary_op_t)(int, int);

static int add(const int first, const int second)
{
    return first + second;
}

static int square(const int value)
{
    return value * value;
}

int main(void)
{
    binary_op_t first_try = add(2, 3);
    binary_op_t second_try = square;

    printf("%d\n", first_try(1, 1));
    printf("%d\n", second_try(1, 1));
    return EXIT_SUCCESS;
}
