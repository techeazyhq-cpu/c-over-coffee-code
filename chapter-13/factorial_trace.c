#include <stdio.h>

#define SPACES_PER_LEVEL 2

void print_indent(const int depth)
{
    printf("%*s", depth * SPACES_PER_LEVEL, "");
}

unsigned long long factorial(const int number, const int depth)
{
    print_indent(depth);
    printf("factorial(%d) starts\n", number);

    if (number <= 1) {
        print_indent(depth);
        printf("factorial(%d) is the base case: returns 1\n", number);
        return 1;
    }

    const unsigned long long result = number * factorial(number - 1, depth + 1);

    print_indent(depth);
    printf("factorial(%d) returns %llu\n", number, result);
    return result;
}

int main(void)
{
    factorial(4, 0);
    return 0;
}
