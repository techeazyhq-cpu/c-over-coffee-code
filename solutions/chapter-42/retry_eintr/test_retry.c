#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "retry_read.h"

#define ALARM_SECONDS 1
#define WRITER_DELAY_SECONDS 3
#define BUFFER_SIZE 16

static volatile sig_atomic_t alarms_seen = 0;

static void on_alarm(const int signal_number)
{
    (void)signal_number;
    alarms_seen++;
}

static void install_handler_without_restart(void)
{
    struct sigaction action;

    memset(&action, 0, sizeof action);
    action.sa_handler = on_alarm;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;            /* no SA_RESTART: read must see EINTR */
    if (sigaction(SIGALRM, &action, NULL) != 0) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
}

int main(void)
{
    int pipe_ends[2];

    if (pipe(pipe_ends) != 0) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    const pid_t child = fork();

    if (child == 0) {
        close(pipe_ends[0]);
        sleep(WRITER_DELAY_SECONDS);
        if (write(pipe_ends[1], "coffee\n", 7) != 7) {
            _exit(EXIT_FAILURE);
        }
        _exit(EXIT_SUCCESS);
    }
    close(pipe_ends[1]);
    install_handler_without_restart();
    alarm(ALARM_SECONDS);

    char buffer[BUFFER_SIZE];
    unsigned retries = 0;

    /* First: a plain read() is interrupted by the alarm. */
    errno = 0;

    int plain_pipe[2];

    if (pipe(plain_pipe) != 0) {
        return EXIT_FAILURE;
    }
    alarm(ALARM_SECONDS);

    const ssize_t plain = read(plain_pipe[0], buffer, sizeof buffer);

    printf("plain read: returned %zd, errno %d (%s), alarms seen %d\n", plain,
           errno, strerror(errno), (int)alarms_seen);
    close(plain_pipe[0]);
    close(plain_pipe[1]);

    /* Then: read_retry keeps going until the writer sends its line. */
    alarm(ALARM_SECONDS);

    const ssize_t count = read_retry(pipe_ends[0], buffer, sizeof buffer - 1,
                                     &retries);

    if (count < 0) {
        printf("read_retry failed: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }
    buffer[count] = '\0';
    printf("read_retry: %zd bytes \"%.6s\" after %u retries (alarms seen %d)\n",
           count, buffer, retries, (int)alarms_seen);

    /* A real error must not be retried. */
    errno = 0;

    const ssize_t bad = read_retry(-1, buffer, sizeof buffer, &retries);

    printf("bad descriptor: returned %zd, errno %d (%s), retries %u\n", bad,
           errno, strerror(errno), retries);
    return EXIT_SUCCESS;
}
