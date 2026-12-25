#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "bit_ops.h"

/* The 16-bit order code: where each field starts and how wide it is. */
#define TABLE_SHIFT 0U
#define TABLE_WIDTH 6U
#define SIZE_SHIFT 6U
#define SIZE_WIDTH 2U
#define SHOTS_SHIFT 8U
#define SHOTS_WIDTH 2U
#define HEAT_SHIFT 10U
#define HEAT_WIDTH 2U
#define MILK_BIT 12U
#define SUGAR_BIT 13U
#define DECAF_BIT 14U
#define RESERVED_MASK 0x8000U     /* only bit 15 is still free */

#define MAX_TABLE 63U
#define MAX_SHOTS 3U
#define HEX_BASE 16

typedef enum { SIZE_SMALL, SIZE_MEDIUM, SIZE_LARGE, SIZE_COUNT } cup_size_t;
typedef enum { HEAT_ICED, HEAT_WARM, HEAT_HOT, HEAT_COUNT } heat_t;

typedef struct {
    unsigned int table_number;
    cup_size_t size;
    unsigned int shots;
    heat_t heat;
    bool milk;
    bool sugar;
    bool decaf;
} order_t;

static const char *const size_names[SIZE_COUNT] = {"small", "medium", "large"};
static const char *const heat_names[HEAT_COUNT] = {"iced", "warm", "hot"};

static bool order_is_valid(const order_t *const order)
{
    return order->table_number <= MAX_TABLE &&
           (unsigned int)order->size < SIZE_COUNT &&
           order->shots <= MAX_SHOTS && (unsigned int)order->heat < HEAT_COUNT;
}

static bool order_pack(const order_t *const order, uint16_t *const code)
{
    if (!order_is_valid(order)) {
        return false;
    }
    uint32_t packed = 0;

    packed = set_field(packed, TABLE_SHIFT, TABLE_WIDTH, order->table_number);
    packed = set_field(packed, SIZE_SHIFT, SIZE_WIDTH, (uint32_t)order->size);
    packed = set_field(packed, SHOTS_SHIFT, SHOTS_WIDTH, order->shots);
    packed = set_field(packed, HEAT_SHIFT, HEAT_WIDTH, (uint32_t)order->heat);
    if (order->milk) {
        packed = set_bit(packed, MILK_BIT);
    }
    if (order->sugar) {
        packed = set_bit(packed, SUGAR_BIT);
    }
    if (order->decaf) {
        packed = set_bit(packed, DECAF_BIT);
    }
    *code = (uint16_t)packed;
    return true;
}

static bool order_unpack(const uint16_t code, order_t *const order)
{
    if ((code & RESERVED_MASK) != 0) {
        return false;
    }
    order->table_number = get_field(code, TABLE_SHIFT, TABLE_WIDTH);
    order->size = (cup_size_t)get_field(code, SIZE_SHIFT, SIZE_WIDTH);
    order->shots = get_field(code, SHOTS_SHIFT, SHOTS_WIDTH);
    order->heat = (heat_t)get_field(code, HEAT_SHIFT, HEAT_WIDTH);
    order->milk = test_bit(code, MILK_BIT);
    order->sugar = test_bit(code, SUGAR_BIT);
    order->decaf = test_bit(code, DECAF_BIT);
    return order_is_valid(order);
}

static void print_code_bits(const uint16_t code)
{
    for (int bit_index = 15; bit_index >= 0; bit_index--) {
        putchar(test_bit(code, (unsigned int)bit_index) ? '1' : '0');
        if (bit_index % 4 == 0 && bit_index != 0) {
            putchar(' ');
        }
    }
}

static void print_order(const order_t *const order)
{
    printf("table %u: %s %s coffee, %u shot%s%s%s%s\n", order->table_number,
           size_names[order->size], heat_names[order->heat], order->shots,
           order->shots == 1 ? "" : "s", order->milk ? ", milk" : "",
           order->sugar ? ", sugar" : "", order->decaf ? ", decaf" : "");
}

static void show_code(const uint16_t code)
{
    order_t order;

    printf("0x%04X  ", code);
    print_code_bits(code);
    printf("  ");
    if (order_unpack(code, &order)) {
        print_order(&order);
    } else {
        puts("not a valid order code");
    }
}

int main(const int argc, const char *const argv[])
{
    if (argc > 1) {
        for (int index = 1; index < argc; index++) {
            show_code((uint16_t)strtoul(argv[index], NULL, HEX_BASE));
        }
        return EXIT_SUCCESS;
    }
    const order_t orders[] = {
        {7, SIZE_LARGE, 2, HEAT_HOT, true, false, true},
        {12, SIZE_SMALL, 1, HEAT_ICED, false, true, false},
        {63, SIZE_MEDIUM, 3, HEAT_WARM, true, true, false},
        {64, SIZE_SMALL, 0, HEAT_HOT, false, false, false},
    };

    for (size_t index = 0; index < sizeof orders / sizeof orders[0]; index++) {
        uint16_t code;

        if (order_pack(&orders[index], &code)) {
            show_code(code);
        } else {
            printf("table %u: cannot pack, a field is too big\n",
                   orders[index].table_number);
        }
    }
    printf("\nsizeof(order_t) = %zu bytes, sizeof(uint16_t) = %zu bytes\n",
           sizeof(order_t), sizeof(uint16_t));
    return EXIT_SUCCESS;
}
