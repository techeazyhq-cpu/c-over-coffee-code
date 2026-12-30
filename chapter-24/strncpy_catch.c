#include <stdio.h>
#include <string.h>

#define CUP_SIZE 6

static void show_bytes(const char *const label,
                       const char *const cup,
                       const size_t size)
{
    printf("%-22s", label);
    for (size_t i = 0; i < size; i++) {
        if (cup[i] == '\0') {
            printf(" \\0");
        } else {
            printf("  %c", cup[i]);
        }
    }
    printf("\n");
}

int main(void)
{
    char long_order[CUP_SIZE];
    char short_order[CUP_SIZE];
    char guarded_order[CUP_SIZE];

    strncpy(long_order, "Cappuccino", sizeof long_order);
    strncpy(short_order, "Hi", sizeof short_order);

    strncpy(guarded_order, "Cappuccino", sizeof guarded_order - 1);
    guarded_order[sizeof guarded_order - 1] = '\0';

    show_bytes("strncpy, long text:", long_order, sizeof long_order);
    show_bytes("strncpy, short text:", short_order, sizeof short_order);
    show_bytes("strncpy + own tile:", guarded_order, sizeof guarded_order);
    return 0;
}
