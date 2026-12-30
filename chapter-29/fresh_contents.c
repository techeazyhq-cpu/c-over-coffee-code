#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNIT_BYTES 48
#define LATER_PART 24
#define SHOW_COUNT 8

static void show_bytes(const char label[], const unsigned char bytes[],
                       const int first)
{
    printf("%-15s", label);
    for (int index = 0; index < SHOW_COUNT; index++) {
        printf(" %02x", bytes[first + index]);
    }
    printf("\n");
}

int main(void)
{
    unsigned char *const first = malloc(UNIT_BYTES);

    if (first == NULL) {
        return 1;
    }
    memset(first, 0xAA, UNIT_BYTES);
    show_bytes("tenant one:", first, LATER_PART);

    const uintptr_t first_address = (uintptr_t)first;

    free(first);

    unsigned char *const second = malloc(UNIT_BYTES);
    unsigned char *const zeroed = calloc(1, UNIT_BYTES);

    if (second == NULL || zeroed == NULL) {
        return 1;
    }
    printf("same unit again? %s\n",
           (uintptr_t)second == first_address ? "yes" : "no");
    show_bytes("malloc, 0-7:", second, 0);
    show_bytes("malloc, 24-31:", second, LATER_PART);
    show_bytes("calloc, 24-31:", zeroed, LATER_PART);

    free(second);
    free(zeroed);
    return 0;
}
