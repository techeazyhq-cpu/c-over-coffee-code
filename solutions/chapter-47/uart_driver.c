#include "uart_driver.h"

uint32_t uart_read_status_once(const uart_regs_t *const regs)
{
    return regs->status;                    /* exactly one read */
}

uart_result_t uart_send(uart_regs_t *const regs, const char letter,
                        const unsigned long max_waits)
{
    unsigned long waits = 0;

    /* The loop must call the function in EVERY round: the device changes the
       register while we wait, so each decision needs a new, real read. */
    while ((uart_read_status_once(regs) & UART_STATUS_TX_READY) == 0) {
        waits++;
        if (max_waits != 0 && waits >= max_waits) {
            return UART_ERROR_TIMEOUT;
        }
    }
    regs->status = 0;                       /* take the transmitter */
    regs->tx_data = (uint32_t)(unsigned char)letter;
    regs->control = UART_CONTROL_SEND;
    return UART_OK;
}

uart_result_t uart_send_text(uart_regs_t *const regs, const char text[],
                             const unsigned long max_waits)
{
    for (size_t i = 0; text[i] != '\0'; i++) {
        const uart_result_t result = uart_send(regs, text[i], max_waits);

        if (result != UART_OK) {
            return result;
        }
    }
    return UART_OK;
}

bool uart_try_receive(uart_regs_t *const regs, char *const letter)
{
    const uint32_t status = uart_read_status_once(regs);   /* habit 1 */

    if ((status & UART_STATUS_RX_FULL) == 0) {
        return false;
    }
    *letter = (char)regs->rx_data;
    regs->control = UART_CONTROL_RX_ACK;    /* tell the device: letter taken */
    return true;
}
