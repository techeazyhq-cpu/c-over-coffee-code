/* Exercise 28: FORMAT_OF and PRINT with _Generic.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic */
#include <stdio.h>

#define FORMAT_OF(x) _Generic((x),        \
    char:               "%c",             \
    int:                "%d",             \
    unsigned:           "%u",             \
    long:               "%ld",            \
    unsigned long:      "%lu",            \
    long long:          "%lld",           \
    float:              "%f",             \
    double:             "%f",             \
    char *:             "%s",             \
    const char *:       "%s",             \
    default:            "%p")

/* The format is not a string literal, so a "\n" cannot be glued on. */
#define PRINT(x)                          \
    do {                                  \
        printf(FORMAT_OF(x), (x));        \
        putchar('\n');                    \
    } while (0)

int main(void)
{
    const int cups = 12;
    const long beans = 123456789L;
    const double price = 3.5;
    const char *const name = "espresso";

    PRINT(cups);
    PRINT(beans);
    PRINT(price);
    PRINT(2.5f);
    PRINT(name);
    PRINT("latte");
    PRINT('q');
    return 0;
}
