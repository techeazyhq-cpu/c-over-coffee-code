#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

#define BUFFER_SIZE 16U                 /* a power of two: index & (SIZE - 1) */
#define TICK_MICROSECONDS 2000
#define ITEMS_TO_READ 20U

static uint32_t buffer[BUFFER_SIZE];
static volatile uint32_t head = 0;      /* written only by the ISR (producer) */
static volatile uint32_t tail = 0;      /* written only by main (consumer)    */
static volatile uint32_t next_sample = 1;

/* The "ISR": one producer. It stores a sample if there is room. */
static void timer_isr(const int signal_number)
{
    (void)signal_number;
    if (head - tail < BUFFER_SIZE) {                    /* not full */
        buffer[head & (BUFFER_SIZE - 1U)] = next_sample++;
        atomic_signal_fence(memory_order_release);      /* data before index */
        head++;
    }
}

/* Main: one consumer. Returns false when the buffer is empty. */
static bool buffer_take(uint32_t *const sample)
{
    if (head == tail) {                                 /* empty */
        return false;
    }
    atomic_signal_fence(memory_order_acquire);          /* index before data */
    *sample = buffer[tail & (BUFFER_SIZE - 1U)];
    tail++;
    return true;
}

int main(void)
{
    const struct itimerval every_tick = {
        .it_interval = { 0, TICK_MICROSECONDS },
        .it_value = { 0, TICK_MICROSECONDS },
    };
    struct sigaction action = { .sa_handler = timer_isr };

    sigemptyset(&action.sa_mask);
    sigaction(SIGALRM, &action, NULL);
    setitimer(ITIMER_REAL, &every_tick, NULL);

    uint32_t taken = 0;
    uint32_t sample = 0;
    uint32_t expected = 1;
    bool in_order = true;

    while (taken < ITEMS_TO_READ) {
        if (buffer_take(&sample)) {
            in_order = in_order && sample == expected;
            expected++;
            taken++;
        }
    }
    printf("read %u samples, in order and none lost: %s\n", taken,
           in_order ? "yes" : "NO");
    return EXIT_SUCCESS;
}
