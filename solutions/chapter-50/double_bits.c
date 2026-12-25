/* Exercise 30: the bits of a double with memcpy.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint64_t copy_bits_of_double(const double value)
{
    uint64_t bits = 0;

    memcpy(&bits, &value, sizeof bits);
    return bits;
}

static void show(const char label[const], const double value)
{
    printf("%-6s 0x%016llx\n", label, (unsigned long long)copy_bits_of_double(value));
}

int main(void)
{
    show("1.0", 1.0);
    show("-0.0", -0.0);
    show("0.0", 0.0);
    show("NAN", NAN);
    show("-NAN", -NAN);
    show("INF", INFINITY);
    return 0;
}
