#include <stdint.h>
#include <stdio.h>

static void print_digits_reversed(const unsigned long n, const int level)
{
    const char marker = 0;

    printf("level %d: n = %lu, marker at %p\n", level, n,
           (const void *)&marker);
    if (n >= 10) {
        print_digits_reversed(n / 10, level + 1);
    }
    printf("%lu\n", n % 10);
}

int main(void)
{
    print_digits_reversed(1234567890UL, 1);
    return 0;
}
