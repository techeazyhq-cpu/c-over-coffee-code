#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "uart_driver.h"

/* A host test: no device, no mmap. The registers are a plain struct on the
 * stack, and the driver gets its address as a parameter. */
int main(void)
{
    uart_regs_t regs = { .status = UART_STATUS_TX_READY, .tx_data = 0,
                         .control = 0, .rx_data = 0 };

    assert(uart_send(&regs, 'H', 0) == UART_OK);
    assert(regs.tx_data == (uint32_t)'H');          /* the letter is in place */
    assert(regs.control == UART_CONTROL_SEND);      /* "send now" is set      */
    assert(regs.status == 0);                       /* transmitter taken      */

    /* The device is not ready: with a limit, the driver must give up. */
    assert(uart_send(&regs, 'I', 1000) == UART_ERROR_TIMEOUT);
    assert(regs.tx_data == (uint32_t)'H');          /* nothing was written    */

    /* The receive side. */
    char letter = '?';

    assert(!uart_try_receive(&regs, &letter));      /* nothing has arrived    */
    assert(letter == '?');
    regs.status |= UART_STATUS_RX_FULL;
    regs.rx_data = (uint32_t)'Q';
    assert(uart_try_receive(&regs, &letter));
    assert(letter == 'Q');
    assert((regs.control & UART_CONTROL_RX_ACK) != 0);   /* we acknowledged   */

    /* A whole text, with the transmitter ready: only the last letter is left
       in the register, because nothing takes the others in this test. */
    regs.status = UART_STATUS_TX_READY;
    assert(uart_send_text(&regs, "", 0) == UART_OK);     /* empty: no change   */
    assert(regs.status == UART_STATUS_TX_READY);
    assert(uart_send_text(&regs, "Z", 0) == UART_OK);
    assert(regs.tx_data == (uint32_t)'Z');

    puts("all host tests passed");
    return EXIT_SUCCESS;
}
