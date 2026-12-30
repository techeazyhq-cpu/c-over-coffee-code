#include <stdio.h>

static void print_int(const int value)       { printf("int: %d\n", value); }
static void print_double(const double value)
{
    printf("double: %.2f\n", value);
}
static void print_text(const char text[])    { printf("text: %s\n", text); }

/* One name, three functions. This is how <tgmath.h> works too. */
#define PRINT_VALUE(value) _Generic((value), \
    int:    print_int,                       \
    double: print_double,                    \
    char *: print_text)(value)

int main(void)
{
    char name[] = "mocha";

    PRINT_VALUE(7);
    PRINT_VALUE(2.5);
    PRINT_VALUE(name);
    return 0;
}
