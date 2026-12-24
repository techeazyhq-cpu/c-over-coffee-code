#include <stdarg.h>
#include <stdio.h>

__attribute__((format(printf, 3, 4)))
static void log_at(const char file[], const int line, const char format[], ...)
{
    fprintf(stderr, "%s:%d: ", file, line);
    va_list values;
    va_start(values, format);
    vfprintf(stderr, format, values);
    va_end(values);
    fputc('\n', stderr);
}

/* The format is part of the "..." so a call with no values still works. */
#define LOG(...) log_at(__FILE__, __LINE__, __VA_ARGS__)

int main(void)
{
    LOG("shop opened");
    LOG("order: %d x %s", 3, "latte");
    return 0;
}
