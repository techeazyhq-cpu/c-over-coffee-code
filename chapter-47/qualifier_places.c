#include <stdint.h>

#define STATUS_ADDRESS 0x40001000UL

/* 1: the thing pointed at is volatile; the pointer can move       */
volatile uint32_t *data_port;

/* 2: the pointer is volatile; the thing pointed at is ordinary    */
uint32_t *volatile current_slot;

/* 3: a fixed address, and the register behind it is read-only     */
const volatile uint32_t *const status_port =
    (const volatile uint32_t *)STATUS_ADDRESS;

void write_to_read_only(void)
{
    *status_port = 0;            /* error: the register is read-only  */
    status_port = data_port;     /* error: the address is fixed       */
}
