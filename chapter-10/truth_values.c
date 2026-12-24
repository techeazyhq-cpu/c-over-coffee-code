#include <stdio.h>

static void report(const char label[], const int condition)
{
    if (condition) {
        printf("%-12s counts as true\n", label);
    } else {
        printf("%-12s counts as false\n", label);
    }
}

int main(void)
{
    const int zero = 0;
    const int seven = 7;
    const int below_zero = -1;

    report("0", zero);
    report("7", seven);
    report("-1", below_zero);
    report("3 > 2", 3 > 2);
    report("!seven", !seven);
    return 0;
}
