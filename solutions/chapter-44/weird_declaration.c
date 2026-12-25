#include <stdio.h>
#include <stdlib.h>

typedef int (*unary_op_t)(int);

static int double_it(const int value)
{
    return value * 2;
}

/* A function with no parameters that returns a pointer to "int function(int)". */
static int (*make_operation(void))(int)
{
    return double_it;
}

/* The same with the typedef: much easier to read. */
static unary_op_t make_operation_typedef(void)
{
    return double_it;
}

/* weird: a pointer to a function (taking nothing) that returns a pointer
   to a function (taking an int) that returns an int. */
int (*(*weird)(void))(int) = make_operation;

int main(void)
{
    printf("weird()(21)                 = %d\n", weird()(21));
    const unary_op_t made = weird();

    printf("made(4)                     = %d\n", made(4));
    printf("make_operation_typedef()(5) = %d\n", make_operation_typedef()(5));
    return EXIT_SUCCESS;
}
