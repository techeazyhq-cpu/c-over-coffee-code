#ifndef UART_DRIVER_H
#define UART_DRIVER_H

#include <stdbool.h>
#include <stddef.h>

#include "uart_regs.h"

typedef enum {
    UART_OK,
    UART_ERROR_TIMEOUT
} uart_result_t;

/* One read of the status register: always one real read. */
uint32_t uart_read_status_once(const uart_regs_t *regs);

/* Waits for the transmitter, then sends one letter. Gives up after
 * max_waits rounds (0 means: wait for ever, like the first version). */
uart_result_t uart_send(uart_regs_t *regs, char letter, unsigned long max_waits);

/* Sends every letter of the text. The text is only read: const char[]. */
uart_result_t uart_send_text(uart_regs_t *regs, const char text[],
                             unsigned long max_waits);

/* If a letter has arrived, stores it in *letter and returns true. */
bool uart_try_receive(uart_regs_t *regs, char *letter);

#endif
