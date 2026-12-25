#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SLEEP_SECONDS 1

static volatile sig_atomic_t stop_requested = 0;

static void request_stop(const int signal_number)
{
    (void)signal_number;
    stop_requested = 1;             /* only store a flag: nothing else is safe here */
}

int main(void)
{
    struct sigaction action;

    action.sa_handler = request_stop;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    if (sigaction(SIGINT, &action, NULL) != 0) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    printf("working (press Ctrl-C to stop), process %ld\n", (long)getpid());
    fflush(stdout);
    unsigned ticks = 0;

    while (!stop_requested) {
        sleep(SLEEP_SECONDS);       /* a signal ends the sleep early */
        ticks++;
        printf("tick %u\n", ticks);
        fflush(stdout);
    }
    puts("stopping");
    return EXIT_SUCCESS;
}
