#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define LOG_SIZE 256

typedef enum {
    LEVEL_INFO,
    LEVEL_WARN,
    LEVEL_ERROR
} log_level_t;

static const char *const level_names[] = { "INFO", "WARN", "ERROR" };

/* Tells gcc: argument 2 is a printf-style format, the values start at 3. */
__attribute__((format(printf, 2, 3)))
static void log_line(const log_level_t level, const char format[], ...)
{
    char message[LOG_SIZE];

    va_list values;
    va_start(values, format);
    vsnprintf(message, sizeof message, format, values);
    va_end(values);

    fprintf(stderr, "[%s] %s\n", level_names[level], message);
}

int main(void)
{
    const char drink[] = "latte";
    const int cups = 3;

    log_line(LEVEL_INFO, "shop opened");
    log_line(LEVEL_INFO, "order: %d x %s", cups, drink);
    log_line(LEVEL_WARN, "milk is low: %.1f litres left", 2.5);
    log_line(LEVEL_ERROR, "cannot read %s", drink);
    log_line(LEVEL_WARN, "milk: %d litres", 2.5);
    return 0;
}
