#include <stdint.h>
#include <stdio.h>

#define BYTE_BITS 8
#define NIBBLE_BITS 4

static void print_bits(const uint8_t value)
{
    for (int bit_index = BYTE_BITS - 1; bit_index >= 0; bit_index--) {
        putchar(((value >> bit_index) & 1U) != 0 ? '1' : '0');
        if (bit_index == NIBBLE_BITS) {
            putchar(' ');
        }
    }
}

static void show(const char label[], const uint8_t value)
{
    printf("%-15s ", label);
    print_bits(value);
    printf("   0x%02X  %3u\n", value, value);
}

int main(void)
{
    const uint8_t first = 0x6C;
    const uint8_t second = 0xA5;

    show("first", first);
    show("second", second);
    puts("");
    show("first & second", (uint8_t)(first & second));
    show("first | second", (uint8_t)(first | second));
    show("first ^ second", (uint8_t)(first ^ second));
    show("~first", (uint8_t)~first);
    show("first << 2", (uint8_t)(first << 2));
    show("first >> 2", (uint8_t)(first >> 2));
    return 0;
}
