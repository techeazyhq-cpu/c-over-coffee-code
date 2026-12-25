#ifndef UART_REGS_H
#define UART_REGS_H

#include <stdint.h>

/* The register layout of the pretend UART: what the hardware looks like.
 * This belongs in a header, because the driver, the tests and the pretend
 * device all have to agree on it. Build with -DREG= to remove volatile and
 * see what the optimiser does. */
#ifndef REG
#define REG volatile
#endif

#define UART_BASE        0x40001000UL

#define UART_STATUS_TX_READY 0x1U     /* bit 0: ready for a letter          */
#define UART_STATUS_RX_FULL  0x2U     /* bit 1: a received letter is waiting */
#define UART_CONTROL_SEND    0x1U     /* bit 0: send the letter in tx_data  */
#define UART_CONTROL_RX_ACK  0x2U     /* bit 1: "I have read the letter"    */

typedef struct {
    REG uint32_t status;              /* offset 0x0 */
    REG uint32_t tx_data;             /* offset 0x4 */
    REG uint32_t control;             /* offset 0x8 */
    REG uint32_t rx_data;             /* offset 0xC */
} uart_regs_t;

#endif
