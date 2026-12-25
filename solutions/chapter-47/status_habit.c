#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "bit_ops.h"        /* test_bit() from Chapter 45 */

#define RX_FULL_BIT 1U
#define TX_READY_BIT 0U
#define ERROR_BIT 7U

/* The pretend status register, changed by "hardware" (here: a function). */
static volatile uint32_t status_register = 0;

/* Habit 1: read the register ONCE, then decide on the copy. */
static void handle_status(void)
{
    const uint32_t status = status_register;        /* the only real read */

    if (test_bit(status, ERROR_BIT)) {
        puts("  error: reset the device");
    }
    if (test_bit(status, RX_FULL_BIT)) {
        puts("  a letter has arrived");
    }
    if (test_bit(status, TX_READY_BIT)) {
        puts("  the transmitter is ready");
    }
}

int main(void)
{
    const uint32_t cases[] = {
        bit_mask(TX_READY_BIT),
        bit_mask(TX_READY_BIT) | bit_mask(RX_FULL_BIT),
        bit_mask(ERROR_BIT),
        0,
    };

    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        status_register = cases[i];
        printf("status 0x%02X:\n", (unsigned int)status_register);
        handle_status();
    }
    return EXIT_SUCCESS;
}
