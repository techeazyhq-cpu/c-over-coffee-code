#include <stdio.h>

/* Whether a plain "int" bit field is signed is up to the compiler (C11
   6.7.2), so this program only tells you about THIS compiler. That is why
   portable code writes "signed int" or "unsigned int" every time. */
struct probe {
    int bit : 1;
};

int main(void)
{
    struct probe probe = {0};

    probe.bit = 1;
    printf("a plain int bit field of 1 bit stored 1 and read back %d: %s\n",
           probe.bit, probe.bit < 0 ? "signed" : "unsigned");
    return 0;
}
