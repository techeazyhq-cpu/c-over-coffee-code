#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#ifndef REG
#define REG volatile
#endif

#define CLOCK_BASE 0x40003000UL
#define PAGE_SIZE_BYTES 4096
#define CLOCK_PERIOD_NS 100000L         /* the clock ticks every 0.1 ms */
#define WAIT_NS 2000000L

typedef struct {
    REG uint32_t counter;               /* counts up by itself */
} clock_regs_t;

#define CLOCK ((clock_regs_t *)CLOCK_BASE)

/* Two reads of the clock. With volatile the compiler must keep both loads. */
uint32_t clock_difference(clock_regs_t *const clock)
{
    const uint32_t first = clock->counter;
    const uint32_t second = clock->counter;

    return second - first;
}

static void pause_ns(const long nanoseconds)
{
    const struct timespec delay = { 0, nanoseconds };

    nanosleep(&delay, NULL);
}

/* The "hardware": counts up on its own, whatever the program does. */
static void run_clock(void)
{
    prctl(PR_SET_PDEATHSIG, SIGKILL);
    for (;;) {
        pause_ns(CLOCK_PERIOD_NS);
        *(volatile uint32_t *)CLOCK_BASE += 1;
    }
}

int main(void)
{
    void *const page = mmap((void *)CLOCK_BASE, PAGE_SIZE_BYTES,
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
                            -1, 0);
    if (page == MAP_FAILED) {
        perror("mmap");
        return EXIT_FAILURE;
    }
    const pid_t device = fork();

    if (device == 0) {
        run_clock();
    }
    pause_ns(WAIT_NS);

    const uint32_t first = CLOCK->counter;
    pause_ns(WAIT_NS);
    const uint32_t second = CLOCK->counter;

    printf("two reads, 2 ms apart: %u then %u (different: %s)\n", first, second,
           first != second ? "yes" : "no");
    printf("clock_difference(): %u (two reads in a row)\n",
           clock_difference(CLOCK));
    kill(device, SIGKILL);
    waitpid(device, NULL, 0);
    return EXIT_SUCCESS;
}
