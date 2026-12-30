#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>

#define LOT_SIZE 8

/* Print one line: the type, its size, its alignment and where it sits. */
#define SHOW(variable, type)                                              \
    printf("%-10s size %zu  alignment %zu  address ends in %zx  "         \
           "address mod alignment = %zu\n",                               \
           #type, sizeof(type), alignof(type),                            \
           (size_t)((uintptr_t)&(variable) & 0xF),                        \
           (size_t)((uintptr_t)&(variable) % alignof(type)))

int main(void)
{
    char a = 'a';
    short b = 1;
    int c = 2;
    long long d = 3;
    double e = 4.0;
    unsigned char lot[LOT_SIZE] = {0};

    SHOW(a, char);
    SHOW(b, short);
    SHOW(c, int);
    SHOW(d, long long);
    SHOW(e, double);

    printf("\nWhere may a 4-byte int start inside lot[%d]?\n", LOT_SIZE);
    for (size_t i = 0; i < LOT_SIZE; i++) {
        const uintptr_t address = (uintptr_t)&lot[i];

        printf("  lot[%zu] address mod 4 = %zu  %s\n", i,
               (size_t)(address % alignof(int)),
               address % alignof(int) == 0 ? "OK for an int" : "not on a line");
    }
    return 0;
}
