#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define BYTES_PER_LINE 16

static void dump_hex(const void *const data, const size_t size)
{
    const unsigned char *const bytes = data;

    for (size_t offset = 0; offset < size; offset += BYTES_PER_LINE) {
        printf("%04zx ", offset);
        for (size_t index = offset;
             index < offset + BYTES_PER_LINE && index < size; index++) {
            printf(" %02x", bytes[index]);
        }
        printf("\n");
    }
}

struct order_loose {
    char size_code;
    int cup_count;
    char is_paid;
    double price;
};

int main(void)
{
    const int number = 0x12345678;
    const double price = 4.5;
    struct order_loose order;

    memset(&order, 0xEE, sizeof order); /* mark the gaps */
    order.size_code = 'M';
    order.cup_count = 3;
    order.is_paid = 1;
    order.price = 4.5;

    printf("an int:\n");
    dump_hex(&number, sizeof number);
    printf("a double:\n");
    dump_hex(&price, sizeof price);
    printf("an order_loose (gaps were pre-filled with ee):\n");
    dump_hex(&order, sizeof order);
    return 0;
}
