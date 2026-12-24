#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <sys/time.h>

#define TICK_MICROSECONDS 1000        /* one "interrupt" every millisecond */
#define BLINK_TICKS       250U
#define BLINKS_TO_SHOW    4U

static volatile uint32_t ticks = 0;   /* written by the ISR, read by main */

/* The "interrupt service routine": short, and no printf. */
static void timer_isr(const int signal_number)
{
    (void)signal_number;
    ticks++;
}

static void start_timer(void)
{
    const struct itimerval every_tick = {
        .it_interval = { 0, TICK_MICROSECONDS },
        .it_value    = { 0, TICK_MICROSECONDS },
    };

    signal(SIGALRM, timer_isr);
    setitimer(ITIMER_REAL, &every_tick, NULL);
}

int main(void)
{
    uint32_t next_toggle = BLINK_TICKS;
    uint32_t blinks = 0;
    bool led_on = false;

    start_timer();

    while (blinks < BLINKS_TO_SHOW) {          /* the "super loop" */
        if (ticks >= next_toggle) {
            led_on = !led_on;
            printf("tick %4u: LED %s\n", (unsigned)next_toggle,
                   led_on ? "on" : "off");
            next_toggle += BLINK_TICKS;
            blinks++;
        }
    }
    return 0;
}
