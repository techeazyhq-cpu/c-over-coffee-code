#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

struct order_line {
    uint16_t item_code;
    uint8_t  quantity;
    uint8_t  size_code;
    uint8_t  extra_shot;
    uint32_t price_cents;
};

/* Checked while compiling. If a promise breaks, there is no program. */
static_assert(CHAR_BIT == 8, "this code needs 8-bit bytes");
static_assert(sizeof(struct order_line) == 8, "order_line must be 8 bytes");

int main(void)
{
    printf("order_line is %zu bytes\n", sizeof(struct order_line));
    return 0;
}
