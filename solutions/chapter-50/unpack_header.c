/* Exercise 31: fill a struct from a char buffer with memcpy, not a cast.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -fsanitize=undefined,address
   Add -DUSE_CAST to see the unsafe version. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint32_t order_number;
    uint16_t table_number;
    uint16_t cups;
    double   total;
} order_header_t;

static order_header_t unpack_header(const unsigned char buffer[const])
{
#ifdef USE_CAST
    return *(const order_header_t *)buffer;       /* misaligned: undefined */
#else
    order_header_t header;

    memcpy(&header, buffer, sizeof header);
    return header;
#endif
}

int main(void)
{
    const order_header_t original = {.order_number = 1001, .table_number = 7,
                                     .cups = 3, .total = 12.5};
    /* The bytes start at offset 1, so the double is NOT 8-byte aligned. */
    unsigned char wire[sizeof original + 1] = {0};

    memcpy(wire + 1, &original, sizeof original);

    const order_header_t copy = unpack_header(wire + 1);

    printf("buffer address mod 8 = %zu\n", (size_t)((uintptr_t)(wire + 1) % 8));
    printf("order %u, table %u, cups %u, total %.2f\n", (unsigned)copy.order_number,
           (unsigned)copy.table_number, (unsigned)copy.cups, copy.total);
    return 0;
}
