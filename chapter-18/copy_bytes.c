#include <stdio.h>
#include <stddef.h>

void copy_bytes(void *const destination,
                const void *const source,
                const size_t count)
{
    unsigned char *to = destination;
    const unsigned char *from = source;

    for (size_t i = 0; i < count; i++) {
        to[i] = from[i];
    }
}

int main(void)
{
    const double price = 4.75;
    double copy = 0.0;
    const int cups = 3;
    int cups_copy = 0;

    copy_bytes(&copy, &price, sizeof price);
    copy_bytes(&cups_copy, &cups, sizeof cups);

    printf("Copied price: %.2f\n", copy);
    printf("Copied cups: %d\n", cups_copy);
    return 0;
}
