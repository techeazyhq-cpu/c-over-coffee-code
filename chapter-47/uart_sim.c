#define _GNU_SOURCE
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#ifndef REG
#define REG volatile              /* build with -DREG= to remove it */
#endif

#define UART_BASE      0x40001000UL
#define STATUS_TX_READY 0x1U
#define CONTROL_SEND    0x1U
#define BYTE_TIME_NS   5000000L   /* the "wire" needs 5 ms per letter */

typedef struct {
    REG uint32_t status;          /* offset 0: bit 0 = ready for a letter */
    REG uint32_t data;            /* offset 4: the letter to send         */
    REG uint32_t control;         /* offset 8: bit 0 = send it now        */
} uart_regs_t;

#define UART ((uart_regs_t *)UART_BASE)

static void pause_ns(const long nanoseconds)
{
    const struct timespec delay = { 0, nanoseconds };
    nanosleep(&delay, NULL);
}

/* The driver: the code that talks to the hardware. */
static void uart_send(const char letter)
{
    while ((UART->status & STATUS_TX_READY) == 0) {
        /* wait until the device says it is ready */
    }
    UART->status = 0;                 /* take the transmitter */
    UART->data = (uint32_t)letter;
    UART->control = CONTROL_SEND;
}

/* The "hardware": a second process that watches the same memory.
   Real hardware always looks at the real registers, so it reads
   and writes through volatile pointers, whatever flags we build with. */
static uint32_t hw_read(const unsigned long offset)
{
    return *(volatile uint32_t *)(UART_BASE + offset);
}

static void hw_write(const unsigned long offset, const uint32_t value)
{
    *(volatile uint32_t *)(UART_BASE + offset) = value;
}

static void run_device(void)
{
    prctl(PR_SET_PDEATHSIG, SIGKILL);         /* die with the parent */
    hw_write(0, STATUS_TX_READY);
    for (;;) {
        if (hw_read(8) == CONTROL_SEND) {
            const char letter = (char)hw_read(4);
            hw_write(8, 0);                   /* letter accepted */
            pause_ns(BYTE_TIME_NS);
            printf("  wire: %c\n", letter);
            fflush(stdout);
            hw_write(0, STATUS_TX_READY);     /* ready again */
        }
    }
}

int main(void)
{
    void *const page = mmap((void *)UART_BASE, 4096,
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
                            -1, 0);
    if (page == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    const pid_t device = fork();
    if (device == 0) {
        run_device();
    }
    pause_ns(50000000L);                      /* let the device start */

    const char text[] = "HELLO";
    for (int i = 0; text[i] != '\0'; i++) {
        uart_send(text[i]);
    }

    pause_ns(100000000L);                     /* let the wire finish */
    kill(device, SIGKILL);
    waitpid(device, NULL, 0);
    return 0;
}
