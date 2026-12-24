#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t closing_time = 0;

static void on_alarm(const int signal_number)
{
    (void)signal_number;
    closing_time = 1;
}

int main(void)
{
    signal(SIGALRM, on_alarm);
    alarm(1);

    while (!closing_time) {
        /* wait for the bell */
    }

    puts("closing time");
    return 0;
}
