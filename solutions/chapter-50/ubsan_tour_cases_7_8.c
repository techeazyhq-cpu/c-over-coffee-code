#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define ROW_COUNT 4

static int add_one(const int value)
{
    return value + 1;
}

static int shift_left(const int value, const int amount)
{
    return value << amount;
}

static int divide(const int top, const int bottom)
{
    return top / bottom;
}

static int to_int(const double value)
{
    return (int)value;
}

static int uninitialised_read(void)
{
    int leftover;

    return leftover + 1;
}

static int read_through(const int *const pointer)
{
    return *pointer;
}

int main(const int argc, const char *const argv[])
{
    const int rows[ROW_COUNT] = {10, 20, 30, 40};
    int result = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: %s case_number (1 to 6)\n", argv[0]);
        return EXIT_FAILURE;
    }
    switch (atoi(argv[1])) {
    case 1: result = add_one(INT_MAX); break;
    case 2: result = shift_left(1, 32); break;
    case 3: result = divide(10, argc - 2); break;
    case 4: result = rows[ROW_COUNT]; break;
    case 5: result = read_through(NULL); break;
    case 6: result = -INT_MAX - 1; result = -result; break;
    case 7: result = to_int(3000000000.0); break;
    case 8: result = uninitialised_read(); break;
    default: fprintf(stderr, "no such case\n"); return EXIT_FAILURE;
    }
    printf("result = %d\n", result);
    return 0;
}
