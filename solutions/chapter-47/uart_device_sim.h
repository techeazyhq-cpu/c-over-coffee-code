#ifndef UART_DEVICE_SIM_H
#define UART_DEVICE_SIM_H

/* A pretend UART: a second process that shares one page of memory with the
 * driver. Include this after defining _GNU_SOURCE. The device always uses
 * volatile pointers, like real hardware does. */
#include <ctype.h>
#include <signal.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "uart_regs.h"

#define SIM_PAGE_SIZE 4096
#define BYTE_TIME_NS 5000000L           /* 5 ms on the wire per letter */
#define START_DELAY_NS 50000000L
#define FINISH_DELAY_NS 100000000L
#define STATUS_OFFSET 0UL
#define TX_DATA_OFFSET 4UL
#define CONTROL_OFFSET 8UL
#define RX_DATA_OFFSET 12UL

static void pause_ns(const long nanoseconds)
{
    const struct timespec delay = { 0, nanoseconds };

    nanosleep(&delay, NULL);
}

static uint32_t hw_read(const unsigned long offset)
{
    return *(volatile uint32_t *)(UART_BASE + offset);
}

static void hw_write(const unsigned long offset, const uint32_t value)
{
    *(volatile uint32_t *)(UART_BASE + offset) = value;
}

/* echo_upper: also send every letter back, in upper case, to the receiver. */
static void run_device(const int echo_upper, const int stuck)
{
    prctl(PR_SET_PDEATHSIG, SIGKILL);
    if (!stuck) {
        hw_write(STATUS_OFFSET, UART_STATUS_TX_READY);
    }
    for (;;) {
        const uint32_t control = hw_read(CONTROL_OFFSET);

        if ((control & UART_CONTROL_RX_ACK) != 0) {
            hw_write(STATUS_OFFSET, hw_read(STATUS_OFFSET) & ~UART_STATUS_RX_FULL);
            hw_write(CONTROL_OFFSET, hw_read(CONTROL_OFFSET) & ~UART_CONTROL_RX_ACK);
        }
        if ((control & UART_CONTROL_SEND) != 0) {
            const char letter = (char)hw_read(TX_DATA_OFFSET);

            hw_write(CONTROL_OFFSET, 0);
            pause_ns(BYTE_TIME_NS);
            printf("  wire: %c\n", letter);
            fflush(stdout);
            if (echo_upper) {
                hw_write(RX_DATA_OFFSET, (uint32_t)toupper((unsigned char)letter));
                hw_write(STATUS_OFFSET, hw_read(STATUS_OFFSET) | UART_STATUS_RX_FULL);
            }
            hw_write(STATUS_OFFSET, hw_read(STATUS_OFFSET) | UART_STATUS_TX_READY);
        }
    }
}

/* Maps the page and starts the device. Returns the registers, or NULL. */
static uart_regs_t *start_sim_device(const int echo_upper, const int stuck,
                                     pid_t *const device)
{
    void *const page = mmap((void *)UART_BASE, SIM_PAGE_SIZE,
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
                            -1, 0);
    if (page == MAP_FAILED) {
        perror("mmap");
        return NULL;
    }
    fflush(stdout);                             /* do not copy buffered text */
    *device = fork();
    if (*device == 0) {
        run_device(echo_upper, stuck);
    }
    pause_ns(START_DELAY_NS);
    return (uart_regs_t *)UART_BASE;
}

static void stop_sim_device(const pid_t device)
{
    pause_ns(FINISH_DELAY_NS);
    kill(device, SIGKILL);
    waitpid(device, NULL, 0);
    munmap((void *)UART_BASE, SIM_PAGE_SIZE);      /* so that we can map again */
}

#endif
