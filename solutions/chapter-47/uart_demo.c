#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "uart_device_sim.h"
#include "uart_driver.h"

#define NO_LIMIT 0UL
#define TIMEOUT_ROUNDS 2000000UL
#define RECEIVE_ROUNDS 20000000UL

static void demo_send_and_echo(void)
{
    pid_t device = 0;
    uart_regs_t *const regs = start_sim_device(1, 0, &device);

    if (regs == NULL) {
        return;
    }
    puts("send hello, receive it in upper case (the device echoes):");
    const char text[] = "hello";

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (uart_send(regs, text[i], NO_LIMIT) != UART_OK) {
            puts("  send failed");
            break;
        }
        char answer = '?';
        unsigned long rounds = 0;

        while (!uart_try_receive(regs, &answer) && ++rounds < RECEIVE_ROUNDS) {
        }
        printf("  sent %c, received %c\n", text[i], answer);
    }
    stop_sim_device(device);
}

static void demo_timeout(void)
{
    pid_t device = 0;
    uart_regs_t *const regs = start_sim_device(0, 1, &device);   /* never ready */

    if (regs == NULL) {
        return;
    }
    puts("a device that never gets ready, with a timeout:");
    const uart_result_t result = uart_send(regs, 'X', TIMEOUT_ROUNDS);

    printf("  uart_send returned %s\n",
           result == UART_ERROR_TIMEOUT ? "UART_ERROR_TIMEOUT" : "UART_OK");
    stop_sim_device(device);
}

int main(const int argc, const char *const argv[])
{
    const int only_timeout = argc > 1 && strcmp(argv[1], "timeout") == 0;

    if (!only_timeout) {
        demo_send_and_echo();
    }
    demo_timeout();
    return EXIT_SUCCESS;
}
