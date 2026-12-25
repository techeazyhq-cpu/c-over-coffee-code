#define _POSIX_C_SOURCE 200809L
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Writes "[HH:MM:SS] " and then the message, using a time that we give. */
__attribute__((format(printf, 3, 0)))
static void vlog_stamped_at(FILE *const out, const struct tm *const when,
                            const char format[], va_list values)
{
    fprintf(out, "[%02d:%02d:%02d] ", when->tm_hour, when->tm_min,
            when->tm_sec);
    vfprintf(out, format, values);
    fputc('\n', out);
}

/* The everyday version: the stamp is the time now (local time). */
__attribute__((format(printf, 2, 3)))
static void log_stamped(FILE *const out, const char format[], ...)
{
    const time_t now = time(NULL);
    struct tm when;

    localtime_r(&now, &when);

    va_list values;
    va_start(values, format);
    vlog_stamped_at(out, &when, format, values);
    va_end(values);
}

__attribute__((format(printf, 3, 4)))
static void log_stamped_at(FILE *const out, const struct tm *const when,
                           const char format[], ...)
{
    va_list values;
    va_start(values, format);
    vlog_stamped_at(out, when, format, values);
    va_end(values);
}

int main(void)
{
    const struct tm fixed = { .tm_hour = 10, .tm_min = 42, .tm_sec = 7 };

    log_stamped_at(stdout, &fixed, "order %d ready", 12);      /* testable */
    log_stamped(stdout, "shop %s", "open");                    /* real time */
    return EXIT_SUCCESS;
}
