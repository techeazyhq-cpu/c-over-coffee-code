#include <stdio.h>

/* A 3-bit field: signed holds -4 to 3, unsigned holds 0 to 7. */
struct small_numbers {
    signed int level : 3;
    unsigned int count : 3;
};

int main(void)
{
    struct small_numbers numbers = {.level = 0, .count = 0};
    const int five = 5;

    numbers.level = five;
    numbers.count = (unsigned int)five;

    printf("level (signed, 3 bits)   : stored 5, read %d\n", numbers.level);
    printf("count (unsigned, 3 bits) : stored 5, read %u\n", numbers.count);
    return 0;
}
