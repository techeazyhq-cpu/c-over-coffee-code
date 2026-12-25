#define _GNU_SOURCE
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#ifndef REG
#define REG volatile
#endif

#define TIMER_BASE 0x40004000UL
#define PAGE_SIZE_BYTES 4096
#define TICK_NS 1000000L                /* the timer counts one tick per ms */
#define START_NS 20000000L
#define NS_PER_MS 1000000.0
#define STATUS_MATCH 0x1U               /* counter has reached compare */
#define CONTROL_CLEAR 0x1U              /* write 1: clear the MATCH bit */

typedef struct {
    REG uint32_t counter;               /* counts up, one per millisecond  */
    REG uint32_t compare;               /* MATCH is set when counter >= this */
    REG uint32_t status;
    REG uint32_t control;
} timer_regs_t;

#define TIMER ((timer_regs_t *)TIMER_BASE)

/* Sleeps for `milliseconds` timer ticks. The processor is free to do other
 * things in the loop (here it only looks at the status). */
static void delay_ms(timer_regs_t *const timer, const uint32_t milliseconds)
{
    timer->compare = timer->counter + milliseconds;   /* the time to wake up */
    timer->control = CONTROL_CLEAR;                   /* forget an old match */
    while ((timer->control & CONTROL_CLEAR) != 0) {
        /* the device sets the bit back to 0 when it has cleared MATCH */
    }
    while ((timer->status & STATUS_MATCH) == 0) {
        /* wait for the hardware to say: the time has come */
    }
}

static void pause_ns(const long nanoseconds)
{
    const struct timespec delay = { 0, nanoseconds };

    nanosleep(&delay, NULL);
}

static uint32_t elapsed_ms_since(const struct timespec start)
{
    struct timespec now;

    clock_gettime(CLOCK_MONOTONIC, &now);
    return (uint32_t)((now.tv_sec - start.tv_sec) * 1000
                      + (now.tv_nsec - start.tv_nsec) / 1000000);
}

/* The hardware. It uses volatile pointers, like real hardware. The counter
 * follows the real clock, so one tick is really one millisecond. */
static void run_timer(void)
{
    volatile timer_regs_t *const hw = (volatile timer_regs_t *)TIMER_BASE;
    struct timespec start;

    prctl(PR_SET_PDEATHSIG, SIGKILL);
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (;;) {
        pause_ns(TICK_NS / 10);
        hw->counter = elapsed_ms_since(start);
        if ((hw->control & CONTROL_CLEAR) != 0) {
            hw->status = hw->status & ~STATUS_MATCH;
            hw->control = 0;
        }
        if ((int32_t)(hw->counter - hw->compare) >= 0 && hw->control == 0) {
            hw->status = hw->status | STATUS_MATCH;  /* passed, not only equal */
        }
    }
}

static double now_ms(void)
{
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / NS_PER_MS;
}

int main(void)
{
    void *const page = mmap((void *)TIMER_BASE, PAGE_SIZE_BYTES,
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
                            -1, 0);
    if (page == MAP_FAILED) {
        perror("mmap");
        return EXIT_FAILURE;
    }
    const pid_t device = fork();

    if (device == 0) {
        run_timer();
    }
    pause_ns(START_NS);

    const uint32_t waits[] = { 50, 5, 200, 1 };

    for (size_t i = 0; i < sizeof waits / sizeof waits[0]; i++) {
        const double start = now_ms();

        delay_ms(TIMER, waits[i]);
        printf("delay_ms(%3u) took %6.1f ms of real time\n", waits[i],
               now_ms() - start);
    }
    kill(device, SIGKILL);
    waitpid(device, NULL, 0);
    return EXIT_SUCCESS;
}
