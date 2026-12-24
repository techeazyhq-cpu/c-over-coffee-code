#include <stdarg.h>
#include <stdio.h>

__attribute__((format(printf, 1, 2)))
static void log_line(const char format[], ...)
{
    va_list values;
    va_start(values, format);
    vfprintf(stderr, format, values);
    va_end(values);
    fputc('\n', stderr);
}

int main(void)
{
    const long cups = 3;
    log_line("order: %d cups of %s", cups);
    return 0;
}
