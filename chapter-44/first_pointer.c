#include <stdio.h>
#include <stdlib.h>

typedef int (*binary_op_t)(int, int);

static int add(const int first, const int second)
{
    return first + second;
}

static int subtract(const int first, const int second)
{
    return first - second;
}

int main(void)
{
    binary_op_t operation = add;

    printf("operation(7, 3)       = %d\n", operation(7, 3));

    operation = subtract;
    printf("operation(7, 3)       = %d\n", operation(7, 3));
    printf("(*operation)(7, 3)    = %d\n", (*operation)(7, 3));

    const binary_op_t again = &subtract;

    printf("operation == again    : %d\n", operation == again);
    printf("operation == subtract : %d\n", operation == subtract);
    printf("sizeof operation      : %zu bytes\n", sizeof operation);
    return EXIT_SUCCESS;
}
