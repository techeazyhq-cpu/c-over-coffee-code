#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

static volatile sig_atomic_t last_signal = 0;

static void remember_signal(const int signal_number)
{
    last_signal = signal_number;
}

static void say_goodbye(void)
{
    puts("goodbye: the atexit callback ran");
}

int main(void)
{
    atexit(say_goodbye);
    signal(SIGUSR1, remember_signal);

    puts("sending myself SIGUSR1...");
    raise(SIGUSR1);
    printf("the handler stored signal number %d\n", (int)last_signal);
    puts("leaving main");
    return EXIT_SUCCESS;
}
