#include <stdio.h>

/* _Generic picks one expression by looking at the TYPE of its first
   argument. The choice is made while compiling. */
#define TYPE_NAME(value) _Generic((value), \
    char:        "char",                    \
    _Bool:       "_Bool",                   \
    unsigned char: "unsigned char",         \
    int:         "int",                     \
    unsigned:    "unsigned",                \
    long:        "long",                    \
    float:       "float",                   \
    double:      "double",                  \
    char *:      "char *",                  \
    const char *: "const char *",           \
    default:     "something else")

#define SHOW(value) printf("%-12s -> %s\n", #value, TYPE_NAME(value))

int main(void)
{
    const int cups = 3;
    char letter = 'q';

    SHOW(42);
    SHOW(42L);
    SHOW(42u);
    SHOW(3.5);
    SHOW(3.5f);
    SHOW(cups);
    SHOW(letter);
    SHOW('q');
    SHOW("espresso");
    SHOW(&cups);
    SHOW((_Bool)1);
    SHOW(sizeof(int));
    SHOW((unsigned char)7);
    return 0;
}
